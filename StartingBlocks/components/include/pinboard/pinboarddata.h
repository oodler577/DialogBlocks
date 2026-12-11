/////////////////////////////////////////////////////////////////////////////
// Name:        pinboarddata.h
// Purpose:     Pinboard data classes
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboarddata.h,v 1.4 2007/09/15 15:21:49 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _PINBOARDDATA_H_
#define _PINBOARDDATA_H_

#include "wx/docview.h"
#include "wx/cmdproc.h"
#include "wx/image.h"
#include "wx/variant.h"
#include "wx/treectrl.h"
#include "wx/dataobj.h"
#include "wx/richtext/richtextstyles.h"

#include "imageutils/imageblock.h"
#include "pinboard/pinboardshapes.h"

#define wxPINBOARD_VERSION_NUMBER 1.0

// Various dimensions

#define wxPINBOARD_SHAPE_WIDTH   200
#define wxPINBOARD_SHAPE_HEIGHT  200
#define wxPINBOARD_TOP_MARGIN   60
#define wxPINBOARD_LEFT_MARGIN  10
#define wxPINBOARD_INTERCARD_SPACING_Y 10
#define wxPINBOARD_INTERCARD_SPACING_X 10
#define wxPINBOARD_NUMBER_MARGIN 30
#define wxPINBOARD_NUMBER_HEIGHT 20
#define wxPINBOARD_NUMBER_WIDTH 20
#define wxPINBOARD_COLUMN_NUMBER_LABEL_SPACING 4
#define wxPINBOARD_SHAPE_TITLE_HEIGHT 5

#define wxPINBOARD_SHAPE_BORDER_WIDTH 1

// Defaults
#define wxPINBOARD_DEFAULT_BACKGROUND_BITMAP       wxT("blue_paint.jpg")
// #define wxPINBOARD_DEFAULT_BACKGROUND_COLOUR       wxColour(90, 144, 218)
#define wxPINBOARD_DEFAULT_BACKGROUND_COLOUR       wxColour(90, 148, 222)
#define wxPINBOARD_DEFAULT_BACKGROUND_COLOUR_DARK  wxColour(64, 64, 64)
#define wxPINBOARD_DEFAULT_BACKGROUND_STYLE        wxT("Bitmap")

#define wxPINBOARD_SHAPE_DEFAULT_BACKGROUND_BITMAP            wxT("170x104.jpg")
#define wxPINBOARD_SHAPE_DEFAULT_BACKGROUND_COLOUR            wxColour(253, 255, 101)
#define wxPINBOARD_SHAPE_DEFAULT_BACKGROUND_STYLE             wxT("Colour")
#define wxPINBOARD_SHAPE_DEFAULT_LABEL_COLOUR                 wxColour(0, 0, 0)
#ifdef __WXMAC__
#define wxPINBOARD_SHAPE_DEFAULT_LABEL_FONT                   wxFont(11, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL)
#else
#define wxPINBOARD_SHAPE_DEFAULT_LABEL_FONT                   wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL)
#endif

#define wxPINBOARD_FOCUS_OUTLINE_COLOUR             wxColour(0, 0, 255)

// On Mac, point size is changed to 9 if less than 9 when reading in, anyway.
// Limit is 8 on wxGTK.
#ifdef __WXMAC__
#define wxPINBOARD_SHAPE_DEFAULT_CAPTION_FONT                 wxFont(9, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL)
#else
#define wxPINBOARD_SHAPE_DEFAULT_CAPTION_FONT                 wxFont(8, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL)
#endif

// Navigation directions
#define wxPINBOARD_NAV_UP    1
#define wxPINBOARD_NAV_DOWN  2
#define wxPINBOARD_NAV_RIGHT 3
#define wxPINBOARD_NAV_LEFT  4

class WXDLLEXPORT wxFileInputStream;
class WXDLLEXPORT wxDataInputStream;
class WXDLLEXPORT wxFileOutputStream;
class WXDLLEXPORT wxDataOutputStream;

class wxPinboardCtrl;

class wxPinboardData;
class wxPinboardCommand;
class wtMainFrame;
class wxMBConv ;
class wxXmlNode;

