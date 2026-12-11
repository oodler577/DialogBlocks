/////////////////////////////////////////////////////////////////////////////
// Name:        pximage.h
// Purpose:     Image document and view. The image is stored in a file or
//              database as a streamed object and not as just an image.
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMIMAGE_H_
#define _PM_PMIMAGE_H_

#include <wx/image.h>
#include <wx/generic/statusbr.h>

#include "pixie/pxutils.h"
#include "pixie/pxdoctemplate.h"
#include "pixie/pxutils.h"

#include "imageutils/imageblock.h"

/*!
 * pxImageDocument displays an image, and also allows
 * some simple manipulation such as conversion and resizing.
 */

class pxImageViewerWindow;
class pxImageDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxImageDocument)

public:
    /// Constructor. 
    pxImageDocument(const wxString& name = wxEmptyString);

    /// Destructor.
    ~pxImageDocument();

    /// Clone the document.
    virtual pxDocument* Clone(pxProject* project) ;

    /// Helper for Clone.
    void CopyObject(const pxImageDocument& doc);

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return true; }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream);

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);
    
    /// Unload the data from the document, to free up memory.
    virtual bool Unload();

    /// Can we show properties for this view/document?
    virtual bool CanShowProperties() const { return true; }

    /// Do we support tag editing, if tag mode is on project-wide?
    virtual bool SupportsTags() const { return true; }

    int DetermineImageType(const wxString& filename) const;

    bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = FALSE);

    /// Clipboard operations
    bool ClipboardCopy();
    bool ClipboardPaste();

    /// Can we provide preview HTML code? Mostly useful
    /// for image documents.
    /// OBSOLETE
    virtual bool ProvidesPreview() const { return TRUE; }

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pxPasteType GetPastePreference(pxDocument* WXUNUSED(childDoc)) { return pxPASTE_BEFORE; }

    /// Returns true if this document can create a thumbnail bitmap.
    virtual bool CanCreateThumbnail() const { return true; }

    /// Creates a preview bitmap
    // virtual wxBitmap CreateThumbnail(const wxSize& sz);

    /// Creates and saves a thumbnail on request e.g. by a folder.
    /// The document doesn't have to respond to it, but it's helpful
    /// if it does. It should save the thumbnail as well as return it
    /// to the caller.
    virtual bool UpdateThumbnail(pxThumbnailBundle& bundle);

    /// Creates a thumbnail image
    wxImage MakeThumbnail(const wxImage& image, const wxSize& sz);

    /// Create and save a thumbnail image
    bool CreateAndSaveThumbnail(const wxImage& image, pxThumbnailBundle& bundle);

// Accessors
    inline void SetScaleToFit(bool scaleToFit) { m_scaleToFit = scaleToFit; }
    inline bool GetScaleToFit() const { return m_scaleToFit; }

    inline wxBitmap& GetBitmap() { return m_bitmap; }
    inline void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }

    inline wxImageBlock& GetImageBlock() { return m_imageBlock; }
    inline void SetImageBlock(const wxImageBlock& imageBlock) { m_imageBlock = imageBlock; }

    /// Zoom value is percentage proportion, or -1 to indicate
    /// fit to window
    inline long GetZoomLevel() const { return m_zoomLevel; }
    inline void SetZoomLevel(long zoomLevel) { m_zoomLevel = zoomLevel; }

	// The following properties are not used in the basic view class,
	// but are available for use by more advanced derived classes.

    const wxString& GetImageFilename() const { return m_imageFilename; }
    void SetImageFilename(const wxString& filename) { m_imageFilename = filename; }
    
    const wxString& GetAlignment() const { return m_alignment; }
    void SetAlignment(const wxString& alignment) { m_alignment = alignment; }
    
    const wxString& GetLeftPadding() const { return m_leftPadding; }
    void SetLeftPadding(const wxString& padding) { m_leftPadding = padding; }
    
    const wxString& GetRightPadding() const { return m_rightPadding; }
    void SetRightPadding(const wxString& padding) { m_rightPadding = padding; }
    
    const wxString& GetTopPadding() const { return m_topPadding; }
    void SetTopPadding(const wxString& padding) { m_topPadding = padding; }
    
    const wxString& GetBottomPadding() const { return m_bottomPadding; }
    void SetBottomPadding(const wxString& padding) { m_bottomPadding = padding; }
    
    const wxString& GetFinalWidth() const { return m_finalWidth; }
    void SetFinalWidth(const wxString& height) { m_finalWidth = height; }
    
    const wxString& GetFinalHeight() const { return m_finalHeight; }
    void SetFinalHeight(const wxString& height) { m_finalHeight = height; }
    
    const wxString& GetAlternativeText() const { return m_alternativeText; }
    void SetAlternativeText(const wxString& text) { m_alternativeText = text; }
    
    bool GetEnableImage() const { return m_enableImage; }
    void SetEnableImage(bool enable) { m_enableImage = enable; }
    
    bool IsPanelShown() { return m_panelShown; }
    void SetPanelShown(bool shown) { m_panelShown = shown; }

    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_IMAGE_ICON_ID); }

    /// Set default image type
    static void SetDefaultImageType(int imageType) { sm_defaultImageType = imageType; }

    /// Get default image type
    static int GetDefaultImageType() { return sm_defaultImageType; }

