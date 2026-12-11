/////////////////////////////////////////////////////////////////////////////
// Name:        fontselector.h
// Purpose:     A font selector control
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id:$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _FONTSELECTOR_H_
#define _FONTSELECTOR_H_

#include "wx/cmndata.h"
#include "wx/html/htmlwin.h"
#include "wx/tbarbase.h"
#include "wx/validate.h"
#include "wx/spinctrl.h"
#if wxCHECK_VERSION(2,9,0)
#include "wx/fontdata.h"
#endif

#include "imageutils/imageblock.h"

/**
 @class wxFontSelectorCtrl

 A control for displaying a font preview.
 */

class wxFontSelectorCtrl: public wxControl
{
    DECLARE_CLASS(wxFontSelectorCtrl)
public:
    wxFontSelectorCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0,
        const wxValidator& validator = wxDefaultValidator);

    void OnPaint(wxPaintEvent& event);
    void OnMouseEvent(wxMouseEvent& event);

    void SetFontData(const wxFontData& fontData) { m_fontData = fontData; };
    const wxFontData& GetFontData() const { return m_fontData; };
    wxFontData& GetFontData() { return m_fontData; };

    void SetSampleText(const wxString& sample) { m_sampleText = sample; }
    const wxString& GetSampleText() const { return m_sampleText; };

    void SetTextBackgroundColour(const wxColour& colour) { m_textBackgroundColour = colour; }
    const wxColour& GetTextBackgroundColour() const { return m_textBackgroundColour; }

    virtual wxSize DoGetBestSize() const;

protected:
    wxFontData  m_fontData;
    wxColour    m_textBackgroundColour;
    wxString    m_sampleText;

DECLARE_EVENT_TABLE()
};

class WXDLLEXPORT wxFontSelectorCtrlEvent : public wxNotifyEvent
{
public:
    wxFontSelectorCtrlEvent(wxEventType commandType = wxEVT_NULL, int id = 0):
                 wxNotifyEvent(commandType, id)
    {

    }

private:

    DECLARE_DYNAMIC_CLASS(wxFontSelectorCtrlEvent);
};

typedef void (wxEvtHandler::*wxFontSelectorCtrlEventFunction)(wxFontSelectorCtrlEvent&);

// ----------------------------------------------------------------------------
// Font selector control events and macros for handling them
// ----------------------------------------------------------------------------

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_FONT_SELECTION_CHANGED, 801)
END_DECLARE_EVENT_TYPES()

#define EVT_FONT_SELECTION_CHANGED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_FONT_SELECTION_CHANGED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxFontSelectorCtrlEventFunction) & fn, (wxObject *) NULL ),

// ----------------------------------------------------------------------------
// Validator for wxFontSelectorCtrl
// ----------------------------------------------------------------------------

class wxFontSelectorValidator: public wxValidator
{
DECLARE_DYNAMIC_CLASS(wxFontSelectorValidator)
public:

    wxFontSelectorValidator(wxFontData *val = NULL);
    wxFontSelectorValidator(wxFont *fontVal, wxColour* colourVal = NULL);
    wxFontSelectorValidator(int* pointSize, int* family, int* weight, int* style, bool* underlined, wxString* faceName);
    wxFontSelectorValidator(int* pointSize, wxString* faceName);
    wxFontSelectorValidator(const wxFontSelectorValidator& val);

    ~wxFontSelectorValidator();

    void Init();

    // Make a clone of this validator (or return NULL) - currently necessary
    // if you're passing a reference to a validator.
    // Another possibility is to always pass a pointer to a new validator
    // (so the calling code can use a copy constructor of the relevant class).
    virtual wxObject *Clone() const { return new wxFontSelectorValidator(*this); }
    bool Copy(const wxFontSelectorValidator& val);

    // Called when the value in the window must be validated.
    // This function can pop up an error message.
    virtual bool Validate(wxWindow *parent);

    // Called to transfer data to the window
    virtual bool TransferToWindow();

    // Called to transfer data to the window
    virtual bool TransferFromWindow();

    wxFontData* GetFontData() { return m_fontDataValue; }

DECLARE_EVENT_TABLE()

protected:
    wxFontData*     m_fontDataValue;

    int*            m_pointSize;
    int*            m_family;
    int*            m_weight;
    int*            m_style;
    bool*           m_underlined;
    wxString*       m_faceName;

    wxFont*         m_fontValue;
    wxColour*       m_colourValue;

    bool CheckValidator() const
    {
        wxCHECK_MSG( m_validatorWindow, false,
                     _T("No window associated with validator") );
        wxCHECK_MSG( m_validatorWindow->IsKindOf(CLASSINFO(wxFontSelectorCtrl)) || m_validatorWindow->IsKindOf(CLASSINFO(wxSpinCtrl)), false,
                     _T("wxFontSelectorValidator is only for wxFontSelectorCtrls and wxSpinCtrls") );
        wxCHECK_MSG( (m_fontDataValue || m_fontValue || m_pointSize), false,
                     _T("No variable storage for validator") );

        return true;
    }
};

#endif
    // _FONTSELECTOR_H_

