# Microsoft Developer Studio Project File - Name="mobile" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=mobile - Win32 Debug 28 Unicode Universal
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "mobile.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "mobile.mak" CFG="mobile - Win32 Debug 28 Unicode Universal"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "mobile - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "mobile - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "mobile - Win32 Debug 28 Unicode Universal" (based on "Win32 (x86) Static Library")
!MESSAGE "mobile - Win32 Release 28 Unicode Universal" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "mobile - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "mobile___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "mobile___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\mobileudaui.lib"
# ADD LIB32 /nologo /out:"..\..\lib\mobile_wx28ud.lib"

!ELSEIF  "$(CFG)" == "mobile - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "mobile___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "mobile___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\mobileuaui.lib"
# ADD LIB32 /nologo /out:"..\..\lib\mobile_wx28u.lib"

!ELSEIF  "$(CFG)" == "mobile - Win32 Debug 28 Unicode Universal"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "mobile___Win32_Debug_28_Unicode_Universal"
# PROP BASE Intermediate_Dir "mobile___Win32_Debug_28_Unicode_Universal"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28UnicodeUniv"
# PROP Intermediate_Dir "Debug28UnicodeUniv"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswunivud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D "__WXUNIVERSAL__" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\mobile_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\..\lib\mobile_wx28univud.lib"

!ELSEIF  "$(CFG)" == "mobile - Win32 Release 28 Unicode Universal"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "mobile___Win32_Release_28_Unicode_Universal"
# PROP BASE Intermediate_Dir "mobile___Win32_Release_28_Unicode_Universal"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28UnicodeUniv"
# PROP Intermediate_Dir "Release28UnicodeUniv"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswunivu" /I "$(WXWIN28)/include" /I "../../include" /D "__WXUNIVERSAL__" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\mobile_wx28u.lib"
# ADD LIB32 /nologo /out:"..\..\lib\mobile_wx28univu.lib"

!ENDIF 

# Begin Target

# Name "mobile - Win32 Debug 28 Unicode"
# Name "mobile - Win32 Release 28 Unicode"
# Name "mobile - Win32 Debug 28 Unicode Universal"
# Name "mobile - Win32 Release 28 Unicode Universal"
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\app.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\barbutton.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\bmpbutton.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\button.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\buttonstrip.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\defs.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\frame.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\gauge.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\keyboard.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\listbox.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\mobilepch.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\navbar.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\navctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\navitem.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\notebook.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\pagectrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\panel.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\scrollwin.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\searchctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\segctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\settings.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\sheets.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\simulator.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\slider.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\statbmp.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\stattext.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\switch.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\tabctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\tablecell.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\tablectrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\textctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\toolbar.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\utils.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\viewcontroller.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\vlbox.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\vscroll.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\webctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\wheelsctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wx\mobile\generic\window.h
# End Source File
# End Group
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\generic\mo_app_g.cpp

!IF  "$(CFG)" == "mobile - Win32 Debug 28 Unicode"

# ADD CPP /Yc"wx/mobile/mobilepch.h"

!ELSEIF  "$(CFG)" == "mobile - Win32 Release 28 Unicode"

# ADD CPP /Yc"wx/mobile/mobilepch.h"

!ELSEIF  "$(CFG)" == "mobile - Win32 Debug 28 Unicode Universal"

# ADD BASE CPP /Yc"wx/wxprec.h"
# ADD CPP /Yc"wx/mobile/mobilepch.h"

!ELSEIF  "$(CFG)" == "mobile - Win32 Release 28 Unicode Universal"

# ADD BASE CPP /Yc"wx/wxprec.h"
# ADD CPP /Yc"wx/mobile/mobilepch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\generic\mo_barbutton_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_bmpbutton_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_button_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_buttonstrip_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_frame_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_gauge_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_keyboard_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_listbox_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_navbar_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_navctrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_navitem_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_notebook_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_pagectrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_panel_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_scrollwin_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_searchctrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_segctrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_settings_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_sheets_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_simulator.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_slider_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_statbmp_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_stattext_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_switch_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_tabctrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_tablecell_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_tablectrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_textctrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_toolbar_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_utils_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_viewcontroller_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_vlbox_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_vscroll_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_webctrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_wheelsctrl_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# Begin Source File

SOURCE=.\generic\mo_window_g.cpp
# ADD CPP /Yu"wx/mobile/mobilepch.h"
# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\docs\mobile\notes.txt
# End Source File
# End Group
# End Target
# End Project
