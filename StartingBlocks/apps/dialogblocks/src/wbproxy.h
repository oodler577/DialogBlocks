/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxy.h
// Purpose:     Dialog control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxy.h,v 1.50 2007/10/09 13:30:09 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXY_H_
#define _WB_WBPROXY_H_

#include "propertyeditor/wbproperty.h"

#include "symbols.h"

#if wbUSE_GRID_BAG_SIZER
#include "wx/gbsizer.h"
#endif

#if wbUSE_INTEGRITY_CHECKER
#include "wbintegritychecker.h"
#endif

class wbDialogDocument;
class pmVariantArray;
class pmDocument;
class wbProxyEvtHandler;
class wbDialogModuleClientData;
class wbSourceFile;
class wbSizerProxy;
class wbEventHandlerInfos;
class wbEventHandlerInfo;
class wbFunctionInfos;
class wxImageList;
class wbDialogModule;
class pmProject;

#if !wxCHECK_VERSION(2,5,4)
#ifndef wxBookCtrlBase
#define wxBookCtrlBase wxBookCtrl
#define wxBC_DEFAULT 0
#endif
#else
class WXDLLEXPORT wxBookCtrlBase;
#endif

/*!
 * Style flags for code generation.
 */

// Generate C++ for XRC
#define wbCODE_XRC          1

// Generate C++ for pure C++
#define wbCODE_CPP          2

// Include sizer code
#define wbCODE_SIZER        4

// Only generate this element's code.
// Actually, not used.
#define wbCODE_ONLY_THIS    8

/*
 * For readability when using ConvertUnit
 */

#define wbTO_DIALOG FALSE
#define wbTO_PIXELS TRUE

/*
 * Kind of image to deal with
 */

#define wbIMAGE_BITMAP    1
#define wbIMAGE_ICON      2
#define wbIMAGE_ART       4

/* Return values for wbProxy::ApplyProperty
 */

typedef enum {
    wbOK,
    wbUNKNOWN,
    wbFAIL
} wbApplyValue;

/* Types of default spacing
 */

typedef enum {
    wbBORDER_SIZE,
    wbSPACER_SIZE
} wbDefaultSpacing;

/*
 * Flags for window id/name reallocation
 */

#define wbALLOCATE_ID_NAME                  0x0001
#define wbALLOCATE_ID_VALUE                 0x0002
#define wbALLOCATE_GLOBALLY                 0x0004
#define wbALLOCATE_RESET_FILENAMES          0x0008
#define wbALLOCATE_RECURSE                  0x0010
#define wbALLOCATE_RENAME_EVENT_HANDLERS    0x0020
// Always rename id name, even if already unique
#define wbALLOCATE_ALWAYS_RENAME            0x0040
// Also reallocate the class name to be unique
#define wbALLOCATE_CLASS                    0x0080
// reallocate the pane name to be unique
#define wbALLOCATE_AUI_PANE                 0x0100
// First reset all the values in the proxy and its descendants to -1 so we don't erroneously ignore values which will then be renumbered
#define wbALLOCATE_RESET_VALUES_FIRST       0x0200
// Only do reallocation (for most items) if we don't have another element with this "Id name"
#define wbALLOCATE_ONLY_IF_ID_NAME_DUPLICATE 0x0400
#define wbALLOCATE_NO_SOURCE_RENAMING       0x0800

#define wbALLOCATE_DEFAULT (wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE|wbALLOCATE_GLOBALLY|wbALLOCATE_RESET_FILENAMES|wbALLOCATE_RECURSE|wbALLOCATE_RENAME_EVENT_HANDLERS|wbALLOCATE_AUI_PANE)

/*
 * Flags for OnRemoveChild
 */

#define wbREMOVE_CHILD_HIDING               0x0001

/*!
 * Base proxy class.
 */

class wbProxy: public wxObject
{
DECLARE_CLASS(wbProxy)
    friend class wbDialogModule;

public:
// Constructors and destructors

    wbProxy();
    wbProxy(const wbProxy& proxy);
    ~wbProxy();

// Operations

    /// Do initialisation: calls AddProperties(). Used for brand new elements.
    virtual bool Create(wbProxy* parent) { AddProperties(parent); return true; }

    /// Do initialisation: calls AddProperties(). Used when reading in items.
    virtual void CreateBasic(wbProxy* parent) { AddProperties(parent); }

    /// Do initialisation after first creation of element
    virtual void Initialize() {} ;

    /// This only copies the properties.
    void CopyObject(const wbProxy& proxy);

    /// Clone the object
    virtual wbProxy* Clone() = 0;

    /// Clone the whole hierarchy
    wbProxy* DeepClone();

    /// Add the property if not found
    virtual wbProperty* AddProperty(const wxString& descr, const wxVariant& variant,
        const wxString& editorType = wxEmptyString,
        const wxString& groupName = wxEmptyString,
        const wxString& exclusivityGroupName = wxEmptyString,
        long styleValue = 0);

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) {}

    /// Recursively deletes all chidren;
    virtual void Destroy(bool deleteWindows = TRUE);

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE) = 0;

    /// Add a child
    virtual void AddChild(wbProxy* proxy, wbProxy* insertAt = NULL);

    /// Remove a child (but don't delete it)
    virtual void RemoveChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* WXUNUSED(proxy)) {};

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* WXUNUSED(proxy), int WXUNUSED(flags)) {};

    /// Allows special processing for removing the child's window from this parent window.
    /// The preference is for the child window not to be deleted, but if it must
    /// be deleted, the function will return true. Should return false if the window
    /// was not deleted.
    virtual bool OnRemoveChildWindowFromParent(wbProxy* WXUNUSED(childProxy)) { return false; }

    /// Allows a proxy class to take action after
    /// a child has been shown in the editor
    virtual void OnShowChild(wbProxy* proxy) {};

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* WXUNUSED(proxy)) {};

    /// Creates the element (sizer or window)
    virtual bool CreateElement(bool inEditor) { return FALSE; }

    /// Destroys the element (sizer or window)
    virtual bool DestroyElement() { return FALSE; }

    /// Resets the pointer to the element (sizer or window)
    virtual bool ResetElement() { return FALSE; }

    /// Draw this element if there is no other visual representation. E.g. sizer, spacer.
    virtual bool Draw(wxDC& WXUNUSED(dc), wxWindow* WXUNUSED(win)) { return false; }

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

    /// Called to apply the property to the element, for example
    /// when the user has changed a property in the property editor,
    /// or when initialising the element.
    // If recreate is FALSE, ignore any property application that requires
    // recreation of the element, since this is assumed to have been
    // done in initialisation.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Calls ApplyProperty.
    virtual void ApplyProperties(bool recreate);

    /// Calls ApplyProperty, but with an exception list.
    virtual void ApplyProperties(bool recreate, const wxArrayString& exceptions);

    /// Applies the given properties, and updates the property editor if
    /// necessary
    virtual void ApplyProperties(const wbProperties& properties, const wxString& cmdLabel = wxT("Properties"));

    /// Updates the dialog layout.
    virtual void UpdateDialogLayout();

    /// Recursively lays out hierarchy.
    virtual void RecursivelyLayout();

    /// Preview this top-level proxy.
    virtual bool Preview(wxWindow* WXUNUSED(parent), bool WXUNUSED(prototypeMode) = false) { return FALSE; }

#if wbUSE_AUI_SUPPORT
    // Recursively call Update on AUI managers
    void RecursiveAuiUpdate();
#endif

    /// Notifies the document and project that something changed.
    /// Also modifies any referring objects (whose Event sources
    /// property references this object) if arg is true.
    virtual void Modify(bool modifyAnyReferringObjects = true);

    /// Allows children to be aligned in the given
    /// direction
    virtual bool AllowChildOrientation(int orient) { return FALSE; }

    /// Determine whether the given property can be user-edited.
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect() = 0;

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int WXUNUSED(codeStyle)) { return wxEmptyString; }

    /// Generate C++ code that needs to be inserted after the child code
    virtual wxString GenerateCPPCodePost(int WXUNUSED(codeStyle)) { return wxEmptyString; }

    /// Generate C++ code for this element, and recurse.
    virtual wxString GenerateCPPCodeRecursively(int codeStyle) ;

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) { return wxEmptyString; }

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return FALSE; }

    /// Generate C++ code for this action
    virtual wxString GenerateCPPActionCode(const wxString& actionName, const wxString& actionArgs, int codeStyle) ;

    /// Checks if files need updating, e.g. if externally edited
    virtual bool CheckFilesUpdated(bool force = FALSE, const wxString& filename = wxEmptyString, bool suppressPromptForThisFile = false) ;

    /// Generate an event table entry for this element
    virtual wxString GenerateEventTableEntry(wbProxy* targetProxy, bool force = false) ;

    /// Generate the body of an event handler
    virtual wxString GenerateEventHandlerBody(int codeStyle, wbProxy* proxy, wbEventHandlerInfo* info, bool usingConnect);

    /// Generate an event handler for this element
    virtual wxString GenerateEventHandler(int codeStyle, bool isUpdateEvent, bool onlyIfDoesNotExist, wbSourceFile* sourceFile, wbProxy* targetProxy = NULL, bool force = false) ;

    /// Generate an event handler declarations for this element
    virtual wxString GenerateEventHandlerDeclaration(bool isUpdateEvent, wbProxy* targetProxy, bool force = false) ;

    /// Generate Connect calls for this element
    virtual wxString GenerateConnectCallsForElement(int codeStyle, wbProxy* targetProxy, bool force = false) ;

    /// Generate a member function for this element
    virtual wxString GenerateMemberFunction(bool WXUNUSED(onlyIfDoesNotExist), wbSourceFile* WXUNUSED(sourceFile)) { return wxEmptyString; }

    /// Generate a member function declaration
    virtual wxString GenerateMemberFunctionDeclaration() { return wxEmptyString; }

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool WXUNUSED(isDeclaration), int WXUNUSED(genStyle)) { return wxEmptyString; }

    /// Generate a C++ destructor for this element
    virtual wxString GenerateCPPDestructor(bool WXUNUSED(isDeclaration), int WXUNUSED(genStyle)) { return wxEmptyString; }

    /// Generate creation code
    virtual void GenerateCreationDetails(wxString& WXUNUSED(str), int WXUNUSED(genStyle)) {};

    /// Generate destruction code
    virtual void GenerateDestructionDetails(wxString& WXUNUSED(str), int WXUNUSED(genStyle)) {};

    /// Override to specify that this is an abstract class and the user should be prompted
    /// to fill in some details.
    virtual bool IsAbstractClass() const { return false; }

    /// Generate essential virtual function declarations
    virtual wxString GetEssentialCPPVirtualFunctionDeclarations() { return wxEmptyString; };

    /// Generate essential virtual function implementations
    virtual wxString GetEssentialCPPVirtualFunctionImplementations() { return wxEmptyString; };

    /// Generate C++ for attaching unknown controls,
    /// when generating C++ for XRC.
    wxString GenerateAttachUnknownControls();

    /// Generate the XPMs from the list of image documents
    // void GenerateXPMs(wxList& docs, wxString& str, bool inlineImages);

    /// Generate the XPMs from the list of image filenames
    void GenerateXPMs(wxArrayString& filenames, wxString& str, bool inlineImages, int imageMode);

    /// Generate (write) special XPMs that are normally internal,
    /// e.g. wxContextHelpButton
    void GenerateSpecialXPMs();

    /// Generate all event table entries
    void GenerateEventTableEntries(wxString& str, int level, wbProxy* targetProxy, bool force = false);

    /// Generate all event handlers
    void GenerateEventHandlers(wxString& str, int codeStyle, bool onlyIfDoesNotExist = FALSE, wbSourceFile* sourceFile = NULL,
        int level = 1, wbProxy* targetProxy = NULL, bool force = false);

    /// Generate all event handler declarations
    void GenerateEventHandlerDeclarations(wxString& str, int level, wbProxy* targetProxy = NULL, bool force = false);

    // Find controls in window and assign to any member variables
    void GenerateMemberVariableAssignmentsForXRC(wxString& str, int level);    

