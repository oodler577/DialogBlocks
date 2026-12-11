#
# File:		Makefile for DialogBlocks
# Author:	Julian Smart
# Created:	2002.05.12
# Updated:	
# Copyright:	(c) Julian Smart
#
# To make absolutely everything:
#
# % mkdir /tmp/db-build
# % cd /tmp/db-build
# % make -f $(SBDIR)/apps/dialogblocks/src/Makefile WXDIR=$(WXDIR) WXBUILDDIR=$(WXBUILDDIR) SBDIR=$(SBDIR) LEVEL=debug full
#
# To make just DialogBlocks:
#
# % make ... LEVEL=debug dialogblocks
#
# To make wxWindows library:
#
# % make ... LEVEL=debug wx
#
# The result will be subdirectories under your /tmp/db-build (or other specified
# directory) containing:
#
# dialogblocks-build-debug/
# wxwin-build-debug/
#
# To make a release version, specify LEVEL=release instead of LEVEL=debug.
# To specify GTK+ version, pass e.g. GTKVERSION=2
# To make a distribution for a particular Linux distro, pass e.g. DISTRO=--suse
#

APPNAME=dialogblocks
WXVER=2.8

ifeq "$(WXVER)" "3.1"
# For distinguishing the wxWidgets build folder
WXVERSION=31
endif

top_srcdir = $(WXDIR)
top_builddir = wxwin-build-$(LEVEL)$(BUILD)
program_dir = 
LIBDIRNAME = $(top_builddir)/lib

# Current (build) directory
CURRDIR = $(shell pwd)
BUILDDIR=$(CURRDIR)

MMD=-MMD
PNGBUILD=sys
ZLIBBUILD=sys
JPEGBUILD=builtin
CC=gcc
CXX=g++
LD=ld
USE_UNICODE=1
GTKVERSION=2
PCHAVAILABLE=1
CONFIGURECXXFLAGS=-ffunction-sections -fdata-sections
APPEXTRACXXFLAGS=-ffunction-sections -fdata-sections
OPTIMIZELINKFLAGS=-Wl,--gc-section
CONFIGUREARCHFLAGS=
UNICODECONFIGURE=--enable-unicode
MEDIACTRLFLAGS=--disable-mediactrl
SUPPLIB=-lsupc++

# To use max warning suppression
RECENTGCC=0

ifeq "$(WXVER)" "3.1"
NOISEREDUCTION=-Wno-unused-local-typedefs -Wno-address -Wno-deprecated-declarations -Wno-c++11-extensions
else
# Older compilers on Linux don't like the above warning flags
ifeq "$(RECENTGCC)" "1"
NOISEREDUCTION=-Wno-unused-local-typedefs -Wno-address -Wno-deprecated-declarations
else
NOISEREDUCTION=-Wno-deprecated-declarations
endif
endif

ifeq "$(WXVER)" "3.1"
LIBSMODULES=all
LIBSCINTILLA=${top_builddir}/lib/libwxscintilla$(DEBUGSUFFIX)-$(WXVER).a
STCMAKE=
else
ifneq "$(PLATFORM)" "mac"
LIBSMODULES=std richtext stc xrc
else
LIBSMODULES=std richtext media stc xrc
endif
STCMAKE=; cd contrib/src/stc; make
endif

#APPEXTRALIBSBASE=${top_builddir}/lib/libwx_$(WXTOOLKIT)$(GTKVERSION)$(WXDEBUGSUFFIX)_stc-$(WXVER).a $(LIBSCINTILLA) ${top_builddir}/lib/libwx_$(WXTOOLKIT)$(GTKVERSION)$(WXDEBUGSUFFIX)_xrc-$(WXVER).a

PROGRAM=$(APPNAME)-build-$(LEVEL)$(BUILD)/$(APPNAME)
PCHDEPENDENCIES=

DISABLEWXFEATURES=
STDSTRING=--disable-std_string
CXXFLAGS = $(ARCHFLAGS) `$(WXBUILDDIR)/wx-config --inplace --prefix=$(WXDIR) --exec-prefix=$(WXBUILDDIR) --cxxflags ` $(APPEXTRACXXFLAGS)
CFLAGS = $(ARCHFLAGS) `$(WXBUILDDIR)/wx-config --inplace --prefix=$(WXDIR) --exec-prefix=$(WXBUILDDIR) --cflags `

# Not sure if we need these
#APPEXTRALIBS=$(APPEXTRALIBSBASE) ${top_builddir}/lib/libwx_$(WXTOOLKIT)$(GTKVERSION)$(WXDEBUGSUFFIX)_aui-$(WXVER).a ${top_builddir}/lib/libwx_$(WXTOOLKIT)$(GTKVERSION)$(WXDEBUGSUFFIX)_richtext-$(WXVER).a ${top_builddir}/lib/libwx_$(WXTOOLKIT)$(GTKVERSION)$(WXDEBUGSUFFIX)_media-$(WXVER).a

APPEXTRALIBS=$(SUPPLIB) $(APPEXTRALIBSBASE)

# ===== START MAC =====

ifeq "$(PLATFORM)" "mac"

# Allow SDK to be passed to makefile, or use this as a default.
ifeq "$(INTELMACOSSDK)" ""
    INTELMACOSSDK=/Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX10.9.sdk
endif
LIBICONVFLAGS=--with-libiconv-prefix=/Developer/SDKs/MacOSX10.4u.sdk/usr 
MACEXTRADEFS=-I/Developer/Headers/FlatCarbon
MMD=
GTKVERSION=
CONFIGURECXXFLAGS=
APPEXTRACXXFLAGS=
OPTIMIZELINKFLAGS=
#ifneq "$(WXVER)" "3.1"
#MEDIACTRLFLAGS=--enable-mediactrl
#LIBSMODULES=std media richtext stc xrc
#endif

# Use a more recent SDK if we're on wxWidgets 3.1
ifeq "$(WXVER)" "3.1"
PLATFORMFLAGS=--with-osx_cocoa --without-liblzma
MACEXTRADEFS=
SUPPLIB=
STDSTRING=--enable-std_string
MEDIACTRLFLAGS=--disable-mediactrl
# 2020-11-14: needed by wxWidgets 3.1.4 with new SDK
ZLIBBUILD=builtin
else
SUPPLIB=-shared-libgcc -lstdc++
MEDIACTRLFLAGS=--enable-mediactrl
endif

# PCH only unavailable if:
# (a) compiling with Universal
# (b) compiling with PPC
# See also http://stackoverflow.com/questions/1757509/precompiled-headers-and-compiling-universal-objects-on-osx

MACFLAGS=--disable-webkit 

##### INTEL #####

ifeq "$(PROCESSOR)" "intel"

ARCHFLAGS=-arch i386 -isysroot $(MACOSSDK)
CONFIGUREARCHFLAGS=-arch i386
EXTRALINKFLAGS=-arch i386

ifeq "$(WXVER)" "3.1"
MACOSSDK=$(INTELMACOSSDK)
MACEXTRADEFS=-I$(MACOSSDK)/System/Library/Frameworks/ApplicationServices.framework/Versions/A/Frameworks/SpeechSynthesis.framework/Versions/A/Headers
ARCHFLAGS=-arch x86_64 -isysroot $(MACOSSDK)
CONFIGUREARCHFLAGS=-arch x86_64
EXTRALINKFLAGS=-arch x86_64
LIBICONVFLAGS=--with-libiconv-prefix=$(MACOSSDK)/usr 
MACFLAGS=--with-macosx-version-min=10.10 --with-macosx-sdk=$(MACOSSDK) --with-expat=builtin
else
MACOSSDK=/Developer/SDKs/MacOSX10.6.sdk
MACEXTRADEFS=-I/usr/include -I/Developer/Headers/FlatCarbon
CC=gcc-4.2
CXX=g++-4.2
LD=gcc-4.2
LIBICONVFLAGS=--with-libiconv-prefix=$(MACOSSDK)/usr 
MACFLAGS=--with-macosx-version-min=10.6 --with-macosx-sdk=$(MACOSSDK) --with-expat=builtin
endif
endif

##### Intel - latest version of wxWidgets #####

ifeq "$(PROCESSOR)" "intel-latest"

