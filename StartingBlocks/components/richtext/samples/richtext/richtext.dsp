# Microsoft Developer Studio Project File - Name="richtext" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=richtext - Win32 Debug 29 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "richtext.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "richtext.mak" CFG="richtext - Win32 Debug 29 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "richtext - Win32 Debug 28 Unicode" (based on "Win32 (x86) Application")
!MESSAGE "richtext - Win32 Release 28 Unicode" (based on "Win32 (x86) Application")
!MESSAGE "richtext - Win32 Debug 28 Enh Unicode" (based on "Win32 (x86) Application")
!MESSAGE "richtext - Win32 Release 28 Enh Unicode" (based on "Win32 (x86) Application")
!MESSAGE "richtext - Win32 Debug 29 Unicode" (based on "Win32 (x86) Application")
!MESSAGE "richtext - Win32 Release 29 Unicode" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug28Unicode"
# PROP BASE Intermediate_Dir "Debug28Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GR /GX /ZI /Od /I "$(WXWIN26)\src\zlib" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(WXWIN26)\include" /I "$(WXWIN26)\contrib\include" /I "$(WXWIN26)\lib\vc_lib\mswud" /I "..\..\common\wspp" /I "..\..\common" /I "." /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\utils\src" /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MDd /W3 /Gm /GR /GX /ZI /Od /I "$(STARTINGBLOCKS)\components\include" /I "$(WRITINGTOOLS)\common\tts\include" /I "$(STARTINGBLOCKS)\components\commandeditor" /I "..\manual\en_GB" /I "$(WRITINGTOOLS)\ogl" /I "." /I "$(WXWIN28)\src\zlib" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\utils\src" /I "$(STARTINGBLOCKS)\components\contrib\include" /I "$(WXWIN28)\include" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\vc_lib\mswud" /I "..\..\common" /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FR /Yu"jutohprec.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "_DEBUG"
# ADD RSC /l 0x809 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib winmm.lib wxbase26ud.lib wxbase26ud_xml.lib wxexpatd.lib wxjpegd.lib wxpngd.lib wxtiffd.lib wxzlibd.lib wxbase26ud_net.lib wxmsw26ud_adv.lib wxmsw26ud_html.lib wxmsw26ud_core.lib wxSpellCheckerud.lib MySpelld.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN26)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib"
# SUBTRACT BASE LINK32 /map
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib winmm.lib wxbase28ud.lib wxmsw28ud_qa.lib wxbase28ud_xml.lib wxexpatd.lib wxjpegd.lib wxpngd.lib wxtiffd.lib wxzlibd.lib wxbase28ud_net.lib wxmsw28ud_adv.lib wxmsw28ud_html.lib wxmsw28ud_core.lib wxmsw28ud_richtext.lib wxmsw28ud_aui.lib wxregexud.lib wxSpellChecker28ud.lib pixie_wx28ud.lib tts_wx28ud.lib bookplayer_wx28ud.lib propgrid_wx28ud.lib components_wx28ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN28)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"
# SUBTRACT LINK32 /map

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release28Unicode"
# PROP BASE Intermediate_Dir "Release28Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN26)\src\zlib" /I "$(STARTINGBLOCKS)\components\utils\src" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(WXWIN26)\include" /I "$(WXWIN26)\contrib\include" /I "$(WXWIN26)\lib\vc_lib\mswu" /I "..\..\common\wspp" /I "..\..\common" /I "." /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)\components\include" /I "$(WRITINGTOOLS)\common\tts\include" /I "$(STARTINGBLOCKS)\components\commandeditor" /I "..\manual\en_GB" /I "$(WRITINGTOOLS)\common\wbase\include" /I "$(WRITINGTOOLS)\ogl" /I "$(WXWIN28)\src\zlib" /I "$(STARTINGBLOCKS)\components\utils\src" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(WXWIN28)\include" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "..\..\common" /I "." /I "$(STARTINGBLOCKS)\components\contrib\include" /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"jutohprec.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxbase26u.lib wxmsw26u_core.lib wxmsw26u_adv.lib wxmsw26u_html.lib wxbase26u_xml.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib wxmsw26u_xrc.lib wxexpat.lib wxSpellCheckeru.lib MySpell.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN26)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib"
# ADD LINK32 winmm.lib wxmsw28u_qa.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_html.lib wxbase28u_xml.lib wxbase28u_net.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib wxregexu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib wxmsw28u_xrc.lib wxmsw28u_richtext.lib wxmsw28u_aui.lib wxexpat.lib wxSpellChecker28u.lib pixie_wx28u.lib tts_wx28u.lib bookplayer_wx28u.lib propgrid_wx28u.lib components_wx28u.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"