#if wbUSE_VARIABLE_EDITOR
    /// Generate all custom member variable declarations
    void GenerateCustomMemberVariablesDeclarations(wxString& str);

    /// Generate all custom member variable initialisations
    void GenerateCustomMemberVariablesInitialisations(wxString& str);

    /// Generate all custom member variable accessors
    void GenerateCustomMemberVariablesAccessors(wxString& str);

    /// Generate the validator construction
    void GenerateValidators(wxString& str, int codeStyle) ;

#endif
    /// Generate member variable initialisation (these are
    /// the window objects with "Member variable name" specified)
    void GenerateMemberVariableInitialisation(wbProxy* proxy, wxString& str, int level);

    /// Generate all forward declarations.
    void GenerateForwardDeclarations(wbProxy* proxy, wxString& str, wxArrayString& soFar);

    /// Generate any Connect calls
    void GenerateConnectCalls(wxString& str, int level, int codeStyle, wbProxy* targetProxy, bool force = false) ;

    /// Generate any Disconnect calls
    void GenerateDisconnectCalls(wxString& str, int level, int codeStyle, wbProxy* targetProxy) ;

    /// Generate the include files code
    void GenerateIncludesH(wxString& str);
    void GenerateIncludesH(wxArrayString& arrStr);
    void GenerateIncludesCPP(wxString& str);
    void GenerateIncludesCPP(wxArrayString& arrStr, const wxString& sourceFile);

    /// Generate all extra member function declarations
    void GenerateMemberFunctionDeclarations(wxString& str, int level);

    /// Generate all extra member functions
    void GenerateMemberFunctions(wxString& str, bool onlyIfDoesNotExist = FALSE, wbSourceFile* sourceFile = NULL,
        int level = 1);

    /// Write code to disable the context help button
    /// if using XRC, under platforms where it's not needed.
    void GenerateContextHelpDisablingCode(wxString& str);

    /// Write code to set the foreground and/or background colour.
    virtual wxString GenerateColourSetting(const wxString& identifier);

    /// Generate a colour setting.
    wxString GenerateColourSettingForProperty(const wxString& identifier, const wxString& propName, const wxString& setterName);

    /// Generate a string array
    wxString GenerateStringArray(const wxString& variableName, const wxArrayString& itemsArray);
    wxString GenerateStringArray(const wxString& variableName, const wxString& itemsStr);

    /// Get a suitable name for a string array
    wxString GetStringArrayVariable(const wxString& rootName);

    /// Generates code suitable for insertion into a constructor or other function.
    /// variableInitialisation is filled with variable declarations if the value
    /// is particularly complicated, such as a wxStringArray.
    /// editorType can be e.g. "image", and propType might be e.g. "wxString".
    wxString GeneratePropertyValue(wbProperty* prop, const wxString& editorType, const wxString& propType, wxString& variableInitialisation, bool dontTranslateString);

    /// Write code to hide the window if necessary
    virtual wxString GenerateHiding(const wxString& identifier);

    /// Hide the window if necessary
    virtual void HideIfNecessary(bool inEditor, wxWindow* window);

    /// Generate the member variable declarations.
    void GenerateMemberVariableDeclarations(wxString& str, int level);

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* WXUNUSED(infos)) {};

    /// Add update event handler
    virtual void EnumerateUpdateEventHandler(wbEventHandlerInfos* infos);

    /// Enumerate all functions known to this class
    virtual void EnumerateFunctions(wbFunctionInfos* WXUNUSED(infos)) {};

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

#if wbUSE_IMAGE_FUNCTIONS
    /// Generate bitmap or icon retrieval code
    virtual void GenerateBitmapRetrieval(wxString& str, bool isBitmap, wxArrayString* bitmapsDone = NULL);

    /// Generate the code that calls GetBitmapResource or GetIconResource
    /// currentContext represents the window that's "this" in the currently
    /// generated code.
    virtual wxString GenerateBitmapAssignment(const wxString& imageFilename, /* const wxString& parentVariable, */ wbProxy* currentContext, bool isBitmap);
#endif

// Helpers

    /// Update the tree item label
    virtual void UpdateTreeItem();

    /// Initialize the tree item label and document name
    virtual void InitializeTreeItem();

    /// Recreates the element.
    void RecreateElement()
    {
        DestroyElement();
        CreateElement(TRUE);
        if (GetParent())
            GetParent()->OnRecreateChild(this);
    }

    /// Redisplays the document from scratch
    void RedisplayDocument();

    /// Returns the associated window, if any
    virtual wxWindow* GetWindow() const { return NULL; }

    /// Creates windows/sizers for all children of this proxy.
    virtual bool CreateElements(bool inEditor);

    /// Destroys window/sizer pointers for all children of this proxy.
    virtual bool DestroyElements();

    /// Clears window/sizer pointers for all children of this proxy.
    virtual bool ResetElements();

    /// Recreates the element hierarchy from this point.
    virtual void RecreateElementHierarchy();

    /// Finds all image documents that are referenced by elements.
    void FindAllReferencedImageDocuments(wxList& imageDocs, int imageType, bool xpmsOnly);

    /// Finds all image filenames referenced by elements.
    /// These are absolute paths.
    /// If level is -1, find all images.
    /// If level > 0, only find the images for this window, and descendants
    /// until the next 'independent' window.
    void FindAllReferencedImageFilenames(wxArrayString& imageFilenames, int imageType, bool xpmsOnly = false, int level = -1);

    /// Finds all proxy objects whose "Event sources" references this object
    void FindAllEventSinks(wxList& eventSinks);
    /// Helper: find all event sinks within one proxy
    void FindAllEventSinks(wbProxy* proxy, wxList& eventSinks);

    /// Finds the variable names in the nearest independent proxy ancestor
    void FindAncestorVariableNames(wxArrayString& variableNames);

    /// Find variable or code returning suitable ancestor window
    wxString FindSuitableAncestorWindowVariable();

    /// Finds a control in this dialog with the given ID
    wbProxy* FindWindowById(wxWindowID id, wbProxy* proxy = NULL, wbProxy* exceptThis = NULL);

    /// Finds a control in this dialog with the given ID name
    wbProxy* FindWindowByIdName(const wxString& idName, wbProxy* proxy = NULL);

    /// Finds a control in this dialog with the given class name
    wbProxy* FindWindowByClassName(const wxString& className, wbProxy* proxy = NULL);

    /// Finds the dialog to place the element on.
    wxWindow* FindParentWindow(bool getClient = TRUE);

    /// Finds the top-level window proxy.
    wbProxy* FindTopLevelProxy(bool windowOnly = true) const;

    /// Find the top-level sizer, if any.
    wbSizerProxy* FindTopLevelSizerProxy() const;

    /// Returns true if this dialog/panel proxy
    /// contains a top-level sizer
    virtual bool HasTopLevelSizer();

    /// Does the proxy contain this event?
    bool HasEvent(int eventId, wxString& functionName, wxString& actionName, wxString& actionParameter, wxString& className);
    bool HasEvent(const wxString& eventName, wxString& functionName, wxString& actionName, wxString& actionParameter, wxString& className);

    /// Returns true if the proxy "Platform" value matches the
    /// currently-set value
    bool MatchesCurrentPlatform() ;

    /// Returns true if is in a visible portion of the hierarchy,
    /// i.e. no ancestor returns false from MatchesCurrentPlatform.
    bool IsVisibleForPlatform() ;

    /// Returns the wxWidgets target version
    wxString GetTargetVersion() const;

    /// Convert to/from dialog units, _if_ dialog units is on.
    long ConvertUnitX(long x, bool toPixels = true, wbProxy* parent = NULL);

    /// Convert to/from dialog units, _if_ dialog units is on.
    long ConvertUnitY(long y, bool toPixels = true, wbProxy* parent = NULL);

    /// Convert a default spacing value to dialog units, _if_ dialog units is on.
    long ConvertToDialogUnitsDefaultX(wbDefaultSpacing defaultValueType, wbProxy* parent = NULL);

    /// Convert a default spacing value to dialog units, _if_ dialog units is on.
    long ConvertToDialogUnitsDefaultY(wbDefaultSpacing defaultValueType, wbProxy* parent = NULL);

    /// Convert to/from dialog units, _if_ dialog units is on.
    wxPoint ConvertUnit(const wxPoint& pt, bool toPixels = true, wbProxy* parent = NULL);

    /// Convert to/from dialog units, _if_ dialog units is on.
    wxSize ConvertUnit(const wxSize& sz, bool toPixels = true, wbProxy* parent = NULL);

    /// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
    long ConvertUnitXForSpacing(long x, bool toPixels = true);

    /// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
    long ConvertUnitYForSpacing(long y, bool toPixels = true);

    /// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
    wxPoint ConvertUnitForSpacing(const wxPoint& pt, bool toPixels = true);

    /// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
    wxSize ConvertUnitForSpacing(const wxSize& sz, bool toPixels = true);

    /// Returns true if we're not going to convert piels to dialog units for sizers,
    /// for compatibility with old versions of Jutoh.
    /// So far, per project only, but implement per proxy for future proofing.
    bool GetUseSizerPixelCompatibility();

    /// Make an appropriate wxSize string, possibly with
    /// dialog units call.
    wxString MakeSize(const wxString& parentVariable, bool defaultWidth = false, bool defaultHeight = false);

    /// Make an appropriate wxPoint string, possibly with
    /// dialog units call.
    wxString MakePosition(const wxString& parentVariable);

    /// Returns true if this proxy should have
    /// its own independent code generated for it
    virtual bool IsIndependent() ;

    /// Returns true if the user hasn't chosen not to generate the code for this
    /// class.
    virtual bool ShouldGenerateImplementation() ;

    /// Finds the nearest panel-or-dialog ancestor proxy
    /// If findIndependentClass, only returns the nearest window proxy
    /// that has its own class, rather than (say) the immediate parent of
    /// the window.
    wbProxy* FindPanelAncestorProxy(bool findIndependentClass = FALSE);

    /// Finds the nearest ancestor proxy that has separate files.
    wbProxy* FindSeparateFilesAncestorProxy();

    /// Finds all the proxies representing
    /// dialogs or panels that should have their
    /// own classes.
    void FindAllPanels(wxList& panels);

    /// Finds all the proxies that should have their own
    /// files.
    void FindAllProxiesWithSeparateFiles(wxList& panels);

    /// Finds all the proxies that have foreign or
    /// unknown controls. This includes (a) wbForeignCtrlProxy
    /// and (b) any other control whose base class is different
    /// from the "Class" property.
    void FindAllForeignWindows(wxList& windows, wbProxy* proxy);

    /// Find the sizer item for this element.
    virtual wxSizerItem* FindSizerItem();

    /// Allocate a new ID for the new proxy
    void AllocateNewWindowId();

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout() {};

    /// Override to do something other than recursively layout
    virtual void Layout() { RecursivelyLayout(); }

    /// Recursively set all wxSashWindow sashes since they can be wrongly
    /// set initially due to initial sizing behaviour
    void SetSashPositions();

    /// Do we have any nested splitters?
    bool HasNestedSplitters();
    bool HasSeveralNestedSplitters(int& count);

    /// Recursively generate code to set all wxSashWindow sashes since they can be wrongly
    /// set initially due to initial sizing behaviour
    void GenerateSetSashPositions(wxString& str, int codeStyle);

