/////////////////////////////////////////////////////////////////////////////
// Name:        desktopctrl.h
// Purpose:     A generic desktop control class based on wxPinboardCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _DESKTOPCTRL_H_
#define _DESKTOPCTRL_H_

// #include "wx/html/htmlwin.h"

#include "uiutils/dropshadow.h"

#include "pinboard/pinboardctrl.h"
#include "pinboard/pinboardimage.h"
#include "pinboard/pinboardrichtext.h"

#include "uiutils/externalcontrollerbook.h"
#include "uiutils/htmlwindowenh.h"
#include "uiutils/editorcontainer.h"

#include "desktop/toolsdb.h"

class wxButtonPinboardShape;
class wxClockShape;
class wxDesktopBook;
class wxBitmapButtonMinimal;

//#define wxID_PINBOARD_NEW_IMAGE             13101
//#define wxID_PINBOARD_NEW_SLIDESHOW         13102

#define wxID_PINBOARD_SHAPE_COLOUR          13107
#define wxID_PINBOARD_SHAPE_FONT            13108
#define wxID_PINBOARD_ALIGN_LEFT            13111
#define wxID_PINBOARD_ALIGN_TOP             13112
#define wxID_PINBOARD_ALIGN_RIGHT           13113
#define wxID_PINBOARD_ALIGN_BOTTOM          13114
#define wxID_PINBOARD_ALIGN_NONE            13115


#define wxID_DESKTOP_ADD_TEXT_NOTE          15700
#define wxID_DESKTOP_ADD_IMAGE_NOTE         15701
#define wxID_DESKTOP_ADD_SHORTCUT           15702
#define wxID_DESKTOP_ADD_SLIDESHOW          15703
#define wxID_DESKTOP_ADD_TOOL               15704
#define wxID_DESKTOP_LAUNCH_TOOL            15705
#define wxID_DESKTOP_PROPERTIES             15706

#define wxDESKTOP_ART_LAUNCH_BUTTON         wxT("wxDESKTOP_ART_LAUNCH_BUTTON")
#define wxDESKTOP_ART_CLOSE_BUTTON          wxT("wxDESKTOP_ART_CLOSE_BUTTON")

/*!
 * Specialised version of the pinboard window.
 */

class wxDesktopCtrl: public wxPinboardCtrl
{
    DECLARE_CLASS(wxDesktopCtrl)
    DECLARE_EVENT_TABLE()
 public:

    wxDesktopCtrl() { Init(); }
    wxDesktopCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wxDesktopCtrl();

// Operations

