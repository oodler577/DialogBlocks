/////////////////////////////////////////////////////////////////////////////
// Name:        pxprojecttemplate.h
// Purpose:     Project template class
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-21
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXPROJECTTEMPLATE_H_
#define _PX_PXPROJECTTEMPLATE_H_

class pxView;
class pxProject;
class pxDocumentTemplate;
class wxConfig;

/**
    @class pxProjectTemplate

    Classes derived from pxProjectTemplate define behaviour of
    particular project classes. To enable use of a particular
    project type, the app registers a pxProjectTemplate with the project
    manager. The project manager can then use the templates when
    prompting for a new project, etc.
 */

class pxProjectTemplate: public wxObject
{
DECLARE_CLASS(pxProjectTemplate)

public:
    /// Constructor. Pass the project RTTI information, a display
    /// name associated with this project type, a default extension, and whether
    /// this project type should be visible when prompting the user to
    /// select a new project.
    pxProjectTemplate() { Init(); }
    pxProjectTemplate(wxClassInfo* docInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible = true,
        pxDocumentTemplate* defaultDocumentTemplate = NULL);

    /// Destructor.
    ~pxProjectTemplate();

    void Init();

// Operations

    /// Create a project for the given file extension. If the extension is
    /// not relevant, return NULL.
    /// Default implementation uses GetDefaultExtension and m_projectInfo to
    /// return the appropriate project.
    virtual pxProject* CreateProjectForExtension(const wxString& ext);

    /// Creates the project from class info.
    virtual pxProject* CreateProject();

    /// Creates the project from class info, given the display name
    /// (there may be several configurations, differing by display name)
    virtual pxProject* CreateProjectForName(const wxString& displayName);

    //// Adds a document template.
    virtual void AddTemplate(pxDocumentTemplate* docTemplate);

    //// Finds a document template by RTTI.
    virtual pxDocumentTemplate* FindTemplateByInfo(wxClassInfo* docInfo);

    //// Finds a document template by type name.
    virtual pxDocumentTemplate* FindTemplateByType(const wxString& typeName);

    //// Finds a document template by extension.
    virtual pxDocumentTemplate* FindTemplateByExtension(const wxString& ext);

    //// Finds a document template by display name.
    virtual pxDocumentTemplate* FindTemplateByDisplayName(const wxString& displayName);

    /// Finds the first document in the project that matches the default
    /// template. So, the primary document in a single-document project.
    virtual pxDocument* FindPrimaryDocument(pxProject* project) const;

    //// Deletes all templates.
    virtual void ClearTemplates();

    /// Saves template information for all document templates belonging to this project template.
    virtual bool SaveConfig(wxConfigBase& config);

    /// Loads template information for all document templates belonging to this project template.
    virtual bool LoadConfig(wxConfigBase& config);

// Accessors

    /// Sets the display name for the template, to be shown
    /// on the new project dialog. There may be several display
    /// names, if the way a project is created looks to the user like
    /// a different kind of project.
    void SetDisplayName(const wxString& displayName, int i = 0) ;

    /// Sets the type name.
    void SetTypeName(const wxString& typeName) { m_typeName = typeName; }

    /// Sets the default extension.
    void SetDefaultExtension(const wxString& ext) { m_defaultExtension = ext; }

    /// Sets whether visible in the new project dialog.
    void SetVisible(bool visible) { m_visible = visible; }

    /// Returns the number of alternative display names for this template.
    virtual int GetDisplayNameCount() const { return m_displayNameCount; }

    /// Returns the i'th display name for the template, to be shown
    /// on the new project dialog.
    virtual wxString GetDisplayName(int i = 0) const ;

    /// Returns the default file extension for the project.
    virtual wxString GetDefaultExtension() const { return m_defaultExtension; }

    /// Returns the supported extensions
    const wxArrayString& GetExtensions() const { return m_extensions; }

    /// Sets the supported extensions
    void SetExtensions(const wxArrayString& extensions) { m_extensions = extensions; }

    /// Gets a filter for passing to file dialogs
    virtual wxString GetFilter() const;

    /// Returns the type name, used when writing files.
    virtual wxString GetTypeName() const { return m_typeName; }
 
    /// Returns true if the user can create this kind of project.
    virtual bool IsVisible() const { return m_visible; }

    /// Returns the class RTTI.
    wxClassInfo* GetProjectInfo() const { return m_projectInfo; }

    /// Returns the list of document templates.
    wxList& GetDocumentTemplates() { return m_documentTemplates; }
    const wxList& GetDocumentTemplates() const { return m_documentTemplates; }

    /// The default document template - only relevant for single-file projects.
    pxDocumentTemplate* GetDefaultDocumentTemplate() const { return m_defaultDocumentTemplate; }
    void SetDefaultDocumentTemplate(pxDocumentTemplate* templ) { m_defaultDocumentTemplate = templ; }

// Data members
protected:
    wxClassInfo*        m_projectInfo;
    wxString            m_typeName;
    int                 m_displayNameCount;
    wxString            m_displayNames[50];
    wxString            m_defaultExtension;
    wxArrayString       m_extensions;
    bool                m_visible;
    wxList              m_documentTemplates;
    pxDocumentTemplate* m_defaultDocumentTemplate;
};

#endif
    // _PX_PXPROJECTTEMPLATE_H_

