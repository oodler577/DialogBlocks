/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardimage.cpp
// Purpose:     Pinboard image shape
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardimage.cpp,v 1.4 2007/09/18 15:34:12 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"
#include "wx/wfstream.h"
#include "wx/sstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/filename.h"

#include "variantutils/variantimage.h"
#include "variantutils/variantutils.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"

#include "pinboard/pinboarddata.h"
#include "pinboard/pinboardimage.h"
#include "pinboard/pinboardctrl.h"
#include "pinboard/imageshapepropertiesdialog.h"

/*!
 * An image shape
 */

IMPLEMENT_DYNAMIC_CLASS(wxImagePinboardShape, wxPinboardShape)

BEGIN_EVENT_TABLE(wxImagePinboardShape, wxPinboardShape)
    EVT_TIMER(wxID_ANY, wxImagePinboardShape::OnTimeout)
END_EVENT_TABLE()

int wxImagePinboardShape::sm_scalePictureMode = wxPINBOARD_SCALE_IMAGES_NEVER;
int wxImagePinboardShape::sm_scalePictureMax = 600;

wxImagePinboardShape::wxImagePinboardShape()
{
    Init();
}

wxImagePinboardShape::~wxImagePinboardShape()
{
    if (m_timer.IsRunning())
        m_timer.Stop();
}

void wxImagePinboardShape::Copy(const wxImagePinboardShape& shape)
{
    wxPinboardShape::Copy(shape);

    if (shape.m_imageBlock.Ok())
        m_imageBlock = shape.m_imageBlock;

    m_bitmap = shape.m_bitmap;
    m_hasAlpha = shape.m_hasAlpha;
    m_imageSize = shape.m_imageSize;

    m_browseMode = shape.m_browseMode;
    m_browseFolder = shape.m_browseFolder;
    m_slideShowInterval = shape.m_slideShowInterval;
    m_slideShowIdx = shape.m_slideShowIdx;
    m_browseFiles = shape.m_browseFiles;
    m_maxDimension = shape.m_maxDimension;
    m_slideShowActive = shape.m_slideShowActive;
    m_inHighQuality = shape.m_inHighQuality;
}

void wxImagePinboardShape::Init()
{
    m_inHighQuality = true;
    m_timer.SetOwner(this);
    m_imageSize = wxSize(0,0);
    m_hasAlpha = false;

    m_browseMode = wxPINBOARD_IMAGE_SHAPE_BROWSE_NONE;
    m_maxDimension = 200;
    m_slideShowInterval = 30;
    m_slideShowIdx = 0;
    m_slideShowActive = false;
    m_nextScheduledShow = 0;
}

/// Override to make the shape active or inactive, for example when
/// the shape has a timer and is saved, where it should be dormant
void wxImagePinboardShape::MakeActive(bool active, wxPinboardCtrl* WXUNUSED(ctrl))
{
    if (active)
    {
        if (m_slideShowActive && !m_timer.IsRunning())
        {
            m_timer.Start(m_slideShowInterval*1000);
            m_nextScheduledShow = wxGetLocalTime() + m_slideShowInterval;
        }
        else if (!m_slideShowActive && m_timer.IsRunning())
        {
            m_timer.Stop();
        }
    }
    else
    {
        if (m_timer.IsRunning())
            m_timer.Stop();
    }
}

/// Perform initial layout tasks when first displayed
void wxImagePinboardShape::InitialLayout(wxPinboardCtrl* ctrl)
{
    wxPinboardShape::InitialLayout(ctrl);

    if ((m_browseMode & wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER) && m_slideShowActive)
    {
        StartSlideshow();
    }
    else if (m_browseMode & wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER)
    {
        if (LoadBrowseFolder())
        {
            ShowFirstPicture();
        }
    }
}

/// Called after properties have been been changed
void wxImagePinboardShape::OnPropertiesChanged(wxPinboardCtrl* ctrl)
{
    InitialLayout(ctrl);
}

