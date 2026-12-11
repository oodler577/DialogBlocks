/////////////////////////////////////////////////////////////////////////////
// Name:        imageutils.cpp
// Purpose:     Image utility functions
// Author:      Chris Breeze et al
// Modified by: 
// Created:     
// RCS-ID:      $Id: imageutils.cpp,v 1.2 2004-04-22 18:25:21+01 chris Exp chris $
// Copyright:   (c) Chris Breeze
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include <setjmp.h>
#include <sys/stat.h>
extern "C"
{
    #if defined(__WXMSW__)
        #define XMD_H
    #endif
#include "../src/jpeg/jpeglib.h"
}

// Set to 1 to use setjmp instead of catch/throw, and if possible don't exit when we encounter
// a JPEG image problem.
#define USE_SETJMP 1

#include "wx/image.h"

#include "imageutils/imageutils.h"
#include "fileutils/fileutils.h"
#include "datautils/datautils.h"

#ifdef JPEG_METHOD_LINKAGE
    #define CPP_METHODDEF(type) extern "C" METHODDEF(type)
#else // not using our jmorecfg.h header
    #define CPP_METHODDEF(type) METHODDEF(type)
#endif

// EXIF tags
const int ExifJPEGInterchangeFormatTag = 0x201;
const int ExifJPEGInterchangeFormatLengthTag = 0x202;
const int ExifCompressionTag = 0x103;
const int ExifOrientationTag = 0x112;
const int ExifJPEGCompressionValue = 6;

// JPEG markers
const int SOI = 0xd8;
const int EOI = 0xd9;
const int APP0 = JPEG_APP0;
const int APP1 = APP0 + 1;
const int APP13 = APP0 + 13;

class gaImage
{
public:
	gaImage(JOCTET* data, int width, int height);
	virtual ~gaImage();

protected:
	JOCTET* m_data;
	int m_width;
	int m_height;
};

gaImage::gaImage(JOCTET* data, int width, int height)
	: m_data(data)
	, m_width(width)
	, m_height(height)
{
}

gaImage::~gaImage()
{
	delete [] m_data;
}


static long readLong(char* ptr, bool intelAlignment)
{
	unsigned char ch1 = *ptr++;
	unsigned char ch2 = *ptr++;
	unsigned char ch3 = *ptr++;
	unsigned char ch4 = *ptr++;
	if (intelAlignment) return ch1 + (ch2 << 8) + (ch3 << 16) + (ch4 << 24);
	return ch4 + (ch3 << 8) + (ch2 << 16) + (ch1 << 24);
}

static short readShort(char* ptr, bool intelAlignment)
{
	unsigned char ch1 = *ptr++;
	unsigned char ch2 = *ptr++;
	if (intelAlignment) return ch1 + (ch2 << 8);
	return ch2 + (ch1 << 8);
}

static void writeShort(char* ptr, short value, bool intelAlignment)
{
	if (intelAlignment)
	{
		*ptr++ = value & 0xff;
		*ptr++ = (value >> 8) & 0xff;
	}
	else
	{
		*ptr++ = (value >> 8) & 0xff;
		*ptr++ = value & 0xff;
	}
}

static void writeLong(char* ptr, long value, bool intelAlignment)
{
	if (intelAlignment)
	{
		*ptr++ = value & 0xff;
		*ptr++ = (value >> 8) & 0xff;
		*ptr++ = (value >> 16) & 0xff;
		*ptr++ = (value >> 24) & 0xff;
	}
	else
	{
		*ptr++ = (value >> 24) & 0xff;
		*ptr++ = (value >> 16) & 0xff;
		*ptr++ = (value >> 8) & 0xff;
		*ptr++ = value & 0xff;
	}
}

static int readShort(FILE* fp, bool intelAlignment)
{
	char buf[2];
	fread(buf, 1, 2, fp);
	return readShort(buf, intelAlignment);
}

static int readLong(FILE* fp, bool intelAlignment)
{
	char buf[4];
	fread(buf, 1, 4, fp);
	return readLong(buf, intelAlignment);
}

#if USE_SETJMP
struct gift_error_mgr {
  struct jpeg_error_mgr pub;    /* "public" fields */

  jmp_buf setjmp_buffer;    /* for return to caller */
};

typedef struct gift_error_mgr * wx_error_ptr;
#endif

// called when libjpeg has a fatal error
CPP_METHODDEF(void)
GIFT_error_exit (j_common_ptr cinfo)
{
#if USE_SETJMP
  /* cinfo->err really points to a gift_error_mgr struct, so coerce pointer */
  wx_error_ptr myerr = (wx_error_ptr) cinfo->err;

  /* Always display the message. */
  /* We could postpone this until after returning, if we chose. */
  (*cinfo->err->output_message) (cinfo);

  /* Return control to the setjmp point */
  longjmp(myerr->setjmp_buffer, 1);
#else
  /* Always display the message */
  (*cinfo->err->output_message) (cinfo);

  /* Let the memory manager delete any temp files before we die */
  jpeg_destroy(cinfo);

  exit(EXIT_FAILURE);
#endif
}

// Called when libjpeg wants to output an error message
CPP_METHODDEF(void)
GIFT_output_jpeg_message (j_common_ptr cinfo)
{
#if !USE_SETJMP
  char buffer[JMSG_LENGTH_MAX];

  /* Create the message */
  (*cinfo->err->format_message) (cinfo, buffer);

  throw wxString(wxString::FromAscii(buffer));
#endif
}

// Setup BreezeBrowser error message handler
struct jpeg_error_mgr*
GIFT_setup_jpeg_error(
#if USE_SETJMP
                      struct gift_error_mgr* err
#else
                      struct jpeg_error_mgr* err
#endif
                      )
{
#if USE_SETJMP
	::jpeg_std_error(& (err->pub));
	err->pub.output_message = GIFT_output_jpeg_message;
	err->pub.error_exit = GIFT_error_exit;
	return & err->pub;
#else
	::jpeg_std_error(err);
	err->output_message = GIFT_output_jpeg_message;
	err->error_exit = GIFT_error_exit;
	return err;
#endif
}

