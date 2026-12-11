/////////////////////////////////////////////////////////////////////////////
// Name:        richtextpicturepage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     09/01/2012 12:29:12
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTPICTUREPAGE_H_
#define _RICHTEXTPICTUREPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

#include "richtextutils/richtextimageobject.h"
#include "uiutils/uicustomization.h"
#include "wx/dynarray.h"
#include "wx/richtext/richtextdialogpage.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxFlexGridSizer;
////@end forward declarations

class wxNotebookEvent;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTPICTUREPAGE_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTPICTUREPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTPICTUREPAGE_IDNAME ID_RICHTEXTPICTUREPAGE
#define SYMBOL_WXRICHTEXTPICTUREPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTPICTUREPAGE_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextPicturePage class declaration
 */

class wxRichTextPicturePage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextPicturePage )
    DECLARE_EVENT_TABLE()

public:
    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextPicturePage();
    wxRichTextPicturePage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTPICTUREPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTPICTUREPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTPICTUREPAGE_SIZE, long style = SYMBOL_WXRICHTEXTPICTUREPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTPICTUREPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTPICTUREPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTPICTUREPAGE_SIZE, long style = SYMBOL_WXRICHTEXTPICTUREPAGE_STYLE );

    /// Destructor
    ~wxRichTextPicturePage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Hide Import/Export/Undo
    void HideFileOperationControls();

    /// Hide box style controls
    void HideBoxStyleControls();
    
    /// Populate box style control
    void PopulateBoxStyles(wxRichTextStyleSheet* sheet, const wxString& existingBoxStyleName);
    
    /// Initialize Decorative checkbox from Role property
    void InitializeDecorative();

    /// Set/get info
    wxRichTextImageInfo& GetInfo() { return m_info; }
    const wxRichTextImageInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextImageInfo& info) { m_info = info; }

    wxRichTextImage* GetImageObject();

    wxRichTextImageBlock* GetImageBlock() { return m_imageBlock; }
    void SetImageBlock(wxRichTextImageBlock* block) { m_imageBlock = block; }

    void SetRichTextCtrl(wxRichTextCtrl* ctrl) { m_richTextCtrl = ctrl; }
    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }

    bool IsImageBlockChanged() const { return m_changedImageBlock; }
    void SetImageBlockChanged(bool changed) { m_changedImageBlock = changed; }

    /// Get the image block, either explicitly passed, or from the image object if any.
    wxRichTextImageBlock* GetCurrentImageBlock();

    /// Actual size, used if no image block present
    const wxSize& GetImageSize() const { return m_imageSize; }
    void SetImageSize(const wxSize& sz) { m_imageSize = sz; }

     // Bitmap stype, used if no image block present
    wxBitmapType GetBitmapType() const { return m_bitmapType; }
    void SetBitmapType(wxBitmapType bitmapType) { m_bitmapType = bitmapType; }

    /// Actual file size, used if no image block present
    long GetFileSize() const { return m_fileSize; }
    void SetFileSize(long fileSize) { m_fileSize = fileSize; }

    // Can we paste from the clipboard?
    bool CanPasteFromClipboard() const;

    bool TransferDataToWindow();
    
    void SetOriginalSizeMessage();
    
    void OnIdle(wxIdleEvent& event);

    // From wxRichTextDialogPage
    //virtual bool ShowHelp(wxWindow* win, long id);

////@begin wxRichTextPicturePage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_NAME
    void OnUpdateName( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE
    void OnRichtextimagepropertiesBoxStyleSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE
    void OnRichtextimagepropertiesBoxStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_ALTTEXT
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE
    void OnRichtextimagepropertiesDecorativeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE
    void OnRichtextimagepropertiesDecorativeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
    void OnRichtextpicturepropertiesResampleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
    void OnRichtextpicturepropertiesResampleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_EXPORT
    void OnRichtextpicturepropertiesExportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_EXPORT
    void OnRichtextpicturepropertiesExportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_IMPORT
    void OnRichtextpicturepropertiesImportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_IMPORT
    void OnRichtextpicturepropertiesImportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_PASTE
    void OnRichtextpicturepropertiesPasteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_PASTE
    void OnRichtextpicturepropertiesPasteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_EDIT
    void OnRichtextpicturepropertiesEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_EDIT
    void OnRichtextpicturepropertiesEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_UNDO
    void OnRichtextpicturepropertiesUndoClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_UNDO
    void OnRichtextpicturepropertiesUndoUpdate( wxUpdateUIEvent& event );

////@end wxRichTextPicturePage event handler declarations

////@begin wxRichTextPicturePage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextPicturePage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextPicturePage member variables
    wxBoxSizer* m_innerSizer;
    wxBoxSizer* m_staticTOCHeader;
    wxFlexGridSizer* m_flexGridSizer;
    wxTextCtrl* m_nameCtrl;
#if defined(__NONE__)
    wxTextCtrl* m_idCtrl;
#endif
#if defined(__NONE__)
    wxTextCtrl* m_classCtrl;
#endif
    wxStaticText* m_boxStyleLabel;
    wxComboBox* m_boxStyleCtrl;
    wxTextCtrl* m_altTextCtrl;
#if defined(__NONE__)
    wxTextCtrl* m_urlCtrl;
#endif
    wxTextCtrl* m_svgCtrl;
    wxCheckBox* m_decorativeCtrl;
    wxStaticText* m_currentFormatCtrl;
    wxCheckBox* m_preserveFormatCtrl;
    wxStaticText* m_originalSizeCtrl;
    wxBoxSizer* m_fileOperationsSizer;
    wxButton* m_pasteCtrl;
    wxButton* m_editCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTPICTUREPAGE = 10800,
        ID_RICHTEXTPICTUREPROPERTIES_NAME = 10803,
        ID_RICHTEXTIMAGEPROPERTIES_ID = 10046,
        ID_RICHTEXTIMAGEPROPERTIES_CLASS = 10809,
        ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE = 10811,
        ID_RICHTEXTPICTUREPROPERTIES_ALTTEXT = 10801,
        ID_RICHTEXTPICTUREPROPERTIES_URL = 10802,
        ID_RICHTEXTIMAGEPROPERTIES_SVG = 10045,
        ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE = 10814,
        ID_RICHTEXTPICTUREPROPERTIES_CURRENT_FORMAT = 10804,
        ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT = 10805,
        ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE = 10810,
        ID_RICHTEXTPICTUREPROPERTIES_EXPORT = 10806,
        ID_RICHTEXTPICTUREPROPERTIES_IMPORT = 10807,
        ID_RICHTEXTPICTUREPROPERTIES_PASTE = 10812,
        ID_RICHTEXTPICTUREPROPERTIES_EDIT = 10813,
        ID_RICHTEXTPICTUREPROPERTIES_UNDO = 10808
    };
////@end wxRichTextPicturePage member variables

    //wxRichTextImage*        m_imageObject;
    wxRichTextImageBlock*   m_imageBlock;
    wxRichTextCtrl*         m_richTextCtrl;
    wxRichTextImageInfo     m_info;
    bool                    m_changedImageBlock;
    bool                    m_ignoreEvents;
    wxSize                  m_imageSize; // used if no image block present
    wxBitmapType            m_bitmapType; // used if no image block present
    long                    m_fileSize; // used if no image block present
	bool					m_imageWasEdited;
    int                     m_lastSelectedPage;

    // For Undo
    wxRichTextImageBlockArray   m_imageBlocks;
};

#endif
    // _RICHTEXTPICTUREPAGE_H_
