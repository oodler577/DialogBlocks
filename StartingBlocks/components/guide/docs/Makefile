#
# File:		Makefile
# Author:	Julian Smart
# Created:	2003
#
# Makefile : Builds code documentation on Windows
#

DOCDIR=..
LOCALDOCDIR=.
DOXYGEN="c:\Program Files\doxygen\bin\doxygen.exe"

all: html/guide.chm html/guide.htb

run:
    -start html\guide.chm

htb: html/guide.htb
html: html/guide.html
htmlhelp: html/guide.chm
pdfrtf: guide_rtf.rtf

html/guide.chm : html/index.html html/index.hhp
    cd html
	-hhc index.hhp
    cd ..

html/index.html:         
        $(DOXYGEN) doxysettings.doxy

html/guide.htb:    html/index.html
        cd html
        -erase /Y guide.htb
        -zip guide.htb *.html *.hhp *.hhk *.hhc *.gif *.png
        cd ..

clean:
        -erase html\*.chm html\*.html html\*.hhp html\*.hhc html\*.hhk html\*.png html\*.css html\*.htb

