/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdrawingpropertiesdialog.cpp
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

#include "richtextutils/richtextdrawingpropertiesdialog.h"

#if !USE_DRAWING_PROPERTIES_PAGE

#include "wx/textfile.h"
#include "wx/wfstream.h"

#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextpicturepage.h"
#include "richtextutils/richtextobjpropertiespage.h"

#include "imageutils/imageblock.h"
#include "datautils/datautils.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
#include "commandeditor/commandeditor.h"
#include "commandeditor/commandeditordialog.h"
#include "uiutils/buttonsizer_replace.h"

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
 * wxRichTextDrawingPropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextDrawingPropertiesDialog, wxDialog )

/*
 * wxRichTextDrawingPropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextDrawingPropertiesDialog, wxDialog )

////@begin wxRichTextDrawingPropertiesDialog event table entries
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogImportbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogImportbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogExportbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogExportbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogCopybitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogCopybitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogPastebitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogPastebitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogClearbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogClearbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogEditbitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogEditbitmapUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogConfigurebitmapClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogConfigurebitmapUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseSvgResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseSvgXmlUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgStctrlUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgImportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgImportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgExportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgExportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_COPY, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgCopyClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_COPY, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgCopyUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPasteClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPasteUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgClearClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgClearUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPreviewClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPreviewUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgEditClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgEditUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgConfigureClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgConfigureUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseMathmlResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlResourceUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseMathmlCodeUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlstctrlUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlImportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlImportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlExportClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlExportUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlCopyClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlCopyUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPasteClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPasteUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlClearClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlClearUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPreviewClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPreviewUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlEditClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlEditUpdate )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlConfigureClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlConfigureUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_NAME, wxRichTextDrawingPropertiesDialog::OnUpdateName )
    EVT_COMBOBOX( ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogBoxStyleSelected )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogBoxStyleUpdate )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_ALTTEXT, wxRichTextDrawingPropertiesDialog::OnUpdateEnableIfWritable )
#if defined(__NONE__)
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_URL, wxRichTextDrawingPropertiesDialog::OnUpdateEnableIfWritable )
#endif

    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT, wxRichTextDrawingPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_BUTTON( ID_DRAWINGPROPERTIESDIALOG_SETATTRIBUTES, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSetattributesClick )
    EVT_UPDATE_UI( ID_DRAWINGPROPERTIESDIALOG_SETATTRIBUTES, wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSetattributesUpdate )
    EVT_BUTTON( wxID_OK, wxRichTextDrawingPropertiesDialog::OnOkClick )
    EVT_BUTTON( wxID_CANCEL, wxRichTextDrawingPropertiesDialog::OnCancelClick )
    EVT_BUTTON( wxID_HELP, wxRichTextDrawingPropertiesDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextDrawingPropertiesDialog::OnHelpUpdate )
////@end wxRichTextDrawingPropertiesDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextDrawingPropertiesDialog::sm_uiCustomization = NULL;
long               wxRichTextDrawingPropertiesDialog::sm_helpId = -1;
//wxRichTextSpecialObjectTemplates* wxRichTextDrawingPropertiesDialog::sm_templates = NULL;
wxCodeEditorSettings* wxRichTextDrawingPropertiesDialog::sm_codeEditorSettings = NULL;
wxSize              wxRichTextDrawingPropertiesDialog::sm_savedSize = wxDefaultSize;
wxString            wxRichTextDrawingPropertiesDialog::sm_lastPathSVG;
wxString            wxRichTextDrawingPropertiesDialog::sm_lastPathBitmap;
wxString            wxRichTextDrawingPropertiesDialog::sm_lastPathMathML;

/*
 * wxRichTextDrawingPropertiesDialog constructors
 */

wxRichTextDrawingPropertiesDialog::wxRichTextDrawingPropertiesDialog()
{
    Init();
}

wxRichTextDrawingPropertiesDialog::wxRichTextDrawingPropertiesDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextMathPropertiesDialog creator
 */

bool wxRichTextDrawingPropertiesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////!!@begin wxRichTextDrawingPropertiesDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    wxSize sz = GetSize();
    if (sm_savedSize != wxDefaultSize && sm_savedSize.x >= sz.x && sm_savedSize.y >= sz.y)
        SetSize(sm_savedSize);
    Centre();
////!!@end wxRichTextDrawingPropertiesDialog creation
    return true;
}

/*
 * wxRichTextDrawingPropertiesDialog destructor
 */