#if 0
    /// Generate a new ID name for the new proxy
    void AllocateNewWindowIdName(const wxString& prefix);

    /// Re-allocate the ID for this proxy and its children
    void ReallocateWindowIds();
    void ReallocateWindowIdsHelper(wbDialogModule* dialogModule, pmProject* project, wbProxy* topProxy);
#endif

    /// Recursively reallocate id names and ids (e.g. when pasting a subtree
    /// of controls/sizers). Derive the ID name from the
    /// class name. If is standard id, leave it alone.
    /// If is already unique, also leave it alone.
    /// If globally is true, make them unique for the project,
    /// otherwise unique only for the dialog.
    void ReallocateNewWindowNamesAndIds(int flags = wbALLOCATE_DEFAULT);
    void ReallocateNewWindowNamesAndIdsHelper(wbDialogModule* dialogModule, pmProject* project, wbProxy* topProxy, int flags = wbALLOCATE_DEFAULT );

    /// Reset the id values to -1 so we won't take them into account when renumbering
    void ResetIdValues();

    /// Generate a new class name for the new proxy
    void AllocateNewClassName(const wxString& prefix);

    /// Generate a capitalised identifier from the given name
    wxString MakeIdentifier(const wxString& name);

    /// Generate and set the identifier from the member variable
    void GenerateIdFromMember(const wxString& memberVariable1);

    /// Fix any pending code changes for name change
    void AddNameChange(const wxString& className, const wxString& oldName, const wxString& newName);

    /// Add an identifier name change, fixing any pending code changes for id name change
    void AddIdNameChange(const wxString& className, const wxString& oldIdName, const wxString& newIdName);

    /// Change the id name and fix event names, adding code changes if necessary
    void ChangeIdName(const wxString& oldIdName, const wxString& newIdName, bool doSourceRenaming = true);

    /// Get the generalised sizer style (flag)
    virtual int GetSizerStyle();

    /// Get the window style
    virtual int GetWindowStyle();

    /// Apply the generalised sizer style (flag)
    virtual void ApplySizerStyle();

    /// Get the generalised sizer style (flag)
    virtual wxString GetSizerStyleString();

    /// Get the option
    virtual int GetSizerOption();

    /// Apply the generalised sizer style (flag)
    virtual void ApplySizerOption();

    /// Get the border
    virtual int GetSizerBorder(bool convertUnit = true);

    /// Apply the generalised sizer style (flag)
    virtual void ApplySizerBorder();

    /// Add basic sizer item properties (alignment etc.)
    virtual void AddSizerItemProperties(wbProxy* parent);

    /// Add help text and tooltip properties
    virtual void AddHelpProperties(bool includeTooltip = TRUE);

    /// Add "Platform" property
    virtual void AddPlatformProperties();

    /// Apply width and height properties.
    virtual wbApplyValue ApplySizeProperty(wbProperty* WXUNUSED(prop), const wxVariant& WXUNUSED(oldValue), bool WXUNUSED(recreate)) { return wbUNKNOWN; }

    /// Divide up a pipe-separated list of strings into an array.
    bool SplitStrings(const wxString& str, wxArrayString& strArray);

    /// Initialises the standard identifier arrays
    static void InitialiseStandardIdentifiers();

    /// Initialises the standard identifier arrays
    static void InitialiseForwardDeclarations();
    static void CleanupStandardIdentifiers();
    static void AddIdentifier(const wxString& name, int id);
    static int GetStandardIdentifierForName(const wxString& name);
    static const wxArrayString& GetStandardIdentifierNames() { return sm_standardIdentifierNames; }

    /// Allocate a C++ identifier for each proxy object, returning true
    /// if there were changes.
    bool AllocateIdentifiers(int& id, bool alwaysAllocate);

    // Helpers
    int DoAllocateIdentifiers(int& id, bool alwaysAllocate, const wxArrayString& existingIds);
    void GetIdentifiers(wxArrayString& ids);

    /// Generate C++ to allow Unicode strings in source code. Returns false if no
    /// processing was done.
    bool ConvertToSourceFriendlyUnicode(wxString& value);

    /// Generate an appropriately quoted string.
    /// If multiline is TRUE, it will assume that newlines and tabs
    /// are legitimate, otherwise it will quote them.
    wxString GenerateQuotedString(const wxString& value, bool multiline = FALSE, bool forceNoTranslate = FALSE);

    /// Make an identifier compatible with XRC ids
    /// by enclosing in XRCID _if_ is not a standard id.
    wxString MakeXRCId(const wxString& idName) ;

    /// Extract the actual label from a combined symbol/value pair.
    wxString ExtractLabel(const wxString& value);

    /// Generate the whole C++ fragment for this dialog
    virtual wxString GenerateCPP();

    /// Generate the whole C++ fragment for all dialogs that have separate files (not yet used)
    virtual bool GenerateCPPAll();

    wxString GenerateCPPDialog(wbProxy* proxy);

    /// Generate the main C++ implementation parts for this dialog
    virtual wxString GenerateCPPTemplate();

    /// Generate the resource function, if a resource
    virtual wxString GenerateResourceFunctionDeclaration(int WXUNUSED(codeStyle)) { return wxEmptyString; }

    /// Generate the resource function implementation
    virtual wxString GenerateResourceFunctionImplementation(int WXUNUSED(codeStyle)) { return wxEmptyString; }

    // Some strings only dealt with by header generation
    // have to be added to the symbol table within GenerateCPPDialog,
    // before the symbol file is generated.
    void AddHeaderStringsToSymbolTable(wbProxy* proxy);

    /// Generate the whole header fragment for this dialog
    virtual wxString GenerateH();

    /// Generate the whole H fragment for all dialogs that have separate files (not yet used)
    virtual bool GenerateHAll();

    /// Generate the class declaration for this panel/dialog
    virtual wxString GenerateClassDeclaration();

    /// Generate the whole XRC fragment for this dialog
    wxString GenerateXRC(bool useMemoryFS = FALSE);

    /// Generate the #defines for this dialog (identifiers only)
    wxString GenerateCPPDefines(bool onlyForIndependentWindows = FALSE, bool useEnums = false);
    wxString GenerateCPPDefines(bool useEnums, wbProxy* proxy, wxArrayString& symbols, wxArrayInt& values, bool onlyForIndependentWindows, int level = 0);

    /// Generate the symbol #defines
    wxString GenerateSymbolDefines(bool onlyForIndependentWindows = false);

    /// Generate the symbol include file for this dialog,
    /// if any (if Extract Strings is on)
    void GenerateSymbolFile();

    /// Generate the code to add this to the parent sizer.
    /// If identifier is not empty, use it instead of the
    /// usual variable name.
    virtual wxString GenerateCPPCodeAddToParent(const wxString& WXUNUSED(identifier) = wxEmptyString, bool WXUNUSED(useDummyNames) = FALSE) { return wxEmptyString; }

    // Finds the platform condition for this or an ancestor element.
    // If there is none, or it's <Any platform>, we return an
    // empty string.
    wxString FindPlatformCondition(bool findAncestorCondition = true);

    /// Generate #ifdefs for the platform condition
    virtual wxString GeneratePlatformConditionStart(bool findAncestorCondition = true);

    /// Generate #endif for the platform condition
    virtual wxString GeneratePlatformConditionEnd(bool findAncestorCondition = true);

    /// Apply any pending code changes
    virtual bool ApplyCodeChanges(wbSourceFile& sourceFile, wbProxy* topProxy /* contains the changes */);

    /// Apply class name change to all relevant event handlers
    virtual bool ApplyClassNameChange(const wxString& oldClass, const wxString& newClass);

    /// Returns all the image filenames in the project.
    void EnumerateAllImages(wxArrayString& imageFilenames, pmDocument* doc) ;

    /// Make an event handler function name out of the
    /// identifier
    wxString MakeEventHandlerName(const wxString& name, const wxString& prefix);

    /// Returns the project client data for the dialog module.
    wbDialogModuleClientData* GetClientData() const;

    /// Returns the project for the dialog module.
    pmProject* GetProject() const;

    /// Loads the named bitmap, or if not available, loads
    /// the given resource from the DialogBlocks .bin file.
    virtual bool LoadBitmapOrResource(wxBitmap& bitmap, const wxString& filename,
        const wxString& fallbackResourceName = wxEmptyString);

    /// Loads the named icon, or if not available, loads
    /// the given resource from the DialogBlocks .bin file.
    virtual bool LoadIconOrResource(wxIcon& bitmap, const wxString& filename,
        const wxString& fallbackResourceName = wxEmptyString);

    /// Get the relative pathname if it's relative to the
    /// given folder, else just return the filename
    wxString ExtractRelativeFilename(const wxString& filename, const wxString& relativeTo) const;

    /// Given a filename, which may be relative to the project path, make
    /// it relative to the given file, relativeTo. This allows us to
    /// compute an include relative to the location of the file it's included
    /// from.
    wxString ExtractRelativeFilenameForInclusion(const wxString& filename, const wxString& projectPath,
                                                      const wxString& relativeTo) const;

    /// Get the string to be used as whitespace following the function return type
    /// in function implementation.
    wxString GetFunctionReturnTypeWhitespace();

    /// Find all the unique identifier names in the proxy and its children
    virtual void FindAllIdentifiers(wxArrayString& identifiers, bool topLevelWindowsOnly = false);

    /// Add scope to the given identifier name if necessary
    wxString MakeScopedIdName(const wxString& idName, int codeStyle, bool force = false);

    /// Add scope to the given identifier name if the window is independent, i.e.
    /// for the purposes of creating a control, the creation code is outside of the scope of
    /// the window in question.
    wxString MakeScopedIdNameIfIndependent(const wxString& idName = wxEmptyString, int codeStyle = wbCODE_CPP);

    /// Find the scope to add to an identifier of unknown origin, first searching
    /// 'this' hierarchy, then globally.
    wxString MakeScopedIdNameInProject(const wxString& idName, int codeStyle, bool force = false);

    /// Get the window styles using CombineStylesString
    virtual wxString GetWindowStylesString(const wxString& targetVersion, const wxString& styleTag = wxT("window-style"));

    /// Synchronize editor and files on disk
    virtual bool SyncDocuments(int flags);

    /// Instantiate templates
    wxString InstantiateTemplate(int templ, const wxString& body, wbDialogModule* dialogModule = NULL);
    wxString InstantiateFunctionDeclTemplate(const wxString& body, wbDialogModule* dialogModule = NULL);
    wxString InstantiateFunctionImplTemplate(const wxString& body, wbDialogModule* dialogModule = NULL);

