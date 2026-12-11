/////////////////////////////////////////////////////////////////////////////
// Name:        wx/richtext/richtexttabletemplate.h
// Purpose:     Data structures for storing and rendering table templates,
//              as used in the table gallery dialog.
// Author:      Julian Smart
// Modified by:
// Created:     2013-08-31
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTTABLETEMPLATE_H_
#define _RICHTEXTTABLETEMPLATE_H_

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"
#include "wx/richtext/richtextxml.h"

class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;

/**
    @class wxRichTextTableTemplateCmd

    Implements information allowing a command for formatting part of a table to be applied.
  */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableTemplateCmd
{
public:
    // Available types of command. Currently, just applies formatting to cells.
    enum { ApplyCellFormatting } ;

    // How to apply formatting, allowing effects such as alternating colours.
    // Use SetCellApplicationType for this.
    enum { CellFormattingAll, CellFormattingOddColumns, CellFormattingEvenColumns, CellFormattingOddRows, CellFormattingEvenRows } ;

    // How to apply borders for the given block of cells.
    // BordersOutline only outlines the whole block. BorderCells applies to each cell.
    enum { BorderOutline, BorderCells };

    wxRichTextTableTemplateCmd() { Init(); }
    wxRichTextTableTemplateCmd(const wxString& name) { Init(); m_name = name; }
    wxRichTextTableTemplateCmd(const wxRichTextTableTemplateCmd& cmd) { Copy(cmd); }

    void Init();

    bool operator==(const wxRichTextTableTemplateCmd& cmd) const;

    void Copy(const wxRichTextTableTemplateCmd& cmd);
    void operator=(const wxRichTextTableTemplateCmd& cmd) { Copy(cmd); }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    void SetColFrom(const wxString& col) { m_colFrom = col; }
    const wxString& GetColFrom() const { return m_colFrom; }

    void SetColTo(const wxString& col) { m_colTo = col; }
    const wxString& GetColTo() const { return m_colTo; }

    void SetRowFrom(const wxString& row) { m_rowFrom = row; }
    const wxString& GetRowFrom() const { return m_rowFrom; }

    void SetRowTo(const wxString& row) { m_rowTo = row; }
    const wxString& GetRowTo() const { return m_rowTo; }

    void SetColRow(const wxString& colFrom, const wxString& colTo, const wxString& rowFrom, const wxString& rowTo)
    {
        m_colFrom = colFrom; m_colTo = colTo; m_rowFrom = rowFrom; m_rowTo = rowTo;
    }

    void SetAllColsRows()
    {
        m_colFrom = wxT("1"); m_colTo = wxT("$LASTCOL$"); m_rowFrom = wxT("1"); m_rowTo = wxT("$LASTROW$");
    }

    void SetTopRow()
    {
        m_colFrom = wxT("1"); m_colTo = wxT("$LASTCOL$"); m_rowFrom = wxT("1"); m_rowTo = wxT("1");
    }

    void SetBottomRow()
    {
        m_colFrom = wxT("1"); m_colTo = wxT("$LASTCOL$"); m_rowFrom = wxT("$LASTROW$"); m_rowTo = wxT("$LASTROW$");
    }

    void SetLeftColumn()
    {
        m_colFrom = wxT("1"); m_colTo = wxT("1"); m_rowFrom = wxT("1"); m_rowTo = wxT("$LASTROW$");
    }

    void SetRightColumn()
    {
        m_colFrom = wxT("$LASTCOL$"); m_colTo = wxT("$LASTCOL$"); m_rowFrom = wxT("1"); m_rowTo = wxT("$LASTROW$");
    }

    void SetCmdType(int cmdType) { m_cmdType = cmdType; }
    int GetCmdType() const { return m_cmdType; }

    void SetCellApplicationType(int cellApplicationType) { m_cellApplicationType = cellApplicationType; }
    int GetCellApplicationType() const { return m_cellApplicationType; }

    void SetBorderMode(int mode) { m_borderMode = mode; }
    int GetBorderMode() const { return m_borderMode; }

    void SetBorderModeOutline() { m_borderMode = BorderOutline; }
    void SetBorderModeCells() { m_borderMode = BorderCells; }

    void SetCellAttr(const wxRichTextAttr& attr) { m_cellAttr = attr; }
    const wxRichTextAttr& GetCellAttr() const { return m_cellAttr; }

    void SetParagraphFormattingAttr(const wxRichTextAttr& attr) { m_paragraphFormattingAttr = attr; }
    const wxRichTextAttr& GetParagraphFormattingAttr() const { return m_paragraphFormattingAttr; }
    wxRichTextAttr& GetParagraphFormattingAttr() { return m_paragraphFormattingAttr; }

    void SetParagraphFormattingStyle(const wxString& styleName) { m_paragraphFormattingStyle = styleName; }
    const wxString& GetParagraphFormattingStyle() const { return m_paragraphFormattingStyle; }

public:

    wxString        m_name;
    wxString        m_colFrom, m_colTo;
    wxString        m_rowFrom, m_rowTo;
    int             m_cmdType;
    int             m_cellApplicationType; // all, row-odd, row-even, col-odd, col-even
    int             m_borderMode; // BorderOutline, BorderCells
    wxRichTextAttr  m_cellAttr;
    wxRichTextAttr  m_paragraphFormattingAttr;
    wxString        m_paragraphFormattingStyle; // Optional named style
};