wxMenu* wxImagePinboardShape::CreateContextMenu(wxPinboardCtrl* WXUNUSED(ctrl))
{
    wxMenu* shapeContextMenu = new wxMenu;
    shapeContextMenu->AppendCheckItem(wxID_PINBOARD_SHOW_CAPTION, _("Capt&ion"));
    shapeContextMenu->AppendSeparator();
    shapeContextMenu->Append(wxID_CUT, _("Cu&t"));
    shapeContextMenu->Append(wxID_COPY, _("&Copy"));
    shapeContextMenu->Append(wxID_PASTE, _("&Paste"));
    shapeContextMenu->AppendSeparator();
    shapeContextMenu->Append(wxID_UNDO, _("&Undo\tCtrl+Z"));
    shapeContextMenu->Append(wxID_REDO, _("&Redo\tCtrl+Y"));
    shapeContextMenu->AppendSeparator();
    shapeContextMenu->AppendCheckItem(wxID_PINBOARD_IMAGE_SLIDESHOW, _("S&lideshow"));
    shapeContextMenu->AppendSeparator();
    shapeContextMenu->AppendCheckItem(wxID_PINBOARD_SELECT, _("S&elect"));
    shapeContextMenu->Append(wxID_SELECTALL, _("&Select All"));
    shapeContextMenu->AppendSeparator();
    shapeContextMenu->Append(wxID_PROPERTIES, _("Pr&operties"));

    return shapeContextMenu;
}

// Draw the object.
void wxImagePinboardShape::Draw(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    if (!m_bitmap.Ok())
        RecreateBitmapCache();

    wxPoint pos = GetPosition();
    if (pt)
        pos = *pt;

    pos.y += GetCaptionHeight();

    int margin = GetBorderWidth();
    
    wxRect rect(pos, m_size);
    wxRect rect2(rect);
    rect2.x += margin;

    rect2.width -= 2*margin;

    if (!IsCaptionShown())
    {
        rect2.y += margin;
        rect2.height -= 2*margin;    
    }

    if (!HasAlpha() || !m_bitmap.Ok())
        DrawBackground(dc, data, flags, pt);

    DrawCaption(dc, data, flags, pt);

    if (m_bitmap.Ok())
    {
        // dc.SetBackgroundMode(wxSOLID);
        dc.SetLogicalFunction(wxCOPY);
        dc.DrawBitmap(m_bitmap, rect2.x, rect2.y, HasAlpha());
    }

    if (((flags & wxPINBOARD_DRAW_NO_RESIZE_CORNER) == 0) && (/* !HasAlpha() || */ IsSelected()))
        DrawResizeCorner(dc, data, flags, pt);
}

// Write data
bool wxImagePinboardShape::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxPinboardShape::Write(stream, dataStream);

    wxVariant imageVariant = wxCreateImageVariant(GetImageBlock(), wxT("shape-image"));

    wxWriteAttributeValue(imageVariant, stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) m_hasAlpha, wxT("shape-has-alpha")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) m_imageSize.x, wxT("shape-image-width")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) m_imageSize.y, wxT("shape-image-height")), stream, dataStream);

    wxWriteAttributeValue(wxVariant(m_browseFolder, wxT("shape-browse-folder")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) m_browseMode, wxT("shape-browse-mode")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) m_slideShowInterval, wxT("shape-slideshow-interval")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) m_maxDimension, wxT("shape-max-dimension")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(m_slideShowActive, wxT("shape-slideshow-active")), stream, dataStream);

    return true;
}

// Read data at attribute at a time
bool wxImagePinboardShape::RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    wxString name(attr.GetName());

    if (name == wxT("shape-image"))
    {
        wxPictureVariantData* data = wxGetImageVariantData(attr);

        m_imageBlock = data->GetImageBlock();

        // Only recreate the image when we all attributes have been read, in PostRead().
        InvalidateBitmapCache();
    }
    else if (name == wxT("shape-has-alpha"))
    {
        m_hasAlpha = (attr.GetLong() != 0);
    }
    else if (name == wxT("shape-image-width"))
    {
        m_imageSize.x = attr.GetLong();
    }
    else if (name == wxT("shape-image-height"))
    {
        m_imageSize.y = attr.GetLong();
    }
    else if (name == wxT("shape-browse-folder"))
    {
        m_browseFolder = attr.GetString();
    }
    else if (name == wxT("shape-browse-mode"))
    {
        m_browseMode = (int) attr.GetLong();
    }
    else if (name == wxT("shape-slideshow-interval"))
    {
        m_slideShowInterval = (int) attr.GetLong();
    }
    else if (name == wxT("shape-slideshow-active"))
    {
        m_slideShowActive = attr.GetBool();
    }
    else if (name == wxT("shape-max-dimension"))
    {
        m_maxDimension = (int) attr.GetLong();
    }
    else
        return wxPinboardShape::RecognizeAttribute(attr, stream, dataStream, fileIsUnicode);

    return true;
}

