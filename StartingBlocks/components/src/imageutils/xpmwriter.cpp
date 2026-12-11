/////////////////////////////////////////////////////////////////////////////
// Name:        xpmwriter.cpp
// Purpose:     XPM writer class
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-20
// RCS-ID:      $Id: xpmwriter.cpp,v 1.1 2005/12/01 06:51:08 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/file.h"
#include "wx/wfstream.h"
#include "wx/image.h"
#include "wx/quantize.h"
#include "wx/utils.h"

#include "imageutils/xpmwriter.h"
#include "fileutils/fileutils.h"

/*
 * A class for writing XPM files.
 */

#if 0
#define ActualMaxCixels  2*92
#define MaxCixels  92

static const char
    Cixel[MaxCixels+1] = " .XoO+@#$%&*=-;:>,<1234567890qwertyuipasdfghjk"
                         "lzxcvbnmMNBVCZASDFGHJKLPIUYTREWQ!~^/()_`'][{}|";
#endif

IMPLEMENT_CLASS(wxXPMWriter, wxObject)

/// Constructor
wxXPMWriter::wxXPMWriter()
{
    m_colourCount = 0;
}

/// Write an XPM file given a wxImage.
bool wxXPMWriter::WriteImage(wxImage& image, const wxString& filename)
{
    // Let's try to reduce the colours to 256 if possible; if
    // not possible, we'll just get a very large file.
    // Should be a parameter for WriteImage.
    wxImage reducedImage;
    wxImage* imageToWrite = & image;

    int maxColourCount = 256;
    int cols = image.CountColours();
    if (cols > maxColourCount )
    {
        wxQuantize::Quantize(image, reducedImage, NULL, maxColourCount);

        cols = reducedImage.CountColours();
        imageToWrite = & reducedImage;
    }

    return imageToWrite->SaveFile(filename, wxBITMAP_TYPE_XPM);

#if 0
    // Copy of wxWidgets code
    wxFileOutputStream stream(filename);
    if (!stream.Ok())
    {
        wxMessageBox(_("Sorry, could not open file."), _("XPM Write Problem"),
            wxOK|wxICON_EXCLAMATION);
        return FALSE;
    }
    wxString tmp;
    char tmp_c;

    // 1. count colours:
    #define MaxCixels  92
    static const char Cixel[MaxCixels+1] =
                         " .XoO+@#$%&*=-;:>,<1234567890qwertyuipasdfghjk"
                         "lzxcvbnmMNBVCZASDFGHJKLPIUYTREWQ!~^/()_`'][{}|";
    int chars_per_pixel;
    int i, j, k;

    cols = imageToWrite->CountColours();
    chars_per_pixel = 1;
    for ( k = MaxCixels; cols > k; k *= MaxCixels)
        chars_per_pixel++;

    // 2. write the header:
    wxString sName = wxFileNameFromPath(filename);
    ileUtilities::StripExtension(sName);
    sName += wxT("_xpm");

    if ( imageToWrite->HasOption(wxIMAGE_OPTION_FILENAME) )
    {
        wxSplitPath(imageToWrite->GetOption(wxIMAGE_OPTION_FILENAME),
                    NULL, &sName, NULL);
        sName << wxT("_xpm");
    }

    if ( !sName.IsEmpty() )
        sName = wxString(wxT("/* XPM */\nstatic char *")) + sName;
    else
        sName = wxT("/* XPM */\nstatic char *xpm_data");
    stream.Write( (const char*) sName.ToAscii(), sName.Len() );

    char tmpbuf[200];
    // VS: 200b is safe upper bound for anything produced by sprintf below
    //     (<101 bytes the string, neither %i can expand into more than 10 chars)
    sprintf(tmpbuf,
               "[] = {\n"
               "/* columns rows colors chars-per-pixel */\n"
               "\"%i %i %i %i\",\n",
               imageToWrite->GetWidth(), imageToWrite->GetHeight(), cols, chars_per_pixel);
    stream.Write(tmpbuf, strlen(tmpbuf));

    // 3. create color symbols table:
    wxImageHistogram histogram;
    imageToWrite->ComputeHistogram(histogram);

    char *symbols_data = new char[cols * (chars_per_pixel+1)];
    char **symbols = new char*[cols];

    // 2a. find mask colour:
    unsigned long mask_key = 0x1000000 /*invalid RGB value*/;
    if (imageToWrite->HasMask())
        mask_key = (imageToWrite->GetMaskRed() << 16) |
                   (imageToWrite->GetMaskGreen() << 8) | imageToWrite->GetMaskBlue();

    // 2b. generate colour table:
    for (wxImageHistogram::iterator entry = histogram.begin();
         entry != histogram.end(); entry++ )
    {
        unsigned long index = entry->second.index;
        symbols[index] = symbols_data + index * (chars_per_pixel+1);
        char *sym = symbols[index];

        k = index % MaxCixels;
        sym[0] = Cixel[k];
        for (j = 1; j < chars_per_pixel; j++)
        {
            k = ((index - k) / MaxCixels) % MaxCixels;
            sym[j] = Cixel[k];
        }
        sym[j] = '\0';

        unsigned long key = entry->first;

        if (key == 0)
            sprintf( tmpbuf, "\"%s c Black\",\n", sym);
        else if (key == mask_key)
            sprintf( tmpbuf, "\"%s c None\",\n", sym);
        else
        {
            char rbuf[3];
            wxDecToHex( (unsigned char)(key >> 16), rbuf );
            char gbuf[3];
            wxDecToHex( (unsigned char)(key >> 8), gbuf );
            char bbuf[3];
            wxDecToHex( (unsigned char)(key), bbuf );
            sprintf( tmpbuf, "\"%s c #%s%s%s\",\n", sym, rbuf, gbuf, bbuf );
        }
        stream.Write( tmpbuf, strlen(tmpbuf) );
    }

    tmp = wxT("/* pixels */\n");
    stream.Write( (const char*) tmp.ToAscii(), tmp.Length() );

    unsigned char *data = imageToWrite->GetData();
    for (j = 0; j < imageToWrite->GetHeight(); j++)
    {
        tmp_c = '\"'; stream.Write(&tmp_c, 1);
        for (i = 0; i < imageToWrite->GetWidth(); i++, data += 3)
        {
            unsigned long key = (data[0] << 16) | (data[1] << 8) | (data[2]);
            stream.Write(symbols[histogram[key].index], chars_per_pixel);
        }
        tmp_c = '\"'; stream.Write(&tmp_c, 1);
        if ( j + 1 < imageToWrite->GetHeight() )
        {
            tmp_c = ','; stream.Write(&tmp_c, 1);
        }
        tmp_c = '\n'; stream.Write(&tmp_c, 1);
    }
    tmp = wxT("};\n");
    stream.Write( (const char*) tmp.ToAscii(), 3 );

    // Clean up:
    delete[] symbols;
    delete[] symbols_data;

    return TRUE;
#endif

#if 0
    // My effort
    wxImage reducedImage;
    wxImage* imageToWrite = & image;

    int colourCount = CountColours(image);
    if (colourCount > ActualMaxCixels )
    {
        wxQuantize::Quantize(image, reducedImage, NULL, ActualMaxCixels);

        colourCount = CountColours(reducedImage);
        if (colourCount > ActualMaxCixels)
            return FALSE;
        imageToWrite = & reducedImage;
    }

    wxString xpmName(wxFileNameFromPath(filename));
    FileUtilities::StripExtension(xpmName);
    xpmName += wxT("_xpm");

    wxString xpmStr = wxT("/* XPM */\nstatic const char *");
    xpmStr << xpmName << wxT("[] = {\n");

    wxString str;
    int charsPerPixel = (colourCount >= MaxCixels) ? 2 : 1;

    str.Printf(wxT("\"%d %d %d %d\",\n"), image.GetWidth(), image.GetHeight(), colourCount, charsPerPixel);
    xpmStr << str;

    /// Write the colour map
    int i;
    for (i = 0; i < colourCount; i++)
    {
        wxString hex(wxT("#"));

        hex += wxDecToHex(m_red[i]);
        hex += wxDecToHex(m_green[i]);
        hex += wxDecToHex(m_blue[i]);

        if (image.HasMask() && m_red[i] == image.GetMaskRed() &&
            m_green[i] == image.GetMaskGreen() &&
            m_blue[i] == image.GetMaskBlue())
        {
            hex = wxT("None");
        }

        int cixelIndex = i;

        // Add an extra character
        if (cixelIndex >= MaxCixels)
        {
            cixelIndex = cixelIndex - 92;
            str.Printf(wxT("\"%c.\tc %s\",\n"), Cixel[cixelIndex], hex.c_str());
        }
        else
        {
            if (charsPerPixel == 2)
                str.Printf(wxT("\"%c \tc %s\",\n"), Cixel[cixelIndex], hex.c_str());
            else
                str.Printf(wxT("\"%c\tc %s\",\n"), Cixel[cixelIndex], hex.c_str());
        }
        xpmStr << str;
    }

    /// Write the data
    int row, col;
    int noCols = image.GetWidth();
    int noRows = image.GetHeight();
    unsigned char r, g, b;

    for (row = 0; row < noRows; row ++)
    {
        xpmStr += wxT("\"");
        for (col = 0; col < noCols; col ++)
        {
            r = imageToWrite->GetRed(col, row);
            g = imageToWrite->GetGreen(col, row);
            b = imageToWrite->GetBlue(col, row);

            int index = FindColour(r, g, b);

            wxASSERT( index != -1);
            if (index == -1)
            {
                return FALSE;
            }

            // Add an extra character
            if (index >= MaxCixels)
            {
                index = index - 92;
                xpmStr += Cixel[index];
                xpmStr += wxT('.');
            }
            else
            {
                xpmStr += Cixel[index];
                if (charsPerPixel == 2)
                    xpmStr += wxT(' ');
            }
        }
        xpmStr += wxT("\"");
        if (row < (noRows-1))
            xpmStr += wxT(",\n");
    }

    xpmStr += wxT("};\n");

    {
        wxFile file(filename, wxFile::write);
        if (!file.IsOpened())
        {
            wxMessageBox(_("Sorry, could not open file."), _("XPM Write Problem"),
                wxOK|wxICON_EXCLAMATION);
            return FALSE;
        }

        file.Write((const void*) xpmStr.c_str(), xpmStr.Length());
    }
#endif

    return TRUE;
}