typedef struct {
  struct jpeg_destination_mgr pub; /* public fields */

  JOCTET buffer[80 * 1024];		/* start of buffer */
  JOCTET buf[80 * 1024];
  size_t size;			/* size of buffer */
} my_destination_mgr;

typedef my_destination_mgr * my_dest_ptr;

/*
 * Initialize destination --- called by jpeg_start_compress
 * before any data is actually written.
 */

CPP_METHODDEF(void)
init_destination (j_compress_ptr cinfo)
{
	my_dest_ptr dest = (my_dest_ptr) cinfo->dest;
	dest->pub.next_output_byte = dest->buf;
	dest->pub.free_in_buffer = sizeof(dest->buf);
	dest->size = 0;
}

#if wxCHECK_VERSION(3,1,2)
CPP_METHODDEF(boolean)
#else
CPP_METHODDEF(wxjpeg_boolean)
#endif
empty_output_buffer (j_compress_ptr cinfo)
{
	my_dest_ptr dest = (my_dest_ptr) cinfo->dest;
	size_t datacount = sizeof(dest->buf) - dest->pub.free_in_buffer;
	memcpy(&dest->buffer[dest->size], dest->buf, datacount);
	dest->size += datacount;

	dest->pub.next_output_byte = dest->buf;
	dest->pub.free_in_buffer = sizeof(dest->buf);
	return TRUE;
}


CPP_METHODDEF(void)
term_destination (j_compress_ptr cinfo)
{
	my_dest_ptr dest = (my_dest_ptr) cinfo->dest;
	size_t datacount = sizeof(dest->buf) - dest->pub.free_in_buffer;
	memcpy(&dest->buffer[dest->size], dest->buf, datacount);
	dest->size += datacount;
}

void jpeg_memory_dest(struct jpeg_compress_struct* cinfo, size_t WXUNUSED(length))
{
	my_dest_ptr dest;
	if (cinfo->dest == NULL)
	{	/* first time for this JPEG object? */
		cinfo->dest = (struct jpeg_destination_mgr *)
			(*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_PERMANENT,
			sizeof(my_destination_mgr));
		dest = (my_dest_ptr) cinfo->dest;
	}
	dest = (my_dest_ptr) cinfo->dest;
	dest->pub.init_destination = init_destination;
	dest->pub.empty_output_buffer = empty_output_buffer;
	dest->pub.term_destination = term_destination;
}

void gaRotateImage(JOCTET*& src_image, wxSize& size, int degrees)
{
	if (!src_image) return;
	degrees = ((degrees % 360) + 360) % 360;
	if (degrees != 90 && degrees != 180 && degrees != 270) return;

	// take a copy of src_image and rotate it and
	// then write it back to src_image
	int depth = 3;
	int width = size.x;
	int height = size.y;
	JOCTET* buffer = new JOCTET[width * height * depth];
	memcpy(buffer, src_image, width * height * depth);

	JOCTET* src = buffer;
	JOCTET* dest = src_image;

	int xstep = 0;
	int ystep = 0;
	switch (degrees)
	{
	case 90:
		{
			int temp = width;
			width = height;
			height = temp;
			src += depth * (width - 1) * height;
			xstep = -depth * (height + 1);
			ystep = depth * (height * width + 1);
		}
		break;

	case 270:
		{
			int temp = width;
			width = height;
			height = temp;
			src += depth * (height - 1);
			xstep = depth * (height - 1);
			ystep = -depth * (height * width + 1);
		}
		break;

	case 180:
		{
			src += depth * (width * height - 1);
			xstep = -2 * depth;
			ystep = 0;
		}
		break;
	}

	if (depth == 3)
	{
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				*dest++ = *src++;
				*dest++ = *src++;
				*dest++ = *src++;
				src += xstep;
			}
			src += ystep;
		}
	}
	else if (depth == 6)
	{
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				*dest++ = *src++;
				*dest++ = *src++;
				*dest++ = *src++;
				*dest++ = *src++;
				*dest++ = *src++;
				*dest++ = *src++;
				src += xstep;
			}
			src += ystep;
		}
	}
	else
	{
		// assume depth is 1
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				*dest++ = *src++;
				src += xstep;
			}
			src += ystep;
		}
	}
	delete [] buffer;
	size = wxSize(width, height);
}

void gaBilinearResize(JOCTET*& buffer, int& width, int& height, int dest_width, int dest_height)
{
	// Use bilinear interpolation to resample
	JOCTET* new_buffer = new JOCTET[dest_width * dest_height * 3];
	JOCTET* dest = new_buffer;
	double dx = (double)width / (double)dest_width;
	double dy = (double)height / (double)dest_height;
	double src_y = dy / 2.0;
	for (int y = 0; y < dest_height; y++, src_y += dy)
	{
		int k = (int)src_y;
		double b = src_y - k;
		JOCTET* src = &buffer[3 * width * k];

		double src_x = dx / 2.0;
		for (int x = 0; x < dest_width; x++, src_x += dx)
		{
			int l = (int)src_x;
			double a = src_x - l;
			JOCTET* s = &src[3 * l];
			if (l >= width - 1) s -= 3;
			double r11 = *s++;
			double g11 = *s++;
			double b11 = *s++;
			double r21 = *s++;
			double g21 = *s++;
			double b21 = *s++;
			if (k < height - 1) s += 3 * width - 6;
			else s -= 6;
			double r12 = *s++;
			double g12 = *s++;
			double b12 = *s++;
			double r22 = *s++;
			double g22 = *s++;
			double b22 = *s++;

			double ab = a * b;
			double c1 = 1.0 + ab - a - b;
			double c2 = a - ab;
			double c3 = b - ab;
			double red = r11 * c1 + r21 * c2 + r12 * c3 + r22 * ab;
			double green = g11 * c1 + g21 * c2 + g12 * c3 + g22 * ab;
			double blue = b11 * c1 + b21 * c2 + b12 * c3 + b22 * ab;
			*dest++ = (JOCTET)red;
			*dest++ = (JOCTET)green;
			*dest++ = (JOCTET)blue;
		}
	}
	delete [] buffer;
	buffer = new_buffer;
	width = dest_width;
	height = dest_height;
}

