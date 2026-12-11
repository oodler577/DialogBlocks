/////////////////////////////////////////////////////////////////////////////
// Name:        wbdocview.h
// Purpose:     Dialog editor document and view classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-02
// RCS-ID:      $Id: wbdocview.h,v 1.30 2008/01/18 13:11:22 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBDOCVIEW_H_
#define _WB_WBDOCVIEW_H_

#include "wx/splitter.h"
#include "wx/cmdproc.h"

#include "guide/pmdoctemplate.h"
#include "guide/pmdocview.h"
#include "codeeditor.h"
#include "wbproxy.h"
#include "wbproxycontrolsadv.h"
#include "wbutils.h"

#if wbUSE_SCROLLING_DIALOGS
#include "uiutils/scrollingdialog.h"
#endif

#if wbUSE_PALETTE_MODULES
#include "uiutils/externalcontrollerbook.h"
#endif

#include "uiutils/besttoolbar.h"

class wbDialogControlDocument;
class wbPropertyEditor;
class wbDialogScrolledWindow;
class wbDialogEditorContainerWindow ;
class wxNotebookEvent;
class wbCodeChange;

#if wbUSE_VARIABLE_EDITOR
class wbVariableEditorPanel;
#endif

#if wbUSE_EVENT_EDITOR
class wbEventHandlerEditor;
#endif

#define wbATTACH_REALLOCATE_IDENTIFIERS 0x0001

/*!
 * A dialog editor document.
 */

class wbDialogDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(wbDialogDocument)

public:
 
    wbDialogDocument(const wxString& name = wxEmptyString);
    ~wbDialogDocument();

    // Init the document
    virtual bool CreateNewDocument();

    // Remove document from disk
    virtual bool RemoveFile();

    // Delete a document
    virtual bool DeleteDocument(int flags = pmDELETE_DOC_FORCE);

    // Save document to file, if necessary.
    virtual bool Save();

    // Load document from file, if necessary.
    virtual bool Load();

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

    // Creates a suitable view object for this document.
    virtual pmView* CreateViewObject() const ;

    /// Clone the document.
    virtual pmDocument* Clone() ;

    /// Helper for Clone
    void CopyObject(const wbDialogDocument& doc);

    /// Override Link to do proxy linking
    virtual bool Link(pmDocument* parent, pmDocument* insertAt = NULL);

    /// Override Unlink to do proxy unlinking
    virtual bool Unlink();

    /// After attaching, make sure the windows are created.
    virtual bool Attach(pmDocument* parent, pmDocument* insertAt, pmProject* project, int flags = 0);

    /// Returns TRUE if this document can be pasted
    /// as a child of parent, and in front of insertAt (or appended to the
    /// end of parent's children if insertAt is NULL).
    virtual bool CanPaste(pmDocument* parent, pmDocument* insertAt) ;

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pmPasteType GetPastePreference(pmDocument* childDoc);

    /// Returns TRUE if this document can be cut.
    virtual bool CanCut() ;

    /// Returns TRUE if the cut operation succeeded.
    virtual bool Cut() ;

    /// Returns TRUE if the delete operation succeeded.
    virtual bool Delete() ;

    /// Returns TRUE if the copy to clipboard operation succeeded.
    virtual bool Copy() ;

    /// Returns TRUE if the paste operation succeeded.
    virtual bool Paste(pmDocument* parent, pmDocument* insertAt) ;

    // Search a document, returning an integer >=0 if the string was found.
    // Eventually the return value, and searchFrom, will be used to allow
    // the UI to pinpoint where the string is in the document.
    // Note that the document cannot rely on it having a view at this point.

    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    // Get content from document, if necessary loading first.
    wxString GetContent() ;

// Proxy operations

    /// Create a hierarchy of documents corresponding to the
    /// proxy items.
    bool CreateChildDocuments();
    bool CreateChildDocuments(wbProxy* proxy, wbDialogDocument* doc);
    wbDialogDocument* CreateChildDocument(wbProxy* proxy);

    /// Deletes the element.
    bool DeleteElement(wbDialogControlDocument* child);

    /// Can we delete the element?
    bool CanDeleteElement(wbDialogControlDocument* child);

    /// Can we create child as child of parent?
    bool CanCreateAsChild(wbProxy* parent, wbProxy* child);

    /// Adds a new control or sizer.
    bool AddElement(wbProxy* proxy, wbProxy* insertBeforeProxy = NULL);

    /// Creates windows/sizers for all children of this proxy.
    bool CreateElements(wbProxy* proxy = NULL, bool inEditor = TRUE);

    /// Clears window/sizer pointers for all children of this proxy.
    bool ResetElements(wbProxy* proxy = NULL);

    /// Destroys window/sizer pointers for all children of this proxy.
    bool DestroyElements(wbProxy* proxy = NULL);

    /// Lay out the dialog.
    void UpdateDialogLayout();

    /// Test dialog.
    void TestDialog();

    /// Test XRC
    void TestXRC();

    /// Generate C++ code
    bool GenerateCode(bool deleteFiles = false, bool generateCPP = true, bool generateXRC = true);

    /// Generate C++ code for this dialog.
    wxString GenerateCPP();

    /// Generate header code for this dialog.
    wxString GenerateH();

    /// Generate XRC code for this dialog.
    wxString GenerateXRC(bool useMemoryFS = FALSE);

    /// Add a code change
    void AddCodeChange(wbCodeChange* codeChange);

    /// Clear all code changes without applying them.
    /// relevantTo is the proxy with the filenames,
    /// to which each deleted change applies. If null,
    /// all changes are cleared.
    void ClearCodeChanges(wbProxy* relevantTo);

    /// Get the code changes
    wxList& GetCodeChanges() { return m_codeChanges; }

// Helpers

    /// Initialise members for top-level document only.
    /// Called by LinkProxies when project has been loaded.
    void InitTopLevelDialogDocument();

