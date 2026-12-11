/////////////////////////////////////////////////////////////////////////////
// Name:        colourswatch.cpp
// Purpose:     A colour swatch control
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id:$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/fileconf.h"
#include "wx/dir.h"
#include "wx/filedlg.h"
#include "wx/settings.h"

#include "uiutils/colordlgex.h"
#include "uiutils/uiutils.h"
#include "uiutils/colourswatch.h"

// Convert a colour to a 6-digit hex string
static wxString ColourToHexString(const wxColour& col);

// Convert 6-digit hex string to a colour
static wxColour HexStringToColour(const wxString& hex);

// #include "browseimage.h"

/*
 * A control for displaying a small preview of a colour or bitmap
 */

BEGIN_EVENT_TABLE(wxColourSwatch, wxControl)
    EVT_PAINT(wxColourSwatch::OnPaint)
    EVT_MOUSE_EVENTS(wxColourSwatch::OnMouseEvent)
    EVT_MENU_RANGE(wxSWATCH_MENU_MIN, wxSWATCH_MENU_MAX, wxColourSwatch::OnMenu)
END_EVENT_TABLE()

DEFINE_EVENT_TYPE(wxEVT_COMMAND_SWATCH_CHANGED)
IMPLEMENT_DYNAMIC_CLASS(wxColourSwatchEvent, wxNotifyEvent)

IMPLEMENT_CLASS(wxColourSwatch, wxControl)

wxColourData* wxColourSwatch::sm_colourData = NULL;

wxColourSwatch::wxColourSwatch(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style,
                               const wxValidator& validator)
{
    wxBorder borderStyle = (wxBorder) (style & wxBORDER_MASK);
    if (borderStyle == wxBORDER_DEFAULT)
        borderStyle = UIUtilities::GetControlBorderStyle();

    wxControl::Create(parent, id, pos, size, style|borderStyle, validator);

    m_swatchMode = wxSWATCH_MODE_COLOUR;
    SetColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    m_menu = NULL;

    SetInitialSize(size);
}

wxColourSwatch::~wxColourSwatch()
{
    if (m_menu)
    {
        delete m_menu;
    }
}

wxSize wxColourSwatch::DoGetBestSize() const
{
    return GetSize();
}

#if wxCHECK_VERSION(3,1,0)
// Is this an odd number?
static bool IsOdd(long i)
{
    return (2 * int(i / 2)) != i;
}
#endif

void wxColourSwatch::SetBitmap(const wxString& filename, const wxBitmap& bitmap)
{
    m_bitmapFilename = filename;
    m_bitmap = bitmap;

#if wxCHECK_VERSION(3,1,0)
    if (m_bitmap.IsOk() && HiDPI::GetBitmapScale(this) > 1.0)
    {
        if (bitmap.GetScaleFactor() > 1.0 || IsOdd(bitmap.GetWidth()) || IsOdd(bitmap.GetHeight()))
            m_hiresBitmap = m_bitmap;
        else
        {
            // We'll draw twice as much of the image on the control.
            wxImage image(bitmap.ConvertToImage());
            m_hiresBitmap = wxBitmap(image, -1, 2.0);
        }
    }
    else
        m_hiresBitmap = wxNullBitmap;
#endif
}

static bool TileBitmap(const wxRect& rect, wxDC& dc, const wxBitmap& bitmap)
{
    int w = bitmap.GetWidth();
    int h = bitmap.GetHeight();

    wxMemoryDC dcMem;

    dcMem.SelectObjectAsSource(bitmap);

    int i, j;
    for (i = rect.x; i < rect.x + rect.width; i += w)
    {
        for (j = rect.y; j < rect.y + rect.height; j+= h)
            dc.Blit(i, j, HiDPI::GetScaledBitmapWidth(bitmap), HiDPI::GetScaledBitmapHeight(bitmap), & dcMem, 0, 0, wxCOPY, true /* use mask */);
    }
    dcMem.SelectObject(wxNullBitmap);

    return true;
}

void wxColourSwatch::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    switch (m_swatchMode)
    {
    case wxSWATCH_MODE_COLOUR:
        {
            // Assume that the OnEraseBackground will handle a plain colour background
            break;
        }
    case wxSWATCH_MODE_BITMAP:
        {
            wxRect rect(GetClientRect());
            wxPen pen(GetBackgroundColour());
            wxBrush brush(GetBackgroundColour());
            dc.SetPen(pen);
            dc.SetBrush(brush);
            dc.DrawRectangle(rect);
#if wxCHECK_VERSION(3,1,0)
            if (m_hiresBitmap.IsOk())
            {
                wxRect rect = GetRect();
                rect.x = 0; rect.y = 0;
                TileBitmap(rect, dc, m_hiresBitmap);
            }
            else
#endif
            if (m_bitmap.Ok())
            {
                wxRect rect = GetRect();
                rect.x = 0; rect.y = 0;
                TileBitmap(rect, dc, m_bitmap);
            }
            break;
        }
    }
}

