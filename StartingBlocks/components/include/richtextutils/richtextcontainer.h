/////////////////////////////////////////////////////////////////////////////
// Name:        richtextcontainer.h
// Purpose:     Manages a rich text control and suitable toolbars.
//              Handles standard rich text editing commands.
// Author:      Julian Smart
// Modified by:
// Created:     2006-11-30
// RCS-ID:      $Id: richtextcontainer.h,v 1.12 2008/01/25 14:32:57 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_RICHTEXTCONTAINER_H_
#define _ANTHEMION_RICHTEXTCONTAINER_H_

#include "wx/fontdlg.h"
#include "wx/richtext/richtextctrl.h"
#include "wx/richtext/richtextstyles.h"
#include "thumbnail/cachedimagebrowser.h"
#include "uiutils/besttoolbar.h"

#ifdef wxHAVE_RICHTEXT2
#include "wx/richtext/richtexttablepropertiesdialog.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtextactivespellcheck.h"
#endif

#ifdef wxHAVE_RICHTEXT2
#define wxUSE_RICHTEXT_EDITOR_TOOLTIP 1
#else
#define wxUSE_RICHTEXT_EDITOR_TOOLTIP 0
#endif

// On wxOSX/Cocoa, the regular style comboctrl doesn't work on modal dialogs e.g. in the Footnotes dialog.
// Use a native combobox instead.

#if defined(__WXMAC__) && wxCHECK_VERSION(3,0,0)
#define wxRICHTEXT_USE_STYLE_COMBOBOX 1
#else
#define wxRICHTEXT_USE_STYLE_COMBOBOX 0
#endif

#if defined(__WXMAC__) && wxCHECK_VERSION(3,0,0)
// On OSX, a wxChoice provides a better UI for font selection.
#define wxRICHTEXT_USE_FONT_CHOICE 1
#else
#define wxRICHTEXT_USE_FONT_CHOICE 0
#endif

#include "uiutils/editorcontainer.h"
#include "uiutils/htmlwindowenh.h"
#include "toolbarcust/toolbarcust.h"

class wxImageCache;
class wxRichTextCtrlEx;
class wxRichTextAutoReplaceDatabase;
class wxImageBrowserSettings;
class wxRichTextEditorContainerWindow;
class wxHtmlToolTip;
class wxRichTextFontSizeComboBox;
class wxFixedSearchCtrl;
#ifdef wxHAVE_RICHTEXT2
class wxRichTextImageField;
class wxRichTextDrawingInfo;
class wxEmbeddedODTData;
#endif
#if wxRICHTEXT_USE_STYLE_COMBOBOX
class wxRichTextStyleComboBox;
#endif

#ifdef wxHAVE_RICHTEXT2
#define WXRICHTEXTCOMBOBOX wxRichTextFontSizeComboBox
#else
#define WXRICHTEXTCOMBOBOX wxComboBox
#endif
class wxRichTextFontNameComboBox;
class wxShortcutManager;

/*
 * Standard rich text editor commands
 */

enum
{
    wxID_RICHTEXT_LOWEST = 7000,

    wxID_RICHTEXT_LEFT_ALIGN,
    wxID_RICHTEXT_CENTRE_ALIGN,
    wxID_RICHTEXT_RIGHT_ALIGN,
    wxID_RICHTEXT_JUSTIFY,

    wxID_RICHTEXT_TEXT_FONT,
    wxID_RICHTEXT_TEXT_SIZE,
    wxID_RICHTEXT_TEXT_COLOUR,
    wxID_RICHTEXT_TEXT_PROPERTIES,
    wxID_RICHTEXT_STYLE,
    wxID_RICHTEXT_PARAGRAPH_PROPERTIES,
    wxID_RICHTEXT_BULLETS_AND_NUMBERING,

    wxID_RICHTEXT_BOLD,
    wxID_RICHTEXT_ITALIC,
    wxID_RICHTEXT_UNDERLINE,
    wxID_RICHTEXT_NUMBERED_LIST,
    wxID_RICHTEXT_BULLETED_LIST,
    wxID_RICHTEXT_CLEAR_LIST,

    wxID_RICHTEXT_INSERT_SYMBOL,
    wxID_RICHTEXT_INSERT_FAVOURITE_SYMBOL,
    wxID_RICHTEXT_INSERT_PICTURE,
    wxID_RICHTEXT_INSERT_URL,
    wxID_RICHTEXT_INSERT_PAGE_LINK,
    wxID_RICHTEXT_INSERT_BOOKMARK,
    wxID_RICHTEXT_INSERT_PAGE_BREAK,
    wxID_RICHTEXT_INSERT_INDEX_ENTRY,
    wxID_RICHTEXT_INSERT_FOOTNOTE,
    wxID_RICHTEXT_INSERT_HRULE,
    wxID_RICHTEXT_INSERT_MEDIA_OBJECT,
    wxID_RICHTEXT_INSERT_NON_BREAKING_SPACE,
    wxID_RICHTEXT_INSERT_NON_BREAKING_HYPHEN,
    wxID_RICHTEXT_INSERT_SOFT_HYPHEN,
    wxID_RICHTEXT_INSERT_HTML_OBJECT,
    wxID_RICHTEXT_INSERT_WORD_BREAK,
    wxID_RICHTEXT_INSERT_WORD_JOINER,
    wxID_RICHTEXT_INSERT_CITATION,

    wxID_RICHTEXT_CHOOSE_STYLE,
    wxID_RICHTEXT_EDIT_STYLES,
    wxID_RICHTEXT_OBJECT_PROPERTIES,

    wxID_RICHTEXT_INDENT_MORE,
    wxID_RICHTEXT_INDENT_LESS,
    wxID_RICHTEXT_LINESPACING_SINGLE,
    wxID_RICHTEXT_LINESPACING_HALF,
    wxID_RICHTEXT_LINESPACING_DOUBLE,

    wxID_RICHTEXT_PROMOTE,
    wxID_RICHTEXT_DEMOTE,
    wxID_RICHTEXT_RENUMBER,

    wxID_RICHTEXT_SUPERSCRIPT,
    wxID_RICHTEXT_SUBSCRIPT,
    wxID_RICHTEXT_STRIKETHROUGH,
    wxID_RICHTEXT_RESET_CHARACTER_STYLE,   // In Jutoh 3, becomes Default Style in character menu
    wxID_RICHTEXT_CLEAR_DIRECT_FORMATTING, // For Jutoh 3, new Clear Direct Formatting command applies to char/para

    wxID_RICHTEXT_PASTE_UNFORMATTED_TEXT,
    wxID_RICHTEXT_FAVOURITES,

    wxID_RICHTEXT_SPEAK_SELECTION,
    wxID_RICHTEXT_EDITOR_FONT_SMALLER,
    wxID_RICHTEXT_EDITOR_FONT_LARGER,
    wxID_RICHTEXT_EDITOR_FONT_MENU, // Maps to joID_BASE_FONT_PROPERTIES
    wxID_RICHTEXT_EDITOR_FONT_MORE,

    wxID_RICHTEXT_CONTAINER_PROPERTIES,

    wxID_RICHTEXT_INSERT_TEXT_BOX,
    wxID_RICHTEXT_INSERT_TABLE,
    wxID_RICHTEXT_INSERT_TABLE2, // From Format menu

    wxID_RICHTEXT_BACKGROUND_COLOUR,

    wxID_RICHTEXT_CAPS,
    wxID_RICHTEXT_SMALL_CAPS,

    wxID_RICHTEXT_APPLY_TABLE_TEMPLATE,
    wxID_RICHTEXT_TABLE_PROPERTIES,
    wxID_RICHTEXT_CELL_PROPERTIES,
    wxID_RICHTEXT_CELL_ALIGN_TOP,
    wxID_RICHTEXT_CELL_ALIGN_CENTRE,
    wxID_RICHTEXT_CELL_ALIGN_BOTTOM,
    wxID_RICHTEXT_CELL_MERGE,
    wxID_RICHTEXT_CELL_SPLIT,
    wxID_RICHTEXT_ROW_INSERT,
    wxID_RICHTEXT_ROW_DELETE,
    wxID_RICHTEXT_ROW_SELECT,
    wxID_RICHTEXT_ROW_HEIGHT,
    wxID_RICHTEXT_COLUMN_INSERT,
    wxID_RICHTEXT_COLUMN_DELETE,
    wxID_RICHTEXT_COLUMN_SELECT,
    wxID_RICHTEXT_COLUMN_WIDTH,
    wxID_RICHTEXT_TABLE_SELECT,
    wxID_RICHTEXT_TABLE_SPLIT,

    wxID_RICHTEXT_LISTIFY,
    wxID_RICHTEXT_DELISTIFY,

    wxID_RICHTEXT_SPELLCHECK_SUGGESTION1,
    wxID_RICHTEXT_SPELLCHECK_SUGGESTION2,
    wxID_RICHTEXT_SPELLCHECK_SUGGESTION3,
    wxID_RICHTEXT_SPELLCHECK_SUGGESTION4,
    wxID_RICHTEXT_SPELLCHECK_SUGGESTION5,
    wxID_RICHTEXT_SPELLCHECK_IGNORE,
    wxID_RICHTEXT_SPELLCHECK_IGNORE_ALL,
    wxID_RICHTEXT_SPELLCHECK_ADD,
    wxID_RICHTEXT_SPELLCHECK_DIALOG,
    wxID_RICHTEXT_SPELLCHECK_OPTIONS,
    wxID_RICHTEXT_SPELLCHECK_WEB,
    wxID_RICHTEXT_SPELLCHECK_MORE,

    wxID_RICHTEXT_HIGHEST
};

/*!
 * Customisation that should apply to all rich text containers in a particular application
 */

class wxRichTextEditorCustomisations
{
public:
    wxRichTextEditorCustomisations() { Init(); }
    virtual ~wxRichTextEditorCustomisations() {}

    void Init() {}

    /// Override to use a different function to launch a file
    virtual bool ExecuteFile(const wxString& filename, wxWindow* parentWindow);

    /// Override to use a different function to launch an HTML file or URL
    virtual bool ViewHTMLFile(const wxString& filename, wxWindow* parentWindow);

    /// Returns a suitable size for the given control
    virtual wxSize GetControlSize(wxRichTextEditorContainerWindow* win, wxWindowID id);

    /// Get size of image to insert into the document
    virtual wxSize GetInsertedPictureSize(wxRichTextEditorContainerWindow* win, const wxImage& image);

    /// Speak or stop selection
    virtual bool SpeakSelection(wxRichTextEditorContainerWindow* WXUNUSED(win)) { return false; }

    /// Update menu item for speak or stop selection
    virtual bool UpdateSpeakSelection(wxRichTextEditorContainerWindow* WXUNUSED(win), wxUpdateUIEvent& WXUNUSED(event)) { return false; }

    /// Shows properties for this container
    virtual bool ShowContainerProperties(wxRichTextEditorContainerWindow* WXUNUSED(win)) { return false; }
};

/*!
 * The rich text editor container
 */

class wxRichTextEditorContainerWindow: public wxEditorContainerWindow
{
 public:
    // Formatting options
    enum { RichTextFormatting_AllowPixelFontSize = 0x01 };

    /// Ctors
    wxRichTextEditorContainerWindow() { Init(); }
    wxRichTextEditorContainerWindow(wxWindow *parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, int extraStyle = 0)
    {
        Init();
        Create(NULL, parent, id, pos, size, style, extraStyle);
    }
    wxRichTextEditorContainerWindow(wxImageCache* imageCache, wxWindow *parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, int extraStyle = 0);
    wxRichTextEditorContainerWindow(const wxString& toolbarName, wxImageCache* imageCache, wxWindow *parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, int extraStyle = 0);
    ~wxRichTextEditorContainerWindow();

