/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdrawingpropertiespage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/12/2013 15:37:59
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTDRAWINGPROPERTIESPAGE_H_
#define _RICHTEXTDRAWINGPROPERTIESPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

#include "wx/clipbrd.h"
#include "richtextutils/richtextdrawinginfo.h"
#include "uiutils/uicustomization.h"
#include "uiutils/imageviewer.h"
#include "wx/richtext/richtextdialogpage.h"

#include "codeeditor/codeeditor.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxNotebook;
class wxFlexGridSizer;
class wxImageViewer;
class wxBoxSizer;
class wxDrawingCodeEditorCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_TITLE _("Drawing Properties")
#define SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_IDNAME ID_RICHTEXTDRAWINGPROPERTIESDIALOG
#define SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextDrawingPropertiesPage class declaration
 */

class wxRichTextDrawingPropertiesPage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextDrawingPropertiesPage )
    DECLARE_EVENT_TABLE()

public:
     DECLARE_HELP_PROVISION()

   /// Constructors
    wxRichTextDrawingPropertiesPage();
    wxRichTextDrawingPropertiesPage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTDRAWINGPROPERTIESPAGE_STYLE );

    /// Destructor
    ~wxRichTextDrawingPropertiesPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    /// Helper function for data transfer
    bool DoTransferDataFromWindow();
    
    void OnIdle(wxIdleEvent& event);
    
    /// Initialize Decorative checkbox from Role property
    void InitializeDecorative();

    /// Code to execute before the dialog hides - i.e., delete
    /// the wxSTC controls to avoid caret problems in wxMSW.
    void BeforeDialogHides();

    /// Show bitmap info
    void SetBitmapStatusMessage();

    /// Populate box styles
    void PopulateBoxStyles(wxRichTextStyleSheet* sheet, const wxString& existingBoxStyleName);

    /// Update the PNG automatically if SVG has changed and project options dictate
    bool UpdateBitmapFromSVGIfNecessary();

    /// Get/set drawing info
    const wxRichTextDrawingInfo& GetInfo() const { return m_info; }
    wxRichTextDrawingInfo& GetInfo() { return m_info; }
    void SetInfo(const wxRichTextDrawingInfo& info) { m_info = info; }

    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }
    void SetRichTextCtrl(wxRichTextCtrl* ctrl) { m_richTextCtrl = ctrl; }

    const wxSize& GetOriginalBitmapSize() const { return m_originalBitmapSize; }
    void SetOriginalBitmapSize(const wxSize& sz) { m_originalBitmapSize = sz; }

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    const wxArrayString& GetResourceNames() const { return m_resourceNames; }
    void SetResourceNames(const wxArrayString& arr) { m_resourceNames = arr; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static wxCodeEditorSettings* GetEditorSettings() { return sm_codeEditorSettings; }
    static void SetEditorSettings(wxCodeEditorSettings* settings) { sm_codeEditorSettings = settings; }

#if 0
    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }
#endif

    /// Can we paste from the clipboard?
    bool CanPasteFromClipboard(wxDataFormat format) const;

    /// Shows the file type configuration dialog
    bool ConfigureFileType(const wxString& fileType);

    bool ImportXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG);
    bool ExportXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG);
    bool CopyXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG);
    bool PasteXML(wxDrawingCodeEditorCtrl* ctrl, bool mathML = false);
    bool ClearXML(wxDrawingCodeEditorCtrl* ctrl);

    bool UpdateImportXML(wxDrawingCodeEditorCtrl* ctrl);
    bool UpdateExportXML(wxDrawingCodeEditorCtrl* ctrl);
    bool UpdateCopyXML(wxDrawingCodeEditorCtrl* ctrl);
    bool UpdatePasteXML(wxDrawingCodeEditorCtrl* ctrl, bool mathML = false);
    bool UpdateClearXML(wxDrawingCodeEditorCtrl* ctrl);

////@begin wxRichTextDrawingPropertiesPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_NAME
    void OnUpdateName( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE
    void OnDrawingpropertiesdialogBoxStyleSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE
    void OnDrawingpropertiesdialogBoxStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_ALTTEXT
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_DECORATIVE
    void OnDrawingpropertiesdialogDecorativeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_DECORATIVE
    void OnDrawingpropertiesdialogDecorativeUpdate( wxUpdateUIEvent& event );

#if defined(__NONE__)
    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_URL
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

#endif
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP
    void OnDrawingpropertiesdialogImportbitmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP
    void OnDrawingpropertiesdialogImportbitmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP
    void OnDrawingpropertiesdialogExportbitmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP
    void OnDrawingpropertiesdialogExportbitmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP
    void OnDrawingpropertiesdialogCopybitmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP
    void OnDrawingpropertiesdialogCopybitmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP
    void OnDrawingpropertiesdialogPastebitmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP
    void OnDrawingpropertiesdialogPastebitmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
    void OnRichtextpicturepropertiesResampleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
    void OnRichtextpicturepropertiesResampleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP
    void OnDrawingpropertiesdialogClearbitmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP
    void OnDrawingpropertiesdialogClearbitmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP
    void OnDrawingpropertiesdialogEditbitmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP
    void OnDrawingpropertiesdialogEditbitmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP
    void OnDrawingpropertiesdialogConfigurebitmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP
    void OnDrawingpropertiesdialogConfigurebitmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE
    void OnDrawingpropertiesdialogUseSvgResourceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE
    void OnDrawingpropertiesdialogSvgResourceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML
    void OnDrawingpropertiesdialogUseSvgXmlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL
    void OnDrawingpropertiesdialogSvgStctrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT
    void OnDrawingpropertiesdialogSvgImportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT
    void OnDrawingpropertiesdialogSvgImportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT
    void OnDrawingpropertiesdialogSvgExportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT
    void OnDrawingpropertiesdialogSvgExportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_COPY
    void OnDrawingpropertiesdialogSvgCopyClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_COPY
    void OnDrawingpropertiesdialogSvgCopyUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE
    void OnDrawingpropertiesdialogSvgPasteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE
    void OnDrawingpropertiesdialogSvgPasteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR
    void OnDrawingpropertiesdialogSvgClearClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR
    void OnDrawingpropertiesdialogSvgClearUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW
    void OnDrawingpropertiesdialogSvgPreviewClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW
    void OnDrawingpropertiesdialogSvgPreviewUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT
    void OnDrawingpropertiesdialogSvgEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT
    void OnDrawingpropertiesdialogSvgEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE
    void OnDrawingpropertiesdialogSvgConfigureClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE
    void OnDrawingpropertiesdialogSvgConfigureUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG
    void OnDrawingpropertiesdialogMakeSvgClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG
    void OnDrawingpropertiesdialogMakeSvgUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE
    void OnDrawingpropertiesdialogUseMathmlResourceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE
    void OnDrawingpropertiesdialogMathmlResourceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE
    void OnDrawingpropertiesdialogUseMathmlCodeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL
    void OnDrawingpropertiesdialogMathmlstctrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT
    void OnDrawingpropertiesdialogMathmlImportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT
    void OnDrawingpropertiesdialogMathmlImportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT
    void OnDrawingpropertiesdialogMathmlExportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT
    void OnDrawingpropertiesdialogMathmlExportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY
    void OnDrawingpropertiesdialogMathmlCopyClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY
    void OnDrawingpropertiesdialogMathmlCopyUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE
    void OnDrawingpropertiesdialogMathmlPasteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE
    void OnDrawingpropertiesdialogMathmlPasteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR
    void OnDrawingpropertiesdialogMathmlClearClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR
    void OnDrawingpropertiesdialogMathmlClearUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW
    void OnDrawingpropertiesdialogMathmlPreviewClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW
    void OnDrawingpropertiesdialogMathmlPreviewUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT
    void OnDrawingpropertiesdialogMathmlEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT
    void OnDrawingpropertiesdialogMathmlEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE
    void OnDrawingpropertiesdialogMathmlConfigureClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE
    void OnDrawingpropertiesdialogMathmlConfigureUpdate( wxUpdateUIEvent& event );

////@end wxRichTextDrawingPropertiesPage event handler declarations

////@begin wxRichTextDrawingPropertiesPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextDrawingPropertiesPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextDrawingPropertiesPage member variables
    wxNotebook* m_notebookCtrl;
    wxPanel* m_drawingPage;
    wxFlexGridSizer* m_flexGridSizer;
    wxTextCtrl* m_nameCtrl;
    wxComboBox* m_tagCtrl;
    wxStaticText* m_boxStyleLabel;
    wxComboBox* m_boxStyleCtrl;
    wxTextCtrl* m_altTextCtrl;
    wxCheckBox* m_decorativeCtrl;
#if defined(__NONE__)
    wxTextCtrl* m_urlCtrl;
#endif
    wxCheckBox* m_preserveFormatCtrl;
    wxPanel* m_bitmapPage;
    wxImageViewer* m_imagePreview;
    wxButton* m_importButton;
    wxStaticText* m_bitmapStatusCtrl;
    wxPanel* m_svgPage;
    wxRadioButton* m_useSVGResource;
    wxComboBox* m_svgResourceCtrl;
    wxRadioButton* m_useSVGCode;
    wxBoxSizer* m_svgSTCParentSizer;
    wxDrawingCodeEditorCtrl* m_svgStcCtrl;
    wxChoice* m_svgModeCtrl;
    wxPanel* m_mathmlPage;
    wxRadioButton* m_useMathMLResource;
    wxComboBox* m_mathmlResourceCtrl;
    wxRadioButton* m_useMathMLCode;
    wxBoxSizer* m_mathMLSTCParentSizer;
    wxDrawingCodeEditorCtrl* m_mathMLStcCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTDRAWINGPROPERTIESDIALOG = 10000,
        ID_DRAWINGPROPERTIESDIALOG_NOTEBOOK = 10001,
        ID_DRAWINGPROPERTIESDIALOG_DRAWINGPAGE = 10038,
        ID_DRAWINGPROPERTIESDIALOG_NAME = 10039,
        ID_DRAWINGPROPERTIESDIALOG_TAG = 10040,
        ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE = 10041,
        ID_DRAWINGPROPERTIESDIALOG_ALTTEXT = 10042,
        ID_DRAWINGPROPERTIESDIALOG_DECORATIVE = 10046,
        ID_DRAWINGPROPERTIESDIALOG_URL = 10043,
        ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT = 10044,
        ID_DRAWINGPROPERTIESDIALOG_BITMAPPAGE = 10002,
        ID_DRAWINGPROPERTIESDIALOG_BITMAP_PREVIEW = 10003,
        ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP = 10004,
        ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP = 10005,
        ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP = 10006,
        ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP = 10007,
        ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE = 10810,
        ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP = 10008,
        ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP = 10009,
        ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP = 10010,
        ID_DRAWINGPROPERTIESDIALOG_SVGPAGE = 10011,
        ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE = 10012,
        ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE = 10013,
        ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML = 10014,
        ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL = 10015,
        ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT = 10016,
        ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT = 10017,
        ID_DRAWINGPROPERTIESDIALOG_SVG_COPY = 10018,
        ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE = 10019,
        ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR = 10020,
        ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW = 10021,
        ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT = 10022,
        ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE = 10023,
        ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG = 10045,
        ID_DRAWINGPROPERTIESDIALOG_SVG_MODE = 10024,
        ID_DRAWINGPROPERTIESDIALOG_MATHMLPAGE = 10025,
        ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE = 10026,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE = 10027,
        ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE = 10028,
        ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL = 10029,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT = 10030,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT = 10031,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY = 10032,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE = 10033,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR = 10034,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW = 10035,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT = 10036,
        ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE = 10037
    };