// Read a JPEG from the given file handle, resize to fit maxSize
// Returns pointer to the image data in the form of 8-bit RGB values
// and sets actualSize to the size of the image.
// Throws an exception if there is an error reading the JPEG with the error
// message in a wxString
JOCTET* gaLoadJpegImage(FILE* fp, const wxSize& maxSize, wxSize& actualSize)
{
	JOCTET* buffer = 0;
	int width = 0;
	int height = 0;
#if USE_SETJMP
    struct gift_error_mgr jerr;
#else
	struct jpeg_error_mgr jerr;
#endif
	struct jpeg_decompress_struct cinfo;

	// Initialize the JPEG decompression object with default error handling.
	cinfo.err = GIFT_setup_jpeg_error(&jerr);
	jpeg_create_decompress(&cinfo);

	// Specify data source for decompression
	jpeg_stdio_src(&cinfo, fp);

#if USE_SETJMP
    /* Establish the setjmp return context for wx_error_exit to use. */
    if (setjmp(jerr.setjmp_buffer)) {
      /* If we get here, the JPEG code has signaled an error.
       * We need to clean up the JPEG object, close the input file, and return.
       */
#if 0
        if (verbose)
        wxLogError(_("JPEG: Couldn't load - file is probably corrupted."));
#endif
      //(cinfo.src->term_source)(&cinfo);
      jpeg_destroy_decompress(&cinfo);
      //if (image->Ok()) image->Destroy();
      return NULL;
    }

#endif

	// Read file header, set default decompression parameters
#if !USE_SETJMP
 	try
#endif
	{
		(void) jpeg_read_header(&cinfo, TRUE);
	}

#if !USE_SETJMP
	catch (wxString e)
	{
		jpeg_destroy_decompress(&cinfo);
		throw e;
	}
	catch(...)
	{
		jpeg_destroy_decompress(&cinfo);
		throw wxString(wxT("Error reading JPEG image"));
	}
#endif

#if !USE_SETJMP
	try
#endif
    {
		width = (cinfo.scale_num * cinfo.image_width) / cinfo.scale_denom;
		height = (cinfo.scale_num * cinfo.image_height) / cinfo.scale_denom;

		cinfo.scale_num = 1;
		cinfo.scale_denom = 1;
		
		while (cinfo.scale_denom < 8)
		{
			if ((width & 1) == 1 || (height & 1) == 1) break;

			if (width < 2 * maxSize.x && height < 2 * maxSize.y) break;
			cinfo.scale_denom *= 2;
			width /= 2;
			height /= 2;
		}
		width = (cinfo.scale_num * cinfo.image_width) / cinfo.scale_denom;
		height = (cinfo.scale_num * cinfo.image_height) / cinfo.scale_denom;

		// Start decompressor
		(void) jpeg_start_decompress(&cinfo);

		// Process data
		JDIMENSION num_scanlines;
        wxUnusedVar(num_scanlines);
		buffer = new JOCTET[width * height * cinfo.num_components];
		while (cinfo.output_scanline < cinfo.output_height)
		{
			JOCTET* ptr = &buffer[cinfo.output_scanline * width * cinfo.num_components];
			num_scanlines = jpeg_read_scanlines(&cinfo, &ptr, 1);
		}

		if (cinfo.num_components == 1)
		{
			// Greyscale - expand image to BGR
			JOCTET* new_buffer = new JOCTET[width * height * 3];
            if (new_buffer) // JACS
            {
                for (int y = 0; y < height; y++)
                {
                    JOCTET* src = &buffer[y * width];
                    JOCTET* dest = &new_buffer[(y * width) * 3];
                    for (int x = 0; x < width; x++)
                    {
                        *dest++ = *src;
                        *dest++ = *src;
                        *dest++ = *src++;
                    }
                }
            }
			delete [] buffer;
			buffer = new_buffer;
		}

		int dest_width = width;
		int dest_height = height;

		// interpolate image to fit if it's too big
		if (dest_width > maxSize.x)
		{
			dest_width = maxSize.x;
			dest_height = (height * dest_width) / width;
		}
		if (dest_height > maxSize.y)
		{
			dest_height = maxSize.y;
			dest_width = (width * dest_height) / height;
		}

		// don't try to resize bigger than the original
		if (dest_width > width || dest_height > height)
		{
			dest_width = width;
			dest_height = height;
		}

		if (buffer && (width != dest_width || height != dest_height))
		{
			// Use bilinear interpolation to resample
			::gaBilinearResize(buffer, width, height, dest_width, dest_height);
		}
	}
#if !USE_SETJMP
    catch (wxString e)
	{
		(void) jpeg_finish_decompress(&cinfo);
		jpeg_destroy_decompress(&cinfo);
        if (buffer)
		    delete [] buffer;
		throw e;
	}
	catch(...)
	{
		(void) jpeg_finish_decompress(&cinfo);
		jpeg_destroy_decompress(&cinfo);
        if (buffer)
		    delete [] buffer;
		throw wxString(wxT("Error reading JPEG image"));
	}
#endif

	(void) jpeg_finish_decompress(&cinfo);
	jpeg_destroy_decompress(&cinfo);

	actualSize = wxSize(width, height);
	return buffer;
}

