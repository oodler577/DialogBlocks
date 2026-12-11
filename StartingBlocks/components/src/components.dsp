# Microsoft Developer Studio Project File - Name="components" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=components - Win32 Debug 29 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "components.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "components.mak" CFG="components - Win32 Debug 29 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "components - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "components - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "components - Win32 Debug 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "components - Win32 Release 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "components - Win32 Debug 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "components - Win32 Release 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "components - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "components___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "components___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "../.." /I "$(WXWIN28)/include" /I "$(WXWIN28)/contrib/include" /I "../include" /I "../contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\componentsudaui.lib"
# ADD LIB32 /nologo /out:"..\lib\components_wx28ud.lib"

!ELSEIF  "$(CFG)" == "components - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "components___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "components___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "$(WXWIN28)/contrib/include" /I "../include" /I "../contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\componentsuaui.lib"
# ADD LIB32 /nologo /out:"..\lib\components_wx28u.lib"

!ELSEIF  "$(CFG)" == "components - Win32 Debug 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "components___Win32_Debug_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "components___Win32_Debug_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28EnhUnicode"
# PROP Intermediate_Dir "Debug28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "../.." /I "$(WXWIN28)/include" /I "../include" /I "../contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "../.." /I "$(WXWIN28ENH)/include" /I "../include" /I "../contrib/include" /I "$(STARTINGBLOCKS)/components/richtext/include" /I "$(WXWIN28ENH)\contrib\include" /D wxHAVE_RICHTEXT_FIELDS=1 /D wxHAVE_RICHTEXT2=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\components_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\lib\components_wx28Enhud.lib"

!ELSEIF  "$(CFG)" == "components - Win32 Release 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "components___Win32_Release_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "components___Win32_Release_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28EnhUnicode"
# PROP Intermediate_Dir "Release28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /I "../contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../include" /I "../contrib/include" /I "$(STARTINGBLOCKS)/components/richtext/include" /I "$(WXWIN28ENH)\contrib\include" /D wxHAVE_RICHTEXT_FIELDS=1 /D wxHAVE_RICHTEXT2=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\components_wx28u.lib"
# ADD LIB32 /nologo /out:"..\lib\components_wx28Enhu.lib"

!ELSEIF  "$(CFG)" == "components - Win32 Debug 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "components___Win32_Debug_29_Unicode"
# PROP BASE Intermediate_Dir "components___Win32_Debug_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug29Unicode"
# PROP Intermediate_Dir "Debug29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "../.." /I "$(WXWIN28)/include" /I "../include" /I "../contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN29)/lib/vc_lib/mswud" /I "../.." /I "$(WXWIN29)/include" /I "../include" /I "." /D wxHAVE_RICHTEXT2=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\components_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\lib\components_wx29ud.lib"

!ELSEIF  "$(CFG)" == "components - Win32 Release 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "components___Win32_Release_29_Unicode"
# PROP BASE Intermediate_Dir "components___Win32_Release_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release29Unicode"
# PROP Intermediate_Dir "Release29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /I "../contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN29)/lib/vc_lib/mswu" /I "$(WXWIN29)/include" /I "../include" /I "." /D wxHAVE_RICHTEXT2=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"pch/pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\components_wx28u.lib"
# ADD LIB32 /nologo /out:"..\lib\components_wx29u.lib"

!ENDIF 

# Begin Target

# Name "components - Win32 Debug 28 Unicode"
# Name "components - Win32 Release 28 Unicode"
# Name "components - Win32 Debug 28 Enh Unicode"
# Name "components - Win32 Release 28 Enh Unicode"
# Name "components - Win32 Debug 29 Unicode"
# Name "components - Win32 Release 29 Unicode"
# Begin Group "Command Editor"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\commandeditor\commandeditor.cpp
# End Source File
# Begin Source File

SOURCE=..\include\commandeditor\commandeditor.h
# End Source File
# Begin Source File

SOURCE=.\commandeditor\commandeditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\commandeditor\commandeditordialog.h
# End Source File
# Begin Source File

SOURCE=.\commandeditor\commandeditorpanel.cpp
# End Source File
# Begin Source File

SOURCE=..\include\commandeditor\commandeditorpanel.h
# End Source File
# Begin Source File