// Accessors

    /// Returns the list of children.
    wxList& GetChildren() { return m_children; }

    /// Gets the number of children
    size_t GetChildCount() const { return m_children.GetCount(); }

    /// Gets the nth child
    wbProxy* GetChild(size_t i) const { return (wbProxy*) m_children.Item(i)->GetData(); }

    /// Sets the associated document.
    void SetDocument(wbDialogDocument* doc) { m_document = doc; }

    /// Nulls the document point recursively
    void NullDocuments();

    /// Returns the associated document.
    wbDialogDocument* GetDocument() const { return m_document; }

    /// Sets the parent
    void SetParent(wbProxy* parent) { m_parent = parent; }

    /// Returns the parent.
    wbProxy* GetParent() const { return m_parent; }

    /// Returns the help file for this proxy
    virtual wxString GetClassHelpFile() ;

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Returns the base title (e.g. class, or name) to be prepended
    /// to rest of title
    virtual wxString GetBaseTreeTitle() const { return wxEmptyString; }

    /// Sets the title to be shown in the project tree.
    virtual void SetTreeTitle(const wxString& title) { m_treeTitle = title; }

    /// Sets the properties
    virtual void SetProperties(const wbProperties& prop) { m_properties = prop; }

    /// Returns the properties
    virtual wbProperties& GetProperties() { return m_properties ; }
    virtual const wbProperties& GetProperties() const { return m_properties ; }

    /// Returns a string property.
    wxString GetPropertyString(const wxString& name) const;

    /// Returns a numeric property.
    long GetPropertyLong(const wxString& name) const;

    /// Returns a double property.
    double GetPropertyDouble(const wxString& name) const;

    /// Returns a bool property
    bool GetPropertyBool(const wxString& name) const;

    /// Returns a wxColour property
    wxColour GetPropertyColour(const wxString& name) const;
    wxColour GetColour(const wxString& value) const;

    /// Returns true if it has the given property
    bool HasProperty(const wxString& name) const;

    /// Sets a string property, updating the property view and calling ApplyProperty.
    void SetPropertyString(const wxString& name, const wxString& value, bool notify = TRUE) ;

    /// Sets a numeric property, updating the property view and calling ApplyProperty.
    void SetPropertyLong(const wxString& name, long value, bool notify = TRUE) ;

    /// Sets a double property, updating the property view and calling ApplyProperty.
    void SetPropertyDouble(const wxString& name, double value, bool notify = TRUE) ;

    /// Sets a bool property, updating the property view and calling ApplyProperty.
    void SetPropertyBool(const wxString& name, bool value, bool notify = TRUE) ;

    /// Sets the C++ variable identifier
    virtual void SetIdentifier(const wxString& id) { m_identifier = id; }

    /// Gets the C++ variable identifier
    virtual const wxString& GetIdentifier() const { return m_identifier ; }

    /// Gets the C++ variable identifier, or member variable name if there one
    virtual wxString GetIdentifierOrMember() const;

    /// Gets the C++ variable identifier, or member variable name if there one.
    /// But if independent, don't use member because the member variable
    /// is in the parent's class.
    virtual wxString GetIdentifierOrMemberCheckIndependence() const;

    /// Returns the event type for this element e.g. wxCommandEvent.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventType() { return wxEmptyString; }

    /// Get the C++ base class name, for elements with generated classes.
    virtual wxString GetCPPBaseClassName() ;

    /// Get the C++ base class name, possibly customized
    virtual wxString GetCustomizedCPPBaseClassName() ;

    /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() ;

    /// Get the full filename
    virtual wxString GetAbsoluteFilename(const wxString& filename) const ;

    /// Get the (full) header filename
    virtual wxString GetHeaderFilename(bool relative = false) const ;

    /// Get the (full) cpp filename
    virtual wxString GetImplementationFilename(bool relative = false) const ;

    /// Get the (full) XRC filename
    virtual wxString GetXRCFilename(bool relative = false) const ;

    /// Should this object have its own files?
    virtual bool HasOwnFiles() const;

    /// Get the (full) symbols filename
    virtual wxString GetSymbolFilename(bool relative = false) const ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxEmptyString; }

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& WXUNUSED(filenames), int WXUNUSED(imageType)) { };

    /// Returns all the header include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes) ;

    /// Returns all the cpp file includes needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Adds translatable properties to symbol table, for just this proxy.
    virtual void AddTranslatableSymbols() ;

    /// Adds translatable properties to symbol table, for whole hierarchy.
    void AddTranslatableSymbolsRecursively() ;

    /// Generate custom #defines such as SYMBOL_MYDIALOG_STYLE
    virtual wxString GenerateCustomDefines() { return wxEmptyString; }

    /// Make an English description of the control or sizer (if any).
    virtual wxString GetEnglishDescriptionElement() { return wxEmptyString; }

    /// Make an English description of sizer role.
    virtual wxString GetEnglishDescriptionSizerRole() ;

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxEmptyString; }

    /// We're not a container by default.
    virtual bool IsContainer() const { return FALSE; }

    /// Are we a dynamic class?
    virtual bool IsDynamic() const { return FALSE; }

    /// Is this a resource (non-window element)?
    virtual bool IsResource() const { return false; }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxEmptyString; }

    /// Sets the last-modified time for CPP
    void SetLastModifiedCPP(const wxDateTime& date) { m_lastModifiedCPP = date; }

    /// Sets the last-modified time for H
    void SetLastModifiedH(const wxDateTime& date) { m_lastModifiedH = date; }

    /// Whether the top-level proxy indicates that XRC should be used
    bool GetUseXRC() const ;

    /// If this proxy is being used to implement, e.g. a custom control, and
    /// has no parent, this accessor will return the actual proxy that
    /// has a parent and is diverting some functionality to 'this' proxy
    wbProxy* GetCompanionProxy() const { return m_companionProxy; }
    void SetCompanionProxy(wbProxy* proxy) { m_companionProxy = proxy; }

    /// Get companion proxy if there is one, i.e. the proxy that's
    /// involved in the hierarchy; else get 'this'
    wbProxy* GetPertinentProxy() { return m_companionProxy ? m_companionProxy : this; }
    const wbProxy* GetPertinentProxy() const { return m_companionProxy ? m_companionProxy : this; }

    /// Get the proxy that really implements the behaviour. Normally it's
    /// 'this', but if we're using a custom control, it might be the implementing
    /// proxy.
    virtual wbProxy* GetImplementingProxy() { return this; }

public:
    // Remember grid position/span in case we're moving it in and
    // out of a grid bag sizer
    wxPoint             m_gridPosition;
    wxSize              m_gridSpan;

protected:
    wxList              m_children;
    wbDialogDocument*   m_document;
    wbProxy*            m_parent;
    wxString            m_treeTitle;
    wbProperties        m_properties;
    wxString            m_identifier; // C++ variable identifier
    wbProxy*            m_companionProxy;   // In case this proxy is being used to implement
                                            // e.g. a custom control, and has no parent

    // Last modified time for C++ filename
    wxDateTime              m_lastModifiedCPP;

    // Last modified time for header filename
    wxDateTime              m_lastModifiedH;

    static bool         sm_translateStrings;
    static bool         sm_makeUnicodeStrings;
    static bool         sm_extractStrings;
    static bool         sm_useXRC;

    static wxArrayString    sm_standardIdentifierNames;
    static wxArrayInt       sm_standardIdentifierIds;

    // Table of those class names that do _not_ need
    // forward declarations.
    static wxArrayString    sm_forwardDeclarationExclusions;

    // Table of event handlers currently emitted in
    // header or implementation file, to avoid duplication.
    static wxArrayString    sm_emittedEventHandlers;
    static wxArrayString    sm_emittedEventHandlersPlatform;

    // Table of identifiers to write to sourcfile_symbols.h
    static wxArrayString    sm_extractedStringNames;
    static wxArrayString    sm_extractedStringValues;
    static int              sm_extractedStringSymbolCount;

};

/*!
 * wxWindow proxy class.
 */

/* Flags for essential window properties
 */

#define wbPROPERTY_ID_NAME                      0x0001
#define wbPROPERTY_ID_VALUE                     0x0002
#define wbPROPERTY_CLASS                        0x0004
#define wbPROPERTY_BASE_CLASS                   0x0008
#define wbPROPERTY_MEMBER                       0x0010
#define wbPROPERTY_FILENAMES                    0x0020
#define wbPROPERTY_EXTERNAL_IMPLEMENTATION      0x0040
#define wbPROPERTY_EXTERNAL_IMPLEMENTATION_TRUE 0x0080
#define wbPROPERTY_WINDOW_NAME                  0x0100

#define wbPROPERTY_ALL                          0x0FFF

class wbWindowProxy: public wbProxy
{
DECLARE_CLASS(wbWindowProxy)

public:
 
    wbWindowProxy() { m_window = NULL; }
    wbWindowProxy(const wbWindowProxy& proxy):
        wbProxy(proxy)
    { m_window = NULL; }

    ~wbWindowProxy() {};

    /// Do initialisation: calls AddProperties(). Used for brand new elements.
    virtual bool Create(wbProxy* parent);

    /// Do initialisation after first creation of element
    virtual void Initialize() ;

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE);

    /// Destroys the window
    virtual bool DestroyElement() ;

    /// Resets the pointer to the element (sizer or window)
    virtual bool ResetElement() { m_window = NULL; return TRUE; }

    /// Generate a C++ destructor for this element
    virtual wxString GenerateCPPDestructor(bool isDeclaration, int genStyle);

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) ;

    /// Generate C++ code that needs to be inserted after the child code
    virtual wxString GenerateCPPCodePost(int codeStyle);

    /// BEGIN EXPERIMENT GENERIC CONTROL CLASS DERIVATION
    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Generate custom #defines such as WINDOWNAME_STYLE
    virtual wxString GenerateCustomDefines() ;

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Helper for when there is only one constructor signature
    wxArrayString GetCPPConstructor(const wxString& ctor);    

    /// HELPERS

    /// Returns the signatures, including default values, that can be inserted into the class declaration.
    wxArrayString GetCPPConstructorDeclarationSignatures();

    /// Returns the signatures for ctors/creation functions, without default values, that can be inserted into the class implementation.
    wxArrayString GetCPPConstructorImplementationSignatures();

    /// Returns the call for the base Create function. This will be used both for the
    /// ctor to call the new class's Create function, and for the new Create
    /// function to call the base Create function. This assumes that both new class
    /// and base class have the same sigantures.
    wxArrayString GetCPPConstructorBaseConstructionCalls();

    /// Replace %POSITION%, %ID% etc.
    void DoKeywordReplacements(wxString& s);

    /// Remove default C++ arguments
    void RemoveDefaultArgs(wxString& s);

    /// END EXPERIMENT GENERIC CONTROL CLASS DERIVATION

    /// Make an English description of the control or sizer (if any).
    virtual wxString GetEnglishDescriptionElement();

    /// Generate destruction code
    virtual void GenerateDestructionDetails(wxString& str, int genStyle);

    /// Generate a member function declaration
    virtual wxString GenerateMemberFunctionDeclaration();

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Sets the associated window.
    void SetWindow(wxWindow* window) { m_window = window; }

    /// Returns the associated window.
    virtual wxWindow* GetWindow() const { return m_window; }

    /// Returns the associated client window (where controls/subwindows can be created).
    virtual wxWindow* GetClientWindow() const { return GetWindow(); }

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect() ;

    /// Get the position, from the properties.
    virtual wxPoint GetPosition(bool convertUnit = true) ;

    /// Get the size, from the properties.
    virtual wxSize GetSize(bool convertUnit = true) ;

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout();

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Are we a dynamic class?
    virtual bool IsDynamic() const { return true; }

// Helpers

    /// Adds the window to the parent sizer.
    void AddToParentSizer();

    /// Add this tool to the toolbar, if parent is a toolbar.
    virtual bool AddToToolBar(wxWindow* win, bool inEditor) ;

#if wbUSE_AUI_TOOLBAR
    /// Add this tool to the AUI toolbar, if parent is a toolbar.
    //virtual bool AddToToolBar(wxAuiToolBar* toolBar, bool inEditor) ;
