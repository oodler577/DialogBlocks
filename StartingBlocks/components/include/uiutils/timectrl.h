/////////////////////////////////////////////////////////////////////////////
// Name:        timectrl.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     19/01/2014 10:12:33
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TIMECTRL_H_
#define _TIMECTRL_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/spinctrl.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxTimeCtrl;
class wxSpinCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_TIMECTRL 10000
#define SYMBOL_WXTIMECTRL_STYLE wxNO_BORDER
#define SYMBOL_WXTIMECTRL_IDNAME ID_TIMECTRL
#define SYMBOL_WXTIMECTRL_SIZE wxSize(200, 30)
#define SYMBOL_WXTIMECTRL_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxTimeCtrl class declaration
 */

class wxTimeCtrl: public wxControl
{    
    DECLARE_DYNAMIC_CLASS( wxTimeCtrl )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxTimeCtrl();
    wxTimeCtrl(wxWindow* parent, wxWindowID id = ID_TIMECTRL, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(200, 30), long style = wxNO_BORDER);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = ID_TIMECTRL, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(200, 30), long style = wxNO_BORDER);

    /// Destructor
    ~wxTimeCtrl();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Sets the time in seconds
    void SetTime(double t);

    /// Gets the time in seconds
    double GetTime() const;

    virtual void SetSize( int x, int y, int width, int height,
                  int sizeFlags = wxSIZE_AUTO );

////@begin wxTimeCtrl event handler declarations

    /// wxEVT_SIZE event handler for ID_TIMECTRL
    void OnSize( wxSizeEvent& event );

////@end wxTimeCtrl event handler declarations

    virtual wxSize DoGetBestSize() const;
    
    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxTimeCtrl member variables
    wxSpinCtrl* m_hourCtrl;
    wxSpinCtrl* m_minCtrl;
    wxTextCtrl* m_secondsCtrl;
////@end wxTimeCtrl member variables
};

// ----------------------------------------------------------------------------
// Validator for wxTimeCtrl
// ----------------------------------------------------------------------------

class wxTimeCtrlValidator: public wxValidator
{
DECLARE_DYNAMIC_CLASS(wxTimeCtrlValidator)
public:

    wxTimeCtrlValidator(double* t = NULL);
    wxTimeCtrlValidator(const wxTimeCtrlValidator& val);

    ~wxTimeCtrlValidator();

    void Init();

    virtual wxObject *Clone() const { return new wxTimeCtrlValidator(*this); }
    bool Copy(const wxTimeCtrlValidator& val);

    // Called when the value in the window must be validated.
    // This function can pop up an error message.
    virtual bool Validate(wxWindow *parent);

    // Called to transfer data to the window
    virtual bool TransferToWindow();

    // Called to transfer data to the window
    virtual bool TransferFromWindow();

    double* GetTime() { return m_time; }

DECLARE_EVENT_TABLE()

protected:
    double*         m_time;
    bool CheckValidator() const
    {
        wxCHECK_MSG( m_validatorWindow, false,
                     _T("No window associated with validator") );
        wxCHECK_MSG( m_validatorWindow->IsKindOf(CLASSINFO(wxTimeCtrl)), false,
                     _T("wxTimeCtrlValidator is only for wxTimeCtrl") );
        wxCHECK_MSG( (m_time), false,
                     _T("No variable storage for validator") );

        return true;
    }
};


#endif
    // _TIMECTRL_H_