    /// Create window
    bool Create(wxWindow *parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Initialise
    void Init();

    /// Set/get minimum desktop size
    virtual wxSize GetMinDesktopSize() = 0;
    virtual wxSize GetDefaultMinDesktopSize() = 0;
    virtual void SetMinDesktopSize(const wxSize& sz) = 0;

    /// Do any actions after positioning
    virtual void PostPositionEditor(wxWindow* WXUNUSED(page)) {}

    /// Set the scrollbars
    virtual void SetDesktopScrollbars();

    /// Reset everything to factory defaults
    virtual void ResetDesktop();

    /// Install file drop target
    virtual void InstallFileDropTarget();

    /// Respond to file drop
    virtual bool OnDropFiles(wxCoord x, wxCoord y, const wxArrayString& filenames);

    /// Called when showing a page in the floating editor, to give a chance to
    /// ensure the desktop/editor will be visible
    virtual void OnShowEditor(int WXUNUSED(oldSel), int WXUNUSED(sel)) {}

    /// Get the tools/icons data for the desktop
    virtual wxToolsDB* GetToolsDB() = 0;

    /// Get the image browser settings that may be used in the control
    virtual wxImageBrowserSettings* GetImageBrowserSettings() = 0;

    /// Get art
    virtual wxImage GetArtImage(const wxString& artId) = 0;

    /// Create a context menu for a given object
    virtual wxMenu* CreateContextMenu(wxPinboardShape* shape) = 0;

    /// Load drop shadow bitmaps
    virtual void LoadDropShadow() = 0;

    /// Do layout
    virtual bool DoDesktopLayout(bool fromOnSize = false);

    /// Create the launch button
    virtual void CreateLaunchButton();

    /// Update the rich text controls for a new editor starting, or old one finishing
    virtual void UpdateRichTextControls(bool starting, bool showNow = true);

    // Get the rich text control that's a child of the desktop, if any.
    wxRichTextCtrlEx* GetActiveRichTextCtrl();

    // Get the rich text container window that's nearest to the active rich text control
    wxRichTextEditorContainerWindow* GetActiveRichTextContainer(wxRichTextCtrlEx* richTextCtrl = NULL);

    /// Applies the style sheet and current scaling to the current rich text control, if any.
    /// If oldInc is not zero, also scale the buffer.
    bool ApplyStyleSheetToCurrentRichTextCtrl(wxRichTextStyleSheet* styleSheet, int fontInc = 0);

    /// Applies font properties to the current rich text control, if any
    bool ApplyFontToCurrentRichTextCtrl(const wxPinboardVisualProperties& visualProperties);

    /// Create the clock
    virtual void CreateClock(bool create);

    /// Find the clock, if any
    virtual wxClockShape* FindClock();

    /// Accessors

    void SetEdgeMargin(int edgeMargin) { m_edgeMargin = edgeMargin; }
    int GetEdgeMargin() const { return m_edgeMargin; }

    void SetSeparationX(int sep) { m_separationX = sep; }
    int GetSeparationX() const { return m_separationX; }

    void SetSeparationY(int sep) { m_separationY = sep; }
    int GetSeparationY() const { return m_separationY; }

    void GridSpacingX(int spacing) { m_gridSpacingX = spacing; }
    int GetGridSpacingX() const { return m_gridSpacingX; }

    void GridSpacingY(int spacing) { m_gridSpacingY = spacing; }
    int GetGridSpacingY() const { return m_gridSpacingY; }

    // Get/set editor resize flag
    bool GetNeedEditorResize() const { return m_needEditorResize; }
    void SetNeedEditorResize(bool needResize) { m_needEditorResize = needResize; }

    // Pseudo-clipboard
    wxPinboardClipboard& GetClipboard() { return m_clipboard; }
    const wxPinboardClipboard& GetClipboard() const { return m_clipboard; }

    // The launch button
    wxButtonPinboardShape* GetLaunchButton() const { return m_launchButton; }
    void SetLaunchButton(wxButtonPinboardShape* button) { m_launchButton = button; }

    // Drop shadow renderer for the editors
    wxDropShadowRenderer& GetDropShadow() { return m_dropShadow; }

    // The book of editor windows
    wxDesktopBook* GetEditorBook() const { return m_editorBook; }

    // Alignment
    void OnAlign(wxCommandEvent& event);
    void OnUpdateAlign(wxUpdateUIEvent& event);

    void OnShapeFont(wxCommandEvent& event);
    void OnUpdateShapeFont(wxUpdateUIEvent& event);

    void OnToggleCaption(wxCommandEvent& event);
    void OnUpdateToggleCaption(wxUpdateUIEvent& event);
    void OnShapeBackgroundColour(wxCommandEvent& event);
    void OnUpdateShapeBackgroundColour(wxUpdateUIEvent& event);

    // Tool launched
    void OnLaunch(wxCommandEvent& event);

    void OnAddTextNote(wxCommandEvent& event);
    void OnAddImageNote(wxCommandEvent& event);
    void OnAddShortcut(wxCommandEvent& event);
    void OnAddTool(wxCommandEvent& event);
    void OnAddSlideshow(wxCommandEvent& event);

    void OnChar(wxKeyEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnPageChanged(wxNotebookEvent& event);
    void OnMouse(wxMouseEvent& event);
    // Delete
    void OnDelete(wxCommandEvent& event);
    // Idle time processing
    void OnIdle(wxIdleEvent& event);

    /// Add shortcut
    virtual void AddShortcut(const wxString& fullPath);

    virtual void DoEndDragShapes(wxList& draggedShapes, const wxPoint& pos);

    // Called when a command has been executed via Do or Undo
    virtual void OnDoOrUndo(bool isDo, wxPinboardCommandState* state);

    // Find the overall rect taken up by the shapes in this orientation
    wxRect FindOccupiedSpace(wxPinboardShapeAlignment alignment, const wxRect& rect, bool setPositions);

    // Deletion implementation
    void DeleteActiveShapes();

    // Find the next or previous alignment area
    wxPinboardShapeAlignment GetNextAlignment(wxPinboardShapeAlignment alignment, bool forward);

    // Find the shape prior or after this one
    wxPinboardShape* FindNextOrPreviousShape(wxPinboardShape* shape, bool nextShape);

    // Navigate forward or backward
    bool Navigate(bool forward);

    // Copy
    void DoCopy();
    bool CanCopy();

    // Copy text to clipboard
    bool CopyTextToClipboard(const wxString& text);

    // Cut
    void DoCut();
    bool CanCut();

    // Paste
    void DoPaste();
    bool CanPaste();

    // Undo
    void DoUndo();
    bool CanUndo();

    // Redo
    void DoRedo();
    bool CanRedo();

    // Create a new image shape from an image
    bool CreateImageNote(const wxImage& image, const wxPoint& pos);

    /// Apply data settings to a new shape
    bool ApplySettings(const wxPinboardData& data, wxPinboardShape* shape);

    // Show the given editor book page
    void ShowEditor(int sel);
    void ShowEditor(wxWindow* win);

    // Hide the editor notebook
    void HideEditorBook();

    // Delete the editor notebook
    void DeleteEditorBook();

    // Create the editor notebook
    void CreateEditorBook();

    // Return a suitable size for the book page - override if necessary
    virtual wxRect GetBookPageRect(wxWindow* page, const wxRect& maxRect);

    // Size and position the editor notebook
    void PositionEditor();

    /// Draw the shapes - and also a drop shadow if necessary
    virtual void DrawShapes(wxDC& dc, wxRegion* updateRegion = NULL);

protected:

    // The space between the edge of the window and icons
    int    m_edgeMargin;

    // The horizontal space between icons
    int    m_separationX;

    // The vertical space between icons
    int    m_separationY;

    // The grid spacing
    int     m_gridSpacingX;
    int     m_gridSpacingY;

    // Need delayed editor resize
    bool    m_needEditorResize;

    // The launch button
    wxButtonPinboardShape*  m_launchButton;

    // Pseudo-clipboard
    wxPinboardClipboard m_clipboard;

    // Drop shadow renderer for the editors
    wxDropShadowRenderer m_dropShadow;

    //  The book of editor windows
    wxDesktopBook *m_editorBook;
};

/*!
 * A button shape, with no caption
 */

class wxButtonPinboardShape: public wxImagePinboardShape
{
DECLARE_DYNAMIC_CLASS(wxButtonPinboardShape)
DECLARE_EVENT_TABLE()
 public:

    wxButtonPinboardShape();
    wxButtonPinboardShape(const wxButtonPinboardShape& shape) { Init(); Copy(shape); }
    ~wxButtonPinboardShape();

// Operations

    void Init();

    virtual wxPinboardShape* Clone() { return new wxButtonPinboardShape(*this); }

    // Copy the shape
    void Copy(const wxButtonPinboardShape& shape);

    // Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxButtonPinboardShape&) shape); }

    // Draw the object.
    virtual void Draw(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL);

    // Start editing in place
    virtual bool StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data);

    // Finish editing in place
    virtual bool FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    // Finish editing caption
    virtual bool FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    // Called when the object is resized.
    virtual void OnSize(const wxSize& sz, bool duringSize);

    // Recreate bitmap cache
    virtual bool RecreateBitmapCache(bool highQuality = true);

    // Write data
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    // Read data at attribute at a time
    virtual bool RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    // Perform initial layout tasks when first displayed
    virtual void InitialLayout(wxPinboardCtrl* ctrl);

    // Shows context menu and returns true, or returns false if doesn't show a context menu
    virtual bool ShowContextMenu(wxContextMenuEvent& event, const wxPoint& pos, wxPinboardCtrl* ctrl);

    // Show/edit properties
    virtual bool EditProperties(wxPinboardCtrl* ctrl, wxWindow* parent);

    // Can we edit properties?
    virtual bool CanEditProperties() { return false; }

    // Can we move this shape?
    virtual bool CanMove() { return false; }

    // Can we resize this shape?
    virtual bool CanResize() { return false; }

    // Get the tooltip
    virtual wxString GetToolTip() const;

// Event handlers

// Accessors

    const wxSize& GetMaxIconSize() const { return m_maxIconSize; }
    void SetMaxIconSize(const wxSize& size) { m_maxIconSize = size; }

    const wxSize& GetContentSize() const { return m_contentSize; }
    void SetContentSize(const wxSize& size) { m_contentSize = size; }

    void SetContextMenu(wxMenu* menu) { m_contextMenu = menu; }
    wxMenu* GetContextMenu() { return m_contextMenu; }

protected:

    wxSize  m_maxIconSize;
    wxSize  m_contentSize;

    wxMenu* m_contextMenu;
};

/*!
 * An icon shape
 */

class wxIconPinboardShape: public wxImagePinboardShape
{
DECLARE_DYNAMIC_CLASS(wxIconPinboardShape)
DECLARE_EVENT_TABLE()
 public:

