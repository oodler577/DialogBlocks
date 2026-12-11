# Microsoft Developer Studio Project File - Name="richtext" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=richtext - Win32 Debug 28 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "richtext.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "richtext.mak" CFG="richtext - Win32 Debug 28 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "richtext - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "richtext - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "richtext___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "richtext___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(STARTINGBLOCKS)/components/richtext/include" /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"richtext/richtext_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\28\richtextudaui.lib"
# ADD LIB32 /nologo /out:"..\lib\richtext_wx28ud.lib"

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "richtext___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "richtext___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)/components/richtext/include" /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\28\richtextuaui.lib"
# ADD LIB32 /nologo /out:"..\lib\richtext_wx28u.lib"

!ENDIF 

# Begin Target

# Name "richtext - Win32 Debug 28 Unicode"
# Name "richtext - Win32 Release 28 Unicode"
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\include\wx\richtext\richtextbackgroundpage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextborderspage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextbuffer.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextbulletspage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextctrl.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextdialogpage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextfontpage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextformatdlg.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtexthtml.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextimagedlg.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextindentspage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextliststylepage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextmarginspage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextprint.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextsizepage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextstyledlg.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextstylepage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextstyles.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextsymboldlg.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtexttabspage.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextuicustomization.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\richtextxml.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\richtext\textattr.h
# End Source File
# End Group
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\src\richtext\richtextbuffer.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextctrl.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextformatdlg.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtexthtml.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextimagedlg.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextprint.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextstyledlg.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextstyles.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextsymboldlg.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\richtextxml.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\src\richtext\textattr.cpp

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ENDIF 

# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# End Group
# End Target
# End Project