    bool Create(const wxString& toolbarName, wxImageCache* imageCache, wxWindow *parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, int extraStyle = 0)
    {
        SetToolBarName(toolbarName);
        return Create(imageCache, parent, id, pos, size, style, extraStyle);
    }
    bool Create(wxImageCache* imageCache, wxWindow *parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, int extraStyle = 0);

    void Init();

//// Event handlers

    void OnBold(wxCommandEvent& event);
    void OnItalic(wxCommandEvent& event);
    void OnUnderline(wxCommandEvent& event);

    void OnSuperscript(wxCommandEvent& event);
    void OnSubscript(wxCommandEvent& event);
    void OnCaps(wxCommandEvent& event);
    void OnSmallCaps(wxCommandEvent& event);
    void OnStrikethrough(wxCommandEvent& event);

    void OnAlignLeft(wxCommandEvent& event);
    void OnAlignRight(wxCommandEvent& event);
    void OnAlignCentre(wxCommandEvent& event);
    void OnJustify(wxCommandEvent& event);

    void OnIndentLess(wxCommandEvent& event);
    void OnIndentMore(wxCommandEvent& event);

    void OnPromote(wxCommandEvent& event);
    void OnDemote(wxCommandEvent& event);

    void OnSingleLineSpacing(wxCommandEvent& event);
    void OnHalfLineSpacing(wxCommandEvent& event);
    void OnDoubleLineSpacing(wxCommandEvent& event);

    void OnTextColour(wxCommandEvent& event);
    void OnBackgroundColour(wxCommandEvent& event);
    void OnTextProperties(wxCommandEvent& event);

    void SelectTextFont(wxRichTextFontNameComboBox* facenameComboBox);

    void ChangeTextSize(WXRICHTEXTCOMBOBOX* pointSizeComboBox);
    void SelectTextSize(WXRICHTEXTCOMBOBOX* pointSizeComboBox);
    void HitReturnTextSize(WXRICHTEXTCOMBOBOX* pointSizeComboBox);

    void OnSelectTextFont(wxCommandEvent& event);
    void OnSelectTextSize(wxCommandEvent& event);
    void OnTextSizeReturn(wxCommandEvent& event);
    void OnParagraphProperties(wxCommandEvent& event);

    void OnBulletedList(wxCommandEvent& event);
    void OnNumberedList(wxCommandEvent& event);
    void OnClearList(wxCommandEvent& event);

    void OnInsertSymbol(wxCommandEvent& event);
    void OnInsertURL(wxCommandEvent& event);
    void OnInsertPicture(wxCommandEvent& event);
    void OnBulletsAndNumbering(wxCommandEvent& event);
#if wxHAVE_RICHTEXT2
    void OnInsertTextBox(wxCommandEvent& event);
#endif
    /// Insert or remove a page break
    void OnInsertPageBreak(wxCommandEvent& event);
    void OnUpdateInsertPageBreak(wxUpdateUIEvent& event);

    void OnChooseStyle(wxCommandEvent& event);
    void OnEditStyles(wxCommandEvent& event);

    void OnRedirectCommand(wxCommandEvent& event);

    void OnResetCharacterStyle(wxCommandEvent& event);

    // NEW
    void OnClearDirectFormatting(wxCommandEvent& event);

    void OnEditorSizeProperties(wxCommandEvent& event);
    void OnContextMenu(wxContextMenuEvent& event);

/// Update event handlers

    void OnUpdateBold(wxUpdateUIEvent& event);
    void OnUpdateItalic(wxUpdateUIEvent& event);
    void OnUpdateUnderline(wxUpdateUIEvent& event);

    void OnUpdateSuperscript(wxUpdateUIEvent& event);
    void OnUpdateSubscript(wxUpdateUIEvent& event);
    void OnUpdateCaps(wxUpdateUIEvent& event);
    void OnUpdateSmallCaps(wxUpdateUIEvent& event);
    void OnUpdateStrikethrough(wxUpdateUIEvent& event);

    void OnUpdateAlignLeft(wxUpdateUIEvent& event);
    void OnUpdateAlignRight(wxUpdateUIEvent& event);
    void OnUpdateAlignCentre(wxUpdateUIEvent& event);
    void OnUpdateJustify(wxUpdateUIEvent& event);

    void OnUpdateIndentLess(wxUpdateUIEvent& event);
    void OnUpdateIndentMore(wxUpdateUIEvent& event);

    void OnUpdatePromote(wxUpdateUIEvent& event);
    void OnUpdateDemote(wxUpdateUIEvent& event);

    void OnRenumber(wxCommandEvent& event);
    void OnUpdateRenumber(wxUpdateUIEvent& event);

    void OnUpdateSingleLineSpacing(wxUpdateUIEvent& event);
    void OnUpdateHalfLineSpacing(wxUpdateUIEvent& event);
    void OnUpdateDoubleLineSpacing(wxUpdateUIEvent& event);

    void OnUpdateTextColour(wxUpdateUIEvent& event);
    void OnUpdateBackgroundColour(wxUpdateUIEvent& event);
    void OnUpdateTextProperties(wxUpdateUIEvent& event);
    void OnUpdateParagraphProperties(wxUpdateUIEvent& event);

    void OnUpdateBulletedList(wxUpdateUIEvent& event);
    void OnUpdateNumberedList(wxUpdateUIEvent& event);
    void OnUpdateClearList(wxUpdateUIEvent& event);

    void OnUpdateInsertSymbol(wxUpdateUIEvent& event);
    void OnUpdateInsertURL(wxUpdateUIEvent& event);
    void OnUpdateInsertPicture(wxUpdateUIEvent& event);
    void OnUpdateBulletsAndNumbering(wxUpdateUIEvent& event);
#if wxHAVE_RICHTEXT2
    void OnUpdateInsertTextBox(wxUpdateUIEvent& event);
#endif

    void UpdateTextFont(wxUpdateUIEvent& event, wxRichTextFontNameComboBox* facenameComboBox);
    void UpdateTextSize(wxUpdateUIEvent& event, WXRICHTEXTCOMBOBOX* pointSizeComboBox);

    void OnUpdateTextFont(wxUpdateUIEvent& event);
    void OnUpdateTextSize(wxUpdateUIEvent& event);

    void OnUpdateChooseStyle(wxUpdateUIEvent& event);
    void OnUpdateEditStyles(wxUpdateUIEvent& event);
    void OnUpdateTextStyle(wxUpdateUIEvent& event);

    void OnUpdateRedirectCommand(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);

    void OnUpdateResetCharacterStyle(wxUpdateUIEvent& event);

    // NEW
    void OnUpdateClearDirectFormatting(wxUpdateUIEvent& event);

    /// Respond to changes in the style sheet, for example addition of automatic styles
    void OnChangeStyleSheet(wxRichTextEvent& event);

    /// Respond to URL clicks
    void OnURL(wxTextUrlEvent& event);

    /// Speak the selection
    void OnSpeakSelection(wxCommandEvent& event);
    void OnUpdateSpeakSelection(wxUpdateUIEvent& event);

    /// Overall font properties
    void OnOverallFontMenu(wxCommandEvent& event);
    void OnUpdateOverallFontMenu(wxUpdateUIEvent& event);

    void OnOverallFontLarger(wxCommandEvent& event);
    void OnOverallFontSmaller(wxCommandEvent& event);
    void OnOverallFontMore(wxCommandEvent& event);

    void OnUpdateOverallFontLarger(wxUpdateUIEvent& event);
    void OnUpdateOverallFontSmaller(wxUpdateUIEvent& event);
    void OnUpdateOverallFontMore(wxUpdateUIEvent& event);

    /// Override to increase or decrease overall font size (+1, -1), or set its properties (0)
    virtual void OnSetOverallFontProperties(int WXUNUSED(inc)) {}

    /// Override to implement any UI style updates in response to style changes,
    /// such as style lists
    virtual void UpdateStyleUI(wxRichTextStyleSheet* sheet);

//// Accessors

    /// Set/get toolbar
    void SetToolBar(wxBestCustomisableToolBar* toolbar) { m_toolBar = toolbar; }
    wxBestCustomisableToolBar* GetToolBar() const { return m_toolBar; }

    /// Set/get rich text control
    void SetRichTextCtrl(wxRichTextCtrlEx* richTextCtrl);
    virtual wxRichTextCtrlEx* GetRichTextCtrl() const { return m_richTextCtrl; }

    /// Set/get toolbar name (optional)
    const wxString& GetToolBarName() const { return m_toolbarName; }
    void SetToolBarName(const wxString& name) { m_toolbarName = name; }

    /// Set the style sheet and update the style combobox
    // void SetStyleSheet(wxRichTextStyleSheet* sheet);

    /// Get a suitable top-level parent window given a subwindow
    wxWindow* GetParentWindow(wxWindow* win) const;

    /// Set/get editor enabled flag
    void SetEditorEnabled(bool enabled) { m_editorEnabled = enabled; }
    bool GetEditorEnabled() const { return m_editorEnabled; }

    /// Get/set the image cache used for browsing images
#if 0
    wxImageCache* GetImageCache() const { return m_imageCache; }
    void SetImageCache(wxImageCache* cache) { m_imageCache = cache; }
#endif
    static wxImageCache* GetImageCache() { return GetLocalImageBrowserSettings().GetImageCache(); }
    static void SetImageCache(wxImageCache* cache) { GetLocalImageBrowserSettings().SetImageCache(cache); }

    /// Is a bulleted list selected?
    bool IsSelectionBulletList() const;

    /// Is a numbered list selected?
    bool IsSelectionNumberedList() const;

    /// Is a list selected?
    bool IsSelectionList() const;

/// Operations

    /// Override to use a different function to launch a file
    virtual bool ExecuteFile(const wxString& filename, wxWindow* parentWindow);

    /// Override to use a different function to launch an HTML file or URL
    virtual bool ViewHTMLFile(const wxString& filename, wxWindow* parentWindow);

    /// Recreate the toolbars with the current settings
    virtual void RefreshToolbar(wxToolBarCustomisationInfo* info, int toolbarStyle = wxNO_BORDER|wxTB_FLAT|wxTB_NODIVIDER|wxTB_NOALIGN);

    /// Show or hide the toolbar
    virtual void UpdateVisibility(wxToolBarCustomisationInfo* info);

    /// Recreate the toolbars with the current settings
    virtual void RefreshToolbars(int toolbarStyle = wxNO_BORDER|wxTB_FLAT|wxTB_NODIVIDER|wxTB_NOALIGN);

    /// Show or hide the toolbar
    virtual void UpdateVisibility();

    /// Scroll to the bookmark
    virtual bool ScrollToBookmark(const wxString& bookmark);

    /// Create standard customisation
    static bool CreateCustomisation(wxToolBarCustomisationInfo* info);

    /// Create and add standard toolbar. If already exists, delete tools.
    virtual bool CreateStandardToolBar(wxToolBarCustomisationInfo* info, wxBestCustomisableToolBar* toolBar = NULL, int toolbarStyle = wxNO_BORDER|wxTB_FLAT|wxTB_NODIVIDER|wxTB_NOALIGN);

    /// Create standard toolbar items
    virtual bool CreateTools(wxBestCustomisableToolBar* toolBar, wxToolBarCustomisationInfo* info);

    /// Create a control: override to create further controls
    virtual bool CreateControl(wxBestCustomisableToolBar* toolBar, wxToolBarCustomisationInfo* info, const wxToolBarCustomisationInfoItem& item);

    /// Returns a suitable size for the given control
    virtual wxSize GetControlSize(wxWindowID id);

    /// Override to be notified when style sheet changed
    virtual void OnStyleSheetChanged(wxRichTextStyleSheet* WXUNUSED(sheet)) {}