    wxIconPinboardShape();
    wxIconPinboardShape(const wxIconPinboardShape& shape) { Init(); Copy(shape); }
    ~wxIconPinboardShape();

// Operations

    void Init();

    virtual wxPinboardShape* Clone() { return new wxIconPinboardShape(*this); }

    // Copy the shape
    void Copy(const wxIconPinboardShape& shape);

    // Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxIconPinboardShape&) shape); }

    // Draw the object.
    virtual void Draw(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL);

    // Start editing in place
    virtual bool StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data);

    // Finish editing in place
    virtual bool FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    // Finish editing caption
    virtual bool FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    // Called when the object is resized.
    virtual void OnSize(const wxSize& sz, bool duringSize);

    // Recreate bitmap cache
    virtual bool RecreateBitmapCache(bool highQuality = true);

    // Write data
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    // Read data at attribute at a time
    virtual bool RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    // Allocate the tool id
    virtual void PostRead();

    // Load the tool tool image
    virtual bool LoadToolImage(wxToolsDB& tools);

    // Load an appropriate document image
    //virtual bool LoadDocumentImage(wxImage& image);

    // Perform initial layout tasks when first displayed
    virtual void InitialLayout(wxPinboardCtrl* ctrl);

    // Shows context menu and returns true, or returns false if doesn't show a context menu
    // virtual bool ShowContextMenu(wxContextMenuEvent& event, const wxPoint& pos, wxPinboardCtrl* ctrl);

