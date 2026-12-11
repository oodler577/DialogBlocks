/////////////////////////////////////////////////////////////////////////////
// Name:        pmimage.h
// Purpose:     Image document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmimage.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMIMAGE_H_
#define _PM_PMIMAGE_H_

#include "wx/image.h"
#include "wx/generic/statusbr.h"
#include "guide/pmutils.h"
#include "guide/pmdoctemplate.h"
#include "guide/pmutils.h"

/*!
 * pmImageNoteDocument displays an image, and also allows
 * some simple manipulation such as conversion and resizing.
 */

class pmImageViewerWindow;
class pmImageNoteDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmImageNoteDocument)

public:
    /// Constructor. 
    pmImageNoteDocument(const wxString& name = wxEmptyString);

    /// Destructor.
    ~pmImageNoteDocument();

    /// Clone the document.
    virtual pmDocument* Clone() ;

    /// Helper for Clone.
    void CopyObject(const pmImageNoteDocument& doc);

    /// Init the document
    virtual bool CreateNewDocument();

    /// Remove document from disk
    virtual bool RemoveFile();

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    virtual bool EnumerateAttributes(pmVariantArray& attributes);

    /// Recognise an attribute read from the index file.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    /// If you don't recognise the attribute, pass it to the base function.
    virtual bool RecogniseAttribute(const wxVariant& attribute);

    /// Save document to file, if necessary.
    virtual bool Save();

    // Save document to file
    virtual bool DoSave(const wxString& filename);

    /// Load document from file, if necessary.
    virtual bool Load();

    int DetermineImageType(const wxString& filename) const;

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    /// Clipboard operations
    bool ClipboardCopy();
    bool ClipboardPaste();

    /// Can we provide preview HTML code? Mostly useful
    /// for image documents.
    virtual bool ProvidesPreview() const { return TRUE; }

    /// Provide preview HTML code (to be inserted inside
    /// e.g. a table)
    virtual wxString GetPreviewHTML(const wxString& anchor) ;

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pmPasteType GetPastePreference(pmDocument* WXUNUSED(childDoc)) { return pmPASTE_BEFORE; }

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
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_IMAGE_ICON_ID); }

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
 * Template to determine some behaviour for pmImageNoteDocuments.
 */

class pmImageNoteTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(pmImageNoteTemplate)

public:
    pmImageNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pmImageNoteTemplate() {};

// Operations

    /// Override to determine whether this object can be pasted from the clipboard.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL note first, then text note.
    /// If it can be pasted, create the new document and read in the data from
    /// the clipboard; otherwise return NULL.
    virtual pmDocument* PasteNewFromClipboard() ;
    virtual bool CanPasteNewFromClipboard() ;

    /// See if ext applies to this kind of document, and if so, create
    /// a new document of the appropriate type.
    virtual pmDocument* CreateDocumentForExtension(const wxString& ext);
};

/*
 * pmImageNoteView represents a series of textual notes.
 */

class pmImageNoteView: public pmView
{
DECLARE_DYNAMIC_CLASS(pmImageNoteView)
public:
   pmImageNoteView();
   ~pmImageNoteView();

// Operations (overridable)

    /// Activate the view
    virtual bool Activate();

    /// Deactivate the view
    virtual bool Deactivate(bool hideWindows) ;

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pmDocument* doc);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pmDocument* doc);

    /// Create the necessary windows for this view
    virtual bool CreateWindows(pmContainerWindow* container);

    /// Destroy the windows for this view
    virtual bool DestroyWindows(pmContainerWindow* container);

    /// Set the focus to the main content window
    virtual bool SetFocus();

    /// Can this view import files?
    virtual bool CanImport() const { return TRUE; }

    /// Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

    /// Called by e.g. the title edit control when editing is done.
    /// This function changes the title in the document, view, and tree control.
    virtual bool OnChangeTitle(const wxString& title);

// Implementation

    /// Initialize the content-specific toolbar
    virtual void InitToolBar(wxBestToolBar* toolBar);

    /// Show the properties for this view/document.
    virtual bool ShowProperties(wxWindow* parent) ;

    /// Can we show properties for this view/document?
    virtual bool CanShowProperties() const { return TRUE; }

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

    pmImageViewerWindow* GetImageWindow() { return m_imageWindow; }

