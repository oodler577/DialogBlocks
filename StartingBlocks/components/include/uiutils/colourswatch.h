/////////////////////////////////////////////////////////////////////////////
// Name:        colourswatch.h
// Purpose:     A colour swatch control
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id:$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _COLOURSWATCH_H_
#define _COLOURSWATCH_H_

#include "wx/cmndata.h"
#include "wx/validate.h"

#include "imageutils/imageblock.h"

#ifdef LoadImage
#undef LoadImage
#endif

/*
 * A control for displaying a small preview of a colour or bitmap
 */

#define wxSWATCH_MODE_COLOUR    1
#define wxSWATCH_MODE_BITMAP    2

// Use a menu of files in the default dir instead of a file selector
#define wxSWATCH_BITMAP_MENU    0x00000100

// Base and max menu ids for popup menu
#define wxSWATCH_MENU_MIN   3000
#define wxSWATCH_MENU_MAX   3200

// An extra style to indicate that an image block should be kept
#define wxSWATCH_USE_IMAGEBLOCK 0x1000

class wxColourData;

class wxColourSwatch: public wxControl
{
    DECLARE_CLASS(wxColourSwatch)
public:
    wxColourSwatch(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0,
        const wxValidator& validator = wxDefaultValidator);
    ~wxColourSwatch();

    void OnPaint(wxPaintEvent& event);
    void OnMouseEvent(wxMouseEvent& event);
    void OnMenu(wxCommandEvent& event);

    void SetBitmap(const wxString& filename, const wxBitmap& bitmap);
    void SetColour(const wxColour& colour) { m_colour = colour; SetBackgroundColour(m_colour); Refresh(); }
    void SetColourString(const wxString& colourString); // Set as hex string
    void SetSwatchMode(int mode) { m_swatchMode = mode; }

    void SetImageBlock(const wxImageBlock& imageBlock) { m_imageBlock = imageBlock; }
    const wxImageBlock& GetImageBlock() const { return m_imageBlock; }
    wxImageBlock& GetImageBlock() { return m_imageBlock; }
    bool UseImageBlock() const { return (GetWindowStyle() & wxSWATCH_USE_IMAGEBLOCK) != 0; }

    virtual void ShowMenu();
    virtual bool LoadImage(const wxString& filename);
    virtual bool LoadFromBlock();

    virtual wxString GetBitmapFilename(wxWindow* parent); // override to show different image browser

    wxBitmap& GetBitmap() { return m_bitmap; }
    wxBitmap& GetHiresBitmap() { return m_hiresBitmap; }
    wxString GetFilename() const { return m_bitmapFilename; }
    wxColour& GetColour() { return m_colour; }
    wxString GetColourString() const;
    int GetSwatchMode() const { return m_swatchMode; }
    // Convert style name to mode id
    static int SwatchNameToMode(const wxString& name) ;
    // Convert mode id to style name
    static wxString SwatchModeToName(int mode) ;

    /// The global colour data so that the swatch can automatically use custom colours defined
    /// in the application session.
    static wxColourData* GetColourData() { return sm_colourData; }
    static void SetColourData(wxColourData* data) { sm_colourData = data; }

    void SetDefaultDir(const wxString& dir) { m_defaultDir = dir; }
    const wxString& GetDefaultDir() const { return m_defaultDir; }

    virtual wxSize DoGetBestSize() const;

protected:
    int         m_swatchMode; // See mode types above
    wxBitmap    m_bitmap;
    wxBitmap    m_hiresBitmap;
    wxString    m_bitmapFilename;
    wxColour    m_colour;
    wxString    m_defaultDir;
    wxMenu*     m_menu;
    wxImageBlock    m_imageBlock;
    static wxColourData*    sm_colourData;

DECLARE_EVENT_TABLE()
};

class WXDLLEXPORT wxColourSwatchEvent : public wxNotifyEvent
{
public:
    wxColourSwatchEvent(wxEventType commandType = wxEVT_NULL, int id = 0):
                 wxNotifyEvent(commandType, id)
    {

    }

private:

    DECLARE_DYNAMIC_CLASS(wxColourSwatchEvent);
};

typedef void (wxEvtHandler::*wxColourSwatchEventFunction)(wxColourSwatchEvent&);

// ----------------------------------------------------------------------------
// swatch control events and macros for handling them
// ----------------------------------------------------------------------------

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_SWATCH_CHANGED, 800)
END_DECLARE_EVENT_TYPES()