#endif

    /// Push event handler.
    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

    /// Push event handler for each child.
    virtual void PushMouseHandlerChildren(bool inEditor);

    /// Pop event handler for each child.
    virtual void PopMouseHandlerChildren();

    /// Add separate files property, and implementation/header properties
    void AddSeparateFileProperties();

    /// Add visual properties (e.g. colour)
    void AddVisualProperties();

    /// Add texture properties
    void AddTextureProperties();

    /// Add essential window properties - id name, id value , class etc.
    void AddEssentialWindowProperties(const wxString& idName, long idValue, const wxString& className, const wxString& baseClassName = wxEmptyString, int flags = wbPROPERTY_ALL);

    /// Add basic properties.
    void AddBasicWindowProperties(long useStyle, long useStyleEx = 0);

    /// Add variable and variant properties.
    void AddVariableProperties();

    /// Add data exchange manager properties
    void AddDataExchangeManagerProperties();

    /// Add custom argument property
    void AddCustomArgumentsProperty();

    /// Add Event sources property
    void AddEventSourcesProperty();

#if wbUSE_AUI_SUPPORT
    /// Add AUI manager properties
    virtual void AddAuiManagerProperties();

    /// Add AUI child window properties
    virtual void AddAuiChildWindowProperties();

    /// Sets the default styles appropriately for a toolbar (or non-toolbar)
    virtual void SetAuiToolBarDefaults(bool isToolbar);

    /// Update the pane best size in case we changed the size of the window,
    /// e.g. added or removed a tool on a toolbar
    virtual void UpdateAuiBestSize();

    /// Remove AUI child window properties
    virtual void RemoveAuiChildWindowProperties();

    /// Is this window an AUI manager?
    virtual bool IsAuiManager() const;

    /// Is this window an AUI child?
    virtual bool IsAuiChild() const;

    /// Add this pane to the parent's AUI manager
    virtual bool AddAuiPane();

    /// Add this pane from the parent's AUI manager
    virtual bool RemoveAuiPane();

    /// Switch this window to or from AUI manager status
    virtual bool SwitchAuiManagerStatus(bool isAuiManager);

    /// Switch this window to or from AUI managed status
    virtual bool SwitchAuiManagedStatus(bool isAuiManager);

    /// Set all the pane properties
    virtual bool UpdateAuiPaneProperties();

    /// Set all the pane properties
    virtual bool MakeAuiPaneInfo(wxAuiPaneInfo& info);

    /// Get the parent's manager
    virtual wxAuiManager* GetParentAuiManager(bool forceCreate = false);

    /// Get this window's manager
    virtual wxAuiManager* GetAuiManager(bool forceCreate = false);

    /// Make a unique AUI name
    virtual void AllocateAuiName(wbProxy* parent);

    /// Initialise and update AUI for the associated window
    virtual void AuiInit();

    /// Uninit and remove AUI for the associated window
    virtual void AuiUninit();

    /// Generate C++ code for adding child to parent
    virtual wxString GenerateCPPCodeAddToParentAui(const wxString& identifier, bool useDummyNames);

    /// Generate C++ code for initialising manager
    virtual wxString GenerateCPPCodeInitAui();

    /// Generate C++ code for uninitialising manager
    virtual wxString GenerateCPPCodeUninitAui();

    /// Generate C++ code for updating manager after control creation
    virtual wxString GenerateCPPCodeUpdateAui();

#endif

    /// Called when an abstract class is created, to prompt for appropriate values
    virtual bool PromptForDerivedClassProperties(wxWindow* parent);

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Apply width and height properties.
    virtual wbApplyValue ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate the code to add this to the parent sizer.
    virtual wxString GenerateCPPCodeAddToParent(const wxString& identifier = wxEmptyString, bool useDummyNames = FALSE) ;

    /// Generate the code to add help text
    wxString GenerateCPPCodeHelpText(bool useDummyNames, bool useThis = FALSE);

    /// Generate the code to add the name setting
    wxString GenerateCPPCodeWindowName(const wxString& thisIdentifier);

    /// Generate the code to add a control to the toolbar
    wxString GenerateCPPCodeAddControl(bool useDummyNames = false, bool useThis = FALSE);

    /// Generate an event table entry for this element
    // virtual wxString GenerateEventTableEntry() ;

    /// Generate an event table entry for this element
//    virtual wxString GenerateEventHandler(bool isUpdateEvent, bool onlyIfDoesNotExist, wbSourceFile* sourceFile);

    /// Generate an event handler declarations for this element
    // virtual wxString GenerateEventHandlerDeclaration(bool isUpdateEvent);

    /// Generate the code to create a new window of given class.
    /// This will do 1-step or 2-step construction.
    wxString GenerateCPPNewWindow(const wxString& variableName, const wxString& className, const wxString& parameters, wxArrayString* propertiesUsed = NULL, bool allowTwoStep = TRUE);

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return FALSE; }

    // Get a suitable id for editor or preview
    virtual int GetSuitableId(bool inEditor);

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Enumerate basic event handlers such as for painting, mouse and keyboard
    void EnumerateBasicEventHandlers(wbEventHandlerInfos* infos);

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes);

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes);

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

    /// Enumerate all functions known to this class
    virtual void EnumerateFunctions(wbFunctionInfos* infos);

protected:
    wxWindow*           m_window;
};

/*!
 * wxDialog proxy class (in-editor).
 */

class wbDialogProxy: public wbWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbDialogProxy)

public:
 
    wbDialogProxy() { SetTreeTitle(wxT("wxDialog")); };
    wbDialogProxy(const wbDialogProxy& proxy): wbWindowProxy(proxy)
    {
    }
    ~wbDialogProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbDialogProxy(*this); }

    /// Get the tree title
    virtual wxString GetTreeTitle() const { return wbProxy::GetTreeTitle(); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() ;

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Generate custom #defines such as WINDOWNAME_STYLE
    virtual wxString GenerateCustomDefines() ;

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Apply dialog units change.
    void ApplyDialogUnits(bool useDialogUnits, wxWindow* window, wbProxy* proxy = NULL) ;

    /// Preview this top-level proxy.
    virtual bool Preview(wxWindow* parent, bool prototypeMode = false);

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialog"); }

    /// Are we a dynamic class?
    virtual bool IsDynamic() const { return true; }

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout();

    /// Override to do something other than recursively layout
    virtual void Layout() ;

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Check whether there's a single panel + AUI management, which will cause resizing problems
    /// due to wxTopLevelFrameBase::DoLayout.
    bool DoesDefaultSizingInterfereWithAui();

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

protected:
};

/*!
 * wxDialog proxy class (standalone dialog).
 */

class wbStandaloneDialogProxy: public wbDialogProxy
{
DECLARE_DYNAMIC_CLASS(wbStandaloneDialogProxy)

public:
 
    wbStandaloneDialogProxy() { SetTreeTitle(wxT("wxDialog")); };
    wbStandaloneDialogProxy(const wbStandaloneDialogProxy& proxy): wbDialogProxy(proxy)
    {
    }
    ~wbStandaloneDialogProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStandaloneDialogProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

protected:
};

/*!
 * wxPanel proxy class: a subpanel that can itself
 * contain controls and even other panels.
 */

class wbPanelProxy: public wbWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbPanelProxy)

public:
 
    wbPanelProxy() { SetTreeTitle(wxT("wxPanel")); };
    wbPanelProxy(const wbPanelProxy& proxy): wbWindowProxy(proxy)
    {
    }
    ~wbPanelProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbPanelProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Generate custom #defines such as WINDOWNAME_STYLE
    virtual wxString GenerateCustomDefines() ;

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType);

    /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxPanel"); }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("panel"); }

    /// Are we a dynamic class?
    virtual bool IsDynamic() const { return true; }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = %ID%, const wxPoint& pos = %POSITION%, const wxSize& size = %SIZE%, long style = %STYLE%):\
%BASECLASS%(parent, id, pos, size, style)"));
    }

protected:
};

/*!
 * wxControl proxy class.
 */

#if wbUSE_AUI_TOOLBAR
class wxAuiToolBar;
#endif

class wbControlProxy: public wbWindowProxy
{
DECLARE_CLASS(wbControlProxy)

public:
 
    wbControlProxy() {};
    wbControlProxy(const wbControlProxy& proxy): wbWindowProxy(proxy)
    {
    }
    ~wbControlProxy() {};

    /// Returns the event type for this element e.g. wxCommandEvent.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventType() { return wxT("wxCommandEvent"); }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

protected:
};

/*!
 * wxScrolledWindow proxy class.
 */

class wbScrolledWindowProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbScrolledWindowProxy)

public: 
    wbScrolledWindowProxy() { SetTreeTitle(wxT("wxScrolledWindow")); }
    wbScrolledWindowProxy(const wbScrolledWindowProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbScrolledWindowProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbScrolledWindowProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SCROLLWIN"); }
    virtual wxString GetEventType() { return wxT("wxScrollWinEvent"); }

     /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxScrolledWindow"); }

    /// Get the C++ base class name
//    virtual wxString GetCPPBaseClassName() { return wxT("wxScrolledWindow"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("scrolledwindow"); }

    /// We're a container.
    virtual bool IsContainer() const { return true; }

protected:
};

/*!
 * wxSplitterWindow proxy class.
 */

class wbSplitterWindowProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbSplitterWindowProxy)

public: 
    wbSplitterWindowProxy() { SetTreeTitle(wxT("wxSplitterWindow")); }
    wbSplitterWindowProxy(const wbSplitterWindowProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbSplitterWindowProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout();

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSplitterWindowProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SPLITTER_SASH_POS_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxSplitterEvent"); }

     /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxSplitterWindow"); }

    /// Get the C++ base class name
//    virtual wxString GetCPPBaseClassName() { return wxT("wxSplitterWindow"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Reinitialise the splitter children
    void Reinitialise(bool inEditor);

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* proxy);

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/splitter.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/splitter.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("splitter"); }

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Containers"); }

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

protected:
};

/*!
 * wxSashWindow proxy class.
 */

class wbSashWindowProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbSashWindowProxy)

public: 
    wbSashWindowProxy() { SetTreeTitle(wxT("wxSashWindow")); }
    wbSashWindowProxy(const wbSashWindowProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbSashWindowProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSashWindowProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SASH_DRAGGED"); }
    virtual wxString GetEventType() { return wxT("wxSashEvent"); }

     /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxSashWindow"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Reinitialise the splitter children
    void Reinitialise(bool inEditor);

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* proxy);

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/sashwin.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/sashwin.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("splitter"); }

protected:
};

/*!
 * wxSashLayoutWindow proxy class.
 */

class wbSashLayoutWindowProxy: public wbSashWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbSashLayoutWindowProxy)

public: 
    wbSashLayoutWindowProxy() { SetTreeTitle(wxT("wxSashLayoutWindow")); }
    wbSashLayoutWindowProxy(const wbSashLayoutWindowProxy& proxy): wbSashWindowProxy(proxy)
    {
    }
    ~wbSashLayoutWindowProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSashLayoutWindowProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SASH_DRAGGED"); }
    virtual wxString GetEventType() { return wxT("wxSashEvent"); }

     /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxSashLayoutWindow"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/laywin.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/laywin.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("splitter"); }

    /// Get actual alignment value for string
    int GetAlignment(const wxString& strAlignment);

    /// Get actual orientation value for string
    int GetOrientation(const wxString& strOrientation);

protected:
};


/*!
 * wxGrid proxy class.
 */

class wbGridProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbGridProxy)

public: 
    wbGridProxy() { SetTreeTitle(wxT("wxGrid")); }
    wbGridProxy(const wbGridProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbGridProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Push event handler.
    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbGridProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate a constructor for this element.
    /// If using an earlier version of wxWidgets, cannot call Create(...).
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle);

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT(""); }
    virtual wxString GetEventType() { return wxT(""); }

     /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxGrid"); }

    /// Get the C++ base class name
//    virtual wxString GetCPPBaseClassName() { return wxT("wxGrid"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/grid.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/grid.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("grid"); }

protected:
};

/*!
 * wxHtmlWindow proxy class.
 */