void gaWriteAPP1(
		struct jpeg_compress_struct& cinfo,	// where to write the block
		int quality,			// JPEG compression (0 to 100)
		const wxSize& size,		// size of image
		const void* image,		// pixel data in RGB format
		const wxSize& maxSize	// maximum size for the thumbnail
		)
{
	int width = size.x;
	int height = size.y;
	int dest_width = size.x;
	int dest_height = size.y;

	// interpolate image to fit if it's too big
	if (dest_width > maxSize.x)
	{
		dest_width = maxSize.x;
		dest_height = (height * dest_width) / width;
	}
	if (dest_height > maxSize.y)
	{
		dest_height = maxSize.y;
		dest_width = (width * dest_height) / height;
	}

	JOCTET* buffer = new JOCTET[size.x * size.y * 3];
	memcpy(buffer, image, size.x * size.y * 3);
	::gaBilinearResize(buffer, width, height, dest_width, dest_height);

	struct jpeg_compress_struct dstinfo;
#if USE_SETJMP
    struct gift_error_mgr jerr;
#else
    struct jpeg_error_mgr jerr;
#endif
	dstinfo.err = GIFT_setup_jpeg_error(&jerr);
	jpeg_create_compress(&dstinfo);
	jpeg_memory_dest(&dstinfo, 0);
	dstinfo.image_width = width;
	dstinfo.image_height = height;
	dstinfo.input_components = 3;
	dstinfo.in_color_space = JCS_RGB;
	jpeg_set_defaults(&dstinfo);
	jpeg_set_quality(&dstinfo, quality, TRUE);
	jpeg_start_compress(&dstinfo, TRUE);
	unsigned char* ptr = (unsigned char*)buffer;
	JSAMPROW rowPtr[1];
	for (size_t i = 0; i < dstinfo.image_height; i++)
	{
		rowPtr[0] = ptr;
		ptr += dstinfo.image_width * 3;
		jpeg_write_scanlines(&dstinfo, rowPtr, 1);
	}

	// Finish compression and release memory
	jpeg_finish_compress(&dstinfo);
	my_dest_ptr dest = (my_dest_ptr) dstinfo.dest;

	// copy the thumbnail JPEG into the buffer
	{
		int app1Size = 16 + 3 * 12 + 4 + dest->size;
		if (app1Size & 1) app1Size++;
		char* app1 = new char[app1Size];

		int i = 0;
		memcpy(&app1[i], "Exif\0\0", 6);	// 0-5: Exif identifier
		i += 6;
		int base = i;

		app1[i] = 'I'; i++;					// 6-7: intel alignment
		app1[i] = 'I'; i++;
		
		::writeShort(&app1[i], 0x002a, true);	// 8-9: EXIF tag
		i += 2;
		
		int offsetToFirstIFD = i + 4 - base;
		::writeLong(&app1[i], offsetToFirstIFD, true);	// 10-13: Offset to first IFD
		i += 4;

		// first IFD
		int entries = 3;
		::writeShort(&app1[i], entries, true);	// 14-15: number of entries in this IFD
		i += 2;

		// first entry: Compression (0x103) = JPEG compression (6)
		::writeShort(&app1[i], ExifCompressionTag, true);	// 16-17: tag = 0x103
		::writeShort(&app1[i + 2], 3, true);	// 18-19: format = 3 (short)
		::writeLong(&app1[i + 4], 3, true);		// 20-23: components = 1
		::writeShort(&app1[i + 8], 3, true);	// 24-25: offset: compression = 6
		::writeShort(&app1[i + 10], 0, true);	// 26-27: offset: padding = 0
		i += 12;

		// second entry: JPEG Offset (0x201)
		::writeShort(&app1[i], ExifJPEGInterchangeFormatTag, true);	// 28-29: tag = 0x201
		::writeShort(&app1[i + 2], 4, true);	// 30-31: format = 4 (long)
		::writeLong(&app1[i + 4], 1, true);		// 32-35: components = 1
		::writeLong(&app1[i + 8], 56 - base, true);		// 36-39: offset = 56 - base
		i += 12;

		// second entry: JPEG Length (0x202)
		::writeShort(&app1[i], ExifJPEGInterchangeFormatLengthTag, true);	// 40-41: tag = 0x202
		::writeShort(&app1[i + 2], 4, true);	// 42-43: format = 4 (long)
		::writeLong(&app1[i + 4], 1, true);		// 44-47: components = 1
		::writeLong(&app1[i + 8], dest->size, true);	// 48-51: offset = length of JPEG
		i += 12;

		::writeLong(&app1[i], 0, true);		// 52-55: offset to next IFD
		i += 4;

		memcpy(&app1[i], dest->buffer, dest->size);	// 56- : JPEG data

		jpeg_write_marker(&cinfo, APP1, (JOCTET*)app1, app1Size);
		delete [] app1;
	}

	jpeg_destroy_compress(&dstinfo);
	delete [] buffer;
}

bool gaWriteJPEG(
		const wxString& dest,	// output name
		const wxString& src,	// source image from which to copy EXIF data
		int resolution,			// resolution in DPI, set to <= 0 to ignore
		int quality,			// JPEG compression (0 to 100)
		wxSize size,			// size of image
		const void* image,		// pixel data in RGB format
		wxSize maxThumbSize,	// maximum size f thumbnail
		int thumbQuality		// thumbnail JPEG compression (0 to 100)
		)
{
	bool result = false;

	struct jpeg_compress_struct cinfo;
#if USE_SETJMP
    struct gift_error_mgr jerr;
#else
    struct jpeg_error_mgr jerr;
#endif
	cinfo.err = GIFT_setup_jpeg_error(&jerr);
	jpeg_create_compress(&cinfo);
	FILE* outfile = wxFopen(dest, wxT("wb"));
	if (outfile)
	{
		jpeg_stdio_dest(&cinfo, outfile);
		cinfo.image_width = size.x;
		cinfo.image_height = size.y;
		cinfo.input_components = 3;
		cinfo.in_color_space = JCS_RGB;
		jpeg_set_defaults(&cinfo);
		if (resolution > 0)
		{
			// Output JFIF header with DPI info
			cinfo.write_JFIF_header = TRUE;
			cinfo.density_unit = 1; // DPI
			cinfo.X_density = resolution;
			cinfo.Y_density = resolution;
		}

		jpeg_set_quality(&cinfo, quality, TRUE);
		jpeg_start_compress(&cinfo, TRUE);

		// create a JPEG thumbnail in an APP1 block
		::gaWriteAPP1(cinfo, thumbQuality, size, image, maxThumbSize);

		// Now copy IPTC data (APP13)
		if (::wxFileExists(src))
		{
			bool doneIPTC = false;

			FILE* fp = wxFopen(src, wxT("rb"));
			if (fp)
			{
				while (!feof(fp) && !doneIPTC)
				{
					int marker;
					
					// Markers start with 0xff
					marker = fgetc(fp);
					if (marker == EOF) break;
					if (marker != 0xff) break;	// image data

					// read marker type
					marker = fgetc(fp);
					if (marker == EOF) break;
					if (marker == SOI || marker == EOI) continue;

					// read size of block
					int msb, lsb;
					msb = fgetc(fp);
					if (msb == EOF) break;
					lsb = fgetc(fp);
					if (lsb == EOF) break;
					size_t size = 256 * msb + lsb;

					unsigned char* ptr = new unsigned char[size];
					if (fread(ptr, 1, size - 2, fp) != size - 2) break;
					if (feof(fp)) break;

					if (marker == APP13 && size > 10)
					{
						// IPTC APP13 block
						// NB discard duplicate IPTC blocks
						if (!doneIPTC)
						{
							jpeg_write_marker(&cinfo, APP13, ptr, size - 2);
						}
						doneIPTC = true;
					}
					delete [] ptr;
				}
				fclose(fp);
			}
		}

		unsigned char* ptr = (unsigned char*)image;
		JSAMPROW rowPtr[1];
		for (size_t i = 0; i < cinfo.image_height; i++)
		{
			rowPtr[0] = ptr;
			ptr += cinfo.image_width * 3;
			jpeg_write_scanlines(&cinfo, rowPtr, 1);
		}
		jpeg_finish_compress(&cinfo);
		jpeg_destroy_compress(&cinfo);
		fclose(outfile);
		result = true;
	}
	return result;
}

