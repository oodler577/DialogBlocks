/////////////////////////////////////////////////////////////////////////////
// Name:        imagxbm.cpp
// Purpose:     wxImage XBM handler
// Author:      Julian Smart
// RCS-ID:      $Id: imagxbm.cpp,v 1.3 2007/10/17 08:44:34 anthemion Exp $
// Copyright:
// Licence:
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx.h".
#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#include <ctype.h>

#include "wx/txtstrm.h"
#include "imageutils/imagxbm.h"

#ifndef WX_PRECOMP
    #include "wx/log.h"
    #include "wx/app.h"
    #include "wx/bitmap.h"
    #include "wx/module.h"
#endif

#include "wx/filefn.h"
#include "wx/wfstream.h"
#include "wx/intl.h"

static bool ReadDataFromBitmapFile(wxInputStream& stream, int* width, int* height, char** data_ret);


// ============================================================================
// wxXBMHandler implementation
// ============================================================================

IMPLEMENT_DYNAMIC_CLASS(wxXBMHandler,wxImageHandler)

// ----------------------------------------------------------------------------
// reading PNGs
// ----------------------------------------------------------------------------

bool wxXBMHandler::DoCanRead( wxInputStream& stream )
{
    unsigned char hdr[4];

    if ( !stream.Read(hdr, WXSIZEOF(hdr)) )
        return false;

    return memcmp(hdr, "#def", WXSIZEOF(hdr)) == 0;
}

bool wxXBMHandler::LoadFile(wxImage *image,
                       wxInputStream& stream,
                       bool verbose,
                       int WXUNUSED(index))
{
    char* data = NULL;
    int w = 0;
    int h = 0;

    if (!ReadDataFromBitmapFile(stream, & w, & h, & data))
        return false;

    wxBitmap bitmap(data, w, h);
    (*image) = bitmap.ConvertToImage();

    free(data);

    return image->Ok();
}


/*
 * FIG : Facility for Interactive Generation of figures
 * Copyright (c) 1989-2002 by Brian V. Smith
 * Parts Copyright, 1987, Massachusetts Institute of Technology
 *
 * Any party obtaining a copy of these files is granted, free of charge, a
 * full and unrestricted irrevocable, world-wide, paid up, royalty-free,
 * nonexclusive right and license to deal in this software and
 * documentation files (the "Software"), including without limitation the
 * rights to use, copy, modify, merge, publish and/or distribute copies of
 * the Software, and to permit persons who receive copies from any such
 * party to do so, with the only requirement being that this copyright
 * notice remain intact.
 *
 */


/* The following is a modified version of the
   XReadBitmapFromFile() routine from the X11R5 distribution.
   This version reads the XBM file into a data array rather
   than creating the pixmap directly.
   Also, it will uncompress or gunzip the file if necessary.
*/

/* $XConsortium: XRdBitF.c,v 1.15 91/02/01 16:34:46 gildea Exp $ */
/* Copyright, 1987, Massachusetts Institute of Technology */

/*
 * Any party obtaining a copy of these files is granted, free of charge, a
 * full and unrestricted irrevocable, world-wide, paid up, royalty-free,
 * nonexclusive right and license to deal in this software and
 * documentation files (the "Software"), including without limitation the
 * rights to use, copy, modify, merge, publish and/or distribute copies of
 * the Software, and to permit persons who receive copies from any such
 * party to do so, with the only requirement being that this copyright
 * notice remain intact.
*/

/*
 *  Code to read bitmaps from disk files. Interprets
 *  data from X10 and X11 bitmap files.
 *
 *  Modified for speedup by Jim Becker, changed image
 *  data parsing logic (removed some fscanf()s).
 *  Aug 5, 1988
 *
 * Note that this file and ../Xmu/RdBitF.c look very similar....  Keep them
 * that way (but don't use common source code so that people can have one
 * without the other).
 */

#define MAX_SIZE 255

/* shared data for the image read/parse logic */
static short hexTable[256];     /* conversion value */
static bool initialized = false;    /* easier to fill in at run time */


/*
 *  Table index for the hex values. Initialized once, first time.
 *  Used for translation value or delimiter significance lookup.
 */
static void
initHexTable()
{
    /*
     * We build the table at run time for several reasons:
     *
     *     1.  portable to non-ASCII machines.
     *     2.  still reentrant since we set the init flag after setting table.
     *     3.  easier to extend.
     *     4.  less prone to bugs.
     */
    hexTable[(int) '0'] = 0;    hexTable[(int) '1'] = 1;
    hexTable[(int) '2'] = 2;    hexTable[(int) '3'] = 3;
    hexTable[(int) '4'] = 4;    hexTable[(int) '5'] = 5;
    hexTable[(int) '6'] = 6;    hexTable[(int) '7'] = 7;
    hexTable[(int) '8'] = 8;    hexTable[(int) '9'] = 9;
    hexTable[(int) 'A'] = 10;   hexTable[(int) 'B'] = 11;
    hexTable[(int) 'C'] = 12;   hexTable[(int) 'D'] = 13;
    hexTable[(int) 'E'] = 14;   hexTable[(int) 'F'] = 15;
    hexTable[(int) 'a'] = 10;   hexTable[(int) 'b'] = 11;
    hexTable[(int) 'c'] = 12;   hexTable[(int) 'd'] = 13;
    hexTable[(int) 'e'] = 14;   hexTable[(int) 'f'] = 15;

    /* delimiters of significance are flagged w/ negative value */
    hexTable[(int) ' '] = -1;   hexTable[(int) ','] = -1;
    hexTable[(int) '}'] = -1;   hexTable[(int) '\n'] = -1;
    hexTable[(int) '\t'] = -1;

    initialized = true;
}