// Accessors
    inline void SetProxy(wbProxy* proxy) { m_proxy = proxy; }
    inline wbProxy* GetProxy() { return m_proxy; }

 /*
    inline void SetPreviewProxy(wbProxy* proxy) { m_previewProxy = proxy; }
    inline wbProxy* GetPreviewProxy() { return m_previewProxy; }
*/
    void AddPreviewProxy(wbProxy* proxy) ;
    void RemovePreviewProxy(wbProxy* proxy) ;
    inline wxList& GetPreviewProxies() { return m_previewProxies; }
    void DestroyPreviewProxies() ;
    wbProxy* GetFirstPreviewProxy();

    /// Gets the top-level box sizer, if any.
    wbSizerProxy* GetTopLevelSizerProxy() ;

    /// Gets the top-level proxy.
    wbProxy* GetTopLevelProxy() ;

    /// Gets the top-level dialog document
    wbDialogDocument* GetTopLevelDialogDocument() ;

    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    wxString GetSmallHTMLIconName() const { return wxT("text.gif"); }

    // Returns a pointer to the command processor.
    wxCommandProcessor* GetCommandProcessor() const { return m_commandProcessor; }

    /// Count the number of documents in this dialog
    int GetDocCount() ;
    void GetDocCount(wbDialogDocument* doc, int& count) ;

    // Switch to non-interactive mode while creating object
    static void SetInteractive(bool interactive) { sm_Interactive = interactive; }
    static bool GetInteractive() { return sm_Interactive ; }

    // Switch to non-interactive mode while creating object
    static void SetNewWindowType(int windowType) { sm_NewWindowType = windowType; }
    static int GetNewWindowType() { return sm_NewWindowType; }

    /// Set the dialog to use or not use dialog units
    void SetDialogUnits(bool useDU) { m_useDialogUnits = useDU; }
    bool GetDialogUnits() const { return m_useDialogUnits; }

    /// Set the dialog to use or not use XRC.
    /// 0: use global setting
    /// 1: use C++
    /// 2: use XRC
    // OBSOLETE: now use working mode
    void SetUseXRC(int useXRC) { m_useXRC = useXRC; }
    int GetUseXRC() const { return m_useXRC; }

    /// Set working mode
    void SetWorkingMode(wbWorkingModeType workingMode) { m_workingMode = workingMode; }

    /// Get working mode
    wbWorkingModeType GetWorkingMode() const { return m_workingMode; }

    /// Get effective working mode taking into account project settings too
    wbWorkingModeType GetEffectiveWorkingMode() const;

    /// Get the base id
    int GetBaseId() const { return m_baseId; }

    /// Get the member variables
    wxArrayString& GetMemberVariables() { return m_memberVariables; }

    /// Sorts the member variables, returning true if the ordering changed.
    bool SortMemberVariables();

    /// Get the event handlers for this window
    wxArrayString& GetEventHandlers() { return m_eventHandlers; }

    /// Do we want to generate accessors for this dialog?
    bool GetGenerateAccessors() const { return m_generateAccessors; }

    /// Do we want to generate accessors for this dialog?
    void SetGenerateAccessors(bool genAccessors) { m_generateAccessors = genAccessors; }

    /// Are we using an id prefix?
    bool GetUsingIdPrefix() const { return m_useIdPrefix; }
    void SetUsingIdPrefix(bool useIdPrefix) { m_useIdPrefix = useIdPrefix; }

    /// The id prefix
    const wxString& GetIdPrefix() const { return m_idPrefix; }
    void SetIdPrefix(const wxString& idPrefix) { m_idPrefix = idPrefix; }

    /// Are we using an id suffix?
    bool GetUsingIdSuffix() const { return m_useIdSuffix; }
    void SetUsingIdSuffix(bool useIdSuffix) { m_useIdSuffix = useIdSuffix; }

    /// The id suffix
    const wxString& GetIdSuffix() const { return m_idSuffix; }
    void SetIdSuffix(const wxString& idSuffix) { m_idSuffix = idSuffix; }

    // The application kind. This determines the set of palettes that are available
    // for this element - for example, standard set, or iPhone set.
    const wxString& GetAppKind() const { return m_appKind; }
    void SetAppKind(const wxString& name) { m_appKind = name; }

    // Initial load/no initial load/generate
    static void SetInitialGenerate(bool initGenerate) { sm_InitialGenerate = initGenerate; }
    static bool GetInitialGenerate() { return sm_InitialGenerate; }
public:
    // The base number for generating ids.
    // Only used by the top-level element. Public so it
    // can be used in the settings dialog.
    int m_baseId;

    // Whether we're using an id prefix
    bool m_useIdPrefix;

    // Whether we're using an id suffix
    bool m_useIdSuffix;

    // The id prefix
    wxString m_idPrefix;

    // The id suffix
    wxString m_idSuffix;

    // Current position in header file
    int m_currentHeaderFilePos;
    int m_currentHeaderCaretPos;

    // Current position in implementation file
    int m_currentImplementationFilePos;
    int m_currentImplementationCaretPos;

    // Whether this dialog should be using XRC
    // Note that only this flag in the top-level
    // dialog document is used.
    // OBSOLETE
    int m_useXRC;

    wbWorkingModeType m_workingMode;

protected:
    wbProxy*    m_proxy;        // Proxy object (represents dialog, control, sizer)
//    wbProxy*    m_previewProxy; // Proxy object used for preview -- can be different.
    wxList      m_previewProxies; // List of currently active preview proxy objects for this class of window
    wxCommandProcessor* m_commandProcessor;

    // A list of code changes to be applied to the
    // source at generation time.
    wxList  m_codeChanges;

    // A list of user-defined member variables 
    wxArrayString  m_memberVariables;

    // A list of the event handlers active for this window
    wxArrayString  m_eventHandlers;

    // Generate accessors if true
    bool m_generateAccessors;

    // Whether this dialog is using dialog units.
    // Note that only this flag in the top-level
    // dialog document is used.
    bool m_useDialogUnits;

    // The palette module that this element is using.
    wxString    m_appKind;

    // Need to be able to switch off interactive
    // creation when importing.
    static bool sm_Interactive;

    // The kind of window to create.
    static int sm_NewWindowType;

    // Initial load/no initial load/generate
    static bool sm_InitialGenerate;
};

/*!
 * A dialog control document.
 */