ARCHFLAGS=-arch i386 -isysroot $(MACOSSDK)
CONFIGUREARCHFLAGS=-arch i386
EXTRALINKFLAGS=-arch i386

MACOSSDK=$(INTELMACOSSDK)
MACEXTRADEFS=-I$(MACOSSDK)/System/Library/Frameworks/ApplicationServices.framework/Versions/A/Frameworks/SpeechSynthesis.framework/Versions/A/Headers
ARCHFLAGS=-arch x86_64 -isysroot $(MACOSSDK)
CONFIGUREARCHFLAGS=-arch x86_64
EXTRALINKFLAGS=-arch x86_64
LIBICONVFLAGS=--with-libiconv-prefix=$(MACOSSDK)/usr 
MACFLAGS=--with-macosx-version-min=10.10 --with-macosx-sdk=$(MACOSSDK) --with-expat=builtin
endif

##### ARM64 #####

ifeq "$(PROCESSOR)" "arm"

MACOSSDK=$(INTELMACOSSDK)
ARCHFLAGS=-arch arm64 -isysroot $(MACOSSDK)
CONFIGUREARCHFLAGS=-arch arm64
EXTRALINKFLAGS=-arch arm64
MACEXTRADEFS=-I$(MACOSSDK)/System/Library/Frameworks/ApplicationServices.framework/Versions/A/Frameworks/SpeechSynthesis.framework/Versions/A/Headers
LIBICONVFLAGS=--with-libiconv-prefix=$(MACOSSDK)/usr 
MACFLAGS=--with-macosx-version-min=10.10 --with-macosx-sdk=$(MACOSSDK) --with-expat=builtin

endif

##### Intel + ARM64 #####

ifeq "$(PROCESSOR)" "intel-arm"

MACOSSDK=$(INTELMACOSSDK)
ARCHFLAGS=-arch x86_64 -arch arm64 -isysroot $(MACOSSDK)
CONFIGUREARCHFLAGS=-arch x86_64 -arch arm64
EXTRALINKFLAGS=-arch x86_64 -arch arm64
MACEXTRADEFS=-I$(MACOSSDK)/System/Library/Frameworks/ApplicationServices.framework/Versions/A/Frameworks/SpeechSynthesis.framework/Versions/A/Headers
LIBICONVFLAGS=--with-libiconv-prefix=$(MACOSSDK)/usr 
MACFLAGS=--with-macosx-version-min=10.10 --with-macosx-sdk=$(MACOSSDK) --with-expat=builtin --enable-universal_binary=x86_64,arm64
PCHAVAILABLE=0

endif

##### POWERPC #####

ifeq "$(PROCESSOR)" "powerpc"
LIBICONVFLAGS=--with-libiconv-prefix=/Developer/SDKs/MacOSX10.4u.sdk/usr 
MACFLAGS=--with-macosx-version-min=10.3 --with-macosx-sdk=/Developer/SDKs/MacOSX10.4u.sdk --disable-webkit --host=powerpc-apple-darwin8 --target=powerpc-apple-darwin8
ARCHFLAGS=-arch ppc -isysroot /Developer/SDKs/MacOSX10.4u.sdk
CONFIGUREARCHFLAGS=-arch ppc
EXTRALINKFLAGS=-arch ppc
PCHAVAILABLE=0
CC=gcc-4.0
CXX=g++-4.0
LD=gcc-4.0
endif

##### UNIVERSAL #####

ifeq "$(PROCESSOR)" "universal"
MACFLAGS=--disable-webkit --enable-universal_binary --with-macosx-version-min=10.3
LIBICONVFLAGS=--with-libiconv-prefix=/Developer/SDKs/MacOSX10.4u.sdk/usr 
ARCHFLAGS=-arch ppc -arch i386 -isysroot /Developer/SDKs/MacOSX10.4u.sdk
PCHAVAILABLE=0
CC=gcc-4.0
CXX=g++-4.0
LD=gcc
endif

PNGBUILD=builtin
SETFILE = /Developer/Tools/SetFile
BUNDLE=$(APPNAME)_bundle

endif

# ===== END MAC =====

# Debian-specific stuff
ifeq "$(PLATFORM)" "linux-debian"
# Used to be builtin but didn't work on e.g. Kubuntu
PNGBUILD=sys
# -lX11 needed for compiling on Ubuntu 17.10
SUPPLIB=-lsupc++ -lX11
endif

# Mint-specific stuff
ifeq "$(PLATFORM)" "linux-mint"
PNGBUILD=sys
endif

# OpenSuse-specific stuff
ifeq "$(PLATFORM)" "linux-opensuse"
PNGBUILD=sys
SUPPLIB=-lsupc++ -lX11
endif

# FreeBSD-specific stuff
ifeq "$(PLATFORM)" "freebsd"
SUPPLIB=-lstdc++
PNGBUILD=sys
endif
ifeq "$(PLATFORM)" "freebsd-7.0"
SUPPLIB=-lstdc++
PNGBUILD=sys
endif

# 3.1 uses libpng 1.4 which can conflict with themes,
# so for now use system lib. Later, integrate old libpng
# from 2.8 into 3.1 so we can continue to link statically.
ifeq "$(WXVER)" "3.1"
ifneq "$(PLATFORM)" "mac"
PNGBUILD=sys
endif
endif

# Where the libraries have been built
# Actually, no, see definition below
#WXBUILDDIR=$(BUILDDIR)/wxwin$(WXVERSION)-build-$(LEVEL)$(BUILD)
ARCHITECTURE=$(shell arch)

ifeq "$(ARCHITECTURE)" "i686"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "i86pc"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "x86_64"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "freebsd"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "i486"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "i386"
WXTOOLKIT=mac
ifeq "$(WXVER)" "3.1"
WXTOOLKIT=osx_cocoa
endif
endif

ifeq "$(WXTOOLKIT)" ""
WXTOOLKIT=gtk
endif

ifeq "$(WXTOOLKIT)" "gtk"
GNOMEPRINT=--with-gnomeprint
endif

# blank, d, u, ud
WXDEBUGSUFFIX=

ifeq (debug,$(findstring debug,$(LEVEL)))
### DEBUG
ifeq "$(WXVER)" "3.1"
# Important to match these options
COMPILEROPTIONS=-ggdb -O0 $(MMD) -Wall -Wno-overloaded-virtual -Wno-write-strings -fno-common $(NOISEREDUCTION)
else
COMPILEROPTIONS=-ggdb -O0 $(MMD) -Wall -Wno-overloaded-virtual -Wno-write-strings -fno-strict-aliasing $(NOISEREDUCTION)
endif
WXDEBUGFLAGS=--enable-debug --enable-debug_gdb --enable-debug_cntxt

ifeq "$(WXVER)" "3.1"
  WXDEBUGSUFFIX=u
else
  WXDEBUGSUFFIX=ud
endif
else
### RELEASE
ifeq "$(WXVER)" "3.1"
# Important to match these options
  COMPILEROPTIONS=-O1 $(MMD) -Wall -Wno-overloaded-virtual -Wno-write-strings -fno-common $(NOISEREDUCTION)
else
  # Compiler seems to generate incorrect code on Ubuntu 17.10 so
  # use -O0 for now
  COMPILEROPTIONS=-O0 $(MMD) -Wall -Wno-overloaded-virtual -Wno-write-strings -fno-common $(NOISEREDUCTION)
  #COMPILEROPTIONS=-O1 $(MMD) -Wall -Wno-overloaded-virtual -Wno-write-strings -fno-strict-aliasing $(NOISEREDUCTION)
endif
  WXDEBUGFLAGS=--disable-debug
  WXDEBUGSUFFIX=u
endif

CONFIGURECOMPILERFLAGS=CC=$(CC) CXX=$(CXX) LD=$(LD) CFLAGS='$(CONFIGUREARCHFLAGS)' CPPFLAGS='$(CONFIGUREARCHFLAGS)' LDFLAGS='$(CONFIGUREARCHFLAGS)' OBJCFLAGS='$(CONFIGUREARCHFLAGS)' OBJCXXFLAGS='$(CONFIGUREARCHFLAGS)' CFLAGS='$(CONFIGUREARCHFLAGS)'

ifeq "$(WXVER)" "3.1"
ifeq "$(PLATFORM)" "mac"
CONFIGURECOMPILERFLAGS=
endif
endif