wxRichTextDrawingPropertiesDialog::~wxRichTextDrawingPropertiesDialog()
{
////@begin wxRichTextDrawingPropertiesDialog destruction
////@end wxRichTextDrawingPropertiesDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextDrawingPropertiesDialog::Init()
{
    m_ignoreUpdates = false;
    m_readOnly = false;
    m_richTextCtrl = NULL;
    
////@begin wxRichTextDrawingPropertiesDialog member initialisation
    m_notebookCtrl = NULL;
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
    m_drawingPage = NULL;
    m_flexGridSizer = NULL;
    m_nameCtrl = NULL;
    m_tagCtrl = NULL;
    m_boxStyleLabel = NULL;
    m_boxStyleCtrl = NULL;
    m_altTextCtrl = NULL;
#if defined(__NONE__)
    m_urlCtrl = NULL;
#endif
    m_preserveFormatCtrl = NULL;
////@end wxRichTextDrawingPropertiesDialog member initialisation
}


/*
 * Control creation for wxRichTextMathPropertiesDialog
 */

void wxRichTextDrawingPropertiesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextDrawingPropertiesDialog content construction
    wxRichTextDrawingPropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_notebookCtrl = new wxNotebook( itemDialog1, ID_DRAWINGPROPERTIESDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    m_bitmapPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_BITMAPPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    m_bitmapPage->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 1, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer8, 1, wxGROW, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    m_imagePreview = new wxImageViewer( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_BITMAP_PREVIEW, wxDefaultPosition, wxDLG_UNIT(m_bitmapPage, wxSize(280, 215)), wxNO_BORDER|wxTAB_TRAVERSAL );
    itemBoxSizer8->Add(m_imagePreview, 1, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer10, 0, wxALIGN_TOP, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    m_importButton = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    m_importButton->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_importButton->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer10->Add(m_importButton, 0, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer10->Add(itemButton12, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Copies the image to the clipboard."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Copies the image to the clipboard."));
    itemBoxSizer10->Add(itemButton13, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP, _("Pas&te"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Pastes an image from the clipboard."));
    itemBoxSizer10->Add(itemButton14, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP, _("Clea&r"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Clears the image."));
    itemBoxSizer10->Add(itemButton15, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    itemBoxSizer10->Add(wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x, wxDLG_UNIT(m_bitmapPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxButton* itemButton17 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Edits the image in an external application."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Edits the image in an external application."));
    itemBoxSizer10->Add(itemButton17, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer10->Add(itemBoxSizer18, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);
    wxButton* itemButton19 = new wxButton( m_bitmapPage, ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP, _("Config&ure"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Configure editors for this format."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Configure editors for this format."));
    itemBoxSizer18->Add(itemButton19, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    m_bitmapStatusCtrl = new wxStaticText( m_bitmapPage, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(m_bitmapStatusCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(m_bitmapPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_bitmapPage, _("Bitmap"));

    m_svgPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_SVGPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_svgPage->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_svgPage->SetToolTip(_("Clears the image."));
    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    m_svgPage->SetSizer(itemBoxSizer22);

    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer22->Add(itemBoxSizer23, 1, wxGROW|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer23->Add(itemBoxSizer24, 0, wxGROW, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    m_useSVGResource = new wxRadioButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE, _("Use resource:"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_useSVGResource->SetValue(false);
    m_useSVGResource->SetHelpText(_("Use a resource for this image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_useSVGResource->SetToolTip(_("Use a resource for this image."));
    itemBoxSizer24->Add(m_useSVGResource, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxArrayString m_svgResourceCtrlStrings;
    m_svgResourceCtrl = new wxComboBox( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_svgPage, wxSize(160, -1)), m_svgResourceCtrlStrings, wxCB_DROPDOWN );
    m_svgResourceCtrl->SetHelpText(_("An image resource in the project."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_svgResourceCtrl->SetToolTip(_("An image resource in the project."));
    itemBoxSizer24->Add(m_svgResourceCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    m_useSVGCode = new wxRadioButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML, _("Use XML:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useSVGCode->SetValue(true);
    m_useSVGCode->SetHelpText(_("Use provided XML for the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_useSVGCode->SetToolTip(_("Use provided XML for the image."));
    itemBoxSizer23->Add(m_useSVGCode, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    m_svgSTCParentSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer23->Add(m_svgSTCParentSizer, 1, wxGROW, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    m_svgStcCtrl = new wxDrawingCodeEditorCtrl( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL, wxDefaultPosition, wxDLG_UNIT(m_svgPage, wxSize(67, 62)), 0 );
    m_svgSTCParentSizer->Add(m_svgStcCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxVERTICAL);
    m_svgSTCParentSizer->Add(itemBoxSizer30, 0, wxALIGN_TOP, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    wxButton* itemButton31 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton31->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer30->Add(itemButton31, 0, wxGROW|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton32 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton32->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer30->Add(itemButton32, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton33 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_COPY, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton33->SetHelpText(_("Copies the image to the clipboard."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton33->SetToolTip(_("Copies the image to the clipboard."));
    itemBoxSizer30->Add(itemButton33, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton34 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE, _("Pas&te"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton34->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton34->SetToolTip(_("Pastes an image from the clipboard."));
    itemBoxSizer30->Add(itemButton34, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton35 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR, _("Clea&r"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton35->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton35->SetToolTip(_("Clears the image."));
    itemBoxSizer30->Add(itemButton35, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    itemBoxSizer30->Add(wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x, wxDLG_UNIT(m_svgPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton37 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW, _("&Preview"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton37->SetHelpText(_("Previews the image in a web browser."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton37->SetToolTip(_("Previews the image in a web browser."));
    itemBoxSizer30->Add(itemButton37, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton38 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton38->SetHelpText(_("Edits the image in an external application."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton38->SetToolTip(_("Edits the image in an external application."));
    itemBoxSizer30->Add(itemButton38, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxButton* itemButton39 = new wxButton( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE, _("Config&ure"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton39->SetHelpText(_("Configure editors for this format."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton39->SetToolTip(_("Configure editors for this format."));
    itemBoxSizer30->Add(itemButton39, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer40 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer23->Add(itemBoxSizer40, 0, wxGROW, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText41 = new wxStaticText( m_svgPage, wxID_STATIC, _("&Method:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer40->Add(itemStaticText41, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    wxArrayString m_svgModeCtrlStrings;
    m_svgModeCtrlStrings.Add(_("Default"));
    m_svgModeCtrlStrings.Add(_("Inline"));
    m_svgModeCtrlStrings.Add(_("Image"));
    m_svgModeCtrlStrings.Add(_("Object"));
    m_svgModeCtrlStrings.Add(_("Embed"));
    m_svgModeCtrl = new wxChoice( m_svgPage, ID_DRAWINGPROPERTIESDIALOG_SVG_MODE, wxDefaultPosition, wxDefaultSize, m_svgModeCtrlStrings, 0 );
    m_svgModeCtrl->SetStringSelection(_("Default"));
    m_svgModeCtrl->SetHelpText(_("How to generate code for the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_svgModeCtrl->SetToolTip(_("How to generate code for the image."));
    itemBoxSizer40->Add(m_svgModeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_svgPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_svgPage, _("SVG"));

    m_mathmlPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_MATHMLPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_mathmlPage->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_mathmlPage->SetToolTip(_("Pastes an image from the clipboard."));
    wxBoxSizer* itemBoxSizer44 = new wxBoxSizer(wxVERTICAL);
    m_mathmlPage->SetSizer(itemBoxSizer44);

    wxBoxSizer* itemBoxSizer45 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer44->Add(itemBoxSizer45, 1, wxGROW|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer46 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer45->Add(itemBoxSizer46, 0, wxGROW, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    m_useMathMLResource = new wxRadioButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE, _("Use resource:"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_useMathMLResource->SetValue(false);
    m_useMathMLResource->SetHelpText(_("Use a resource for this image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_useMathMLResource->SetToolTip(_("Use a resource for this image."));
    itemBoxSizer46->Add(m_useMathMLResource, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxArrayString m_mathmlResourceCtrlStrings;
    m_mathmlResourceCtrl = new wxComboBox( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_mathmlPage, wxSize(160, -1)), m_mathmlResourceCtrlStrings, wxCB_DROPDOWN );
    m_mathmlResourceCtrl->SetHelpText(_("An image resource in the project."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_mathmlResourceCtrl->SetToolTip(_("An image resource in the project."));
    itemBoxSizer46->Add(m_mathmlResourceCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    m_useMathMLCode = new wxRadioButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE, _("Use XML:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useMathMLCode->SetValue(true);
    m_useMathMLCode->SetHelpText(_("Use provided XML for the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_useMathMLCode->SetToolTip(_("Use provided XML for the image."));
    itemBoxSizer45->Add(m_useMathMLCode, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    m_mathMLSTCParentSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer45->Add(m_mathMLSTCParentSizer, 1, wxGROW, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    m_mathMLStcCtrl = new wxDrawingCodeEditorCtrl( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL, wxDefaultPosition, wxDLG_UNIT(m_mathmlPage, wxSize(67, 62)), 0 );
    m_mathMLSTCParentSizer->Add(m_mathMLStcCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer52 = new wxBoxSizer(wxVERTICAL);
    m_mathMLSTCParentSizer->Add(itemBoxSizer52, 0, wxALIGN_TOP, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);
    wxButton* itemButton53 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton53->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton53->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer52->Add(itemButton53, 0, wxGROW|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton54 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton54->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton54->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer52->Add(itemButton54, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton55 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton55->SetHelpText(_("Copies the image to the clipboard."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton55->SetToolTip(_("Copies the image to the clipboard."));
    itemBoxSizer52->Add(itemButton55, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton56 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE, _("Pas&te"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton56->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton56->SetToolTip(_("Pastes an image from the clipboard."));
    itemBoxSizer52->Add(itemButton56, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton57 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR, _("Clea&r"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton57->SetHelpText(_("Clears the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton57->SetToolTip(_("Clears the image."));
    itemBoxSizer52->Add(itemButton57, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    itemBoxSizer52->Add(wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x, wxDLG_UNIT(m_mathmlPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton59 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW, _("&Preview"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton59->SetHelpText(_("Previews the image in a web browser."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton59->SetToolTip(_("Previews the image in a web browser."));
    itemBoxSizer52->Add(itemButton59, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton60 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton60->SetHelpText(_("Edits the image in an external application."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton60->SetToolTip(_("Edits the image in an external application."));
    itemBoxSizer52->Add(itemButton60, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    wxButton* itemButton61 = new wxButton( m_mathmlPage, ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE, _("Config&ure"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton61->SetHelpText(_("Configure editors for this format."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton61->SetToolTip(_("Configure editors for this format."));
    itemBoxSizer52->Add(itemButton61, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_mathmlPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_mathmlPage, _("MathML"));

    m_drawingPage = new wxPanel( m_notebookCtrl, ID_DRAWINGPROPERTIESDIALOG_DRAWINGPAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer63 = new wxBoxSizer(wxVERTICAL);
    m_drawingPage->SetSizer(itemBoxSizer63);

    wxBoxSizer* itemBoxSizer64 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer63->Add(itemBoxSizer64, 1, wxGROW|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer65 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer64->Add(itemBoxSizer65, 0, wxGROW, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText66 = new wxStaticText( m_drawingPage, wxID_STATIC, _("Drawing properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText66->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer65->Add(itemStaticText66, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine67 = new wxStaticLine( m_drawingPage, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer65->Add(itemStaticLine67, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer64->Add(m_flexGridSizer, 0, wxGROW, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText69 = new wxStaticText( m_drawingPage, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText69, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), 0 );
    m_nameCtrl->SetHelpText(_("Optional unique name to eliminate duplicate images."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_nameCtrl->SetToolTip(_("Optional unique name to eliminate duplicate images."));
    m_flexGridSizer->Add(m_nameCtrl, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText71 = new wxStaticText( m_drawingPage, wxID_STATIC, _("&Tag:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText71, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxArrayString m_tagCtrlStrings;
    m_tagCtrl = new wxComboBox( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_TAG, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), m_tagCtrlStrings, wxCB_DROPDOWN );
    m_tagCtrl->SetHelpText(_("A user-defined tag for identifying types of drawing."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_tagCtrl->SetToolTip(_("A user-defined tag for identifying types of drawing."));
    m_flexGridSizer->Add(m_tagCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_boxStyleLabel = new wxStaticText( m_drawingPage, wxID_STATIC, _("Box &style:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_boxStyleLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxArrayString m_boxStyleCtrlStrings;
    m_boxStyleCtrl = new wxComboBox( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), m_boxStyleCtrlStrings, wxCB_READONLY );
    m_boxStyleCtrl->SetHelpText(_("An optional box style name."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_boxStyleCtrl->SetToolTip(_("An optional box style name."));
    m_flexGridSizer->Add(m_boxStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText75 = new wxStaticText( m_drawingPage, wxID_STATIC, _("A&lternative text:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText75, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_altTextCtrl = new wxTextCtrl( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_ALTTEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, 28)), wxTE_MULTILINE|wxTE_RICH );
    m_altTextCtrl->SetHelpText(_("Optional alternative text for the image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_altTextCtrl->SetToolTip(_("Optional alternative text for the image."));
    m_flexGridSizer->Add(m_altTextCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

#if defined(__NONE__)
    wxStaticText* itemStaticText77 = new wxStaticText( m_drawingPage, wxID_STATIC, _("&URL:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText77, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
#endif

#if defined(__NONE__)
    m_urlCtrl = new wxTextCtrl( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_URL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_drawingPage, wxSize(173, -1)), 0 );
    m_urlCtrl->SetHelpText(_("Optional link from this image."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_urlCtrl->SetToolTip(_("Optional link from this image."));
    m_flexGridSizer->Add(m_urlCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
#endif

    m_flexGridSizer->Add(wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x, wxDLG_UNIT(m_drawingPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_preserveFormatCtrl = new wxCheckBox( m_drawingPage, ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT, _("&Preserve original format"), wxDefaultPosition, wxDefaultSize, 0 );
    m_preserveFormatCtrl->SetValue(false);
    m_preserveFormatCtrl->SetHelpText(_("Check to prevent conversion of this image to JPEG."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        m_preserveFormatCtrl->SetToolTip(_("Check to prevent conversion of this image to JPEG."));
    m_flexGridSizer->Add(m_preserveFormatCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer->Add(wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x, wxDLG_UNIT(m_drawingPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer->Add(wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x, wxDLG_UNIT(m_drawingPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer->Add(wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x, wxDLG_UNIT(m_drawingPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer84 = new wxBoxSizer(wxVERTICAL);
    m_flexGridSizer->Add(itemBoxSizer84, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);
    wxButton* itemButton85 = new wxButton( m_drawingPage, ID_DRAWINGPROPERTIESDIALOG_SETATTRIBUTES, _("Set Further &Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton85->SetHelpText(_("Sets further image attributes."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton85->SetToolTip(_("Sets further image attributes."));
    itemBoxSizer84->Add(itemButton85, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText86 = new wxStaticText( m_drawingPage, wxID_STATIC, _("Set size, border, margin and other properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText86->Wrap(wxDLG_UNIT(m_drawingPage, wxSize(187, -1)).x);
    itemBoxSizer84->Add(itemStaticText86, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_drawingPage, wxSize(3, -1)).x);

    m_flexGridSizer->AddGrowableCol(1);

    m_notebookCtrl->AddPage(m_drawingPage, _("Properties"));

    itemBoxSizer3->Add(m_notebookCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer87 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer87, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton88 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton88->SetHelpText(_("Confirms your changes."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton88->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer87->AddButton(itemButton88);

    wxButton* itemButton89 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton89->SetHelpText(_("Cancels your changes."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton89->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer87->AddButton(itemButton89);

    wxButton* itemButton90 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton90->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextDrawingPropertiesDialog::ShowToolTips())
        itemButton90->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer87->AddButton(itemButton90);

    itemStdDialogButtonSizer87->Realize();

    // Set validators
    m_svgResourceCtrl->SetValidator( wxGenericValidator(& m_info.m_svgResource) );
    m_svgModeCtrl->SetValidator( wxGenericValidator(& m_info.m_svgMode) );
    m_mathmlResourceCtrl->SetValidator( wxGenericValidator(& m_info.m_mathMLResource) );
    m_nameCtrl->SetValidator( wxGenericValidator(& m_info.m_name) );
    m_tagCtrl->SetValidator( wxGenericValidator(& m_info.m_tag) );
    m_altTextCtrl->SetValidator( wxGenericValidator(& m_info.m_altText) );
#if defined(__NONE__)
    m_urlCtrl->SetValidator( wxGenericValidator(& m_info.m_url) );
#endif
    m_preserveFormatCtrl->SetValidator( wxGenericValidator(& m_info.m_preserveOriginalFormat) );
////@end wxRichTextDrawingPropertiesDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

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

bool wxRichTextDrawingPropertiesDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

void wxRichTextDrawingPropertiesDialog::SetBitmapStatusMessage()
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

void wxRichTextDrawingPropertiesDialog::PopulateBoxStyles(wxRichTextStyleSheet* sheet, const wxString& existingBoxStyleName)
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

void wxRichTextDrawingPropertiesDialog::EndModal(int retCode)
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

    wxDialog::EndModal(retCode);
}

/// Shows the file type configuration dialog
bool wxRichTextDrawingPropertiesDialog::ConfigureFileType(const wxString& fileType)
{
    wxEditorCommands* cmds = wxEditorCommandManager::Get()->GetFileType(fileType);
    if (cmds)
    {
        wxString typeName = cmds->GetFileTypeName();
        wxString translatedName = wxGetTranslation(typeName);
        wxString msg(wxString::Format(_("Editors for %s:"), translatedName.c_str()));
        wxCommandEditorDialog dialog(cmds->GetEditors(), msg, this);
        //dialog.SetUseTooltips(sm_useTooltips);
        dialog.SetUICustomization(wxCommandEditorDialog::GetUICustomization());

        if (dialog.ShowModal() == wxID_OK)
            cmds->GetEditors() = dialog.GetCommands();

        return true;
    }
    else
        return false;
}

bool wxRichTextDrawingPropertiesDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

#if 0    
    if (!m_useBitmapCtrl->GetValue())
        m_info.GetImageBlock().Clear();
#endif

    m_info.m_showImage = m_info.GetImageBlock().IsOk();

    if (1) // m_useSVGCtrl->GetValue())
    {
        if (m_useSVGResource->GetValue())
        {
            m_info.m_svgResource = m_svgResourceCtrl->GetValue();
            m_info.m_svgContent = wxEmptyString;
        }
        else
        {
            m_info.m_svgContent = m_svgStcCtrl->GetValue();
            m_info.m_svgResource = wxEmptyString;
        }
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

bool wxRichTextDrawingPropertiesDialog::TransferDataToWindow()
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

    wxDialog::TransferDataToWindow();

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

// Can we paste from the clipboard?
bool wxRichTextDrawingPropertiesDialog::CanPasteFromClipboard(wxDataFormat format) const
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

bool wxRichTextDrawingPropertiesDialog::ImportXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG)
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
                        int ans = wxMessageBox(_("Overwrite existing bitmap with conversion from metafile?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, this);
                        if (ans == wxNO)
                            return success;
                    }
                    wxImage image(bitmap.ConvertToImage());
                    m_info.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                    m_imagePreview->SetBitmap(bitmap);
                    // m_useBitmapCtrl->SetValue(true);
                    m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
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
            return true;
        }
    }

    return false;
}

bool wxRichTextDrawingPropertiesDialog::ExportXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG)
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

bool wxRichTextDrawingPropertiesDialog::CopyXML(wxDrawingCodeEditorCtrl* ctrl, bool useSVG)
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

bool wxRichTextDrawingPropertiesDialog::PasteXML(wxDrawingCodeEditorCtrl* ctrl, bool mathML)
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
            }
            else if (wxTheClipboard->IsSupported(wxDF_TEXT) || wxTheClipboard->IsSupported(wxDF_UNICODETEXT))
            {
                wxTextDataObject data;
                wxTheClipboard->GetData(data);
                wxString text(data.GetText());
                wxTheClipboard->Close();

                ctrl->SetValue(text);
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
                m_imagePreview->SetBitmap(bitmap);
                m_originalBitmapSize = wxSize(image.GetWidth(), image.GetHeight());
                SetBitmapStatusMessage();
            }
        }
    }
#endif

    return true;
}

bool wxRichTextDrawingPropertiesDialog::ClearXML(wxDrawingCodeEditorCtrl* ctrl)
{
    ctrl->SetValue(wxEmptyString);
    return true;
}

bool wxRichTextDrawingPropertiesDialog::UpdateImportXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return !IsReadOnly();
}

bool wxRichTextDrawingPropertiesDialog::UpdateExportXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return ctrl->GetLength() > 0;
}

bool wxRichTextDrawingPropertiesDialog::UpdateCopyXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return true;
}

bool wxRichTextDrawingPropertiesDialog::UpdatePasteXML(wxDrawingCodeEditorCtrl* ctrl, bool mathML)
{
    return !IsReadOnly() && (CanPasteFromClipboard(wxDF_TEXT) || CanPasteFromClipboard(wxDF_UNICODETEXT)
        || (mathML && CanPasteFromClipboard(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId())))
        || (mathML && CanPasteFromClipboard(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId())))
        || (!mathML && CanPasteFromClipboard(wxDataFormat(wxSVGDataObject::GetSVGFormatId())))
        );
}

bool wxRichTextDrawingPropertiesDialog::UpdateClearXML(wxDrawingCodeEditorCtrl* ctrl)
{
    return !IsReadOnly();
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextDrawingPropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextDrawingPropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextDrawingPropertiesDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextDrawingPropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextDrawingPropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextDrawingPropertiesDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_IMPORTBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogImportbitmapClick( wxCommandEvent& event )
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

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogImportbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useBitmapCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_COPYBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogCopybitmapClick( wxCommandEvent& event )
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

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogCopybitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useBitmapCtrl->GetValue() */ && m_info.m_imageBlock.IsOk());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_PASTEBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogPastebitmapClick( wxCommandEvent& event )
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
                                    int ans = wxMessageBox(wxT("Overwrite existing SVG with conversion from metafile?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, this);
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

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogPastebitmapUpdate( wxUpdateUIEvent& event )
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

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogClearbitmapClick( wxCommandEvent& event )
{
    m_info.m_imageBlock.Clear();
    m_imagePreview->SetBitmap(wxNullBitmap);
    m_originalBitmapSize = wxSize(-1, -1);
    SetBitmapStatusMessage();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_CLEARBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogClearbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useBitmapCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SETATTRIBUTES
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSetattributesClick( wxCommandEvent& event )
{
    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowMoveObjectControls(false);
    wxRichTextSizePage::EnablePositionAndSizeUnits(true);
    wxRichTextSizePage::EnablePositionAndSizeCheckboxes(true);

    wxRichTextObjectPropertiesData advancedPropertiesData;
    advancedPropertiesData.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    advancedPropertiesData.CopyFromProperties(m_info.m_properties);

    wxRichTextObjectPropertiesPage::ShowBoldHeaders(true);
    
    int flags = wxRICHTEXT_FORMAT_OBJECT_PROPERTIES|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND;

    // Show special editor, and also convert between old-style and new-style image/size properties
    wxRichTextFormattingDialog dialog(flags, this, _("Picture Properties"));
    wxRichTextCustomColours customColours(& dialog);

    wxRichTextObjectPropertiesPage* advancedPropertiesPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPropertiesPage)
    {
        advancedPropertiesPage->SetProperties(m_info.m_properties);
        advancedPropertiesPage->SetData(advancedPropertiesData);
        //advancedPropertiesPage->SetReadOnly(!IsEditable());
    }

    dialog.SetAttributes(m_info.m_attr);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_info.m_attr = dialog.GetAttributes();

        if (advancedPropertiesPage)
            advancedPropertiesPage->GetData().CopyToProperties(m_info.m_properties);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SETATTRIBUTES
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSetattributesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_STCTRL
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgStctrlUpdate( wxUpdateUIEvent& event )
{
    // Disabling causes the border to double, so don't for now
    //event.Enable(m_useSVGCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHMLSTCTRL
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlstctrlUpdate( wxUpdateUIEvent& event )
{
    // Disabling causes the border to double, so don't for now
    //event.Enable(m_useMathMLCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_NAME
 */

void wxRichTextDrawingPropertiesDialog::OnUpdateName( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_ALTTEXT
 */

void wxRichTextDrawingPropertiesDialog::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgImportClick( wxCommandEvent& event )
{
    ImportXML(m_svgStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_IMPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateImportXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_COPY
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgCopyClick( wxCommandEvent& event )
{
    CopyXML(m_svgStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_COPY
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgCopyUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateCopyXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPasteClick( wxCommandEvent& event )
{
    PasteXML(m_svgStcCtrl);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PASTE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPasteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdatePasteXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgClearClick( wxCommandEvent& event )
{
    ClearXML(m_svgStcCtrl);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CLEAR
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgClearUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateClearXML(m_svgStcCtrl) /* && m_useSVGCtrl->GetValue() */ && m_useSVGCode->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlImportClick( wxCommandEvent& event )
{
    ImportXML(m_mathMLStcCtrl, false);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_IMPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateImportXML(m_mathMLStcCtrl) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlCopyClick( wxCommandEvent& event )
{
    CopyXML(m_mathMLStcCtrl, false);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_COPY
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlCopyUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateCopyXML(m_svgStcCtrl) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPasteClick( wxCommandEvent& event )
{
    PasteXML(m_mathMLStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PASTE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPasteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdatePasteXML(m_mathMLStcCtrl, true) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlClearClick( wxCommandEvent& event )
{
    ClearXML(m_mathMLStcCtrl);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CLEAR
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlClearUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateClearXML(m_mathMLStcCtrl) && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextDrawingPropertiesDialog::OnOkClick( wxCommandEvent& event )
{
    sm_savedSize = GetSize();
    event.Skip();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wxRichTextDrawingPropertiesDialog::OnCancelClick( wxCommandEvent& event )
{
    sm_savedSize = GetSize();
    event.Skip();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_SVG_RESOURCE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseSvgResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_RESOURCE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */ && m_useSVGResource->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_SVG_XML
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseSvgXmlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPreviewClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    wxRichTextDrawingObjectTemplate::PreviewXML(m_info, wxT("svg"), this);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_PREVIEW
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgPreviewUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useSVGCtrl->GetValue() */ && !m_useSVGResource->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPreviewClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    wxRichTextDrawingObjectTemplate::PreviewXML(m_info, wxT("mathml"), this);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_PREVIEW
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlPreviewUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_useMathMLCode->GetValue() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_RESOURCE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseMathmlResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_RESOURCE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlResourceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_useMathMLResource->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_USE_MATHML_CODE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogUseMathmlCodeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() /* && m_useMathMLCtrl->GetValue() */);
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogBoxStyleSelected( wxCommandEvent& event )
{
    if (!m_ignoreUpdates)
    {
        if (GetRichTextCtrl() && GetRichTextCtrl()->GetStyleSheet())
        {
            int boxStyleCount = GetRichTextCtrl()->GetStyleSheet()->GetBoxStyleCount();
            wxRichTextAttr attr = m_info.m_attr;
            
            // First selection is 'none'
            int sel = event.GetSelection();
            if (sel == 0)
            {
                attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                m_info.m_attr = attr;
                return;
            }
            
            // Must be a style
            sel --;
            if (sel == boxStyleCount)
            {
                // Is a style that wasn't in the sheet. Apply the name and do nothing else.
                attr.GetTextBoxAttr().SetBoxStyleName(m_boxStyleCtrl->GetString(sel));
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
                    m_info.m_attr = boxAttr;
                }
            }
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_BOX_STYLE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogBoxStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextDrawingPropertiesDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextDrawingPropertiesDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgEditClick( wxCommandEvent& event )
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

    if (wxRichTextDrawingObjectTemplate::EditFile(filename, wxT("SVG files"), this))
    {
        wxBusyCursor busy;
        wxString text = FileUtilities::LoadTextFileIntoString(filename);
        wxRemoveFile(filename);
        m_svgStcCtrl->SetValue(text);                    
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EDIT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !m_useSVGResource->GetValue() /* && m_svgStcCtrl->GetLength() > 0 */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EDIT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlEditClick( wxCommandEvent& event )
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

    if (wxRichTextDrawingObjectTemplate::EditFile(filename, wxT("MathML files"), this))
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

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !m_useMathMLResource->GetValue() /* && m_mathMLStcCtrl->GetLength() > 0 */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_EDITBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogEditbitmapClick( wxCommandEvent& event )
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

    if (wxRichTextDrawingObjectTemplate::EditFile(filename, wxT("Image files"), this))
    {
        if (wxFileExists(filename))
        {
            wxBusyCursor busy;

            wxImage image;
            m_info.m_imageBlock.MakeImageBlock(filename, bitmapType, image, false);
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

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogEditbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_info.m_imageBlock.IsOk());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogConfigurebitmapClick( wxCommandEvent& event )
{
    ConfigureFileType(wxT("Image files"));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_CONFIGUREBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogConfigurebitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgConfigureClick( wxCommandEvent& event )
{
    ConfigureFileType(wxT("SVG files"));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_CONFIGURE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgConfigureUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlConfigureClick( wxCommandEvent& event )
{
    ConfigureFileType(wxT("MathML files"));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_CONFIGURE
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlConfigureUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_EXPORTBITMAP
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogExportbitmapClick( wxCommandEvent& event )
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

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogExportbitmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_info.m_imageBlock.IsOk());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgExportClick( wxCommandEvent& event )
{
    ExportXML(m_svgStcCtrl, true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_SVG_EXPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogSvgExportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateExportXML(m_svgStcCtrl) && !m_useSVGResource->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlExportClick( wxCommandEvent& event )
{
    ExportXML(m_mathMLStcCtrl, false);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DRAWINGPROPERTIESDIALOG_MATHML_EXPORT
 */

void wxRichTextDrawingPropertiesDialog::OnDrawingpropertiesdialogMathmlExportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(UpdateExportXML(m_mathMLStcCtrl) && !m_useMathMLResource->GetValue());
}

#endif
    // !USE_DRAWING_PROPERTIES_PAGE

#endif
    // wxHAVE_RICHTEXT2