class wbDialogControlDocument: public wbDialogDocument
{
DECLARE_DYNAMIC_CLASS(wbDialogControlDocument)

public:
 
    wbDialogControlDocument(const wxString& name = wxEmptyString);
    ~wbDialogControlDocument();

    // Init the document
    virtual bool CreateNewDocument();

    // Remove document from disk
    virtual bool RemoveFile();

    // Delete a document
    virtual bool DeleteDocument(int flags = pmDELETE_DOC_FORCE);

    // Save document to file, if necessary.
    virtual bool Save();

    // Load document from file, if necessary.
    virtual bool Load();

    /// Clone the document.
    virtual pmDocument* Clone() ;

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

    // Creates a suitable view object for this document.
    virtual pmView* CreateViewObject() const ;

    // Search a document, returning an integer >=0 if the string was found.
    // Eventually the return value, and searchFrom, will be used to allow
    // the UI to pinpoint where the string is in the document.
    // Note that the document cannot rely on it having a view at this point.

    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    // Get content from document, if necessary loading first.

    wxString GetContent() ;

// Accessors
    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    wxString GetSmallHTMLIconName() const { return wxT("text.gif"); }

protected:
};


/*!
 * Template to determine some behaviour for wbDialogDocuments.
 */

class wbDialogTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(wbDialogTemplate)

public:
    wbDialogTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbDialogTemplate() {};

// Operations

    // Override to determine whether this object can be pasted from the clipboard.
    // N.B. add templates in the order they should have a crack at the clipboard,
    // e.g. URL note first, then text note.
    // If it can be pasted, create the new document and read in the data from
    // the clipboard; otherwise return NULL.
    virtual pmDocument* PasteNewFromClipboard() ;
    virtual bool CanPasteNewFromClipboard() ;

    /// Override to prevent an invalid hierarchy being created
    virtual bool CanCreateAsChild(pmDocument* parentDoc, pmDocument* doc, const wxString& title, const wxString& displayName, wxString& errMsg);
};

/*!
 * Template to determine some behaviour for wbDialogControlDocuments.
 */

class wbDialogControlTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(wbDialogControlTemplate)

public:
    wbDialogControlTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbDialogControlTemplate() {}

// Operations

    // Override to determine whether this object can be pasted from the clipboard.
    // N.B. add templates in the order they should have a crack at the clipboard,
    // e.g. URL note first, then text note.
    // If it can be pasted, create the new document and read in the data from
    // the clipboard; otherwise return NULL.
    virtual pmDocument* PasteNewFromClipboard() ;
    virtual bool CanPasteNewFromClipboard() ;

    /// Override to prevent an invalid hierarchy being created
    virtual bool CanCreateAsChild(pmDocument* parentDoc, pmDocument* doc, const wxString& title, const wxString& displayName, wxString& errMsg);
};

/*!
 * wbDialogView represents a dialog, to be viewed and edited.
 */

class wbDialogPanel;
class wbDialogScrolledWindow;
class wbDialogEditorCodeWindow;
class wxNotebook;

// Sync CPP/H
#define wbSYNC_STYLE_CPP_H                  0x0001

// Sync XRC
#define wbSYNC_STYLE_XRC                    0x0002

// Load into text editor after regenerating
#define wbSYNC_STYLE_LOAD_TEXT              0x0004

// Delete files first
#define wbSYNC_STYLE_DELETE_FILES           0x0008

// Save text in editor first if modified
#define wbSYNC_SAVE_IF_TEXT_MODIFIED        0x0010

// Avoid regenerating, if possible - just load the file into the text editor
#define wbSYNC_STYLE_MINIMUM_GENERATION     0x0020

// Only regenerate if the document was modified
#define wbSYNC_STYLE_GEN_IF_MODIFIED        0x0040

// Restore file position from document
#define wbSYNC_RESTORE_POSITION             0x0080

// Allow cancel by user during sync, e.g. when saving files
#define wbSYNC_ALLOW_CANCEL                 0x0100

// Allow user interaction
#define wbSYNC_ALLOW_INTERACTION            0x0200

// Don't reset the doc modified flag
#define wbSYNC_NO_MODIFIED_RESET            0x0400

class wbDialogView: public pmView
{
DECLARE_DYNAMIC_CLASS(wbDialogView)
public:
   wbDialogView();
   ~wbDialogView();

// Operations (overridable)

    // Activate the view
    virtual bool Activate();

    // Deactivate the view
    virtual bool Deactivate(bool hideWindows) ;

    /// Called when a child document is shown.
    virtual void ShowChildDocument(pmDocument* childDoc);

    /// Called before undisplay document. If this function returns false,
    /// the new document is not displayed.
    virtual bool SaveBeforeUndisplay(pmDocument* doc);

    // Save any data from the view to the document. This may only be needed
    // if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pmDocument* doc);

    // Load any data from the document to the view. This may only be needed
    // if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pmDocument* doc);

    // Create the necessary windows for this view
    virtual bool CreateWindows(pmContainerWindow* container);

    // Destroy the windows for this view
    virtual bool DestroyWindows(pmContainerWindow* container);

    // Set the focus to the main content window
    virtual bool SetFocus();

    // Can this view import files?
    virtual bool CanImport() const { return TRUE; }

    // Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

    // Delete and recreate elements
    bool RefreshElements();

    /*
    // Generate code and show in the code windows
    virtual void GenerateCode(wbDialogDocument* doc, bool deleteFiles = FALSE);
    */

    // Just load the existing code, or generate if it
    // doesn't exist.
    void InitialLoadOrGenerate(wbDialogDocument* doc);

	// Close any property editor controls if we're editing something
	void ClosePropertyEditorControls();

    /// Apply the given value to the named property, and notify the
    /// proxy object.
    /// If the proxy is the one being viewed in the editor, update the editor view.
    bool ApplyPropertyValue(wbProxy* proxy, const wxString& propertyName, const wxVariant& variant);

    /// Find a mutually exclusive property that is on and should
    /// be switched off, when the given property is switched on.
    wbProperty* FindMutuallyExclusiveProperty(wbProxy* proxy, wbProperty* prop);