    // Show/edit properties
    virtual bool EditProperties(wxPinboardCtrl* ctrl, wxWindow* parent);

    // Can we edit properties?
    virtual bool CanEditProperties() { return true; }

    // Can we move this shape?
    virtual bool CanMove() { return true; }

    // Can we resize this shape?
    virtual bool CanResize() { return false; }

    // Get the tooltip
    virtual wxString GetToolTip() const;

    /// Called after properties have been been changed
    virtual void OnPropertiesChanged(wxPinboardCtrl* ctrl);

    // Create context menu
    virtual wxMenu* CreateContextMenu(wxPinboardCtrl* ctrl);

// Event handlers

    // Tool activated
    virtual bool OnActivateTool(wxPinboardCtrl* ctrl);

// Accessors

    const wxSize& GetMaxIconSize() const { return m_maxIconSize; }
    void SetMaxIconSize(const wxSize& size) { m_maxIconSize = size; }

    const wxSize& GetContentSize() const { return m_contentSize; }
    void SetContentSize(const wxSize& size) { m_contentSize = size; }

    const wxTool& GetToolInfo() const { return m_tool; }
    wxTool& GetToolInfo() { return m_tool; }
    void SetToolInfo(const wxTool& tool) { m_tool = tool; }

protected:

    wxSize  m_maxIconSize;
    wxSize  m_contentSize;