/*
 *  read next hex value in the input stream, return -1 if EOF
 */
static int
NextInt(wxInputStream& fstream)
{
    int ch;
    int value = 0;
    int ret_value = 0;
    int gotone = 0;
    int done = 0;

    /* loop, accumulate hex value until find delimiter  */
    /* skip any initial delimiters found in read stream */

    while (!done) {
    ch = fstream.GetC();
    if (fstream.Eof()) {
        value   = -1;
        done++;
    } else {
        /* trim high bits, check type and accumulate */
        ch &= 0xff;
        if (isascii(ch) && isxdigit(ch)) {
        value = (value << 4) + hexTable[ch];
        gotone++;
        } else if ((hexTable[ch]) < 0 && gotone)
          done++;
    }
    }

#if 1
    return value;
#else
    ret_value = 0;
    if (value & 0x80)
    ret_value |= 0x01;
    if (value & 0x40)
    ret_value |= 0x02;
    if (value & 0x20)
    ret_value |= 0x04;
    if (value & 0x10)
    ret_value |= 0x08;
    if (value & 0x08)
    ret_value |= 0x10;
    if (value & 0x04)
    ret_value |= 0x20;
    if (value & 0x02)
    ret_value |= 0x40;
    if (value & 0x01)
    ret_value |= 0x80;
    return ret_value;
#endif

}

static bool ReadLine(wxInputStream& stream, char* line)
{
    wxTextInputStream textStream(stream);
    wxString str = textStream.ReadLine();

    size_t i;
    for (i = 0; i < str.Length(); i++)
        line[i] = str[i];
    line[i] = 0;

    if (stream.Eof() && str.Length() == 0)
        return false;
    else
        return true;

#if 0
    int i = 0;
    while (true)
    {
        char ch = stream.GetC();
        if (stream.Eof())
        {
            line[i] = 0;
            if (i > 0)
                return true;
            else
                return false;
        }
        else
        {
            if (ch == 10 ||
            line[i] = ch;
            i ++;
        }
    }
#endif
    return true;
}

bool ReadDataFromBitmapFile(wxInputStream& stream, int* width, int* height, char** data_ret)
{
    char *data = NULL;          /* working variable */
    char line[MAX_SIZE];        /* input line from file */
    int size;               /* number of bytes of data */
    char name_and_type[MAX_SIZE];   /* an input line */
    char *type;             /* for parsing */
    int value;              /* from an input line */
    int version10p;         /* boolean, old format */
    int padding;            /* to handle alignment */
    // int bytes_per_line;          /* per scanline of data */
    unsigned int ww = 0;        /* width */
    unsigned int hh = 0;        /* height */

    /* first time initialization */
    if (initialized == false)
    initHexTable();

    /* error cleanup and return macro   */
#define RETURN(code)  { if (data) free (data); \
            return code; }

    while (ReadLine(stream, line)) {
    if (strlen(line) == MAX_SIZE-1) {
        RETURN (false);
    }
    if (sscanf(line,"#define %s %d",name_and_type,&value) == 2) {
        if (!(type = strrchr(name_and_type, '_')))
          type = name_and_type;
        else
          type++;

        if (!strcmp("width", type))
          ww = (unsigned int) value;
        if (!strcmp("height", type))
          hh = (unsigned int) value;
        continue;
    }

    if (sscanf(line, "static short %s = {", name_and_type) == 1)
      version10p = 1;
    else if (sscanf(line,"static unsigned char %s = {",name_and_type) == 1)
      version10p = 0;
    else if (sscanf(line, "static char %s = {", name_and_type) == 1)
      version10p = 0;
    else
      continue;

    if (!(type = strrchr(name_and_type, '_')))
      type = name_and_type;
    else
      type++;

    if (strcmp("bits[]", type))
      continue;

    if (!ww || !hh)
      RETURN (false);

    if ((ww % 16) && ((ww % 16) < 9) && version10p)
      padding = 1;
    else
      padding = 0;

    int bytes_per_line = (ww+7)/8 + padding;

    size = bytes_per_line * hh;
    // size = ww * hh / 8;

    data = (char *) malloc ((unsigned int) size);
    if (!data)
      RETURN (false);

#if 0
    if (version10p) {
        char *ptr;
        int bytes;

        for (bytes=0, ptr=data; bytes<size; (bytes += 2)) {
        if ((value = NextInt(stream)) < 0)
          RETURN (false);
        *(ptr++) = value;
        if (!padding || ((bytes+2) % bytes_per_line))
          *(ptr++) = value >> 8;
        }
    } else
#endif
    {
        char *ptr;
        int bytes;

        for (bytes=0, ptr=data; bytes<size; bytes++, ptr++) {
        if ((value = NextInt(stream)) < 0)
          RETURN (false);
        *ptr=value;
        }
    }
    }                   /* end while */

    if (data == NULL) {
    RETURN (false);
    }

    *data_ret = data;
    *width = ww;
    *height = hh;

    /* don't free the data pointer */
    return (true);
}