# StartingBlocks source hierarchy
# You have to specify this when invoking make.
SBDIR=You_should_override_the_SBDIR_variable

# Guidelib dir
# You have to specify this when invoking make.
GUIDELIBDIR=You_should_override_the_GUIDELIBDIR_variable

# DialogBlocks directory
DBDIR=$(SBDIR)/apps/dialogblocks

# DialogBlocks source directory
DBSRCDIR=$(DBDIR)/src

# DialogBlocks include directory
DBINCDIR=$(DBDIR)/src

# DialogBlocks build directory
DBBUILDDIR=$(BUILDDIR)/dialogblocks-build-$(LEVEL)$(BUILD)
APPDIR=$(DBDIR)
APPVER=$(shell /tmp/appver)
APPSRCDIR=$(APPDIR)/src
WXBUILDDIR=$(top_builddir)

# Components directory
COMPONENTSDIR=$(SBDIR)/components

# Component source directory
COMPSRCDIR=$(SBDIR)/components/src

# Component include directory
COMPINCDIR=$(SBDIR)/components/include

# Utils source directory
UTILSDIR=$(SBDIR)/components/utils/src

# Various application-specific 3.1 options
ifeq "$(WXVER)" "3.1"
# wxPropertyGrid include directory.
# Don't include if on 3.1 or above
PROPGRIDINCDIR=.
PROPGRID=
# --gc-section flag is unrecognized by ld on Mac, at least for gcc 4.2.1
ifeq "$(PLATFORM)" "mac"
APPEXTRACXXFLAGS=-DwxHAVE_RICHTEXT2=1 -Wno-deprecated-declarations $(NOISEREDUCTION)
OPTIMIZELINKFLAGS=
#Q: why did we remove --disable-utf8?
DISABLEWXFEATURES=--disable-compat28
else
APPEXTRACXXFLAGS=-DwxHAVE_RICHTEXT2=1 -ffunction-sections -fdata-sections -Wno-deprecated-declarations $(NOISEREDUCTION)
endif

else
# wxWidgets 2.8
# wxPropertyGrid source directory
PROPGRIDDIR=$(SBDIR)/components/contrib/src/propgrid

# wxPropertyGrid include directory
PROPGRIDINCDIR=$(SBDIR)/components/contrib/include

PROPGRID= \
 $(DBBUILDDIR)/advprops.o \
 $(DBBUILDDIR)/editors.o \
 $(DBBUILDDIR)/extras.o \
 $(DBBUILDDIR)/manager.o \
 $(DBBUILDDIR)/odcombo.o \
 $(DBBUILDDIR)/propgrid.o \
 $(DBBUILDDIR)/props.o

endif

# Extra includes
APPEXTRADEFS= \
  -I$(SBDIR)/components/include \
  -I$(DBBUILDDIR) \
  -I$(WXDIR)/contrib/include \
  -I$(UTILSDIR) \
  -I$(DBSRCDIR) \
  -I$(DBDIR)/include \
  -I$(GUIDELIBDIR)/include \
  -I$(PROPGRIDINCDIR) \
  $(COMPILEROPTIONS)

ifeq "$(PCHAVAILABLE)" "1"
PCHDEPENDENCIES=\
 $(DBSRCDIR)/dbprec.h.gch \
 $(GUIDELIBDIR)/include/guide/pmpch.h.gch \
 $(COMPINCDIR)/pch/pch.h.gch \
 $(WXDIR)/include/wx/wxprec.h.gch
endif

ARCHITECTURE=$(shell arch)
ifeq "$(ARCHITECTURE)" ""
ARCHITECTURE=freebsd
endif

# blank, d, u, ud
WXDEBUGSUFFIX=

ifeq (debug,$(findstring debug,$(LEVEL)))
ifeq "$(USE_UNICODE)" "1"
WXDEBUGSUFFIX=ud
else
WXDEBUGSUFFIX=d
endif
else
ifeq "$(USE_UNICODE)" "1"
WXDEBUGSUFFIX=u
else
WXDEBUGSUFFIX=
endif
endif

ifeq "$(USE_UNICODE)" "1"
UNICODECONFIGURE=--enable-unicode
else
UNICODECONFIGURE=--disable-unicode
endif

ifeq "$(ARCHITECTURE)" "i686"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "i86pc"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "x86_64"
WXTOOLKIT=gtk
endif

ifeq "$(ARCHITECTURE)" "freebsd"
WXTOOLKIT=gtk
endif

ifeq "$(WXTOOLKIT)" ""
WXTOOLKIT=mac
endif

ifeq "$(WXTOOLKIT)" "gtk"
GNOMEPRINT=--with-gnomeprint
USETOOLKIT=--with-gtk
endif

# Where the binary will be installed locally (NOT USED)
LOCALBINDIR=/home/julians/dialogblocks/bin

# A suitable home for archives of the tool (NOT USED)
LOCALARCHIVEDIR=/home/julians/archives/dialogblocks

PROGRAM=$(DBBUILDDIR)/dialogblocks

OBJECTS = \
 $(DBBUILDDIR)/codeeditor.o \
 $(DBBUILDDIR)/customcmddlg.o \
 $(DBBUILDDIR)/customcmdsettingspage.o \
 $(DBBUILDDIR)/dbinstallation.o \
 $(DBBUILDDIR)/datedialog.o \
 $(DBBUILDDIR)/dialogblocks.o \
 $(DBBUILDDIR)/eventeditor.o \
 $(DBBUILDDIR)/wbfeatures.o \
 $(DBBUILDDIR)/importimagedlg.o \
 $(DBBUILDDIR)/propertyeditor.o \
 $(DBBUILDDIR)/propertystore.o \
 $(DBBUILDDIR)/propgridextra.o \
 $(DBBUILDDIR)/regdialog.o \
 $(DBBUILDDIR)/regeneratedialog.o \
 $(DBBUILDDIR)/sourcefile.o \
 $(DBBUILDDIR)/snippets.o \
 $(DBBUILDDIR)/snippetsdialog.o \
 $(DBBUILDDIR)/variableeditor.o \
 $(DBBUILDDIR)/wbaddconfigdlg.o \
 $(DBBUILDDIR)/wbaddfunctiondialog.o \
 $(DBBUILDDIR)/wbclassmanager.o \
 $(DBBUILDDIR)/wbcodeeditorpropdlg.o \
 $(DBBUILDDIR)/wbcompilerpathdlg.o \
 $(DBBUILDDIR)/wbconfig.o \
 $(DBBUILDDIR)/wbconfigpage.o \
 $(DBBUILDDIR)/wbcustomcommand.o \
 $(DBBUILDDIR)/wbcustomcontrol.o \
 $(DBBUILDDIR)/wbcustomcontroldlg.o \
 $(DBBUILDDIR)/wbcustomcontrolpage.o \
 $(DBBUILDDIR)/wbdataexchangeclassmanager.o \
 $(DBBUILDDIR)/wbdataexchangewizard.o \
 $(DBBUILDDIR)/wbdebugger.o \
 $(DBBUILDDIR)/wbdefaultspage.o \
 $(DBBUILDDIR)/wbdocview.o \
 $(DBBUILDDIR)/wbeditorsettingspage.o \
 $(DBBUILDDIR)/wbelementctrl.o \
 $(DBBUILDDIR)/wbelementderivationdlg.o \
 $(DBBUILDDIR)/wbelementdescriptions.o \
 $(DBBUILDDIR)/wbelementdescriptiondlg.o \
 $(DBBUILDDIR)/wbelementselector.o \
 $(DBBUILDDIR)/wbelementselectionpanel.o \
 $(DBBUILDDIR)/wbexpandvariablesdlg.o \
 $(DBBUILDDIR)/wbgettingstartedinitialpage.o \
 $(DBBUILDDIR)/wbgettingstartedfinalpage.o \
 $(DBBUILDDIR)/wbgettingstartedlocationspage.o \
 $(DBBUILDDIR)/wbgettingstartedversionpage.o \
 $(DBBUILDDIR)/wbgettingstartedwizard.o \
 $(DBBUILDDIR)/wbframeemulator.o \
 $(DBBUILDDIR)/wbimportconfigdlg.o \
 $(DBBUILDDIR)/wbintegritychecker.o \
 $(DBBUILDDIR)/wbintegritycheckerpanel.o \
 $(DBBUILDDIR)/wbintegritycheckeroptionsdlg.o \
 $(DBBUILDDIR)/wbmodule.o \
 $(DBBUILDDIR)/wbnewdialog.o \
 $(DBBUILDDIR)/wbnewproject.o \
 $(DBBUILDDIR)/wbnewprojectwizard.o \
 $(DBBUILDDIR)/wbpathsettingspage.o \
 $(DBBUILDDIR)/wbpropeditor.o \
 $(DBBUILDDIR)/wbproperty.o \
 $(DBBUILDDIR)/wbpropsheetemulator.o \
 $(DBBUILDDIR)/wbproxy.o \
 $(DBBUILDDIR)/wbproxyapp.o \
 $(DBBUILDDIR)/wbproxyauitoolbar.o \
 $(DBBUILDDIR)/wbproxybooks.o \
 $(DBBUILDDIR)/wbproxycontrols.o \
 $(DBBUILDDIR)/wbproxycontrolsadv.o \
 $(DBBUILDDIR)/wbproxysizers.o \
 $(DBBUILDDIR)/wbproxywindows.o \
 $(DBBUILDDIR)/wbproxywindowsaui.o \
 $(DBBUILDDIR)/wbproxyframe.o \
 $(DBBUILDDIR)/wbproxytoolbar.o \
 $(DBBUILDDIR)/wbproxypickers.o \
 $(DBBUILDDIR)/wbrcimporter.o \
 $(DBBUILDDIR)/wbremovefunction.o \
 $(DBBUILDDIR)/wbsettings.o \
 $(DBBUILDDIR)/wbsourceeditor.o \
 $(DBBUILDDIR)/wbstandardconfigsdlg.o \
 $(DBBUILDDIR)/wbstylespage.o \
 $(DBBUILDDIR)/wbsupportbrowser.o \
 $(DBBUILDDIR)/wbtemplatesettingspage.o \
 $(DBBUILDDIR)/wbtoolkit.o \
 $(DBBUILDDIR)/wbtoolkit_standard.o \
 $(DBBUILDDIR)/wbtoolkit_iphone.o \
 $(DBBUILDDIR)/wbresourcesettingspage.o \
 $(DBBUILDDIR)/wbhelpsettingspage.o \
 $(DBBUILDDIR)/wbgeneralsettingspage.o \
 $(DBBUILDDIR)/wbformattingsettings.o \
 $(DBBUILDDIR)/wbnewappdlg.o \
 $(DBBUILDDIR)/wbreassigndialog.o \
 $(DBBUILDDIR)/wbutils.o \
 $(DBBUILDDIR)/wbversionconflictdlg.o \
 $(DBBUILDDIR)/wbwizard.o \
 $(DBBUILDDIR)/wbxrcexporter.o \
 $(DBBUILDDIR)/wbxrcsettingspage.o \
 $(DBBUILDDIR)/welcomedlg.o \
 $(DBBUILDDIR)/wxrc.o \