////@end wxRichTextDrawingPropertiesPage member variables

    wxRichTextDrawingInfo       m_info;
    bool                        m_ignoreUpdates;
    bool                        m_readOnly;
    static wxUICustomization*   sm_uiCustomization;
    //static long                 sm_helpId;
    static wxCodeEditorSettings*       sm_codeEditorSettings;
    static wxString             sm_lastPathSVG;
    static wxString             sm_lastPathBitmap;
    static wxString             sm_lastPathMathML;
    wxSize                      m_originalBitmapSize;
    wxArrayString               m_resourceNames;
    wxRichTextCtrl*             m_richTextCtrl;
    int                         m_lastSelectedPage;

};

/*!
 * wxDrawingCodeEditorCtrl class declaration
 */

class wxDrawingCodeEditorCtrl: public wxCodeEditorCtrl
{    
    DECLARE_DYNAMIC_CLASS( wxDrawingCodeEditorCtrl )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxDrawingCodeEditorCtrl();
    wxDrawingCodeEditorCtrl(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Destructor
    ~wxDrawingCodeEditorCtrl();

    /// Initialises member variables
    void Init();
    
    /// Editing notification
    virtual void OnModify();

    /// Override to provide storage for editor settings
    virtual wxCodeEditorSettings* GetEditorSettings();

    wxRichTextDrawingPropertiesPage* GetDialog() const { return m_dialog; }
    void SetDialog(wxRichTextDrawingPropertiesPage* dialog) { m_dialog = dialog; }

public:    
    wxRichTextDrawingPropertiesPage*  m_dialog;
};

#endif
    // _RICHTEXTDRAWINGPROPERTIESPAGE_H_
