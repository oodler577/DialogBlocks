/////////////////////////////////////////////////////////////////////////////
// Name:        pximagefile.h
// Purpose:     Image document and view - working with files
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXIMAGEFILE_H_
#define _PX_PXIMAGEFILE_H_

#include <wx/image.h>
#include <wx/generic/statusbr.h>

#include "pixie/pxutils.h"
#include "pixie/pxdoctemplate.h"
#include "pixie/pxutils.h"

/*!
 * pxImageFileDocument displays an image, and also allows
 * some simple manipulation such as conversion and resizing.
 */

class pxImageFileViewerWindow;
class pxImageFileDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxImageFileDocument)

public:
    /// Constructor. 
    pxImageFileDocument(const wxString& name = wxEmptyString);

    /// Destructor.
    ~pxImageFileDocument();

    /// Clone the document.
    virtual pxDocument* Clone(pxProject* project) ;

    /// Helper for Clone.
    void CopyObject(const pxImageFileDocument& doc);

    /// Init the document
    virtual bool CreateNewDocument(int flags, pxDocumentData* data);

    /// Remove document from disk
    virtual bool RemoveFile();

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

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return true; }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream);

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);

    /// Unload the data from the document, to free up memory.
    virtual bool Unload();

    int DetermineImageType(const wxString& filename) const;

    bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = FALSE);

    /// Clipboard operations
    bool ClipboardCopy();
    bool ClipboardPaste();

    /// Can we provide preview HTML code? Mostly useful
    /// for image documents.
    virtual bool ProvidesPreview() const { return TRUE; }

    /// Provide preview HTML code (to be inserted inside
    /// e.g. a table)
    virtual wxString GetPreviewHTML(const wxString& anchor) ;

    /// Can we show properties for this view/document?
    virtual bool CanShowProperties() const { return true; }

    /// Called by e.g. the title edit control when editing is done.
    /// This function changes the title in the document, view, and tree control.
    virtual bool OnChangeTitle(const wxString& title);

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pxPasteType GetPastePreference(pxDocument* WXUNUSED(childDoc)) { return pxPASTE_BEFORE; }

// Accessors
    inline void SetScaleToFit(bool scaleToFit) { m_scaleToFit = scaleToFit; }
    inline bool GetScaleToFit() const { return m_scaleToFit; }

    inline wxBitmap& GetBitmap() { return m_bitmap; }
    inline void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }

    inline wxIcon& GetIcon() { return m_icon; }
    inline void SetIcon(const wxIcon& icon) { m_icon = icon; }

    /// Zoom value is percentage proportion, or -1 to indicate
    /// fit to window
    inline long GetZoomLevel() const { return m_zoomLevel; }
    inline void SetZoomLevel(long zoomLevel) { m_zoomLevel = zoomLevel; }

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

protected:

    bool        m_scaleToFit;
    long        m_zoomLevel;
    wxBitmap    m_bitmap;
    wxIcon      m_icon;

    static int  sm_defaultImageType;
};

/*
 * Template to determine some behaviour for pxImageFileDocuments.
 */

class pxImageFileTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxImageFileTemplate)

public:
    pxImageFileTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pxImageFileTemplate() {};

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
 * pxImageFileView represents a series of textual notes.
 */

class pxImageFileView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxImageFileView)
public:
   pxImageFileView();
   ~pxImageFileView();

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

    /// Edit in an external editor.
    virtual bool EditExternally(wxWindow* parent);

    virtual void Copy();
    virtual void Paste();

    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnSaveTo(wxCommandEvent& event);
    void OnEditImage(wxCommandEvent& event);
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

    pxImageFileViewerWindow* GetImageWindow() { return m_imageWindow; }

protected:
    pxImageFileViewerWindow* m_imageWindow;
DECLARE_EVENT_TABLE()
};

/*
 * pxImageFileViewerWindow
 * A window for viewing the bitmap
 */

class pxImageFileViewerWindow: public wxScrolledWindow
{
DECLARE_CLASS(pxImageFileViewerWindow)
public:
    pxImageFileViewerWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxHSCROLL|wxVSCROLL);

    void OnChar(wxKeyEvent& event);
    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    //void OnSize(wxSizeEvent& event);
    void OnLeftClick(wxMouseEvent& event);

    void SetView(pxImageFileView* view) { m_view = view; }
    pxImageFileView* GetView() const { return m_view; }

    void UpdateScrollbarSizes();

    bool GetPictureRect(wxRect& rect) const ;
    void EraseBackground(const wxRect& exceptRect, wxDC& dc);

    void ClearImageCache();

protected:
    pxImageFileView*    m_view;
    wxBitmap            m_cachedBitmap;

DECLARE_EVENT_TABLE()
};

/*!
 * A window for containing the pxImageFileViewerWindow and
 * a control for displaying image details.
 */

class pxImageFileViewContainerWindow: public pxViewContainerWindow
{
    DECLARE_CLASS(pxImageFileViewContainerWindow)
public:

    /// Constructor.
    pxImageFileViewContainerWindow(wxWindow *parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER);

    /// Destructor.
    ~pxImageFileViewContainerWindow();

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

class pxImageFileData: public wxObject
{
public:
    /// Default constructor.
    pxImageFileData();

    /// Copy constructor.
    pxImageFileData(const pxImageFileData& data) { Copy(data); }

    /// Assignment operator.
    void operator= (const pxImageFileData& data) { Copy(data); }

    /// Equality operator.
    bool operator== (const pxImageFileData& data);

    /// Copy operation.
    void Copy(const pxImageFileData& data);

    wxString    m_title;
    wxString    m_filename;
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

class pxImageFilePropertiesDialog: public wxDialog
{
    DECLARE_CLASS(pxImageFilePropertiesDialog)
public:

    /// Constructor.
    pxImageFilePropertiesDialog(const pxImageFileData& imageData, wxWindow *parent,
        wxWindowID id, const wxString& title,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE);

    /// Destructor.
    ~pxImageFilePropertiesDialog();

// Event handlers

    /// Handles width text change.
    void OnChangeWidth(wxCommandEvent& event);

    /// Handles height text change.
    void OnChangeHeight(wxCommandEvent& event);

    /// Handles filename text change
    void OnChangeFilename(wxCommandEvent& event);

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
    pxImageFileData& GetImageData() { return m_imageData; }

    /// String/image type conversion.
    wxString GetImageName(int imageType);

    /// String/image type conversion.
    int GetImageType(const wxString& name);

    /// String/image type conversion.
    void AddImageType(const wxString& name, int imageType);

DECLARE_EVENT_TABLE()

private:
    pxImageFileData     m_imageData;
    wxArrayString   m_imageTypesStr;
    wxArrayInt      m_imageTypesInt;
};

#define pxID_IMAGE_FILE_PROPERTIES_TITLE                850
#define pxID_IMAGE_FILE_PROPERTIES_FILENAME             851
#define pxID_IMAGE_FILE_PROPERTIES_CHOOSE_FILENAME      852
#define pxID_IMAGE_FILE_PROPERTIES_TYPE                 853
#define pxID_IMAGE_FILE_PROPERTIES_DEPTH                854
#define pxID_IMAGE_FILE_PROPERTIES_WIDTH                855
#define pxID_IMAGE_FILE_PROPERTIES_HEIGHT               856
#define pxID_IMAGE_FILE_PROPERTIES_ASPECT_RATIO         857

#endif
    // _PX_PXIMAGEFILE_H_