// create a viewing called 'dest' JPEG from JPEG 'src'
bool gaCreateViewingJpeg(
				const wxString& src, const wxString& dest,
				const wxSize& maxMainSize, int WXUNUSED(mainQuality),
				const wxSize& maxThumbSize, int thumbQuality
				)
{
	bool result = false;

	int orientation = 1;
	::gaReadJpegOrientation(src, orientation);

	FILE* fp = wxFopen(src, wxT("rb"));
	if (!fp) return result;

	JOCTET* buffer = 0;
	try
	{
		wxSize actualSize;
		JOCTET* buffer = ::gaLoadJpegImage(fp, maxMainSize, actualSize);
		if (buffer)
		{
			switch (orientation)
			{
			case 1:
				break;

			case 3:
				::gaRotateImage(buffer, actualSize, 180);
				break;

			case 6:
				::gaRotateImage(buffer, actualSize, 90);
				break;

			case 8:
				::gaRotateImage(buffer, actualSize, 270);
				break;
			}
			result = ::gaWriteJPEG(dest, src, 300, 70, actualSize, buffer, maxThumbSize, thumbQuality);
			delete [] buffer;
		}
	}
	catch (...)
	{
	}
	fclose(fp);
	delete [] buffer;
	return result;
}

void gaLoadJpegImage(const wxString& name, const wxSize& maxSize, wxBitmap& bitmap)
{
	FILE* fp = wxFopen(name, wxT("rb"));
	if (!fp) return;

	try
	{
		wxSize actualSize;
		JOCTET* buffer = ::gaLoadJpegImage(fp, maxSize, actualSize);
		if (buffer)
		{
			wxImage image(actualSize.x, actualSize.y, buffer, true);
			bitmap = wxBitmap(image);
			delete [] buffer;
		}
	}
	catch (...)
	{
	}
	fclose(fp);
}

void gaLoadJpegThumbnailImage(const wxString& name, const wxSize& maxSize, wxImage& image)
{
	FILE* fp = wxFopen(name, wxT("rb"));
	if (!fp) return;

	if (image.Ok()) image.Destroy();

	if (maxSize.x <= 200 && maxSize.y <= 200)
	{
		// only look for embedded thumbnail if maxSize <= 200
		try
		{
			bool result = false;
			while (!feof(fp) && !result)
			{
				int marker;
				
				// Markers start with 0xff
				marker = fgetc(fp);
				if (marker == EOF) break;
				if (marker != 0xff) break;	// image data

				// read marker type
				marker = fgetc(fp);
				if (marker == EOF) break;
				if (marker == SOI || marker == EOI) continue;

				long basePos = ftell(fp);
				if (basePos < 0) break;

				// read size of block
				int msb, lsb;
				// 0-1: size
				msb = fgetc(fp);
				if (msb == EOF) break;
				lsb = fgetc(fp);
				if (lsb == EOF) break;
				size_t size = 256 * msb + lsb;

				long nextPos = basePos + size;

				if (marker == APP1)
				{
					bool intelAlignment = false;

					// 2-7: "Exif\0\0"
					char buf[12];
					if (fread(buf, 1, 6, fp) != 6) break;
					if (strncmp(buf, "Exif", 4) == 0)
					{
						// start reading TIFF header
						long offsetBase = ftell(fp);
						if (offsetBase < 0) break;

						// 8-9: byte align: II or MM
						if (fread(buf, 1, 2, fp) != 2) break;
						if (strncmp(buf, "II", 2) == 0) intelAlignment = true;
						else if (strncmp(buf, "MM", 2) == 0) intelAlignment = false;
						else break;

						// 10-11: EXIF tag - 0x002a
						if (::readShort(fp, intelAlignment) != 0x002a) break;

						// 12-15: offset to first IFD
						int offset = ::readLong(fp, intelAlignment);
						int JPEGlength = 0;
                        wxUnusedVar(JPEGlength);

						while (offset)
						{
							if (fseek(fp, offsetBase + offset, SEEK_SET)) break;
							if (feof(fp)) break;

							// read number of IFD entries
							int entries = ::readShort(fp, intelAlignment);
							if (entries < 1 || entries > 60) break;

							bool isJpegThumbnail = false;
                            wxUnusedVar(isJpegThumbnail);

							// read 12-byte IFD entries
							for (int i = 0; i < entries && !result; i++)
							{
								int tag = ::readShort(fp, intelAlignment);
								int format = ::readShort(fp, intelAlignment);
								int components = ::readLong(fp, intelAlignment);
								int off = ::readLong(fp, intelAlignment);
								if (format == 3 && components == 1)
								{
									if (intelAlignment) off &= 0xffff;
									else off = (off >> 16) & 0xffff;
								}

								if (tag == ExifCompressionTag)
								{
									isJpegThumbnail = (off == ExifJPEGCompressionValue);
								}
								else if (tag == ExifJPEGInterchangeFormatTag)
								{
									if (fseek(fp, offsetBase + off, SEEK_SET) == 0)
									{
										result = true;
										try
										{
											wxSize actualSize;
											JOCTET* buffer = ::gaLoadJpegImage(fp, maxSize, actualSize);
											if (buffer)
											{
												if (actualSize.x == maxSize.x || actualSize.y == maxSize.y)
												{
													image.Create(actualSize.x, actualSize.y, buffer);
												}
												else
												{
													delete [] buffer;
												}
											}
										}
										catch (...)
										{
										}
									}
								}
								else if (tag == ExifJPEGInterchangeFormatLengthTag)
								{
									JPEGlength = off;
								}
							}

							// stop if we've found the embedded JPEG thumbnail
							if (result) break;

							// offset to next IFD
							offset = ::readLong(fp, intelAlignment);
						}
					}
				}
				if (fseek(fp, nextPos, SEEK_SET)) break;
			}
		}
		catch (...)
		{
			// simply trap the error and try reading main image for the JPEG
		}
	}

	if (!image.Ok())
	{
		// we failed to load the thumbnail, load the full image instead
		fseek(fp, 0, SEEK_SET);
		try
		{
			wxSize actualSize;
			JOCTET* buffer = ::gaLoadJpegImage(fp, maxSize, actualSize);
			if (buffer)
			{
				image.Create(actualSize.x, actualSize.y, buffer);
			}
		}
		catch (...)
		{
		}
	}
	fclose(fp);
}