SOURCE=.\commandeditor\commandeditortypedialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\commandeditor\commandeditortypedialog.h
# End Source File
# Begin Source File

SOURCE=.\commandeditor\mimetypedb.cpp
# End Source File
# Begin Source File

SOURCE=..\include\commandeditor\mimetypedb.h
# End Source File
# Begin Source File

SOURCE=.\commandeditor\mimetypedbeditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\commandeditor\mimetypedbeditordialog.h
# End Source File
# End Group
# Begin Group " UI Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\uiutils\advancedsettings.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\advancedsettings.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\bmpbuttonminimal.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\bmpbuttonminimal.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\calendarctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\calendarctrl.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\checktreectrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\checktreectrl.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\clipview.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\clipview.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\colourswatch.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\colourswatch.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\datedialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\datedialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\dockcontainer.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\dockcontainer.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\dropshadow.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\dropshadow.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\editorcontainer.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\editorcontainer.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\externalcontrollerbook.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\externalcontrollerbook.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\filesaveproblemdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\filesaveproblemdialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\fontctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\fontctrl.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\htmlaboutdlg.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\htmlaboutdlg.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\htmlhelpprovider.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\htmlhelpprovider.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\htmlinfodialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\htmlinfodialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\htmltipdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\htmltipdialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\htmltipwindow.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\htmltipwindow.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\htmlwindowenh.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\htmlwindowenh.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\imageviewer.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\imageviewer.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\ledctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\ledctrl.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\messageboxex.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\messageboxex.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\multiplechoicedlg.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\multiplechoicedlg.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\picturebrowser.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\picturebrowser.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\progressnotifier.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\progressnotifier.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\scrollingdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\scrollingdialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\scrollingwizard.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\scrollingwizard.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\switcherdlg.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\switcherdlg.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\tageditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\tageditordialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\tags.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\tags.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\tagtypeeditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\tagtypeeditordialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\tbarsmpl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\tbarsmpl.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\textanddescriptiondialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\textanddescriptiondialog.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\timerctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\timerctrl.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\toolstrip.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\toolstrip.h
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\uicustomization.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\uitheme.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\uitheme.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\uiutils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\uiutils.h
# End Source File
# Begin Source File

SOURCE=.\uiutils\widgets.cpp
# End Source File
# Begin Source File

SOURCE=..\include\uiutils\widgets.h
# End Source File
# End Group
# Begin Group "Toolbar Customisation"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\toolbarcust\toolbarcust.cpp
# End Source File
# Begin Source File

SOURCE=..\include\toolbarcust\toolbarcust.h
# End Source File
# Begin Source File

SOURCE=.\toolbarcust\toolbarcustdlg.cpp
# End Source File
# Begin Source File

SOURCE=..\include\toolbarcust\toolbarcustdlg.h
# End Source File
# End Group
# Begin Group "Image Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\imageutils\imageblock.cpp
# End Source File
# Begin Source File

SOURCE=..\include\imageutils\imageblock.h
# End Source File
# Begin Source File

SOURCE=.\imageutils\imagecache.cpp
# End Source File
# Begin Source File

SOURCE=..\include\imageutils\imagecache.h
# End Source File
# Begin Source File

SOURCE=.\imageutils\imageutils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\imageutils\imageutils.h
# End Source File
# Begin Source File

SOURCE=.\imageutils\imagevalidator.cpp
# End Source File
# Begin Source File

SOURCE=..\include\imageutils\imagevalidator.h
# End Source File
# Begin Source File

SOURCE=.\imageutils\imagxbm.cpp
# End Source File
# Begin Source File

SOURCE=..\include\imageutils\imagxbm.h
# End Source File
# Begin Source File

SOURCE=.\imageutils\xpmwriter.cpp
# End Source File
# Begin Source File

SOURCE=..\include\imageutils\xpmwriter.h
# End Source File
# End Group
# Begin Group "Variant Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\variantutils\valgenvariant.cpp
# End Source File
# Begin Source File

SOURCE=..\include\variantutils\valgenvariant.h
# End Source File
# Begin Source File

SOURCE=.\variantutils\varianthandlers.cpp
# End Source File
# Begin Source File

SOURCE=..\include\variantutils\varianthandlers.h
# End Source File
# Begin Source File

SOURCE=.\variantutils\variantimage.cpp
# End Source File
# Begin Source File