protected:
    pmImageViewerWindow* m_imageWindow;
DECLARE_EVENT_TABLE()
};

/*
 * pmImageViewerWindow
 * A window for viewing the bitmap
 */

class pmImageViewerWindow: public wxScrolledWindow
{
DECLARE_CLASS(pmImageViewerWindow)
public:
    pmImageViewerWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxHSCROLL|wxVSCROLL);

    void OnChar(wxKeyEvent& event);
    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnLeftClick(wxMouseEvent& event);

    void SetView(pmImageNoteView* view) { m_view = view; }
    pmImageNoteView* GetView() const { return m_view; }

    void UpdateScrollbarSizes();

    bool GetPictureRect(wxRect& rect) const ;
    void EraseBackground(const wxRect& exceptRect, wxDC& dc);

    void ClearImageCache();

protected:
    pmImageNoteView*    m_view;
    wxBitmap            m_cachedBitmap;

DECLARE_EVENT_TABLE()
};

/*!
 * A window for containing the pmImageViewerWindow and
 * a control for displaying image details.
 */

class pmImageViewContainerWindow: public pmViewContainerWindow
{
    DECLARE_CLASS(pmImageViewContainerWindow)
public:

    /// Constructor.
    pmImageViewContainerWindow(wxWindow *parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER);

    /// Destructor.
    ~pmImageViewContainerWindow();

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

class pmImageData: public wxObject
{
public:
    /// Default constructor.
    pmImageData();

    /// Copy constructor.
    pmImageData(const pmImageData& data) { Copy(data); }

    /// Assignment operator.
    void operator= (const pmImageData& data) { Copy(data); }

    /// Equality operator.
    bool operator== (const pmImageData& data);

    /// Copy operation.
    void Copy(const pmImageData& data);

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

class pmImagePropertiesDialog: public wxDialog
{
    DECLARE_CLASS(pmImagePropertiesDialog)
public:

    /// Constructor.
    pmImagePropertiesDialog(const pmImageData& imageData, wxWindow *parent,
        wxWindowID id, const wxString& title,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE);

    /// Destructor.
    ~pmImagePropertiesDialog();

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
    pmImageData& GetImageData() { return m_imageData; }

    /// String/image type conversion.
    wxString GetImageName(int imageType);

    /// String/image type conversion.
    int GetImageType(const wxString& name);

    /// String/image type conversion.
    void AddImageType(const wxString& name, int imageType);

DECLARE_EVENT_TABLE()

private:
    pmImageData     m_imageData;
    wxArrayString   m_imageTypesStr;
    wxArrayInt      m_imageTypesInt;
};

#define pmIMAGE_PROPERTIES_TITLE                850
#define pmIMAGE_PROPERTIES_FILENAME             851
#define pmIMAGE_PROPERTIES_CHOOSE_FILENAME      852
#define pmIMAGE_PROPERTIES_TYPE                 853
#define pmIMAGE_PROPERTIES_DEPTH                854
#define pmIMAGE_PROPERTIES_WIDTH                855
#define pmIMAGE_PROPERTIES_HEIGHT               856
#define pmIMAGE_PROPERTIES_ASPECT_RATIO         857

// Now use improved wxXPMWriter class
#if 0

/*!
 * \brief A class for writing XPM files.
 */

class pmXPMWriter: public wxObject
{
    DECLARE_CLASS(pmXPMWriter)
  public:

    /// Constructor.
    pmXPMWriter();

// Operations

    /// Create a string containing the XPM image given a wxImage.
    bool CreateXPM(wxImage& image, const wxString& xpmName, wxString& xpmStr);

    /// Write an XPM file given a wxImage.
    bool WriteImage(wxImage& image, const wxString& filename);

// Helpers

    /// Count the number of colours.
    int CountColours(wxImage& image);

    /// Find the index for this colour, or -1 if doesn't yet exist.
    int FindColour(unsigned char r, unsigned char g, unsigned char b);

// Accessors

protected:
    int m_colourCount;
    unsigned char m_red[256];
    unsigned char m_green[256];
    unsigned char m_blue[256];
};
#endif

#endif
    // _PM_PMIMAGE_H_