// Post-read action
void wxImagePinboardShape::PostRead()
{
    if (!m_bitmap.IsOk() && m_imageBlock.Ok())
        RecreateBitmapCache();
}

// Start editing in place
bool wxImagePinboardShape::StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    return false;
}

// Finish editing in place
bool wxImagePinboardShape::FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    return false;
}

// Show/edit properties
bool wxImagePinboardShape::EditProperties(wxPinboardCtrl* ctrl, wxWindow* parent)
{
    if (!parent)
        parent = wxGetTopLevelParent(ctrl);
    wxImagePinboardShape* newShape = wxDynamicCast(Clone(), wxImagePinboardShape);
    wxPinboardImageShapePropertiesDialog dialog(newShape, parent);
    if (dialog.ShowModal() == wxID_OK)
    {
        if (!dialog.GetReplacementImageFilename().IsEmpty() && wxFileExists(dialog.GetReplacementImageFilename()))
        {
            if (newShape->GetImageBlock().MakeImageBlock(dialog.GetReplacementImageFilename(), wxImageBlock::DetermineImageType(dialog.GetReplacementImageFilename()), false))
            {
                newShape->InvalidateBitmapCache();
                newShape->RecreateBitmapCache();
                newShape->SetSizeFromBitmap();
            }
        }
        
        wxString cmdName(_("Change Properties"));
        wxPinboardCommand* cmd = new wxPinboardCommand(cmdName, GetData());
        cmd->AddState(new wxPinboardCommandState(cmdName, wxPINBOARD_CMD_CHANGE_PROPERTIES, newShape, this));
        GetData()->GetCommandProcessor()->Submit(cmd);

        return true;
    }
    else
    {
        delete newShape;
        return false;
    }
}


void wxImagePinboardShape::SetPosition(const wxPoint& pt )
{
    wxPinboardShape::SetPosition(pt);
}

// Called when the object is resized.
void wxImagePinboardShape::OnSize(const wxSize& sz, bool duringSize)
{
    InvalidateBitmapCache();
    RecreateBitmapCache(!duringSize);

    if (sz.x > sz.y)
        m_maxDimension = sz.x;
    else
        m_maxDimension = sz.y;
}

// Sets image
void wxImagePinboardShape::SetImage(const wxImage& image)
{
    m_imageBlock.MakeImageBlock(image);
    m_imageSize.x = image.GetWidth();
    m_imageSize.y = image.GetHeight();
}

// Recreate bitmap cache
bool wxImagePinboardShape::RecreateBitmapCache(bool highQuality)
{
    if (m_bitmap.Ok())
        return true;

    // Use width to scale bitmap
    wxImage image;
    if (m_imageBlock.Load(image))
    {
        m_hasAlpha = image.HasAlpha();
        m_imageSize.x = image.GetWidth();
        m_imageSize.y = image.GetHeight();

        double bitmapScale = 1.0;
#if wxCHECK_VERSION(3,1,0)
        if (HiDPI::GetBitmapScale(NULL) > 1.0)
            bitmapScale = 2.0;
#endif

        int x = GetSize().x-(2*GetBorderWidth());
        double scaleFactor = bitmapScale * (((double) (x) / ((double) image.GetWidth())));
        int y = (int) (image.GetHeight() * scaleFactor);
        if (x != image.GetWidth())
            image.Rescale(x, y, highQuality ? wxIMAGE_QUALITY_HIGH : wxIMAGE_QUALITY_NORMAL);

#if wxCHECK_VERSION(3,1,0)
        m_bitmap = wxBitmap(image, -1, bitmapScale);
#else
        m_bitmap = wxBitmap(image);
#endif

        SetSizeFromBitmap();

        m_inHighQuality = highQuality;

        return true;
    }
    else
        return false;
}

// Set the size from the current cached bitmap size
void wxImagePinboardShape::SetSizeFromBitmap()
{
    int width = 100;
    int height = 100;
    
    if (m_bitmap.Ok())
    {
#if wxCHECK_VERSION(3,1,0)
        width = m_bitmap.GetScaledWidth();
        height = m_bitmap.GetScaledHeight();
#else
        width = m_bitmap.GetWidth();
        height = m_bitmap.GetHeight();
#endif
    }
    else
    {
        width = m_imageSize.x;
        height = m_imageSize.y;
    }

    if (width > 0 && height > 0)
    {
        SetSizeFromContent(wxSize(width, height));
    }
}


