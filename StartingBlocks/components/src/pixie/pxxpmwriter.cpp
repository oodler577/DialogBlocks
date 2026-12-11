/////////////////////////////////////////////////////////////////////////////
// Name:        xpxwriter.cpp
// Purpose:     XPM writer class
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-20
// RCS-ID:      $Id: xpxwriter.cpp,v 1.6 2007/07/18 19:07:59 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#include "wx/file.h"
#include "wx/image.h"
#include "wx/quantize.h"
#include "wx/utils.h"
#include "wx/sstream.h"

#include "pixie/pxxpmwriter.h"
#include "pixie/pxutils.h"

/*
 * A class for writing XPM files.
 */

IMPLEMENT_CLASS(wxXPMWriter, wxObject)

/// Constructor
wxXPMWriter::wxXPMWriter()
{
    m_colourCount = 0;
}

/// Write an XPM file given a wxImage.
bool wxXPMWriter::CreateXPM(wxImage& image, const wxString& xpxName, wxString& xpxStr)
{
    // Let's try to reduce the colours to 256 if possible; if
    // not possible, we'll just get a very large file.
    // Should be a parameter for WriteImage.
    wxImage reducedImage;

    wxImage* imageToWrite = & image;
#if 0
    int maxColourCount = 256;
    int cols = image.CountColours();
    if (cols > maxColourCount )
    {
        wxQuantize::Quantize(image, reducedImage, NULL, maxColourCount);

        cols = reducedImage.CountColours();
        imageToWrite = & reducedImage;
    }
#endif

    if (imageToWrite->HasAlpha())
        imageToWrite->ConvertAlphaToMask();

    wxStringOutputStream stream(& xpxStr);

    wxString xpxName1(xpxName);
    if (xpxName1.Right(4) == wxT("_xpx"))
        xpxName1 = xpxName1.Left(xpxName1.Length() - 4);

    imageToWrite->SetOption(wxIMAGE_OPTION_FILENAME, xpxName1);

    if (imageToWrite->SaveFile(stream, wxBITMAP_TYPE_XPM))
    {
#if 0
        // Fixme: probably shouldn't store XPM data as a string(?)
        // What about unwanted Unicode conversion?
        size_t len = stream.GetSize();
        wxChar* buf = xpxStr.GetWriteBuf(len+1);
        stream.CopyTo(buf, len);
        buf[len] = 0;
        xpxStr.UngetWriteBuf();
#endif
        return TRUE;
    }
    else
        return FALSE;

}

/// Convert filename to valid XPM (C++) name
static wxString ConvertFilenameToXPMName(const wxString& filename)
{
    wxString str(wxFileNameFromPath(filename));
    pxStripExtension(str);

    str.Replace(wxT(" "), wxT("_"));
    str.Replace(wxT("-"), wxT("_"));
    
    return str;
}

/// Write an XPM file given a wxImage.
bool wxXPMWriter::WriteImage(wxImage& image, const wxString& filename, const wxString xpxName)
{
    wxString xpxName1 = xpxName;
    if (xpxName1.IsEmpty())
        xpxName1 = ConvertFilenameToXPMName(filename);

    wxString xpxStr;
    if (!CreateXPM(image, xpxName1, xpxStr))
        return FALSE;

    {
        wxFile file(filename, wxFile::write);
        if (!file.IsOpened())
        {
            wxMessageBox(wxString::Format(_("Sorry, could not open file %s."), filename.c_str()), _("XPM Write Problem"),
                wxOK|wxICON_EXCLAMATION);
            return FALSE;
        }
        
        file.Write(xpxStr, wxConvISO8859_1);
    }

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