SOURCE=..\include\variantutils\variantimage.h
# End Source File
# Begin Source File

SOURCE=.\variantutils\variantpropertyobj.cpp
# End Source File
# Begin Source File

SOURCE=..\include\variantutils\variantpropertyobj.h
# End Source File
# Begin Source File

SOURCE=.\variantutils\variantref.cpp
# End Source File
# Begin Source File

SOURCE=..\include\variantutils\variantref.h
# End Source File
# Begin Source File

SOURCE=..\include\variantutils\variantstream.h
# End Source File
# Begin Source File

SOURCE=.\variantutils\variantutils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\variantutils\variantutils.h
# End Source File
# End Group
# Begin Group "File Browser"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\filebrowser\browseimage.cpp
# End Source File
# Begin Source File

SOURCE=..\include\filebrowser\browseimage.h
# End Source File
# Begin Source File

SOURCE=.\filebrowser\browser.cpp
# End Source File
# Begin Source File

SOURCE=..\include\filebrowser\browser.h
# End Source File
# End Group
# Begin Group "Thumbnail Control"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\thumbnail\cachedimagebrowser.cpp
# End Source File
# Begin Source File

SOURCE=..\include\thumbnail\cachedimagebrowser.h
# End Source File
# Begin Source File

SOURCE=.\thumbnail\cachedthumbnailctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\thumbnail\cachedthumbnailctrl.h
# End Source File
# Begin Source File

SOURCE=.\thumbnail\thumbnailctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\thumbnail\thumbnailctrl.h
# End Source File
# Begin Source File

SOURCE=.\thumbnail\thumbnaildlg.cpp
# End Source File
# Begin Source File

SOURCE=..\include\thumbnail\thumbnaildlg.h
# End Source File
# End Group
# Begin Group "Epub Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\epubutils\epub_basicbookpanel.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_basicbookpanel.h
# End Source File
# Begin Source File

SOURCE=.\epubutils\epub_custommetadatadialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_custommetadatadialog.h
# End Source File
# Begin Source File

SOURCE=.\epubutils\epub_editor.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_editor.h
# End Source File
# Begin Source File

SOURCE=.\epubutils\epub_editorpanel.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_editorpanel.h
# End Source File
# Begin Source File

SOURCE=.\epubutils\epub_elementeditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_elementeditordialog.h
# End Source File
# Begin Source File

SOURCE=.\epubutils\epub_keywords.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_keywords.h
# End Source File
# Begin Source File

SOURCE=.\epubutils\epub_property.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_property.h
# End Source File
# Begin Source File

SOURCE=.\epubutils\epub_utils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\epubutils\epub_utils.h
# End Source File
# End Group
# Begin Group "File Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\fileutils\fileutils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\fileutils\fileutils.h
# End Source File
# End Group
# Begin Group "Data Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\datautils\appresources.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\appresources.h
# End Source File
# Begin Source File

SOURCE=.\datautils\datautils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\datautils.h
# End Source File
# Begin Source File

SOURCE=.\datautils\docselection.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\docselection.h
# End Source File
# Begin Source File

SOURCE=.\datautils\floatvalidator.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\floatvalidator.h
# End Source File
# Begin Source File

SOURCE=.\datautils\htmlformatter.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\htmlformatter.h
# End Source File
# Begin Source File

SOURCE=.\datautils\keyword_provider.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\keyword_provider.h
# End Source File
# Begin Source File

SOURCE=.\datautils\macrostore.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\macrostore.h
# End Source File
# Begin Source File

SOURCE=.\datautils\sourcefileprocessor.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\sourcefileprocessor.h
# End Source File
# Begin Source File

SOURCE=.\datautils\stringtable.cpp
# End Source File
# Begin Source File

SOURCE=..\include\datautils\stringtable.h
# End Source File
# End Group
# Begin Group "XML Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\xmlutils\htmlparser.cpp
# End Source File
# Begin Source File

SOURCE=..\include\xmlutils\htmlparser.h
# End Source File
# Begin Source File

SOURCE=.\xmlutils\xmlparser.cpp
# End Source File
# Begin Source File