void gaReadJpegOrientation(const wxString& name, int& orientation)
{
	orientation = 1;
	FILE* fp = wxFopen(name, wxT("rb"));
	if (!fp) return;

	try
	{
		// look for APP1 block that contains EXIF data
		bool result = false;
		while (!feof(fp) && !result)
		{
			int marker;
			
			// Markers start with 0xff
			marker = fgetc(fp);
			if (marker == EOF) break;
			if (marker != 0xff) break;	// image data

			// read marker type
			marker = fgetc(fp);
			if (marker == EOF) break;
			if (marker == SOI || marker == EOI) continue;

			long basePos = ftell(fp);
			if (basePos < 0) break;

			// read size of block
			int msb, lsb;
			// 0-1: size
			msb = fgetc(fp);
			if (msb == EOF) break;
			lsb = fgetc(fp);
			if (lsb == EOF) break;
			size_t size = 256 * msb + lsb;

			long nextPos = basePos + size;

			if (marker == APP1)
			{
				bool intelAlignment = false;

				// 2-7: "Exif\0\0"
				char buf[12];
				if (fread(buf, 1, 6, fp) != 6) break;
				if (strncmp(buf, "Exif", 4) == 0)
				{
					// start reading TIFF header
					long offsetBase = ftell(fp);
					if (offsetBase < 0) break;

					// 8-9: byte align: II or MM
					if (fread(buf, 1, 2, fp) != 2) break;
					if (strncmp(buf, "II", 2) == 0) intelAlignment = true;
					else if (strncmp(buf, "MM", 2) == 0) intelAlignment = false;
					else break;

					// 10-11: EXIF tag - 0x002a
					if (::readShort(fp, intelAlignment) != 0x002a) break;

					// 12-15: offset to first IFD
					int offset = ::readLong(fp, intelAlignment);

					while (offset)
					{
						if (fseek(fp, offsetBase + offset, SEEK_SET)) break;
						if (feof(fp)) break;

						// read number of IFD entries
						int entries = ::readShort(fp, intelAlignment);
						if (entries < 1 || entries > 60) break;

						// read 12-byte IFD entries
						for (int i = 0; i < entries && !result; i++)
						{
							int tag = ::readShort(fp, intelAlignment);
							int format = ::readShort(fp, intelAlignment);
							int components = ::readLong(fp, intelAlignment);
							int off = ::readLong(fp, intelAlignment);
							if (format == 3 && components == 1)
							{
								if (intelAlignment) off &= 0xffff;
								else off = (off >> 16) & 0xffff;
							}

							if (tag == ExifOrientationTag)
							{
								orientation = off;
							}
						}

						// stop if we've found the embedded JPEG thumbnail
//						if (result) break;

						// offset to next IFD
						offset = ::readLong(fp, intelAlignment);
					}
				}
			}
			if (fseek(fp, nextPos, SEEK_SET)) break;
		}
	}
	catch (...)
	{
	}
	fclose(fp);
}