/// Count the number of colours.
/// If the return value is 257, this means there are at least
/// 257 colours and we've stopped counting.
int wxXPMWriter::CountColours(wxImage& image)
{
    m_colourCount = 0;
    int row, col;
    int noCols = image.GetWidth();
    int noRows = image.GetHeight();
    unsigned char r, g, b;

    for (row = 0; row < noRows; row ++)
    {
        for (col = 0; col < noCols; col ++)
        {
            r = image.GetRed(col, row);
            g = image.GetGreen(col, row);
            b = image.GetBlue(col, row);

            int index = FindColour(r, g, b);
            if (index == -1)
            {
                // Allocate a new index
                if (m_colourCount == 256)
                {
                    return m_colourCount + 1;
                }

                m_red[m_colourCount] = r;
                m_green[m_colourCount] = g;
                m_blue[m_colourCount] = b;
                m_colourCount ++;
            }
        }
    }
    return m_colourCount;
}

/// Find the index for this colour, or -1 if doesn't yet exist.
int wxXPMWriter::FindColour(unsigned char r, unsigned char g, unsigned char b)
{
    int i;
    for (i = 0; i < m_colourCount; i++)
    {
        if (m_red[i] == r && m_green[i] == g && m_blue[i] == b)
            return i;
    }
    return -1;
}