\
 $(DBBUILDDIR)/imageblock.o \
 $(DBBUILDDIR)/imageutils.o \
\
 $(DBBUILDDIR)/anthemionutils.o \
 $(DBBUILDDIR)/appresources.o \
 $(DBBUILDDIR)/besttoolbar.o \
 $(DBBUILDDIR)/buttonsizer.o \
 $(DBBUILDDIR)/datautils.o \
 $(DBBUILDDIR)/browseimage.o \
 $(DBBUILDDIR)/browser.o \
 $(DBBUILDDIR)/checklistbox.o \
 $(DBBUILDDIR)/checktreectrl.o \
 $(DBBUILDDIR)/download.o \
 $(DBBUILDDIR)/downloadselectiondlg.o \
 $(DBBUILDDIR)/htmlaboutdlg.o \
 $(DBBUILDDIR)/imagxbm.o \
 $(DBBUILDDIR)/installation.o \
 $(DBBUILDDIR)/md5.o \
 $(DBBUILDDIR)/messageboxex.o \
 $(DBBUILDDIR)/multiplechoicedlg.o \
 $(DBBUILDDIR)/namedimagelist.o \
 $(DBBUILDDIR)/externalcontrollerbook.o \
 $(DBBUILDDIR)/helpwindowenh.o \
 $(DBBUILDDIR)/scrollingdialog.o \
 $(DBBUILDDIR)/scrollingwizard.o \
 $(DBBUILDDIR)/shareware.o \
 $(DBBUILDDIR)/switcherdlg.o \
 $(DBBUILDDIR)/toolbarcust.o \
 $(DBBUILDDIR)/toolbarcustdlg.o \
 $(DBBUILDDIR)/colourswatch.o \
 $(DBBUILDDIR)/colordlgex.o \
 $(DBBUILDDIR)/colrdlgg2.o \
 $(DBBUILDDIR)/fontctrl.o \
 $(DBBUILDDIR)/uiutils.o \
 $(DBBUILDDIR)/htmlwindowenh.o \
 $(DBBUILDDIR)/uitheme.o \
 $(DBBUILDDIR)/fileutils.o \
 $(DBBUILDDIR)/xmlparser.o \
 \
 $(DBBUILDDIR)/pmhtmlparser.o \
 $(DBBUILDDIR)/pmcontain.o \
 $(DBBUILDDIR)/pmdialogs.o \
 $(DBBUILDDIR)/pmdoctemplate.o \
 $(DBBUILDDIR)/pmdocview.o \
 $(DBBUILDDIR)/pmfolder.o \
 $(DBBUILDDIR)/pmframe.o \
 $(DBBUILDDIR)/pmhtmldoc.o \
 $(DBBUILDDIR)/pmhtmlfolder.o \
 $(DBBUILDDIR)/pmimage.o \
 $(DBBUILDDIR)/pmmodule.o \
 $(DBBUILDDIR)/pmprint.o \
 $(DBBUILDDIR)/pmproject.o \
 $(DBBUILDDIR)/pmprojman.o \
 $(DBBUILDDIR)/pmreportctrl.o \
 $(DBBUILDDIR)/pmroot.o \
 $(DBBUILDDIR)/pmsearch.o \
 $(DBBUILDDIR)/pmsettings.o \
 $(DBBUILDDIR)/pmshortcut.o \
 $(DBBUILDDIR)/pmsplitwin.o \
 $(DBBUILDDIR)/pmtabctrl.o \
 $(DBBUILDDIR)/pmtextnote.o \
 $(DBBUILDDIR)/pmtextfolder.o \
 $(DBBUILDDIR)/pmtreectrl.o \
 $(DBBUILDDIR)/pmurl.o \
 $(DBBUILDDIR)/pmutils.o \
 $(DBBUILDDIR)/pmwelcome.o \
 $(DBBUILDDIR)/pmworkspace.o \
 $(DBBUILDDIR)/pmxmlconfig.o \
 $(DBBUILDDIR)/txtstrmex.o \
 $(DBBUILDDIR)/valconfig.o \
 $(DBBUILDDIR)/xpmwriter.o \
\
 $(PROPGRID)

DEPFILES=$(PROGRAM).d

CXXFLAGS = $(APPEXTRACXXFLAGS) $(ARCHFLAGS) `$(WXBUILDDIR)/wx-config --inplace --prefix=$(WXDIR) --exec-prefix=$(WXBUILDDIR) --cxxflags ` $(VERSION_VAR)

mkbuilddir:
	mkdir -p $(DBBUILDDIR)

info:
	echo $(OSTYPE)
	echo $(CXXFLAGS)

full: wx all

all: mkbuilddir $(PROGRAM) $(BUNDLE)

$(PROGRAM):	 $(PCHDEPENDENCIES) $(OBJECTS)
	 $(CXX) -o $@ $(OBJECTS) \
	$(APPEXTRALIBS) $(ARCHFLAGS) $(EXTRALINKFLAGS) $(OPTIMIZELINKFLAGS) `$(WXBUILDDIR)/wx-config --inplace --exec-prefix=$(WXBUILDDIR) --static --libs $(LIBSMODULES)`

dialogblocks_bundle: $(DBBUILDDIR)/DialogBlocks.app/Contents/PkgInfo