    /// Called when the user renames a C++ implementation file
    bool DoRenameImplementationFilename(const wxString& oldName, const wxString& newName, wbDialogDocument* doc);

    /// Called when the user renames a C++ header file
    bool DoRenameHeaderFilename(const wxString& oldName, const wxString& newName, wbDialogDocument* doc);

    /// Called when the user renames an XRC file
    bool DoRenameXRCFilename(const wxString& oldName, const wxString& newName, wbDialogDocument* doc);

// Implementation

    // Initialize the content-specific toolbar
    void InitToolBar(wxBestToolBar* toolBar);

    // Switch to the set of palettes supported by this document.
    void AdjustPalette();

    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);

    void OnUpdateUndo(wxUpdateUIEvent& event);
    void OnUpdateRedo(wxUpdateUIEvent& event);

    /// Intercept Editor/Code tab selection
    void OnTabSelect(wxNotebookEvent& event);
    void OnAuiTabSelect(wxAuiNotebookEvent& event);

    /// Do Editor/Code tab selection
    void DoTabSelect(int sel);

    /// Intercept text modification
    void OnCodeUpdated(wxStyledTextEvent& event);

/*
    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);

    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
*/

    /// Expand all children
    void ExpandAllChildren(wbDialogDocument* doc);

    /// Show the H or CPP file at the given line
    void ShowSourceFile(bool isCPP = true, int lineNo = -1);

    /// Switch to showing the source H and CPP files for the given
    /// document
    void SwitchSourceFiles(wbDialogDocument* oldDoc, wbDialogDocument* newDoc);

    /// Synchronize the files of this document with disk and text editor,
    /// first saving any edits in the text editor, then generating and showing the code.
    bool SyncDocument(wbDialogDocument* doc, int flags);

// Accessors

    // Find the text control that has the focus,
    // or the main text control if none.
    wxTextCtrl* GetFocusTextCtrl() const;

    // Returns the dialog panel.
    wbDialogScrolledWindow* GetDialogScrolledWindow() { return m_dialogScrolledWindow; }

    // Returns the container window (a splitter containing dialog window and property editor).
    wbDialogEditorContainerWindow* GetDialogContainerWindow() { return m_dialogContainerWindow; }

    // Returns the notebook that contains the wbDialogEditorContainerWindow and the
    // the window containing the generated code.
    wbGenericNotebook* GetTopLevelNotebook() { return m_topLevelNotebook; }

    // Returns the text control containing the generated code - header file.
    wbDialogEditorCodeWindow* GetHeaderCodeWindow() { return m_codeWindowHeader; }

    // Returns the text control containing the generated code - cpp file.
    wbDialogEditorCodeWindow* GetCPPCodeWindow() { return m_codeWindowCPP; }

    // Returns the text control containing the generated code - XRC file.
    wbDialogEditorCodeWindow* GetXRCCodeWindow() { return m_codeWindowXRC; }

#if wbUSE_VARIABLE_EDITOR
    wbVariableEditorPanel* GetVariableEditor() const { return m_variableEditor; }
#endif

#if wbUSE_EVENT_EDITOR
    wbEventHandlerEditor* GetEventEditor() const { return m_eventEditor; }
#endif

    // Are we responding to modification events in an editor?
    bool GetNoModify() const { return m_noModify; }
    void SetNoModify(bool mod) { m_noModify = mod; }

    // Don't refresh dialog if this is true (we're only setting the combobox)
    bool GetSettingPlatform() const { return m_settingPlatform; }
    void SetSettingPlatform(bool setting) { m_settingPlatform = setting; }

    // The currently displayed document with separate files
    wbDialogDocument* GetCurrentDocumentWithSeparateFiles() const { return m_currentDocWithSeparateFiles; }

    // The currently displayed document with separate files
    void SetCurrentDocumentWithSeparateFiles(wbDialogDocument* doc) { m_currentDocWithSeparateFiles = doc; }

    // Describe the element in English?
    static bool GetDescribeElement() { return m_describeElement; }

    // Describe the element in English
    static void SetDescribeElement(bool describe) { m_describeElement = describe; }

    // Describe the element in English?
    static bool GetShowDescriptionWindow() { return m_showDescriptionWindow; }

    // Describe the element in English
    static void SetShowDescriptionWindow(bool show) { m_showDescriptionWindow = show; }

    // Update the custom toolbar if a custom control changed
    static bool UpdateCustomToolBar();

protected:

    wbDialogScrolledWindow*     m_dialogScrolledWindow;
    wbDialogEditorContainerWindow* m_dialogContainerWindow;
    wbGenericNotebook*          m_topLevelNotebook;
    wbDialogEditorCodeWindow*   m_codeWindowHeader;
    wbDialogEditorCodeWindow*   m_codeWindowCPP;
    wbDialogEditorCodeWindow*   m_codeWindowXRC;
    // Don't respond to modification events if this is true
    bool                        m_noModify;
    
    // Don't refresh dialog if this is true (we're only setting the combobox)
    bool                        m_settingPlatform;

#if wbUSE_VARIABLE_EDITOR
    wbVariableEditorPanel*      m_variableEditor;
#endif

#if wbUSE_EVENT_EDITOR
    wbEventHandlerEditor*       m_eventEditor;
#endif

    /// The document that has separate filenames currently displayed.
    /// Will be the top-level dialog document if none of its children
    /// have separate files.
    wbDialogDocument*           m_currentDocWithSeparateFiles;

    // If true, gives an English description of the element
    // in the description window.
    static bool                 m_describeElement;

    // If true, shows the description window.
    static bool                 m_showDescriptionWindow;

DECLARE_EVENT_TABLE()
};

// Helper class to suppress modification events
class wbNoModify
{
public:
    wbNoModify(wbDialogView* view)
    {
        m_view = view;
        if (m_view)
            m_view->SetNoModify(TRUE);
    }
    ~wbNoModify()
    {
        if (m_view)
            m_view->SetNoModify(FALSE);
    }
private:
    wbDialogView* m_view;
};

// FIXME: when using a scrolled window to implement
// a panel, the frame emulator gets scrollbars where
// it shouldn't on wxGTK, and I haven't figured out how
// to stop this happening.

