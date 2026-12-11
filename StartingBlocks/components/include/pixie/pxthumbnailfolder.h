/////////////////////////////////////////////////////////////////////////////
// Name:        pxthumbnailfolder.h
// Purpose:     Folder with HTML part and thumbnail browser part.
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-07
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXTHUMBNAILFOLDER_H_
#define _PX_PXTHUMBNAILFOLDER_H_

#include "pixie/pxdoctemplate.h"
#include "pixie/pxfolder.h"

#include "thumbnail/thumbnailctrl.h"
#include "imageutils/imagecache.h"

class WXDLLEXPORT wxHtmlWindow;
class pxThumbnailContainerWindow;

#define pxFOLDER_ALIGNMENT_TOP         0x01
#define pxFOLDER_ALIGNMENT_CENTRE      0x02
// Use the alignment in template
#define pxFOLDER_ALIGNMENT_DEFAULT     0x04

/*!
 * An folder document that shows HTML above and a thumbnail
 * browser below.
 */

class pxThumbnailFolderDocument: public pxFolderDocument
{
DECLARE_DYNAMIC_CLASS(pxThumbnailFolderDocument)

public:

    /// Constructor.
    pxThumbnailFolderDocument(const wxString& name = wxEmptyString);

    /// Destructor.
    ~pxThumbnailFolderDocument();

    /// Clone the document.
    virtual pxDocument* Clone(pxProject* project) ;

    /// Helper for Clone.
    void CopyObject(const pxThumbnailFolderDocument& doc);

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const;

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream);

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    virtual bool EnumerateAttributes(pxVariantArray& attributes);

    /// Recognise an attribute read from the index file.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    /// If you don't recognise the attribute, pass it to the base function.
    virtual bool RecogniseAttribute(const wxVariant& attribute);

    /// Search a document, returning an integer >=0 if the string was found.
    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    /// Generate HTML for this document.
    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    /// Get content from document. This includes title,
    /// directory listing, etc.
    virtual wxString GetContent(bool full) ;

    /// Get title content.
    virtual wxString GetTitleContent() ;

    /// Get content displaying links to children.
    virtual wxString GetChildContent(bool full);

    /// Returns true if this document can create a thumbnail bitmap.
    virtual bool CanCreateThumbnail() const { return false; }

    /// Overridden by the folder document to retrieve a thumbnail,
    /// and called by the child whenever the thumbnail changed.
    virtual void UpdateChildThumbnail(pxDocument* child);

    /// Overridden by the folder document to show thumbnails again, e.g.
    /// if a child was inserted or deleted.
    virtual void RefreshThumbnails(bool updateView = true);

    /// Called by e.g. the title edit control when editing is done.
    /// This function changes the title in the document, view, and tree control.
    virtual bool OnChangeTitle(const wxString& title);

// Accessors

    /// Returns the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_FOLDER_ICON_ID); }

    /// Returns the image cache
    wxImageCache& GetImageCache() { return m_imageCache; }
    const wxImageCache& GetImageCache() const { return m_imageCache; }

    /// Returns the thumbnail size
    const wxSize& GetThumbnailSize() const { return m_thumbnailSize; }

    /// Sets the thumbnail size
    void SetThumbnailSize(const wxSize& size) { m_thumbnailSize = size; }

    /// Whether we're using thumbnails depends on whether the storage
    /// is file-based and whether the template specifies to use thumbnails.
    bool UsingThumbnails() const;

    /// Whether to centre
    void SetVerticalAlignment(int align) { m_verticalAlignment = align; }
    int GetVerticalAlignment() const { return m_verticalAlignment; }

protected:
    wxImageCache    m_imageCache;
    wxSize          m_thumbnailSize;
    int             m_verticalAlignment;
};

/*!
 * Template to determine some behaviour for pxHTMLDocuments.
 */

class pxThumbnailFolderTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxThumbnailFolderTemplate)

public:
    /// Constructor.
    pxThumbnailFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension = wxEmptyString, bool visible = true);

    /// Destructor.
    ~pxThumbnailFolderTemplate() {};

// Settings common to all HTML folder views

    /// Maximum HTML window size
    void SetMaxHtmlSize(const wxSize& sz) { m_maxHtmlSize = sz; }
    wxSize GetMaxHtmlSize() const { return m_maxHtmlSize ; }

    /// Minimum HTML window size
    void SetMinHtmlSize(const wxSize& sz) { m_minHtmlSize = sz; }
    wxSize GetMinHtmlSize() const { return m_minHtmlSize ; }

    /// Minimum border size
    void SetMinHtmlBorderSize(int border) { m_minHtmlBorderSize = border; }
    int GetMinHtmlBorderSize() const { return m_minHtmlBorderSize ; }

    /// Use thumbnails, or not
    bool GetUseThumbnails() const { return m_useThumbnails; }
    void SetUseThumbnails(bool useThumbnails) { m_useThumbnails = useThumbnails; }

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
    wxSize              m_minHtmlSize;
    int                 m_minHtmlBorderSize;
    static long         sm_htmlBorderStyle;
    wxBitmap            m_backgroundBitmap;
    wxColour            m_backgroundColour;
    bool                m_useBackgroundBitmap;
    int                 m_verticalAlignment;
    wxString            m_htmlText;
    wxString            m_cwd;
    bool                m_useThumbnails;
};