// Show or hide the caption
void wxImagePinboardShape::ShowCaption(bool show, wxPinboardData* data)
{
    wxPinboardShape::ShowCaption(show, data);

    SetSizeFromBitmap();
    data->GetPinboardCtrl()->RefreshCtrl();
}

// Rescale image if necessary
bool wxImagePinboardShape::RescaleImageIfNecessary(wxImage& image, wxWindow* parentWindow)
{
    int scaleImageMode = GetScalePictureMode();
    int maxImageDimension = GetScaleMaxDimension();
    if (maxImageDimension < 10)
        maxImageDimension = 10;

    wxString msg = _("Shrink this picture for increased performance?");

    if (scaleImageMode == wxPINBOARD_SCALE_IMAGES_ALWAYS || scaleImageMode == wxPINBOARD_SCALE_IMAGES_CONFIRM)
    {
        if (image.GetWidth() > image.GetHeight())
        {
            if (image.GetWidth() > maxImageDimension)
            {
                if (scaleImageMode == wxPINBOARD_SCALE_IMAGES_CONFIRM)
                {
                    if (wxNO == wxMessageBox(msg, _("New Picture"), wxYES_NO|wxICON_QUESTION, parentWindow))
                        return false;
                }

                double scale = (double(maxImageDimension) / double(image.GetWidth()));
                int height = (int) (double(image.GetHeight()) * scale);
                image.Rescale(maxImageDimension, height, wxIMAGE_QUALITY_HIGH);

                return true;
            }
        }
        else
        {
            if (image.GetHeight() > maxImageDimension)
            {
                if (scaleImageMode == wxPINBOARD_SCALE_IMAGES_CONFIRM)
                {
                    if (wxNO == wxMessageBox(msg, _("New Picture"), wxYES_NO|wxICON_QUESTION, parentWindow))
                        return false;
                }

                double scale = (double(maxImageDimension) / double(image.GetHeight()));
                int width = (int) (double(image.GetWidth()) * scale);
                image.Rescale(width, maxImageDimension, wxIMAGE_QUALITY_HIGH);

                return true;
            }
        }
    }

    return false;
}

// Insert picture note from filename
bool wxImagePinboardShape::InsertPicture(wxImagePinboardShape* imageShape, const wxString& filename, wxPinboardData* data, wxPinboardCtrl* ctrl, bool withCaption)
{
    ctrl->FinishAllEditing();
    ctrl->DeselectAll();

    wxImageBlock block;
    wxImage image;
    int fileType = wxImageBlock::DetermineImageType(filename);
    if (!image.LoadFile(filename, (wxBitmapType) fileType))
        return false;

    RescaleImageIfNecessary(image, wxGetTopLevelParent(ctrl));

    wxBusyCursor busy;

    if (block.MakeImageBlock(image, fileType))
    {
        wxString cmdName(_("New Picture Note"));
        wxPinboardCommand* cmd = new wxPinboardCommand(cmdName, data);
        wxImagePinboardShape* newShape = imageShape;
        newShape->GetImageBlock() = block;

        wxString caption(wxFileNameFromPath(filename));
        FileUtilities::StripExtension(caption);
        newShape->SetCaption(caption);
        newShape->SetStyle(withCaption ? wxPINBOARD_SHAPE_STYLE_CAPTION : 0);        
        newShape->SetPosition(ctrl->GetNewNotePosition());
        
        newShape->SetFont(data->GetVisualProperties().GetShapeFont());
        newShape->SetBackgroundColour(data->GetVisualProperties().GetShapeBackgroundColour());
        newShape->SetSize(data->GetVisualProperties().GetShapeSize());
        
        cmd->AddState(new wxPinboardCommandState(cmdName, wxPINBOARD_CMD_NEW_SHAPE, newShape, NULL));
        data->GetCommandProcessor()->Submit(cmd);
        
        ctrl->StartEditing(newShape);

        return true;
    }
    else
        return false;
}

/// Advance slideshow
void wxImagePinboardShape::OnTimeout(wxTimerEvent& event)
{
    wxWakeUpIdle();

#if 0
    if (m_browseMode & wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER && m_slideShowActive)
    {
        ShowNextPicture();
    }
#endif
}

/// Called in idle time
void wxImagePinboardShape::OnIdle()
{
    if (IsShown() && m_slideShowActive && wxGetLocalTime() >= m_nextScheduledShow)
    {
        ShowNextPicture();
    }
}