// Helpers

    /// Get the preview image filename
    wxString GetPreviewFilename();

    /// Make a preview image, only if it
    /// doesn't exist unless force == TRUE
    bool MakePreview(bool force = FALSE);

    wxString GetImageFilename(const wxString& ext);

protected:

    bool            m_scaleToFit;
    long            m_zoomLevel;
    wxBitmap        m_bitmap;
    wxImageBlock    m_imageBlock;

	// The following properties are not used in the basic view class,
	// but are available for use by more advanced derived classes.

	wxString        m_imageFilename; // to output to HTML, for example
	wxString        m_alignment;
	wxString        m_leftPadding, m_rightPadding, m_topPadding, m_bottomPadding;
	wxString        m_finalWidth, m_finalHeight;
	wxString        m_alternativeText;
    wxString        m_tempFilename;
	bool            m_enableImage;
	bool            m_panelShown;

    static int      sm_defaultImageType;
};

/*
 * Template to determine some behaviour for pxImageDocuments.
 */

class pxImageTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxImageTemplate)

public:
    pxImageTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pxImageTemplate() {};

// Operations

    /// Override to determine whether this object can be pasted from the clipboard.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL note first, then text note.
    /// If it can be pasted, create the new document and read in the data from
    /// the clipboard; otherwise return NULL.
    virtual pxDocument* PasteNewFromClipboard(pxDocument* parent) ;
    virtual bool CanPasteNewFromClipboard(pxDocument* parent) ;

    /// See if ext applies to this kind of document, and if so, create
    /// a new document of the appropriate type.
    virtual pxDocument* CreateDocumentForExtension(const wxString& ext);
};

/*
 * pxImageView represents a series of textual notes.
 */

class pxImageView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxImageView)
public:
   pxImageView();
   ~pxImageView();

// Operations (overridable)

    /// Activate the view
    virtual bool Activate();

    /// Deactivate the view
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
    virtual bool CanImport() const { return TRUE; }

    /// Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

// Implementation

    /// Initialize the content-specific toolbar
    virtual void InitToolBar(pxCONTAINERTOOLBARCLASS* toolBar);

    /// Add a tool
    void AddTool(pxCONTAINERTOOLBARCLASS* toolBar, int tool_id,
                 const wxString& label,
                 const wxBitmap& bitmap,
                 const wxBitmap& disabled_bitmap,
                 wxItemKind kind,
                 const wxString& short_help_string);

    /// Show the properties for this view/document.
    virtual bool ShowProperties(wxWindow* parent) ;

    /// Import the specified file
    virtual bool ImportImage(wxWindow* parent, const wxString& filename) ;

    /// Export an image. This should probably be made virtual and
    /// put in base class.
    virtual bool Export(wxWindow* parent);

    virtual void Copy();
    virtual void Paste();

    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnSaveTo(wxCommandEvent& event);
    void OnFullScreen(wxCommandEvent& event);
    void OnZoom(wxCommandEvent& event);
    void OnScaleToFit(wxCommandEvent& event);

    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
    void OnUpdateScaleToFit(wxUpdateUIEvent& event);
    void OnUpdateSaveTo(wxUpdateUIEvent& event);
    void OnUpdateEditImage(wxUpdateUIEvent& event);
    void OnUpdateFullScreen(wxUpdateUIEvent& event);
    void OnUpdateZoom(wxUpdateUIEvent& event);

    pxImageViewerWindow* GetImageWindow() { return m_imageWindow; }

protected:
    pxImageViewerWindow* m_imageWindow;
DECLARE_EVENT_TABLE()
};

/*
 * pxImageViewerWindow
 * A window for viewing the bitmap
 */

