# Microsoft Developer Studio Project File - Name="pixie" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=pixie - Win32 Debug 29 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "pixie.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "pixie.mak" CFG="pixie - Win32 Debug 29 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "pixie - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "pixie - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "pixie - Win32 Debug 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "pixie - Win32 Release 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "pixie - Win32 Debug 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "pixie - Win32 Release 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "pixie - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "pixie___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "pixie___Win32_Debug_28_Unicode"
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
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\pixieudaui.lib"
# ADD LIB32 /nologo /out:"..\..\lib\pixie_wx28ud.lib"

!ELSEIF  "$(CFG)" == "pixie - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "pixie___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "pixie___Win32_Release_28_Unicode"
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
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\pixieuaui.lib"
# ADD LIB32 /nologo /out:"..\..\lib\pixie_wx28u.lib"

!ELSEIF  "$(CFG)" == "pixie - Win32 Debug 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "pixie___Win32_Debug_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "pixie___Win32_Debug_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28EnhUnicode"
# PROP Intermediate_Dir "Debug28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\pixie_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\..\lib\pixie_wx28Enhud.lib"

!ELSEIF  "$(CFG)" == "pixie - Win32 Release 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "pixie___Win32_Release_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "pixie___Win32_Release_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28EnhUnicode"
# PROP Intermediate_Dir "Release28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\pixie_wx28u.lib"
# ADD LIB32 /nologo /out:"..\..\lib\pixie_wx28Enhu.lib"

!ELSEIF  "$(CFG)" == "pixie - Win32 Debug 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "pixie___Win32_Debug_29_Unicode"
# PROP BASE Intermediate_Dir "pixie___Win32_Debug_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug29Unicode"
# PROP Intermediate_Dir "Debug29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN29)/lib/vc_lib/mswud" /I "$(WXWIN29)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\pixie_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\..\lib\pixie_wx29ud.lib"

!ELSEIF  "$(CFG)" == "pixie - Win32 Release 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "pixie___Win32_Release_29_Unicode"
# PROP BASE Intermediate_Dir "pixie___Win32_Release_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release29Unicode"
# PROP Intermediate_Dir "Release29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN29)/lib/vc_lib/mswu" /I "$(WXWIN29)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\pixie_wx28u.lib"
# ADD LIB32 /nologo /out:"..\..\lib\pixie_wx29u.lib"

!ENDIF 

# Begin Target

# Name "pixie - Win32 Debug 28 Unicode"
# Name "pixie - Win32 Release 28 Unicode"
# Name "pixie - Win32 Debug 28 Enh Unicode"
# Name "pixie - Win32 Release 28 Enh Unicode"
# Name "pixie - Win32 Debug 29 Unicode"
# Name "pixie - Win32 Release 29 Unicode"
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\include\pixie\pxautosave.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxcontain.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxdialogs.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxdoctemplate.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxdocumentbehaviourdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxdocview.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxfiledoc.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxfolder.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxframe.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxhtmldoc.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxhtmlfolder.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxhtmlparser.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pximage.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pximagefile.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxmediaobject.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxmodule.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxmultipledocselectiondialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxnavigator.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxnavigator_tree.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxnodeselectordialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxobjectstore.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxpch.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxprint.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxprintprojectselectionsdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxproject.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxprojectmaintenancedialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxprojecttemplate.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxprojman.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxreportctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxroot.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxsavedocumentdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxsavedocumentsdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxsearch.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxsettings.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxshortcut.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxsplitwin.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxsqlstream.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxstorage.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxstorage_file.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxstorage_singlefile.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxstorage_sql.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxsymbols.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxtabctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxtextfolder.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxtextnote.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxthumbnail.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxthumbnailfolder.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxtreectrl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxtxtstrmex.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxurl.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxutils.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxvalconfig.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxwelcome.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxworkspace.h
# End Source File
# Begin Source File

SOURCE=..\..\include\pixie\pxxpmwriter.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wxsqlite3\wxsqlite3.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wxsqlite3\wxsqlite3def.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wxsqlite3\wxsqlite3dyn.h
# End Source File
# Begin Source File

SOURCE=..\..\include\wxsqlite3\wxsqlite3opt.h
# End Source File
# End Group
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\pxautosave.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxcontain.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxdialogs.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxdoctemplate.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxdocumentbehaviourdialog.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxdocview.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxfiledoc.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxfolder.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxframe.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxhtmldoc.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxhtmlfolder.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxhtmlparser.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pximage.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pximagefile.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxmediaobject.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxmodule.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxmultipledocselectiondialog.cpp
# End Source File
# Begin Source File

SOURCE=.\pxnavigator.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxnavigator_tree.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxnodeselectordialog.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxobjectstore.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxprint.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxprintprojectselectionsdialog.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxproject.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxprojectmaintenancedialog.cpp
# End Source File
# Begin Source File

SOURCE=.\pxprojecttemplate.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxprojman.cpp
# ADD BASE CPP /Yc"pixie/pxpch.h"
# ADD CPP /Yc"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxreportctrl.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxroot.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxsavedocumentdialog.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxsavedocumentsdialog.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxsearch.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxsettings.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxshortcut.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxsplitwin.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxsqlstream.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxstorage.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxstorage_file.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxstorage_singlefile.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxstorage_sql.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxtabctrl.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxtextfolder.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxtextnote.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxthumbnail.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxthumbnailfolder.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxtreectrl.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxtxtstrmex.cpp
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxurl.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxutils.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxvalconfig.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxwelcome.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxworkspace.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=.\pxxpmwriter.cpp
# ADD BASE CPP /Yu"pixie/pxpch.h"
# ADD CPP /Yu"pixie/pxpch.h"
# End Source File
# Begin Source File

SOURCE=..\wxsqlite3\sqlite3.c
# End Source File
# Begin Source File

SOURCE=..\wxsqlite3\wxsqlite3.cpp
# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\docs\pixie\notes.txt
# End Source File
# End Group
# End Target
# End Project
