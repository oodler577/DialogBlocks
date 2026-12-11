/////////////////////////////////////////////////////////////////////////////
// Name:        epub_editor.h
// Purpose:     Editor classes for Epub books
// Author:      Julian Smart
// Modified by:
// Created:     2010-01-26
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _EPUB_EDITOR_H_
#define _EPUB_EDITOR_H_

#include "wx/dynarray.h"
#include "wx/variant.h"
#include "uiutils/externalcontrollerbook.h"
#include "epubutils/epub_utils.h"

class wxInputStream;
class wxOutputStream;
class ebEditorSectionView;
class ebEditorViewManager;
class ebEditorPanel;
class ebEditorSection;
class wxRichTextStyleSheet;
class ebEditorManager;

/*!
    @class ebEditorSectionTemplate

    A class that defines what sections can be created.
 */

class ebEditorSectionTemplate: public wxObject
{
public:
    DECLARE_CLASS(ebEditorSectionTemplate)

    ebEditorSectionTemplate() { Init(); }
    ebEditorSectionTemplate(const wxString& name) { Init(); m_name = name; }
    ebEditorSectionTemplate(const ebEditorSectionTemplate& templ) { Copy(templ); }

    void Init();
    void Copy(const ebEditorSectionTemplate& templ);

    void operator=(const ebEditorSectionTemplate& templ) { Init(); Copy(templ); }

    virtual ebEditorSectionTemplate* Clone() = 0;

    /// Returns the type names of the section this template creates.
    virtual wxArrayString GetEditorSectionTypes() = 0;

    /// Creates an editor section for the named type
    virtual ebEditorSection* CreateEditorSection(const wxString& sectionType) = 0;

    /// Creates an editor view for the named type
    virtual ebEditorSectionView* CreateEditorView(const wxString& sectionType) = 0;

    /// Do we have a special settings panel for this kind of section?
    virtual bool HasSettingsPanel(const wxString& sectionType) = 0;

    /// Create special settings panel for this kind of section.
    virtual wxWindow* CreateSettingsPanel(const wxString& sectionType) = 0;

    /// Is this template visible to users for this section type?
    virtual bool IsVisible(const wxString& sectionType) = 0;

    /// How many sections of this type can be created? If -1,
    /// an unlimited number may be created.
    virtual int GetMaxSectionCount(const wxString& WXUNUSED(sectionType)) { return -1; }

    /// Get display name for a section type
    virtual wxString GetDisplayName(const wxString& sectionType) const = 0;

    /// Get description for the given section type
    virtual wxString GetDescription(const wxString& sectionType) const = 0;

    /// Set/get internal template name
    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

protected:
    wxString    m_name;
};

WX_DEFINE_ARRAY_PTR(ebEditorSectionTemplate*, ebEditorSectionTemplateArray);

/*!
    @class ebEditorSection

    Represents a single, possibly editable section in book.
    Derive from this class to represent different kinds of section.
 */

class ebEditorSection: public wxObject
{
public:
    DECLARE_CLASS(ebEditorSection)

    ebEditorSection() { Init(); }

    void Init();

    void Copy(const ebEditorSection& section);

    virtual ebEditorSection* Clone() = 0;

    /// Load content at edit time
    virtual bool LoadContent() = 0;

    /// Load from a stream
    virtual bool Load(wxInputStream& stream);

    /// Load a single attribute
    virtual bool LoadAttribute(const wxVariant& attr, wxInputStream& stream);

    /// Save content at edit time
    virtual bool SaveContent() = 0;

    /// Save to a stream
    virtual bool Save(wxOutputStream& stream);

    /// Save attributes
    virtual bool SaveAttributes(wxOutputStream& stream);

    /// Get the file info
    const ebHtmlFile& GetFileInfo() const { return m_fileInfo; }
    ebHtmlFile& GetFileInfo() { return m_fileInfo; }

    /// Set the file info
    void SetFileInfo(const ebHtmlFile& info) { m_fileInfo = info; }

    /// Get the template
    ebEditorSectionTemplate* GetTemplate() const { return m_template; }

    /// Set the template
    void SetTemplate(ebEditorSectionTemplate* templ) { m_template = templ; }

    /// Set whether modified
    bool IsModified() const { return m_modified; }

    /// Get whether modified
    void SetModified(bool mod) { m_modified = mod; }

    /// Get whether this section can be generated automatically
    bool GetAutoGenerate() const { return m_autogenerate; }

    /// Set whether this section can be generated automatically
    void SetAutoGenerate(bool autogen) { m_autogenerate = autogen; }