wxImage wxImageScaler::ResampleBilinear(int width, int height) const
{
    // This function implements a Bilinear algorithm for resampling.
    wxImage ret_image(width, height, false);
    unsigned char* src_data = m_image->GetData();
    unsigned char* src_alpha = m_image->GetAlpha();
    unsigned char* dst_data = ret_image.GetData();
    unsigned char* dst_alpha = NULL;

    if ( src_alpha )
    {
        ret_image.SetAlpha();
        dst_alpha = ret_image.GetAlpha();
    }
    double HFactor = double(m_image->GetHeight()) / height;
    double WFactor = double(m_image->GetWidth()) / width;

    int srcpixymax = m_image->GetHeight() - 1;
    int srcpixxmax = m_image->GetWidth() - 1;

    double srcpixy, srcpixy1, srcpixy2, dy, dy1;
    double srcpixx, srcpixx1, srcpixx2, dx, dx1;

    // initialize alpha values to avoid g++ warnings about possibly
    // uninitialized variables
    double r1, g1, b1, a1 = 0;
    double r2, g2, b2, a2 = 0;

    for ( int dsty = 0; dsty < height; dsty++ )
    {
        // We need to calculate the source pixel to interpolate from - Y-axis
        srcpixy = double(dsty) * HFactor;
        srcpixy1 = int(srcpixy);
        srcpixy2 = ( srcpixy1 == srcpixymax ) ? srcpixy1 : srcpixy1 + 1.0;
        dy = srcpixy - (int)srcpixy;
        dy1 = 1.0 - dy;


        for ( int dstx = 0; dstx < width; dstx++ )
        {
            // X-axis of pixel to interpolate from
            srcpixx = double(dstx) * WFactor;
            srcpixx1 = int(srcpixx);
            srcpixx2 = ( srcpixx1 == srcpixxmax ) ? srcpixx1 : srcpixx1 + 1.0;
            dx = srcpixx - (int)srcpixx;
            dx1 = 1.0 - dx;

            int x_offset1 = srcpixx1 < 0.0 ? 0 : srcpixx1 > srcpixxmax ? srcpixxmax : (int)srcpixx1;
            int x_offset2 = srcpixx2 < 0.0 ? 0 : srcpixx2 > srcpixxmax ? srcpixxmax : (int)srcpixx2;
            int y_offset1 = srcpixy1 < 0.0 ? 0 : srcpixy1 > srcpixymax ? srcpixymax : (int)srcpixy1;
            int y_offset2 = srcpixy2 < 0.0 ? 0 : srcpixy2 > srcpixymax ? srcpixymax : (int)srcpixy2;

            int src_pixel_index00 = y_offset1 * m_image->GetWidth() + x_offset1;
            int src_pixel_index01 = y_offset1 * m_image->GetWidth() + x_offset2;
            int src_pixel_index10 = y_offset2 * m_image->GetWidth() + x_offset1;
            int src_pixel_index11 = y_offset2 * m_image->GetWidth() + x_offset2;

            //first line
            r1 = src_data[src_pixel_index00 * 3 + 0] * dx1 + src_data[src_pixel_index01 * 3 + 0] * dx;
            g1 = src_data[src_pixel_index00 * 3 + 1] * dx1 + src_data[src_pixel_index01 * 3 + 1] * dx;
            b1 = src_data[src_pixel_index00 * 3 + 2] * dx1 + src_data[src_pixel_index01 * 3 + 2] * dx;
            if ( src_alpha )
                a1 = src_alpha[src_pixel_index00] * dx1 + src_alpha[src_pixel_index01] * dx;

            //second line
            r2 = src_data[src_pixel_index10 * 3 + 0] * dx1 + src_data[src_pixel_index11 * 3 + 0] * dx;
            g2 = src_data[src_pixel_index10 * 3 + 1] * dx1 + src_data[src_pixel_index11 * 3 + 1] * dx;
            b2 = src_data[src_pixel_index10 * 3 + 2] * dx1 + src_data[src_pixel_index11 * 3 + 2] * dx;
            if ( src_alpha )
                a2 = src_alpha[src_pixel_index10] * dx1 + src_alpha[src_pixel_index11] * dx;

            //result lines

            dst_data[0] = static_cast<unsigned char>(r1 * dy1 + r2 * dy);
            dst_data[1] = static_cast<unsigned char>(g1 * dy1 + g2 * dy);
            dst_data[2] = static_cast<unsigned char>(b1 * dy1 + b2 * dy);
            dst_data += 3;

            if ( src_alpha )
                *dst_alpha++ = static_cast<unsigned char>(a1 * dy1 + a2 * dy);
        }
    }

    return ret_image;
}

// Remove white space around the image
bool ImageUtilities::AutoCrop(const wxImage& image, wxImage& newImage)
{
    int width = image.GetWidth();
    int height = image.GetHeight();
    int left = 0, top = 0, right = width-1, bottom = height-1;
    int i, j;
    bool done = false;
    
    // Find left edge
    for (i = 0; i < width; i ++)
    {
        if (done)
            break;

        left = i;

        for (j = 0; j < height; j++)
        {
            if (image.GetRed(i, j) == 255 && image.GetGreen(i, j) == 255 && image.GetBlue(i, j) == 255)
            {
                // Continue
            }
            else
            {
                // Leave a single pixel as margin
                left = wxMax(0, i-1);
                done = true;
                break;
            }
        }
    }

    done = false;

    // Find top edge
    for (i = 0; i < height; i ++)
    {
        if (done)
            break;

        top = i;

        for (j = 0; j < width; j++)
        {
            if (image.GetRed(j, i) == 255 && image.GetGreen(j, i) == 255 && image.GetBlue(j, i) == 255)
            {
                // Continue
            }
            else
            {
                // Leave a single pixel as margin
                top = wxMax(0, i-1);
                done = true;
                break;
            }
        }
    }

    done = false;

    // Find right edge
    for (i = width-1; i >= 0; i --)
    {
        if (done)
            break;

        right = i;

        for (j = 0; j < height; j++)
        {
            if (image.GetRed(i, j) == 255 && image.GetGreen(i, j) == 255 && image.GetBlue(i, j) == 255)
            {
                // Continue
            }
            else
            {
                // Leave a single pixel as margin
                right = wxMin(width-1, i+1);
                done = true;
                break;
            }
        }
    }

    done = false;

    // Find bottom edge
    for (i = height-1; i >= 0; i --)
    {
        if (done)
            break;

        bottom = i;

        for (j = 0; j < width; j++)
        {
            if (image.GetRed(j, i) == 255 && image.GetGreen(j, i) == 255 && image.GetBlue(j, i) == 255)
            {
                // Continue
            }
            else
            {
                // Leave a single pixel as margin
                bottom = wxMin(height-1, i+1);
                done = true;
                break;
            }
        }
    }

    if (left != 0 || top != 0 || right != (width-1) || bottom != (height-1))
    {
        wxRect rect(left, top, (right-left+1), (bottom-top+1));
        newImage = image.GetSubImage(rect);
        return newImage.IsOk();
    }
    else
        return false;
}

// Draw a transparent image on the specified background,
// and replace the original bitmap.
bool ImageUtilities::DrawBitmapOnBackground(wxBitmap& bitmap, const wxColour& colour)
{
    if (bitmap.IsOk() && (bitmap.HasAlpha() || bitmap.GetMask()))
    {
        wxBitmap destBitmap(bitmap.GetWidth(), bitmap.GetHeight());
        {
            wxMemoryDC memDC;
            memDC.SelectObject(destBitmap);
            memDC.SetBackground(wxBrush(colour));
            memDC.SetBackgroundMode(wxSOLID);
            memDC.Clear();
            memDC.DrawBitmap(bitmap, 0, 0, true);
            memDC.SelectObject(wxNullBitmap);
        }
        bitmap = destBitmap;
        return true;
    }

    return false;
}

