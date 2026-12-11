/////////////////////////////////////////////////////////////////////////////
// Name:        pxhtmlfolder.h
// Purpose:     HTML document and view
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-23
// RCS-ID:      $Id: pxhtmlfolder.h,v 1.5 2007/11/03 13:41:41 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXHTMLFOLDER_H_
#define _PX_PXHTMLFOLDER_H_

#include "pixie/pxdoctemplate.h"
#include "pixie/pxfolder.h"

class WXDLLEXPORT wxHtmlWindow;
class pxHtmlContainerWindow;

#define pxALIGNMENT_TOP         0x01
#define pxALIGNMENT_CENTRE      0x02

/*!
 * An HTML folder document, that shows HTML and can
 * enumerate the immediate children as links
 */

class pxHTMLFolderDocument: public pxFolderDocument
{
DECLARE_DYNAMIC_CLASS(pxHTMLFolderDocument)

public:

    /// Constructor.
    pxHTMLFolderDocument(const wxString& name = wxEmptyString);

    /// Destructor.
    ~pxHTMLFolderDocument();

    /// Clone the document.
    virtual pxDocument* Clone(pxProject* project) ;

    /// Helper for Clone.
    void CopyObject(const pxHTMLFolderDocument& doc);

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return false; }

    /// Search a document, returning an integer >=0 if the string was found.
    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    /// Generate HTML for this document.
    bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = false);

    /// Get content from document. This includes title,
    /// directory listing, etc.
    virtual wxString GetContent(bool full) ;

    /// Get title content.
    virtual wxString GetTitleContent() ;

    /// Get content displaying links to children.
    virtual wxString GetChildContent(bool full) ;

    /// Called by e.g. the title edit control when editing is done.
    /// This function changes the title in the document, view, and tree control.
    virtual bool OnChangeTitle(const wxString& title);

// Accessors

    /// Sets HTML text.
    inline void SetText(const wxString& text) { m_text = text; SetLoaded(true); }

    /// Gets the HTML text.
    inline const wxString& GetText() const { return m_text; }

    /// Sets the current path to set before displaying HTML.
    inline void SetCwd(const wxString& cwd) { m_cwd = cwd; }

    /// Gets the current path to set before displaying HTML.
    inline const wxString& GetCwd() const { return m_cwd; }

    /// Returns the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_FOLDER_ICON_ID); }

protected:
    wxString    m_text;         // Text stored temporarily, not if not being viewed
    wxString    m_cwd;
};

/*!
 * Template to determine some behaviour for pxHTMLDocuments.
 */

class pxHTMLFolderTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxHTMLFolderTemplate)

public:
    /// Constructor.
    pxHTMLFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible);

    /// Destructor.
    ~pxHTMLFolderTemplate() {};

// Settings common to all HTML folder views

    /// Maximum HTML window size
    void SetMaxHtmlSize(const wxSize& sz) { m_maxHtmlSize = sz; }
    wxSize GetMaxHtmlSize() const { return m_maxHtmlSize ; }

    /// Minimum border size
    void SetMinHtmlBorderSize(int border) { m_minHtmlBorderSize = border; }
    int GetMinHtmlBorderSize() const { return m_minHtmlBorderSize ; }

    /// HTML border style
    static void SetHtmlBorderStyle(long borderStyle) { sm_htmlBorderStyle = borderStyle; }
    static long GetHtmlBorderStyle() { return sm_htmlBorderStyle ; }

    /// Whether to centre
    void SetVerticalAlignment(int align) { m_verticalAlignment = align; }
    int GetVerticalAlignment() const { return m_verticalAlignment; }

    /// Background bitmap surrounding HTML window
    void SetBackgroundBitmap(const wxBitmap& bitmap) { m_backgroundBitmap = bitmap; }
    wxBitmap& GetBackgroundBitmap() { return m_backgroundBitmap; }

    /// Background colour surrounding HTML window
    void SetBackgroundColour(const wxColour& colour) { m_backgroundColour = colour; }
    const wxColour& GetBackgroundColour() const { return m_backgroundColour; }

    /// Use tiled bitmap?
    void SetUseBackgroundBitmap(bool useBitmap) { m_useBackgroundBitmap = useBitmap; }
    bool GetUseBackgroundBitmap() const { return m_useBackgroundBitmap; }

    /// Description HTML (optional) to be placed instead
    /// of the document name. $DOCNAME$ will be replaced by
    /// the document name. $CHILDREN$ will be replaced by HTML representing
    /// the child links.
    void SetHTMLText(const wxString& htmlText) { m_htmlText = htmlText; }
    const wxString& GetHTMLText() const { return m_htmlText; }

    /// Sets the current path to set before displaying HTML.
    inline void SetCwd(const wxString& cwd) { m_cwd = cwd; }

    /// Gets the current path to set before displaying HTML.
    inline const wxString& GetCwd() const { return m_cwd; }