#define EVT_COLOUR_SWATCH_CHANGED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_SWATCH_CHANGED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxColourSwatchEventFunction) & fn, (wxObject *) NULL ),

// ----------------------------------------------------------------------------
// Validator for wxColourSwatch
// ----------------------------------------------------------------------------

class wxColourSwatchValidator: public wxValidator
{
DECLARE_DYNAMIC_CLASS(wxColourSwatchValidator)
public:

    wxColourSwatchValidator() { Init(); }

    // Pass a string address for a hex colour value
    wxColourSwatchValidator(wxString* colourVal);

    // Pass a colour variable, and optionally bitmap and bitmap filename
    // variables to fill if the user selected a bitmap.
    // Optionally, pass a pointer to the wxChoice that determines
    // whether a bitmap or colour will be selected.
    // colourVal can be NULL if you're only allowing a bitmap choice.
    wxColourSwatchValidator(wxColour* colourVal, wxBitmap* bitmapVal = NULL,
        wxString* bitmapFilenameVal = NULL);

    wxColourSwatchValidator(wxColour* colourVal, wxImageBlock* imageBlockVal);

    wxColourSwatchValidator(const wxColourSwatchValidator& val);

    ~wxColourSwatchValidator();

    void Init();

    // Make a clone of this validator (or return NULL) - currently necessary
    // if you're passing a reference to a validator.
    // Another possibility is to always pass a pointer to a new validator
    // (so the calling code can use a copy constructor of the relevant class).
    virtual wxObject *Clone() const { return new wxColourSwatchValidator(*this); }
    bool Copy(const wxColourSwatchValidator& val);

    // Called when the value in the window must be validated.
    // This function can pop up an error message.
    virtual bool Validate(wxWindow *parent);

    // Called to transfer data to the window
    virtual bool TransferToWindow();

    // Called to transfer data to the window
    virtual bool TransferFromWindow();

DECLARE_EVENT_TABLE()

protected:
    wxColour*       m_colourValue;
    wxString*       m_bitmapFilenameValue;
    wxBitmap*       m_bitmapValue;
    wxImageBlock*   m_imageBlockValue;
    wxString*       m_hexValue;

    bool CheckValidator() const;
};

// ----------------------------------------------------------------------------
// Validator for wxChoice type selector for wxColourSwatch
// ----------------------------------------------------------------------------

class wxColourSwatchTypeValidator: public wxValidator
{
DECLARE_DYNAMIC_CLASS(wxColourSwatchTypeValidator)
public:

    wxColourSwatchTypeValidator() { m_swatchTypeValue = NULL; m_swatchControl = NULL; }

    wxColourSwatchTypeValidator(wxString* swatchTypeVal,
        wxColourSwatch* swatchControl);
    wxColourSwatchTypeValidator(const wxColourSwatchTypeValidator& val);

    ~wxColourSwatchTypeValidator();

    // Make a clone of this validator (or return NULL) - currently necessary
    // if you're passing a reference to a validator.
    // Another possibility is to always pass a pointer to a new validator
    // (so the calling code can use a copy constructor of the relevant class).
    virtual wxObject *Clone() const { return new wxColourSwatchTypeValidator(*this); }
    bool Copy(const wxColourSwatchTypeValidator& val);

    // Called when the value in the window must be validated.
    // This function can pop up an error message.
    virtual bool Validate(wxWindow *parent);

    // Called to transfer data to the window
    virtual bool TransferToWindow();

    // Called to transfer data to the window
    virtual bool TransferFromWindow();

    // Intercept choice events in order to
    // notify the swatch control
    void OnChangeSelection(wxCommandEvent& event);

DECLARE_EVENT_TABLE()

protected:
    wxString*       m_swatchTypeValue;
    wxColourSwatch* m_swatchControl;
    wxArrayString   m_untranslatedStrings;

    bool CheckValidator() const
    {
        wxCHECK_MSG( m_validatorWindow, FALSE,
                     _T("No window associated with validator") );
        wxCHECK_MSG( m_validatorWindow->IsKindOf(CLASSINFO(wxChoice)), FALSE,
                     _T("wxColourSwatchTypeValidator is only for wxChoice's") );
        wxCHECK_MSG( (m_swatchTypeValue && m_swatchControl), FALSE,
                     _T("No variable storage or swatch control for validator") );

        return TRUE;
    }
};

#endif
    // _COLOURSWATCH_H_