cleanbundle:
	rm -f -r $(DBBUILDDIR)/DialogBlocks.app

#$(LIBDIRNAME)/libwx_$(TOOLCHAIN_NAME).$(WXRELEASEVER).rsrc 
#	cp $(LIBDIRNAME)/libwx_$(TOOLCHAIN_NAME).$(WXRELEASEVER).rsrc $(DBBUILDDIR)/DialogBlocks.app/Contents/Resources/DialogBlocks.rsrc

$(DBBUILDDIR)/DialogBlocks.app/Contents/PkgInfo: findversion $(PROGRAM) $(DBDIR)/scripts/Info.plist $(DBSRCDIR)/dialogblocks-app.icns
	mkdir -p $(DBBUILDDIR)/DialogBlocks.app/Contents
	mkdir -p $(DBBUILDDIR)/DialogBlocks.app/Contents/MacOS
	mkdir -p $(DBBUILDDIR)/DialogBlocks.app/Contents/Resources
	sed -e "s/DBVER/$(APPVER)/" \
	$(DBDIR)/scripts/Info.plist > $(DBBUILDDIR)/DialogBlocks.app/Contents/Info.plist
	ln -f $(PROGRAM) $(DBBUILDDIR)/DialogBlocks.app/Contents/MacOS/DialogBlocks
	cp $(DBSRCDIR)/dialogblocks-app.icns $(DBSRCDIR)/dialogblocks-doc.icns $(DBBUILDDIR)/DialogBlocks.app/Contents/Resources

wx:
	 @mkdir -p $(WXBUILDDIR) ; \
	 cd $(WXBUILDDIR) ; \
	 if test ! -f Makefile ; then rm -f *.o *.d ; \
	 rm -f *.cache ; \
	 $(WXDIR)/configure $(MACFLAGS) $(UNICODECONFIGURE) $(LIBICONVFLAGS) $(PLATFORMFLAGS) $(WXDEBUGFLAGS) $(GTKDISABLE) $(GNOMEPRINT) \
       --disable-backtrace --disable-shared --disable-std_iostreams $(STDSTRING) --disable-debugreport \
       --disable-no_rtti --with-libjpeg=$(JPEGBUILD) --with-libpng=$(PNGBUILD) --with-zlib=$(ZLIBBUILD) --enable-log $(MEDIACTRLFLAGS) \
       $(OLDCONFIGOPTIONS) \
       $(CONFIGURECOMPILERFLAGS) $(DISABLEWXFEATURES) ; \
	 fi; \
	 make $(STCMAKE)

cleandb: clean

cleanwx:
	rm -f -r $(WXBUILDDIR)

cleanall:	cleandb cleanwx