#ifdef __WXGTK__
#define wbUSE_SCROLLEDWINDOW_FOR_PANEL 1
#define wbUSE_NONSCROLLING_PANEL 1
#else
#define wbUSE_SCROLLEDWINDOW_FOR_PANEL 1
#define wbUSE_NONSCROLLING_PANEL 1
#endif

/*!
 * wbEditorPanelHelper, a helper for wbDialogPanel and similar windows that must display
 * element outlines, etc.
 */

class wbEditorPanelHelper
{
public:
    wbEditorPanelHelper() { Init(); }
    ~wbEditorPanelHelper();
    
    void Init();

    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }
    wbProxy* GetProxy() { return m_proxy; }

    wxWindow* GetWindow() const { return m_window; }
    void SetWindow(wxWindow* window) { m_window = window; }

#if wbUSE_GRID_BAG_SIZER
    void FindGridBagProxies(wxList& list, wbProxy* proxy = NULL);
#endif

    /// Recursively paint items on this panel
    void PaintItems(wbProxy* proxy, wxDC& dc);

    /// Paint the selection boxes.
    void PaintPanel(wxDC& dc);

    /// Draw the selection boxes around the selection and its parent.
    void DrawSelection();
    void DrawSelection(wxDC& dc);
    void DrawRectangle(wxDC& dc, wbProxy* proxy);

#if wbUSE_AUI_SUPPORT
    wxAuiManager* GetAuiManager() const { return m_auiManager; }

    bool AuiInit();
    bool AuiUninit();
    bool AuiIsInit() const { return m_auiInitialized; }
#endif

protected:
    wbProxy*        m_proxy;
    wxWindow*       m_window;

#if wbUSE_AUI_SUPPORT
    wxAuiManager*   m_auiManager;
    bool            m_auiInitialized;
#endif

#if wbUSE_WINDOW_TEXTURES
    wxBitmap        m_textureBitmap;
    wxString        m_textureFilename;
#endif
};

/*!
 * wbDialogPanel, on which the dialog elements will be displayed.
 */

