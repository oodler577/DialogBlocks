# Microsoft Developer Studio Project File - Name="demo" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=demo - Win32 DebugDev
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "demo.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "demo.mak" CFG="demo - Win32 DebugDev"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "demo - Win32 DebugStable" (based on "Win32 (x86) Application")
!MESSAGE "demo - Win32 ReleaseStable" (based on "Win32 (x86) Application")
!MESSAGE "demo - Win32 DebugDev" (based on "Win32 (x86) Application")
!MESSAGE "demo - Win32 ReleaseDev" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "demo - Win32 DebugStable"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "demo___Win32_DebugStable"
# PROP BASE Intermediate_Dir "demo___Win32_DebugStable"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugStable"
# PROP Intermediate_Dir "DebugStable"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "$(WXWINSB)\wxWindows\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"wx/wxprec.h" /FD /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "$(WXWINSB)\include" /I "$(WXWINSB)\contrib\include" /I "$(WXWINSB)\lib\mswd" /I "../../include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "_DEBUG"
# ADD RSC /l 0x809 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wxvc.lib jpeg.lib tiff.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWINSB)\wxWindows\src\Debug" /libpath:"$(WXWINSB)\wxWindows\src\jpeg\Debug" /libpath:"$(WXWINSB)\wxWindows\src\tiff\Debug" /libpath:"$(WXWINSB)\wxWindows\lib"
# ADD LINK32 winmm.lib wxmswd.lib jpegd.lib tiffd.lib pngd.lib zlibd.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWINSB)\lib"

!ELSEIF  "$(CFG)" == "demo - Win32 ReleaseStable"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "demo___Win32_ReleaseStable"
# PROP BASE Intermediate_Dir "demo___Win32_ReleaseStable"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseStable"
# PROP Intermediate_Dir "ReleaseStable"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O1 /Ob2 /I "$(WXWINSB)\wxWindows\include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GX /O1 /Ob2 /I "$(WXWINSB)\include" /I "$(WXWINSB)\contrib\include" /I "$(WXWINSB)\lib\msw" /I "../../include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wxvc.lib jpeg.lib tiff.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWINSB)\wxWindows\src\Release" /libpath:"$(WXWINSB)\wxWindows\src\jpeg\Release" /libpath:"$(WXWINSB)\wxWindows\src\tiff\Release" /libpath:"$(WXWINSB)\wxWindows\lib"
# ADD LINK32 winmm.lib wxmsw.lib jpeg.lib tiff.lib png.lib zlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWINSB)\lib"

!ELSEIF  "$(CFG)" == "demo - Win32 DebugDev"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "demo___Win32_DebugDev"
# PROP BASE Intermediate_Dir "demo___Win32_DebugDev"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugDev"
# PROP Intermediate_Dir "DebugDev"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "$(WXWIN)\include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /YX /FD /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /I "$(WXWIN)\wxWindows\include" /I "$(WXWIN)\wxWindows\contrib\include" /I "$(WXWIN)\wxWindows\lib\mswd" /I "../../include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "_DEBUG"
# ADD RSC /l 0x809 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib winmm.lib wxd.lib jpegd.lib tiffd.lib pngd.lib zlibd.lib xpmd.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN)\lib"
# ADD LINK32 winmm.lib wxmswd.lib jpegd.lib tiffd.lib pngd.lib zlibd.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN)\wxWindows\lib"

!ELSEIF  "$(CFG)" == "demo - Win32 ReleaseDev"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "demo___Win32_ReleaseDev"
# PROP BASE Intermediate_Dir "demo___Win32_ReleaseDev"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseDev"
# PROP Intermediate_Dir "ReleaseDev"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O1 /Ob2 /I "$(WXWIN)\include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O1 /Ob2 /I "$(WXWIN)\wxWindows\include" /I "$(WXWIN)\wxWindows\lib\msw" /I "$(WXWIN)\wxWindows\contrib\include" /I "../../include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib winmm.lib wx.lib jpeg.lib tiff.lib png.lib xpm.lib zlib.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN)\lib"
# ADD LINK32 winmm.lib wxmsw.lib jpeg.lib tiff.lib png.lib zlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN)\wxWindows\include" /libpath:"$(WXWIN)\wxWindows\contrib\include" /libpath:"$(WXWIN)\wxWindows\lib"

!ENDIF 

# Begin Target

# Name "demo - Win32 DebugStable"
# Name "demo - Win32 ReleaseStable"
# Name "demo - Win32 DebugDev"
# Name "demo - Win32 ReleaseDev"
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\demo.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\demo.cpp
# SUBTRACT CPP /YX /Yc
# End Source File
# Begin Source File

SOURCE=.\demo.rc
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809 /i "$(WXWINSB)\include"
# End Source File
# End Group
# Begin Group "Guide files"

# PROP Default_Filter ""
# Begin Group "Guide headers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\include\guide\pmcontain.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmdialogs.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmdoctemplate.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmdocview.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmfolder.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmframe.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmhtmldoc.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmimage.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmmodule.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmpch.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmprint.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmproject.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmprojman.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmreportctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmroot.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmsearch.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmsettings.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmsplitwin.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmsymbols.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmtabctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmtextnote.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmtreectrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmurl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmutils.h
# End Source File
# Begin Source File

SOURCE=..\..\include\guide\pmwelcome.h
# End Source File
# End Group
# Begin Group "Guide docs"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\docs\notes.txt
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\src\pmcontain.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmdialogs.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmdoctemplate.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmdocview.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmfolder.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmframe.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmmodule.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmprint.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmproject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmprojman.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmreportctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmroot.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmsearch.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmsettings.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmsplitwin.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmtabctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmtextnote.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmtreectrl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmurl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmutils.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\pmwelcome.cpp
# End Source File
# End Group
# End Target
# End Project