class wbHtmlWindowProxy: public wbWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbHtmlWindowProxy)

public: 
    wbHtmlWindowProxy() { SetTreeTitle(wxT("wxHtmlWindow")); }
    wbHtmlWindowProxy(const wbHtmlWindowProxy& proxy): wbWindowProxy(proxy)
    {
    }
    ~wbHtmlWindowProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Push event handler.
    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbHtmlWindowProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT(""); }
    virtual wxString GetEventType() { return wxT(""); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxHtmlWindow"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/html/htmlwin.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/html/htmlwin.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Get the actual URL
    wxString GetURL(const wxString& url = wxEmptyString);

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("htmlwindow"); }

protected:
};


#if wbUSE_WIZARD

/*!
 * wxWizard proxy class.
 */

class wbWizardProxy: public wbDialogProxy
{
DECLARE_DYNAMIC_CLASS(wbWizardProxy)

public: 
    wbWizardProxy() { SetTreeTitle(wxT("wxWizard")); }
    wbWizardProxy(const wbWizardProxy& proxy): wbDialogProxy(proxy)
    {
    }
    ~wbWizardProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout();

    /// The overall layout: override to stop pages being
    /// shrunk to fit; but they should still be laid out internally
    virtual void Layout();

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbWizardProxy(*this); }

     /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

   /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate C++ code for CreateControls() for this element.
    virtual wxString GenerateCPPCreateControls(int codeStyle);

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Generate a member function for this element
    virtual wxString GenerateMemberFunction(bool onlyIfDoesNotExist, wbSourceFile* sourceFile) ;

    /// Generate a member function declaration
    virtual wxString GenerateMemberFunctionDeclaration() ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT(""); }
    virtual wxString GetEventType() { return wxT("wxWizardEvent"); }

    /// Get the C++ base class name
//    virtual wxString GetCPPBaseClassName() { return wxT("wxWizard"); }

    /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxWizard"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Generate custom #defines such as SYMBOL_MYDIALOG_STYLE
    virtual wxString GenerateCustomDefines() ;

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Allows a proxy class to take action after
    /// a child has been shown in the editor
    virtual void OnShowChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* proxy);

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Preview this top-level proxy.
    virtual bool Preview(wxWindow* parent, bool prototypeMode = false);

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/wizard.h")) == wxNOT_FOUND)
            includes.Add(wxT("wx/wizard.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("wizarddialog"); }

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Containers"); }

protected:
};

/*!
 * wxWizard proxy class (standalone dialog).
 */

class wbStandaloneWizardProxy: public wbWizardProxy
{
DECLARE_DYNAMIC_CLASS(wbStandaloneWizardProxy)

public:
 
    wbStandaloneWizardProxy() { SetTreeTitle(wxT("wxWizard")); };
    wbStandaloneWizardProxy(const wbStandaloneWizardProxy& proxy): wbWizardProxy(proxy)
    {
    }
    ~wbStandaloneWizardProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStandaloneWizardProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

protected:
};


/*!
 * wxWizardPage proxy class.
 */

class wbWizardPageProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbWizardPageProxy)

public: 
    wbWizardPageProxy() { SetTreeTitle(wxT("wxWizardPage")); }
    wbWizardPageProxy(const wbWizardPageProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbWizardPageProxy() {};

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbWizardPageProxy(*this); }

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate a C++ CreateControls code
    virtual wxString GenerateCPPCreateControls(int codeStyle);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate an event handler declarations for this element
    virtual wxString GenerateEventHandlerDeclaration(bool isUpdateEvent, wbProxy* targetProxy);

    /// Generate a member function for this element
    virtual wxString GenerateMemberFunction(bool onlyIfDoesNotExist, wbSourceFile* sourceFile) ;

    /// Generate a member function declaration
    virtual wxString GenerateMemberFunctionDeclaration() ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Generate custom #defines such as SYMBOL_MYDIALOG_STYLE
    virtual wxString GenerateCustomDefines() { return wxEmptyString; }

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_WIZARD_PAGE_CHANGING"); }
    virtual wxString GetEventType() { return wxT("wxWizardEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() ;

    /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wbProxy::GetWindowKind(); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* proxy);

    /// Adds the window to the parent sizer.
    void AddToParentSizer();

    /// Called from wbWizard implementation to
    /// select element from Next/Previous.
    void Select();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/wizard.h")) == wxNOT_FOUND)
            includes.Add(wxT("wx/wizard.h")); };

    /// Are we a dynamic class?
    virtual bool IsDynamic() const { return TRUE; }

protected:
};

#endif

#if wbUSE_PROPERTYSHEETDIALOG
/*!
 * wbPropertySheetDialogProxy class (in-editor).
 */

class wbPropertySheetDialogProxy: public wbDialogProxy
{
DECLARE_DYNAMIC_CLASS(wbPropertySheetDialogProxy)

public:
 
    wbPropertySheetDialogProxy() { SetTreeTitle(wxT("wxPropertySheetDialog")); m_imageList = NULL; };
    wbPropertySheetDialogProxy(const wbPropertySheetDialogProxy& proxy): wbDialogProxy(proxy)
    {
        m_imageList = NULL;
    }
    ~wbPropertySheetDialogProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();
    virtual bool DestroyElements();

    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Returns the associated client window (where controls/subwindows can be created).
    virtual wxWindow* GetClientWindow() const ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbPropertySheetDialogProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Generate CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() ;

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Preview this top-level proxy.
    virtual bool Preview(wxWindow* parent, bool prototypeMode = false);

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialog"); }

    /// Are we a dynamic class?
    virtual bool IsDynamic() const { return true; }

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout();

    /// Override to do something other than recursively layout
    virtual void Layout() ;

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// a child has been shown in the editor
    virtual void OnShowChild(wbProxy* proxy);

    /// Allows special processing for removing the child's window from this parent window.
    /// The preference is for the child window not to be deleted, but if it must
    /// be deleted, the function will return true. Should return false if the window
    /// was not deleted.
    virtual bool OnRemoveChildWindowFromParent(wbProxy* childProxy);

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes);

    /// Returns all the cpp file includes needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes) ;

    /// Reinitialise the children
    void Reinitialise(bool inEditor, bool createWindows = true);

    /// Removes the Tab label property from a child if
    /// necessary.
    void RemoveTabLabelProperty(wbProxy* child);

    /// Adds the Tab label property to a child if
    /// necessary.
    void AddTabLabelProperty(wbProxy* child);

    /// Gets all the icon filenames for this notebook
    int FindAllPageIcons(wxArrayString& icons);

    /// Generates the image list, return true if one was 'created'
    bool GenerateImageList(wxString& str, const wxString& parentVariable);

    /// Creates the image list, return true if one was created
    bool CreateImageList();

    /// Sets the page icons
    bool SetPageIcons();

    /// Get the book control
    wxBookCtrlBase* GetBookCtrl();

    /// Find the icon size
    wxSize FindPageIconSize(const wxArrayString& icons);

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType);

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Containers"); }

protected:
    wxImageList*     m_imageList;
};

/*!
 * wxPropertySheetDialog proxy class (standalone dialog).
 */

class wbStandalonePropertySheetDialogProxy: public wbPropertySheetDialogProxy
{
DECLARE_DYNAMIC_CLASS(wbStandalonePropertySheetDialogProxy)

public:
 
    wbStandalonePropertySheetDialogProxy() { SetTreeTitle(wxT("wxPropertySheetDialog")); };
    wbStandalonePropertySheetDialogProxy(const wbStandalonePropertySheetDialogProxy& proxy): wbPropertySheetDialogProxy(proxy)
    {
    }
    ~wbStandalonePropertySheetDialogProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStandalonePropertySheetDialogProxy(*this); }

protected:
};

#endif

/*!
 * wxSizer proxy class.
 */

class wbSizerProxy: public wbProxy
{
DECLARE_CLASS(wbSizerProxy)

public:
 
    wbSizerProxy();
    wbSizerProxy(const wbSizerProxy& proxy): wbProxy(proxy)
    {
        m_sizer = NULL;
    }
    ~wbSizerProxy() {};

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE);

    /// Destroys the sizer.
    virtual bool DestroyElement() ;

    /// Resets the pointer to the element (sizer or window)
    virtual bool ResetElement() { m_sizer = NULL; return TRUE; }

    /// Sets the associated sizer.
    void SetSizer(wxSizer* sizer) { m_sizer = sizer; }

    /// Returns the associated window.
    wxSizer* GetSizer() const { return m_sizer; }

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect() ;

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Draw this element if there is no other visual representation.
    virtual bool Draw(wxDC& dc, wxWindow* win);

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

// Helpers

    /// Finds the index into the actual sizer
    virtual int FindSizerIndex();

    /// Adds the sizer to the parent sizer.
    void AddToParentSizer();

    /// Generate the code to add this to the parent sizer.
    virtual wxString GenerateCPPCodeAddToParent(const wxString& identifier = wxEmptyString, bool useDummyNames = FALSE);

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("sizer"); }

protected:
    wxSizer*            m_sizer;
};

/*!
 * wxBoxSizer proxy class.
 */

class wbBoxSizerProxy: public wbSizerProxy
{
DECLARE_DYNAMIC_CLASS(wbBoxSizerProxy)

public:
 
    wbBoxSizerProxy() {}
    wbBoxSizerProxy(const wbBoxSizerProxy& proxy): wbSizerProxy(proxy)
    {
    }
    ~wbBoxSizerProxy() {};

    /// Creates the sizer.
    virtual bool CreateElement(bool inEditor) ;

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Allows children to be aligned in the given
    /// direction
    virtual bool AllowChildOrientation(int orient) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbBoxSizerProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxBoxSizer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

protected:
};

/*!
 * wxStaticBoxSizer proxy class.
 */

class wbStaticBoxSizerProxy: public wbBoxSizerProxy
{
DECLARE_DYNAMIC_CLASS(wbStaticBoxSizerProxy)

public: 
    wbStaticBoxSizerProxy() { m_staticBox = NULL; }
    wbStaticBoxSizerProxy(const wbStaticBoxSizerProxy& proxy): wbBoxSizerProxy(proxy)
    {
        m_staticBox = NULL;
    }
    ~wbStaticBoxSizerProxy() {};

    /// Returns the associated window
    virtual wxWindow* GetWindow() const { return m_staticBox; }

    /// Creates the window.
    bool CreateElement(bool inEditor) ;

    /// Does the deletion for this object.
    void DoDestroy(bool deleteWindows = TRUE);

    /// Destroys the sizer.
    bool DestroyElement() ;

    /// Resets the pointer to the element.
    bool ResetElement() { m_sizer = NULL; m_staticBox = NULL; return TRUE; }

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStaticBoxSizerProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxStaticBoxSizer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Label"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Gets the C++ variable identifier, or member variable name if there one
    virtual wxString GetIdentifierOrMember() const;

    /// Gets the C++ variable identifier, or member variable name if there one.
    /// But if independent, don't use member because the member variable
    /// is in the parent's class.
    virtual wxString GetIdentifierOrMemberCheckIndependence() const;

protected:
    wxStaticBox*    m_staticBox;
};

/*!
 * wxGridSizer proxy class.
 */

class wbGridSizerProxy: public wbSizerProxy
{
DECLARE_DYNAMIC_CLASS(wbGridSizerProxy)

public: 
    wbGridSizerProxy() { }
    wbGridSizerProxy(const wbGridSizerProxy& proxy): wbSizerProxy(proxy)
    {
    }
    ~wbGridSizerProxy() {};

    /// Creates the element.
    virtual bool CreateElement(bool inEditor) ;

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const;

