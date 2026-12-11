/////////////////////////////////////////////////////////////////////////////
// Name:        imageutils.h
// Purpose:     Image utility functions for GIFT
// Author:      Chris Breeze
// Modified by: 
// Created:     
// RCS-ID:      $Id: imageutils.h,v 1.2 2004-04-22 18:25:22+01 chris Exp chris $
// Copyright:   (c) Chris Breeze
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _IMAGE_UTILS_H_
#define _IMAGE_UTILS_H_

// create a viewing called 'dest' JPEG from JPEG 'src'
bool gaCreateViewingJpeg(
				const wxString& src, const wxString& dest,
				const wxSize& maxMainSize, int mainQuality,
				const wxSize& maxThumbSize, int thumbQuality
				);

// load a JPEG image into a wxBitmap
void gaLoadJpegImage(const wxString& name, const wxSize& maxSize, wxBitmap& bitmap);

// load a JPEG thumbnail image into a wxImage
void gaLoadJpegThumbnailImage(const wxString& name, const wxSize& maxSize, wxImage& image);

// read the value of the EXIF Orientation tag
void gaReadJpegOrientation(const wxString& name, int& orientation);

#if !wxCHECK_VERSION(2,9,0)
// Constants for wxImage::Scale() for determining the level of quality
enum wxImageResizeQuality
{
    // different image resizing algorithms used by Scale() and Rescale()
    wxIMAGE_EX_QUALITY_NEAREST = 0,
    wxIMAGE_EX_QUALITY_BILINEAR = 1,
    wxIMAGE_EX_QUALITY_BICUBIC = 2,

    // default quality is low (but fast)
    wxIMAGE_EX_QUALITY_NORMAL = wxIMAGE_EX_QUALITY_NEAREST,

    // highest (but best) quality
    wxIMAGE_EX_QUALITY_HIGH = wxIMAGE_EX_QUALITY_BICUBIC
};
#endif

class wxImageScaler
{
public:
    wxImageScaler(wxImage* image)
    {
        m_image = image;
    }

    wxImage ResampleBilinear(int width, int height) const;

public:
    wxImage* m_image;

};

// Miscellaneous utilities
class ImageUtilities
{
public:
    ImageUtilities() {}

    /// Remove white space around the image
    static bool AutoCrop(const wxImage& image, wxImage& newImage);

    /// Draw a transparent image on the specified background,
    /// and replace the original bitmap.
    static bool DrawBitmapOnBackground(wxBitmap& bitmap, const wxColour& colour);

    /// wxWidgets-version independent disabled bitmap creator
    static wxBitmap ConvertToDisabled(const wxBitmap& bitmap, unsigned char brightness = 255);

    /// Convert to alpha
    static bool ConvertMaskToAlpha(wxImage& image);

    /// Utilities
    static unsigned char AlphaBlend(unsigned char fg, unsigned char bg,
                                       double alpha);
    static void MakeDisabled(unsigned char* r, unsigned char* g, unsigned char* b,
                                unsigned char brightness);

    /// Find the width and height of an SVG file
    static bool SVGFindSize(const wxString& filename, wxString& widthStr, wxString& heightStr);

    /// Find the width and height of an SVG file, and units
    static bool SVGFindSize(const wxString& filename, double& width, double& height, wxString& widthUnits, wxString& heightUnits);

    /// Splits number from units
    static bool ParseDimension(const wxString& dim, double& value, wxString& units);
};

#endif
    // _IMAGE_UTILS_H_