    /// Override to be notified when text is changed
    virtual void OnTextChanged() {}

    /// Override to get the style sheet to edit
    virtual wxRichTextStyleSheet* GetStyleSheetToEdit() const;

    /// Override to get the local style sheet (e.g. with automatic styles)
    virtual wxRichTextStyleSheet* GetDocumentStyleSheet() const { return NULL; }

    /// Set the basic style so that there will always be a paragraph style
    virtual void SetBasicStyle(wxRichTextCtrl* richTextCtrl, const wxString& paraStyle);

    /// Apply font scaling to buffer
    static void ScaleBuffer(wxRichTextBuffer& buffer, int fontInc);

    /// Scale the font and dimension of the given style sheet
    static void ScaleStyleSheet(wxRichTextStyleSheet* sheet, double dimensionScale, int sizeInc);

    /// Apply style sheet.
    virtual bool ApplyStyleSheet(wxRichTextStyleSheet* styleSheet);

    /// Applies the style sheet to the rich text control's style sheet, scaling the fonts and dimensions
    /// in the style sheet and character styles in the buffer.
    virtual bool ApplyStyleSheetWithRelativeScaling(wxRichTextStyleSheet* styleSheet, const wxString& relativeTo, double dimensionScale);

    /// Do any extra style processing specific to the window
    virtual void ApplyExtraStyleProcessing(wxRichTextStyleSheet* WXUNUSED(sheet)) {}

    /// Do any extra buffer processing just before pasting into the control, such as resolving references
    virtual void ApplyPrePasteProcessing(wxRichTextBuffer& buffer, wxRichTextCtrlEx* ctrl) {}

    /// Copy any non-RTC formats to the clipboard, if possible
    virtual void CopyOtherFormatsToClipboard(wxDataObjectComposite* composite, wxRichTextBuffer& buffer, wxRichTextStyleSheet* styleSheet, wxRichTextCtrl* ctrl) {}

    /// Override to set/get directory for image browsing
    virtual void SetImageDir(const wxString& dir);
    virtual wxString GetImageDir() const;

    /// Override to set/get image browser size and position
    virtual void SetImageBrowserRect(const wxRect& rect);
    virtual wxRect GetImageBrowserRect() const;

    /// Override to set/get image browser sash size
    virtual void SetImageBrowserSashSize(int sashSize);
    virtual int GetImageBrowserSashSize() const;

    /// Get/set local image browser settings, i.e. if we don't have a pointer to wxImageBrowserSettings
    static wxImageBrowserSettings& GetLocalImageBrowserSettings() { if (!sm_localImageBrowserSettings) sm_localImageBrowserSettings = new wxImageBrowserSettings; return * sm_localImageBrowserSettings; }
    void SetLocalImageBrowserSettings(const wxImageBrowserSettings& settings) { GetLocalImageBrowserSettings() = settings; }

    /// Get browser settings
    static wxImageBrowserSettings* GetImageBrowserSettings() { return (sm_imageBrowserSettings != NULL ? sm_imageBrowserSettings : & GetLocalImageBrowserSettings()); }
    static void SetImageBrowserSettings(wxImageBrowserSettings* settings) { sm_imageBrowserSettings = settings; }

    /// Get/set global toolbar customisation manager
    static wxToolBarCustomisationManager* GetToolBarCustomisationManager() { return sm_toolbarCustomisationManager; }
    static void SetToolBarCustomisationManager(wxToolBarCustomisationManager* manager) { sm_toolbarCustomisationManager = manager; }

    /// Get/set global customisations
    static wxRichTextEditorCustomisations* GetRichTextEditorCustomisations() { return sm_richTextEditorCustomisations; }
    static void SetRichTextEditorCustomisations(wxRichTextEditorCustomisations* customisations) { sm_richTextEditorCustomisations = customisations; }

    /// Use automatic styles
    bool GetUseAutomaticStyles() const { return m_useAutoStyles; }
    void SetUseAutomaticStyles(bool useAutoStyles) { m_useAutoStyles = useAutoStyles; }

    /// Apply style to caret position or selection

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    virtual void ApplyStyleToSelection(const wxTextAttrEx& attr, bool removeStyle = false, bool forceParagraphStyle = false);
#endif

    virtual void ApplyStyleToSelection(const wxTextAttrEx& attr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                       const wxRichTextAdvancedAttr& advancedAttr,
#endif
                                       bool removeStyle = false, bool forceParagraphStyle = false);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    virtual void ApplyStyleToSelection(const wxRichTextRange& range, const wxTextAttrEx& attr, bool removeStyle = false, bool forceParagraphStyle = false);
#endif

    virtual void ApplyStyleToSelection(const wxRichTextRange& range, const wxTextAttrEx& attr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                       const wxRichTextAdvancedAttr& advancedAttr,
#endif
                                       bool removeStyle = false, bool forceParagraphStyle = false);

    /// How much font sizes should be 'scaled' - in fact it just adds an increment
    int GetFontSizeIncrement() const { return m_fontSizeIncrement; }
    void SetFontSizeIncrement(int inc) { m_fontSizeIncrement = inc; }

    /// Replace for wxRichTextCtrl's SetAndShowDefaultStyle, that takes into account
    /// named styles
    bool SetAndShowDefaultStyle(const wxRichTextAttr& attr);

#if wxRICHTEXT_USE_STYLE_COMBOBOX
    wxRichTextStyleComboBox* GetStyleComboCtrl() const { return m_styleComboCtrl; }
    void SetStyleComboCtrl(wxRichTextStyleComboBox* combo) { m_styleComboCtrl = combo; }
#else
    wxRichTextStyleComboCtrl* GetStyleComboCtrl() const { return m_styleComboCtrl; }
    void SetStyleComboCtrl(wxRichTextStyleComboCtrl* combo) { m_styleComboCtrl = combo; }
#endif

#ifdef wxHAVE_RICHTEXT2
    wxRichTextFontSizeComboBox* GetPointSizeComboBox() const { return m_pointSizeComboBox; }
    void SetPointSizeComboBox(wxRichTextFontSizeComboBox* combo) { m_pointSizeComboBox = combo; }
#else
    wxComboBox* GetPointSizeComboBox() const { return m_pointSizeComboBox; }
    void SetPointSizeComboBox(wxComboBox* combo) { m_pointSizeComboBox = combo; }
#endif
    wxRichTextFontNameComboBox* GetFaceNameComboBox() const { return m_facenameComboBox; }

    void SetFaceNameComboBox(wxRichTextFontNameComboBox* combo) { m_facenameComboBox = combo; }

    /// Update the style combobox
    void UpdateStyleCombo(wxRichTextStyleSheet* sheet);

    /// Gets the selection or if none, the range for the paragraph at the caret position
    virtual wxRichTextRange GetSelectionOrParagraphRange() const;

    /// Get the combined character (only) style for a range. Implemented here because
    /// wxRichTextParagraphLayoutBox::GetStyleForRange gets the paragraph style as well,
    /// and we don't want that.
    
    /// *** Note that this is not recursive, and so assumes that content inside a paragraph is not itself
    /// nested.
    
    static bool GetCharacterStyleForRange(wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range1,
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                                    wxRichTextAttr& style
#else
                                    wxTextAttrEx& style
#endif
        );

    /// Get the combined paragraph (only) style for a range. Implemented here because
    /// wxRichTextParagraphLayoutBox::GetStyleForRange gets combined styles.
    
    static bool GetParagraphStyleForRange(wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range1,
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                                                                wxRichTextAttr& style
#else
                                                                wxTextAttrEx& style
#endif
        );
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    static bool GetAdvancedParagraphStyleForRange(wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range1,
                                                                wxRichTextAdvancedAttr& style);
#endif

    /// Gets the facename string cache
    static wxArrayString& GetFacenameCache() { return sm_facenameCache; }

    /// Updates the facename string cache if necessary
    static bool UpdateFacenameCache(bool force = false);

    /// Determine whether this should be a promotion/demotion or a real indent.
    virtual bool IsListIndentOperation() const;

    /// Remove URL on reset, for compatibility with e.g. WC2
    static bool GetRemoveURLOnReset() { return sm_removeURLOnReset; }

    /// Remove URL on reset, for compatibility with e.g. WC2
    static void SetRemoveURLOnReset(bool b) { sm_removeURLOnReset = b; }

    /// Set the drop target
    virtual void AddDropTarget();

    /// Show the style manager
    virtual void EditStyles();

// Secondary editing functions - for popups

    /// Called before editing takes place.
    virtual bool BeforeSecondaryEditing(wxRichTextCtrl* WXUNUSED(ctrl)) { return false; }

    /// Called after editing has taken place (for example just before an editing dialog is closed).
    virtual bool AfterSecondaryEditing(wxRichTextCtrl* WXUNUSED(ctrl)) { return false; }

    /// Create a secondary container window.
    virtual wxRichTextEditorContainerWindow* CreateSecondaryContainerWindow(wxWindow* WXUNUSED(parent)) { return NULL; }

    /// Is this the primary container? (i.e. not a dialog containing an editor)
    bool IsPrimaryContainer() const { return m_isPrimaryContainer; }
    void SetIsPrimaryContainer(bool prim) { m_isPrimaryContainer = prim; }

    /// Is this a secondary container?
    bool IsSecondaryContainer() const { return !IsPrimaryContainer(); }

    /// Set/get the primary container
    void SetPrimaryContainer(wxRichTextEditorContainerWindow* primary) { m_primaryContainer = primary; }
    wxRichTextEditorContainerWindow* GetPrimaryContainer() const { return m_primaryContainer; }

    /// Set/get the secondary container, e.g. an open dialog with text editor
    void SetSecondaryContainer(wxRichTextEditorContainerWindow* secondary) { m_secondaryContainer = secondary; }
    wxRichTextEditorContainerWindow* GetSecondaryContainer() const { return m_secondaryContainer; }

    /// Returns the rich text container that is the parent of the rich text container,
    /// in case permanent and transient containers are both used.
    virtual wxRichTextEditorContainerWindow* GetActualRichTextContainerWindow() { return this; }

    /// Apply rich text to the control.
    /// Override this to do app-specific processing, such as using a merged style sheet instead
    /// of the one passed.
    virtual bool SetRichText(const wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet);

    /// Get the rich text from the control
    /// Override this to do app-specific processing.
    virtual bool GetRichText(wxRichTextBuffer& buffer);

    /// Get the formatting dialog options
    int GetFormattingOptions() const { return m_formattingOptions; }
    void SetFormattingOptions(int options) { m_formattingOptions = options; }
    bool HasFormattingOption(int option) const { return ((m_formattingOptions & option) != 0); }

//// Implementation

    /// Inserts the picture.
    virtual bool InsertPicture(const wxString& filename);

    /// Get size of image to insert into the document
    virtual wxSize GetInsertedPictureSize(const wxImage& image);
    static wxSize DoGetInsertedPictureSize(const wxImage& image, wxRichTextEditorContainerWindow* containerWindow);

    DECLARE_CLASS(wxRichTextEditorContainerWindow)
    DECLARE_EVENT_TABLE()

protected:
    wxString                    m_toolbarName;
    wxBestCustomisableToolBar*  m_toolBar;
    wxRichTextCtrlEx*           m_richTextCtrl;
#if wxRICHTEXT_USE_STYLE_COMBOBOX
    wxRichTextStyleComboBox*    m_styleComboCtrl;
#else
    wxRichTextStyleComboCtrl*   m_styleComboCtrl;
#endif
#ifdef wxHAVE_RICHTEXT2
    wxRichTextFontSizeComboBox* m_pointSizeComboBox;
#else
    wxComboBox*                 m_pointSizeComboBox;
#endif
    wxRichTextFontNameComboBox* m_facenameComboBox;
    bool                        m_editorEnabled;
    //wxImageCache*               m_imageCache;
#if 0
    static wxString             sm_imageDir;
    static wxRect               sm_imageBrowserRect;
    static int                  sm_imageBrowserSashSize;
#endif
    static wxImageBrowserSettings* sm_localImageBrowserSettings;