    /// Allows children to be aligned in the given
    /// direction
    virtual bool AllowChildOrientation(int WXUNUSED(orient)) { return TRUE; }

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbGridSizerProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxGridSizer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

protected:
};

/*!
 * wxFlexGridSizer proxy class.
 */

class wbFlexGridSizerProxy: public wbGridSizerProxy
{
DECLARE_DYNAMIC_CLASS(wbFlexGridSizerProxy)

public: 
    wbFlexGridSizerProxy() { }
    wbFlexGridSizerProxy(const wbFlexGridSizerProxy& proxy): wbGridSizerProxy(proxy)
    {
    }
    ~wbFlexGridSizerProxy() {};

    /// Creates the element.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbFlexGridSizerProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Parse the comma-delimited string of growable rows or columns
    /// and add to the sizer.
    void ApplyRowsOrCols(const wxString& growableSpec, bool growRows);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxFlexGridSizer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Generate C++ code that needs to be inserted after the child code
    virtual wxString GenerateCPPCodePost(int codeStyle);

protected:
};

#if wbUSE_GRID_BAG_SIZER
/*!
 * wxGridBagSizer proxy class.
 */

class wbGridBagSizerProxy: public wbFlexGridSizerProxy
{
DECLARE_DYNAMIC_CLASS(wbGridBagSizerProxy)

public: 
    wbGridBagSizerProxy() { }
    wbGridBagSizerProxy(const wbGridBagSizerProxy& proxy): wbFlexGridSizerProxy(proxy)
    {
    }
    ~wbGridBagSizerProxy() {};

    /// Creates the element.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbGridBagSizerProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes);

    /// Parse the comma-delimited string of growable rows or columns
    /// and add to the sizer.
//    void ApplyRowsOrCols(const wxString& growableSpec, bool growRows);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxGridBagSizer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy) ;

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags) ;

    /// Get the max number of rows and cols, based on
    /// the elements in the sizer.
    wxSize GetRowColCount();

    /// Draw this element if there is no other visual representation.
    virtual bool Draw(wxDC& dc, wxWindow* win);

    /// Draw the rows and columns dividers on the given DC.
    /// TODO: maybe have a virtual function in wbProxy to
    /// allow a proxy to draw its own background stuff.
    bool DrawCells(wxDC& dc, wxWindow* win);

    /// Draw the given cell
    bool DrawCell(wxDC& dc, wxGBPosition& pos, wxWindow* win);

    /// Find the cell position for the given x, y
    wxGBPosition GetCellForPosition(const wxPoint& pos, wxWindow* win);

    /// Find the rectangle for the given cell
    wxRect GetCellRect(const wxGBPosition& pos, wxWindow* win);

    /// Is this a valid cell in the grid?
    bool IsValidCell(const wxGBPosition& pos) const;

    /// Set/get the current 'cursor' position
    void SetCurrentPosition(const wxGBPosition& pos, wxWindow* win = NULL, bool redraw = false);
    wxGBPosition GetCurrentPosition() const { return m_currentCellPos; }

    /// Return the item at this position, if any
    wbProxy* GetItemForCell(const wxGBPosition& pos);

    /// Return the sizer item at this position, if any
    wxGBSizerItem* GetSizerItem(const wxGBPosition& pos);

    /// Insert an item (missing from wxGridBagSizer)
    bool InsertItem(int pos, wxGridBagSizer* sizer, wxGBSizerItem *item);

    /// Insert/delete a column or row
    bool InsertDeleteRowColumn(const wxGBPosition& pos, bool row, bool doDelete);

    /// Allocate all children with reasonable default positions so doesn't give an error,
    /// for example if replace their parent with this grid bag sizer.
    void AllocateChildPositions();

protected:
    wxGBPosition    m_currentCellPos;
};
#endif

#if wbUSE_STDDIALOGBUTTONSIZER

class wbButtonProxy;

/*!
 * wxStdDialogButtonSizer proxy class.
 */

class wbStdDialogButtonSizerProxy: public wbBoxSizerProxy
{
DECLARE_DYNAMIC_CLASS(wbStdDialogButtonSizerProxy)

public:
 
    wbStdDialogButtonSizerProxy() {}
    wbStdDialogButtonSizerProxy(const wbStdDialogButtonSizerProxy& proxy): wbBoxSizerProxy(proxy)
    {
    }
    ~wbStdDialogButtonSizerProxy() {};

    /// Creates the sizer.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the sizer and its button children
    virtual bool DestroyElement() ;

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Allows children to be aligned in the given
    /// direction
    virtual bool AllowChildOrientation(int orient) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStdDialogButtonSizerProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxStdDialogButtonSizer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    // Helper: find button with given id name
    wbButtonProxy* FindButton(const wxString& idName);

    // Helper: delete button with given id name
    bool DeleteButton(const wxString& idName);

    // Helper: create button with given id name, if necessary
    wbButtonProxy* CreateButton(const wxString& idName, wxWindowID id, bool createButton = false);

protected:
    /// Record the buttons created so we can destroy them when deleting
    /// the sizer.
    // wxList  m_sizerButtons;
};
#endif

/*!
 * Spacer proxy class.
 */

class wbSpacerProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbSpacerProxy)

public: 
    wbSpacerProxy() { m_created = FALSE; }
    wbSpacerProxy(const wbSpacerProxy& proxy): wbControlProxy(proxy)
    {
        m_created = FALSE;
    }
    ~wbSpacerProxy() {};

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const { return wxT("Spacer"); }

    /// Creates the element.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the element.
    virtual bool DestroyElement() ;

    /// Resets the pointer to the element (sizer, window or spacer)
    virtual bool ResetElement() { m_created = FALSE; return TRUE; }

    /// Draw this element if there is no other visual representation.
    virtual bool Draw(wxDC& dc, wxWindow* win);

    /// Apply width and height properties.
    virtual wbApplyValue ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Finds the index into the actual sizer
    virtual int FindSizerIndex();

    /// Find the sizer item for this element.
    virtual wxSizerItem* FindSizerItem();

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Adds the sizer to the parent sizer.
    virtual void AddToParentSizer();

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect();

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSpacerProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate the code to add this to the parent sizer.
    virtual wxString GenerateCPPCodeAddToParent(const wxString& identifier = wxEmptyString, bool useDummyNames = FALSE) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("Spacer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns the event type for this element e.g. wxCommandEvent.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventType() { return wxEmptyString; }

    /// Generate an event table entry for this element
    virtual wxString GenerateEventTableEntry(wbProxy* WXUNUSED(targetProxy), bool WXUNUSED(force = false)) { return wxEmptyString; }

    /// Generate an event table entry for this element
    virtual wxString GenerateEventHandler(int codeStyle, bool WXUNUSED(isUpdateEvent), bool WXUNUSED(onlyIfDoesNotExist), wbSourceFile* WXUNUSED(sourceFile), wbProxy* WXUNUSED(targetProxy) = NULL)
    { return wxEmptyString; }

    /// Generate an event handler declarations for this element
    virtual wxString GenerateEventHandlerDeclaration(bool WXUNUSED(isUpdateEvent), wbProxy* WXUNUSED(targetProxy)) { return wxEmptyString; }

    // Whether we've been created or not
    bool Ok() const { return m_created; }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("spacer"); }

protected:
    // Whether we've been created or not
    bool m_created;
};

// Drag modes
#define wxDRAG_MODE_NONE            0
#define wxDRAG_MODE_START_LEFT      1
#define wxDRAG_MODE_CONTINUE_LEFT   2
#define wxDRAG_MODE_START_RIGHT     3
#define wxDRAG_MODE_CONTINUE_RIGHT  4

// Menu commands to add to context menu
#define wbCONTEXT_MENU_GRIDBAGSIZER     1
#define wbCONTEXT_MENU_EMPTY_CELL       2

/*!
 * Returns hit-test information
 */

// no element detected under mouse (but can be combined with wbHITTEST_GRIDBAGCELL)
#define wbHITTEST_NONE                          0x0001

// proxyUnderMouse is m_windowProxy and parentWindowProxy is its parent (if any)
#define wbHITTEST_WINDOW                        0x0002

// proxyUnderMouse is a sizer proxy and parentWindowProxy is m_windowProxy
#define wbHITTEST_SIZER                         0x0004

// proxyUnderMouse is a spacer proxy and parentWindowProxy is m_windowProxy
#define wbHITTEST_SPACER                        0x0008

// can be combined with others: present if we're in a cell
#define wbHITTEST_GRIDBAGCELL                   0x0010

// The window or sizer under the pointer is a direct child of a grid bag sizer
#define wbHITTEST_CHILD_OF_GRIDBAGSIZER         0x0020

// The window or sizer under the pointer is a descendant of a grid bag sizer (not a direct child)
#define wbHITTEST_DESCENDANT_OF_GRIDBAGSIZER    0x0040

class wbHitTestInfo
{
public:
    wbHitTestInfo()
    {
        m_proxyUnderMouse = NULL;
        m_parentWindowProxy = NULL;
        m_gbSizer = NULL;
        m_flags = 0;
    }

    wxGBPosition            m_pos;
    wbProxy*                m_proxyUnderMouse;
    wbWindowProxy*          m_parentWindowProxy;
    wbGridBagSizerProxy*    m_gbSizer;
    int                     m_flags;
};

/*!
 * Intercepts mouse clicks on controls being edited.
 */

class wbProxyEvtHandler: public wxEvtHandler
{
DECLARE_CLASS(wbProxyEvtHandler)

public:
    wbProxyEvtHandler(wbWindowProxy* windowProxy)
    {
        m_sizerProxy = NULL;
        m_windowProxy = windowProxy;
    }

    wbProxyEvtHandler(wbSizerProxy* sizerProxy)
    {
        m_sizerProxy = sizerProxy;
        m_windowProxy = NULL;
    }

    // Draw bounding box with wxINVERT
    void DrawBoundingBox(const wxPoint& pt);

    // Get the window or sizer proxy
    wbProxy* GetProxy() { return m_windowProxy ? (wbProxy*) m_windowProxy : (wbProxy*) m_sizerProxy; }

#if wbUSE_GRID_BAG_SIZER
    // Find the associated grid bag sizer proxy, if any.
    // This function gets the grid bag sizer proxy associated
    // with a control within the sizer.
    wbGridBagSizerProxy* GetGridBagSizerProxy();

    // This function gets the grid bag sizer proxy associated
    // with the panel, at the given position.
    wbGridBagSizerProxy* GetGridBagSizerProxyForPanel(const wxPoint& position);

    // Move the cursor appropriately
    void MoveCursor(long keyCode, wbGridBagSizerProxy* gbProxy, wxWindow* win);
#endif

    // Returns a status code and further information in info
    int HitTest(const wxPoint& pos, wbHitTestInfo* info);

    // Get the nearest parent panel
    wbWindowProxy* GetAncestorContainerPanel(wbProxy* proxy = NULL);

    // Is this item in a grid bag sizer?
    bool IsInGridBagSizer(wbProxy* proxy);

    wxMenu* CreateContextMenu(int flags);
    bool HasElementAtMenuPosition();
    bool AddDeleteRowCol(int incRow, int incCol, bool cellOnly);

    static void SetMenuTarget(wbProxy* proxy) { sm_menuTarget = proxy; }
    static wbProxy* GetMenuTarget() { return sm_menuTarget; }

    void OnMouseEvent(wxMouseEvent& event);
    void OnCharEvent(wxKeyEvent& event);

