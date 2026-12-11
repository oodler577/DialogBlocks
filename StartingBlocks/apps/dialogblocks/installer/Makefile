CONFIG=debug

# debug
!if "$(CONFIG)" == "debug"

CXX=cl.exe
RESCOMP=rc.exe
OUTPUTPATH=VCDebug
OBJECTPATH=VCDebug
BUILDPATHS=$(OBJECTPATH)
CPPFLAGS=/DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D__WXDEBUG__ /D_DEBUG /D_UNICODE
WARNINGFLAGS=/W4
OPTFLAGS=/MDd /Od /GR /EHsc
DEBUGFLAGS=/Zi
LINKERFLAGS=/nologo /SUBSYSTEM:WINDOWS /machine:i386 /DEBUG
LIBS=kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib
CPPINC=/I"C:\Program Files\Microsoft Visual Studio\vc98\include" /I"C:\Program Files\Microsoft Platform SDK\include"
LIBPATH=/LIBPATH:"C:\Program Files\Microsoft Visual Studio\vc98\lib" /LIBPATH:"C:\Program Files\Microsoft Platform SDK\lib"
RESPATH="C:\Program Files\Microsoft Visual Studio\vc98\include" /I "C:\Program Files\Microsoft Platform SDK\include"
PROGRAM=installer.exe
RCFILEOBJ=installer.res
RCFILESRC=installer.rc
# release

!else
CXX=cl.exe
RESCOMP=rc.exe
OUTPUTPATH=VCRelease
OBJECTPATH=VCRelease
BUILDPATHS=$(OBJECTPATH)
CPPFLAGS=/DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS /D_UNICODE
WARNINGFLAGS=/W4
OPTFLAGS=/MD /O2 /GR /EHsc
DEBUGFLAGS=
LINKERFLAGS=/nologo /SUBSYSTEM:WINDOWS /machine:i386
LIBS=kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib
CPPINC=/I"C:\Program Files\Microsoft Visual Studio\vc98\include" /I"C:\Program Files\Microsoft Platform SDK\include"
LIBPATH=/LIBPATH:"C:\Program Files\Microsoft Visual Studio\vc98\lib" /LIBPATH:"C:\Program Files\Microsoft Platform SDK\lib"
RESPATH=/I "C:\Program Files\Microsoft Visual Studio\vc98\include" /I "C:\Program Files\Microsoft Platform SDK\include"
PROGRAM=installer.exe
RCFILEOBJ=installer.res
RCFILESRC=installer.rc
!endif

OBJECTS=$(OBJECTPATH)\installer.obj

all:    $(BUILDPATHS) $(OUTPUTPATH)\$(PROGRAM)

$(OBJECTPATH):
    -if not exist $(OBJECTPATH) mkdir $(OBJECTPATH)

clean:
    -if exist $(OBJECTPATH)\*.obj del $(OBJECTPATH)\*.obj
    -if exist $(OBJECTPATH)\*.res del $(OBJECTPATH)\*.res
    -if exist $(OUTPUTPATH)\$(PROGRAM) del $(OUTPUTPATH)\$(PROGRAM)
    -if exist $(OUTPUTPATH)\installer.ilk del $(OUTPUTPATH)\installer.ilk
    -if exist $(OUTPUTPATH)\installer.pdb del $(OUTPUTPATH)\installer.pdb

help:
    @echo "Usage: make -f makefile.vc CONFIG=[debug|release] [all|clean|help]"

$(OUTPUTPATH)\$(PROGRAM):   $(OBJECTS)
    @echo link /OUT:$@ $(LIBPATH) $(LINKERFLAGS) $(OBJECTS) $(LIBS)
    link /OUT:$@ $(LIBPATH) $(LINKERFLAGS) @<<
    $(OBJECTS) $(LIBS)
<<

$(OBJECTPATH)\$(RCFILEOBJ): $(RCFILESRC)
    $(RESCOMP) /fo$@ $(CPPFLAGS) $(RESPATH) $**

$(OBJECTPATH)\installer.obj:  installer.c
    $(CXX) /c /nologo /TP /Fo$@ $(CPPFLAGS) $(DEBUGFLAGS) $(OPTFLAGS) $(WARNINGFLAGS) $(CPPINC) installer.c