!ELSEIF  "$(CFG)" == "richtext - Win32 Debug 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "richtext___Win32_Debug_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "richtext___Win32_Debug_28_Enh_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28EnhUnicode"
# PROP Intermediate_Dir "Debug28EnhUnicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GR /GX /ZI /Od /I "$(STARTINGBLOCKS)\components\include" /I "$(WRITINGTOOLS)\common\tts\include" /I "$(STARTINGBLOCKS)\components\commandeditor" /I "..\manual\en_GB" /I "$(WRITINGTOOLS)\ogl" /I "." /I "$(WXWIN28)\src\zlib" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\utils\src" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(STARTINGBLOCKS)\components\wxhttpengine\include" /I "$(STARTINGBLOCKS)\components\contrib\include" /I "$(WXWIN28)\include" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\vc_lib\mswud" /I "$(WRITINGTOOLS)\common\wbase\include" /I "..\..\common" /I "$(GUIDELIB)/include" /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FR /Yu"anthemionutilsprec.h" /FD /c
# ADD CPP /nologo /MDd /W3 /Gm /GR /GX /ZI /Od /I "$(STARTINGBLOCKS)\components\include" /I "$(WXWIN28ENH)\include" /I "$(WXWIN28ENH)\contrib\include" /I "$(WXWIN28ENH)\lib\vc_lib\mswud" /I "$(WRITINGTOOLS)\common\wbase\include" /I "..\..\common" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/richtext/include" /D wxHAVE_RICHTEXT2=1 /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FR /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "_DEBUG"
# ADD RSC /l 0x809 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib winmm.lib wxbase28ud.lib wxmsw28ud_qa.lib wxbase28ud_xml.lib wxexpatd.lib wxjpegd.lib wxpngd.lib wxtiffd.lib wxzlibd.lib wxbase28ud_net.lib wxmsw28ud_adv.lib wxmsw28ud_html.lib wxmsw28ud_core.lib wxmsw28ud_richtext.lib wxmsw28ud_aui.lib wxregexud.lib wxSpellChecker28ud.lib pixie_wx28ud.lib wbaseud.lib tts_wx28ud.lib bookplayer_wx28ud.lib propgrid_wx28ud.lib components_wx28ud.lib $(WRITINGTOOLS)/ogl/ogl_wx28ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN28)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"
# SUBTRACT BASE LINK32 /map
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib winmm.lib wxbase28ud.lib wxmsw28ud_qa.lib wxbase28ud_xml.lib wxexpatd.lib wxjpegd.lib wxpngd.lib wxtiffd.lib wxzlibd.lib wxbase28ud_net.lib wxmsw28ud_adv.lib wxmsw28ud_html.lib wxmsw28ud_core.lib wxmsw28ud_aui.lib wxregexud.lib richtext_wx28ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN28ENH)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"
# SUBTRACT LINK32 /map

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "richtext___Win32_Release_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "richtext___Win32_Release_28_Enh_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28EnhUnicode"
# PROP Intermediate_Dir "Release28EnhUnicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)\components\include" /I "$(WRITINGTOOLS)\common\tts\include" /I "$(STARTINGBLOCKS)\components\commandeditor" /I "..\manual\en_GB" /I "$(WRITINGTOOLS)\common\wbase\include" /I "$(WRITINGTOOLS)\ogl" /I "$(WXWIN28)\src\zlib" /I "$(STARTINGBLOCKS)\components\utils\src" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(WXWIN28)\include" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "$(WRITINGTOOLS)\wbase\include" /I "..\..\common" /I "." /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)\components\wxhttpengine\include" /I "$(STARTINGBLOCKS)\components\contrib\include" /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"anthemionutilsprec.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)\components\include" /I "$(WRITINGTOOLS)\common\tts\include" /I "$(STARTINGBLOCKS)\components\commandeditor" /I "..\manual\en_GB" /I "$(WRITINGTOOLS)\common\wbase\include" /I "$(WRITINGTOOLS)\ogl" /I "$(WXWIN28)\src\zlib" /I "$(STARTINGBLOCKS)\components\utils\src" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(WXWIN28)\include" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "$(WRITINGTOOLS)\wbase\include" /I "..\..\common" /I "." /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)\components\wxhttpengine\include" /I "$(STARTINGBLOCKS)\components\contrib\include" /I "$(STARTINGBLOCKS)/components/richtext/include" /D wxHAVE_RICHTEXT2=1 /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"anthemionutilsprec.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxmsw28u_qa.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_html.lib wxbase28u_xml.lib wxbase28u_net.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib wxregexu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib wxmsw28u_xrc.lib wxmsw28u_richtext.lib wxmsw28u_aui.lib wxexpat.lib wxSpellChecker28u.lib pixie_wx28u.lib wbaseu.lib tts_wx28u.lib bookplayer_wx28u.lib propgrid_wx28u.lib components_wx28u.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"
# ADD LINK32 winmm.lib wxmsw28u_qa.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_html.lib wxbase28u_xml.lib wxbase28u_net.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib wxregexu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib wxmsw28u_xrc.lib wxmsw28u_aui.lib wxexpat.lib wxSpellChecker28u.lib pixie_wx28u.lib tts_wx28u.lib bookplayer_wx28u.lib propgrid_wx28u.lib components_wx28u.lib richtext_wx28ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28ENH)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"