    bool                        m_useAutoStyles;
    int                         m_fontSizeIncrement;
    bool                        m_isPrimaryContainer;
    int                         m_formattingOptions;
    wxRichTextEditorContainerWindow* m_primaryContainer;
    wxRichTextEditorContainerWindow* m_secondaryContainer;
    static wxArrayString                    sm_facenameCache;
    static bool                             sm_removeURLOnReset;
    static wxImageBrowserSettings*          sm_imageBrowserSettings;
    static wxToolBarCustomisationManager*   sm_toolbarCustomisationManager;
    static wxRichTextEditorCustomisations*  sm_richTextEditorCustomisations;
};

/*!
 * wxRichTextCtrlEx class declaration
 * Further functionality including overriding OnUpdatePaste to avoid
 * calling wxClipboard::IsSupported on wxGTK.
 */

class wxRichTextCtrlEx: public wxRichTextCtrl
{
    DECLARE_CLASS( wxRichTextCtrlEx )
    DECLARE_EVENT_TABLE()

public:
// Constructors

    wxRichTextCtrlEx( ) { Init(); }
    wxRichTextCtrlEx( wxWindow* parent, wxWindowID id = -1, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxRE_MULTILINE, const wxValidator& validator = wxDefaultValidator, const wxString& name = wxTextCtrlNameStr);
    ~wxRichTextCtrlEx( );

    /// Initializes variables
    void Init();

    /// Overrides paste to avoif wxGTK reentrancy
    void OnUpdatePaste(wxUpdateUIEvent& event);
    //void OnPaste(wxCommandEvent& event);

    void OnCut(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);

    void OnCharacter(wxRichTextEvent& event);
    void OnReturn(wxRichTextEvent& event);

    /// Is clipboard checking fast enough to use in UI updates?
    static bool IsClipboardCheckingFast();

    virtual bool DoCopy();
    virtual void Copy();
    virtual void Cut();
    virtual void Paste();
    // the name Clear is already taken, this is for the Delete command
    virtual void DoClear();

    virtual bool CanCopy() const;
    virtual bool CanCut() const;
    virtual bool CanClear() const;
    virtual bool CanPaste() const;

    /// Really need this to be implemented in wxRTC - clear everything regardless of focus object.
    virtual void ClearAll();

    virtual bool CopyToClipboard(const wxRichTextRange& range);

    /// Copies from a composite object to the clipboard
    static bool CopyToClipboard(wxRichTextCtrl* ctrl, wxRichTextParagraphLayoutBox* richTextObj, const wxRichTextRange& range, wxRichTextEditorContainerWindow* containerWindow);

    /// Copies bitmap data to clipboard
    static bool CopyImageToClipboard(wxDataObjectComposite* composite, wxRichTextImage* richTextImage);
#ifdef wxHAVE_RICHTEXT2
    static bool CopyImageToClipboard(wxDataObjectComposite* composite, wxRichTextImageField* richTextImage);
#endif

    /// Opens the clipboard, calls DoPasteFromClipboard, and closes the clipboard
    virtual bool PasteFromClipboard(int pos, int flags);
    
    /// Implements the paste
    virtual bool DoPasteFromClipboard(int pos, int flags);

    virtual bool CanPasteUnformatted() const;
    virtual bool CanPasteFromClipboard() const;
    virtual bool PasteUnformatted();

    /// Paste from text
    bool PasteFromText(int pos, int flags);

#ifdef wxHAVE_RICHTEXT2
    // *** START MAIN PASTE FUNCTIONS ***

    /// Paste formatted content from HTML data
    bool PasteFromHTML(int pos, int flags);

    static bool HTMLToBuffer(HTMLDataObject& dataObject, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet = NULL);

    /// Paste formatted content from ODT data
    bool PasteFromODT(int pos, int flags);

#if wxUSE_NATIVE_CLIPBOARD
    /// Paste DOCX from native data object
    bool PasteFromDOCX(int pos, int flags);
#endif

    /// Paste from binary (wxRTC) rich text
    bool PasteFromBinaryRichText(int pos, int flags);

    /// Paste from older rich text format
    bool PasteFromOldRichText(int pos, int flags);

    /// Paste from MathML
    bool PasteFromMathML(int pos, int flags);

    /// Paste from SVG
    bool PasteFromSVG(int pos, int flags);

    /// Paste from PNG
    bool PasteFromPNG(int pos, int flags);

    /// Paste from bitmap
    bool PasteFromBitmap(int pos, int flags);

    // *** END MAIN PASTE FUNCTIONS ***

    /// Allow some direct pasting functionality to be switched off

    static bool GetPasteHTMLEnabled() { return sm_pasteHTMLEnabled; }
    static void SetPasteHTMLEnabled(bool b) { sm_pasteHTMLEnabled = b; }

    static bool GetPasteODTEnabled() { return sm_pasteODTEnabled; }
    static void SetPasteODTEnabled(bool b) { sm_pasteODTEnabled = b; }

    static bool GetPasteDOCXEnabled() { return sm_pasteDOCXEnabled; }
    static void SetPasteDOCXEnabled(bool b) { sm_pasteDOCXEnabled = b; }

    /// Paste additional bitmap for SVG or MathML pasting
    static bool PasteAdditionalDrawingObjectFormats(wxRichTextDrawingInfo& drawingInfo);
    
    /// Convert ODT data to a buffer
    static bool ODTToBuffer(const wxEmbeddedODTData& odtData, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet = NULL);

    /// Paste formatted content from ODT data
    bool PasteFromODT(int pos, const wxEmbeddedODTData& odtData, wxString& errorMsg);

    /// Paste a buffer into the control, updating UI if styles changed
    virtual bool DoPasteBuffer(wxRichTextBuffer& buffer, int pos);

#if wxUSE_NATIVE_CLIPBOARD
    bool PasteFromDOCX(int pos, const wxString& importPath, wxString& errorMsg);
    bool PasteFromDOCX(int pos, wxInputStream& stream, wxString& errorMsg);

    /// Convert DOCX data to a buffer
    static bool DOCXToBuffer(const wxString& importPath, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet = NULL);
    static bool DOCXToBuffer(wxInputStream& stream, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet = NULL);
#endif
#endif

#ifdef wxHAVE_RICHTEXT2
    /// Returns @true if we can edit the object's properties via a GUI.
    virtual bool CanEditProperties(wxRichTextObject* obj) const;

    /// Edits the object's properties via a GUI.
    virtual bool EditProperties(wxRichTextObject* obj, wxWindow* parent);
    
    /// Do custom processing on left click instead of editing properties.
    /// If this returns false, EditProperties will be called instead.
    virtual bool ProcessLeftClick(wxRichTextObject* obj, wxRichTextEvent& event) { return false; }
    
    /// Edits image properties.
    virtual bool EditImageProperties(wxRichTextObject* obj, wxWindow* parent);

    /// Edits box properties.
    virtual bool EditBoxProperties(wxRichTextObject* obj, wxWindow* parent);

    /// Edits box properties, returning a new object if successful. The
    /// calling code should apply this object to the old object or insert it
    /// if a new object.
    virtual wxRichTextBox* DoEditBoxProperties(wxRichTextObject* obj, const wxRichTextAttr& defaultAttr, wxWindow* parent);

    /// Edit properties via a GUI
    virtual bool EditCellProperties(wxRichTextObject* obj, wxWindow* parent);

    /// Edit tag object properties
    //virtual bool EditTagProperties(wxRichTextObject* obj, wxWindow* parent);

    /// Gets the object's properties menu label.
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* obj);

    /// Processes mouse movement in order to change the cursor
    virtual bool ProcessMouseMovement(wxRichTextParagraphLayoutBox* container, wxRichTextObject* obj, long position, const wxPoint& pos);

    void OnLeftClick(wxRichTextEvent& event);
    void OnLeftMouseClick(wxMouseEvent& event);
    void OnRightClick(wxMouseEvent& event);
    void OnDropFiles(wxDropFilesEvent& event);

    /// Do navigation with the tab character
    bool ProcessTabCharacter(int flags);

    /// Override selected content deletion to deal with table cells
    virtual bool DeleteSelectedContent(long* newPos= NULL);

    /// A helper for DeleteSelectedContent, and also passes more info back for use in pasting.
    enum { DeleteSelection_None = 0, DeleteSelection_ColsEnd = 0x01, DeleteSelection_RowsEnd = 0x02, DeleteSelection_TableSelected = 0x04 };
    virtual bool DoDeleteSelectedContent(long* newPos, int& flags);

    /// Override backspace key processing. TODO: must tease out Del processing also.
    virtual bool ProcessBackKey(wxKeyEvent& event, int flags);

    /// Implements layout. An application may override this to perform operations before or after layout.
    /// Overriding to support special markup.
    virtual void DoLayoutBuffer(wxRichTextBuffer& buffer, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int flags);

    /// Mark objects that are within special tags such as notes.
    /// If markersOnly is true, only do this for invisible "marker" tags used for special highlighting.
    void MarkupObjectsWithinTags(wxRichTextParagraphLayoutBox& box, bool markersOnly = false);

    /// Find the first start tag with markup ability, from this object backwards.
    static wxRichTextObject* FindStartTagWithFormatting(wxRichTextObject* obj, wxRichTextSpecialObjectTemplate** templ);
#endif

    /// Filter out special objects
    virtual bool SetDefaultStyle(const wxTextAttrEx& style);

    // Force any pending layout due to large buffer NOW IMPLEMENTED IN wxRichTextCtrl
    // void ForceDelayedLayout();

    virtual wxRichTextEditorContainerWindow* FindContainerWindow() const;

    /// Paint the background
    virtual void PaintBackground(wxDC& dc);

    /// Note that this function is not virtual in wxWidgets yet, so if adopting wxWidgets wxRTC, ensure
    /// the name change/virtual keyword are both included in wxRTC.
    virtual bool DoProcessDelayedImageLoading(const wxRect& screenRect, wxRichTextParagraphLayoutBox* box, int& loadCount);

#ifdef wxHAVE_RICHTEXT2
    /// Intercept key presses before processing by the control
    void OnPreprocessCharacter(wxRichTextEvent& event);
#endif

    /// Enhanced context menu
    void OnContextMenu(wxContextMenuEvent& event);

    /// Handle spelling commands from special spelling menu
    void OnSpellingContextMenu(wxCommandEvent& event);

    /// Respond to paragraph style command from context menu
    void OnStyle(wxCommandEvent& event);

    /// Respond to character style command from context menu
    void OnCharacterStyle(wxCommandEvent& event);

#ifdef wxHAVE_RICHTEXT2
    /// Respond to box style command from context menu
    void OnBoxStyle(wxCommandEvent& event);
#endif

    /// Set default paragraph style when the buffer is reset
    void OnBufferReset(wxRichTextEvent& event);

    void OnClear(wxCommandEvent& event);
    void OnUpdateClear(wxUpdateUIEvent& event);

    void OnPasteUnformatted(wxCommandEvent& event);
    void OnUpdatePasteUnformatted(wxUpdateUIEvent& event);

#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    // Respond to tooltip events.
    void OnTooltipTimer(wxTimerEvent& event);