void wxColourSwatch::OnMouseEvent(wxMouseEvent& event)
{
    if (event.LeftDown())
    {
        wxWindow* parent = GetParent();
        while (parent != NULL && !parent->IsKindOf(CLASSINFO(wxDialog)) && !parent->IsKindOf(CLASSINFO(wxFrame)))
            parent = parent->GetParent();

        bool cancelled = false;

        switch (m_swatchMode)
        {
        case wxSWATCH_MODE_COLOUR:
            {
                wxColourData data;
                if (sm_colourData)
                    data = * sm_colourData;

                data.SetChooseFull(true);
                data.SetColour(m_colour);
                wxColourDialogEx *dialog = new wxColourDialogEx(parent, &data);
                // Crashes on wxMac (no m_peer)
#ifndef __WXMAC__
                dialog->SetTitle(_("Colour"));
#endif
                if (dialog->ShowModal() == wxID_OK)
                {
                    wxColourData retData = dialog->GetColourData();
                    m_colour = retData.GetColour();
                    SetBackgroundColour(m_colour);

                    if (sm_colourData)
                        (*sm_colourData) = retData;
                }
                else
                    cancelled = true;

                dialog->Destroy();
                Refresh();
                break;
            }
        case wxSWATCH_MODE_BITMAP:
            {
                if (HasFlag(wxSWATCH_BITMAP_MENU))
                {
                    ShowMenu();
                }
                else
                {
                    wxString filename = GetBitmapFilename(parent);
                    if (!filename.IsEmpty())
                    {
                        LoadImage(filename);
                    }
                }
                break;
            }
        }

        if (!cancelled)
        {
            wxColourSwatchEvent event(wxEVT_COMMAND_SWATCH_CHANGED, GetId());
            GetEventHandler()->ProcessEvent(event);
        }
    }
}

wxString wxColourSwatch::GetBitmapFilename(wxWindow* parent)
{
    wxString defaultFilename = m_bitmapFilename;
    wxString defaultDir = wxPathOnly(defaultFilename);
    if (defaultDir.IsEmpty())
        defaultDir = m_defaultDir;
    wxString defaultFile = wxFileNameFromPath(defaultFilename);

    // Mac can't cope with complex filespec
#ifdef __WXMAC__
    wxString wildcard = wxT("JPEG files (*.jpg)|*.jpg|PNG files (*.png)|*.png|GIF files (*.gif)|*.gif|BMP files (*.bmp)|*.bmp|All files (*.*)|*.*");
#else
    wxString wildcard = wxT("JPEG files (*.jpg)|*.jp*|PNG files (*.png)|*.png|GIF files (*.gif)|*.gif|BMP files (*.bmp)|*.bmp|All files (*.*)|*.*");
#endif

    wxFileDialog dialog(parent, _("Please choose an image."),
        defaultDir, defaultFile, wildcard);

    if (dialog.ShowModal() == wxID_OK)
    {
        m_defaultDir = wxPathOnly(dialog.GetPath());
        return dialog.GetPath();
    }
    else
    {
        return wxEmptyString;
    }
}

bool wxColourSwatch::LoadImage(const wxString& filename)
{
    if (!filename.IsEmpty() && wxFileExists(filename))
    {
        int imageType = wxImageBlock::DetermineImageType(filename);
        if (imageType != -1)
        {
            wxImage *image = new wxImage;
            if (!image->LoadFile(filename, (wxBitmapType) imageType))
            {
                delete image;
                wxString msg;
                msg.Printf(_("Sorry, could not load background image %s."), (const wxChar*) filename);
                wxMessageBox(msg);
                return false;
            }
            else
            {
                if (UseImageBlock())
                {
                    wxImage tempImage; // not actually used
                    m_imageBlock.MakeImageBlock(filename, imageType, tempImage, false /* don't convert to JPEG */);
                }

                m_bitmap = wxBitmap(*image);

#if wxCHECK_VERSION(3,1,0)
                if (HiDPI::GetBitmapScale(this) > 1.0)
                {
                    m_hiresBitmap = wxBitmap(*image, -1, 2.0);
                }
#endif

                m_bitmapFilename = filename;
                delete image;
                Refresh();
                return true;
            }
        }
    }
    return false;
}