/*
 * Visual properties
 */

class wxPinboardVisualProperties: public wxObject
{
public:
    wxPinboardVisualProperties() { Init(); }

    /// Initialise
    void Init();

#if 0
    /// Use defaults if the current filename settings aren't found
    void CheckBitmapFilenames();
#endif

    /// Check fonts and initialise them if necessary
    void CheckFonts();

    void Copy(const wxPinboardVisualProperties& prop);
    
    /// If force is true, load the bitmap even if the style
    /// is not Bitmap
    bool LoadBackgroundBitmap(bool force = false);
    bool LoadBackgroundFromBlock(bool force = false);

    bool LoadLogoBitmap(bool force = false);
    bool LoadLogoFromBlock(bool force = false);

    bool LoadShapeBackgroundBitmap(bool force = false);
    bool LoadShapeBackgroundFromBlock(bool force = false);

    void operator= (const wxPinboardVisualProperties& prop) { Init(); Copy(prop); }
    bool operator== (const wxPinboardVisualProperties& prop) const;

    const wxString& GetBackgroundBitmapFilename() const { return m_backgroundBitmapFilename; }
    const wxString& GetBackgroundStyle() const { return m_backgroundStyle; }
    const wxBitmap& GetBackgroundBitmap() const { return m_backgroundBitmap; }
    const wxColour& GetBackgroundColour() const { return m_backgroundColour; }
    const wxColour& GetPageColour() const { return m_pageColour; }
    const wxColour& GetFocusOutlineColour() const { return m_focusOutlineColour; }
    int GetFocusOutlineStyle() const { return m_focusOutlineStyle; }
    int GetDragOutlineStyle() const { return m_dragOutlineStyle; }

    void SetBackgroundBitmapFilename(const wxString& filename) { m_backgroundBitmapFilename = filename; }
    void SetBackgroundStyle(const wxString& style) { m_backgroundStyle = style; }
    void SetBackgroundBitmap(const wxBitmap& bitmap) { m_backgroundBitmap = bitmap; }
    void SetBackgroundColour(const wxColour& colour) { m_backgroundColour = colour; }
    void SetPageColour(const wxColour& colour) { m_pageColour = colour; }
    void SetFocusOutlineColour(const wxColour& col) { m_focusOutlineColour = col; }
    void SetFocusOutlineStyle(int style) { m_focusOutlineStyle = style; }
    void SetDragOutlineStyle(int style) { m_dragOutlineStyle = style; }

    void SetLogoBitmapFilename(const wxString& filename) { m_logoBitmapFilename = filename; }
    void SetLogoBitmap(const wxBitmap& bitmap) { m_logoBitmap = bitmap; }

    const wxString& GetLogoBitmapFilename() const { return m_logoBitmapFilename; }
    const wxBitmap& GetLogoBitmap() const { return m_logoBitmap; }

    const wxString& GetShapeBackgroundBitmapFilename() const { return m_shapeBackgroundBitmapFilename; }
    const wxString& GetShapeBackgroundStyle() const { return m_shapeBackgroundStyle; }
    const wxBitmap& GetShapeBackgroundBitmap() const { return m_shapeBackgroundBitmap; }
    const wxColour& GetShapeBackgroundColour() const { return m_shapeBackgroundColour; }

    void SetShapeBackgroundBitmapFilename(const wxString& filename) { m_shapeBackgroundBitmapFilename = filename; }
    void SetShapeBackgroundStyle(const wxString& style) { m_shapeBackgroundStyle = style; }
    void SetShapeBackgroundBitmap(const wxBitmap& bitmap) { m_shapeBackgroundBitmap = bitmap; }
    void SetShapeBackgroundColour(const wxColour& colour) { m_shapeBackgroundColour = colour; }

    const wxColour& GetShapeColour() const { return m_shapeColour; }
    const wxFont& GetShapeFont() const { return m_shapeFont; }
    const wxFont& GetCaptionFont() const { return m_captionFont; }

    void SetShapeColour(const wxColour& col) { m_shapeColour = col; }
    void SetShapeFont(const wxFont& font) { m_shapeFont = font; }
    void SetCaptionFont(const wxFont& font) { m_captionFont = font; }

