/////////////////////////////////////////////////////////////////////////////
// Name:        pxnodeselectordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/01/2010 20:12:03
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PXNODESELECTORDIALOG_H_
#define _PXNODESELECTORDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/treectrl.h"
////@end includes

#include "pixie/pxdocview.h"
#include "uiutils/namedimagelist.h"

/*!
 * Forward declarations
 */

class pxDocumentSelectorTreeData;

////@begin forward declarations
class wxTreeCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_PXNODESELECTORDIALOG 12000
#define SYMBOL_PXDOCUMENTSELECTORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXDOCUMENTSELECTORDIALOG_TITLE _("Document Selection")
#define SYMBOL_PXDOCUMENTSELECTORDIALOG_IDNAME ID_PXNODESELECTORDIALOG
#define SYMBOL_PXDOCUMENTSELECTORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_PXDOCUMENTSELECTORDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * pxDocumentSelectorDialog class declaration
 */

class pxDocumentSelectorDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( pxDocumentSelectorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxDocumentSelectorDialog();
    pxDocumentSelectorDialog( pxDocument* root, wxWindow* parent, wxWindowID id = SYMBOL_PXDOCUMENTSELECTORDIALOG_IDNAME, const wxString& caption = SYMBOL_PXDOCUMENTSELECTORDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXDOCUMENTSELECTORDIALOG_POSITION, const wxSize& size = SYMBOL_PXDOCUMENTSELECTORDIALOG_SIZE, long style = SYMBOL_PXDOCUMENTSELECTORDIALOG_STYLE );

    /// Creation
    bool Create( pxDocument* root, wxWindow* parent, wxWindowID id = SYMBOL_PXDOCUMENTSELECTORDIALOG_IDNAME, const wxString& caption = SYMBOL_PXDOCUMENTSELECTORDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXDOCUMENTSELECTORDIALOG_POSITION, const wxSize& size = SYMBOL_PXDOCUMENTSELECTORDIALOG_SIZE, long style = SYMBOL_PXDOCUMENTSELECTORDIALOG_STYLE );

    /// Destructor
    ~pxDocumentSelectorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Returns the selection
    pxDocument* GetSelection() const { return m_selection; }
    
    /// Sets the initial selection
    void SetSelection(pxDocument* doc);
    
    /// Adds a child
    void AddItem(wxTreeItemId& parentId, pxDocument* doc);

    // Use DPI-appropriate size
    wxSize GetImageListSize() const;

    // Get the named image list
    wxNamedImageList& GetNamedImageList() { return m_namedImageList; }

////@begin pxDocumentSelectorDialog event handler declarations

    /// wxEVT_COMMAND_TREE_SEL_CHANGED event handler for wxID_ANY
    void OnAnySelChanged( wxTreeEvent& event );

    /// wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for wxID_ANY
    void OnAnyItemActivated( wxTreeEvent& event );

////@end pxDocumentSelectorDialog event handler declarations

////@begin pxDocumentSelectorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxDocumentSelectorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxDocumentSelectorDialog member variables
    wxTreeCtrl* m_treeCtrl;
////@end pxDocumentSelectorDialog member variables

    pxDocument* m_rootDoc;
    pxDocument* m_selection;
    pxDocumentSelectorTreeData* m_treeData;
    wxNamedImageList m_namedImageList;
};

class pxDocumentSelectorTreeData: public wxTreeItemData
{
public:
    pxDocumentSelectorTreeData(pxDocumentSelectorTreeData** previous, pxDocument* doc);

    pxDocument* GetDocument() const { return m_document; }

    const wxTreeItemId& GetTreeItemId() const { return m_treeItemId; }
    void SetTreeItemId(wxTreeItemId& id) { m_treeItemId = id; }

    pxDocumentSelectorTreeData* GetNext() const { return m_next; }

protected:
    pxDocument*                 m_document;
    wxTreeItemId                m_treeItemId;
    pxDocumentSelectorTreeData* m_next;
};

#endif
    // _PXNODESELECTORDIALOG_H_