    /// Get the section type as defined by its template
    const wxString& GetSectionType() const { return m_sectionType; }
    void SetSectionType(const wxString& sectionType) { m_sectionType = sectionType; }

    /// Get the template name
    const wxString& GetTemplateName() const { return m_templateName; }
    void SetTemplateName(const wxString& templateName) { m_templateName = templateName; }

    /// Set content
    void SetContent(const wxString& content) { m_content = content; }

    /// Get content
    wxString GetContent() const { return m_content; }

    /// Is this enabled? Shown with a check by the item in the list of sections.
    bool IsEnabled() const { return m_enabled; }
    void Enable(bool enable) { m_enabled = enable; }

    /// TOC title control supported?
    virtual bool SupportsTOCTitle() const = 0;

    /// Should we query for a title for this section?
    virtual bool SupportsQueryForTitle() const = 0;

    /// Guide type supported?
    virtual bool SupportsGuideType() const = 0;

    /// Level control supported?
    virtual bool SupportsLevel() const = 0;

    /// Show in TOC control supported?
    virtual bool SupportsShowInTOC() const = 0;

    /// Show in Nav Map control supported?
    virtual bool SupportsShowInNavMap() const = 0;

    /// Edit externally supported?
    virtual bool SupportsEditExternally() const = 0;

    /// View externally supported?
    virtual bool SupportsViewExternally() const = 0;

    /// Deletion supported?
    virtual bool SupportsDeletion() const = 0;

    /// Autogeneration supported?
    virtual bool SupportsAutoGeneration() const = 0;

    /// Only allow auto-generation for this section?
    virtual bool ForceAutoGeneration() const { return false; }

public:

    ebHtmlFile                  m_fileInfo;
    ebEditorSectionTemplate*    m_template;
    bool                        m_modified;
    bool                        m_enabled;
    bool                        m_autogenerate;
    wxString                    m_sectionType;
    wxString                    m_templateName;
    wxString                    m_content;
};

WX_DEFINE_ARRAY_PTR(ebEditorSection*, ebEditorSectionArray);

/*!
    @class ebEditorData

    Represents the document containing the section data.
 */

class ebEditorData: public wxObject
{
public:
    DECLARE_CLASS(ebEditorData)

    ebEditorData() { Init(); }
    ~ebEditorData();

    void Init();

    void Copy(const ebEditorData& data);

    /// Clone this document
    virtual ebEditorData* Clone() = 0;

    /// Clear sections
    virtual void ClearSections();

    /// Provide a style sheet
    virtual wxRichTextStyleSheet* GetRichTextStyleSheet() const = 0;

    /// Load from a stream
    virtual bool Load(ebEditorManager& manager, wxInputStream& stream);

    /// Save to a stream
    virtual bool Save(wxOutputStream& stream);

    /// Get the document name
    const wxString& GetName() const { return m_name; }

    // Set the name
    void SetName(const wxString& name) { m_name = name; }

    /// Get the sections
    const ebEditorSectionArray& GetSections() const { return m_sections; }
    ebEditorSectionArray& GetSections() { return m_sections; }

    /// Find section by section type name
    ebEditorSection* FindSectionBySectionTypeName(const wxString& typeName);

    /// Set whether modified
    virtual bool IsModified() const { return m_modified; }

    /// Get whether modified
    virtual void SetModified(bool mod) { m_modified = mod; }

public:
    ebEditorSectionArray    m_sections;
    wxString                m_name;
    bool                    m_modified;
};

/*!
    @class ebEditorSectionView

    Represents a view object than manages the display of a section.
 */

class ebEditorSectionView: public wxObject
{
public:
    DECLARE_CLASS(ebEditorSectionView)

    ebEditorSectionView() { Init(); }
    ~ebEditorSectionView();

    void Init();

    /// Associates the view with the section, creating windows if necessary.
    virtual bool Activate(ebEditorSection* section) = 0;

    /// Dissasociates view and section, saving if necessary, and leaving windows
    /// for another section.
    virtual bool Deactivate() = 0;

    /// Do e.g. window cleanup
    virtual bool Clean() = 0;

    /// Detect change in auto-generation mode
    virtual bool OnChangeAutoGenerate(bool WXUNUSED(autoGenerate)) { return false; }

    ebEditorSection* GetSection() const { return m_section; }
    void SetSection(ebEditorSection* section) { m_section = section; }

    wxWindow* GetWindow() const { return m_window; }
    void SetWindow(wxWindow* window) { m_window = window; }

    /// Currently being used to edit section of this type.
    /// If not active, then may have created windows for this section type.
    const wxString& GetSectionType() { return m_sectionType; }
    void SetSectionType(const wxString& sectionType) { m_sectionType = sectionType; }