#endif

    void OnIdle(wxIdleEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

    /// Find caret position for current mouse position
    int FindCaretPositionForMousePosition(const wxPoint& pos, bool caretAtLineStart);

    /// extended style setting operation with flags including:
    /// wxRICHTEXT_SETSTYLE_WITH_UNDO, wxRICHTEXT_SETSTYLE_OPTIMIZE, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY
    /// see richtextbuffer.h for more details.
    virtual bool SetStyleEx(long start, long end, const wxTextAttrEx& style, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);
    virtual bool SetStyleEx(const wxRichTextRange& range, const wxTextAttrEx& style, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);
    virtual bool SetStyleEx(const wxRichTextRange& range, const wxRichTextAttr& style, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);
#ifdef wxHAVE_RICHTEXT2
    /// Sets the attributes for a single object
    virtual void SetStyle(wxRichTextObject *obj, const wxRichTextAttr& textAttr);
    /// Also override other SetStyle functions to keep the compiler happy
    virtual bool SetStyle(long start, long end, const wxTextAttr& style) { return wxRichTextCtrl::SetStyle(start, end, style); }
    virtual bool SetStyle(long start, long end, const wxRichTextAttr& style) { return wxRichTextCtrl::SetStyle(start, end, style); }
    //virtual bool SetStyle(const wxRichTextRange& range, const wxTextAttr& style) { return wxRichTextCtrl::SetStyle(range, style); }
    virtual bool SetStyle(const wxRichTextRange& range, const wxRichTextAttr& style) { return wxRichTextCtrl::SetStyle(range, style); }

    // Override to use multiple cell selections
    virtual bool ApplyStyle(wxRichTextStyleDefinition* def);
#endif
    virtual bool SetListStyle(const wxRichTextRange& range, wxRichTextListStyleDefinition* def, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int startFrom = 1, int specifiedLevel = -1);

    /// Promote the list items within the given range. promoteBy can be a positive or negative number, e.g. 1 or -1
    /// def/defName can be NULL/empty to indicate that the existing list style should be used.
    /// These must be overridden since they are called by OnChar when tab/shift tab is pressed.
    virtual bool PromoteList(int promoteBy, const wxRichTextRange& range, wxRichTextListStyleDefinition* def = NULL, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int specifiedLevel = -1);
    virtual bool PromoteList(int promoteBy, const wxRichTextRange& range, const wxString& defName, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int specifiedLevel = -1);

    /// Clears character and automatic paragraph style formatting, with different behaviour
    /// depending on what's selected and what formatting exists.
    virtual void ClearFormatting(bool favourCharacterStyleRemoval = false, bool onlyDirectFormatting = false);

    /// Writes an image, returning the image object.
    virtual wxRichTextImage* WriteImageEx(const wxRichTextImageBlock& imageBlock,
                            const wxRichTextAttr& textAttr = wxRichTextAttr());

    /// Context menu creation
    virtual void CreateContextMenu();

    /// Custom rich text menu items
    virtual void CreateCustomContentMenuItems(wxMenu* menu) {}

    /// Create formatting menu items (font, paragraph, styles, maybe table)
    virtual void CreateFormattingMenuItems(wxMenu* menu);

    /// Set the default paragraph style for the whole control
    void SetDefaultParagraphStyle(const wxString& style);
    const wxString& GetDefaultParagraphStyle() const { return m_defaultParagraphStyle; }

    /// Virtual function that can be overridden to do special processing when applying a string containing XML.
    /// For example, a style sheet may be re-applied and the buffer scaled.
    virtual bool ApplyText(const wxString& text);

    /// Preferred bitmap type for pasting
    static int GetPreferredBitmapType() { return m_preferredBitmapType; }
    static void SetPreferredBitmapType(int bitmapType) { m_preferredBitmapType = bitmapType; }

    /// Object right-clicked over
    wxRichTextObject* GetContextObject() const { return m_contextObject; }
    void SetContextObject(wxRichTextObject* obj) { m_contextObject = obj; }

    /// Get auto-replace database
    wxRichTextAutoReplaceDatabase* GetAutoReplaceDatabase() const { return m_autoReplaceDatabase; }
    void SetAutoReplaceDatabase(wxRichTextAutoReplaceDatabase* db) { m_autoReplaceDatabase = db; }

    /// Position right-clicked over
    long GetContextPosition() const { return m_contextPosition; }
    void SetContextPosition(long pos) { m_contextPosition = pos; }

    /// Sets the value without triggering updates
    void SetValueNoUpdate(const wxString& text);

    // Set the ignore-update flag
    void SetIgnoreUpdate(bool ignoreUpdate) { m_ignoreUpdate = ignoreUpdate; }

    // Get the ignore-update flag
    bool GetIgnoreUpdate() const { return m_ignoreUpdate ; }

    // Clear the text and don't process the update
    void ClearNoUpdate();

#if !defined(wxHAVE_RICHTEXT2)
    /// Does all of the selection, or the current caret position, have this wxTextAttrEffects flag(s)?
    bool DoesSelectionHaveTextEffectFlag(int flag);
#endif

    // Additional accessors
    virtual bool IsSelectionSuperscript();
    virtual bool IsSelectionSubscript();
    virtual bool IsSelectionCaps();
    virtual bool IsSelectionSmallCaps();
    virtual bool IsSelectionStrikethrough();

    /// Force fast clipboard checking, e.g. for Mac
    static      bool GetForceFastClipboardChecking() { return sm_forceFastClipboardChecking == 1; }
    static      void SetForceFastClipboardChecking(bool b) { b ? sm_forceFastClipboardChecking = 1 : sm_forceFastClipboardChecking = 0; }

    /// Switches highlighting on and off
    static      bool IsCustomHighlightingEnabled() { return sm_enableHighlighting; }
    static      void EnableCustomHighlighting(bool b) { sm_enableHighlighting = b; }

    /// Switches special highlighting on and off, to save processing
    static      bool IsSpecialHighlightingEnabled() { return sm_enableSpecialHighlighting; }
    static      void EnableSpecialHighlighting(bool b) { sm_enableSpecialHighlighting = b; }

    /// Switches coloured character style highlighting on and off, to save processing
    static      bool IsStyleHighlightingEnabled() { return sm_enableStyleHighlighting; }
    static      void EnableStyleHighlighting(bool b) { sm_enableStyleHighlighting = b; }

    /// Switches symbol replacement on and off, to save processing
    static      bool IsSymbolReplacementEnabled() { return sm_enableSymbolReplacement; }
    static      void EnableSymbolReplacement(bool b) { sm_enableSymbolReplacement = b; }

#ifdef wxHAVE_RICHTEXT2
    bool GetAutomaticSpellChecking() const { return m_automaticSpellChecking; }
    void SetAutomaticSpellChecking(bool b) { m_automaticSpellChecking = b; }
#endif

#ifdef wxHAVE_RICHTEXT2
    /// Allows the control to reflect undo/redo shortcut customisation
    static wxShortcutManager* GetShortcutManager() { return sm_shortcutManager; }
    static void SetShortcutManager(wxShortcutManager* manager) { sm_shortcutManager = manager; }
#else
    static wxShortcutManager* GetShortcutManager() { return NULL; }
#endif

    /// Switches table and box guidelines on or off according to highlight settings
    void EnableGuidelines(bool enableHighlighting);

#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    wxHtmlToolTip* GetHtmlToolTip() const { return m_htmlToolTip; }
    void CancelPendingHtmlToolTip();
    void HideHtmlToolTip();
#endif

#ifdef wxHAVE_RICHTEXT2
    wxRichTextObject* GetObjectForLogicalPosition(const wxPoint& logicalPt);
    wxPoint GetPhysicalPositionForObject(wxRichTextObject* obj);

    /// A special highlight that can be used to highlight e.g. spoken text
    /// without requiring a complete layout (assuming no text-size-changing attributes).
    /// Works in combination with highlighting system and invisible marker tags.

    /// Shows the special highlight.
    bool ShowSpecialHighlight(const wxString& id, bool hideExisting = true, bool refresh = true, bool ensureVisible = true);

    /// Hides the special highlight.
    bool HideSpecialHighlight(const wxString& id, bool refresh = true);

    /// Removes all markers, returning the number removed.
    int RemoveAllHighlightMarkers(bool refresh = true);

    /// Sets/gets the bookmark/id for the current special highlight.
    const wxString& GetSpecialHighlightId() const { return m_specialHighlightId; }
    void SetSpecialHighlightId(const wxString& id) { m_specialHighlightId = id; }

    /// Attributes to be used for the special highlight.
    const wxRichTextAttr& GetSpecialHighlightAttr() const { return m_specialHighlightAttr; }
    void SetSpecialHighlightAttr(const wxRichTextAttr& attr) { m_specialHighlightAttr = attr; }

    /// Set the global line height
    static void SetGlobalLineHeight(int height) { sm_globalLineHeight = height; }
    static int GetGlobalLineHeight() { return sm_globalLineHeight; }
#endif
    static bool GetCopyPNGToClipboard() { return sm_copyPNGToClipboard; }
    static void SetCopyPNGToClipboard(bool b) { sm_copyPNGToClipboard = b; }
    
    /// Get the (enhanced) control containing the object
    static wxRichTextCtrlEx* GetRichTextCtrl(wxRichTextObject* obj);

    /// Create accelerators in case no menus are available
    virtual void SetAccelerators();

protected:

    wxString            m_defaultParagraphStyle;
    static int          m_preferredBitmapType;
    static int          sm_forceFastClipboardChecking; // -1: not set. 0
    static bool         sm_copyPNGToClipboard;

    static bool         sm_pasteHTMLEnabled;
    static bool         sm_pasteODTEnabled;
    static bool         sm_pasteDOCXEnabled;

    static bool         sm_enableHighlighting;
    static bool         sm_enableSpecialHighlighting;
    static bool         sm_enableStyleHighlighting;
    static bool         sm_enableSymbolReplacement;

    wxMenu*             m_contextMenuEx;

    /// Object right-clicked over
    wxRichTextObject*   m_contextObject;

    /// Position right-clicked over
    long                m_contextPosition;

    /// Instructs the control not to respond to events
    bool                m_ignoreUpdate;

    wxRichTextAutoReplaceDatabase*  m_autoReplaceDatabase;

#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    wxHtmlToolTip*      m_htmlToolTip;
    wxRichTextObject*   m_currentTipObject;
    wxRichTextObject*   m_requestedTipObject;
    wxTimer             m_toolTipTimer;
    wxPoint             m_toolTipLogicalPosition;
#endif

#ifdef wxHAVE_RICHTEXT2
    // A special highlight that can be used to highlight e.g. spoken text
    // without requiring a complete layout (assuming no text-size-changing attributes).
    // Works in combination with highlighting system and invisible marker tags.
    wxString            m_specialHighlightId;
    wxRichTextAttr      m_specialHighlightAttr;
    static int          sm_globalLineHeight;
#endif

#ifdef wxHAVE_RICHTEXT2
    bool                m_automaticSpellChecking;
    wxRichTextActiveSpellCheckHelper m_automaticSpellCheckingHelper;
#endif

    // Context menu: for alphabetic ordering
    wxArrayString       m_paragraphStyleNames;
    wxArrayString       m_characterStyleNames;
    wxArrayString       m_boxStyleNames;
#ifdef wxHAVE_RICHTEXT2
    static wxShortcutManager*  sm_shortcutManager;
#endif
};

#define wxRICHTEXTCTRLEX_COMMAND_RANGE_START 30000
#define wxRICHTEXTCTRLEX_COMMAND_RANGE_END   30100

#define wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_START 30101
#define wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_END   30200

#define wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_START 30201
#define wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_END   30300

// ----------------------------------------------------------------------------
// wxRichTextFontDialog: a substitute for wxFontDialog
// ----------------------------------------------------------------------------