#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
class wbDialogPanel: public wxScrolledWindow, public wbEditorPanelHelper
#else
class wbDialogPanel: public wxPanel, public wbEditorPanelHelper
#endif
{
DECLARE_CLASS(wbDialogPanel)
public:
    wbDialogPanel() { Init(); }
    ~wbDialogPanel();
    wbDialogPanel(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    bool Create(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    void Init();

    // Must check we're _really_ a scrolled window
#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
    virtual bool Layout();
#endif

    virtual void SetFocus();

protected:
    /// Paint the selection boxes.
    void OnPaint(wxPaintEvent& event);

    /// Handle size event
    void OnSize(wxSizeEvent& event);

    /// Override auto-scrolling
    void HandleOnChildFocus(wxChildFocusEvent& event);

    DECLARE_EVENT_TABLE()
};

// Only for wxGTK for use by frame emulator as get scrollbars otherwise
#if wbUSE_NONSCROLLING_PANEL
class wbNonscrollingDialogPanel: public wxPanel, public wbEditorPanelHelper
{
DECLARE_CLASS(wbNonscrollingDialogPanel)
public:
    wbNonscrollingDialogPanel() { Init(); }
    ~wbNonscrollingDialogPanel();
    wbNonscrollingDialogPanel(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    bool Create(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    void Init();

    virtual void SetFocus();

protected:
    /// Paint the selection boxes.
    void OnPaint(wxPaintEvent& event);

    /// Handle size event
    void OnSize(wxSizeEvent& event);

    /// Override auto-scrolling
    void HandleOnChildFocus(wxChildFocusEvent& event);

    DECLARE_EVENT_TABLE()
};

#endif
    // wbUSE_NONSCROLLING_PANEL

#if wbUSE_CUSTOM_CONTROLS
/*!
 * wbCustomCtrl, for rendering a custom control
 */

class wbCustomCtrl: public wbDialogPanel
{
DECLARE_CLASS(wbCustomCtrl)
public:
    wbCustomCtrl() { m_definition = NULL; m_destroyDef = false; }
    wbCustomCtrl(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wbCustomCtrl() ;

    /// If we're taking info just from the definition, set this
    void SetDefinition(wbCustomControlDefinition* def, bool destroyDef = false) { m_definition = def; m_destroyDef = destroyDef; }
    wbCustomControlDefinition* GetDefinition() const { return m_definition ; }

    /// Get appropriate definition
    wbCustomControlDefinition* GetAppropriateDefinition() const ;

    /// Paint the selection boxes and other elements
    void OnPaint(wxPaintEvent& event);

    /// Reset visual attributes such as background colour
    void ResetAppearance();

    /// Create label
    wxString CreateLabel();

    /// Create and scale bitmap as required
    bool CreateBitmapIfNeeded();

protected:
    wbCustomControlDefinition*  m_definition;
    bool        m_destroyDef;
    wxBitmap    m_bitmap;

DECLARE_EVENT_TABLE()
};
#endif

/*!
 * wbTestingDialog, for testing dialogs.
 */

class wbTestingDialog:
#if wbUSE_SCROLLING_DIALOGS
public wxScrollingDialog
#else
public wxDialog
#endif

{
DECLARE_CLASS(wbTestingDialog)
public:
    wbTestingDialog(wxWindow* parent, wxWindowID id, const wxString& title,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE,
        long exStyle = 0);
    ~wbTestingDialog();

    void Init();

    void SetOriginalProxy(wbDialogProxy* proxy) { m_originalProxy = proxy; }
    void SetClonedProxy(wbDialogProxy* proxy) { m_clonedProxy = proxy; }

    void OnSize(wxSizeEvent& event);
    void OnCloseWindow(wxCloseEvent& event);
    void OnPaint(wxPaintEvent& event);

#if wbUSE_AUI_SUPPORT
    wxAuiManager* GetAuiManager() const { return m_auiManager; }

    bool AuiInit();
    bool AuiUninit();
    bool AuiIsInit() const { return m_auiInitialized; }
#endif

protected:
    wbDialogProxy* m_clonedProxy;
    wbDialogProxy* m_originalProxy;

#if wbUSE_AUI_SUPPORT
    wxAuiManager*   m_auiManager;
    bool            m_auiInitialized;
#endif

#if wbUSE_WINDOW_TEXTURES
    wxBitmap        m_textureBitmap;
    wxString        m_textureFilename;
#endif
DECLARE_EVENT_TABLE()
};

#if wbUSE_PALETTE_MODULES

/**
 @class wbPaletteSwitcherCtrl
 
 A hidden-controller notebook that controls the currently-displayed
 palette module (notebook of palette tabs). This allows us to set the kind
 of palette we'll use for a given top-level element. 
 */

class wbPaletteSwitcherCtrl: public wxExternalControllerBook
{
DECLARE_CLASS(wbPaletteSwitcherCtrl)
public:
    wbPaletteSwitcherCtrl(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wbPaletteSwitcherCtrl();

    void Init();

    /// Creates all available palettes
    bool CreatePalettes();

    /// Creates and populates a palette
    wbPaletteNotebookClass* CreatePalette(const wxString& appKind);

    /// Returns the current palette type.
    wxString GetSelectedAppKind();

    /// Returns the current palette notebook.
    wbPaletteNotebookClass* GetSelectedPaletteNotebook();

    /// Returns the specified palette notebook.
    wbPaletteNotebookClass* FindPaletteNotebook(const wxString& appKind);

    /// Selects the given palette notebook
    void SetPaletteNotebookSelection(const wxString& appKind);

    /// Gets the appropriate size (uses the first palette size it can find)
    wxSize GetBestControlSize();

    /// Gets the palette notebook
    wbPaletteNotebookClass* GetPaletteNotebook(size_t i) const;

protected:

#if !wbUSE_PALETTE_MODULES
    wxList                  m_customToolBars;
#endif
};
#endif

class wbDialogEditorToolbarContainer;

/*!
 * wbDialogEditorContainerWindow, containing the dialog editor window and
 * the property editor.
 */

class wbDialogEditorContainerWindow: public wxWindow
{
DECLARE_CLASS(wbDialogEditorContainerWindow)
public:
    wbDialogEditorContainerWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wbDialogEditorContainerWindow();

    // Returns the dialog panel.
    wbDialogScrolledWindow* GetScrolledWindow() { return m_scrolledWindow; }

    // Returns the property editor panel.
    wbPropertyEditor* GetPropertyEditor() { return m_propertyEditor; }

    // Returns the splitter window.
    wxSplitterWindow* GetSplitterWindow() { return m_splitterWindow; }

    // Returns the toolbar container window.
    wxWindow* GetToolBarWindow() { return m_toolbarWindow; }

#if wbUSE_PALETTE_MODULES
    wbPaletteSwitcherCtrl* GetPaletteSwitcherCtrl() const { return m_paletteSwitcherCtrl; }
#else
    // Returns the palette notebook
    wbPaletteNotebookClass* GetPaletteNotebook() const { return m_paletteNotebook; }
#endif

    // Records the sash position.
    void OnMoveSash(wxSplitterEvent& event);

    // Resizes the content.
    void OnSize(wxSizeEvent& event);

    // On idle processing
    void OnIdle(wxIdleEvent& event);

    // Regenerates the control toolbar
    void RecreateControlToolBar();

#if wbUSE_PALETTE_MODULES
    /// Using new element palette?
    bool UsingPalette() const { return true; }
#else
    /// Using new element palette?
    bool UsingPalette() const { return (m_paletteNotebook != NULL); }
#endif

    // Regenerates the control toolbar
    static void PopulateCustomToolbar(wbPaletteNotebookClass* nb, wbDialogEditorContainerWindow* containerWindow);

    // Returns the custom toolbars for this palette
    static wxList* GetCustomToolbars(wbPaletteNotebookClass* nb, wbDialogEditorContainerWindow* containerWindow);

    // Shows the named palette
    void ShowPalette(const wxString& paletteName);

    /// Right click event handler
    void OnRightClickTool(wxCommandEvent& event);

    /// Create tool palette context menu
    void CreatePaletteContextMenu();

    /// Called on context menu click
    void OnContextMenuCommand(wxCommandEvent& event);

    /// Update functions for context menu
    void OnUpdateAddElement(wxUpdateUIEvent& event);
    void OnUpdateAddAfterElement(wxUpdateUIEvent& event);
    void OnUpdateAddBeforeElement(wxUpdateUIEvent& event);
    void OnUpdateAddAsChild(wxUpdateUIEvent& event);
    void OnUpdateDescribeElement(wxUpdateUIEvent& event);

protected:
    wbDialogScrolledWindow* m_scrolledWindow;
    wbPropertyEditor*       m_propertyEditor;
    wxSplitterWindow*       m_splitterWindow;
    wxWindow*               m_toolbarWindow;
#if wbUSE_PALETTE_MODULES
    // TODO: use an external book controller containing palettes
    // Should probably make a new class to handle switching etc.
    wbPaletteSwitcherCtrl*  m_paletteSwitcherCtrl;
#endif
#if !wbUSE_PALETTE_MODULES
    wbPaletteNotebookClass* m_paletteNotebook;
    wxList                  m_customToolBars;
#endif
    wxMenu*                 m_contextMenu;
    int                     m_currentTool; // tool right-clicked on
    bool                    m_doDelayedProcessing;

DECLARE_EVENT_TABLE()
};

/*!
 * wbDialogScrolledWindow, on which the panel will be placed.
 */

class wbDialogScrolledWindow: public wxScrolledWindow
{
DECLARE_CLASS(wbDialogScrolledWindow)
public:
    wbDialogScrolledWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    // Returns the dialog panel.
    wxWindow* GetDialogPanel() { return m_dialogPanel; }

    // Sets the dialog panel
    void SetDialogPanel(wxWindow* panel) { m_dialogPanel = panel; }

    // Adjusts the scrollbars according to the contained panel.
    void AdjustScrollbarsForPanel();

    // Centres the panel if there's space.
    void PositionPanel();

    // Centres the panel if there's space.
    void OnSize(wxSizeEvent& event);

    // Selects the top-level element
    void OnLeftClick(wxMouseEvent& event);

protected:
    // wbDialogPanel*  m_dialogPanel;
    wxWindow*  m_dialogPanel;

DECLARE_EVENT_TABLE()
};

/*!
 * wbDialogEditorToolbarContainer manages the toolbars for this view.
 */

class wbDialogEditorToolbarContainer: public wxWindow
{
DECLARE_CLASS(wbDialogEditorToolbarContainer)
public:
    wbDialogEditorToolbarContainer(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wbDialogEditorToolbarContainer();

    // Resizes the content.
//    void OnSize(wxSizeEvent& event);

    /// Initialise the toolbars.
    void CreateToolbars();

    /// Adds a toolbar to this window.
    void AddToolbar(wxBestToolBar* toolBar);

    /// Fits the window around the toolbars.
    void FitToToolbars();

    /// Resize the child toolbars.
    void OnSize(wxSizeEvent& event);

    /// Show the control menu.
    void OnNewControl(wxCommandEvent& event);

    /// Show the book menu.
    void OnNewBook(wxCommandEvent& event);

    /// Show the picker menu.
    void OnNewPicker(wxCommandEvent& event);

    /// Show the static control menu.
    void OnNewStatic(wxCommandEvent& event);

    /// Show the window menu.
    void OnNewWindow(wxCommandEvent& event);

    /// Show the advanced menu.
    void OnNewAdvanced(wxCommandEvent& event);

    /// Show the control menu.
    void OnNewSizer(wxCommandEvent& event);

    /// Show the menubar element menu.
    void OnNewMenuBarElement(wxCommandEvent& event);

    /// Show the toolbar element menu.
    void OnNewToolBarElement(wxCommandEvent& event);

    /// Show the custom control menu
    void OnNewCustomControl(wxCommandEvent& event);

    /// Update UI for new element.
    void OnUpdateNewElement(wxUpdateUIEvent& event);

    /// Update the menubar element menu.
    void OnUpdateNewMenuBarElement(wxUpdateUIEvent& event);

    /// Update the toolbar element menu.
    void OnUpdateNewToolBarElement(wxUpdateUIEvent& event);

protected:
    wxList          m_toolbars;
    wxMenu*         m_controlMenu;
    wxMenu*         m_staticControlMenu;
    wxMenu*         m_sizerMenu;
    wxMenu*         m_windowMenu;
    wxMenu*         m_advancedMenu;
#if wbUSE_FRAME_EDITOR
    wxMenu*         m_menuBarElementMenu;
#endif
#if wbUSE_TOOLBAR
    wxMenu*         m_toolBarElementMenu;
#endif
    wxMenu*         m_pickerMenu;
    wxMenu*         m_bookMenu;
    wxMenu*         m_customControlMenu;

DECLARE_EVENT_TABLE()
};

#if wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE

#include <wx/aui/auibook.h>

class wbAuiNotebookPalette: public wxAuiNotebook
{
    DECLARE_CLASS(wbAuiNotebookPalette)

public:
    wbAuiNotebookPalette(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
    const wxSize& sz = wxDefaultSize, long style = wxAUI_NB_DEFAULT_STYLE):
        wxAuiNotebook(parent, id, pos, sz, style)
    {
        m_mgr.SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
    }

    wxList& GetCustomToolbars() { return m_customToolbars; }
    const wxList& GetCustomToolbars() const { return m_customToolbars; }

    virtual bool SetFont(const wxFont& font);

    int GetTabCtrlHeight() const;

    // Gets the height of the notebook for a given page height
    int GetHeightForPageHeight(int pageHeight);
protected:
    wxList  m_customToolbars;
};

#else

#include <wx/notebook.h>
#include <wx/choicebk.h>

class wbNotebookPalette: public wxNotebook
{
    DECLARE_CLASS(wbNotebookPalette)

public:
    wbNotebookPalette(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
    const wxSize& sz = wxDefaultSize, long style = wxNB_TOP):
        wxNotebook(parent, id, pos, sz, style)
    {
    }

    wxList& GetCustomToolbars() { return m_customToolbars; }
    const wxList& GetCustomToolbars() const { return m_customToolbars; }

protected:
    wxList  m_customToolbars;
};

class wbChoicebookPalette: public wxChoicebook
{
    DECLARE_CLASS(wbNotebookPalette)

public:
    wbChoicebookPalette(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
    const wxSize& sz = wxDefaultSize, long style = wxNB_TOP):
        wxChoicebook(parent, id, pos, sz, style)
    {
    }

    wxList& GetCustomToolbars() { return m_customToolbars; }
    const wxList& GetCustomToolbars() const { return m_customToolbars; }

protected:
    wxList  m_customToolbars;
};

#endif

/*!
 * wbDialogEditorCodeWindow represents a page showing code
 * (.h, .cpp, XRC, ...) and a panel with a Copy to Clipboard
 * button.
 */

class wbDialogEditorCodeWindow: public wxPanel
{
DECLARE_CLASS(wbDialogEditorCodeWindow)
public:
    wbDialogEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
        const wxString&
#else
        int
#endif
        lang, wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wbDialogEditorCodeWindow();

    /// Initialise the windows.
    void CreateWindows(
#if wbUSE_EDITOR_SETTINGS
        const wxString&
#else
        int
#endif
        lang);

    /// Copies the text to the clipboard.
    void OnCopyToClipboard(wxCommandEvent& event);

    /// Saves the file.
    void OnSaveText(wxCommandEvent& event);
    void OnUpdateSaveText(wxUpdateUIEvent& event);

    /// Regenerates from scratch.
    void OnRegenerate(wxCommandEvent& event);

    /// Reloads the file.
    void OnReload(wxCommandEvent& event);

    /// Changes the filename
    void OnOpenFile(wxCommandEvent& event);
    void OnUpdateOpenFile(wxUpdateUIEvent& event);

    void OnFind(wxCommandEvent& event);
    void OnReplace(wxCommandEvent& event);
    void OnUpdateFind(wxUpdateUIEvent& event);
    void OnUpdateReplace(wxUpdateUIEvent& event);

    /// Sets the code in the text control.
    void SetText(const wxString& text, bool discardEdits = true);

    /// Sets the filename.
    void SetFilename(const wxString& filename);

    /// Sets the document
    void SetDocument(wbDialogDocument* doc) { m_doc = doc; }

    /// Gets the document
    wbDialogDocument* GetDocument() const { return m_doc ; }

    /// Get text control
    wbCodeEditorCtrl* GetCodeCtrl() const { return m_codeCtrl; }

    /// Get filename control
    wxTextCtrl* GetFilenameCtrl() const { return m_filenameCtrl; }

    /// Save file if changed. Abort operation if returns FALSE.
    bool SaveIfModified(bool prompt = TRUE, bool allowCancel = TRUE, const wxString& projectFilename = wxEmptyString);

    /// Do the saving, taking source encoding into account
    bool DoSave(const wxString& filename = wxEmptyString, bool regenerate = true);

    /// Do the loading, taking source encoding into account
    bool DoLoad(const wxString& filename = wxEmptyString, bool isXRC = false);

    //void OnTextModified(wxStyledTextEvent& event);

protected:
    wbCodeEditorCtrl*   m_codeCtrl;
    wxTextCtrl*         m_filenameCtrl;
    wbDialogDocument*   m_doc;
    bool                m_ignoreUpdates;

DECLARE_EVENT_TABLE()
};

#if 0
#define wbID_SOURCE_EDITOR_COPY_CODE_TO_CLIPBOARD   4000
#define wbID_SOURCE_EDITOR_RELOAD                   4001
#define wbID_SOURCE_EDITOR_SAVE                     4002
#define wbID_SOURCE_EDITOR_REGENERATE               4003
#endif

/*!
 * Implements a dialog editing command.
 * We only need to store one state at a time,
 * since we don't have (or need) multiple selection
 * in a dialog.
 */

#define wbCMD_NEW_ELEMENT           1
#define wbCMD_PASTE                 2
#define wbCMD_CUT                   3
#define wbCMD_APPLY_PROPERTY        4
#define wbCMD_DELETE                5
#define wbCMD_REPLACE               6

class wbDialogAction;
class wbDialogCommand: public wxCommand
{
public:
    wbDialogCommand(const wxString& name);

    wbDialogCommand(const wxString& name, int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState, wbDialogDocument* savedState,
        pmDocument* parentDoc = NULL, pmDocument* insertAtDoc = NULL,
        bool ignoreFirstTime = FALSE);
    wbDialogCommand(const wxString& name, int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState, wbProperties* properties,
        bool ignoreFirstTime = FALSE);
    ~wbDialogCommand();

    bool Do();
    bool Undo();

    void AddAction(wbDialogAction* action);
    void DeleteActions();

    wxList& GetActions() { return m_actions; }
    
protected:
    wxList  m_actions;
};

/*
 * A single action (e.g. for a single proxy)
 */

class wbDialogAction: public wxObject
{
public:
    wbDialogAction(int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState, wbDialogDocument* savedState,
        pmDocument* parentDoc = NULL, pmDocument* insertAtDoc = NULL,
        bool ignoreFirstTime = FALSE);
    wbDialogAction(int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState, wbProperties* properties,
        bool ignoreFirstTime = FALSE);
    ~wbDialogAction();

    bool Do();
    bool Undo();
    bool DoAndUndo(bool doCmd); // Combine Do and Undo into one
    
protected:
    wbDialogDocument*   m_topLevelDoc;
    wbDialogDocument*   m_activeState;
    wbDialogDocument*   m_savedState;
    wbProperties*       m_properties;
    bool                m_ignoreThis; // Ignore 1st Do because we already did it
    int                 m_cmdId;
    pmDocument*         m_parent;
    pmDocument*         m_insertAt;
    pmProject*          m_project;
};

/*!
 * Represents a change we only apply at code generation time.
 */

typedef enum {
    wbCodeChangeName,       // Change the name
    wbCodeRemoveFunction    // Remove a function
} wbCodeChangeType;

class wbCodeChange: public wxObject
{
public:
    wbCodeChange(wbProxy* proxy, const wbProperty& prop, const wxVariant& oldValue, const wxString& extraInfo = wxEmptyString)
    { 
        m_proxy = proxy; m_type = wbCodeChangeName; m_property = prop; m_oldValue = oldValue;
        m_extraInfo = extraInfo;
    }

    wbCodeChange(wbProxy* proxy, wbCodeChangeType type, const wxString& str)
    {
        m_proxy = proxy;
        m_type = type;
        m_extraInfo = str;
    }

    /// Returns the property
    wbProperty& GetProperty() { return m_property; }

    /// Returns the old value for a name change
    const wxVariant& GetOldValue() const { return m_oldValue; }

    /// Returns the 'extra info'
    const wxString& GetExtraInfo() const { return m_extraInfo; }

    /// Returns the type
    wbCodeChangeType GetType() const { return m_type; }

    /// Returns the proxy this change relates to
    wbProxy* GetProxy() const { return m_proxy; }

private:
    wbProperty          m_property;
    wxVariant           m_oldValue;
    wxString            m_extraInfo;
    wbCodeChangeType    m_type;
    wbProxy*            m_proxy; // which proxy this change relates to
};

/*!
 * wbDialogCodeEditorCtrl
 * Specialised version of code editor control to
 * deal with modification notification
 */

class wbDialogCodeEditorCtrl: public wbCodeEditorCtrl
{
DECLARE_CLASS(wbDialogCodeEditorCtrl)
public:
    wbDialogCodeEditorCtrl(
#if wbUSE_EDITOR_SETTINGS
        const wxString& defaultLang,
#else
        int defaultLang,
#endif
        wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

// Event handlers

    void OnChar(wxKeyEvent& event);
    void OnKeyDown(wxKeyEvent& event);
//    void OnModified(wxStyledTextEvent& event);

    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);

// Operations

    void SetDocModified();

    // Overridden to detect modification
    virtual void OnModify() { SetDocModified(); }

protected:

DECLARE_EVENT_TABLE()
};


#endif
    // _WB_WBDOCVIEW_H_

