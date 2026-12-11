/////////////////////////////////////////////////////////////////////////////
// Name:        include/wx/richtext/richtextinsertrowcoldialog.h
// Purpose:     A dialog for column and row insertion.
// Author:      Julian Smart
// Modified by: 
// Created:     25/09/2013 16:59:45
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTROWCOLINSERTDIALOG_H_
#define _RICHTEXTROWCOLINSERTDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/spinctrl.h"
#include "wx/statline.h"
////@end includes

#include "../../include/uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxSpinCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////!!!@begin control identifiers
#define SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_IDNAME ID_RICHTEXTROWCOLINSERTIONDIALOG
#define SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_POSITION wxDefaultPosition
////!!!@end control identifiers


/*!
 * wxRichTextInsertRowColDialog class declaration
 */

class wxRichTextInsertRowColDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextInsertRowColDialog )
    DECLARE_EVENT_TABLE()

public:
    enum { Undefined, Rows, Columns };
    
    /// Constructors
    wxRichTextInsertRowColDialog();
    wxRichTextInsertRowColDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTINSERTROWCOLDIALOG_STYLE );

    /// Destructor
    ~wxRichTextInsertRowColDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Sets row/column mode: wxRichTextInsertRowColDialog::Rows or wxRichTextInsertRowColDialog::Columns
    void SetRowColMode(int mode) { m_rowColMode = mode; }

    /// Gets row/column mode: wxRichTextInsertRowColDialog::Rows or wxRichTextInsertRowColDialog::Columns
    int GetRowColMode() const { return m_rowColMode; }

    /// Sets the row or column count
    void SetRowColCount(int count) { m_rowOrColCount = count; }

    /// Returns the row or column count
    int GetRowColCount() const { return m_rowOrColCount; }
    
    /// Pass @true if the columns or rows should be inserted before the current one.
    void SetInsertBefore(bool before) { m_insertBefore = before; }

    /// Returns @true if the columns or rows will be inserted before the current one.
    bool GetInsertBefore() const { return m_insertBefore; }

////@begin wxRichTextInsertRowColDialog event handler declarations

////@end wxRichTextInsertRowColDialog event handler declarations

////@begin wxRichTextInsertRowColDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextInsertRowColDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextInsertRowColDialog member variables
    wxStaticText* m_labelCtrl;
    wxSpinCtrl* m_rowColCountCtrl;
    wxRadioButton* m_beforeCtrl;
    wxRadioButton* m_afterCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTROWCOLINSERTIONDIALOG = 10000,
        ID_RICHTEXTROWCOLINSERT_COUNT = 10001,
        ID_RICHTEXTDIMENSIONDIALOG_BEFORE = 10002,
        ID_RICHTEXTDIMENSIONDIALOG_AFTER = 10003
    };
////@end wxRichTextInsertRowColDialog member variables

    int     m_rowColMode;
    int     m_rowOrColCount;
    bool    m_insertBefore;
};

#endif
    // _RICHTEXTROWCOLINSERTDIALOG_H_