bool wxColourSwatch::LoadFromBlock()
{
    if (UseImageBlock() && m_imageBlock.Ok())
    {
        wxImage image;
        m_imageBlock.Load(image);
        m_bitmap = wxBitmap(image);
#if wxCHECK_VERSION(3,1,0)
        if (HiDPI::GetBitmapScale(this) > 1.0)
        {
            m_hiresBitmap = wxBitmap(image, -1, 2.0);
        }
#endif
        Refresh();
        return true;
    }
    return false;
}

// Set as hex string
void wxColourSwatch::SetColourString(const wxString& colourString)
{
    m_colour.Set(wxT("#") + colourString);
    SetBackgroundColour(m_colour);
    Refresh();
}

wxString wxColourSwatch::GetColourString() const
{
    // Strip # from string
    return m_colour.GetAsString(wxC2S_HTML_SYNTAX).Mid(1);
}

// Convert style name to mode id
int wxColourSwatch::SwatchNameToMode(const wxString& name)
{
    if (name == wxT("Color") || name == wxT("Colour"))
        return wxSWATCH_MODE_COLOUR;
    else if (name == wxT("Bitmap"))
        return wxSWATCH_MODE_BITMAP;
    else
    {
        wxASSERT( FALSE );
        return wxSWATCH_MODE_COLOUR;
    }
}

// Convert mode id to style name
wxString wxColourSwatch::SwatchModeToName(int mode)
{
    if (mode == wxSWATCH_MODE_BITMAP)
        return wxT("Bitmap");
    else
        return wxT("Colour");
}

void wxColourSwatch::ShowMenu()
{
    if (!m_defaultDir.IsEmpty() && wxDirExists(m_defaultDir))
    {
        wxArrayString files;
        {
            wxDir d;
            if (d.Open(m_defaultDir))
            {
                wxString filename;
                bool cont = d.GetFirst(& filename, wxT("*.*"), wxDIR_FILES);
                while (cont)
                {
                    wxString path, name, ext;
                    wxFileName::SplitPath(filename, & path, & name, & ext);

                    ext.MakeLower();
                    if (ext == wxT("jpg") || ext == wxT("tif") || ext == wxT("tiff") ||
                        ext == wxT("png") || ext == wxT("pcx") || ext == wxT("gif") || ext == wxT("xpm"))
                    {
                        files.Add(filename);
                    }

                    cont = d.GetNext(& filename);
                }
            }
        }

        if (files.GetCount() > 0)
        {
            files.Sort();
            if (m_menu)
            {
                delete m_menu;
            }
            m_menu = new wxMenu;
            m_menu->SetEventHandler(this);
            size_t i;
            for (i = 0; i < files.GetCount(); i++)
            {
                m_menu->Append(wxSWATCH_MENU_MIN+i, files[i]);
            }
            wxSize sz = GetSize();
            int x = sz.x/2;
            int y = sz.y/2;
            PopupMenu(m_menu, x, y);
        }
    }
}

void wxColourSwatch::OnMenu(wxCommandEvent& event)
{
    if (HasFlag(wxSWATCH_BITMAP_MENU))
    {
        wxString name = m_menu->GetLabel(event.GetId());
        wxString filename = m_defaultDir + wxFILE_SEP_PATH + name;
        LoadImage(filename);
    }
}

// ----------------------------------------------------------------------------
// Validator for wxColourSwatch
// ----------------------------------------------------------------------------

IMPLEMENT_DYNAMIC_CLASS(wxColourSwatchValidator, wxValidator)

BEGIN_EVENT_TABLE(wxColourSwatchValidator, wxValidator)
END_EVENT_TABLE()

wxColourSwatchValidator::wxColourSwatchValidator(wxColour* colourVal, wxBitmap* bitmapVal,
        wxString* bitmapFilenameVal)
{
    Init();

    m_colourValue = colourVal;
    m_bitmapValue = bitmapVal;
    m_bitmapFilenameValue = bitmapFilenameVal;
}

wxColourSwatchValidator::wxColourSwatchValidator(wxColour* colourVal, wxImageBlock* imageBlockVal)
{
    Init();

    m_colourValue = colourVal;
    m_imageBlockValue = imageBlockVal;
}

// Pass a string address for a hex colour value
wxColourSwatchValidator::wxColourSwatchValidator(wxString* colourVal)
{
    Init();

    m_hexValue = colourVal;
}


wxColourSwatchValidator::wxColourSwatchValidator(const wxColourSwatchValidator& val)
{
    Copy(val);
}