WX_DECLARE_USER_EXPORTED_OBJARRAY(wxRichTextTableTemplateCmd, wxRichTextTableTemplateCmdArray, WXDLLIMPEXP_RICHTEXT);

/** @class wxRichTextTableTemplateFilter

    Stores the options used to filter out certain template operations, when applying a template
    to a table.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableTemplateFilter
{
public:
    wxRichTextTableTemplateFilter() { Init(); }
    wxRichTextTableTemplateFilter(const wxRichTextTableTemplateFilter& filter) { Copy(filter); }

    void Init();
    void Copy(const wxRichTextTableTemplateFilter& filter);
    void operator=(const wxRichTextTableTemplateFilter& filter) { Copy(filter); }
    bool operator==(const wxRichTextTableTemplateFilter& filter) const;

    bool    m_borders;
    bool    m_margins;
    bool    m_backgroundColour;
    bool    m_size;
    bool    m_paragraphStyle;
    bool    m_noReset;
    int     m_thisCommandOnly;
};

/** @class wxRichTextTableApplyData

    Passes data and results to/from the Apply function.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableApplyData
{
public:
    wxRichTextTableApplyData() { Init(); }
    wxRichTextTableApplyData(const wxRichTextTableApplyData& applyData) { Copy(applyData); }

    void Init();
    void Copy(const wxRichTextTableApplyData& applyData);
    void operator=(const wxRichTextTableApplyData& applyData) { Copy(applyData); }

// Input

    wxRichTextTableTemplateFilter   m_filter;
    wxRichTextStyleSheet*           m_sheet;

// Output
    
    int                             m_cellsWithoutParagraphFormatting;
    wxArrayString                   m_stylesNotFound;
};

/** @class wxRichTextTableTemplate

    Stores a table template to be used in a gallery.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableTemplate: public wxObject
{
public:
    wxRichTextTableTemplate() { Init(); }
    wxRichTextTableTemplate(const wxRichTextTableTemplate& templ) { Copy(templ); }

    void Init();
    void Copy(const wxRichTextTableTemplate& templ);
    void operator=(const wxRichTextTableTemplate& templ) { Copy(templ); }
    bool operator==(const wxRichTextTableTemplate& templ) const;

    /// Saves the template as XML.
    bool SaveXML(wxRichTextXMLHelper* helper, wxOutputStream& stream, int indent) const;

    /// Loads the template from XML.
    bool LoadXML(wxRichTextXMLHelper* helper, wxXmlNode* node);

    /// Apply the template to the table, applying the given filter.
    bool Apply(wxRichTextTable* table, wxRichTextTableApplyData& applyData) const;

    /// Replace keywords in row/column specification and return integer value
    int ReplaceKeywords(const wxString& value, int colCount, int rowCount) const;

    /// Set the template's name.
    void SetName(const wxString& name) { m_name = name; }

    /// Returns the template's name.
    const wxString& GetName() const { return m_name; }

    /// Set the template's description.
    void SetDescription(const wxString& descr) { m_description = descr; }

    /// Returns the template's description.
    const wxString& GetDescription() const { return m_description; }

    /// Returns the array of formatting commands.
    wxRichTextTableTemplateCmdArray& GetCommands() { return m_cmds; }

    /// Finds a command index by name
    int FindCommandByName(const wxString& name) const;

    /// Adds a formatting command.
    void AddCommand(wxRichTextTableTemplateCmd& cmd) { m_cmds.Add(cmd); }

    /// Returns @true if the template is valid.
    /// JACS
    bool IsValid() const { return m_cmds.GetCount() > 0 || !m_tableAttr.IsDefault(); }

    /// Sets the sample text.
    void SetSampleText(const wxArrayString& sample) { m_sampleText = sample; }

    /// Returns the sample text.
    wxArrayString& GetSampleText() { return m_sampleText; }
    const wxArrayString& GetSampleText() const { return m_sampleText; }

    /// Sets the sample column count.
    void SetSampleColCount(int count) { m_sampleColCount = count; }

    /// Returns the sample column count.
    int GetSampleColCount() const { return m_sampleColCount; }
    
    /// Sets the sample row count.
    void SetSampleRowCount(int count) { m_sampleRowCount = count; }

    /// Returns the sample row count.
    int GetSampleRowCount() const { return m_sampleRowCount; }

    /// Sets the table attribute (for a border around the whole table regardless of cell borders)
    void SetTableAttr(const wxRichTextAttr& attr) { m_tableAttr = attr; }

    /// Returns the table attribute (for a border around the whole table regardless of cell borders)
    const wxRichTextAttr& GetTableAttr() const { return m_tableAttr; }
    wxRichTextAttr& GetTableAttr() { return m_tableAttr; }

#if 0
    /// Sets the default cell attribute, which is merged with the individual formatting attribute cell attributes.
    void SetDefaultCellAttr(const wxRichTextAttr& attr) { m_defaultCellAttr = attr; }

    /// Returns the default cell attribute, which is merged with the individual formatting attribute cell attributes.
    const wxRichTextAttr& GetDefaultCellAttr() const { return m_defaultCellAttr; }

    /// Sets the default paragraph formatting attribute.
    void SetDefaultParagraphFormattingAttr(const wxRichTextAttr& attr) { m_defaultParagraphFormattingAttr = attr; }

    /// Returns the default paragraph formatting attribute.
    const wxRichTextAttr& GetDefaultParagraphFormattingAttr() const { return m_defaultParagraphFormattingAttr; }

    /// Sets the default paragraph formatting named style.
    void SetDefaultParagraphFormattingStyle(const wxString& styleName) { m_defaultParagraphFormattingStyle = styleName; }

    /// Returns the default paragraph formatting named style.
    const wxString& GetDefaultParagraphFormattingStyle() const { return m_defaultParagraphFormattingStyle; }
#endif

    /// Make a string out of a list
    static wxString ArrayToString(const wxArrayString& arr, const wxString& sep = wxT("|"));

    /// Make a list out of a string
    static wxArrayString StringToArray(const wxString& str, const wxString& sep = wxT("|"));

public:
    wxString                        m_name;
    wxString                        m_description;
    wxArrayString                   m_sampleText; // One string per cell in left-to-right, top-to-bottom order. They can be blank.
    int                             m_sampleColCount;
    int                             m_sampleRowCount;
    wxRichTextAttr                  m_tableAttr;
#if 0
    wxRichTextAttr                  m_defaultCellAttr;
    wxRichTextAttr                  m_defaultParagraphFormattingAttr;
    wxString                        m_defaultParagraphFormattingStyle;
#endif
    wxRichTextTableTemplateCmdArray m_cmds;
};

WX_DECLARE_USER_EXPORTED_OBJARRAY(wxRichTextTableTemplate, wxRichTextTableTemplateArray, WXDLLIMPEXP_RICHTEXT);

/** @class wxRichTextTableTemplates
    Represents a set of table templates.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableTemplates: public wxObject
{
public:
    wxRichTextTableTemplates() { Init(); }

    wxRichTextTableTemplates(const wxRichTextTableTemplates& templates) { Copy(templates); }

    void Init();
    void Copy(const wxRichTextTableTemplates& templates);
    void operator=(const wxRichTextTableTemplates& templates) { Copy(templates); }

    static int CmpFunc(wxRichTextTableTemplate** templ1, wxRichTextTableTemplate** templ2);

    /// Sorts the templates by name.
    void Sort();

    /// Finds a template index by name.
    int FindByName(const wxString& name) const;

    /// Returns the table template names
    wxArrayString GetTemplateNames() const;

    /// Adds a template.
    void AddTemplate(const wxRichTextTableTemplate& templ) { m_templates.Add(templ); }

    /// Removes a template by index.
    void RemoveTemplate(int idx);

    /// Clears all templates.
    void Clear();

    /// Merges specified templates with this.
    int Merge(const wxRichTextTableTemplates& templates);

    /// Saves as XML.
    virtual bool SaveXML(wxOutputStream& stream);
    virtual bool SaveXML(const wxString& filename);

    /// Loads from XML.
    virtual bool LoadXML(wxInputStream& stream);
    virtual bool LoadXML(const wxString& filename);

    /// Returns the array of templates.
    wxRichTextTableTemplateArray& GetTemplates() { return m_templates; }
    const wxRichTextTableTemplateArray& GetTemplates() const { return m_templates; }

    /// Returns the number of templates.
    size_t GetCount() const { return m_templates.GetCount(); }

public:
    wxRichTextTableTemplateArray    m_templates;
};

/**
    @class wxRichTextTableTemplateManager

    Manages the database of templates.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableTemplateManager: public wxObject
{
public:
    wxRichTextTableTemplateManager() { Init(); }
    wxRichTextTableTemplateManager(const wxRichTextTableTemplateManager& manager) { Copy(manager); }
    ~wxRichTextTableTemplateManager();

    void Init();
    void Copy(const wxRichTextTableTemplateManager& manager);
    void operator=(const wxRichTextTableTemplateManager& manager) { Copy(manager); }

    /// Clear
    virtual void Clear() { m_templates.Clear(); }

    /// Add a template
    void AddTemplate(const wxRichTextTableTemplate& templ) { GetTemplates().AddTemplate(templ); }

    /// Add some standard templates
    virtual void AddStandardTemplates();

    /// Load gallery, by default using XML loading.
    virtual bool DoLoad(wxInputStream& stream, wxRichTextTableTemplates& templates);

    /// Load gallery, by default using XML loading.
    virtual bool Load(const wxString& filename);

    /// Save gallery, by default using XML saving.
    virtual bool DoSave(wxOutputStream& stream, wxRichTextTableTemplates& templates);

    /// Load gallery, by default using XML loading.
    virtual bool Save(const wxString& filename);

    /// Returns the templates object.
    wxRichTextTableTemplates& GetTemplates() { return m_templates; }

    /// Returns @true if the templates were modified.
    bool IsModified() const { return m_modified; }

    /// Sets a flag to indicate that the templates were modified.
    void SetModified(bool mod = true) { m_modified = mod; }

    /// Sets the current filename of the gallery.
    void SetFilename(const wxString& filename) { m_filename = filename; }

    /// Returns the current filename of the gallery.
    const wxString& GetFilename() const { return m_filename; }

    /// Sets the global template manager object.
    static void Set(wxRichTextTableTemplateManager* manager) { sm_manager = manager; }

    /// Returns the global template manager object.
    static wxRichTextTableTemplateManager* Get() { return sm_manager; }

    /// Describe paragraph and character attributes
    static wxString GetParagraphCharacterAttrDescription(const wxRichTextAttr& style);

    /// Describe box attributes
    static wxString GetBoxAttrDescription(const wxRichTextAttr& style);

public:
    wxRichTextTableTemplates                m_templates;
    bool                                    m_modified;
    wxString                                m_filename;
    static wxRichTextTableTemplateManager*  sm_manager;
};

#endif
    // _RICHTEXTTABLETEMPLATE_H_