    void OnContextCopy(wxCommandEvent& event);
    void OnContextCut(wxCommandEvent& event);
    void OnContextPaste(wxCommandEvent& event);
    void OnContextDelete(wxCommandEvent& event);
    void OnContextMove(wxCommandEvent& event);
    void OnContextSpanXInc(wxCommandEvent& event);
    void OnContextSpanXDec(wxCommandEvent& event);
    void OnContextSpanYInc(wxCommandEvent& event);
    void OnContextSpanYDec(wxCommandEvent& event);
    void OnContextInsertColumn(wxCommandEvent& event);
    void OnContextInsertRow(wxCommandEvent& event);
    void OnContextDeleteColumn(wxCommandEvent& event);
    void OnContextDeleteRow(wxCommandEvent& event);
    void OnContextInsertElement(wxCommandEvent& event);

    void OnUpdateContextCopy(wxUpdateUIEvent& event);
    void OnUpdateContextCut(wxUpdateUIEvent& event);
    void OnUpdateContextPaste(wxUpdateUIEvent& event);
    void OnUpdateContextDelete(wxUpdateUIEvent& event);
    void OnUpdateContextMove(wxUpdateUIEvent& event);
    void OnUpdateContextSpanXInc(wxUpdateUIEvent& event);
    void OnUpdateContextSpanXDec(wxUpdateUIEvent& event);
    void OnUpdateContextSpanYInc(wxUpdateUIEvent& event);
    void OnUpdateContextSpanYDec(wxUpdateUIEvent& event);
    void OnUpdateContextInsertColumn(wxUpdateUIEvent& event);
    void OnUpdateContextInsertRow(wxUpdateUIEvent& event);
    void OnUpdateContextDeleteColumn(wxUpdateUIEvent& event);
    void OnUpdateContextDeleteRow(wxUpdateUIEvent& event);
    void OnUpdateContextInsertElement(wxUpdateUIEvent& event);

    void OnContextInsertInColumn(wxCommandEvent& event);
    void OnContextInsertInRow(wxCommandEvent& event);
    void OnContextDeleteInColumn(wxCommandEvent& event);
    void OnContextDeleteInRow(wxCommandEvent& event);
    void OnUpdateContextInsertInColumn(wxUpdateUIEvent& event);
    void OnUpdateContextInsertInRow(wxUpdateUIEvent& event);
    void OnUpdateContextDeleteInColumn(wxUpdateUIEvent& event);
    void OnUpdateContextDeleteInRow(wxUpdateUIEvent& event);
DECLARE_EVENT_TABLE()

protected:
    wbWindowProxy*          m_windowProxy;
    wbSizerProxy*           m_sizerProxy; // currently, only for wxStaticBoxSizer

    // Used while dragging/clicking
#if wbUSE_GRID_BAG_SIZER
    static wbGridBagSizerProxy*  sm_currentGridBagSizer;
#endif
    static wbSizerProxy*    sm_sizerUnderMenu;
    static int              sm_dragMode;
    static wxPoint          sm_dragOffset;
    static wxPoint          sm_dragStart;
    static wxPoint          sm_dragLast;
    static wxMenu*          sm_menu;
    static wbProxy*         sm_menuTarget;
    static wbWindowProxy*   sm_draggedWindow;
};

/*!
 * Intercepts events for live prototype and executes actions
 * if any.
 */

class wbPrototypeEvtHandler: public wxEvtHandler
{
DECLARE_CLASS(wbPrototypeEvtHandler)

public:
    wbPrototypeEvtHandler(wbProxy* proxy) { m_proxy = proxy; }

    virtual bool ProcessEvent(wxEvent& event);

    /// Does the proxy contain this event?
    bool HasEvent(wbProxy* proxy, int eventId, wxString& functionName, wxString& actionName, wxString& actionParameter, wxString& className);

    /// Process this event's action
    bool ProcessAction(wbProxy* proxy, const wxString& actionName, const wxString& actionArgs);

//DECLARE_EVENT_TABLE()

protected:
    wbProxy* m_proxy;
};

/*!
 * Stores information about an event type
 */

// The id to be passed to the event table macro
// should be the id of the window's parent. So may
// need to set id to -1 to get it to trigger when placed
// in the child's event table.
#define wbEVENT_STYLE_USE_PARENT_ID     0x0001

// This is not a propagating, command event
#define wbEVENT_STYLE_NOT_COMMAND       0x0002

// This cannot be used in an event table (use Connect only)
#define wbEVENT_STYLE_CONNECT_ONLY      0x0004

class wbEventHandlerInfo: public wxObject
{
public:
    wbEventHandlerInfo(int eventType,
        const wxString& eventName,
        const wxString& eventTableEntry,
        const wxString& eventClass,
        const wxString& defaultFunctionBody,
        const wxString& functionNameTemplate, // E.g. OnUpdate%IDNAME%
        const wxString& eventDoc,
        long style = 0,
        const wxString& multipleEvents = wxEmptyString);

    const int GetEventType() const { return m_eventType; }
    const wxString& GetEventName() const { return m_eventName; }
    const wxString& GetEventTableEntry() const { return m_eventTableEntry; }
    const wxString& GetEventClass() const { return m_eventClass; }
    const wxString& GetDefaultFunctionBody() const { return m_defaultFunctionBody; }
    const wxString& GetFunctionNameTemplate() const { return m_functionNameTemplate; }
    const wxString& GetDoc() const { return m_doc; }
    const wxString& GetMultipleEvents() const { return m_multipleEvents; }
    long GetStyle() const { return m_style; }

public:
    int         m_eventType;
    wxString    m_eventName;
    wxString    m_eventTableEntry;
    wxString    m_eventClass; // Type of the event passed to handler
    wxString    m_defaultFunctionBody;
    wxString    m_functionNameTemplate;
    wxString    m_doc;
    wxString    m_multipleEvents; // In case this is shorthand for several events
    long        m_style;
};

/*!
 * Stores all event handler info objects for a given class of
 * window
 */

class wbEventHandlerInfos: public wxObject
{
public:
    wbEventHandlerInfos()
    {
        m_classInfo = NULL;
        m_dirty = false;
    }
    ~wbEventHandlerInfos();

    void AddInfo(int eventType,
        const wxString& eventName,
        const wxString& eventTableEntry,
        const wxString& eventClass,
        const wxString& defaultFunctionBody,
        const wxString& functionNameTemplate, // E.g. OnUpdate%IDNAME%
        const wxString& eventDoc,
        long style = 0,
        const wxString& multipleEvents = wxEmptyString);

    void AddInfo(wbEventHandlerInfo* info) { m_infos.Append(info); }

    // Finds by event name, e.g. "wxEVT_..."
    wbEventHandlerInfo* FindInfo(const wxString& eventName);

    // Finds by event id, e.g. wxEVT_...
    wbEventHandlerInfo* FindInfo(int eventType);

    // Finds by event table name, e.g. EVT_...
    wbEventHandlerInfo* FindInfoByEventTableMacro(const wxString& eventTableMacro);

    static wbEventHandlerInfos* FindOrCreateInfos(wbProxy* proxyWindow);
    static void ClearCache();

    // Remove all event handlers
    void ClearEventHandlers();

    // Marks custom controls of this type 'dirty' (event handlers need to be
    // refreshed)
    static void MarkDirty(const wxString& customCtrlClass);

    size_t GetCount() const { return m_infos.GetCount(); }
    wxList& GetInfos() { return m_infos; }

public:
    wxList m_infos;

    // Set when added to cache
    wxClassInfo*    m_classInfo;

    // Custom control class, if any
    wxString        m_customControlClass;

    // If true, needs event handlers refreshing
    bool            m_dirty;

    static wxList   sm_cache;
};

/*!
 * Stores information about a function
 */

class wbFunctionInfo: public wxObject
{
public:
    wbFunctionInfo() {}
    wbFunctionInfo(const wbFunctionInfo& info) { Copy(info); }

    wbFunctionInfo(const wxString& functionName,
        const wxString& returnType,
        const wxString& parametersDeclaration,
        const wxString& parametersImplementation,
        const wxString& constKeyword,
        const wxString& body,
        const wxString& comment
        );

    void Init();

    void Copy(const wbFunctionInfo& info);
    void operator=(const wbFunctionInfo& info) { Init(); Copy(info); }

    wbFunctionInfo& SetFunctionName(const wxString& name) { m_functionName = name; return *this; }
    const wxString& GetFunctionName() const { return m_functionName; }

    wbFunctionInfo& SetReturnType(const wxString& ret) { m_returnType = ret; return *this; }
    const wxString& GetReturnType() const { return m_returnType; }

    wbFunctionInfo& SetParametersDeclaration(const wxString& p) { m_paramsDecl = p; return *this; }
    const wxString& GetParametersDeclaration() const { return m_paramsDecl; }

    wbFunctionInfo& SetParametersImpl(const wxString& p) { m_paramsImpl = p; return *this; }
    const wxString& GetParametersImpl() const { return m_paramsImpl; }

    wbFunctionInfo& SetBody(const wxString& b) { m_body = b; return *this; }
    const wxString& GetBody() const { return m_body; }

    wbFunctionInfo& SetConst(const wxString& c) { m_const = c; return *this; }
    const wxString& GetConst() const { return m_const; }

    wbFunctionInfo& SetComment(const wxString& c) { m_comment = c; return *this; }
    const wxString& GetComment() const { return m_comment; }

    wbFunctionInfo& SetVirtual(bool isVirtual) { m_isVirtual = isVirtual; return *this; }
    bool IsVirtual() const { return m_isVirtual; }

// Operations

    /// Create a declaration for insertion into a header
    wxString CreateDeclaration() const;

    /// Create the body for insertion into the implementation file
    wxString CreateImplementation(const wxString& className) const;

    /// Create a string to match against when searching in the declaration
    wxString CreateDeclarationMatch() const;

public:
    wxString    m_functionName;
    wxString    m_returnType;
    wxString    m_paramsDecl;
    wxString    m_paramsImpl;
    wxString    m_body;
    wxString    m_comment;
    wxString    m_const;
    bool        m_isVirtual;
};

/*!
 * Stores all available function information for a class of object
 */

class wbFunctionInfos: public wxObject
{
public:
    wbFunctionInfos()
    {
    }
    ~wbFunctionInfos();

    wbFunctionInfo* AddInfo(const wxString& functionName,
        const wxString& returnType,
        const wxString& parametersDeclaration,
        const wxString& parametersImplementation,
        const wxString& constKeyword,
        const wxString& body,
        const wxString& comment
        );

    wbFunctionInfo* AddInfo(wbFunctionInfo* info) { m_infos.Append(info); return info; }

    // Finds by function name
    wbFunctionInfo* FindInfo(const wxString& functionName);

    // Remove all infos
    void Clear();

    size_t GetCount() const { return m_infos.GetCount(); }
    wxList& GetInfos() { return m_infos; }
    wbFunctionInfo* GetInfo(size_t i) const { return (wbFunctionInfo*) m_infos.Item(i)->GetData(); }

public:
    wxList m_infos;
};

// Helper class to indicate that proxy creation should try to
// get current values in the editor such as cell position
// in a grid bag editor.
class wbProxyTakeEditorValues
{
public:
    wbProxyTakeEditorValues() { sm_takeEditorValues = true; }
    ~wbProxyTakeEditorValues() { sm_takeEditorValues = false; }

    static bool TakeEditorValues() { return sm_takeEditorValues; }

#if wbUSE_GRID_BAG_SIZER
    static wxGBPosition GetCellPosition() ;
#endif

protected:
    static bool sm_takeEditorValues;
};

// Helper function to return a suitable size for fitting the
// window to
wxSize wxSizerFitSize( wxSizer* sizer, wxWindow *window ) ;

/// Recursively invalidate best sizes
void wxInvalidateBestSizes(wxWindow* win);

#endif
    // _WB_WBPROXY_H_