class wxRichTextFontDialog: public wxFontDialogBase
{
public:
    wxRichTextFontDialog() : wxFontDialogBase() { Init(); /* must be Create()d later */ }
    wxRichTextFontDialog(wxWindow *parent)
        : wxFontDialogBase(parent) { Init(); Create(parent); }
    wxRichTextFontDialog(wxWindow *parent, const wxFontData& data)
        : wxFontDialogBase(parent, data) { Init(); Create(parent, data); }

    void Init() { m_title = _("Font"); }

    virtual int ShowModal();

    virtual void SetTitle( const wxString& title) { m_title = title; }
    virtual wxString GetTitle() const { return m_title; }

protected:
    wxString    m_title;

    DECLARE_DYNAMIC_CLASS_NO_COPY(wxRichTextFontDialog)
};

/*!
 * wxRichTextStyleListBoxEnh class declaration
 * A listbox to display styles, with context menu, based on wxRichTextStyleListBox.
 * Actually, now independent of wxRichTextStyleListBox so can implement further
 * functionality.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextStyleListBoxEnh: public wxHtmlListBox
{
    DECLARE_CLASS(wxRichTextStyleListBoxEnh)
    DECLARE_EVENT_TABLE()

public:
    /// Which type of style definition is currently showing?
    enum wxRichTextStyleType
    {
        wxRICHTEXT_STYLE_ALL,
        wxRICHTEXT_STYLE_PARAGRAPH,
        wxRICHTEXT_STYLE_CHARACTER,
        wxRICHTEXT_STYLE_LIST,
        wxRICHTEXT_STYLE_BOX
    };

    wxRichTextStyleListBoxEnh()
    {
        Init();
    }
    wxRichTextStyleListBoxEnh(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    virtual ~wxRichTextStyleListBoxEnh();

    void Init();

    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    /// Creates a suitable HTML fragment for a definition
    virtual wxString CreateHTML(wxRichTextStyleDefinition* def) const;

    /// Adds extra information to style name if necessary
    virtual wxString AddExtraToName(const wxString& name, wxRichTextStyleDefinition* def) const;

    /// Associates the control with a style sheet
    void SetStyleSheet(wxRichTextStyleSheet* styleSheet) { m_styleSheet = styleSheet; }
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }

    /// Associates the control with a wxRichTextCtrl
    void SetRichTextCtrl(wxRichTextCtrl* ctrl) { m_richTextCtrl = ctrl; }
    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }

    /// Get style for index
    wxRichTextStyleDefinition* GetStyle(size_t i) const ;

    /// Get style string type: "C", "P", "L", "B"
    wxString GetStyleString(size_t i) const ;

    // Auto-select from style under caret in idle time
    void OnIdle(wxIdleEvent& event);

    void OnChar(wxKeyEvent& event);

    /// Get actual RTC style for index
    wxRichTextStyleDefinition* GetActualStyle(size_t i) const;
    
    // Get actual RTC style for definition in the document style sheet
    wxRichTextStyleDefinition* GetActualStyle(wxRichTextStyleDefinition* def) const;

    /// Get index for style name
    int GetIndexForStyle(const wxString& name) const ;

    /// Set selection for string, returning the index.
    int SetStyleSelection(const wxString& name);

    /// Updates the list
    void UpdateStyles();

    /// Apply the style by index in the palette
    void ApplyStyle(int i);

    /// Apply the style by definition (in the RTC)
    void ApplyStyle(wxRichTextStyleDefinition* def);

    /// Apply the style by original definition in the style sheet.
    /// We have to find the corresponding style in the RTC and apply that,
    /// since the RTC style may have been manipulated, e.g. point size scaled.
    void ApplyStyleFromOriginalStyleSheet(wxRichTextStyleDefinition* def);

    /// Left click
    void OnLeftDown(wxMouseEvent& event);

    /// Left double-click
    void OnLeftDoubleClick(wxMouseEvent& event);

    /// Convert units in tends of a millimetre to device units
    int ConvertTenthsMMToPixels(wxDC& dc, int units) const;

    /// Can we set the selection based on the editor caret position?
    /// Need to override this if being used in a combobox popup
    virtual bool CanAutoSetSelection() { return m_autoSetSelection; }
    virtual void SetAutoSetSelection(bool autoSet) { m_autoSetSelection = autoSet; }

    /// Set whether the style should be applied as soon as the item is selected (the default)
    void SetApplyOnSelection(bool applyOnSel) { m_applyOnSelection = applyOnSel; }
    bool GetApplyOnSelection() const { return m_applyOnSelection; }

    /// Set the style type to display
    void SetStyleType(wxRichTextStyleType styleType);
    wxRichTextStyleType GetStyleType() const { return m_styleType; }

    /// Helper for listbox and combo control
    static wxString GetStyleToShowInIdleTime(wxRichTextCtrl* ctrl, wxRichTextStyleType styleType);

    virtual wxColour GetSelectedTextBgColour(const wxColour& bg) const;
    virtual wxColour GetSelectedTextColour(const wxColour& fg) const;

    // The base HTML list box doesn't have this accessor.
    void SetSelectedTextColour(const wxColour& fg) { m_selectedFgColour = fg; }

    // Draw the outline in a less aggressive colour
    void OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const;

    /// JACS
    /// Get/set style names
    const wxArrayString& GetStyleNames() const { return m_styleNames; }
    wxArrayString& GetStyleNames() { return m_styleNames; }
    void SetStyleNames(const wxArrayString& styles) { m_styleNames = styles; }

    /// Work around protected SendSelectedEvent
    void DoSendSelectedEvent() { SendSelectedEvent(); }

    /// Separator for storing type info
    static wxChar GetTypeSeparator();

private:

    wxRichTextStyleSheet*   m_styleSheet;
    wxRichTextCtrl*         m_richTextCtrl;
    bool                    m_applyOnSelection; // if true, applies style on selection
    wxRichTextStyleType     m_styleType; // style type to display
    bool                    m_autoSetSelection;
    wxArrayString           m_styleNames;

protected:
    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    // New to this control
    wxMouseEvent    m_lastMouseEvent;
    wxColour        m_selectedFgColour;
};

// Search helper
class wxRichTextStyleListCtrlSearchHelper: public wxListSearchHelper
{
public:
    wxRichTextStyleListCtrlSearchHelper() { }

    virtual void PerformSearch(wxWindow* win, const wxString& text);
    virtual void HighlightMatch(wxWindow* win, const wxString& match);

public:    
};


/*!
 * wxRichTextStyleListCtrlEnh class declaration
 * Enhanced style list for use in a palette
 */

// Defined in richtextstyles.h in wxWidgets
// #define wxRICHTEXTSTYLELIST_HIDE_TYPE_SELECTOR     0x1000
#define wxRICHTEXTSTYLELIST_SHOW_MENU_BUTTON     0x2000

#define wxUSE_RICHTEXT_DYNAMIC_DESCRIPTION_SIZE 1

class wxRichTextStyleDescriptionWindow;
class wxRichTextStyleListCtrlEnh: public wxPanel
{
    DECLARE_CLASS(wxRichTextStyleListCtrlEnh)
    DECLARE_EVENT_TABLE()

public:

    /// Constructors
    wxRichTextStyleListCtrlEnh()
    {
        Init();
    }

    wxRichTextStyleListCtrlEnh(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0)
    {
        Init();
        Create(parent, id, pos, size, style);
    }

    /// Constructors
    virtual ~wxRichTextStyleListCtrlEnh();

    /// Member initialisation
    void Init();

    /// Creates the windows
    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    /// Updates the style list box. NOTE: original implementation in wxWidgets is not virtual.
    virtual void UpdateStyles();

    /// Adds extra information to style name if necessary
    virtual wxString AddExtraToName(const wxString& name, wxRichTextStyleDefinition* def) const;

    /// Associates the control with a style sheet
    void SetStyleSheet(wxRichTextStyleSheet* styleSheet);
    wxRichTextStyleSheet* GetStyleSheet() const;

    /// Associates the control with a wxRichTextCtrl
    void SetRichTextCtrl(wxRichTextCtrl* ctrl);
    wxRichTextCtrl* GetRichTextCtrl() const;

    /// Set/get the style type to display
    void SetStyleType(wxRichTextStyleListBoxEnh::wxRichTextStyleType styleType);
    wxRichTextStyleListBoxEnh::wxRichTextStyleType GetStyleType() const;

    /// Get the choice index for style type
    int StyleTypeToIndex(wxRichTextStyleListBoxEnh::wxRichTextStyleType styleType);

    /// Get the style type for choice index
    wxRichTextStyleListBoxEnh::wxRichTextStyleType StyleIndexToType(int i);

    /// Get the listbox
    wxRichTextStyleListBoxEnh* GetStyleListBox() const { return m_styleListBox; }

    /// Get the menu button
    wxWindow* GetMenuButton() const { return m_menuButton; }

    /// Get the style description window
    wxRichTextStyleDescriptionWindow* GetStyleDescriptionWindow() const { return m_styleDescriptionWindow; }

    /// Get the choice
    wxChoice* GetStyleChoice() const { return m_styleChoice; }

    /// Get the search helper
    wxRichTextStyleListCtrlSearchHelper& GetSearchHelper() { return m_searchHelper; }

    /// React to style type choice
    void OnChooseType(wxCommandEvent& event);

    /// Lay out the controls
    void OnSize(wxSizeEvent& event);

    /// Context menu
    void OnContextMenu(wxContextMenuEvent& event);

    /// Override this to show a menu
    virtual bool ShowContextMenu(bool WXUNUSED(showAtItemPosition), const wxPoint& WXUNUSED(pos), wxWindow* WXUNUSED(eventSource) = NULL) { return false; }

    /// Shows or hides the style description window
    virtual void ShowStyleDescriptionWindow(bool show);

    /// Is the style description window shown?
    virtual bool IsStyleDescriptionWindowShown() const;

    /// Update the style description window
    virtual bool UpdateStyleDescription(wxRichTextStyleDefinition* def = NULL);

    /// Gets the HTML string describing the text under the cursor.
    /// If def is non-NULL, use this instead (e.g. to describe the selection
    /// when the list is focused)
    virtual wxString DescribeCurrentStyle(wxRichTextStyleDefinition* def);

    /// Just the content inside the body tags
    virtual wxString DescribeCurrentStyleContent(wxRichTextStyleDefinition* def);

    /// Describes a paragraph style
    virtual wxString DescribeParagraphStyle(wxRichTextParagraphStyleDefinition* def, const wxString& paraName, wxRichTextAttr* attr = NULL);

    /// Describes paragraph attributes, for sharing descriptive code
    virtual wxString DoDescribeParagraphAttributes(const wxRichTextAttr& attr);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Describes paragraph attributes, for sharing descriptive code
    virtual wxString DoDescribeParagraphAttributes(const wxRichTextAttr& attr, const wxRichTextAdvancedAttr& advancedAttr);
#endif

    /// Describes a character style
    virtual wxString DescribeCharacterStyle(wxRichTextCharacterStyleDefinition* def, const wxString& charaName, wxRichTextAttr* attr = NULL);

    /// Describes character attributes, for sharing descriptive code
    virtual wxString DoDescribeCharacterAttributes(const wxRichTextAttr& attr);

#ifdef wxHAVE_RICHTEXT2
    /// Describes style definition properties
    virtual wxString DoDescribeProperties(wxRichTextStyleDefinition* def);
#endif

    /// Describes a list style
    virtual wxString DescribeListStyle(wxRichTextListStyleDefinition* def, const wxString& listName, wxRichTextAttr* attr = NULL);

#ifdef wxHAVE_RICHTEXT2
    /// Describes a box style
    virtual wxString DescribeBoxStyle(wxRichTextBoxStyleDefinition* def, const wxString& boxName, wxRichTextAttr* actualAttr = NULL);