    const wxSize& GetShapeSize() const { return m_shapeSize; }
    void SetShapeSize(const wxSize& size) { m_shapeSize = size; }

    // If not (-1, -1), limits the background image or colour to this size.
    const wxSize& GetBackgroundSize() const { return m_backgroundSize; }
    void SetBackgroundSize(const wxSize& size) { m_backgroundSize = size; }

    /// Get/set the project background image block
    wxImageBlock& GetBackgroundImageBlock() { return m_backgroundImageBlock; }
    void SetBackgroundImageBlock(const wxImageBlock& block) { m_backgroundImageBlock = block; }

    /// Get/set the logo image block
    wxImageBlock& GetLogoImageBlock() { return m_logoImageBlock; }
    void SetLogoImageBlock(const wxImageBlock& block) { m_logoImageBlock = block; }

     // 1.0, or 2.0 if we have a double-sized image
    double GetLogoImageScale() const { return m_logoImageScale; }
    void SetLogoImageScale(double scale) { m_logoImageScale = scale; }

    /// Get/set the shape background image block
    wxImageBlock& GetShapeBackgroundImageBlock() { return m_shapeBackgroundImageBlock; }
    void SetShapeBackgroundImageBlock(const wxImageBlock& block) { m_shapeBackgroundImageBlock = block; }

    bool GetTileBackground() const { return m_tileBackground; }
    void SetTileBackground(bool b) { m_tileBackground = b; }

    wxString        m_backgroundBitmapFilename;
    wxString        m_backgroundStyle;
    wxBitmap        m_backgroundBitmap;
    wxColour        m_backgroundColour;
    wxColour        m_pageColour; // Optional colour to draw a page background that may be smaller than the full background
    wxImageBlock    m_backgroundImageBlock;

    wxString        m_logoBitmapFilename;
    wxBitmap        m_logoBitmap;
    wxImageBlock    m_logoImageBlock;
    double          m_logoImageScale; // 1.0, or 2.0 if we have a double-sized image

    wxFont          m_shapeFont;
    wxFont          m_captionFont;
    wxColour        m_shapeColour;
    wxSize          m_shapeSize;
    wxSize          m_backgroundSize;
    wxColour        m_focusOutlineColour;
    int             m_focusOutlineStyle;
    int             m_dragOutlineStyle;

    /// Not currently usd
    wxString        m_shapeBackgroundBitmapFilename;
    wxString        m_shapeBackgroundStyle;
    wxBitmap        m_shapeBackgroundBitmap;
    wxColour        m_shapeBackgroundColour;
    wxImageBlock    m_shapeBackgroundImageBlock;

    bool            m_tileBackground;
};

/*
 wxPinboardData: the document class for pinboard shape data.
 */

class wxPinboardData: public wxEvtHandler
{
    DECLARE_DYNAMIC_CLASS(wxPinboardData)
    DECLARE_EVENT_TABLE()
public:
    wxPinboardData();
    wxPinboardData(const wxPinboardData& data);
    ~wxPinboardData();

    void Init();
    void Copy(const wxPinboardData& data);
    void operator=(const wxPinboardData& data) { Copy(data); }

//// Overrides

    virtual void OnDataModified() {}

//// Event handlers

//// Accessors
    wxPinboardShape* GetShapeFocus() const { return m_focusShape; }
    void SetShapeFocus(wxPinboardShape* shape) { m_focusShape = shape; }

    wxPinboardShapes& GetShapes() { return m_shapes; }
    const wxPinboardShapes& GetShapes() const { return m_shapes; }

    const wxList& GetSelections() const { return m_selections; }
    wxList& GetSelections() { return m_selections; }

    void SetFlashState(bool state) { m_focusFlashState = state; }
    bool GetFlashState() const { return m_focusFlashState ; }

    void SetText(const wxString& text) { m_text = text; }
    const wxString& GetText() const { return m_text; }

    /// Visual properties
    wxPinboardVisualProperties& GetVisualProperties() { return m_visualProperties; }
    const wxPinboardVisualProperties& GetVisualProperties() const { return m_visualProperties; }