void wxColourSwatchValidator::Init()
{
    m_hexValue = NULL;
    m_colourValue = NULL;
    m_bitmapValue = NULL;
    m_bitmapFilenameValue = NULL;
    m_imageBlockValue = NULL;
}

bool wxColourSwatchValidator::Copy(const wxColourSwatchValidator& val)
{
    wxValidator::Copy(val);

    m_colourValue = val.m_colourValue;
    m_bitmapValue = val.m_bitmapValue;
    m_bitmapFilenameValue = val.m_bitmapFilenameValue;
    m_imageBlockValue = val.m_imageBlockValue;
    m_hexValue = val.m_hexValue;

    return TRUE;
}

wxColourSwatchValidator::~wxColourSwatchValidator()
{
}

// Called when the value in the window must be validated.
// This function can pop up an error message.
bool wxColourSwatchValidator::Validate(wxWindow *WXUNUSED(parent))
{
    if( !CheckValidator() )
        return FALSE;

    wxColourSwatch* control = (wxColourSwatch *) m_validatorWindow ;

    // If window is disabled, simply return
    if ( !control->IsEnabled() )
        return TRUE;

    // TODO: validity of these variables depends
    // on the state of the swatch.
#if 0
    if (m_bitmapValue && !m_bitmapValue->Ok())
    {
        wxString errormsg(_("The bitmap is invalid."));

        wxMessageBox(errormsg, _("Validation conflict"),
                     wxOK | wxICON_EXCLAMATION, parent);
        return FALSE;
    }
    if (m_colourValue && !m_colourValue->Ok())
    {
        wxString errormsg(_("The colour is invalid."));

        wxMessageBox(errormsg, _("Validation conflict"),
                     wxOK | wxICON_EXCLAMATION, parent);
        return FALSE;
    }
#endif

    return TRUE;
}

// Called to transfer data to the window
bool wxColourSwatchValidator::TransferToWindow(void)
{
    if( !CheckValidator() )
        return FALSE;

    wxColourSwatch* control = (wxColourSwatch*) m_validatorWindow ;

    if (m_colourValue && m_colourValue->Ok())
        control->SetColour(* m_colourValue);

    if (m_bitmapValue && m_bitmapValue->Ok())
        control->SetBitmap(control->GetFilename(), * m_bitmapValue);

    if (m_bitmapFilenameValue)
        control->SetBitmap(* m_bitmapFilenameValue, control->GetBitmap());

    if (m_imageBlockValue)
    {
        wxASSERT(control->UseImageBlock());

        control->SetImageBlock((*m_imageBlockValue));

        wxImage image;
        if (control->GetImageBlock().Load(image))
        {
            wxBitmap bitmap = wxBitmap(image);
            control->SetBitmap(control->GetFilename(), bitmap);
        }
    }

    if (m_hexValue)
    {
        if (!m_hexValue->IsEmpty())
        {
            wxColour col = HexStringToColour(* m_hexValue);
            control->SetColour(col);
        }
    }

    control->Refresh();

    return TRUE;
}

// Called to transfer data to the window
bool wxColourSwatchValidator::TransferFromWindow(void)
{
    if( !CheckValidator() )
        return FALSE;

    wxColourSwatch* control = (wxColourSwatch*) m_validatorWindow ;

    if (m_colourValue)
        (*m_colourValue) = control->GetColour();

    if (m_bitmapValue)
        (*m_bitmapValue) = control->GetBitmap();

    if (m_bitmapFilenameValue)
        (*m_bitmapFilenameValue) = control->GetFilename();

    if (m_imageBlockValue)
    {
        wxASSERT(control->UseImageBlock());

        (*m_imageBlockValue) = control->GetImageBlock();
    }

    if (m_hexValue)
        (*m_hexValue) = ColourToHexString(control->GetColour());

    return TRUE;
}

bool wxColourSwatchValidator::CheckValidator() const
{
    wxCHECK_MSG( m_validatorWindow, FALSE,
        _T("No window associated with validator") );
    wxCHECK_MSG( m_validatorWindow->IsKindOf(CLASSINFO(wxColourSwatch)), FALSE,
        _T("wxColourSwatchValidator is only for wxColourSwatch's") );
    wxCHECK_MSG( (m_hexValue || m_colourValue || m_bitmapFilenameValue || m_bitmapValue || m_imageBlockValue), FALSE,
        _T("No variable storage for validator") );

    return TRUE;
}

// ----------------------------------------------------------------------------
// Validator for wxChoice type selector for wxColourSwatch
// ----------------------------------------------------------------------------