SOURCE=..\include\xmlutils\xmlparser.h
# End Source File
# End Group
# Begin Group "Rich Text Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\richtextutils\indexentrydialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\indexentrydialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\inserturldialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\inserturldialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextautoreplace.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextautoreplace.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextautoreplaceeditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextautoreplaceeditordialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextautostyles.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextautostyles.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextbookmarkdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextbookmarkdialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextbufmanip.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextbufmanip.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextcontainer.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextcontainer.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextcontents.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextcontents.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextdocument.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextdocument.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextdocx.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextdocx.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtexteditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtexteditordialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextfindreplacestyledialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextfindreplacestyledialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextfootnotes.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextfootnotes.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtexthruledialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtexthruledialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtexthtml_adv.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtexthtml_adv.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtexthtmlobject.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtexthtmlobject.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtexthtmlpropertiesdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtexthtmlpropertiesdialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextimageobject.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextimageobject.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextimagepropertiesdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextimagepropertiesdialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextindexobject.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextindexobject.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextmediaobject.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextmediaobject.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextmediapropertiesdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextmediapropertiesdialog.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextmiscobjects.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextmiscobjects.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextodt.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextodt.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextodtimport.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextodtimport.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextpicturepage.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextpicturepage.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextproject.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextproject.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextproperties.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextproperties.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextspecial.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextspecial.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextstylesheetdb.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextstylesheetdb.h
# End Source File
# Begin Source File

SOURCE=.\richtextutils\richtextutils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\richtextutils\richtextutils.h
# End Source File
# End Group
# Begin Group "Shareware Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\shareware\md5.cpp
# SUBTRACT CPP /YX /Yc /Yu
# End Source File
# Begin Source File

SOURCE=..\include\shareware\md5.h
# End Source File
# Begin Source File

SOURCE=.\shareware\shareware.cpp
# End Source File
# Begin Source File

SOURCE=..\include\shareware\shareware.h
# End Source File
# End Group
# Begin Group "Search Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\search\globalsearchdlg.cpp
# End Source File
# Begin Source File

SOURCE=..\include\search\globalsearchdlg.h
# End Source File
# End Group
# Begin Group "Web Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\web\IEHtmlWin.cpp
# End Source File
# Begin Source File

SOURCE=..\include\web\IEHtmlWin.h
# End Source File
# Begin Source File

SOURCE=.\web\webbrowser.cpp
# End Source File
# Begin Source File

SOURCE=..\include\web\webbrowser.h
# End Source File
# Begin Source File

SOURCE=.\web\wxactivex.cpp
# End Source File
# Begin Source File

SOURCE=..\include\web\wxactivex.h
# End Source File
# End Group
# Begin Group "Property Editor Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\propertyeditor\propertyeditor.cpp
# End Source File
# Begin Source File

SOURCE=..\include\propertyeditor\propertyeditor.h
# End Source File
# Begin Source File

SOURCE=.\propertyeditor\propgridextra.cpp
# End Source File
# Begin Source File

SOURCE=..\include\propertyeditor\propgridextra.h
# End Source File
# Begin Source File

SOURCE=.\propertyeditor\wbproperty.cpp
# End Source File
# Begin Source File

SOURCE=..\include\propertyeditor\wbproperty.h
# End Source File
# End Group
# Begin Group "Internet Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\internet\download.cpp
# End Source File
# Begin Source File

SOURCE=..\include\internet\download.h
# End Source File
# Begin Source File

SOURCE=.\internet\rssutils.cpp
# End Source File
# Begin Source File

SOURCE=..\include\internet\rssutils.h
# End Source File
# Begin Source File

SOURCE=.\internet\smapi.cpp
# End Source File
# Begin Source File

SOURCE=..\include\internet\smapi.h
# End Source File
# End Group
# Begin Group "Update Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\update\downloadselectiondlg.cpp
# End Source File
# Begin Source File

SOURCE=..\include\update\downloadselectiondlg.h
# End Source File
# Begin Source File

SOURCE=.\update\installation.cpp
# End Source File
# Begin Source File

SOURCE=..\include\update\installation.h
# End Source File
# End Group
# Begin Group "Debugging Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\debugging\debugreport.cpp
# End Source File
# Begin Source File

SOURCE=..\include\debugging\debugreport.h
# End Source File
# End Group
# Begin Group "Language Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\language\applocale.cpp
# End Source File
# Begin Source File

SOURCE=..\include\language\applocale.h
# End Source File
# Begin Source File