    wxCommandProcessor* GetCommandProcessor() const { return m_commandProcessor; }
    void SetCommandProcessor(wxCommandProcessor* processor, bool deleteOld = true);

    /// Take ownership of the command processor, deleting on data destruction
    void AssignCommandProcessor(wxCommandProcessor* processor, bool deleteOld = true);

    /// Get/set associated pinboard control
    wxPinboardCtrl* GetPinboardCtrl() const { return m_pinboardCtrl; }
    void SetPinboardCtrl(wxPinboardCtrl* ctrl) { m_pinboardCtrl = ctrl; }

    /// Mark data as modified
    virtual void SetModified(bool modify = true) { m_modified = modify; }
    virtual bool GetModified() const { return m_modified; }

//// Misc

    /// Edit shape/cancel editing
//    void EditShape(wxPinboardShape* shape);

//// Helpers

    /// Add shape
    void AddShape(wxPinboardShape* shape);

    /// Select or deselect a shape
    void SelectShape(wxPinboardShape* shape, bool select);

    /// Clear record of selections
    void ClearSelections() { m_selections.Clear(); }

    /// Get selected shapes according to UI criteria for dragging.
    /// Mostly, this is the same as GetSelections().
    void GetAllSelectedShapes(wxPinboardShape* shape, wxList& shapes) const ;

    /// Apply specified settings to all shapes
    bool ApplySettingsToShapes(bool applyFont, bool applyBackgroundColour, int oldFontInc, int newFontInc, wxRichTextStyleSheet* scaledStyleSheet = NULL);

    /// Apply style sheet to all shapes
    bool ApplyStyleSheetToShapes(wxRichTextStyleSheet* styleSheet);