/// Start slideshow
void wxImagePinboardShape::StartSlideshow()
{
    if (m_timer.IsRunning())
        m_timer.Stop();

    m_slideShowActive = false;

    if (LoadBrowseFolder())
    {
        ShowFirstPicture();

        if (m_slideShowInterval > 0)
        {
            m_nextScheduledShow = wxGetLocalTime() + m_slideShowInterval;

            // To prod OnIdle into working
            m_timer.Start(m_slideShowInterval*1000);
        
            m_slideShowActive = true;
        }
    }
}

/// End slideshow
void wxImagePinboardShape::EndSlideshow()
{
    if (m_timer.IsRunning())
    {
        m_timer.Stop();
        
        m_slideShowActive = false;
    }
}

/// Show next picture
void wxImagePinboardShape::ShowFirstPicture()
{
    m_slideShowIdx = 0;
    ShowNextPicture();
}

/// Show next picture
void wxImagePinboardShape::ShowNextPicture()
{
    if (m_browseFiles.GetCount() == 0)
        return;

    if (m_slideShowIdx >= (int) m_browseFiles.GetCount())
        m_slideShowIdx = 0;

    // Load the picture
    wxString path = m_browseFolder + wxFILE_SEP_PATH + m_browseFiles[m_slideShowIdx];
    if (wxFileExists(path))
    {
        wxImage image;
        if (m_imageBlock.MakeImageBlock(path, image, wxImageBlock::DetermineImageType(path), false))
        {
            if (image.GetWidth() > image.GetHeight())
            {
                if (image.GetWidth() > m_maxDimension)
                {
                    double scale = (double(m_maxDimension) / double(image.GetWidth()));
                    int height = (int) (double(image.GetHeight()) * scale);
                    image.Rescale(m_maxDimension, height, wxIMAGE_QUALITY_HIGH);
                }
            }
            else
            {
                if (image.GetHeight() > m_maxDimension)
                {
                    double scale = (double(m_maxDimension) / double(image.GetHeight()));
                    int width = (int) (double(image.GetWidth()) * scale);
                    image.Rescale(width, m_maxDimension, wxIMAGE_QUALITY_HIGH);
                }
            }
            
            m_bitmap = wxBitmap(image);

            if (m_bitmap.Ok())
                SetSizeFromBitmap();

            if (GetData() && GetData()->GetPinboardCtrl())
            {
                // TODO: find combined old and new rectangles
                GetData()->GetPinboardCtrl()->Refresh(false);
            }
        }
    }

    m_nextScheduledShow = wxGetLocalTime() + m_slideShowInterval;

    m_slideShowIdx ++;
}

/// Load the folder and sort
bool wxImagePinboardShape::LoadBrowseFolder()
{
    m_browseFiles.Clear();

    wxLogNull log;

    wxDir dir(m_browseFolder);
    if (!dir.IsOpened())
        return false;
    
    wxString filename;
    bool cont = dir.GetFirst(& filename, wxT("*.*"), wxDIR_FILES);
    while (cont)
    {
        if (wxImageBlock::DetermineImageType(filename) != -1)
        {
            wxString imageFile = filename;
            m_browseFiles.Add(imageFile);
        }
        
        cont = dir.GetNext(& filename);
    }

    if (m_browseMode & wxPINBOARD_IMAGE_SHAPE_BROWSE_RANDOM)
        RandomizeOrder(m_browseFiles);
    else
        m_browseFiles.Sort();

    return true;
}

/// Randomize ordering of the files
void wxImagePinboardShape::RandomizeOrder(wxArrayString& imageFiles)
{
    if (imageFiles.GetCount() > 1)
    {
#ifdef __WXDEBUG__
        int oldCount = imageFiles.GetCount();
#endif

        wxArrayString randomList;

        while (imageFiles.GetCount() > 0)
        {
            wxString item = imageFiles[0];
            imageFiles.RemoveAt(0);

            if (randomList.GetCount() == 0)
                randomList.Add(item);
            else
            {
                int idx = rand() % randomList.GetCount();
                if (idx == (int) (randomList.GetCount()-1))
                    randomList.Add(item);
                else
                {
                    randomList.Insert(item, idx);
                }
            }
        }
        wxASSERT( oldCount == (int) randomList.GetCount() );
        imageFiles = randomList;
    }
}