SOURCE=.\language\encodings.cpp
# End Source File
# Begin Source File

SOURCE=..\include\language\encodings.h
# End Source File
# End Group
# Begin Group "PCH Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\pch\pch.cpp
# ADD CPP /Yc"pch/pch.h"
# End Source File
# End Group
# Begin Group "Cover Designer"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\coverdesigner\coverdesigndialog.cpp
# ADD CPP /Yu"coverdesigner/cdprec.h"
# End Source File
# Begin Source File

SOURCE=..\include\coverdesigner\coverdesigndialog.h
# End Source File
# Begin Source File

SOURCE=.\coverdesigner\coverdesigner.cpp
# ADD CPP /Yu"coverdesigner/cdprec.h"
# End Source File
# Begin Source File

SOURCE=..\include\coverdesigner\coverdesigner.h
# End Source File
# Begin Source File

SOURCE=.\coverdesigner\coverdesignerpanel.cpp
# ADD CPP /Yu"coverdesigner/cdprec.h"
# End Source File
# Begin Source File

SOURCE=..\include\coverdesigner\coverdesignerpanel.h
# End Source File
# Begin Source File

SOURCE=.\coverdesigner\coverdesignexportdialog.cpp
# ADD CPP /Yu"coverdesigner/cdprec.h"
# End Source File
# Begin Source File

SOURCE=..\include\coverdesigner\coverdesignexportdialog.h
# End Source File
# Begin Source File

SOURCE=.\coverdesigner\coverdesignviewer.cpp
# ADD CPP /Yu"coverdesigner/cdprec.h"
# End Source File
# Begin Source File

SOURCE=..\include\coverdesigner\coverdesignviewer.h
# End Source File
# Begin Source File

SOURCE=.\coverdesigner\designthumbnaildialog.cpp
# ADD CPP /Yu"coverdesigner/cdprec.h"
# End Source File
# Begin Source File

SOURCE=..\include\coverdesigner\designthumbnaildialog.h
# End Source File
# End Group
# Begin Group "Shortcuts"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\shortcuts\shortcuteditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\shortcuts\shortcuteditordialog.h
# End Source File
# Begin Source File

SOURCE=.\shortcuts\shortcuteditorpanel.cpp
# End Source File
# Begin Source File

SOURCE=..\include\shortcuts\shortcuteditorpanel.h
# End Source File
# Begin Source File

SOURCE=.\shortcuts\shortcutitemeditordialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\shortcuts\shortcutitemeditordialog.h
# End Source File
# Begin Source File

SOURCE=.\shortcuts\shortcuts.cpp
# End Source File
# Begin Source File

SOURCE=..\include\shortcuts\shortcuts.h
# End Source File
# End Group
# Begin Group "Pinboard"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\pinboard\imageshapepropertiesdialog.cpp
# End Source File
# Begin Source File

SOURCE=..\include\pinboard\imageshapepropertiesdialog.h
# End Source File
# Begin Source File

SOURCE=.\pinboard\pinboardctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\include\pinboard\pinboardctrl.h
# End Source File
# Begin Source File

SOURCE=.\pinboard\pinboarddata.cpp
# End Source File
# Begin Source File

SOURCE=..\include\pinboard\pinboarddata.h
# End Source File
# Begin Source File

SOURCE=.\pinboard\pinboardimage.cpp
# End Source File
# Begin Source File

SOURCE=..\include\pinboard\pinboardimage.h
# End Source File
# Begin Source File

SOURCE=.\pinboard\pinboardrichtext.cpp
# End Source File
# Begin Source File

SOURCE=..\include\pinboard\pinboardrichtext.h
# End Source File
# Begin Source File

SOURCE=.\pinboard\pinboardshapes.cpp
# End Source File
# Begin Source File

SOURCE=..\include\pinboard\pinboardshapes.h
# End Source File
# End Group
# Begin Group "Code Editor"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\codeeditor\codeeditor.cpp
# End Source File
# Begin Source File

SOURCE=..\include\codeeditor\codeeditor.h
# End Source File
# Begin Source File

SOURCE=.\codeeditor\codeeditorsettingspanel.cpp
# End Source File
# Begin Source File

SOURCE=..\include\codeeditor\codeeditorsettingspanel.h
# End Source File
# End Group
# End Target
# End Project
