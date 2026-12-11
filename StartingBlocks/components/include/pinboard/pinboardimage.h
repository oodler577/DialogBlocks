/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardimage.h
// Purpose:     Pinboard image shape
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardimage.h,v 1.4 2007/09/18 15:34:12 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _PINBOARDIMAGE_H_
#define _PINBOARDIMAGE_H_

#include "wx/timer.h"

#include "pinboard/pinboardshapes.h"

#ifdef wxHAVE_RICHTEXT2
#define USE_RICHTEXTBLOCK 0
#else
#define USE_RICHTEXTBLOCK 0
#endif

#if USE_RICHTEXTBLOCK
#include "wx/richtext/richtextbuffer.h"
#else
#include "imageutils/imageblock.h"
#endif

/*!
 * A shape for showing images
 */

// Options

#define wxPINBOARD_IMAGE_SHAPE_BROWSE_NONE              0x00
#define wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER            0x01
#define wxPINBOARD_IMAGE_SHAPE_BROWSE_RANDOM            0x02
#define wxPINBOARD_IMAGE_SHAPE_BROWSE_ALPHABETICAL      0x04

class wxImagePinboardShape: public wxPinboardShape
{
    friend class wxPinboardImageShapePropertiesDialog;

DECLARE_DYNAMIC_CLASS(wxImagePinboardShape)
DECLARE_EVENT_TABLE()
 public:

    wxImagePinboardShape();
    wxImagePinboardShape(const wxImagePinboardShape& shape) { Init(); Copy(shape); }
    ~wxImagePinboardShape();

// Operations

    void Init();

    virtual wxPinboardShape* Clone() { return new wxImagePinboardShape(*this); }

    /// Copy the shape
    void Copy(const wxImagePinboardShape& shape);

    /// Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxImagePinboardShape&) shape); }

    /// Draw the object.
    virtual void Draw(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL);

    /// Write data
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Read data at attribute at a time
    virtual bool RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    /// Post-read action
    virtual void PostRead();

    virtual void SetPosition(const wxPoint& pt );

    /// Start editing in place
    virtual bool StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data);

    /// Finish editing in place
    virtual bool FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    /// Called when the object is resized.
    virtual void OnSize(const wxSize& sz, bool duringSize);

    /// Called in idle time
    virtual void OnIdle();

    /// Perform initial layout tasks when first displayed
    virtual void InitialLayout(wxPinboardCtrl* ctrl);

    // Show/edit properties
    virtual bool EditProperties(wxPinboardCtrl* ctrl, wxWindow* parent);

    // Can we edit properties?
    virtual bool CanEditProperties() { return true; }

    /// Called after properties have been been changed
    virtual void OnPropertiesChanged(wxPinboardCtrl* ctrl);

    /// Override to make the shape active or inactive, for example when
    /// the shape has a timer and is saved, where it should be dormant
    virtual void MakeActive(bool active, wxPinboardCtrl* ctrl);

    /// Returns text to be copied to the clipboard
    virtual wxString GetClipboardText() { return wxPinboardShape::GetClipboardText(); }

    /// Show or hide the caption
    virtual void ShowCaption(bool show, wxPinboardData* data);

    /// Recreate bitmap cache
    virtual bool RecreateBitmapCache(bool highQuality = true);

    /// Invalidate bitmap cache
    virtual void InvalidateBitmapCache() { SetBitmap(wxNullBitmap); m_inHighQuality = true; }

    /// Advance slideshow
    void OnTimeout(wxTimerEvent& event);

    /// Set the size from the current cached bitmap size
    virtual void SetSizeFromBitmap();

    /// Creates a context menu
    virtual wxMenu* CreateContextMenu(wxPinboardCtrl* ctrl);

    /// Randomize ordering of the files
    void RandomizeOrder(wxArrayString& imageFiles);

    /// Start slideshow
    void StartSlideshow();

    /// End slideshow
    void EndSlideshow();

    /// Show first picture
    void ShowFirstPicture();

    /// Show next picture
    void ShowNextPicture();

    /// Load the folder and sort
    bool LoadBrowseFolder();

    /// Rescale image if necessary
    static bool RescaleImageIfNecessary(wxImage& image, wxWindow* parentWindow);

    /// Insert picture note from filename
    static bool InsertPicture(wxImagePinboardShape* imageShape, const wxString& filename, wxPinboardData* data, wxPinboardCtrl* ctrl, bool withCaption = false);

// Accessors

    /// Sets/gets the image block
#if USE_RICHTEXTBLOCK
    const wxRichTextImageBlock& GetImageBlock() const { return m_imageBlock; }
    wxRichTextImageBlock& GetImageBlock() { return m_imageBlock; }
#else
    const wxImageBlock& GetImageBlock() const { return m_imageBlock; }
    wxImageBlock& GetImageBlock() { return m_imageBlock; }
#endif
    /// Sets an image
    void SetImage(const wxImage& image);

    /// Sets the cached bitmap
    void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }
    const wxBitmap& GetBitmap() const { return m_bitmap; }

    /// Sets/gets alpha status
    void SetHasAlpha(bool b) { m_hasAlpha = b; }
    bool HasAlpha() const { return m_hasAlpha; }

    /// Sets/gets size
    void SetImageSize(const wxSize& sz) { m_imageSize = sz; }
    wxSize GetImageSize() const { return m_imageSize; }

    /// Optional folder to browse
    const wxString& GetBrowseFolder() const { return m_browseFolder; }
    void SetBrowseFolder(const wxString& folder) { m_browseFolder = folder; }

    /// Browse mode
    int GetBrowseMode() const { return m_browseMode; }
    void SetBrowseMode(int mode) { m_browseMode = mode; }

    /// Browse mode
    bool GetSlideshowActive() const { return m_slideShowActive; }
    void SetSlideshowActive(bool active) { m_slideShowActive = active; }

    /// Get/Set interval
    int GetSlideshowInterval() const { return m_slideShowInterval; }
    void SetSlideshowInterval(int interval) { m_slideShowInterval = interval; }

    /// Set max dimension
    void SetMaxDimension(int maxDimension) { m_maxDimension = maxDimension; }
    int GetMaxDimension() const { return m_maxDimension; }

    /// Set/get picture scaling mode
    static void SetScalePictureMode(int mode) { sm_scalePictureMode = mode; }
    static int GetScalePictureMode() { return sm_scalePictureMode; }

    /// Set/get max width or height before scaling
    static void SetScaleMaxDimension(int maxDim) { sm_scalePictureMax = maxDim ; }
    static int GetScaleMaxDimension() { return sm_scalePictureMax; }

protected:
#if USE_RICHTEXTBLOCK
    wxRichTextImageBlock m_imageBlock;
#else
    wxImageBlock        m_imageBlock;
#endif
    wxBitmap            m_bitmap;
    bool                m_hasAlpha;
    wxSize              m_imageSize;
    bool                m_inHighQuality;

    wxString            m_browseFolder;
    int                 m_browseMode;
    int                 m_slideShowInterval; // interval between new pictures
    int                 m_slideShowIdx;
    int                 m_maxDimension;

    wxArrayString       m_browseFiles;
    wxTimer             m_timer;
    bool                m_slideShowActive;
    long                m_nextScheduledShow;

    static int          sm_scalePictureMode;
    static int          sm_scalePictureMax;
};

#endif
    /// _PINBOARDIMAGE_H_