    /// Describes box attributes
    virtual wxString DoDescribeBoxAttributes(const wxRichTextAttr& attr);
#endif

    /// Set the description
    void DoDescribeStyle(bool force = false);

    /// Shows and describes the style in the editor.
    void ShowStyle();

    void OnIdle(wxIdleEvent& event);

    /// Cause OnIdle to refresh the styles description
    void ResetStyleDescription() { m_lastStyles = wxEmptyString; }

    /// Clear style description
    void ClearStyleDescription();

    /// Override to determine read-only status
    virtual bool IsReadOnly() const { return false; }

    /// Ovrrride to use tooltips
    virtual bool IsUsingTooltips() const { return false; }

    /// Temporarily disable style selection when in a modal dialog
    void SetDisableStyleSelection(bool b) { m_disableStyleSelection = b; }
    bool GetDisableStyleSelection() const { return m_disableStyleSelection; }

    void OnSearchTextUpdated(wxCommandEvent& event);
    void OnSearchEnter(wxCommandEvent& event);
    void OnPreviousClick(wxCommandEvent& event);
    void OnSearchPreviousUpdate(wxUpdateUIEvent& event);
    void OnSearchNextClick(wxCommandEvent& event);
    void OnSearchNextUpdate(wxUpdateUIEvent& event);
    //void ShowCurrentResult();
    void DoSearch();
    wxArrayString PerformSearch(const wxString& text) const;

    wxFixedSearchCtrl* GetSearchCtrl() const { return m_searchCtrl; }

    bool GetShowBitmapMenuButton() const { return m_showBitmapMenuButton; }
    void SetShowBitmapMenuButton(bool b) { m_showBitmapMenuButton = b; }

    const wxString& GetMenuLabelText() const { return m_menuLabelText; }
    void SetMenuLabelText(const wxString& label) { m_menuLabelText = label; }

    bool                                m_dontUpdate;

protected:

    wxRichTextStyleListBoxEnh*          m_styleListBox;
    wxRichTextStyleDescriptionWindow*   m_styleDescriptionWindow;
    wxChoice*                           m_styleChoice;
    wxString                            m_lastStyles;
    wxWindow*                           m_menuButton;
    wxSize                              m_sizeAtLastDescription;

    wxFixedSearchCtrl*                  m_searchCtrl;
    wxBitmapButton*                     m_previousCtrl;
    wxBitmapButton*                     m_nextCtrl;
    bool                                m_disableStyleSelection;
    bool                                m_showBitmapMenuButton;
    wxString                            m_menuLabelText;

    wxRichTextStyleListCtrlSearchHelper m_searchHelper;
};

// Temporarily disable selection changes during the scope of the variable
class wxRichTextStyleListCtrlDisabler
{
public:
    wxRichTextStyleListCtrlDisabler(wxRichTextStyleListCtrlEnh* ctrl)
    {
        sm_disabler = this;
        m_ctrl = ctrl;
        m_restoreFocus = true;
        ctrl->SetDisableStyleSelection(true);
    }
    ~wxRichTextStyleListCtrlDisabler();
    
    wxRichTextStyleListCtrlEnh* m_ctrl;
    bool    m_restoreFocus;

    static void DisableFocusRestoration();
    static wxRichTextStyleListCtrlDisabler* sm_disabler;
};


/*!
    @class wxRichTextStyleListCtrlEnhSearchCtrlEventHandler

    An event handler to intercept key events.
 */

class wxRichTextStyleListCtrlEnhSearchCtrlEventHandler: public wxEvtHandler
{
    DECLARE_EVENT_TABLE()
public:

    wxRichTextStyleListCtrlEnhSearchCtrlEventHandler(wxRichTextStyleListCtrlEnh* panel) { m_panel = panel; }

    void OnKeyDown(wxKeyEvent& event);

    wxRichTextStyleListCtrlEnh* m_panel;
};

#define wxRICHTEXT_STYLE_CTRL_SEARCH             30510
#define wxRICHTEXT_STYLE_CTRL_PREVIOUS_RESULT    30511
#define wxRICHTEXT_STYLE_CTRL_NEXT_RESULT        30512

// Window or desribing the current styles
class wxRichTextStyleDescriptionWindow: public wxEnhancedHtmlWindow
{
public:
    wxRichTextStyleDescriptionWindow(wxWindow* parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxBORDER_THEME);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);

    /// Context menu
    void OnContextMenu(wxContextMenuEvent& event);

    /// Have to use this because html window intercepts right click
    void OnRightClick(wxMouseEvent& event);

    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(wxRichTextStyleDescriptionWindow)
};


#if 0
/*
    @class wxRichTextEditingHandler

    A plugin class that allows generic code to implement app-specific
    functionality related to rich text editing, especially style sheet
    manipulation. For example, wxRichTextEditorDialog can use this
    to update the application's style sheets as the user types.

    A container could have a function that will create or return a suitable
    object, initialised with app-specific data such as a document.

    We could have a function IsSecondaryEditor() so we can know whether to disable
    certain functionality, e.g. recursive footnotes don't make sense.

 */

class wxRichTextEditingHandler: public wxEvtHandler
{
public:
    DECLARE_CLASS(wxRichTextEditingHandler)

    wxRichTextEditingHandler() { Init(); }

    void Init();

    /// Called before editing takes place.
    virtual bool OnBeforeEditing(wxRichTextCtrl* WXUNUSED(ctrl), wxRichTextEditorContainerWindow* WXUNUSED(container)) { return false; }

    /// Called after editing has taken place (for example just before an editing dialog is closed).
    virtual bool OnAfterEditing(wxRichTextCtrl* WXUNUSED(ctrl), wxRichTextEditorContainerWindow* WXUNUSED(container)) { return false; }

    /// Create a secondary container window.
    virtual wxRichTextEditorContainerWindow* CreateContainerWindow(wxRichTextEditorContainerWindow* originalContainer, wxWindow* parent) = 0;

#if 0
    /// Called after the style sheet has been edited
    virtual bool OnStyleSheetEdited(wxRichTextCtrl* WXUNUSED(ctrl), wxRichTextEditorContainerWindow* WXUNUSED(container), wxRichTextStyleSheet* WXUNUSED(sheet)) { return false; }

    /// Called after the style sheet has been changed, e.g. by creating an automatic style
    virtual bool OnStyleSheetChanged(wxRichTextCtrl* WXUNUSED(ctrl), wxRichTextEditorContainerWindow* WXUNUSED(container), wxRichTextStyleSheet* WXUNUSED(sheet)) { return false; }

    /// Called after styling in the buffer has changed
    virtual bool OnStylingChanged(wxRichTextCtrl* WXUNUSED(ctrl), wxRichTextEditorContainerWindow* WXUNUSED(container)) { return false; }

    /// Override to get the style sheet to edit
    virtual wxRichTextStyleSheet* GetStyleSheetToEdit(wxRichTextCtrl* WXUNUSED(ctrl), wxRichTextEditorContainerWindow* WXUNUSED(container)) { return NULL; }

    /// Override to get the style sheet to use (unscaled, possibly merged with a document's auto-styles)
    virtual wxRichTextStyleSheet* GetStyleSheetToUse(wxRichTextCtrl* WXUNUSED(ctrl), wxRichTextEditorContainerWindow* WXUNUSED(container)) { return NULL; }
#endif

};
#endif

/**
 @class wxRichTextFontSizeComboBox

 A comboxbox control for editing point sizes in pt or px.
 */

class wxRichTextFontSizeComboBox: public wxComboBox
{
    DECLARE_CLASS(wxRichTextFontSizeComboBox)
    DECLARE_EVENT_TABLE()
public:
    enum { FONT_SIZE_UNITS_UNKNOWN = 0, FONT_SIZE_UNITS_PT = 1, FONT_SIZE_UNITS_PX = 2 };
    
    wxRichTextFontSizeComboBox() { Init(); }

    wxRichTextFontSizeComboBox(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, int style = 0)
    {
        Init();
        Create(parent, id, pos, size, style);
    }

    bool Create(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, int style = 0);

    /// Initialisation
    void Init();

    /// Reacts to selection from the drop-down list
    void DoSelection(wxRichTextEditorContainerWindow* richTextContainer);

    /// Called when the text is changed in the value control
    void DoTextUpdated(wxRichTextEditorContainerWindow* richTextContainer);

    /// Called when the user presses Return
    void DoReturn(wxRichTextEditorContainerWindow* richTextContainer);

    /// Implements UI update
    void DoUpdateTextSize(wxRichTextEditorContainerWindow* richTextContainer, wxUpdateUIEvent& event);

    /// Gets/ses the current units
    int GetUnitsMode() const { return m_unitsMode; }
    void SetUnitsMode(int mode) { m_unitsMode = mode; }

    /// Parses the value entered by the user
    bool Parse(const wxString& str, int& value, int& units);

    /// Helper function that applies the current value to the content,
    /// also setting the current units mode if necessary
    void ApplyCurrentSize(wxRichTextEditorContainerWindow* richTextContainer);

    /// Applies the size to the text
    void ApplySize(wxRichTextEditorContainerWindow* richTextContainer, int value);

    /// Populates the drop-down menu with strings appropriate to
    /// the current units mode
    void PopulateStrings();

protected:
    int             m_unitsMode;
    bool            m_disableUpdates;
    long            m_lastEditedTime;
    wxArrayString   m_ptStrings;
    wxArrayString   m_pxStrings;
};

#ifdef wxHAVE_RICHTEXT2

#include "wx/richtext/richtextformatdlg.h"

// Don't clash with wxRICHTEXT_FORMAT_HELP_BUTTON = 0x1000

#define wxRICHTEXT_FORMAT_PICTURE               0x0400
#define wxRICHTEXT_FORMAT_BOX                   0x0800
#define wxRICHTEXT_FORMAT_REGION                0x2000
#define wxRICHTEXT_FORMAT_OBJECT_PROPERTIES     0x4000
#define wxRICHTEXT_FORMAT_STYLE_PROPERTIES      0x8000
//#define wxRICHTEXT_FORMAT_ADVANCED_PICTURE    0x00010000
#define wxRICHTEXT_FORMAT_TAG_PROPERTIES        0x00010000
#define wxRICHTEXT_FORMAT_MEDIA                 0x00020000
#define wxRICHTEXT_FORMAT_DRAWING               0x00040000
#define wxRICHTEXT_FORMAT_NOTES                 0x00080000
#define wxRICHTEXT_FORMAT_DROPCAPS              0x00100000

/*!
 * Factory for formatting dialog
 */

class wxRichTextEnhancedFormattingDialogFactory: public wxRichTextFormattingDialogFactory
{
public:
    DECLARE_CLASS(wxRichTextEnhancedFormattingDialogFactory)

    wxRichTextEnhancedFormattingDialogFactory() {}
    virtual ~wxRichTextEnhancedFormattingDialogFactory() {}

// Overridables

    /// Create a page, given a page identifier
    virtual wxPanel* CreatePage(int page, wxString& title, wxRichTextFormattingDialog* dialog);

    /// Enumerate all available page identifiers
    virtual int GetPageId(int i) const;

    /// Get the number of available page identifiers
    virtual int GetPageIdCount() const;
};

void wxSetEnhancedFormatDialogFactory();
void wxSetEnhancedDrawingHandler();

class wxRichTextEnhancedTablePropertiesPageFactory: public wxRichTextTablePropertiesPageFactory
{    
public:
    /// Constructor
    wxRichTextEnhancedTablePropertiesPageFactory() {}

    /// Override to create more pages.
    virtual bool CreateAdditionalPages(wxRichTextTablePropertiesDialog* dialog, wxNotebook* parent);

    /// Override to collect data from the table before editing.
    virtual bool Get(wxRichTextTablePropertiesDialog* dialog, wxRichTextTable* table, const wxRichTextTableBlock& block);