class pxImageViewerWindow: public wxScrolledWindow
{
DECLARE_CLASS(pxImageViewerWindow)
public:
    pxImageViewerWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxHSCROLL|wxVSCROLL);

    void OnChar(wxKeyEvent& event);
    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    //void OnSize(wxSizeEvent& event);
    void OnLeftClick(wxMouseEvent& event);

    void SetView(pxImageView* view) { m_view = view; }
    pxImageView* GetView() const { return m_view; }

    void UpdateScrollbarSizes();

    bool GetPictureRect(wxRect& rect) const ;
    void EraseBackground(const wxRect& exceptRect, wxDC& dc);

    void ClearImageCache();

protected:
    pxImageView*        m_view;
    wxBitmap            m_cachedBitmap;

DECLARE_EVENT_TABLE()
};

/*!
 * A window for containing the pxImageViewerWindow and
 * a control for displaying image details.
 */

class pxImageViewContainerWindow: public pxViewContainerWindow
{
    DECLARE_CLASS(pxImageViewContainerWindow)
public:

    /// Constructor.
    pxImageViewContainerWindow(wxWindow *parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER);

    /// Destructor.
    ~pxImageViewContainerWindow();

// Event handlers

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

// Operations

// Accessors
    wxStatusBarGeneric* GetStatusWindow() { return m_statusWindow; }

DECLARE_EVENT_TABLE()

private:
    wxStatusBarGeneric*         m_statusWindow;
};

/*!
 * A class for holding and copying image-related information.
 */

class pxImageData: public wxObject
{
public:
    /// Default constructor.
    pxImageData();

    /// Copy constructor.
    pxImageData(const pxImageData& data) { Copy(data); }

    /// Assignment operator.
    void operator= (const pxImageData& data) { Copy(data); }

    /// Equality operator.
    bool operator== (const pxImageData& data);

    /// Copy operation.
    void Copy(const pxImageData& data);

    wxString    m_title;
    int         m_type;
    int         m_depth;
    int         m_width;
    int         m_height;
    bool        m_keepAspectRatio;
    bool        m_useFileNameAsTitle;
};

/*!
 * A dialog for showing and editing image properties, including
 * resizing, changing image type, and changing colour depth.
 */

class pxImagePropertiesDialog: public wxDialog
{
    DECLARE_CLASS(pxImagePropertiesDialog)
public:

    /// Constructor.
    pxImagePropertiesDialog(const pxImageData& imageData, wxWindow *parent,
        wxWindowID id, const wxString& title,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE);

    /// Destructor.
    ~pxImagePropertiesDialog();

// Event handlers

    /// Handles width text change.
    void OnChangeWidth(wxCommandEvent& event);

    /// Handles height text change.
    void OnChangeHeight(wxCommandEvent& event);

    /// Handles OK command.
    void OnOK(wxCommandEvent& event);

    /// Handles Help command.
    void OnHelp(wxCommandEvent& event);

    /// Handles file type command.
    void OnSelType(wxCommandEvent& event);

    /// Handles Choose command.
    void OnChooseImage(wxCommandEvent& event);

// Operations

    /// Creates the controls.
    void CreateControls();

    /// Transfer data to the window.
    bool TransferDataToWindow();

    /// Transfer data from the window.
    bool TransferDataFromWindow();

// Accessors

    /// Returns the internal image data, used for initialising
    /// the dialog and returning the (possibly changed) data.
    pxImageData& GetImageData() { return m_imageData; }

    /// String/image type conversion.
    wxString GetImageName(int imageType);

    /// String/image type conversion.
    int GetImageType(const wxString& name);

    /// String/image type conversion.
    void AddImageType(const wxString& name, int imageType);

DECLARE_EVENT_TABLE()

private:
    pxImageData     m_imageData;
    wxArrayString   m_imageTypesStr;
    wxArrayInt      m_imageTypesInt;
};

#define pxID_IMAGE_PROPERTIES_TITLE                850
#define pxID_IMAGE_PROPERTIES_FILENAME             851
#define pxID_IMAGE_PROPERTIES_CHOOSE_FILENAME      852
#define pxID_IMAGE_PROPERTIES_TYPE                 853
#define pxID_IMAGE_PROPERTIES_DEPTH                854
#define pxID_IMAGE_PROPERTIES_WIDTH                855
#define pxID_IMAGE_PROPERTIES_HEIGHT               856
#define pxID_IMAGE_PROPERTIES_ASPECT_RATIO         857

#endif
    // _PM_PMIMAGE_H_