/*!
 * pxThumbnailFolderView represents an HTML folder view
 */

class pxThumbnailFolderView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxThumbnailFolderView)
public:
    /// Constructor.
    pxThumbnailFolderView();

    /// Destructor.
    ~pxThumbnailFolderView();

// Operations (overridable)

    /// Activate the view.
    virtual bool Activate();

    /// Deactivate the view.
    virtual bool Deactivate(bool hideWindows) ;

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
    pxThumbnailContainerWindow* GetHtmlContainerWindow() const { return m_htmlContainerWindow; }

    /// Update the display. If full is false, the full update will be done in idle time.
    virtual void UpdateDisplay(bool full = true);

    /// Add a thumbnail for the given id and name
    void AddThumbnail(const wxString& id, const wxString& name);

    /// Remove a thumbnail with the given id
    void RemoveThumbnail(const wxString& id);

    /// Show all thumbnails
    void UpdateThumbnails();

    /// Clear all thumbnails
    void ClearThumbnails();

    /// Find thumbnail for id
    int FindThumbnailItem(const wxString& id) const;

    /// First displays names, then previews in idle time.
    /// This flag records what state it's in.
    void SetDisplayFull(bool displayFull) { m_displayFull = displayFull; }
    bool GetDisplayFull() const { return m_displayFull; }

protected:
    pxThumbnailContainerWindow*  m_htmlContainerWindow;

    // FALSE if has only displayed names and not previews.
    // Display full set of previews in idle time.
    bool                    m_displayFull;
DECLARE_EVENT_TABLE()
};

/*!
 * pxThumbnailContainerWindow paints a texture and holds an embedded
 * HTML window.
 */

class pxThumbnailContainerWindow: public wxWindow
{
DECLARE_CLASS(pxThumbnailContainerWindow)
public:
    pxThumbnailContainerWindow(pxThumbnailFolderView* view, wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    void Init();

    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnIdle(wxIdleEvent& event);
    void OnColourChange(wxSysColourChangedEvent& event);
    void OnThumbnailSelect(wxThumbnailEvent& event);

    void SetHtmlWindow(wxHtmlWindow* window) { m_htmlWindow = window; }
    wxHtmlWindow* GetHtmlWindow() const { return m_htmlWindow; }

    void SetThumbnailCtrl(wxThumbnailCtrl* ctrl) { m_thumbnailCtrl = ctrl; }
    wxThumbnailCtrl* GetThumbnailCtrl() const { return m_thumbnailCtrl; }

    // Refresh the window in case settings changed
    void RefreshWindow();

    pxThumbnailFolderView* GetView() const { return m_view; }

    pxThumbnailFolderTemplate* GetTemplate() ;

    // Gets the bitmap texture to paint
    wxBitmap* GetBitmapTexture();

    // Gets the background colour
    wxColour GetColour();

    // Can we use a bitmap texture?
    bool CanUseBitmapTexture() ;

    void SizeWindows();

protected:
    wxHtmlWindow*           m_htmlWindow;
    wxThumbnailCtrl*        m_thumbnailCtrl;
    pxThumbnailFolderView*  m_view;

DECLARE_EVENT_TABLE()
};

/*!
 * pxCachedImageThumbnailItem class declaration
 */

class pxCachedImageThumbnailItem: public wxImageThumbnailItem
{
    DECLARE_CLASS(pxCachedImageThumbnailItem)
public:
// Constructors

    pxCachedImageThumbnailItem(wxImageCache* cache, const wxString& id, const wxString& name = wxEmptyString):
        wxImageThumbnailItem(name), m_id(id), m_imageCache(cache) {}

// Overrideables

    /// Load the thumbnail
    virtual bool Load(wxThumbnailCtrl* ctrl, bool forceLoad);

// Accessors

    const wxString& GetId() const { return m_id; }
    void SetId(const wxString& id) { m_id = id; }

    wxImageCache* GetImageCache() const { return m_imageCache; }

    wxString        m_id;
    wxImageCache*   m_imageCache;
};

#endif
    // _PX_PXTHUMBNAILFOLDER_H_