    wxTool  m_tool;
};

// ----------------------------------------------------------------------------
// wxDesktopBook
// ----------------------------------------------------------------------------

class wxDesktopBookButtonContainer;
class wxBitmapButtonMinimal;

class wxDesktopBook: public wxExternalControllerBook
{
public:
    // construction
    // ------------

    wxDesktopBook()
    {
        Init();
    }

    wxDesktopBook(wxWindow *parent,
                   wxWindowID winid,
                   const wxPoint& pos = wxDefaultPosition,
                   const wxSize& size = wxDefaultSize,
                   long style = 0,
                   const wxString& name = wxEmptyString)
    {
        Init();

        (void) Create(parent, winid, pos, size, style, name);
    }

    // quasi ctor
    bool Create(wxWindow *parent,
                wxWindowID winid,
                const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize,
                long style = 0,
                const wxString& name = wxEmptyString);

    // dtor
    virtual ~wxDesktopBook();


    // accessors
    // ---------

    // set/get show close button
    bool GetUseCloseButton() const { return m_useCloseButton; }
    void SetUseCloseButton(bool show);

    // set/get the container
    wxDesktopBookButtonContainer* GetContainer() const { return m_closeButtonContainer; }
    void SetContainer(wxDesktopBookButtonContainer* container) { m_closeButtonContainer = container; }

    // operations
    // ----------

    // create close button
    virtual void CreateCloseButton();

    // set the size, position and visibility of the close window container
    virtual void UpdateCloseButton();

    // Size event
    void OnSize(wxSizeEvent& event);

    // Move event
    void OnMove(wxMoveEvent& event);

    // Button event
    void OnButton(wxCommandEvent& event);

protected:
private:
    // common part of all ctors
    void Init();

    // use close button
    bool m_useCloseButton;

    DECLARE_ABSTRACT_CLASS(wxDesktopBook)
    DECLARE_NO_COPY_CLASS(wxDesktopBook)
    DECLARE_EVENT_TABLE()

    wxDesktopBookButtonContainer* m_closeButtonContainer;
    wxBitmapButtonMinimal* m_closeButton;
};

/*!
 * A shape for showing images and slideshows
 */

class wxImageDesktopShape: public wxImagePinboardShape
{
DECLARE_DYNAMIC_CLASS(wxImageDesktopShape)
 public:

    wxImageDesktopShape() {}
    wxImageDesktopShape(const wxImageDesktopShape& shape) { Init(); Copy(shape); }
    ~wxImageDesktopShape() {}

// Operations

    // Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxImageDesktopShape&) shape); }

    void Init() {}

    virtual wxPinboardShape* Clone() { return new wxImageDesktopShape(*this); }

    /// Creates a context menu
    virtual wxMenu* CreateContextMenu(wxPinboardCtrl* ctrl);

// Accessors

protected:
};

/*!
 * A shape for editing rich text
 */

class wxRichTextDesktopShape: public wxRichTextPinboardShape
{
DECLARE_DYNAMIC_CLASS(wxRichTextDesktopShape)
 public:

    wxRichTextDesktopShape() {}
    wxRichTextDesktopShape(const wxRichTextDesktopShape& shape) { Init(); Copy(shape); }
    ~wxRichTextDesktopShape() {}

// Operations

    void Init() {}

    virtual wxPinboardShape* Clone() { return new wxRichTextDesktopShape(*this); }

    // Copy the shape
    void Copy(const wxRichTextDesktopShape& shape) { wxRichTextPinboardShape::Copy(shape); }

    // Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxRichTextDesktopShape&) shape); }

    // Start editing in place
    virtual bool StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data);

    // Finish editing in place
    virtual bool FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    // Must derive from this to create a suitable container window
    virtual wxRichTextEditorContainerWindow* CreateContainerWindow(wxWindow* parent, wxRichTextEditorContainerWindow* originalWindow) const;

// Accessors

protected:
};

/*!
 * A start menu button
 */

