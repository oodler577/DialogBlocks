/////////////////////////////////////////////////////////////////////////////
// Name:        xpmwriter.h
// Purpose:     XPM writer class
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-20
// RCS-ID:      $Id: xpmwriter.h,v 1.2 2007/07/18 19:07:59 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_XPMWRITER_H_
#define _WX_XPMWRITER_H_

/*!
 * \brief A class for writing XPM files.
 */

class wxXPMWriter: public wxObject
{
    DECLARE_CLASS(wxXPMWriter)
  public:

    /// Constructor.
    wxXPMWriter();

// Operations

    /// Create a string containing the XPM image given a wxImage.
    bool CreateXPM(wxImage& image, const wxString& xpmName, wxString& xpmStr);

    /// Write an XPM file given a wxImage.
    bool WriteImage(wxImage& image, const wxString& filename, const wxString xpmName = wxEmptyString);

// Helpers

    /// Count the number of colours.
    int CountColours(wxImage& image);

    /// Find the index for this colour, or -1 if doesn't yet exist.
    int FindColour(unsigned char r, unsigned char g, unsigned char b);

// Accessors

protected:
    int m_colourCount;
    unsigned char m_red[256];
    unsigned char m_green[256];
    unsigned char m_blue[256];
};

#endif
  // _WX_XPMWRITER_H_

