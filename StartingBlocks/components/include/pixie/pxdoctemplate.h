/////////////////////////////////////////////////////////////////////////////
// Name:        pxdoctemplate.h
// Purpose:     Document template class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxdoctemplate.h,v 1.2 2007/02/05 07:38:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMDOCTEMPLATE_H_
#define _PM_PMDOCTEMPLATE_H_

class pxView;
class pxDocument;
class pxProjectManager;
class pxMultiDocumentContainerWindow;

/*!
 * Classes derived from pxDocumentTemplate define behaviour of
 * particular document classes. To enable use of a particular
 * document type, the app registers a pxDocumentTemplate with the project
 * manager. The project manager can then use the templates when
 * prompting for a new note, pasting a new note from the clipboard, etc.
 */

class pxDocumentTemplate: public wxObject
{
    DECLARE_CLASS(pxDocumentTemplate)
    friend class pxDocumentBehaviourDialog;
public:
    /// Constructor. Pass the document and view RTTI information, a display
    /// name associated with this document type, a default extension, and whether
    /// this document type should be visible when prompting the user to
    /// select a new document.
    pxDocumentTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible = true);

    /// Destructor.
    ~pxDocumentTemplate() {};

// Operations

    /// Paste a new document from the clipbaord.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL document first, then text document.
    /// If it can be pasted, creates the new document and reads in the data from
    /// the clipboard; otherwise returns NULL.
    virtual pxDocument* PasteNewFromClipboard(pxDocument* parent) { return NULL; };

    /// Override to determine whether this object can be pasted from the clipboard.
    virtual bool CanPasteNewFromClipboard(pxDocument* parent) { return false; };

    /// Create a document for the given file extension. If the extension is
    /// not relevant, return NULL.
    /// Default implementation uses GetDefaultExtension and m_docInfo to
    /// return the appropriate document.
    virtual pxDocument* CreateDocumentForExtension(const wxString& ext);

    /// Creates the document from class info.
    virtual pxDocument* CreateDocument();

    /// Creates the document from class info, given the display name
    /// (there may be several configurations, differing by display name)
    virtual pxDocument* CreateDocumentForName(const wxString& displayName);

    /// Override to prevent an invalid hierarchy being created
    virtual bool CanCreateAsChild(pxDocument* parentDoc, pxDocument* doc, const wxString& title, const wxString& displayName, wxString& errMsg);

    /// Creates the view from class info.
    virtual pxView* CreateView();

    /// Create the menu that appears when the user right-clicks on the project tree.
    /// The default menu is fairly generic. This calls the document's
    /// CreateMenu to give flexibility in where we override it.
    virtual wxMenu* CreateMenu(pxDocument* doc) ;

    /// Override to modify the document or view just after
    /// creation.
    virtual void OnNewDocument(pxDocument* parent, pxDocument* doc);

    /// Give the template the opportunity to initialise data before creating the document
    virtual pxDocument* CreateNewDocument(pxProjectManager* projectManager, const wxString& title,
                    pxDocument* parentDoc, pxDocument* insertBefore, pxMultiDocumentContainerWindow* multiDocContainer,
                    const wxString& displayName, int flags);
    
// Accessors

    /// Sets the display name for the template, to be shown
    /// on the new document dialog. There may be several display
    /// names, if the way a document is created looks to the user like
    /// a different kind of document. For example, a document which looks
    /// like a note or a folder depending on the icon.
    void SetDisplayName(const wxString& displayName, int i = 0) ;

    /// Sets the type name.
    void SetTypeName(const wxString& typeName) { m_typeName = typeName; }

    /// Sets the default extension.
    void SetDefaultExtension(const wxString& ext) { m_defaultExtension = ext; }

    /// Sets whether visible in the new document dialog.
    void SetVisible(bool visible) { m_visible = visible; }

    /// Returns the number of alternative display names for this template.
    virtual int GetDisplayNameCount() const { return m_displayNameCount; }

    /// Returns the i'th display name for the template, to be shown
    /// on the new document dialog. There may be several display
    /// names, if the way a document is created looks to the user like
    /// a different kind of document. For example, a document which looks
    /// like a note or a folder depending on the icon.
    virtual wxString GetDisplayName(int i = 0) const ;

    /// Returns the default file extension for the document.
    virtual wxString GetDefaultExtension() const { return m_defaultExtension; }

    /// Returns the type name, used when writing files.
    virtual wxString GetTypeName() const { return m_typeName; }
 
    /// Returns true if the user can create this kind of document.
    virtual bool IsVisible() const { return m_visible; }

    /// Returns the class RTTI.
    wxClassInfo* GetDocInfo() const { return m_docInfo; }

    /// Returns the view RTTI.
    wxClassInfo* GetViewInfo() const { return m_viewInfo; }

    /// Indicate if this view should try to use file name as title.
    virtual void SetUseFileNameAsTitle(bool filenameAsTitle = true) { m_useFileNameAsTitle = filenameAsTitle; }

    /// Indicate if this view should try to use file name as title, 
    /// override to force a document specific setting
    virtual bool GetUseFileNameAsTitle() const { return m_useFileNameAsTitle; }

    /// Return one of pxALWAYS_PROMPT_TO_SAVE, pxNEVER_PROMPT_TO_SAVE, pxDEFAULT_PPROMPT_TO_SAVE.
    /// By default, tests ShouldSave and if true, returns pxDEFAULT_PPROMPT_TO_SAVE.
    virtual int GetPromptToSaveCapability(pxDocument* doc) const;

    /// Possibly user-configurable value for this class of document.
    virtual bool GetPromptToSave() const { return m_promptToSave; }

    /// Possibly user-configurable value for this class of document.
    virtual void SetPromptToSave(bool promptToSave) { m_promptToSave = promptToSave; }

    /// Is this document transient? A transient document
    /// should not be displayed in a view tab.
    virtual bool IsTransient() const { return m_transient; }
    virtual void SetTransient(bool transient) { m_transient = transient; }

    /// Should this have its own tab?
    virtual bool HasUniqueTab() const { return m_hasUniqueTab; }
    virtual void SetUniqueTab(bool unique) { m_hasUniqueTab = unique; }

    /// Position and size of undocked document
    const wxRect& GetUndockedRect() const { return m_undockedRect; }
    void SetUndockedRect(const wxRect& rect) { m_undockedRect = rect; }

    /// Window status of undocked document
    int GetUndockedWindowStatus() const { return m_undockedWindowStatus; }
    void SetUndockedWindowStatus(int status) { m_undockedWindowStatus = status; }

// Data members
protected:
    wxClassInfo*        m_docInfo;
    wxClassInfo*        m_viewInfo;
    wxString            m_typeName;
    int                 m_displayNameCount;
    wxString            m_displayNames[50];
    wxString            m_defaultExtension;
    bool                m_visible;
    bool                m_transient;
    bool                m_hasUniqueTab;
    /// If true, will use the filename as the title.
    bool                m_useFileNameAsTitle;

    /// Possibly user-configurable value for this class of document.
    bool                m_promptToSave;

    /// Position and size of undocked document
    wxRect              m_undockedRect;

    /// Undocked window status (minimized, maximized, normal)
    int                 m_undockedWindowStatus;
};

#endif
    // _PM_PMDOCTEMPLATE_H_