    /// File saving/loading
    bool Read(wxInputStream& stream, wxDataInputStreamEx& dataStream, const wxString& relativeToDir, bool readHeaderSymbol = true);
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& relativeToDir, bool writeHeaderSymbol = true);

    /// Read an attribute name/value pair
    /// Returns FALSE if the attribute name "END" was encountered
    bool ReadAttributeValue(wxVariant& variant, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    /// Writes an attribute name/value pair
    bool WriteAttributeValue(const wxVariant& variant, wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Write end of attributes marker
    bool WriteAttributeEnd(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Delete the selected documents
    void DeleteDocSelection();

    /// Write all images for shapes
    bool WriteShapeImages(const wxString& destinationPath);

    /// Get an array of filenames for the images
    bool GetShapeImages(const wxString& destinationPath, wxArrayString& images, bool usePath = false);

    /// Do initial sizing of shapes, e.g. since font may have changed since being saved and transferred
    /// to a different computer.
    void DoInitialSizing(wxPinboardCtrl* ctrl);

    /// Check the selection is valid
    bool CheckSelectionValid();

    int GetCurrentFontScale() const { return m_currentFontIncrement; }
    void SetCurrentFontScale(int scale) { m_currentFontIncrement = scale; }

    // A style sheet used when storing the data on the clipboard. Will be deleted
    // in the destructor.
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

protected:
    wxPinboardShapes            m_shapes;
    wxPinboardShape*            m_focusShape; // The shape with the focus
    bool                        m_modified;
    wxList                      m_selections;

    wxPinboardVisualProperties  m_visualProperties;

    wxString                    m_text; // The text associated with the document.
    bool                        m_focusFlashState; // TRUE if highlit, FALSE if drawing in normal state

    wxCommandProcessor*         m_commandProcessor;
    bool                        m_ownsCommandProcessor;

    wxPinboardCtrl*             m_pinboardCtrl;

    // The rich text buffers will have this increment applied to them.
    // Any changes will be relative to this.
    int                         m_currentFontIncrement;

    // A style sheet used when storing the data on the clipboard.
    wxRichTextStyleSheet*       m_styleSheet;
};

/*
* Command classes to implement undo/redo
*/

class wxPinboardCommandState;
class wxPinboardCommand: public wxCommand
{
    friend class wxPinboardCommandState;
public:
    wxPinboardCommand(const wxString& name, wxPinboardData *data,
        wxPinboardCommandState* onlyState = NULL, bool ignoreFirstTime = FALSE); // Allow for the common case of just one state to change
    wxPinboardCommand(int cmdId, const wxString& name, wxPinboardData *data);

    ~wxPinboardCommand();

    bool Do();
    bool Undo();
    bool DoAndUndo(bool doCmd); // Combine Do and Undo into one
    
    /// Add a state to the end of the list
    void AddState(wxPinboardCommandState* state);

    /// Insert a state at the beginning of the list
    void InsertState(wxPinboardCommandState* state);

    /// Find the state that refers to this shape
    wxPinboardCommandState* FindStateByShape(wxPinboardShape* shape);

    /// Find the state by command
    wxPinboardCommandState* FindStateByCmd(int cmd);

    bool FindShapesToMove(wxList& list);

    wxList& GetStates() const { return (wxList&) m_states; }
    
protected:
    wxPinboardData*     m_data;
    wxList              m_states;
    bool                m_ignoreThis; // Ignore 1st Do because we already did it

    /// For send to front/back
    int                 m_cmdId;
};

/*
* wxPinboardCommandState
* There may be more than one state (each representing a shape)
* per command.
*/

class wxPinboardCommandState: public wxObject
{
    friend class wxPinboardCommand;
    DECLARE_CLASS(wxPinboardCommandState)
public:
    wxPinboardCommandState() { Init(); }
    wxPinboardCommandState(const wxString& name, int cmd, wxPinboardShape* savedState, wxPinboardShape* shapeOnWindow)
    {
        Create(name, cmd, savedState, shapeOnWindow);
    }

    // For wxPINBOARD_CMD_MOVE_SHAPE
    wxPinboardCommandState(const wxString& name, int cmd, const wxRect& rect, wxPinboardShape* shapeOnWindow)
    {
        Create(name, cmd, rect, shapeOnWindow);
    }

    /// For wxPINBOARD_CMD_SOUND
    wxPinboardCommandState(const wxString& name, int cmd, const wxString& sound, const wxString& reverseSound)
    {
        Create(name, cmd, sound, reverseSound);
    }
    wxPinboardCommandState(const wxString& name, int cmd)
    {
        Create(name, cmd);
    }

    // Compatibility constructors

    wxPinboardCommandState(int cmd, wxPinboardShape* savedState, wxPinboardShape* shapeOnWindow)
    {
        Create(wxEmptyString, cmd, savedState, shapeOnWindow);
    }

    /// For wxPINBOARD_CMD_SOUND
    wxPinboardCommandState(int cmd, const wxString& sound, const wxString& reverseSound)
    {
        Create(wxEmptyString, cmd, sound, reverseSound);
    }

    wxPinboardCommandState(int cmd)
    {
        Create(wxEmptyString, cmd);
    }

    virtual void Create(const wxString& name, int cmd, wxPinboardShape* savedState, wxPinboardShape* shapeOnWindow);
    // For wxPINBOARD_CMD_MOVE_SHAPE
    virtual void Create(const wxString& name, int cmd, const wxRect& rect, wxPinboardShape* shapeOnWindow);
    /// For wxPINBOARD_CMD_SOUND
    virtual void Create(const wxString& name, int cmd, const wxString& sound, const wxString& reverseSound);
    virtual void Create(const wxString& name, int cmd);

    ~wxPinboardCommandState();

    void Init();

    virtual bool Do();
    virtual bool Undo();
    
    void SetSavedState(wxPinboardShape *s) { m_savedState = s; }
    wxPinboardShape *GetSavedState() const { return m_savedState; }

    void SetShapeOnWindow(wxPinboardShape *s) { m_shapeOnWindow = s; }
    wxPinboardShape *GetShapeOnWindow() const { return m_shapeOnWindow; }

    wxPinboardData* GetData() { return m_data; }
    void SetData(wxPinboardData* data) { m_data = data; }

    void SetRect(const wxRect& rect) { m_rect = rect; }
    const wxRect& GetRect() const { return m_rect; }

    void SetSounds(const wxString& sound, const wxString& reverseSound) { m_sound = sound; m_reverseSound = reverseSound; }
    
    void SetCmd(int cmd) { m_cmd = cmd; }
    int GetCmd() const { return m_cmd; }

    static void MustRefresh(bool refresh = true) { sm_needsRefresh = refresh; }
    static bool NeedsRefresh() { return sm_needsRefresh ; }

    // The name that's used if submitting an action (state) instead of a whole command
    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }
    
protected:
    wxPinboardShape*            m_savedState;       /// Previous state, for restoring on Undo
    wxPinboardShape*            m_shapeOnWindow;    /// Pointer to the actual shape in the window
    wxRect                      m_rect;         /// New/saved position/size for move commands
    wxPinboardData*             m_data;
    int                         m_cmd;
    wxString                    m_sound;
    wxString                    m_reverseSound;
#if 0
    int                         m_elementFrom; // cols or rows del/insert start pos
    int                         m_elementCount; // cols or rows del/insert start pos
#endif
    wxString                    m_shapeType;
    /// A flag to set when the window needs a total refresh
    /// for this command
    static bool                 sm_needsRefresh;
    wxString                    m_name;
};

/*
 * wxPinboardClipboard, for storing global clipboard data.
 * This is a 'fake' clipboard, so if possible use a composite data object
 * and wxPinboardDataObject instead.
 */

class wxPinboardClipboard: public wxPinboardShapes
{
public:
    wxPinboardClipboard() ;
    wxPinboardClipboard(const wxPinboardClipboard& info);
    ~wxPinboardClipboard();
    
    void operator= (const wxPinboardShapes& info);
    void operator= (const wxPinboardClipboard& info);
    
    /// Copy selections to clipboard
    void operator= (const wxPinboardData& data);

    /// Copy the single shape to the clipboard
    void CopyShape(wxPinboardData* data, wxPinboardShape* shape);

    /// Is the clipboard empty?
    bool IsEmpty() const;
    
    /// Empty the clipboard, by removing all tracks
    void Empty() ;

    /// Set/get timestamp
    const wxDateTime& GetTimeStamp() const { return m_timeStamp; }
    void SetTimeStamp(const wxDateTime& date) { m_timeStamp = date; }
    void SetTimeStamp() { m_timeStamp = wxDateTime::Now(); }

    wxDateTime  m_timeStamp;
};

/**
    Clipboard data for 'proper' clipboard support
 */

class wxPinboardDataObject: public wxDataObjectSimple
{
public:
    /**
        The constructor doesn't copy the pointer, so it shouldn't go away while this object
        is alive.
    */
    wxPinboardDataObject(wxPinboardData* pinboardData = NULL);
    virtual ~wxPinboardDataObject();

    /**
        After a call to this function, the data is owned by the caller and it
        is responsible for deleting it.
    */
    wxPinboardData* GetPinboardData();

    /**
        Returns the id for the new data format.
    */
    static const wxChar* GetPinboardFormatId() { return ms_pinboardFormatId; }

    // base class pure virtuals

    virtual wxDataFormat GetPreferredFormat(Direction dir) const;
    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *pBuf) const;
    virtual bool SetData(size_t len, const void *buf);

    // prevent warnings

    virtual size_t GetDataSize(const wxDataFormat&) const { return GetDataSize(); }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const { return GetDataHere(buf); }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf) { return SetData(len, buf); }

private:
    wxDataFormat            m_formatPinboard;     // our custom format
    wxPinboardData*         m_pinboardData;           // our data
    static const wxChar*    ms_pinboardFormatId;  // our format id
};

#define wxPINBOARD_CMD_UNKNOWN                  0
#define wxPINBOARD_CMD_MOVE_SHAPE               100
#define wxPINBOARD_CMD_CUT_SHAPE                101
#define wxPINBOARD_CMD_PASTE_SHAPE              102
#define wxPINBOARD_CMD_NEW_SHAPE                103
#define wxPINBOARD_CMD_CHANGE_PROPERTIES        104
#define wxPINBOARD_CMD_CHANGE_CONTENT           105

#define wxPINBOARD_CMD_SOUND                    110
#define wxPINBOARD_CMD_PROMOTE_SHAPE            117
#define wxPINBOARD_CMD_CHANGE_SHAPE_TYPE        118

#endif

// _PINBOARDDATA_H_
