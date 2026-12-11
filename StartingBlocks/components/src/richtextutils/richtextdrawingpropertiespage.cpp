/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdrawingpropertiespage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/12/2013 15:37:59
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

// If 1, use a page and conventional formatting dialog.
#include "richtextutils/richtextdrawingpropertiesdialog.h"

#if USE_DRAWING_PROPERTIES_PAGE

#include "wx/textfile.h"
#include "wx/wfstream.h"

#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextpicturepage.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtextdrawing.h"
#include "richtextutils/richtextresampledialog.h"
#include "wx/richtext/richtextsizepage.h"
#include "wx/richtext/richtextmarginspage.h"
#include "wx/richtext/richtextborderspage.h"
#include "wx/richtext/richtextbackgroundpage.h"

#include "imageutils/imageblock.h"
#include "datautils/datautils.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
#include "commandeditor/commandeditor.h"
#include "commandeditor/commandeditordialog.h"

////@begin XPM images
////@end XPM images

/*!
 * wxDrawingCodeEditorCtrl type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxDrawingCodeEditorCtrl, wxCodeEditorCtrl )

/*!
 * wxDrawingCodeEditorCtrl event table definition
 */

BEGIN_EVENT_TABLE( wxDrawingCodeEditorCtrl, wxCodeEditorCtrl )

END_EVENT_TABLE()


/*!
 * joCodeEditorCtrl constructors
 */

wxDrawingCodeEditorCtrl::wxDrawingCodeEditorCtrl()
{
    Init();
}

wxDrawingCodeEditorCtrl::wxDrawingCodeEditorCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * joCodeEditorCtrl creator
 */

bool wxDrawingCodeEditorCtrl::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxCodeEditorCtrl::Create(parent, id, pos, size, style);

    SetLanguage(wxT("XML"), true);

    return true;
}

wxDrawingCodeEditorCtrl::~wxDrawingCodeEditorCtrl()
{
}

void wxDrawingCodeEditorCtrl::Init()
{
}

// Override to provide storage for editor settings
wxCodeEditorSettings* wxDrawingCodeEditorCtrl::GetEditorSettings()
{
    if (GetDialog())
        return GetDialog()->GetEditorSettings();
    else
        return NULL;
}

// Editing notification
void wxDrawingCodeEditorCtrl::OnModify()
{
}

/*
 * wxRichTextDrawingPropertiesPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextDrawingPropertiesPage, wxRichTextDialogPage )

IMPLEMENT_HELP_PROVISION(wxRichTextDrawingPropertiesPage)

/*
 * wxRichTextDrawingPropertiesPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextDrawingPropertiesPage, wxRichTextDialogPage )

////@begin wxRichTextDrawingPropertiesPage event table entries
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_NAME, wxRichTextDrawingPropertiesPage::OnUpdateName )
    EVT_COMBOBOX( ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogBoxStyleSelected )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogBoxStyleUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_ALTTEXT, wxRichTextDrawingPropertiesPage::OnUpdateEnableIfWritable )
    EVT_CHECKBOX( ID_DRAWINGPROPERTIESDIALOG_DECORATIVE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogDecorativeClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_DECORATIVE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogDecorativeUpdate )
#if defined(__NONE__)
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_URL, wxRichTextDrawingPropertiesPage::OnUpdateEnableIfWritable )
#endif

    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT, wxRichTextDrawingPropertiesPage::OnUpdateEnableIfWritable )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogImportbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogImportbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogExportbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogExportbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogCopybitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogCopybitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogPastebitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogPastebitmapUpdate )
    EVT_BUTTON( ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE, wxRichTextDrawingPropertiesPage::OnRichtextpicturepropertiesResampleClick )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE, wxRichTextDrawingPropertiesPage::OnRichtextpicturepropertiesResampleUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogClearbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogClearbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogEditbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogEditbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogConfigurebitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogConfigurebitmapUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseSvgResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseSvgXmlUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgStctrlUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgImportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgImportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgExportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgExportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_COPY, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgCopyClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_COPY, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgCopyUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPasteClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPasteUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgClearClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgClearUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPreviewClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPreviewUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgEditClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgEditUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgConfigureClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgConfigureUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMakeSvgClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMakeSvgUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseMathmlResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseMathmlCodeUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlstctrlUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlImportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlImportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlExportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlExportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlCopyClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlCopyUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPasteClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPasteUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlClearClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlClearUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPreviewClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPreviewUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlEditClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlEditUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlConfigureClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE, wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlConfigureUpdate )
////@end wxRichTextDrawingPropertiesPage event table entries

    EVT_IDLE(wxRichTextDrawingPropertiesPage::OnIdle)
END_EVENT_TABLE()

wxUICustomization* wxRichTextDrawingPropertiesPage::sm_uiCustomization = NULL;
//long               wxRichTextDrawingPropertiesPage::sm_helpId = -1;
wxCodeEditorSettings* wxRichTextDrawingPropertiesPage::sm_codeEditorSettings = NULL;
wxString            wxRichTextDrawingPropertiesPage::sm_lastPathSVG;
wxString            wxRichTextDrawingPropertiesPage::sm_lastPathBitmap;
wxString            wxRichTextDrawingPropertiesPage::sm_lastPathMathML;

/*
 * wxRichTextDrawingPropertiesPage constructors
 */

wxRichTextDrawingPropertiesPage::wxRichTextDrawingPropertiesPage()
{
    Init();
}

wxRichTextDrawingPropertiesPage::wxRichTextDrawingPropertiesPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxRichTextMathPropertiesDialog creator
 */

bool wxRichTextDrawingPropertiesPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////!!@begin wxRichTextDrawingPropertiesDialog creation
    //SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
////!!@end wxRichTextDrawingPropertiesDialog creation
    return true;
}

/*
 * wxRichTextDrawingPropertiesPage destructor
 */

wxRichTextDrawingPropertiesPage::~wxRichTextDrawingPropertiesPage()
{
////@begin wxRichTextDrawingPropertiesPage destruction
////@end wxRichTextDrawingPropertiesPage destruction
}

/*
 * Member initialisation
 */

void wxRichTextDrawingPropertiesPage::Init()
{
    m_ignoreUpdates = false;
    m_readOnly = false;
    m_richTextCtrl = NULL;
    m_lastSelectedPage = -1;
    
////@begin wxRichTextDrawingPropertiesPage member initialisation
    m_notebookCtrl = NULL;
    m_drawingPage = NULL;
    m_flexGridSizer = NULL;
    m_nameCtrl = NULL;
    m_tagCtrl = NULL;
    m_boxStyleLabel = NULL;
    m_boxStyleCtrl = NULL;
    m_altTextCtrl = NULL;
    m_decorativeCtrl = NULL;
#if defined(__NONE__)
    m_urlCtrl = NULL;
#endif
    m_preserveFormatCtrl = NULL;
    m_bitmapPage = NULL;
    m_imagePreview = NULL;
    m_importButton = NULL;
    m_bitmapStatusCtrl = NULL;
    m_svgPage = NULL;
    m_useSVGResource = NULL;
    m_svgResourceCtrl = NULL;
    m_useSVGCode = NULL;
    m_svgSTCParentSizer = NULL;
    m_svgStcCtrl = NULL;
    m_svgModeCtrl = NULL;
    m_mathmlPage = NULL;
    m_useMathMLResource = NULL;
    m_mathmlResourceCtrl = NULL;
    m_useMathMLCode = NULL;
    m_mathMLSTCParentSizer = NULL;
    m_mathMLStcCtrl = NULL;
////@end wxRichTextDrawingPropertiesPage member initialisation
}

/*
 * Control creation for wxRichTextMathPropertiesDialog
 */