clean:
	rm -f -r $(DBBUILDDIR)/* $(DBBUILDDIR)/.deps $(PCHDEPENDENCIES)

cleanpch:
	rm -f -r $(PCHDEPENDENCIES)

findversion:
	 echo "#include <stdio.h>" > /tmp/appver.c
	 echo "#include \"symbols.h\"" >> /tmp/appver.c
	 echo "int main() { printf(\"%.2f.%d\", dbVERSION_NUMBER, dbVERSION_NUMBER_BUILD); }" >> /tmp/appver.c
	 cc /tmp/appver.c $(APPEXTRACXXFLAGS) -I$(APPDIR)/src -o /tmp/appver

dialogblocks:	mkbuilddir all

db:	dialogblocks

test:
	@echo $(WXTOOLKIT) $(PLATFORM)

# Making a binary, RH Linux tarball release using the setup script.
# It will put the result in /tmp/dbdeliver.
releasedb:
	chmod a+x $(DBDIR)/scripts/maketarball.sh
	cd $(DBDIR)/scripts; $(DBDIR)/scripts/maketarball.sh

# Installs the binary and associated files in the correct place for local running
installbinary: releasest
	cp /tmp/dbdeliver/dialogblocks-`/tmp/appver`/dialogblocks $(LOCALBINDIR)/dialogblocks-`date -I`
	mv /tmp/dbdeliver/dialogblocks-`/tmp/appver`/readme.txt /tmp/dbdeliver/dialogblocks-`/tmp/appver`/readme-dialogblocks.txt
	rm -f $(LOCALBINDIR)/dialogblocks
	ln -s $(LOCALBINDIR)/dialogblocks-`date -I` $(LOCALBINDIR)/dialogblocks
	cp -r /tmp/dbdeliver/dialogblocks-`/tmp/appver`/* $(LOCALBINDIR)

# Copies an archive to a suitable place for people to grab
installtarball: releasest
	mkdir -p $(LOCALARCHIVEDIR)/`date -I`
	cp /tmp/dbdeliver/dialogblocks*.tar.?z* $(LOCALARCHIVEDIR)/`date -I`

# Gives a list of targets
help:
	@echo "Targets: full, dialogblocks, wx, cleanall, cleandb, cleanwx, releasedb, installbinary, installtarball"

### File dependencies

### PCH files

$(DBSRCDIR)/dbprec.h.gch: $(DBSRCDIR)/dbprec.h $(DBSRCDIR)/symbols.h
	 g++ -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(GUIDELIBDIR)/include/guide/pmpch.h.gch: $(GUIDELIBDIR)/include/guide/pmpch.h
	 g++ -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(COMPINCDIR)/pch/pch.h.gch: $(COMPINCDIR)/pch/pch.h
	 g++ -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(WXDIR)/include/wx/wxprec.h.gch: $(WXDIR)/include/wx/wxprec.h
	 g++ -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Main app files

#$(DBBUILDDIR)/dbprec.h.gch: $(DBSRCDIR)/dbprec.h
#	$(CXX) -x c++ -c $(DBSRCDIR)/dbprec.h $(CXXFLAGS) $(APPEXTRADEFS) -o $@

$(DBBUILDDIR)/codeeditor.o: $(DBSRCDIR)/codeeditor.cpp $(DBINCDIR)/codeeditor.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/customcmddlg.o: $(DBSRCDIR)/customcmddlg.cpp $(DBSRCDIR)/customcmddlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/customcmdsettingspage.o: $(DBSRCDIR)/customcmdsettingspage.cpp $(DBSRCDIR)/customcmdsettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/datedialog.o: $(DBSRCDIR)/datedialog.cpp $(DBSRCDIR)/datedialog.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/dbinstallation.o: $(DBSRCDIR)/dbinstallation.cpp $(DBSRCDIR)/dbinstallation.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/dialogblocks.o: $(DBSRCDIR)/dialogblocks.cpp $(DBSRCDIR)/dialogblocks.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/eventeditor.o: $(DBSRCDIR)/eventeditor.cpp $(DBINCDIR)/eventeditor.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/importimagedlg.o: $(DBSRCDIR)/importimagedlg.cpp $(DBINCDIR)/importimagedlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/propertystore.o: $(DBSRCDIR)/propertystore.cpp $(DBSRCDIR)/propertystore.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/regdialog.o: $(DBSRCDIR)/regdialog.cpp $(DBSRCDIR)/regdialog.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/regeneratedialog.o: $(DBSRCDIR)/regeneratedialog.cpp $(DBSRCDIR)/regdialog.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/sourcefile.o: $(DBSRCDIR)/sourcefile.cpp $(DBINCDIR)/sourcefile.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/snippets.o: $(DBSRCDIR)/snippets.cpp $(DBINCDIR)/snippets.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/snippetsdialog.o: $(DBSRCDIR)/snippetsdialog.cpp $(DBINCDIR)/snippetsdialog.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/variableeditor.o: $(DBSRCDIR)/variableeditor.cpp $(DBINCDIR)/variableeditor.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbaddconfigdlg.o: $(DBSRCDIR)/wbaddconfigdlg.cpp $(DBSRCDIR)/wbaddconfigdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbaddfunctiondialog.o: $(DBSRCDIR)/wbaddfunctiondialog.cpp $(DBSRCDIR)/wbaddfunctiondialog.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbclassmanager.o: $(DBSRCDIR)/wbclassmanager.cpp $(DBSRCDIR)/wbclassmanager.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbcodeeditorpropdlg.o: $(DBSRCDIR)/wbcodeeditorpropdlg.cpp $(DBSRCDIR)/wbcodeeditorpropdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbcompilerpathdlg.o: $(DBSRCDIR)/wbcompilerpathdlg.cpp $(DBSRCDIR)/wbcompilerpathdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbconfig.o: $(DBSRCDIR)/wbconfig.cpp $(DBSRCDIR)/wbconfig.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbconfigpage.o: $(DBSRCDIR)/wbconfigpage.cpp $(DBSRCDIR)/wbconfigpage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbcustomcommand.o: $(DBSRCDIR)/wbcustomcommand.cpp $(DBSRCDIR)/wbcustomcommand.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbcustomcontrol.o: $(DBSRCDIR)/wbcustomcontrol.cpp $(DBSRCDIR)/wbcustomcontrol.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbcustomcontroldlg.o: $(DBSRCDIR)/wbcustomcontroldlg.cpp $(DBSRCDIR)/wbcustomcontroldlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbcustomcontrolpage.o: $(DBSRCDIR)/wbcustomcontrolpage.cpp $(DBSRCDIR)/wbcustomcontrolpage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbdataexchangewizard.o: $(DBSRCDIR)/wbdataexchangewizard.cpp $(DBSRCDIR)/wbdataexchangewizard.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbdataexchangeclassmanager.o: $(DBSRCDIR)/wbdataexchangeclassmanager.cpp $(DBSRCDIR)/wbdataexchangeclassmanager.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbdebugger.o: $(DBSRCDIR)/wbdebugger.cpp $(DBSRCDIR)/wbdebugger.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbdefaultspage.o: $(DBSRCDIR)/wbdefaultspage.cpp $(DBSRCDIR)/wbdefaultspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbdocview.o: $(DBSRCDIR)/wbdocview.cpp $(DBINCDIR)/wbdocview.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbeditorsettingspage.o: $(DBSRCDIR)/wbeditorsettingspage.cpp $(DBSRCDIR)/wbeditorsettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbelementdescriptions.o: $(DBSRCDIR)/wbelementdescriptions.cpp $(DBSRCDIR)/wbelementdescriptions.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbelementdescriptiondlg.o: $(DBSRCDIR)/wbelementdescriptiondlg.cpp $(DBSRCDIR)/wbelementdescriptiondlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbelementselector.o: $(DBSRCDIR)/wbelementselector.cpp $(DBSRCDIR)/wbelementselector.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbelementselectionpanel.o: $(DBSRCDIR)/wbelementselectionpanel.cpp $(DBSRCDIR)/wbelementselectionpanel.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbexpandvariablesdlg.o: $(DBSRCDIR)/wbexpandvariablesdlg.cpp $(DBSRCDIR)/wbexpandvariablesdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbfeatures.o: $(DBSRCDIR)/wbfeatures.cpp $(DBINCDIR)/wbfeatures.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbelementctrl.o: $(DBSRCDIR)/wbelementctrl.cpp $(DBINCDIR)/wbelementctrl.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbelementderivationdlg.o: $(DBSRCDIR)/wbelementderivationdlg.cpp $(DBINCDIR)/wbelementderivationdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbgettingstartedcompilerpage.o: $(DBSRCDIR)/wbgettingstartedcompilerpage.cpp $(DBSRCDIR)/wbgettingstartedcompilerpage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbgettingstartedinitialpage.o: $(DBSRCDIR)/wbgettingstartedinitialpage.cpp $(DBSRCDIR)/wbgettingstartedinitialpage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbgettingstartedfinalpage.o: $(DBSRCDIR)/wbgettingstartedfinalpage.cpp $(DBSRCDIR)/wbgettingstartedfinalpage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbgettingstartedlocationspage.o: $(DBSRCDIR)/wbgettingstartedlocationspage.cpp $(DBSRCDIR)/wbgettingstartedlocationspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbgettingstartedversionpage.o: $(DBSRCDIR)/wbgettingstartedversionpage.cpp $(DBSRCDIR)/wbgettingstartedversionpage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbgettingstartedwizard.o: $(DBSRCDIR)/wbgettingstartedwizard.cpp $(DBSRCDIR)/wbgettingstartedwizard.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbframeemulator.o: $(DBSRCDIR)/wbframeemulator.cpp $(DBSRCDIR)/wbframeemulator.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbimportconfigdlg.o: $(DBSRCDIR)/wbimportconfigdlg.cpp $(DBSRCDIR)/wbimportconfigdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbintegritychecker.o: $(DBSRCDIR)/wbintegritychecker.cpp $(DBSRCDIR)/wbintegritychecker.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbintegritycheckerpanel.o: $(DBSRCDIR)/wbintegritycheckerpanel.cpp $(DBSRCDIR)/wbintegritycheckerpanel.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbintegritycheckeroptionsdlg.o: $(DBSRCDIR)/wbintegritycheckeroptionsdlg.cpp $(DBSRCDIR)/wbintegritycheckeroptionsdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbmodule.o: $(DBSRCDIR)/wbmodule.cpp $(DBINCDIR)/wbmodule.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbnewdialog.o: $(DBSRCDIR)/wbnewdialog.cpp $(DBINCDIR)/wbnewdialog.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbnewproject.o: $(DBSRCDIR)/wbnewproject.cpp $(DBINCDIR)/wbnewproject.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbnewprojectwizard.o: $(DBSRCDIR)/wbnewprojectwizard.cpp $(DBSRCDIR)/wbnewprojectwizard.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbpathsettingspage.o: $(DBSRCDIR)/wbpathsettingspage.cpp $(DBSRCDIR)/wbpathsettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbpropeditor.o: $(DBSRCDIR)/wbpropeditor.cpp $(DBINCDIR)/wbpropeditor.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbpropsheetemulator.o: $(DBSRCDIR)/wbpropsheetemulator.cpp $(DBINCDIR)/wbpropsheetemulator.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxy.o: $(DBSRCDIR)/wbproxy.cpp $(DBINCDIR)/wbproxy.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxyauitoolbar.o: $(DBSRCDIR)/wbproxyauitoolbar.cpp $(DBINCDIR)/wbproxy.h $(DBINCDIR)/wbproxyauitoolbar.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxybooks.o: $(DBSRCDIR)/wbproxybooks.cpp $(DBINCDIR)/wbproxy.h $(DBINCDIR)/wbproxybooks.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxycontrols.o: $(DBSRCDIR)/wbproxycontrols.cpp $(DBINCDIR)/wbproxycontrols.h $(DBINCDIR)/wbproxycontrols.h $(DBINCDIR)/wbproxy.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxycontrolsadv.o: $(DBSRCDIR)/wbproxycontrolsadv.cpp $(DBINCDIR)/wbproxy.h $(DBINCDIR)/wbproxycontrols.h $(DBINCDIR)/wbproxycontrolsadv.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxyapp.o: $(DBSRCDIR)/wbproxyapp.cpp $(DBINCDIR)/wbproxyapp.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxysizers.o: $(DBSRCDIR)/wbproxysizers.cpp $(DBINCDIR)/wbproxy.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxywindows.o: $(DBSRCDIR)/wbproxywindows.cpp $(DBINCDIR)/wbproxy.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxywindowsaui.o: $(DBSRCDIR)/wbproxywindowsaui.cpp $(DBINCDIR)/wbproxy.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxytoolbar.o: $(DBSRCDIR)/wbproxytoolbar.cpp $(DBINCDIR)/wbproxy.h $(DBINCDIR)/wbproxytoolbar.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxyframe.o: $(DBSRCDIR)/wbproxyframe.cpp $(DBINCDIR)/wbproxy.h $(DBINCDIR)/wbproxyframe.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproxypickers.o: $(DBSRCDIR)/wbproxypickers.cpp $(DBINCDIR)/wbproxy.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbrcimporter.o: $(DBSRCDIR)/wbrcimporter.cpp $(DBINCDIR)/wbrcimporter.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbsettings.o: $(DBSRCDIR)/wbsettings.cpp $(DBINCDIR)/wbsettings.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbsourceeditor.o: $(DBSRCDIR)/wbsourceeditor.cpp $(DBSRCDIR)/wbsourceeditor.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbstandardconfigsdlg.o: $(DBSRCDIR)/wbstandardconfigsdlg.cpp $(DBSRCDIR)/wbstandardconfigsdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbstylespage.o: $(DBSRCDIR)/wbstylespage.cpp $(DBSRCDIR)/wbstylespage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbsupportbrowser.o: $(DBSRCDIR)/wbsupportbrowser.cpp $(DBSRCDIR)/wbsupportbrowser.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbtemplatesettingspage.o: $(DBSRCDIR)/wbtemplatesettingspage.cpp $(DBSRCDIR)/wbtemplatesettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbresourcesettingspage.o: $(DBSRCDIR)/wbresourcesettingspage.cpp $(DBSRCDIR)/wbresourcesettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbhelpsettingspage.o: $(DBSRCDIR)/wbhelpsettingspage.cpp $(DBSRCDIR)/wbhelpsettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbgeneralsettingspage.o: $(DBSRCDIR)/wbgeneralsettingspage.cpp $(DBSRCDIR)/wbgeneralsettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbformattingsettings.o: $(DBSRCDIR)/wbformattingsettings.cpp $(DBSRCDIR)/wbformattingsettings.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbnewappdlg.o: $(DBSRCDIR)/wbnewappdlg.cpp $(DBSRCDIR)/wbnewappdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbreassigndialog.o: $(DBSRCDIR)/wbreassigndialog.cpp $(DBSRCDIR)/wbreassigndialog.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbtoolkit.o: $(DBSRCDIR)/wbtoolkit.cpp $(DBINCDIR)/wbtoolkit.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbtoolkit_standard.o: $(DBSRCDIR)/wbtoolkit_standard.cpp $(DBINCDIR)/wbtoolkit_standard.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbtoolkit_iphone.o: $(DBSRCDIR)/wbtoolkit_iphone.cpp $(DBINCDIR)/wbtoolkit_iphone.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbutils.o: $(DBSRCDIR)/wbutils.cpp $(DBINCDIR)/wbutils.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbversionconflictdlg.o: $(DBSRCDIR)/wbversionconflictdlg.cpp $(DBINCDIR)/wbversionconflictdlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbwizard.o: $(DBSRCDIR)/wbwizard.cpp $(DBSRCDIR)/wbwizard.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbxrcexporter.o: $(DBSRCDIR)/wbxrcexporter.cpp $(DBINCDIR)/wbxrcexporter.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbxrcsettingspage.o: $(DBSRCDIR)/wbxrcsettingspage.cpp $(DBINCDIR)/wbxrcsettingspage.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbremovefunction.o: $(DBSRCDIR)/wbremovefunction.cpp $(DBINCDIR)/wbremovefunction.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/welcomedlg.o: $(DBSRCDIR)/welcomedlg.cpp $(DBSRCDIR)/welcomedlg.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wxrc.o: $(DBSRCDIR)/wxrc.cpp $(DBINCDIR)/wxrc.h $(DBSRCDIR)/symbols.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# $(DBBUILDDIR)/.o: $(DBSRCDIR)/.cpp $(DBSRCDIR)/.h $(DBSRCDIR)/symbols.h
#	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Utilities

$(DBBUILDDIR)/anthemionutils.o: $(UTILSDIR)/anthemionutils.cpp $(UTILSDIR)/anthemionutils.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Data utilities

$(DBBUILDDIR)/appresources.o: $(COMPSRCDIR)/datautils/appresources.cpp $(COMPINCDIR)/datautils/appresources.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/datautils.o: $(COMPSRCDIR)/datautils/datautils.cpp $(COMPINCDIR)/datautils/datautils.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# File browser utilities

$(DBBUILDDIR)/browseimage.o: $(COMPSRCDIR)/filebrowser/browseimage.cpp $(COMPINCDIR)/filebrowser/browseimage.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/browser.o: $(COMPSRCDIR)/filebrowser/browser.cpp $(COMPINCDIR)/filebrowser/browser.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Shareware utilities

$(DBBUILDDIR)/md5.o: $(COMPSRCDIR)/shareware/md5.cpp $(COMPINCDIR)/shareware/md5.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/shareware.o: $(COMPSRCDIR)/shareware/shareware.cpp $(COMPINCDIR)/shareware/shareware.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# File utilities

$(DBBUILDDIR)/fileutils.o: $(COMPSRCDIR)/fileutils/fileutils.cpp $(COMPINCDIR)/fileutils/fileutils.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# UI utilities

$(DBBUILDDIR)/besttoolbar.o: $(COMPSRCDIR)/uiutils/besttoolbar.cpp $(COMPINCDIR)/uiutils/besttoolbar.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/buttonsizer.o: $(COMPSRCDIR)/uiutils/buttonsizer.cpp $(COMPINCDIR)/uiutils/buttonsizer.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/htmlaboutdlg.o: $(COMPSRCDIR)/uiutils/htmlaboutdlg.cpp $(COMPINCDIR)/uiutils/htmlaboutdlg.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/htmlwindowenh.o: $(COMPSRCDIR)/uiutils/htmlwindowenh.cpp $(COMPINCDIR)/uiutils/htmlwindowenh.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/colourswatch.o: $(COMPSRCDIR)/uiutils/colourswatch.cpp $(COMPINCDIR)/uiutils/colourswatch.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/colordlgex.o: $(COMPSRCDIR)/uiutils/colordlgex.cpp $(COMPINCDIR)/uiutils/colordlgex.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/colrdlgg2.o: $(COMPSRCDIR)/uiutils/colrdlgg2.cpp $(COMPINCDIR)/uiutils/colrdlgg2.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/checklistbox.o: $(COMPSRCDIR)/uiutils/checklistbox.cpp $(COMPINCDIR)/uiutils/checklistbox.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/checktreectrl.o: $(COMPSRCDIR)/uiutils/checktreectrl.cpp $(COMPINCDIR)/uiutils/checktreectrl.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/fontctrl.o: $(COMPSRCDIR)/uiutils/fontctrl.cpp $(COMPINCDIR)/uiutils/fontctrl.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/helpwindowenh.o: $(COMPSRCDIR)/uiutils/helpwindowenh.cpp $(COMPINCDIR)/uiutils/helpwindowenh.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/uiutils.o: $(COMPSRCDIR)/uiutils/uiutils.cpp $(COMPINCDIR)/uiutils/uiutils.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/uitheme.o: $(COMPSRCDIR)/uiutils/uitheme.cpp $(COMPINCDIR)/uiutils/uitheme.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/messageboxex.o: $(COMPSRCDIR)/uiutils/messageboxex.cpp $(COMPINCDIR)/uiutils/messageboxex.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/externalcontrollerbook.o: $(COMPSRCDIR)/uiutils/externalcontrollerbook.cpp $(COMPINCDIR)/uiutils/externalcontrollerbook.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/multiplechoicedlg.o: $(COMPSRCDIR)/uiutils/multiplechoicedlg.cpp $(COMPINCDIR)/uiutils/multiplechoicedlg.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/namedimagelist.o: $(COMPSRCDIR)/uiutils/namedimagelist.cpp $(COMPINCDIR)/uiutils/namedimagelist.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/scrollingdialog.o: $(COMPSRCDIR)/uiutils/scrollingdialog.cpp $(COMPINCDIR)/uiutils/scrollingdialog.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/scrollingwizard.o: $(COMPSRCDIR)/uiutils/scrollingwizard.cpp $(COMPINCDIR)/uiutils/scrollingwizard.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/imagxbm.o: $(COMPSRCDIR)/imageutils/imagxbm.cpp $(COMPINCDIR)/imageutils/imagxbm.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/imageblock.o: $(COMPSRCDIR)/imageutils/imageblock.cpp $(COMPINCDIR)/imageutils/imageblock.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/imageutils.o: $(COMPSRCDIR)/imageutils/imageutils.cpp $(COMPINCDIR)/imageutils/imageutils.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/switcherdlg.o: $(COMPSRCDIR)/uiutils/switcherdlg.cpp $(COMPINCDIR)/uiutils/switcherdlg.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Toolbar customisation utilities

$(DBBUILDDIR)/toolbarcust.o: $(COMPSRCDIR)/toolbarcust/toolbarcust.cpp $(COMPINCDIR)/toolbarcust/toolbarcust.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/toolbarcustdlg.o: $(COMPSRCDIR)/toolbarcust/toolbarcustdlg.cpp $(COMPINCDIR)/toolbarcust/toolbarcustdlg.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# XML utilities

$(DBBUILDDIR)/xmlparser.o: $(COMPSRCDIR)/xmlutils/xmlparser.cpp $(COMPINCDIR)/xmlutils/xmlparser.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

#$(DBBUILDDIR)/wizardex.o: $(UTILSDIR)/wizardex.cpp $(UTILSDIR)/wizardex.h
#	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

#$(DBBUILDDIR)/.o: $(DBSRCDIR)/.cpp $(DBSRCDIR)/.h $(DBSRCDIR)/symbols.h
#	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Internet files

$(DBBUILDDIR)/download.o: $(COMPSRCDIR)/internet/download.cpp $(COMPINCDIR)/internet/download.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Update files

$(DBBUILDDIR)/downloadselectiondlg.o: $(COMPSRCDIR)/update/downloadselectiondlg.cpp $(COMPINCDIR)/update/downloadselectiondlg.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/installation.o: $(COMPSRCDIR)/update/installation.cpp $(COMPINCDIR)/update/installation.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Property editor files

$(DBBUILDDIR)/propertyeditor.o: $(COMPSRCDIR)/propertyeditor/propertyeditor.cpp $(COMPINCDIR)/propertyeditor/propertyeditor.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/propgridextra.o: $(COMPSRCDIR)/propertyeditor/propgridextra.cpp $(COMPINCDIR)/propertyeditor/propgridextra.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/wbproperty.o: $(COMPSRCDIR)/propertyeditor/wbproperty.cpp $(COMPINCDIR)/propertyeditor/wbproperty.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# Guidelib files

$(DBBUILDDIR)/pmhtmlparser.o: $(GUIDELIBDIR)/src/pmhtmlparser.cpp $(GUIDELIBDIR)/include/guide/pmhtmlparser.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmcontain.o: $(GUIDELIBDIR)/src/pmcontain.cpp $(GUIDELIBDIR)/include/guide/pmcontain.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmdialogs.o: $(GUIDELIBDIR)/src/pmdialogs.cpp $(GUIDELIBDIR)/include/guide/pmdialogs.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmdoctemplate.o: $(GUIDELIBDIR)/src/pmdoctemplate.cpp $(GUIDELIBDIR)/include/guide/pmdoctemplate.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmdocview.o: $(GUIDELIBDIR)/src/pmdocview.cpp $(GUIDELIBDIR)/include/guide/pmdocview.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmfolder.o: $(GUIDELIBDIR)/src/pmfolder.cpp $(GUIDELIBDIR)/include/guide/pmfolder.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmframe.o: $(GUIDELIBDIR)/src/pmframe.cpp $(GUIDELIBDIR)/include/guide/pmframe.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmhtmldoc.o: $(GUIDELIBDIR)/src/pmhtmldoc.cpp $(GUIDELIBDIR)/include/guide/pmhtmldoc.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmhtmlfolder.o: $(GUIDELIBDIR)/src/pmhtmlfolder.cpp $(GUIDELIBDIR)/include/guide/pmhtmlfolder.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmimage.o: $(GUIDELIBDIR)/src/pmimage.cpp $(GUIDELIBDIR)/include/guide/pmimage.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmmodule.o: $(GUIDELIBDIR)/src/pmmodule.cpp $(GUIDELIBDIR)/include/guide/pmmodule.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmprint.o: $(GUIDELIBDIR)/src/pmprint.cpp $(GUIDELIBDIR)/include/guide/pmprint.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmproject.o: $(GUIDELIBDIR)/src/pmproject.cpp $(GUIDELIBDIR)/include/guide/pmproject.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmprojman.o: $(GUIDELIBDIR)/src/pmprojman.cpp $(GUIDELIBDIR)/include/guide/pmprojman.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmreportctrl.o: $(GUIDELIBDIR)/src/pmreportctrl.cpp $(GUIDELIBDIR)/include/guide/pmreportctrl.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmroot.o: $(GUIDELIBDIR)/src/pmroot.cpp $(GUIDELIBDIR)/include/guide/pmroot.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmsearch.o: $(GUIDELIBDIR)/src/pmsearch.cpp $(GUIDELIBDIR)/include/guide/pmsearch.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmsettings.o: $(GUIDELIBDIR)/src/pmsettings.cpp $(GUIDELIBDIR)/include/guide/pmsettings.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmshortcut.o: $(GUIDELIBDIR)/src/pmshortcut.cpp $(GUIDELIBDIR)/include/guide/pmshortcut.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmsplitwin.o: $(GUIDELIBDIR)/src/pmsplitwin.cpp $(GUIDELIBDIR)/include/guide/pmsplitwin.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmtabctrl.o: $(GUIDELIBDIR)/src/pmtabctrl.cpp $(GUIDELIBDIR)/include/guide/pmtabctrl.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmtextnote.o: $(GUIDELIBDIR)/src/pmtextnote.cpp $(GUIDELIBDIR)/include/guide/pmtextnote.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmtextfolder.o: $(GUIDELIBDIR)/src/pmtextfolder.cpp $(GUIDELIBDIR)/include/guide/pmtextfolder.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmtreectrl.o: $(GUIDELIBDIR)/src/pmtreectrl.cpp $(GUIDELIBDIR)/include/guide/pmtreectrl.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmurl.o: $(GUIDELIBDIR)/src/pmurl.cpp $(GUIDELIBDIR)/include/guide/pmurl.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmutils.o: $(GUIDELIBDIR)/src/pmutils.cpp $(GUIDELIBDIR)/include/guide/pmutils.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmwelcome.o: $(GUIDELIBDIR)/src/pmwelcome.cpp $(GUIDELIBDIR)/include/guide/pmwelcome.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmworkspace.o: $(GUIDELIBDIR)/src/pmworkspace.cpp $(GUIDELIBDIR)/include/guide/pmworkspace.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/pmxmlconfig.o: $(GUIDELIBDIR)/src/pmxmlconfig.cpp $(GUIDELIBDIR)/include/guide/pmxmlconfig.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/txtstrmex.o: $(GUIDELIBDIR)/src/txtstrmex.cpp $(GUIDELIBDIR)/include/guide/txtstrmex.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/valconfig.o: $(GUIDELIBDIR)/src/valconfig.cpp $(GUIDELIBDIR)/include/guide/valconfig.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/xpmwriter.o: $(GUIDELIBDIR)/src/xpmwriter.cpp $(GUIDELIBDIR)/include/guide/xpmwriter.h
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

# wxPropertyGrid files

$(DBBUILDDIR)/editors.o: $(PROPGRIDDIR)/editors.cpp
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/extras.o: $(PROPGRIDDIR)/extras.cpp
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/manager.o: $(PROPGRIDDIR)/manager.cpp
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/odcombo.o: $(PROPGRIDDIR)/odcombo.cpp
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/propgrid.o: $(PROPGRIDDIR)/propgrid.cpp
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/props.o: $(PROPGRIDDIR)/props.cpp
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

$(DBBUILDDIR)/advprops.o: $(PROPGRIDDIR)/advprops.cpp
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

#########################################
# Compile little app to register DB
#
# configure wxWidgets with --disable-shared --disable-gui --disable-std_iostreams --disable-std_string
# in ~/wx2dev/wxWindows/base
#########################################

REGISTERDBOBJECTS=/tmp/registerdbpe.o
REGISTERDBPROGRAM=/tmp/registerdbpe
REGISTERBUILDDIR=~/wx2dev/wxWindows/base

REGISTERLIBS=-lsupc++ `$(REGISTERBUILDDIR)/wx-config --inplace --exec-prefix=$(REGISTERBUILDDIR) --static --libs` -lsupc++

registerdb: $(REGISTERDBPROGRAM)

/tmp/registerdbpe.o: $(DBSRCDIR)/registerdbpe.cpp
	$(CXX) -c `$(REGISTERBUILDDIR)/wx-config --inplace --prefix=$(WXDIR) --exec-prefix=$(REGISTERBUILDDIR) --cxxflags ` -o $@ $<

$(REGISTERDBPROGRAM): $(REGISTERDBOBJECTS)
	echo $(REGISTERLIBS)
	$(CXX)  -o $@ $(REGISTERDBOBJECTS) $(REGISTERLIBS)

cleanregisterdb:
	rm -f $(REGISTERDBOBJECTS)
	rm -f $(REGISTERDBPROGRAM)