!ELSEIF  "$(CFG)" == "richtext - Win32 Debug 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "richtext___Win32_Debug_29_Unicode"
# PROP BASE Intermediate_Dir "richtext___Win32_Debug_29_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug29Unicode"
# PROP Intermediate_Dir "Debug29Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GR /GX /ZI /Od /I "$(STARTINGBLOCKS)\components\include" /I "$(WRITINGTOOLS)\common\tts\include" /I "$(STARTINGBLOCKS)\components\commandeditor" /I "..\manual\en_GB" /I "$(WRITINGTOOLS)\ogl" /I "." /I "$(WXWIN28)\src\zlib" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\utils\src" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(STARTINGBLOCKS)\components\wxhttpengine\include" /I "$(STARTINGBLOCKS)\components\contrib\include" /I "$(WXWIN28)\include" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\vc_lib\mswud" /I "$(WRITINGTOOLS)\common\wbase\include" /I "..\..\common" /I "$(GUIDELIB)/include" /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FR /Yu"anthemionutilsprec.h" /FD /c
# ADD CPP /nologo /MDd /W3 /Gm /GR /GX /ZI /Od /I "$(STARTINGBLOCKS)\components\include" /I "..\manual\en_GB" /I "." /I "$(WXWIN29)\src\zlib" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\utils\src" /I "$(WXWIN29)\include" /I "$(WXWIN29)\lib\vc_lib\mswud" /I "..\..\common" /D wxVER29=1 /D wxHAVE_RICHTEXT2=1 /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FR /Yu"anthemionutilsprec.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "_DEBUG"
# ADD RSC /l 0x809 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib winmm.lib wxbase28ud.lib wxmsw28ud_qa.lib wxbase28ud_xml.lib wxexpatd.lib wxjpegd.lib wxpngd.lib wxtiffd.lib wxzlibd.lib wxbase28ud_net.lib wxmsw28ud_adv.lib wxmsw28ud_html.lib wxmsw28ud_core.lib wxmsw28ud_richtext.lib wxmsw28ud_aui.lib wxregexud.lib wxSpellChecker28ud.lib pixie_wx28ud.lib wbaseud.lib tts_wx28ud.lib bookplayer_wx28ud.lib propgrid_wx28ud.lib components_wx28ud.lib $(WRITINGTOOLS)/ogl/ogl_wx28ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN28)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"
# SUBTRACT BASE LINK32 /map
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib winmm.lib wxbase29ud.lib wxmsw29ud_qa.lib wxbase29ud_xml.lib wxexpatd.lib wxjpegd.lib wxpngd.lib wxtiffd.lib wxzlibd.lib wxbase29ud_net.lib wxmsw29ud_adv.lib wxmsw29ud_html.lib wxmsw29ud_core.lib wxmsw29ud_richtext.lib wxmsw29ud_aui.lib wxregexud.lib wxSpellChecker29ud.lib pixie_wx29ud.lib tts_wx29ud.lib bookplayer_wx29ud.lib wxmsw29ud_propgrid.lib wxmsw29ud_ribbon.lib components_wx29ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN29)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\29" /libpath:"$(STARTINGBLOCKS)/components/lib"
# SUBTRACT LINK32 /map

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "richtext___Win32_Release_29_Unicode"
# PROP BASE Intermediate_Dir "richtext___Win32_Release_29_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release29Unicode"
# PROP Intermediate_Dir "Release29Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)\components\include" /I "$(WRITINGTOOLS)\common\tts\include" /I "$(STARTINGBLOCKS)\components\commandeditor" /I "..\manual\en_GB" /I "$(WRITINGTOOLS)\common\wbase\include" /I "$(WRITINGTOOLS)\ogl" /I "$(WXWIN28)\src\zlib" /I "$(STARTINGBLOCKS)\components\utils\src" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(STARTINGBLOCKS)\components\zip" /I "$(STARTINGBLOCKS)\components\helpctrlex" /I "$(WXWIN28)\include" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "$(WRITINGTOOLS)\wbase\include" /I "..\..\common" /I "." /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)\components\wxhttpengine\include" /I "$(STARTINGBLOCKS)\components\contrib\include" /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"anthemionutilsprec.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)\components\include" /I "..\manual\en_GB" /I "$(WXWIN29)\src\zlib" /I "$(STARTINGBLOCKS)\components\utils\src" /I "..\..\common\wxspell" /I "..\..\common\wxspell\include" /I "..\..\common\spelling" /I "$(WXWIN29)\include" /I "$(WXWIN29)\contrib\include" /I "$(WXWIN29)\lib\vc_lib\mswu" /I "..\..\common" /I "." /D wxVER29=1 /D wxHAVE_RICHTEXT2=1 /D joUSE_PCH=1 /D pmUSE_AUI=1 /D joUSE_ADVANCED=1 /D joUSE_RICHTEXT=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"anthemionutilsprec.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxmsw28u_qa.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_html.lib wxbase28u_xml.lib wxbase28u_net.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib wxregexu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib wxmsw28u_xrc.lib wxmsw28u_richtext.lib wxmsw28u_aui.lib wxexpat.lib wxSpellChecker28u.lib pixie_wx28u.lib wbaseu.lib tts_wx28u.lib bookplayer_wx28u.lib propgrid_wx28u.lib components_wx28u.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\28" /libpath:"$(STARTINGBLOCKS)/components/lib"
# ADD LINK32 winmm.lib wxmsw29u_qa.lib wxbase29u.lib wxmsw29u_core.lib wxmsw29u_adv.lib wxmsw29u_html.lib wxbase29u_xml.lib wxbase29u_net.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib wxregexu.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib wxmsw29u_xrc.lib wxmsw29u_richtext.lib wxmsw29u_aui.lib wxexpat.lib wxSpellChecker29u.lib pixie_wx29u.lib tts_wx29u.lib bookplayer_wx29u.lib wxmsw29u_propgrid.lib wxmsw29u_ribbon.lib components_wx29u.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN29)\lib\vc_lib" /libpath:"..\..\common\wxspell\lib" /libpath:"..\..\common\wbase\lib\29" /libpath:"$(STARTINGBLOCKS)/components/lib"

!ENDIF 

# Begin Target

# Name "richtext - Win32 Debug 28 Unicode"
# Name "richtext - Win32 Release 28 Unicode"
# Name "richtext - Win32 Debug 28 Enh Unicode"
# Name "richtext - Win32 Release 28 Enh Unicode"
# Name "richtext - Win32 Debug 29 Unicode"
# Name "richtext - Win32 Release 29 Unicode"
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Group "richtext"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\richtext.cpp
# End Source File
# Begin Source File

SOURCE=.\richtext.rc

!IF  "$(CFG)" == "richtext - Win32 Debug 28 Unicode"

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Unicode"

!ELSEIF  "$(CFG)" == "richtext - Win32 Debug 28 Enh Unicode"

# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809 /i "$(WXWIN28ENH)\include"

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 28 Enh Unicode"

# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809 /i "$(WXWIN28ENH)\include"

!ELSEIF  "$(CFG)" == "richtext - Win32 Debug 29 Unicode"

!ELSEIF  "$(CFG)" == "richtext - Win32 Release 29 Unicode"

!ENDIF 

# End Source File
# End Group
# End Group
# End Target
# End Project
