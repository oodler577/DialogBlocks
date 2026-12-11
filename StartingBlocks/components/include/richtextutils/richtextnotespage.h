/////////////////////////////////////////////////////////////////////////////
// Name:        richtextnotespage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/4/2016 11:10:46 AM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTNOTESPAGE_H_
#define _RICHTEXTNOTESPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

#include "wx/richtext/richtextdialogpage.h"

/*!
 * Forward declarations
 */

class wxRichTextFormattingDialog;

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTNOTESPAGE_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTNOTESPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTNOTESPAGE_IDNAME ID_RICHTEXTNOTESPAGE
#define SYMBOL_WXRICHTEXTNOTESPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTNOTESPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextNotesPage class declaration
 */

class wxRichTextNotesPage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextNotesPage )
    DECLARE_EVENT_TABLE()

public:
    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextNotesPage();
    wxRichTextNotesPage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTNOTESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTNOTESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTNOTESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTNOTESPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTNOTESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTNOTESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTNOTESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTNOTESPAGE_STYLE );

    /// Destructor
    ~wxRichTextNotesPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

////@begin wxRichTextNotesPage event handler declarations

////@end wxRichTextNotesPage event handler declarations

////@begin wxRichTextNotesPage member function declarations

    wxString GetNotes() const { return m_notes ; }
    void SetNotes(wxString value) { m_notes = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextNotesPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextNotesPage member variables
    wxBoxSizer* m_innerSizer;
    wxBoxSizer* m_staticTOCHeader;
    wxTextCtrl* m_notesCtrl;
public:
    wxString m_notes;
    /// Control identifiers
    enum {
        ID_RICHTEXTNOTESPAGE = 10990,
        ID_RICHTEXTNOTESPAGE_NOTES = 10991
    };
////@end wxRichTextNotesPage member variables

    bool m_readOnly;
};

/// Helper for transferring notes between page and object properties
class wxRichTextNotesHelper
{
public:
    wxRichTextNotesHelper(wxRichTextFormattingDialog* dlg = NULL) { m_dialog = dlg; }
    
    void GetNotesFromObject(const wxRichTextObject* obj);
    void GetNotesFromObject(const wxRichTextProperties& properties);
    
    void SetNotesInObject(wxRichTextObject* obj);
    void SetNotesInObject(wxRichTextProperties& properties);

    bool IsChanged(wxRichTextObject* obj) const;
    bool IsChanged(wxRichTextProperties& properties) const;

    void GetNotesFromDialog();
    void SetNotesInDialog();

    const wxString& GetNotes() const { return m_notes; }
    void SetNotes(const wxString& notes) { m_notes = notes; }
    
    wxRichTextNotesPage* GetPage() const;

    wxRichTextFormattingDialog* m_dialog;
    wxString                    m_oldNotes;
    wxString                    m_notes;
};

#endif
    // _RICHTEXTNOTESPAGE_H_
