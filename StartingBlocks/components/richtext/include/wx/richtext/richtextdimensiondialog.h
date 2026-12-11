/////////////////////////////////////////////////////////////////////////////
// Name:        wx/include/richtext/richtextdimensiondialog.h
// Purpose:     A dialog for entering a dimension, such as row height.
// Author:      Julian Smart
// Modified by: 
// Created:     25/09/2013 16:33:49
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTDIMENSIONDIALOG_H_
#define _RICHTEXTDIMENSIONDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "wx/richtext/richtextbuffer.h"
#include "../../include/uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTDIMENSIONDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTDIMENSIONDIALOG_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTDIMENSIONDIALOG_IDNAME ID_RICHTEXTDIMENSIONDIALOG
#define SYMBOL_WXRICHTEXTDIMENSIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTDIMENSIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextDimensionDialog class declaration
 */

class wxRichTextDimensionDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextDimensionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextDimensionDialog();
    wxRichTextDimensionDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTDIMENSIONDIALOG_STYLE );

    /// Destructor
    ~wxRichTextDimensionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets the label previously set with SetLabel
    const wxString& GetDimensionLabel() const { return m_label; }
    
    /// Sets the label used on the dialog.
    void SetDimensionLabel(const wxString& label) { m_label = label; }

    /// Returns the dimension entered
    const wxTextAttrDimension& GetDimension() const { return m_dimension; }
    
    /// Sets the initial dimension
    void SetDimension(const wxTextAttrDimension& dim) { m_dimension = dim; }
    
    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

////@begin wxRichTextDimensionDialog event handler declarations

////@end wxRichTextDimensionDialog event handler declarations

////@begin wxRichTextDimensionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextDimensionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextDimensionDialog member variables
    wxStaticText* m_labelCtrl;
    wxTextCtrl* m_dimensionText;
    wxComboBox* m_dimensionUnits;
    /// Control identifiers
    enum {
        ID_RICHTEXTDIMENSIONDIALOG = 10000,
        ID_RICHTEXTDIMENSIONDIALOG_WIDTH_TEXTCTRL = 11505,
        ID_RICHTEXTDIMENSIONDIALOG_WIDTH_UNITS = 11506
    };
////@end wxRichTextDimensionDialog member variables

    wxString            m_label;
    wxTextAttrDimension m_dimension;
};

#endif
    // _RICHTEXTDIMENSIONDIALOG_H_