class wxStartButtonPinboardShape: public wxButtonPinboardShape
{
DECLARE_DYNAMIC_CLASS(wxStartButtonPinboardShape)
DECLARE_EVENT_TABLE()
 public:

    wxStartButtonPinboardShape();
    wxStartButtonPinboardShape(const wxStartButtonPinboardShape& shape) { Init(); Copy(shape); }
    ~wxStartButtonPinboardShape();

// Operations

    virtual wxPinboardShape* Clone() { return new wxStartButtonPinboardShape(*this); }

    // Shows context menu and returns true, or returns false if doesn't show a context menu
    virtual bool ShowContextMenu(wxContextMenuEvent& event, const wxPoint& pos, wxPinboardCtrl* ctrl);

// Event handlers

    // Show the menu
    bool ShowMenu(wxPinboardCtrl* ctrl);

    // Tool activated (double-click or return)
    virtual bool OnActivateTool(wxPinboardCtrl* ctrl);

    // Tool left-clicked
    virtual bool OnLeftClickTool(wxPinboardCtrl* ctrl);


protected:
};

class wxToolBarCustomisationManager;
class wxImageCache;

/*
 * The window containing the wxDesktopCtrl
 */

class wxRichTextDesktopWindow: public wxRichTextEditorContainerWindow
{
 public:

    wxRichTextDesktopWindow(wxToolsDB& toolsDB, const wxString& toolbarName, wxImageCache* imageCache, wxToolBarCustomisationManager& customisationManager, wxWindow *parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wxRichTextDesktopWindow();

//// Event handlers
    
//// Accessors

    wxDesktopCtrl* GetDesktopCtrl() const { return m_desktopCtrl; }
    wxToolBarCustomisationManager* GetCustomisationManager() const { return m_customisationManager; }
    //wxImageCache* GetImageCache() const { return m_imageCache; }

//// Operations

    /// Recreate the toolbars with the current settings
    virtual void RefreshToolbars();

    /// Show or hide the toolbar
    virtual void UpdateVisibility();

/// Container implementation

    // Override command redirection in the editor container window, otherwise
    // it eats all our normal commands e.g. redo, undo
    void OnRedirectCommandToDocument(wxCommandEvent& event);
    void OnUpdateRedirectCommandToDocument(wxUpdateUIEvent& event);

    void OnCopy(wxCommandEvent& event);
    void OnCut(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);

    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);

    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);

    void OnUpdateUndo(wxUpdateUIEvent& event);
    void OnUpdateRedo(wxUpdateUIEvent& event);

    DECLARE_CLASS(wxRichTextDesktopWindow)
    DECLARE_EVENT_TABLE()

protected:
    wxDesktopCtrl*                  m_desktopCtrl;
    wxToolBarCustomisationManager*  m_customisationManager;
    //wxImageCache*                   m_imageCache;
};

/*
 * The rich text container window that contains the transient rich text editor
 */

class wxDesktopRichTextEditorContainerWindow: public wxScalingPinboardRichTextContainerWindow
{
 public:

    wxDesktopRichTextEditorContainerWindow(wxRichTextDesktopWindow* desktopWindow, wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wxDesktopRichTextEditorContainerWindow();

//// Event handlers
    
    /// Respond to changes in the style sheet, for example addition of automatic styles
    void OnChangeStyleSheet(wxRichTextEvent& event);

//// Accessors

    /// Override to get the style sheet to edit
    virtual wxRichTextStyleSheet* GetStyleSheetToEdit() const;

    wxRichTextDesktopWindow* GetDesktopWindow() const { return m_desktopWindow; }

    /// Override to get the scaled style sheet
    virtual wxRichTextStyleSheet* GetScaledStyleSheet() const;

//// Operations

    /// Override to mark the data as modified
    virtual void SetModified(bool modified);

/// Container implementation

    DECLARE_CLASS(wxDesktopRichTextEditorContainerWindow)
    DECLARE_EVENT_TABLE()

protected:
    wxRichTextDesktopWindow* m_desktopWindow;
};

#endif
    // _DESKTOPCTRL_H_

