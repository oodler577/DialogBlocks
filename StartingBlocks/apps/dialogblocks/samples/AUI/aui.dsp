# Microsoft Developer Studio Project File - Name="aui" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=aui - Win32 Unicode Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "aui.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "aui.mak" CFG="aui - Win32 Unicode Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "aui - Win32 Unicode Debug" (based on "Win32 (x86) Application")
!MESSAGE "aui - Win32 Unicode Release" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF "$(CFG)" == "aui - Win32 Unicode Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "VCProjectUnicodeDebug"
# PROP BASE Intermediate_Dir "VCProjectUnicodeDebug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "VCProjectUnicodeDebug"
# PROP Intermediate_Dir "VCProjectUnicodeDebug"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /FD /Fd"VCProjectUnicodeDebug\aui.pdb" /MDd /Od /GR /EHsc /W4 /Zi /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D__WXDEBUG__ /D_DEBUG /D_UNICODE  /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswud" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include" /c
# ADD CPP /nologo /FD /Fd"VCProjectUnicodeDebug\aui.pdb" /MDd /Od /GR /EHsc /W4 /Zi /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D__WXDEBUG__ /D_DEBUG /D_UNICODE  /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswud" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include" /c
# ADD BASE MTL /nologo /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D__WXDEBUG__ /D_DEBUG /D_UNICODE /mktyplib203 /win32
# ADD MTL /nologo /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D__WXDEBUG__ /D_DEBUG /D_UNICODE /mktyplib203 /win32
# ADD BASE RSC /l 0x405 /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D__WXDEBUG__ /D_DEBUG /D_UNICODE /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswud" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include"
# ADD RSC /l 0x405 /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D__WXDEBUG__ /D_DEBUG /D_UNICODE /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswud" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32  wxmsw28ud_richtext.lib wxmsw28ud_aui.lib wxmsw28ud_html.lib wxmsw28ud_xrc.lib wxmsw28ud_core.lib wxbase28ud.lib wxtiffd.lib wxjpegd.lib wxpngd.lib wxzlibd.lib wxregexud.lib wxmsw28ud_adv.lib wxmsw28ud_html.lib wxmsw28ud_xrc.lib wxbase28ud_net.lib wxbase28ud_xml.lib wxexpatd.lib kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib /libpath:"c:\wxWidgets-2.8.10-original/lib/vc_lib" /libpath:"C:\Program Files\Microsoft Visual Studio 9.0\vc\lib" /libpath:"C:\Program Files\Microsoft SDK 2003\lib" /nologo /SUBSYSTEM:WINDOWS /machine:i386 /DEBUG /out:"VCProjectUnicodeDebug\aui.exe"
# ADD LINK32  wxmsw28ud_richtext.lib wxmsw28ud_aui.lib wxmsw28ud_html.lib wxmsw28ud_xrc.lib wxmsw28ud_core.lib wxbase28ud.lib wxtiffd.lib wxjpegd.lib wxpngd.lib wxzlibd.lib wxregexud.lib wxmsw28ud_adv.lib wxmsw28ud_html.lib wxmsw28ud_xrc.lib wxbase28ud_net.lib wxbase28ud_xml.lib wxexpatd.lib kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib /libpath:"c:\wxWidgets-2.8.10-original/lib/vc_lib" /libpath:"C:\Program Files\Microsoft Visual Studio 9.0\vc\lib" /libpath:"C:\Program Files\Microsoft SDK 2003\lib" /nologo /SUBSYSTEM:WINDOWS /machine:i386 /DEBUG /out:"VCProjectUnicodeDebug\aui.exe"

!ELSEIF "$(CFG)" == "aui - Win32 Unicode Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "VCProjectUnicodeRelease"
# PROP BASE Intermediate_Dir "VCProjectUnicodeRelease"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "VCProjectUnicodeRelease"
# PROP Intermediate_Dir "VCProjectUnicodeRelease"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /FD /Fd"VCProjectUnicodeRelease\aui.pdb" /MD /O2 /GR /EHsc /W4  /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D_UNICODE  /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswu" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include" /c
# ADD CPP /nologo /FD /Fd"VCProjectUnicodeRelease\aui.pdb" /MD /O2 /GR /EHsc /W4  /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D_UNICODE  /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswu" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include" /c
# ADD BASE MTL /nologo /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D_UNICODE /mktyplib203 /win32
# ADD MTL /nologo /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D_UNICODE /mktyplib203 /win32
# ADD BASE RSC /l 0x405 /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D_UNICODE /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswu" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include"
# ADD RSC /l 0x405 /DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D_UNICODE /I "c:\wxWidgets-2.8.10-original/include" /I "c:\wxWidgets-2.8.10-original/contrib/include" /I "c:\wxWidgets-2.8.10-original/lib/vc_lib/mswu" /I "C:\Program Files\Microsoft Visual Studio 9.0\vc\include" /I "C:\Program Files\Microsoft SDK 2003\include"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32  wxmsw28u_richtext.lib wxmsw28u_aui.lib wxmsw28u_html.lib wxmsw28u_xrc.lib wxmsw28u_core.lib wxbase28u.lib wxtiff.lib wxjpeg.lib wxpng.lib wxzlib.lib wxregexu.lib wxmsw28u_adv.lib wxmsw28u_html.lib wxmsw28u_xrc.lib wxbase28u_net.lib wxbase28u_xml.lib wxexpat.lib kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib /libpath:"c:\wxWidgets-2.8.10-original/lib/vc_lib" /libpath:"C:\Program Files\Microsoft Visual Studio 9.0\vc\lib" /libpath:"C:\Program Files\Microsoft SDK 2003\lib" /nologo /SUBSYSTEM:WINDOWS /machine:i386 /out:"VCProjectUnicodeRelease\aui.exe"
# ADD LINK32  wxmsw28u_richtext.lib wxmsw28u_aui.lib wxmsw28u_html.lib wxmsw28u_xrc.lib wxmsw28u_core.lib wxbase28u.lib wxtiff.lib wxjpeg.lib wxpng.lib wxzlib.lib wxregexu.lib wxmsw28u_adv.lib wxmsw28u_html.lib wxmsw28u_xrc.lib wxbase28u_net.lib wxbase28u_xml.lib wxexpat.lib kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib /libpath:"c:\wxWidgets-2.8.10-original/lib/vc_lib" /libpath:"C:\Program Files\Microsoft Visual Studio 9.0\vc\lib" /libpath:"C:\Program Files\Microsoft SDK 2003\lib" /nologo /SUBSYSTEM:WINDOWS /machine:i386 /out:"VCProjectUnicodeRelease\aui.exe"

!ENDIF

# Begin Target

# Name "aui - Win32 Unicode Debug"
# Name "aui - Win32 Unicode Release"
# Begin Group "Source Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE="aui.cpp"
# End Source File
# Begin Source File

SOURCE="auiframe.cpp"
# End Source File
# Begin Source File

SOURCE="aui.rc"
# End Source File

# End Group
# Begin Group "Header Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE="aui.h"
# End Source File
# Begin Source File

SOURCE="auiframe.h"
# End Source File

# End Group
# End Target
# End Project