void wxRichTextDrawingPropertiesPage::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextDrawingPropertiesPage content construction
    wxRichTextDrawingPropertiesPage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_notebookCtrl = new wxNotebook( itemRichTextDialogPage1, ID_DRAWINGPROPERTIESDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    m_drawingPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_DRAWINGPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    m_drawingPage->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 1, wxGROW|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer8, 0, wxGROW, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText9 = new wxStaticText( m_drawingPage, wxID_STATIC, _("Drawing properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText9->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer8->Add(itemStaticText9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine10 = new wxStaticLine( m_drawingPage, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer8->Add(itemStaticLine10, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer7->Add(m_flexGridSizer, 0, wxGROW, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText12 = new wxStaticText( m_drawingPage, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), 0 );
    m_nameCtrl->SetHelpText(_("Optional unique name to eliminate duplicate images."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_nameCtrl->SetToolTip(_("Optional unique name to eliminate duplicate images."));
    m_flexGridSizer->Add(m_nameCtrl, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( m_drawingPage, wxID_STATIC, _("&Tag:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxArrayString m_tagCtrlStrings;
    m_tagCtrl = new wxComboBox( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_TAG, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), m_tagCtrlStrings, wxCB_DROPDOWN );
    m_tagCtrl->SetHelpText(_("A user-defined tag for identifying types of drawing."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_tagCtrl->SetToolTip(_("A user-defined tag for identifying types of drawing."));
    m_flexGridSizer->Add(m_tagCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_boxStyleLabel = new wxStaticText( m_drawingPage, wxID_STATIC, _("Box &style:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_boxStyleLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxArrayString m_boxStyleCtrlStrings;
    m_boxStyleCtrl = new wxComboBox( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), m_boxStyleCtrlStrings, wxCB_READONLY );
    m_boxStyleCtrl->SetHelpText(_("An optional box style name."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_boxStyleCtrl->SetToolTip(_("An optional box style name."));
    m_flexGridSizer->Add(m_boxStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText18 = new wxStaticText( m_drawingPage, wxID_STATIC, _("A&lternative text:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText18, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_altTextCtrl = new wxTextCtrl( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_ALTTEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, 28)), wxTE_MULTILINE|wxTE_RICH );
    m_altTextCtrl->SetHelpText(_("Optional alternative text for the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_altTextCtrl->SetToolTip(_("Optional alternative text for the image."));
    m_flexGridSizer->Add(m_altTextCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer->Add(wxDLG_UNIT(m_drawingPage, wxSize(5, -1)).x, wxDLG_UNIT(m_drawingPage, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_decorativeCtrl = new wxCheckBox( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_DECORATIVE, _("&Decorative"), wxDefaultPosition, wxDefaultSize, 0 );
    m_decorativeCtrl->SetValue(false);
    m_decorativeCtrl->SetHelpText(_("Check to mark this image as decorative."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_decorativeCtrl->SetToolTip(_("Check to mark this image as decorative."));
    m_flexGridSizer->Add(m_decorativeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

#if defined(__NONE__)
    wxStaticText* itemStaticText20 = new wxStaticText( m_drawingPage, wxID_STATIC, _("&URL:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText20, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
#endif

#if defined(__NONE__)
    m_urlCtrl = new wxTextCtrl( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_URL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), 0 );
    m_urlCtrl->SetHelpText(_("Optional link from this image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_urlCtrl->SetToolTip(_("Optional link from this image."));
    m_flexGridSizer->Add(m_urlCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
#endif

    m_flexGridSizer->Add(wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x, wxDLG_UNIT(m_drawingPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_preserveFormatCtrl = new wxCheckBox( m_drawingPage, ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT, _("&Preserve original format"), wxDefaultPosition, wxDefaultSize, 0 );
    m_preserveFormatCtrl->SetValue(false);
    m_preserveFormatCtrl->SetHelpText(_("Check to prevent conversion of this image to JPEG."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_preserveFormatCtrl->SetToolTip(_("Check to prevent conversion of this image to JPEG."));
    m_flexGridSizer->Add(m_preserveFormatCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer->AddGrowableCol(1);

    m_notebookCtrl->AddPage(m_drawingPage, _("Properties"));

    m_bitmapPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_BITMAPPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxVERTICAL);
    m_bitmapPage->SetSizer(itemBoxSizer25);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer25->Add(itemBoxSizer26, 1, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer26->Add(itemBoxSizer27, 1, wxGROW, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    m_imagePreview = new wxImageViewer( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_BITMAP_PREVIEW, wxDefaultPosition, wxDLG_UNIT(m_bitmapPage, wxSize(280, 215)), wxNO_BORDER|wxTAB_TRAVERSAL );
    itemBoxSizer27->Add(m_imagePreview, 1, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer27->Add(itemBoxSizer29, 0, wxALIGN_TOP, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    m_importButton = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    m_importButton->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_importButton->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer29->Add(m_importButton, 0, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton31 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton31->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer29->Add(itemButton31, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton32 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetHelpText(_("Copies the image to the clipboard."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton32->SetToolTip(_("Copies the image to the clipboard."));
    itemBoxSizer29->Add(itemButton32, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton33 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP, _("Pas&te"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton33->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton33->SetToolTip(_("Pastes an image from the clipboard."));
    itemBoxSizer29->Add(itemButton33, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton34 = new wxButton( m_bitmapPage, ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE, _("&Resample"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton34->SetHelpText(_("Changes the resolution of the picture."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton34->SetToolTip(_("Changes the resolution of the picture."));
    itemBoxSizer29->Add(itemButton34, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton35 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP, _("Clea&r"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton35->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton35->SetToolTip(_("Clears the image."));
    itemBoxSizer29->Add(itemButton35, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    itemBoxSizer29->Add(wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x, wxDLG_UNIT(m_bitmapPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton37 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton37->SetHelpText(_("Edits the image in an external application."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton37->SetToolTip(_("Edits the image in an external application."));
    itemBoxSizer29->Add(itemButton37, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer38 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer29->Add(itemBoxSizer38, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    wxButton* itemButton39 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP, _("Config&ure"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton39->SetHelpText(_("Configure editors for this format."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton39->SetToolTip(_("Configure editors for this format."));
    itemBoxSizer38->Add(itemButton39, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    m_bitmapStatusCtrl = new wxStaticText( m_bitmapPage, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer26->Add(m_bitmapStatusCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_bitmapPage, _("Bitmap"));

    m_svgPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_SVGPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_svgPage->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_svgPage->SetToolTip(_("Clears the image."));
    wxBoxSizer* itemBoxSizer42 = new wxBoxSizer(wxVERTICAL);
    m_svgPage->SetSizer(itemBoxSizer42);

    wxBoxSizer* itemBoxSizer43 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer42->Add(itemBoxSizer43, 1, wxGROW|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer44 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer43->Add(itemBoxSizer44, 0, wxGROW, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    m_useSVGResource = new wxRadioButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE, _("Use resource:"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_useSVGResource->SetValue(false);
    m_useSVGResource->SetHelpText(_("Use a resource for this image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_useSVGResource->SetToolTip(_("Use a resource for this image."));
    itemBoxSizer44->Add(m_useSVGResource, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxArrayString m_svgResourceCtrlStrings;
    m_svgResourceCtrl = new wxComboBox( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_svgPage, wxSize(160, -1)), m_svgResourceCtrlStrings, wxCB_DROPDOWN );
    m_svgResourceCtrl->SetHelpText(_("An image resource in the project."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_svgResourceCtrl->SetToolTip(_("An image resource in the project."));
    itemBoxSizer44->Add(m_svgResourceCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    m_useSVGCode = new wxRadioButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML, _("Use XML:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useSVGCode->SetValue(true);
    m_useSVGCode->SetHelpText(_("Use provided XML for the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_useSVGCode->SetToolTip(_("Use provided XML for the image."));
    itemBoxSizer43->Add(m_useSVGCode, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    m_svgSTCParentSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer43->Add(m_svgSTCParentSizer, 1, wxGROW, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    m_svgStcCtrl = new wxDrawingCodeEditorCtrl( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL, wxDefaultPosition, wxDLG_UNIT(m_svgPage, wxSize(67, 62)), 0 );
    m_svgSTCParentSizer->Add(m_svgStcCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer50 = new wxBoxSizer(wxVERTICAL);
    m_svgSTCParentSizer->Add(itemBoxSizer50, 0, wxALIGN_TOP, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    wxButton* itemButton51 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton51->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton51->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer50->Add(itemButton51, 0, wxGROW|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton52 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton52->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton52->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer50->Add(itemButton52, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton53 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_COPY, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton53->SetHelpText(_("Copies the image to the clipboard."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton53->SetToolTip(_("Copies the image to the clipboard."));
    itemBoxSizer50->Add(itemButton53, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton54 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE, _("Pas&te"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton54->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton54->SetToolTip(_("Pastes an image from the clipboard."));
    itemBoxSizer50->Add(itemButton54, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton55 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR, _("Clea&r"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton55->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton55->SetToolTip(_("Clears the image."));
    itemBoxSizer50->Add(itemButton55, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    itemBoxSizer50->Add(wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x, wxDLG_UNIT(m_svgPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton57 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW, _("&Preview"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton57->SetHelpText(_("Previews the image in a web browser."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton57->SetToolTip(_("Previews the image in a web browser."));
    itemBoxSizer50->Add(itemButton57, 0, wxGROW|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton58 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton58->SetHelpText(_("Edits the image in an external application."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton58->SetToolTip(_("Edits the image in an external application."));
    itemBoxSizer50->Add(itemButton58, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton59 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE, _("Config&ure"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton59->SetHelpText(_("Configure editors for this format."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton59->SetToolTip(_("Configure editors for this format."));
    itemBoxSizer50->Add(itemButton59, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton60 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG, _("&Make PNG"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton60->SetHelpText(_("Creates a PNG from the SVG file, if a suitable converter is configured in the application."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton60->SetToolTip(_("Creates a PNG from the SVG file, if a suitable converter is configured in the application."));
    itemBoxSizer50->Add(itemButton60, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer61 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer43->Add(itemBoxSizer61, 0, wxGROW, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText62 = new wxStaticText( m_svgPage, wxID_STATIC, _("&Method:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer61->Add(itemStaticText62, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxArrayString m_svgModeCtrlStrings;
    m_svgModeCtrlStrings.Add(_("Default"));
    m_svgModeCtrlStrings.Add(_("Inline"));
    m_svgModeCtrlStrings.Add(_("Image"));
    m_svgModeCtrlStrings.Add(_("Object"));
    m_svgModeCtrlStrings.Add(_("Embed"));
    m_svgModeCtrl = new wxChoice( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_MODE, wxDefaultPosition, wxDefaultSize, m_svgModeCtrlStrings, 0 );
    m_svgModeCtrl->SetStringSelection(_("Default"));
    m_svgModeCtrl->SetHelpText(_("How to generate code for the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_svgModeCtrl->SetToolTip(_("How to generate code for the image."));
    itemBoxSizer61->Add(m_svgModeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_svgPage, _("SVG"));

    m_mathmlPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_MATHMLPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_mathmlPage->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_mathmlPage->SetToolTip(_("Pastes an image from the clipboard."));
    wxBoxSizer* itemBoxSizer65 = new wxBoxSizer(wxVERTICAL);
    m_mathmlPage->SetSizer(itemBoxSizer65);

    wxBoxSizer* itemBoxSizer66 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer65->Add(itemBoxSizer66, 1, wxGROW|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer67 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer66->Add(itemBoxSizer67, 0, wxGROW, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    m_useMathMLResource = new wxRadioButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE, _("Use resource:"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_useMathMLResource->SetValue(false);
    m_useMathMLResource->SetHelpText(_("Use a resource for this image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_useMathMLResource->SetToolTip(_("Use a resource for this image."));
    itemBoxSizer67->Add(m_useMathMLResource, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxArrayString m_mathmlResourceCtrlStrings;
    m_mathmlResourceCtrl = new wxComboBox( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_mathmlPage, wxSize(160, -1)), m_mathmlResourceCtrlStrings, wxCB_DROPDOWN );
    m_mathmlResourceCtrl->SetHelpText(_("An image resource in the project."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_mathmlResourceCtrl->SetToolTip(_("An image resource in the project."));
    itemBoxSizer67->Add(m_mathmlResourceCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    m_useMathMLCode = new wxRadioButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE, _("Use XML:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useMathMLCode->SetValue(true);
    m_useMathMLCode->SetHelpText(_("Use provided XML for the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        m_useMathMLCode->SetToolTip(_("Use provided XML for the image."));
    itemBoxSizer66->Add(m_useMathMLCode, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    m_mathMLSTCParentSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer66->Add(m_mathMLSTCParentSizer, 1, wxGROW, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    m_mathMLStcCtrl = new wxDrawingCodeEditorCtrl( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL, wxDefaultPosition, wxDLG_UNIT(m_mathmlPage, wxSize(67, 62)), 0 );
    m_mathMLSTCParentSizer->Add(m_mathMLStcCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer73 = new wxBoxSizer(wxVERTICAL);
    m_mathMLSTCParentSizer->Add(itemBoxSizer73, 0, wxALIGN_TOP, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    wxButton* itemButton74 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton74->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton74->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer73->Add(itemButton74, 0, wxGROW|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton75 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton75->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton75->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer73->Add(itemButton75, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton76 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton76->SetHelpText(_("Copies the image to the clipboard."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton76->SetToolTip(_("Copies the image to the clipboard."));
    itemBoxSizer73->Add(itemButton76, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton77 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE, _("Pas&te"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton77->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton77->SetToolTip(_("Pastes an image from the clipboard."));
    itemBoxSizer73->Add(itemButton77, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton78 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR, _("Clea&r"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton78->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton78->SetToolTip(_("Clears the image."));
    itemBoxSizer73->Add(itemButton78, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    itemBoxSizer73->Add(wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x, wxDLG_UNIT(m_mathmlPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton80 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW, _("&Preview"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton80->SetHelpText(_("Previews the image in a web browser."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton80->SetToolTip(_("Previews the image in a web browser."));
    itemBoxSizer73->Add(itemButton80, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton81 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton81->SetHelpText(_("Edits the image in an external application."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton81->SetToolTip(_("Edits the image in an external application."));
    itemBoxSizer73->Add(itemButton81, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton82 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE, _("Config&ure"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton82->SetHelpText(_("Configure editors for this format."));
    if (wxRichTextDrawingPropertiesPage::ShowToolTips())
        itemButton82->SetToolTip(_("Configure editors for this format."));
    itemBoxSizer73->Add(itemButton82, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_mathmlPage, _("MathML"));

    itemBoxSizer3->Add(m_notebookCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    // Set validators
    m_nameCtrl->SetValidator( wxGenericValidator(& m_info.m_name) );
    m_tagCtrl->SetValidator( wxGenericValidator(& m_info.m_tag) );
    m_altTextCtrl->SetValidator( wxGenericValidator(& m_info.m_altText) );
#if defined(__NONE__)
    m_urlCtrl->SetValidator( wxGenericValidator(& m_info.m_url) );
#endif
    m_preserveFormatCtrl->SetValidator( wxGenericValidator(& m_info.m_preserveOriginalFormat) );
    m_svgResourceCtrl->SetValidator( wxGenericValidator(& m_info.m_svgResource) );
    m_svgModeCtrl->SetValidator( wxGenericValidator(& m_info.m_svgMode) );
    m_mathmlResourceCtrl->SetValidator( wxGenericValidator(& m_info.m_mathMLResource) );
////@end wxRichTextDrawingPropertiesPage content construction

    m_tagCtrl->Append(wxT(""));
    m_tagCtrl->Append(wxT("drawing"));
    m_tagCtrl->Append(wxT("math"));
    m_tagCtrl->Append(wxT("bitmap"));
    m_tagCtrl->Append(wxT("chart"));
    m_tagCtrl->Append(wxT("symbol"));

    m_svgStcCtrl->SetDialog(this);
    m_mathMLStcCtrl->SetDialog(this);
    
    m_importButton->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextDrawingPropertiesPage::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

void wxRichTextDrawingPropertiesPage::SetBitmapStatusMessage()
{
    if (!m_info.m_imageBlock.IsOk())
    {
        m_bitmapStatusCtrl->SetLabel(wxEmptyString);
        return;
    }

    wxString msg;
    wxBitmapType bitmapType = m_info.m_imageBlock.GetImageType();
    if (bitmapType != wxBITMAP_TYPE_ANY)
    {
        wxString ext = wxImageBlock::DetermineExtension(bitmapType).Upper();
        msg += ext;
    }

    wxSize sz = m_originalBitmapSize;
    if (sz.x <= 0 && sz.y <= 0)
    {
    }
    else
    {
        if (!msg.IsEmpty())
            msg += wxT(" ");
        msg += wxString::Format(wxT("%d x %d"), (int) sz.x, (int) sz.y);
    }

    long fileSize = 0;
    if (m_info.m_imageBlock.IsOk())
        fileSize = m_info.m_imageBlock.GetDataSize();

    if (fileSize > 0)
    {
        if (!msg.IsEmpty())
            msg += wxT(" ");
        msg += wxString::Format(wxT("(%ld bytes)"), fileSize);
    }
    m_bitmapStatusCtrl->SetLabel(msg);
}

void wxRichTextDrawingPropertiesPage::PopulateBoxStyles(wxRichTextStyleSheet* sheet, const wxString& existingBoxStyleName)
{
    m_ignoreUpdates = true;
    
    m_boxStyleCtrl->Freeze();
    m_boxStyleCtrl->Clear();
    m_boxStyleCtrl->Append(_("(none)"));
    size_t i;
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        m_boxStyleCtrl->Append(sheet->GetBoxStyle(i)->GetName());
    }
    if (existingBoxStyleName.IsEmpty())
        m_boxStyleCtrl->SetSelection(0);
    else
    {
        int found = m_boxStyleCtrl->FindString(existingBoxStyleName);
        if (found == wxNOT_FOUND)
        {
            m_boxStyleCtrl->Append(existingBoxStyleName);
            m_boxStyleCtrl->SetSelection(m_boxStyleCtrl->GetCount()-1);
        }
        else
            m_boxStyleCtrl->SetSelection(found);
    }
    m_boxStyleCtrl->Thaw();

    m_ignoreUpdates = false;
}

/// Shows the file type configuration dialog
bool wxRichTextDrawingPropertiesPage::ConfigureFileType(const wxString& fileType)
{
    wxEditorCommands* cmds = wxEditorCommandManager::Get()->GetFileType(fileType);
    if (cmds)
    {
        wxString typeName = cmds->GetFileTypeName();
        wxString translatedName = wxGetTranslation(typeName);
        wxString msg(wxString::Format(_("Editors for %s:"), translatedName.c_str()));
        wxCommandEditorDialog dialog(cmds->GetEditors(), msg, wxGetTopLevelParent(this));
        //dialog.SetUseTooltips(sm_useTooltips);
        dialog.SetUICustomization(wxCommandEditorDialog::GetUICustomization());

        if (dialog.ShowModal() == wxID_OK)
            cmds->GetEditors() = dialog.GetCommands();

        return true;
    }
    else
        return false;
}

// Code to execute before the dialog hides - i.e., delete
// the wxSTC controls to avoid caret problems in wxMSW.
void wxRichTextDrawingPropertiesPage::BeforeDialogHides()
{
#ifdef __WXMSW__
    // Fixes a problem with the wxRTC caret being lost when the dialog closes
    {
        m_svgSTCParentSizer->Detach(m_svgStcCtrl);
        delete m_svgStcCtrl;
        m_svgStcCtrl = NULL;
    }
    
    {
        m_mathMLSTCParentSizer->Detach(m_mathMLStcCtrl);
        delete m_mathMLStcCtrl;
        m_mathMLStcCtrl = NULL;
    }
#endif
}

bool wxRichTextDrawingPropertiesPage::TransferDataFromWindow()
{
    if (!DoTransferDataFromWindow())
        return false;

    // This function is only called just before the parent dialog is closed,
    // so should be OK to do this workaround here.
    // NO, is called from tab switching.
    // TODO!!!
#if 0
#ifdef __WXMSW__
    // Fixes a problem with the wxRTC caret being lost when the dialog closes
    {
        m_svgSTCParentSizer->Detach(m_svgStcCtrl);
        delete m_svgStcCtrl;
        m_svgStcCtrl = NULL;
    }
    
    {
        m_mathMLSTCParentSizer->Detach(m_mathMLStcCtrl);
        delete m_mathMLStcCtrl;
        m_mathMLStcCtrl = NULL;
    }
#endif
#endif

    return true;
}

// Helper function so we can do data transfer without
// deleting the wxSTC control which the main TransferDataFromWindow does.
bool wxRichTextDrawingPropertiesPage::DoTransferDataFromWindow()
{
    if (!wxRichTextDialogPage::TransferDataFromWindow())
        return false;

    m_info.m_showImage = m_info.GetImageBlock().IsOk();

#if 0
    if (m_boxStyleCtrl->GetSelection() == 0)
    {
        m_info.m_attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
        m_info.m_attr.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
    }
    else if (m_boxStyleCtrl->GetSelection() != -1)
        m_info.m_attr.GetTextBoxAttr().SetBoxStyleName(m_boxStyleCtrl->GetStringSelection());
#endif

#if 0
    {
        wxString svgValue(m_svgStcCtrl->GetValue());
        wxMessageBox(wxString::Format(wxT("DoTransferDataFromWindow: SVG value: %s"), svgValue.c_str()));
    }
#endif

    if (1) // m_useSVGCtrl->GetValue())
    {
        if (m_useSVGResource->GetValue())
        {
            m_info.m_svgResource = m_svgResourceCtrl->GetValue();
            m_info.m_svgContent = wxEmptyString;
            m_info.m_svgTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
        }
        else
        {
            if (m_info.m_svgContent != m_svgStcCtrl->GetValue())
                m_info.m_svgTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

            m_info.m_svgContent = m_svgStcCtrl->GetValue();
            m_info.m_svgResource = wxEmptyString;
        }
        //wxMessageBox(wxString::Format(wxT("DoTransferDataFromWindow: m_info.m_svgContent: %s"), m_info.m_svgContent.c_str()));
    }
    else
    {
        m_info.m_svgContent = wxEmptyString;
        m_info.m_svgResource = wxEmptyString;
    }
    
    if (1) // m_useMathMLCtrl->GetValue())
    {
        if (m_useMathMLResource->GetValue())
        {
            m_info.m_mathMLResource = m_mathmlResourceCtrl->GetValue();
            m_info.m_mathMLContent = wxEmptyString;
        }
        else
        {
            if (m_info.m_mathMLContent != m_mathMLStcCtrl->GetValue())
                m_info.m_mathMLTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

            m_info.m_mathMLContent = m_mathMLStcCtrl->GetValue();
            m_info.m_mathMLResource = wxEmptyString;
        }
    }
    else
    {
        m_info.m_mathMLContent = wxEmptyString;
        m_info.m_mathMLResource = wxEmptyString;
    }
    
    return true;
}

bool wxRichTextDrawingPropertiesPage::TransferDataToWindow()
{
    m_svgResourceCtrl->Freeze();
    m_svgResourceCtrl->Clear();
    m_svgResourceCtrl->Append(GetResourceNames());
    m_svgResourceCtrl->Thaw();

    m_mathmlResourceCtrl->Freeze();
    m_mathmlResourceCtrl->Clear();
    m_mathmlResourceCtrl->Append(GetResourceNames());
    m_mathmlResourceCtrl->Thaw();

    if (m_richTextCtrl)
        PopulateBoxStyles(m_richTextCtrl->GetStyleSheet(), m_info.m_attr.GetTextBoxAttr().GetBoxStyleName());

    wxRichTextDialogPage::TransferDataToWindow();

    // m_useBitmapCtrl->SetValue(m_info.m_showImage && m_info.GetImageBlock().IsOk());

    if (m_info.GetImageBlock().IsOk())
    {
        wxImage image;
        if (m_info.GetImageBlock().Load(image))
        {
            m_imagePreview->SetBitmap(image);
            m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
            SetBitmapStatusMessage();
        }
    }

    //wxMessageBox(wxString::Format(wxT("TransferDataToWindow: m_info.m_svgContent: %s"), m_info.m_svgContent.c_str()));

    m_svgStcCtrl->SetLanguage(wxT("XML"), true);
    m_svgStcCtrl->SetValue(m_info.m_svgContent);
    m_svgStcCtrl->AdjustHorizontalScrolling();
    
    // m_useSVGCtrl->SetValue(!m_info.m_svgContent.IsEmpty() || !m_info.m_svgResource.IsEmpty());
    m_svgResourceCtrl->SetValue(m_info.m_svgResource);
    
    if (!m_info.m_svgResource.IsEmpty())
    {
        m_useSVGResource->SetValue(true);
        m_useSVGCode->SetValue(false);
    }
    else
    {
        m_useSVGCode->SetValue(true);
        m_useSVGResource->SetValue(false);
    }

    m_mathMLStcCtrl->SetLanguage(wxT("XML"), true);
    m_mathMLStcCtrl->SetValue(m_info.m_mathMLContent);
    m_mathMLStcCtrl->AdjustHorizontalScrolling();

    // m_useMathMLCtrl->SetValue(!m_info.m_mathMLContent.IsEmpty() || !m_info.m_mathMLResource.IsEmpty());
    m_mathmlResourceCtrl->SetValue(m_info.m_mathMLResource);

    if (!m_info.m_mathMLResource.IsEmpty())
    {
        m_useMathMLResource->SetValue(true);
        m_useMathMLCode->SetValue(false);
    }
    else
    {
        m_useMathMLCode->SetValue(true);
        m_useMathMLResource->SetValue(false);
    }

    return true;
}

// Initialize Decorative checkbox from Role property
void wxRichTextDrawingPropertiesPage::InitializeDecorative()
{
    wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPage)
    {
        m_ignoreUpdates = true;
        if (advancedPage->GetData().m_htmlPropertyData.GetProperties().FindPropertyValueString(wxT("Role")).Find(wxT("presentation")) != wxNOT_FOUND)        
            m_decorativeCtrl->SetValue(true);
        else
            m_decorativeCtrl->SetValue(false);
        m_ignoreUpdates = false;
    }
}

void wxRichTextDrawingPropertiesPage::OnIdle(wxIdleEvent& event)
{
    // Changing to this page
    wxNotebook* nb = wxDynamicCast(GetParent(), wxNotebook);
    if (nb)
    {
        int currentSel = nb->GetSelection();
        if (currentSel != m_lastSelectedPage && m_lastSelectedPage != -1)
        {
            wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(nb->GetPage(m_lastSelectedPage), wxRichTextObjectPropertiesPage);
            if (advancedPage && currentSel == 0)
            {
                // Change from advanced properties to this page, so make decorative control
                // consistent with Role change
                advancedPage->TransferDataFromWindow();
                InitializeDecorative();
            }
        }

        m_lastSelectedPage = currentSel;
    }
}

// Can we paste from the clipboard?
bool wxRichTextDrawingPropertiesPage::CanPasteFromClipboard(wxDataFormat format) const
{
    bool canPaste = false;
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(format))
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
#endif
    return canPaste;
}

bool wxRichTextDrawingPropertiesPage::ImportXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG)
{
    wxString filter;
    if (useSVG)
        filter += _("Vector Image Files (*.xml;*.svg;*.wmf)|*.xml;*.svg;*.wmf");
    else
        filter += _("XML Files (*.xml;*.mml)|*.xml;*.mml");
    filter += wxT("|");
    filter += _("All Files (*.*)|*.*");

    wxString name;

    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Import File"),            
        useSVG ? sm_lastPathSVG : sm_lastPathMathML,
        name,
        filter,
        wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    
    if (dialog.ShowModal() == wxID_CANCEL)
        return false;

    wxString path = dialog.GetPath();
    if (useSVG)
        sm_lastPathSVG = wxPathOnly(path);
    else
        sm_lastPathMathML = wxPathOnly(path);

    if (wxFileExists(path))
    {
        wxString ext = FileUtilities::GetExtension(path).Lower();
        if (ext == wxT("wmf") || ext == wxT("emf"))
        {
            wxString log;
            wxString svgFilename;
            wxString wmfToSVGConverter = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyString(wxT("WMF2SVGCommand"));
            if (!wmfToSVGConverter.IsEmpty())
            {
                bool success = wxMetaFileUtils::ConvertWMFToSVG(path, svgFilename, wmfToSVGConverter, log);
                if (!log.IsEmpty())
                    wxLogError(log);
                if (success)
                {
                    wxString text = FileUtilities::LoadTextFileIntoString(svgFilename);
                    ctrl->SetValue(text);
                    wxRemoveFile(svgFilename);
                    m_info.m_svgTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
                }
#ifdef __WXMSW__
                long vectorScale = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyLong(wxT("VectorImageImportScale"));
                if (vectorScale == 0)
                    vectorScale = 200;

                wxBitmap bitmap;
                if (wxMetaFileUtils::CreateBitmapFromMetafile(path, bitmap, vectorScale) && bitmap.Ok())
                {
                    if (m_info.m_imageBlock.IsOk())
                    {
                        int ans = wxMessageBox(_("Overwrite existing bitmap with conversion from metafile?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
                        if (ans == wxNO)
                            return success;
                    }
                    wxImage image(bitmap.ConvertToImage());
                    m_info.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                    m_imagePreview->SetBitmap(bitmap);
                    // m_useBitmapCtrl->SetValue(true);
                    m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                    m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
                    SetBitmapStatusMessage();
                }
#endif
                return success;
            }
            else
                return false;
        }
        else
        {
            wxBusyCursor busy;
            wxString text = FileUtilities::LoadTextFileIntoString(path);
            ctrl->SetValue(text);
            if (text.IsEmpty())
            {
                wxMessageBox(_("This may not be a file of the correct type. Please try a different file."), wxTheApp->GetAppName(), wxOK|wxICON_EXCLAMATION, wxGetTopLevelParent(this));
                return false;
            }
            if (useSVG)
            {
                m_info.m_svgTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

                UpdateBitmapFromSVGIfNecessary();
            }

            return true;
        }
    }

    return false;
}

bool wxRichTextDrawingPropertiesPage::ExportXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG)
{
    wxString filter;
    if (useSVG)
        filter += _("SVG files (*.svg)|*.svg");
    else
        filter += _("MathML Files (*.mml)|*.mml");
    filter += wxT("|");
    filter += _("All Files (*.*)|*.*");

    wxString name;

    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Export File"),            
        useSVG ? sm_lastPathSVG : sm_lastPathMathML,
        name,
        filter,
        wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
    
    if (dialog.ShowModal() == wxID_CANCEL)
        return false;

    wxString path = dialog.GetPath();
    if (useSVG)
        sm_lastPathSVG = wxPathOnly(path);
    else
        sm_lastPathMathML = wxPathOnly(path);

    wxBusyCursor busy;
    wxString text = ctrl->GetValue();

    if (text.Find(wxT("<?xml ")) == wxNOT_FOUND)
        text = wxString(wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n")) + text;
    
    return FileUtilities::WriteText(path, text);
}

bool wxRichTextDrawingPropertiesPage::CopyXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG)
{
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        wxBusyCursor busy;
        wxTheClipboard->Clear();

        wxString text = ctrl->GetValue();
#ifdef __WXMSW__
        text = wxTextFile::Translate(text, wxTextFileType_Dos);
#endif

        wxDataObjectComposite* compositeObject = new wxDataObjectComposite();

        if (useSVG)
            compositeObject->Add(new wxSVGDataObject(text));
        else
        {
            compositeObject->Add(new wxMathMLDataObject(text));

            if (1 == wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyLong(wxT("CopyMathMLAsText")))
                compositeObject->Add(new wxTextDataObject(text));
        }

        wxTheClipboard->SetData(compositeObject);

        wxTheClipboard->Close();
    }
    return true;
}

bool wxRichTextDrawingPropertiesPage::PasteXML(wxDrawingCodeEditorCtrl* ctrl, bool mathML)
{
    wxBusyCursor busy;
    bool hasClipboardData = false;
#ifdef __WXGTK__
    // Too expensive on wxGTK to keep testing the clipboard
    hasClipboardData = true;
#else
    hasClipboardData = CanPasteFromClipboard(wxDF_TEXT) || CanPasteFromClipboard(wxDF_UNICODETEXT) ||
                       CanPasteFromClipboard(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId())) ||
                       CanPasteFromClipboard(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId())) ||
                       CanPasteFromClipboard(wxDataFormat(wxSVGDataObject::GetSVGFormatId()))
                       ;
#endif
    if (hasClipboardData)
    {
        if (wxTheClipboard->Open())
        {
            if (mathML && wxTheClipboard->IsSupported(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId())))
            {
                wxMathMLDataObject data;
                wxTheClipboard->GetData(data);
                wxTheClipboard->Close();
                ctrl->SetValue(data.GetMathML());
            }
            else if (mathML && wxTheClipboard->IsSupported(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId())))
            {
                wxEmbeddedODTDataObject data;
                wxTheClipboard->GetData(data);
                wxTheClipboard->Close();

                if (data.GetODTData().IsOk())
                {
                    wxString mimeType = data.GetODTData().GetMimeType();
                    mimeType.Trim(true); mimeType.Trim(false);

                    if (mimeType == wxT("application/vnd.oasis.opendocument.formula"))
                    {
                        wxString text = data.GetODTData().GetContentXML();
                        ctrl->SetValue(text);
                    }
                }
            }
            else if (!mathML && wxTheClipboard->IsSupported(wxDataFormat(wxSVGDataObject::GetSVGFormatId())))
            {
                wxSVGDataObject data;
                wxTheClipboard->GetData(data);
                wxTheClipboard->Close();
                ctrl->SetValue(data.GetSVG());
                m_info.m_svgTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
            }
            else if (wxTheClipboard->IsSupported(wxDF_TEXT) || wxTheClipboard->IsSupported(wxDF_UNICODETEXT))
            {
                wxTextDataObject data;
                wxTheClipboard->GetData(data);
                wxString text(data.GetText());
                wxTheClipboard->Close();

                ctrl->SetValue(text);

                if (!mathML)
                    m_info.m_svgTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
            }
            else
                wxTheClipboard->Close();            
        }
    }

    bool pastedBitmap = false;
    if (!pastedBitmap && !m_info.m_imageBlock.IsOk() && CanPasteFromClipboard(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
    {
        wxPNGDataObject data;
        wxTheClipboard->GetData(data);
        wxTheClipboard->Close();

        if (data.GetImageBlock().IsOk())
        {
            wxBusyCursor busy;

            m_info.m_imageBlock = data.GetImageBlock();
            m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

            if (m_info.m_imageBlock.IsOk())
            {
                wxImage image;
                if (m_info.m_imageBlock.Load(image) && image.IsOk())
                {
                    wxBitmap bitmap(image);
                    if (bitmap.IsOk())
                    {
                        m_imagePreview->SetBitmap(bitmap);
                    }
                }

                m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                SetBitmapStatusMessage();

                pastedBitmap = true;                
            }
        }
    }

    // Try to paste an equivalent image
    if (!pastedBitmap && !m_info.m_imageBlock.IsOk() && CanPasteFromClipboard(wxDF_BITMAP))
    {
        if (wxTheClipboard->Open())
        {
            wxBitmapDataObject data;
            wxTheClipboard->GetData(data);
            wxTheClipboard->Close();
            if (data.GetBitmap().IsOk())
            {
                wxBitmap bitmap(data.GetBitmap());
                wxImage image(bitmap.ConvertToImage());
                if (image.IsOk())
                {
                    m_info.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                    m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

                    m_imagePreview->SetBitmap(bitmap);
                    m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                    SetBitmapStatusMessage();

                    pastedBitmap = true;
                }
            }
        }
    }
#ifdef __WXMSW__
    if (!pastedBitmap && !m_info.m_imageBlock.IsOk() && CanPasteFromClipboard(wxDF_ENHMETAFILE))
    {
        wxBitmap bitmap;
        if (wxMetaFileUtils::PasteToBitmap(bitmap))
        {
            wxBusyCursor busy;

            wxImage image(bitmap.ConvertToImage());                
            if (image.IsOk())
            {
                m_info.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

                m_imagePreview->SetBitmap(bitmap);
                m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                SetBitmapStatusMessage();
            }
        }
    }
#endif

    if (!pastedBitmap)
        UpdateBitmapFromSVGIfNecessary();

    return true;
}

// Update the PNG automatically if SVG has changed and if project options dictate
bool wxRichTextDrawingPropertiesPage::UpdateBitmapFromSVGIfNecessary()
{
    wxRichTextDrawingObjectOptions options;
    options.CopyFromApplication();

    if (options.m_dynamicallyConvertSVGToBitmap &&
        wxRichTextEditorCustomFunctionality::Get() &&
        wxRichTextEditorCustomFunctionality::Get()->HasSVGToPNGConversionCapability())
    {
        DoTransferDataFromWindow();

        if ((!(m_info.m_svgContent.IsEmpty() && m_info.m_svgResource.IsEmpty())) &&
            wxRichTextDrawingObjectTemplate::ConvertSVGToBitmap(m_info, options))
        {
            m_info.m_showImage = true;
            m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

            if (m_info.GetImageBlock().IsOk())
            {
                wxImage image;
                if (m_info.GetImageBlock().Load(image))
                {
                    m_imagePreview->SetBitmap(image);
                    m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                    SetBitmapStatusMessage();
                }
            }
            return true;
        }
    }

    return false;
}

bool wxRichTextDrawingPropertiesPage::ClearXML(wxDrawingCodeEditorCtrl* ctrl)
{
    ctrl->SetValue(wxEmptyString);
    return true;
}

bool wxRichTextDrawingPropertiesPage::UpdateImportXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return !IsReadOnly();
}

bool wxRichTextDrawingPropertiesPage::UpdateExportXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return ctrl->GetLength() > 0;
}

bool wxRichTextDrawingPropertiesPage::UpdateCopyXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return true;
}

bool wxRichTextDrawingPropertiesPage::UpdatePasteXML(wxDrawingCodeEditorCtrl* ctrl, bool mathML)
{
    return !IsReadOnly() && (CanPasteFromClipboard(wxDF_TEXT) || CanPasteFromClipboard(wxDF_UNICODETEXT)
        || (mathML && CanPasteFromClipboard(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId())))
        || (mathML && CanPasteFromClipboard(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId())))
        || (!mathML && CanPasteFromClipboard(wxDataFormat(wxSVGDataObject::GetSVGFormatId())))
        );
}

bool wxRichTextDrawingPropertiesPage::UpdateClearXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return !IsReadOnly();
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextDrawingPropertiesPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextDrawingPropertiesPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextDrawingPropertiesPage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextDrawingPropertiesPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextDrawingPropertiesPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextDrawingPropertiesPage icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogImportbitmapClick( wxCommandEvent& event )
{
    wxString filter;
    filter += _("Image Files (*.jpg;*.jpeg;*.png;*.gif;*.tiff)|*.jpg;*.jpeg;*.png;*.gif;*.tiff");
    filter += wxT("|");
    filter += _("All Files (*.*)|*.*");

    wxString name = m_info.GetName();

    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Import Image"),            
        sm_lastPathBitmap,
        name,
        filter,
        wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    
    if (dialog.ShowModal() == wxID_CANCEL)
        return;

    wxString path = dialog.GetPath();
    sm_lastPathBitmap = wxPathOnly(path);

    if (wxFileExists(path))
    {
        wxImage image(path);
        if (image.IsOk())
        {
            wxBusyCursor busy;
            
            wxImage image;
            m_info.m_imageBlock.MakeImageBlock(path, (wxBitmapType) wxImageBlock::DetermineImageType(path), image, false);
            if (!image.IsOk())
                m_info.m_imageBlock.Load(image);
            m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
            if (image.IsOk())
            {
                wxBitmap bitmap(image);
                m_imagePreview->SetBitmap(bitmap);
                // m_useBitmapCtrl->SetValue(true);
                m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                SetBitmapStatusMessage();
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogImportbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useBitmapCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogCopybitmapClick( wxCommandEvent& event )
{
    wxBusyCursor busy;
    if (m_info.m_imageBlock.IsOk())
    {
        wxImage image;
        if (m_info.m_imageBlock.Load(image))
        {
            wxBitmap bitmap = wxBitmap(image);
            if (wxTheClipboard->Open())
            {
                if (m_info.m_imageBlock.GetImageType() == wxBITMAP_TYPE_PNG)
                {
                    wxDataObjectComposite* composite = new wxDataObjectComposite;
#ifdef wxHAVE_RICHTEXT2
                    composite->Add(new wxPNGDataObject(m_info.GetImageBlock()));
#endif
                    composite->Add(new wxBitmapDataObject(bitmap));
                    wxTheClipboard->AddData(composite);
                }
                else
                    wxTheClipboard->SetData(new wxBitmapDataObject(bitmap));
                wxTheClipboard->Close();
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogCopybitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useBitmapCtrl->GetValue() */ && m_info.m_imageBlock.IsOk());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogPastebitmapClick( wxCommandEvent& event )
{
    wxBusyCursor busy;
    bool hasClipboardData = false;
#ifdef __WXGTK__
    // Too expensive on wxGTK to keep testing the clipboard
    hasClipboardData = true;
#else
    hasClipboardData = CanPasteFromClipboard(wxDF_BITMAP)
#ifdef __WXMSW__
        || CanPasteFromClipboard(wxDF_ENHMETAFILE)
#endif
        || CanPasteFromClipboard(wxDataFormat(wxPNGDataObject::GetPNGFormatId()))
        ;
#endif
    if (hasClipboardData)
    {
        if (wxTheClipboard->Open())
        {
            if (wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
            {
                wxPNGDataObject data;
                wxTheClipboard->GetData(data);
                wxTheClipboard->Close();

                if (data.GetImageBlock().IsOk())
                {
                    wxBusyCursor busy;

                    m_info.m_imageBlock = data.GetImageBlock();
                    if (m_info.m_imageBlock.IsOk())
                    {
                        m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
                        wxImage image;
                        if (m_info.m_imageBlock.Load(image) && image.IsOk())
                        {
                            m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
                            wxBitmap bitmap(image);
                            if (bitmap.IsOk())
                            {
                                m_imagePreview->SetBitmap(bitmap);
                            }
                        }

                        m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                        SetBitmapStatusMessage();
                    }
                }
            }
            else if (wxTheClipboard->IsSupported(wxDF_BITMAP))
            {
                wxBitmapDataObject data;
                wxTheClipboard->GetData(data);
                wxBitmap bitmap(data.GetBitmap());
                wxTheClipboard->Close();

                // This can fail if the bitmap isn't in the correct format; happens when pasting from Inkscape
                if (bitmap.IsOk())
                {
                    wxBusyCursor busy;

                    wxImage image(bitmap.ConvertToImage());                
                    if (image.IsOk())
                    {
                        m_info.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                        m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

                        m_imagePreview->SetBitmap(bitmap);

                        // m_useBitmapCtrl->SetValue(true);

                        m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                        SetBitmapStatusMessage();
                    }
                }
            }
#ifdef __WXMSW__
            else if (wxTheClipboard->IsSupported(wxDF_ENHMETAFILE))
            {
                wxTheClipboard->Close();

                wxBitmap bitmap;
                if (wxMetaFileUtils::PasteToBitmap(bitmap))
                {
                    wxBusyCursor busy;

                    wxImage image(bitmap.ConvertToImage());                
                    if (image.IsOk())
                    {
                        m_info.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                        m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

                        m_imagePreview->SetBitmap(bitmap);

                        // m_useBitmapCtrl->SetValue(true);

                        m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                        SetBitmapStatusMessage();
                    }

                    // This won't work because we need a WMF or placeable WMF.
                    // TODO: convert to WMF with GetWinMetaFileBits, SetMetaFileBitsEx and CopyMetaFile, then make placeable.
                    // See http://msdn.microsoft.com/en-us/library/windows/desktop/dd162982(v=vs.85).aspx
#if 0
                    wxString wmfToSVGConverter = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyString(wxT("WMF2SVGCommand"));
                    if (!wmfToSVGConverter.IsEmpty())
                    {
                        wxString svgFilename, log;
                        bool success = wxMetaFileUtils::ConvertWMFToSVG(tempFilename, svgFilename, wmfToSVGConverter, log);
                        if (!log.IsEmpty())
                            wxLogError(log);
                        if (success)
                        {
                            wxString text = FileUtilities::LoadTextFileIntoString(svgFilename);
                            if (!text.IsEmpty())
                            {
                                bool useIt = true;
                                if (!m_svgStcCtrl->GetValue().IsEmpty())
                                {
                                    // CHANGE to _() when this is working
                                    int ans = wxMessageBox(wxT("Overwrite existing SVG with conversion from metafile?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
                                    if (ans == wxNO)
                                        useIt = false;
                                }

                                if (useIt)
                                {
                                    // m_useSVGCtrl->SetValue(true);
                                    m_useSVGCode->SetValue(true);
                                    m_svgStcCtrl->SetValue(text);
                                }
                            }
                            wxRemoveFile(svgFilename);
                        }
                    }
#endif
                }
            }
#endif
            else
                wxTheClipboard->Close();            
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogPastebitmapUpdate( wxUpdateUIEvent& event )
{
    bool hasClipboardData = false;
#ifdef __WXGTK__
    // Too expensive on wxGTK to keep testing the clipboard
    hasClipboardData = true;
#else
    hasClipboardData = CanPasteFromClipboard(wxDF_BITMAP)
#ifdef __WXMSW__
        || CanPasteFromClipboard(wxDF_ENHMETAFILE)
#endif
        || CanPasteFromClipboard(wxDataFormat(wxPNGDataObject::GetPNGFormatId()))
        ;
#endif
    event.Enable(!IsReadOnly() /* && m_useBitmapCtrl->GetValue() */ && hasClipboardData);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogClearbitmapClick( wxCommandEvent& event )
{
    m_info.m_imageBlock.Clear();
    m_info.m_svgTimeStamp = wxEmptyString;

    m_imagePreview->SetBitmap(wxNullBitmap);
    m_originalBitmapSize = wxSize(-1, -1);
    SetBitmapStatusMessage();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogClearbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useBitmapCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgStctrlUpdate( wxUpdateUIEvent& event )
{
    // Disabling causes the border to double, so don't for now
    //event.Enable(m_useSVGCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlstctrlUpdate( wxUpdateUIEvent& event )
{
    // Disabling causes the border to double, so don't for now
    //event.Enable(m_useMathMLCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_NAME
 */

void wxRichTextDrawingPropertiesPage::OnUpdateName( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_ALTTEXT
 */

void wxRichTextDrawingPropertiesPage::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgImportClick( wxCommandEvent& event )
{
    ImportXML(m_svgStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateImportXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_COPY
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgCopyClick( wxCommandEvent& event )
{
    CopyXML(m_svgStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_COPY
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgCopyUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateCopyXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPasteClick( wxCommandEvent& event )
{
    PasteXML(m_svgStcCtrl);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPasteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdatePasteXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgClearClick( wxCommandEvent& event )
{
    ClearXML(m_svgStcCtrl);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgClearUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateClearXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlImportClick( wxCommandEvent& event )
{
    ImportXML(m_mathMLStcCtrl, false);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateImportXML(m_mathMLStcCtrl) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlCopyClick( wxCommandEvent& event )
{
    CopyXML(m_mathMLStcCtrl, false);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlCopyUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateCopyXML(m_svgStcCtrl) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPasteClick( wxCommandEvent& event )
{
    PasteXML(m_mathMLStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPasteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdatePasteXML(m_mathMLStcCtrl, true) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlClearClick( wxCommandEvent& event )
{
    ClearXML(m_mathMLStcCtrl);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlClearUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateClearXML(m_mathMLStcCtrl) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseSvgResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */ && m_useSVGResource->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseSvgXmlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPreviewClick( wxCommandEvent& event )
{
    DoTransferDataFromWindow();
    wxRichTextDrawingObjectTemplate::PreviewXML(m_info, wxT("svg"), wxGetTopLevelParent(this));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgPreviewUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */ && !m_useSVGResource->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPreviewClick( wxCommandEvent& event )
{
    DoTransferDataFromWindow();
    wxRichTextDrawingObjectTemplate::PreviewXML(m_info, wxT("mathml"), wxGetTopLevelParent(this));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlPreviewUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseMathmlResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_useMathMLResource->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogUseMathmlCodeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogBoxStyleSelected( wxCommandEvent& event )
{
    if (!m_ignoreUpdates)
    {
        if (GetRichTextCtrl() && GetRichTextCtrl()->GetStyleSheet())
        {
            int boxStyleCount = GetRichTextCtrl()->GetStyleSheet()->GetBoxStyleCount();
            //wxRichTextAttr attr = m_info.m_attr;
            wxRichTextSizePage* sizePage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextSizePage)), wxRichTextSizePage);
            wxRichTextBordersPage* bordersPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextBordersPage)), wxRichTextBordersPage);
            wxRichTextMarginsPage* marginsPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextMarginsPage)), wxRichTextMarginsPage);
            wxRichTextBackgroundPage* backgroundPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextBackgroundPage)), wxRichTextBackgroundPage);
            if (sizePage)
                sizePage->TransferDataFromWindow();
            if (marginsPage)
                marginsPage->TransferDataFromWindow();
            if (bordersPage)
                bordersPage->TransferDataFromWindow();
            if (backgroundPage)
                backgroundPage->TransferDataFromWindow();                    
            wxRichTextAttr attr = wxRichTextFormattingDialog::GetDialog(this)->GetAttributes();
            
            // First selection is 'none'
            int sel = event.GetSelection();
            if (sel == 0)
            {
                attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(attr);
                m_info.m_attr = attr;
                return;
            }
            
            // Must be a style
            sel --;
            if (sel == boxStyleCount)
            {
                // Is a style that wasn't in the sheet. Apply the name and do nothing else.
                attr.GetTextBoxAttr().SetBoxStyleName(m_boxStyleCtrl->GetString(sel));
                wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(attr);
                m_info.m_attr = attr;
                return;                
            }
            else
            {
                wxRichTextBoxStyleDefinition* boxDef = GetRichTextCtrl()->GetStyleSheet()->GetBoxStyle(sel);
                if (boxDef)
                {
                    wxRichTextAttr boxAttr = boxDef->GetStyleMergedWithBase(GetRichTextCtrl()->GetStyleSheet());
                    boxAttr.GetTextBoxAttr().SetBoxStyleName(boxDef->GetName());
                    wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(boxAttr);
                    m_info.m_attr = boxAttr;

                    if (sizePage)
                        sizePage->TransferDataToWindow();
                    if (marginsPage)
                        marginsPage->TransferDataToWindow();
                    if (bordersPage)
                    {
                        bordersPage->TransferDataToWindow();
                        //bordersPage->UpdateSyncControls();
                    }
                    if (backgroundPage)
                        backgroundPage->TransferDataToWindow();                    
                }
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogBoxStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

#if 0
/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextDrawingPropertiesPage::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, wxGetTopLevelParent(this));
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextDrawingPropertiesPage::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}
#endif

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgEditClick( wxCommandEvent& event )
{
    wxString tempFolder = FileUtilities::GetTempDirectory();
    wxString filename;
    int i = 1;
    do
    {
        filename = tempFolder + wxFILE_SEP_PATH + wxString::Format(wxT("image%d.svg"), i);
        i ++;
    } while (wxFileExists(filename));
    
    {
        wxBusyCursor busy;
        if (!FileUtilities::WriteText(filename, m_svgStcCtrl->GetValue()))
            return;
    }

    if (wxRichTextDrawingObjectTemplate::EditFile(filename, wxT("SVG files"), wxGetTopLevelParent(this)))
    {
        wxBusyCursor busy;
        wxString text = FileUtilities::LoadTextFileIntoString(filename);
        wxRemoveFile(filename);
        m_info.m_svgTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
        m_svgStcCtrl->SetValue(text);

        UpdateBitmapFromSVGIfNecessary();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !m_useSVGResource->GetValue() /* && m_svgStcCtrl->GetLength() > 0 */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlEditClick( wxCommandEvent& event )
{
    wxString tempFolder = FileUtilities::GetTempDirectory();
    wxString filename;
    int i = 1;
    do
    {
        filename = tempFolder + wxFILE_SEP_PATH + wxString::Format(wxT("mathml%d.mml"), i);
        i ++;
    } while (wxFileExists(filename));
    
    {
        wxBusyCursor busy;
        if (!FileUtilities::WriteText(filename, m_mathMLStcCtrl->GetValue()))
            return;
    }

    if (wxRichTextDrawingObjectTemplate::EditFile(filename, wxT("MathML files"), wxGetTopLevelParent(this)))
    {
        wxBusyCursor busy;
        wxString text = FileUtilities::LoadTextFileIntoString(filename);
        wxRemoveFile(filename);
        m_mathMLStcCtrl->SetValue(text);                    
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !m_useMathMLResource->GetValue() /* && m_mathMLStcCtrl->GetLength() > 0 */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogEditbitmapClick( wxCommandEvent& event )
{
    wxBitmapType bitmapType = m_info.m_imageBlock.GetImageType();
    wxString ext = wxImageBlock::DetermineExtension(bitmapType);
    if (ext.IsEmpty())
        ext = wxT("png");
    wxString tempFolder = FileUtilities::GetTempDirectory();
    wxString filename;
    int i = 1;
    do
    {
        filename = tempFolder + wxFILE_SEP_PATH + wxString::Format(wxT("image%d.%s"), i, ext.c_str());
        i ++;
    } while (wxFileExists(filename));
    
    {
        wxBusyCursor busy;
        if (!m_info.m_imageBlock.Write(filename))
            return;
    }

    if (wxRichTextDrawingObjectTemplate::EditFile(filename, wxT("Image files"), wxGetTopLevelParent(this)))
    {
        if (wxFileExists(filename))
        {
            wxBusyCursor busy;

            wxImage image;
            m_info.m_imageBlock.MakeImageBlock(filename, bitmapType, image, false);
            m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

            if (!image.IsOk())
                m_info.m_imageBlock.Load(image);
            if (image.IsOk())
            {
                wxBitmap bitmap(image);
                m_imagePreview->SetBitmap(bitmap);
                m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                SetBitmapStatusMessage();
            }
        }
        wxRemoveFile(filename);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogEditbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_info.m_imageBlock.IsOk());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogConfigurebitmapClick( wxCommandEvent& event )
{
    ConfigureFileType(wxT("Image files"));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogConfigurebitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgConfigureClick( wxCommandEvent& event )
{
    ConfigureFileType(wxT("SVG files"));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgConfigureUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlConfigureClick( wxCommandEvent& event )
{
    ConfigureFileType(wxT("MathML files"));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlConfigureUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogExportbitmapClick( wxCommandEvent& event )
{
    if (!m_info.m_imageBlock.IsOk())
        return;
    
    wxBitmapType bitmapType = m_info.m_imageBlock.GetImageType();

    wxString filter;
    filter += _("JPEG Files (*.jpg)|*.jpg;*.jpeg");
    filter += wxT("|");
    filter += _("PNG Files (*.png)|*.png");
    filter += wxT("|");
    filter += _("GIF Files (*.gif)|*.gif");
    filter += wxT("|");
    filter += _("TIFF Files (*.tiff)|*.tiff;*.tif");
    filter += wxT("|");
    filter += _("All Files (*.*)|*.*");

    int filterIdx = 0;

    if (bitmapType == wxBITMAP_TYPE_JPEG)
        filterIdx = 0;
    else if (bitmapType == wxBITMAP_TYPE_PNG)
        filterIdx = 1;
    else if (bitmapType == wxBITMAP_TYPE_GIF)
        filterIdx = 2;
    else if (bitmapType == wxBITMAP_TYPE_TIF)
        filterIdx = 3;

    wxString name = m_info.GetName();

    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Export Image"),            
        sm_lastPathBitmap,
        name,
        filter,
        wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    dialog.SetFilterIndex(filterIdx);
    
    if (dialog.ShowModal() == wxID_CANCEL)
        return;

    wxString path = dialog.GetPath();
    sm_lastPathBitmap = wxPathOnly(path);

    wxString ext = FileUtilities::GetExtension(path);
    if (ext.IsEmpty())
    {
        if (dialog.GetFilterIndex() == 0)
            ext = wxT("jpg");
        else if (dialog.GetFilterIndex() == 1)
            ext = wxT("png");
        else if (dialog.GetFilterIndex() == 2)
            ext = wxT("gif");
        else if (dialog.GetFilterIndex() == 3)
            ext = wxT("tif");
        else
            ext = wxT("jpg");
        path += wxT(".");
        path += ext;
    }

    wxBusyCursor busy;

    int imageType = wxImageBlock::DetermineImageType(path);
    if (imageType == bitmapType)
        m_info.m_imageBlock.Write(path);
    else
    {
        if (imageType == wxBITMAP_TYPE_GIF)
        {
            wxMessageBox(_("Sorry, could not convert the image to GIF."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return;
        }

        wxImage image;
        if (m_info.m_imageBlock.Load(image))
        {
            // TODO: quality
            image.SaveFile(path, (wxBitmapType) imageType);
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogExportbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_info.m_imageBlock.IsOk());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgExportClick( wxCommandEvent& event )
{
    ExportXML(m_svgStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogSvgExportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateExportXML(m_svgStcCtrl) && !m_useSVGResource->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlExportClick( wxCommandEvent& event )
{
    ExportXML(m_mathMLStcCtrl, false);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMathmlExportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateExportXML(m_mathMLStcCtrl) && !m_useMathMLResource->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMakeSvgClick( wxCommandEvent& event )
{
    if (!wxRichTextEditorCustomFunctionality::Get() || !wxRichTextEditorCustomFunctionality::Get()->HasSVGToPNGConversionCapability())
        return;

    DoTransferDataFromWindow();
    
    wxString content;
    if (!m_info.m_svgResource.IsEmpty())
        content = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(m_info.m_svgResource);
    else
        content = m_info.m_svgContent;

    if (!content.IsEmpty())
    {
        wxString rootName;
        if (!m_info.GetSVGResource().IsEmpty())
        {
            rootName = m_info.GetSVGResource();
            if (rootName.Find(wxT("\\")) != wxNOT_FOUND || rootName.Find(wxT("/")) != wxNOT_FOUND)
                rootName = wxFileNameFromPath(rootName);
        }
        if (rootName.IsEmpty() && !m_info.GetName().IsEmpty())
            rootName = m_info.GetName();
        if (rootName.IsEmpty())
            rootName = wxT("image");
        if (rootName.Find(wxT(".")) != wxNOT_FOUND)
            FileUtilities::StripExtension(rootName);

        wxString inputFilename(rootName + wxT(".svg"));
        wxString outputFilename(rootName + wxT(".png"));

        wxString fullInputFilename(FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), inputFilename));
        wxString fullOutputFilename(FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), outputFilename));

        FileUtilities::WriteText(fullInputFilename, content);

        wxString err;
        bool success = wxRichTextEditorCustomFunctionality::Get()->ConvertSVGToPNG(fullInputFilename, fullOutputFilename, wxDefaultSize, this, err);

        if (success)
        {
            // Read in the PNG file
            if (wxFileExists(fullOutputFilename))
            {
                wxImage image;
                if (m_info.GetImageBlock().MakeImageBlock(fullOutputFilename, wxBITMAP_TYPE_PNG, image, false))
                {
                    m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

                    if (m_info.GetImageBlock().IsOk())
                    {
                        wxImage image;
                        if (m_info.GetImageBlock().Load(image))
                        {
                            m_imagePreview->SetBitmap(image);
                            m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                            SetBitmapStatusMessage();

                            // Switch to the bitmap page
                            m_notebookCtrl->SetSelection(1);
                        }
                    }
                }
            }
        }
        else
        {
            wxLogError(_("Sorry, failed to convert the SVG image."));
        }

        if (wxFileExists(fullInputFilename))
            wxRemoveFile(fullInputFilename);
        if (wxFileExists(fullOutputFilename))
            wxRemoveFile(fullOutputFilename);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MAKE_SVG
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogMakeSvgUpdate( wxUpdateUIEvent& event )
{
    bool hasContent = (m_useSVGResource->GetValue() && !m_svgResourceCtrl->GetValue().IsEmpty()) ||
                      (!m_useSVGResource->GetValue() && !m_svgStcCtrl->GetValue().IsEmpty());

    event.Enable(wxRichTextEditorCustomFunctionality::Get() &&
                 wxRichTextEditorCustomFunctionality::Get()->HasSVGToPNGConversionCapability() &&
                 hasContent);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
 */

void wxRichTextDrawingPropertiesPage::OnRichtextpicturepropertiesResampleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_info.m_imageBlock.IsOk());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
 */

void wxRichTextDrawingPropertiesPage::OnRichtextpicturepropertiesResampleClick( wxCommandEvent& event )
{
    if (m_info.m_imageBlock.IsOk())
    {
        wxImage image;
        if (m_info.m_imageBlock.Load(image) && image.IsOk())
        {
            wxSize sz = wxSize(image.GetWidth(), image.GetHeight());
            if (sz.x == -1 && sz.y == -1)
                sz = wxSize(0, 0);

            wxRichTextResampleDialogInfo info;
            info.m_width = sz.x;
            info.m_height = sz.y;
            info.m_imageType = m_info.m_imageBlock.GetImageType();

            wxRichTextResampleImageDialog dialog(wxGetTopLevelParent(this));
            dialog.SetInfo(info);

            if (dialog.ShowModal() == wxID_OK && !(info == dialog.GetInfo()))
            {
                wxRichTextResampleDialogInfo newInfo = dialog.GetInfo();

                bool success = true;

                if ((info.m_width != newInfo.m_width || info.m_height != newInfo.m_height) && info.m_width > 0 && info.m_height > 0)
                {
                    wxBusyCursor busy;

                    int maxWidthForOptimization = 1000;
                    if (info.m_width < maxWidthForOptimization)
                    {
                        image.Rescale(2*image.GetWidth(), 2*image.GetHeight(), wxIMAGE_QUALITY_HIGH);
                        image.Rescale(newInfo.m_width, newInfo.m_height, wxIMAGE_QUALITY_HIGH);
                    }
                    else
                        image.Rescale(newInfo.m_width, newInfo.m_height, wxIMAGE_QUALITY_HIGH);

                    if (!image.IsOk())
                        success = false;
                }

                if (success)
                {
                    wxBusyCursor busy;

                    wxRichTextImageBlock imageBlock;

                    if (imageBlock.MakeImageBlock(image, (wxBitmapType) newInfo.m_imageType, newInfo.m_quality) && imageBlock.IsOk())
                    {
                        m_info.m_imageBlock = imageBlock;
                        m_info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();
                        wxBitmap bitmap(image);
                        if (bitmap.IsOk())
                            m_imagePreview->SetBitmap(bitmap);

                        m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                        SetBitmapStatusMessage();
                    }
                    else
                        success = false;
                }

                if (!success)
                {
                    wxMessageBox(_("Sorry, image resampling failed."), wxTheApp->GetAppName(), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
                }
            }
        }
    }
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_DECORATIVE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogDecorativeClick( wxCommandEvent& event )
{
    wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPage && !m_ignoreUpdates)
    {
        bool isChecked = event.IsChecked();
        advancedPage->TransferDataFromWindow();
        if (isChecked)
            advancedPage->GetData().m_htmlPropertyData.GetProperties().SetProperty(wxT("Role"), wxString(wxT("presentation")));
        else
            advancedPage->GetData().m_htmlPropertyData.GetProperties().SetProperty(wxT("Role"), wxString());
        advancedPage->TransferDataToWindow();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_DECORATIVE
 */

void wxRichTextDrawingPropertiesPage::OnDrawingpropertiesdialogDecorativeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_info.m_imageBlock.IsOk());
}

#endif
    // USE_DRAWING_PROPERTIES_PAGE

#endif
    // wxHAVE_RICHTEXT2