    /// Gets/sets a pointer to the view manager
    ebEditorViewManager* GetViewManager() const { return m_viewManager; }
    void SetViewManager(ebEditorViewManager* manager) { m_viewManager = manager; }

public:
    ebEditorSection*    m_section;
    wxWindow*           m_window;
    wxString            m_sectionType;
    ebEditorViewManager* m_viewManager;
};

WX_DEFINE_ARRAY_PTR(ebEditorSectionView*, ebEditorSectionViewArray);

/*!
    @class ebEditorManager
    Manages the available templates.
 */

class ebEditorManager: public wxObject
{
public:
    DECLARE_CLASS(ebEditorManager)

    ebEditorManager() { Init(); }
    ~ebEditorManager() { ClearTemplates(); }

    ebEditorManager(const ebEditorManager& manager) { Copy(manager); }

    void Init();

    void ClearTemplates();

    void Copy(const ebEditorManager& manager);

    void operator=(const ebEditorManager& manager) { Init(); Copy(manager); }

    size_t GetTemplateCount() const { return m_templates.GetCount(); }
    ebEditorSectionTemplate* GetTemplate(size_t i) const { return m_templates[i]; }

    void AddTemplate(ebEditorSectionTemplate* templ);
    bool RemoveTemplate(size_t i);
    ebEditorSectionTemplate* FindTemplate(const wxString& name);

protected:

    ebEditorSectionTemplateArray m_templates;
};

/*!
    @class ebEditorViewManager
    Manages the views and mediates between elements of the UI.
 */

class ebEditorViewManager: public wxObject
{
public:
    DECLARE_CLASS(ebEditorViewManager)

    ebEditorViewManager() { Init(); }
    ~ebEditorViewManager() { ClearViews(); }

    void Init();
    void ClearViews();

    /// Gets the number of views.
    size_t GetViewCount() const { return m_views.GetCount(); }

    /// Gets a view.
    ebEditorSectionView* GetView(size_t i) const { return m_views[i]; }

    /// Adds a view
    void AddView(ebEditorSectionView* view);

    /// Removes a view
    bool RemoveView(size_t i);

    /// Shows a section in the editor
    virtual bool ShowSection(ebEditorSection* section);

    /// Adds a new section and shows it in the editor
    virtual bool AddSection(wxWindow* parentWindow);

    /// Deletes a section
    virtual bool DeleteSection(ebEditorSection* section, wxWindow* parentWindow);

    /// Find position of the section
    virtual int FindIndex(ebEditorSection* section);

    /// Can we move this section up?
    virtual bool CanMoveUp(ebEditorSection* section);

    /// Can we move this section down?
    virtual bool CanMoveDown(ebEditorSection* section);

    /// Move up
    virtual bool MoveUp(ebEditorSection* section);

    /// Move down
    virtual bool MoveDown(ebEditorSection* section);

    /// Finish editing (save current edits, if any)
    virtual bool FinishEditing();

    /// Gets/sets a pointer to the template manager, which is likely to be app-global.
    ebEditorManager* GetManager() const { return m_manager; }
    void SetManager(ebEditorManager* manager) { m_manager = manager; }

    /// Gets/sets a pointer to the data being edited
    ebEditorData* GetEditorData() const { return m_data; }
    void SetEditorData(ebEditorData* data) { m_data = data; }

    /// Gets/sets a pointer to the editor panel
    ebEditorPanel* GetEditorPanel() const { return m_editorPanel; }
    void SetEditorPanel(ebEditorPanel* panel) { m_editorPanel = panel; }

    /// Get the current selection
    ebEditorSection* GetCurrentSelection() const { return m_currentSection; }

    /// Get the current selection
    void SetCurrentSelection(ebEditorSection* section) { m_currentSection = section; }

    /// Get current section view
    ebEditorSectionView* GetCurrentSectionView() const { return m_currentView; }

    /// Set current section view
    void SetCurrentSectionView(ebEditorSectionView* view) { m_currentView = view; }

    /// Find the view for the given section
    ebEditorSectionView* FindView(ebEditorSection* section) const;

    /// Find a view that would do for this section
    ebEditorSectionView* FindViewForSectionType(const wxString& sectionType) const;

protected:

    ebEditorSectionViewArray    m_views;
    ebEditorManager*            m_manager;
    ebEditorData*               m_data;
    ebEditorPanel*              m_editorPanel;

    ebEditorSection*            m_currentSection;
    ebEditorSectionView*        m_currentView;
};

#endif
    // _EPUB_EDITOR_H_
