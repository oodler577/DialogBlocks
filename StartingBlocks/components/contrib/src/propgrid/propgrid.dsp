# Microsoft Developer Studio Project File - Name="propgrid" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=propgrid - Win32 Debug 29 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "propgrid.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "propgrid.mak" CFG="propgrid - Win32 Debug 29 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "propgrid - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "propgrid - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "propgrid - Win32 Debug 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "propgrid - Win32 Release 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "propgrid - Win32 Debug 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "propgrid - Win32 Release 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "propgrid - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "propgrid___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "propgrid___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\propgridudaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28ud.lib"

!ELSEIF  "$(CFG)" == "propgrid - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "propgrid___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "propgrid___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\propgriduaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28u.lib"

!ELSEIF  "$(CFG)" == "propgrid - Win32 Debug 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "propgrid___Win32_Debug_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "propgrid___Win32_Debug_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28EnhUnicode"
# PROP Intermediate_Dir "Debug28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28Enhud.lib"

!ELSEIF  "$(CFG)" == "propgrid - Win32 Release 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "propgrid___Win32_Release_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "propgrid___Win32_Release_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28EnhUnicode"
# PROP Intermediate_Dir "Release28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28u.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28Enhu.lib"

!ELSEIF  "$(CFG)" == "propgrid - Win32 Debug 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "propgrid___Win32_Debug_29_Unicode"
# PROP BASE Intermediate_Dir "propgrid___Win32_Debug_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug29Unicode"
# PROP Intermediate_Dir "Debug29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN29)/lib/vc_lib/mswud" /I "$(WXWIN29)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\propgrid_wx29ud.lib"

!ELSEIF  "$(CFG)" == "propgrid - Win32 Release 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "propgrid___Win32_Release_29_Unicode"
# PROP BASE Intermediate_Dir "propgrid___Win32_Release_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release29Unicode"
# PROP Intermediate_Dir "Release29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN29)/lib/vc_lib/mswu" /I "$(WXWIN29)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"propgrid/propgrid_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\propgrid_wx28u.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\propgrid_wx29u.lib"

!ENDIF 

# Begin Target

# Name "propgrid - Win32 Debug 28 Unicode"
# Name "propgrid - Win32 Release 28 Unicode"
# Name "propgrid - Win32 Debug 28 Enh Unicode"
# Name "propgrid - Win32 Release 28 Enh Unicode"
# Name "propgrid - Win32 Debug 29 Unicode"
# Name "propgrid - Win32 Release 29 Unicode"
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\include\wx\propgrid\advprops.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\propgrid\editors.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\propgrid\extras.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\propgrid\manager.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\propgrid\odcombo.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\propgrid\propdev.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\propgrid\propgrid.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\propgrid\props.h
# End Source File
# End Group
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\advprops.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=.\editors.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=.\extras.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=.\manager.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=.\odcombo.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=.\propgrid.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=.\props.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# End Group
# End Target
# End Project