IMPLEMENT_DYNAMIC_CLASS(wxColourSwatchTypeValidator, wxValidator)

BEGIN_EVENT_TABLE(wxColourSwatchTypeValidator, wxValidator)
    EVT_CHOICE(-1, wxColourSwatchTypeValidator::OnChangeSelection)
END_EVENT_TABLE()

wxColourSwatchTypeValidator::wxColourSwatchTypeValidator(wxString* swatchTypeVal,
        wxColourSwatch* swatchControl)
{
    m_swatchTypeValue = swatchTypeVal;
    m_swatchControl = swatchControl;

    // Note that app must add strings in this order for this to work
    m_untranslatedStrings.Add(wxT("Colour"));
    m_untranslatedStrings.Add(wxT("Bitmap"));
}

wxColourSwatchTypeValidator::wxColourSwatchTypeValidator(const wxColourSwatchTypeValidator& val)
{
    Copy(val);
}

bool wxColourSwatchTypeValidator::Copy(const wxColourSwatchTypeValidator& val)
{
    wxValidator::Copy(val);

    m_swatchTypeValue = val.m_swatchTypeValue;
    m_swatchControl = val.m_swatchControl;
    m_untranslatedStrings = val.m_untranslatedStrings;

    return TRUE;
}

wxColourSwatchTypeValidator::~wxColourSwatchTypeValidator()
{
}

// Called when the value in the window must be validated.
// This function can pop up an error message.
bool wxColourSwatchTypeValidator::Validate(wxWindow *WXUNUSED(parent))
{
    if( !CheckValidator() )
        return FALSE;

    wxChoice* control = (wxChoice*) m_validatorWindow ;

    // If window is disabled, simply return
    if ( !control->IsEnabled() )
        return TRUE;

    return TRUE;
}

// Called to transfer data to the window
bool wxColourSwatchTypeValidator::TransferToWindow(void)
{
    if( !CheckValidator() )
        return FALSE;

    wxChoice* control = (wxChoice*) m_validatorWindow ;

    if (m_swatchTypeValue)
    {
        int pos = m_untranslatedStrings.Index(* m_swatchTypeValue);
        if (pos != wxNOT_FOUND && pos < (int) control->GetCount())
        {
            control->SetSelection(pos);
        }
        else
            control->SetStringSelection(* m_swatchTypeValue);

        if (m_swatchControl)
            m_swatchControl->SetSwatchMode(m_swatchControl->SwatchNameToMode(* m_swatchTypeValue));
    }

    return TRUE;
}

// Called to transfer data to the window
bool wxColourSwatchTypeValidator::TransferFromWindow(void)
{
    if( !CheckValidator() )
        return FALSE;

    wxChoice* control = (wxChoice*) m_validatorWindow ;

    if (m_swatchTypeValue)
    {
        int pos = control->GetSelection();

        if (pos < (int) m_untranslatedStrings.GetCount())
        {
            (*m_swatchTypeValue) = m_untranslatedStrings[(unsigned int) pos];
        }
        else
            (*m_swatchTypeValue) = control->GetStringSelection();
    }

    return TRUE;
}

// Intercept choice events in order to
// notify the swatch control
void wxColourSwatchTypeValidator::OnChangeSelection(wxCommandEvent& WXUNUSED(event))
{
    wxChoice* control = (wxChoice*) m_validatorWindow ;
    if (!control)
        return;

    if (m_swatchControl)
    {
        wxString selStr;

        int sel = control->GetSelection();
        if (sel < (int) m_untranslatedStrings.GetCount())
            selStr = m_untranslatedStrings[(unsigned int) sel];
        else
            selStr = control->GetStringSelection();
        m_swatchControl->SetSwatchMode(m_swatchControl->SwatchNameToMode(selStr));
        m_swatchControl->Refresh();
    }
}

// Convert a colour to a 6-digit hex hering
wxString ColourToHexString(const wxColour& col)
{
    wxString hex;

    hex += wxDecToHex(col.Red());
    hex += wxDecToHex(col.Green());
    hex += wxDecToHex(col.Blue());

    return hex;
}

// Convert 6-digit hex hering to a colour
wxColour HexStringToColour(const wxString& hex)
{
    unsigned int r = 0;
    unsigned int g = 0;
    unsigned int b = 0;
    r = wxHexToDec(hex.Mid(0, 2));
    g = wxHexToDec(hex.Mid(2, 2));
    b = wxHexToDec(hex.Mid(4, 2));

    return wxColour(r, g, b);
}