protected:

    wxSize              m_maxHtmlSize;
    int                 m_minHtmlBorderSize;
    static long         sm_htmlBorderStyle;
    wxBitmap            m_backgroundBitmap;
    wxColour            m_backgroundColour;
    bool                m_useBackgroundBitmap;
    int                 m_verticalAlignment;
    wxString            m_htmlText;
    wxString            m_cwd;
};

/*!
 * pxHTMLFolderView represents an HTML folder view
 */

class pxHTMLFolderView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxHTMLFolderView)
public:
    /// Constructor.
    pxHTMLFolderView();

    /// Destructor.
    ~pxHTMLFolderView();

// Operations (overridable)

    /// Activate the view.
    virtual bool Activate();

    /// Deactivate the view.
    virtual bool Deactivate(int flags) ;

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pxDocument* doc);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pxDocument* doc);

    /// Create the necessary windows for this view
    virtual bool CreateWindows(pxContainerWindow* container);

    /// Destroy the windows for this view
    virtual bool DestroyWindows(pxContainerWindow* container);

    /// Set the focus to the main content window
    virtual bool SetFocus();

    /// Finish any editing so that it's safe to change the underlying data
    virtual bool FinishEditing() { return true; }

    /// Can this view import files?
    virtual bool CanImport() const { return false; }

    //// Called when the view's appearance has been changed and needs refreshing
    virtual void RefreshAppearance() ;
    
// Implementation

    /// Find the text control that has the focus,
    /// or the main text control if none.
    wxWindow* GetFocusTextCtrl() const;

    /// Returns the HTML container window.
    pxHtmlContainerWindow* GetHtmlContainerWindow() { return m_htmlContainerWindow; }

    /// Update the display
    virtual void UpdateDisplay(bool full);

    /// First displays names, then previews in idle time.
    /// This flag records what state it's in.
    void SetDisplayFull(bool displayFull) { m_displayFull = displayFull; }
    bool GetDisplayFull() const { return m_displayFull; }

protected:
    pxHtmlContainerWindow*  m_htmlContainerWindow;

    // false if has only displayed names and not previews.
    // Display full set of previews in idle time.
    bool                    m_displayFull;
DECLARE_EVENT_TABLE()
};

/*!
 * pxHtmlContainerWindow paints a texture and holds an embedded
 * HTML window.
 */

class pxHtmlContainerWindow: public wxWindow
{
DECLARE_CLASS(pxHtmlContainerWindow)
public:
    pxHtmlContainerWindow(pxHTMLFolderView* view, wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCLIP_CHILDREN);

    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnIdle(wxIdleEvent& event);
    void OnColourChange(wxSysColourChangedEvent& event);

    void SetHtmlWindow(wxHtmlWindow* window) { m_htmlWindow = window; }
    wxHtmlWindow* GetHtmlWindow() const { return m_htmlWindow; }

    // Refresh the window in case settings changed
    void RefreshWindow();

    pxHTMLFolderView* GetView() const { return m_view; }

    pxHTMLFolderTemplate* GetTemplate() ;

    // Gets the bitmap texture to paint
    wxBitmap* GetBitmapTexture();

    // Gets the background colour
    wxColour GetColour();

    // Can we use a bitmap texture?
    bool CanUseBitmapTexture() ;

protected:
    wxHtmlWindow*       m_htmlWindow;
    pxHTMLFolderView*   m_view;

DECLARE_EVENT_TABLE()
};


#endif
    // _PX_PXHTMLFOLDER_H_