unsigned char ImageUtilities::AlphaBlend(unsigned char fg, unsigned char bg,
                                       double alpha)
{
    double result = bg + (alpha * (fg - bg));
    result = wxMax(result,   0.0);
    result = wxMin(result, 255.0);
    return (unsigned char)result;
}

void ImageUtilities::MakeDisabled(unsigned char* r, unsigned char* g, unsigned char* b,
                                unsigned char brightness)
{
    //MakeGrey(r, g, b, brightness); // grey no-blend version
    *r = AlphaBlend(*r, brightness, 0.4);
    *g = AlphaBlend(*g, brightness, 0.4);
    *b = AlphaBlend(*b, brightness, 0.4);
}

// wxWidgets-version independent disabled bitmap creator
wxBitmap ImageUtilities::ConvertToDisabled(const wxBitmap& bitmap, unsigned char brightness)
{
#if wxCHECK_VERSION(3,0,0)
    return bitmap.ConvertToDisabled(brightness);
#else
    wxImage image;
    if (!bitmap.IsOk())
        return image;
    wxImage imageSource(bitmap.ConvertToImage());
    wxCHECK_MSG(imageSource.IsOk(), image, wxT("invalid image"));

    const int w = imageSource.GetWidth();
    const int h = imageSource.GetHeight();
    size_t size = size_t(w) * h;
    image.Create(w, h, false);
    const unsigned char* alpha = imageSource.GetAlpha();
    if (alpha)
    {
        image.SetAlpha();
        memcpy(image.GetAlpha(), alpha, size);
    }
    const unsigned char mask_r = imageSource.GetMaskRed();
    const unsigned char mask_g = imageSource.GetMaskGreen();
    const unsigned char mask_b = imageSource.GetMaskBlue();
    const bool hasMask = imageSource.HasMask();
    if (hasMask)
        image.SetMaskColour(mask_r, mask_g, mask_b);

    const unsigned char* src = imageSource.GetData();
    unsigned char* dst = image.GetData();
    while (size--)
    {
        unsigned char r = *src++;
        unsigned char g = *src++;
        unsigned char b = *src++;
        if (!hasMask || r != mask_r || g != mask_g || b != mask_b)
            MakeDisabled(&r, &g, &b, brightness);
        *dst++ = r;
        *dst++ = g;
        *dst++ = b;
    }
    return image;

#endif
}

bool ImageUtilities::ConvertMaskToAlpha(wxImage& image)
{
    wxCHECK_MSG( image.HasMask(), false, wxT("no mask to convert to alpha channel") );
    wxCHECK_MSG( !image.HasAlpha(), false, wxT("image already has an alpha channel") );

    // Create an alpha channel.
    image.SetAlpha();

    // Use the mask color to fill in the alpha channel.
    unsigned char *src_iter, *dst_iter, *src_end;
    src_iter = image.GetData();
    src_end  = src_iter + 3*(image.GetWidth()*image.GetHeight());
    dst_iter = image.GetAlpha();
    unsigned char mr, mg, mb;
    mr = image.GetMaskRed();
    mg = image.GetMaskGreen();
    mb = image.GetMaskBlue();
    while (src_iter < src_end)
    {
        if (src_iter[0] == mr && src_iter[1] == mg && src_iter[2] == mb)
            *dst_iter++ = 0x00;
        else
            *dst_iter++ = 0xFF;
        src_iter += 3;
    }
    image.SetMask(false);
    return true;
}

/// Find the width and height of an SVG file
bool ImageUtilities::SVGFindSize(const wxString& filename, wxString& widthStr, wxString& heightStr)
{
    wxString svgContent = FileUtilities::LoadTextFileIntoString(filename);
    if (svgContent.IsEmpty())
        return false;

    widthStr = wxEmptyString;
    heightStr = wxEmptyString;

    int widthPos = svgContent.Find(wxT("width=\""));
    if (widthPos != wxNOT_FOUND)
    {
        size_t i;
        for (i = widthPos + 7; i < svgContent.Length(); i++)
        {
            if (svgContent[i] == wxT('"'))
                break;
            else
                widthStr += svgContent[i];
        }
    }
    int heightPos = svgContent.Find(wxT("height=\""));
    if (heightPos != wxNOT_FOUND)
    {
        size_t i;
        for (i = heightPos + 8; i < svgContent.Length(); i++)
        {
            if (svgContent[i] == wxT('"'))
                break;
            else
                heightStr += svgContent[i];
        }
    }

    return !widthStr.IsEmpty() && !heightStr.IsEmpty();
}

/// Find the width and height of an SVG file, and units
bool ImageUtilities::SVGFindSize(const wxString& filename, double& width, double& height, wxString& widthUnits, wxString& heightUnits)
{
    wxString widthStr, heightStr;
    if (!ImageUtilities::SVGFindSize(filename, widthStr, heightStr))
        return false;
    ParseDimension(widthStr, width, widthUnits);
    ParseDimension(heightStr, height, heightUnits);
    return true;
}

// Splits number from units
bool ImageUtilities::ParseDimension(const wxString& dim, double& value, wxString& units)
{
    wxString number;
    wxArrayString availableUnits;
    availableUnits.Add(wxT("px"));
    availableUnits.Add(wxT("mm"));
    availableUnits.Add(wxT("cm"));
    availableUnits.Add(wxT("in"));
    availableUnits.Add(wxT("em"));
    availableUnits.Add(wxT("pt"));
    availableUnits.Add(wxT("%"));

    size_t i;
    for (i = 0; i < availableUnits.GetCount(); i++)
    {
        wxString u(availableUnits[i]);
        int pos;
        if ((pos = dim.Find(u)) != wxNOT_FOUND)
        {
            number = dim.Left(pos);
            value = DataUtilities::LocaleIndependentStringToDouble(number);
            units = u;
            return true;
        }
    }
    
    // Assume pixels
    value = DataUtilities::LocaleIndependentStringToDouble(dim);
    units = wxT("px");

    return true;
}