    /// Override to set data into the table after editing.
    virtual bool Set(wxRichTextTablePropertiesDialog* dialog, wxRichTextTable* table);

    /// Override to return any changes due to custom pages.
    virtual bool HasChanges(const wxRichTextTablePropertiesDialog* dialog, const wxRichTextTable* table) const;

    wxRichTextObjectPropertiesData m_oldData;
};

#endif

#if wxUSE_DATAOBJ && defined(wxHAVE_RICHTEXT2)

/**
    @class wxOldRichTextBufferDataObject

    Implements a rich text data object for clipboard transfer, compatible with the old
    id (wxShape)

    @library{wxrichtext}
    @category{richtext}

    @see wxDataObjectSimple, wxRichTextBuffer, wxRichTextCtrl
*/

class WXDLLIMPEXP_RICHTEXT wxOldRichTextBufferDataObject: public wxRichTextBufferDataObject
{
public:
    /**
        The constructor doesn't copy the pointer, so it shouldn't go away while this object
        is alive.
    */
    wxOldRichTextBufferDataObject(wxRichTextBuffer* richTextBuffer = NULL);

    /**
        Returns the id for the new data format.
    */
    static const wxChar* GetOldRichTextBufferFormatId() { return ms_oldRichTextBufferFormatId; }

protected:
    static const wxChar*    ms_oldRichTextBufferFormatId;  // our format id
};

#endif
    // wxUSE_DATAOBJ && defined(wxHAVE_RICHTEXT2)

#if wxRICHTEXT_USE_STYLE_COMBOBOX

/*!
 * wxRichTextStyleComboBox
 * A combo for applying styles, but implemented using an ordinary combobox.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextStyleComboBox: public wxComboBox
{
    DECLARE_CLASS(wxRichTextStyleComboBox)
    DECLARE_EVENT_TABLE()

public:
    wxRichTextStyleComboBox()
    {
        Init();
    }

    wxRichTextStyleComboBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = wxCB_READONLY)
    {
        Init();
        Create(parent, id, pos, size, style);
    }

    virtual ~wxRichTextStyleComboBox() {}

    void Init()
    {
        m_sheet = NULL;
        m_ignoreUpdates = false;
        m_richTextCtrl = NULL;
    }

    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    /// Updates the list
    void UpdateStyles();

    /// Associates the control with a style sheet
    void SetStyleSheet(wxRichTextStyleSheet* styleSheet) { m_sheet = styleSheet; }
    wxRichTextStyleSheet* GetStyleSheet() const { return m_sheet; }

    /// Associates the control with a wxRichTextCtrl
    void SetRichTextCtrl(wxRichTextCtrl* ctrl) { m_richTextCtrl = ctrl; }
    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }

    void SetIgnoreUpdates(bool b) { m_ignoreUpdates = b; }
    bool GetIgnoreUpdates() const { return m_ignoreUpdates; }

    /// Auto-select from style under caret in idle time
    void OnIdle(wxIdleEvent& event);

    /// Apply the style
    void OnSelect(wxCommandEvent& event);

protected:
    wxRichTextStyleSheet*   m_sheet;
    wxRichTextCtrl*         m_richTextCtrl;
    bool                    m_ignoreUpdates;
};

#endif
    // wxRICHTEXT_USE_STYLE_COMBOBOX

#if wxRICHTEXT_USE_FONT_CHOICE

/**
 @class wxRichTextFontNameComboBox

 This version adjusts the wxChoice position in a palette or toolbar,
 since it's a pixel too low by default.
 */

class wxRichTextFontNameComboBox: public wxChoice
{
public:
    DECLARE_CLASS(wxRichTextFontNameComboBox)

public:
    wxRichTextFontNameComboBox()
    {
        Init();
    }

    wxRichTextFontNameComboBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0)
    {
        Init();
        Create(parent, id, pos, size, choices, 0);
    }

    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);

    void Init() {}

    bool InPopup() const { return false; }
};

#define EVT_FONTNAMEBOX EVT_CHOICE

#else

/**
 @class wxRichTextFontNameComboBox

 Special class for font name combobox, so we can check for
 combobox menu being popped up on wxWidgets 3+. This is needed
 on Mac because updates when the mennu is popped up cause the
 selection to be cancelled.
 Note that we're actually using a wxChoice now on OSX because
 it has a better UI.
 */

class wxRichTextFontNameComboBox: public wxComboBox
{
public:
    DECLARE_CLASS(wxRichTextFontNameComboBox)
    DECLARE_EVENT_TABLE()

public:
    wxRichTextFontNameComboBox()
    {
        Init();
    }

    wxRichTextFontNameComboBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = wxCB_READONLY)
    {
        Init();
        Create(parent, id, value, pos, size, choices, style);
    }

    void Init()
    {
#if wxCHECK_VERSION(3,0,0)
        m_inPopup = false;
#endif
    }

    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);

#if wxCHECK_VERSION(3,0,0)
    bool InPopup() const { return m_inPopup; }

    void OnDropdown(wxCommandEvent& event);
    void OnCloseup(wxCommandEvent& event);

protected:
    bool m_inPopup;
#endif
};

#define EVT_FONTNAMEBOX EVT_COMBOBOX

#endif
    // wxRICHTEXT_USE_FONT_CHOICE

// Art

#define wxART_RICHTEXT_BOLD                 wxT("wxART_RICHTEXT_BOLD_SMALL")
#define wxART_RICHTEXT_ITALIC               wxT("wxART_RICHTEXT_ITALIC")
#define wxART_RICHTEXT_UNDERLINE            wxT("wxART_RICHTEXT_UNDERLINE")
#define wxART_RICHTEXT_TEXT_PROPERTIES      wxT("wxART_RICHTEXT_TEXT_PROPERTIES")
#define wxART_RICHTEXT_TEXT_COLOUR          wxT("wxART_RICHTEXT_TEXT_COLOUR")
#define wxART_RICHTEXT_BACKGROUND_COLOUR    wxT("wxART_RICHTEXT_BACKGROUND_COLOUR")
#define wxART_RICHTEXT_CLEAR_FORMATTING     wxT("wxART_RICHTEXT_CLEAR_FORMATTING")

#define wxART_RICHTEXT_SUPERSCRIPT          wxT("wxART_RICHTEXT_SUPERSCRIPT")
#define wxART_RICHTEXT_SUBSCRIPT            wxT("wxART_RICHTEXT_SUBSCRIPT")

#define wxART_RICHTEXT_CAPS                 wxT("wxART_RICHTEXT_CAPS")
#define wxART_RICHTEXT_SMALL_CAPS           wxT("wxART_RICHTEXT_SMALL_CAPS")
#define wxART_RICHTEXT_STRIKETHROUGH        wxT("wxART_RICHTEXT_STRIKETHROUGH")

#define wxART_RICHTEXT_DROP_CAPS            wxT("wxART_RICHTEXT_DROP_CAPS")

#define wxART_RICHTEXT_LEFT_ALIGN           wxT("wxART_RICHTEXT_LEFT_ALIGN")
#define wxART_RICHTEXT_CENTRE_ALIGN         wxT("wxART_RICHTEXT_CENTRE_ALIGN")
#define wxART_RICHTEXT_RIGHT_ALIGN          wxT("wxART_RICHTEXT_RIGHT_ALIGN")
#define wxART_RICHTEXT_JUSTIFY              wxT("wxART_RICHTEXT_JUSTIFY")

#define wxART_RICHTEXT_LINESPACING_SINGLE   wxT("wxART_RICHTEXT_LINESPACING_SINGLE")
#define wxART_RICHTEXT_LINESPACING_HALF     wxT("wxART_RICHTEXT_LINESPACING_HALF")
#define wxART_RICHTEXT_LINESPACING_DOUBLE   wxT("wxART_RICHTEXT_LINESPACING_DOUBLE")

#define wxART_RICHTEXT_INDENT_LESS          wxT("wxART_RICHTEXT_INDENT_LESS")
#define wxART_RICHTEXT_INDENT_MORE          wxT("wxART_RICHTEXT_INDENT_MORE")

#define wxART_RICHTEXT_BULLETED_LIST        wxT("wxART_RICHTEXT_BULLETED_LIST")
#define wxART_RICHTEXT_NUMBERED_LIST        wxT("wxART_RICHTEXT_NUMBERED_LIST")

#define wxART_RICHTEXT_EDITING_FONT         wxT("wxART_RICHTEXT_EDITING_FONT")
#define wxART_RICHTEXT_FAVOURITES           wxT("wxART_RICHTEXT_FAVOURITES")
#define wxART_RICHTEXT_CHECK_SPELLING       wxT("wxART_RICHTEXT_CHECK_SPELLING")
#define wxART_RICHTEXT_INSERT_DRAWING       wxT("wxART_RICHTEXT_INSERT_DRAWING")
#define wxART_RICHTEXT_INSERT_PICTURE       wxT("wxART_RICHTEXT_INSERT_PICTURE")
#define wxART_RICHTEXT_INSERT_SYMBOL        wxT("wxART_RICHTEXT_INSERT_SYMBOL")
#define wxART_RICHTEXT_INSERT_URL           wxT("wxART_RICHTEXT_INSERT_URL")
#define wxART_RICHTEXT_INSERT_PAGE_BREAK    wxT("wxART_RICHTEXT_INSERT_PAGE_BREAK")
#define wxART_RICHTEXT_INSERT_HRULE         wxT("wxART_RICHTEXT_INSERT_HRULE")
#define wxART_RICHTEXT_INSERT_BOOKMARK      wxT("wxART_RICHTEXT_INSERT_BOOKMARK")
#define wxART_RICHTEXT_INSERT_COMMENT       wxT("wxART_RICHTEXT_INSERT_COMMENT")
#define wxART_RICHTEXT_INSERT_CONDITION     wxT("wxART_RICHTEXT_INSERT_CONDITION")
#define wxART_RICHTEXT_INSERT_FOOTNOTE      wxT("wxART_RICHTEXT_INSERT_FOOTNOTE")
#define wxART_RICHTEXT_INSERT_PAGE_LINK     wxT("wxART_RICHTEXT_INSERT_PAGE_LINK")
#define wxART_RICHTEXT_INSERT_INDEX_ENTRY   wxT("wxART_RICHTEXT_INSERT_INDEX_ENTRY")
#define wxART_RICHTEXT_INSERT_MEDIA_OBJECT  wxT("wxART_RICHTEXT_INSERT_MEDIA_OBJECT")
#define wxART_RICHTEXT_INSERT_HTML_OBJECT   wxT("wxART_RICHTEXT_INSERT_HTML_OBJECT")
#define wxART_RICHTEXT_INSERT_TABLE         wxT("wxART_RICHTEXT_INSERT_TABLE")
#define wxART_RICHTEXT_INSERT_TEXT_BOX      wxT("wxART_RICHTEXT_INSERT_TEXT_BOX")
#define wxART_RICHTEXT_DOCUMENT_PROPERTIES  wxT("wxART_RICHTEXT_DOCUMENT_PROPERTIES")
#define wxART_RICHTEXT_SEARCH               wxT("wxART_RICHTEXT_SEARCH")

#define wxART_RICHTEXT_HAMBURGER_ICON       wxT("wxART_RICHTEXT_HAMBURGER_ICON")
#define wxART_RICHTEXT_HAMBURGER_INVERSE_ICON       wxT("wxART_RICHTEXT_HAMBURGER_INVERSE_ICON")

#define wxART_RICHTEXT_ELLIPSIS_ICON        wxT("wxART_RICHTEXT_ELLIPSIS_ICON")

#endif
    // _ANTHEMION_RICHTEXTCONTAINER_H_

