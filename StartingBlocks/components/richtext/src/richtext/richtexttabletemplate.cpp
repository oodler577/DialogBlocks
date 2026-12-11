/////////////////////////////////////////////////////////////////////////////
// Name:        src/richtext/richtexttabletemplate.cpp
// Purpose:     Data structures for storing and rendering table templates,
//              as used in the table gallery dialog.
// Author:      Julian Smart
// Modified by:
// Created:     2013-08-31
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#if wxUSE_RICHTEXT

#include "wx/richtext/richtexttabletemplate.h"
#include "wx/richtext/richtextctrl.h"

#include "wx/tokenzr.h"
#include "wx/arrimpl.cpp"
#include "wx/datstrm.h"
#include "wx/wfstream.h"
#include "wx/xml/xml.h"

WX_DEFINE_OBJARRAY(wxRichTextTableTemplateCmdArray);

void wxRichTextTableTemplateCmd::Init()
{
    m_cmdType = ApplyCellFormatting;
    m_cellApplicationType = CellFormattingAll;
    m_borderMode = BorderOutline;
}

bool wxRichTextTableTemplateCmd::operator==(const wxRichTextTableTemplateCmd& cmd) const
{
    return (
        m_name == cmd.m_name &&
        m_cmdType == cmd.m_cmdType &&
        m_cellApplicationType == cmd.m_cellApplicationType &&
        m_borderMode == cmd.m_borderMode &&
        m_colFrom == cmd.m_colFrom &&
        m_colTo == cmd.m_colTo &&
        m_rowFrom == cmd.m_rowFrom &&
        m_rowTo == cmd.m_rowTo &&
        m_cellAttr == cmd.m_cellAttr &&
        m_paragraphFormattingAttr == cmd.m_paragraphFormattingAttr &&
        m_paragraphFormattingStyle == cmd.m_paragraphFormattingStyle

        );
}

void wxRichTextTableTemplateCmd::Copy(const wxRichTextTableTemplateCmd& cmd)
{
    m_name = cmd.m_name;
    m_cmdType = cmd.m_cmdType;
    m_cellApplicationType = cmd.m_cellApplicationType;
    m_borderMode = cmd.m_borderMode;
    m_colFrom = cmd.m_colFrom;
    m_colTo = cmd.m_colTo;
    m_rowFrom = cmd.m_rowFrom;
    m_rowTo = cmd.m_rowTo;
    m_cellAttr = cmd.m_cellAttr;
    m_paragraphFormattingAttr = cmd.m_paragraphFormattingAttr;
    m_paragraphFormattingStyle = cmd.m_paragraphFormattingStyle;
}

void wxRichTextTableTemplateFilter::Init()
{
    m_borders = true;
    m_margins = true;
    m_backgroundColour = true;
    m_size = true;
    m_paragraphStyle = true;
    m_thisCommandOnly = -1;
    m_noReset = false;
}

void wxRichTextTableTemplateFilter::Copy(const wxRichTextTableTemplateFilter& filter)
{
    m_borders = filter.m_borders;
    m_margins = filter.m_margins;
    m_backgroundColour = filter.m_backgroundColour;
    m_size = filter.m_size;
    m_paragraphStyle = filter.m_paragraphStyle;
    m_thisCommandOnly = filter.m_thisCommandOnly;
    m_noReset = filter.m_noReset;
}

bool wxRichTextTableTemplateFilter::operator==(const wxRichTextTableTemplateFilter& filter) const
{
    return (
    m_borders == filter.m_borders &&
    m_margins == filter.m_margins &&
    m_backgroundColour == filter.m_backgroundColour &&
    m_size == filter.m_size &&
    m_paragraphStyle == filter.m_paragraphStyle &&
    m_thisCommandOnly == filter.m_thisCommandOnly &&
    m_noReset == filter.m_noReset
    );
}

void wxRichTextTableApplyData::Init()
{
    m_cellsWithoutParagraphFormatting = 0;
    m_sheet = NULL;
}

void wxRichTextTableApplyData::Copy(const wxRichTextTableApplyData& applyData)
{
    m_cellsWithoutParagraphFormatting = applyData.m_cellsWithoutParagraphFormatting;
    m_stylesNotFound = applyData.m_stylesNotFound;
    m_sheet = applyData.m_sheet;
    m_filter = applyData.m_filter;
}

WX_DEFINE_OBJARRAY(wxRichTextTableTemplateArray);

void wxRichTextTableTemplate::Init()
{
    m_sampleColCount = 2;
    m_sampleRowCount = 2;
}

void wxRichTextTableTemplate::Copy(const wxRichTextTableTemplate& templ)
{
    m_name = templ.m_name;
    m_description = templ.m_description;
    m_cmds = templ.m_cmds;
    m_sampleText = templ.m_sampleText;
    m_sampleColCount = templ.m_sampleColCount;
    m_sampleRowCount = templ.m_sampleRowCount;
    m_tableAttr = templ.m_tableAttr;
}

bool wxRichTextTableTemplate::operator==(const wxRichTextTableTemplate& templ) const
{
    // FIXME: array comparison
    return (
        m_name == templ.m_name &&
        m_description == templ.m_description &&
        m_sampleText == templ.m_sampleText &&
        m_sampleColCount == templ.m_sampleColCount &&
        m_sampleRowCount == templ.m_sampleRowCount &&
        m_tableAttr == templ.m_tableAttr &&
        m_cmds.GetCount() == templ.m_cmds.GetCount()
        );
}

bool wxRichTextTableTemplate::SaveXML(wxRichTextXMLHelper* helper, wxOutputStream& stream, int indent) const
{
    wxString name(helper->AttributeToXML(m_name));
    wxString descr(helper->AttributeToXML(m_description));
    // wxString defaultParaStyleName(helper->AttributeToXML(m_defaultParagraphFormattingStyle));
    wxString sampleText(ArrayToString(m_sampleText));

    helper->OutputIndentation(stream, indent);
    helper->OutputString(stream, wxString::Format(wxT("<template name=\"%s\" description=\"%s\" samplerowcount=\"%d\" samplecolcount=\"%d\" sampletext=\"%s\">"),
        name.c_str(), descr.c_str(), /* defaultParaStyleName.c_str(), */ m_sampleRowCount, m_sampleColCount, sampleText.c_str()));

    indent ++;

    wxString tableStyle = helper->AddAttributes(GetTableAttr(), true);

    helper->OutputIndentation(stream, indent);
    helper->OutputString(stream,
        wxString::Format(wxT("<tableformatting %s>"), tableStyle.c_str()));

    helper->OutputIndentation(stream, indent);
    helper->OutputString(stream, wxT("</tableformatting>"));

    helper->OutputIndentation(stream, indent);
    helper->OutputString(stream, wxT("<commands>"));

    indent ++;

    size_t i;
    for (i = 0; i < m_cmds.GetCount(); i++)
    {
        const wxRichTextTableTemplateCmd& cmd = m_cmds[i];

        wxString cellStyle = helper->AddAttributes(cmd.GetCellAttr(), true);
        wxString paragraphStyle = helper->AddAttributes(cmd.GetParagraphFormattingAttr(), true);
        wxString paraStyleName(helper->AttributeToXML(cmd.m_paragraphFormattingStyle));
        wxString cmdName(helper->AttributeToXML(cmd.m_name));

        helper->OutputIndentation(stream, indent);
        helper->OutputString(stream,
            wxString::Format(wxT("<command name=\"%s\" cmdtype=\"%d\" celltype=\"%d\" bordermode=\"%d\" parastyle=\"%s\" colfrom=\"%s\" colto=\"%s\" rowfrom=\"%s\" rowto=\"%s\">"),
            cmdName.c_str(), cmd.m_cmdType, cmd.m_cellApplicationType, cmd.m_borderMode, paraStyleName.c_str(), cmd.m_colFrom.c_str(), cmd.m_colTo.c_str(),
            cmd.m_rowFrom.c_str(), cmd.m_rowTo.c_str()));

        indent ++;

        helper->OutputIndentation(stream, indent);
        helper->OutputString(stream,
            wxString::Format(wxT("<cellformatting %s>"), cellStyle.c_str()));

        helper->OutputIndentation(stream, indent);
        helper->OutputString(stream, wxT("</cellformatting>"));

        helper->OutputIndentation(stream, indent);
        helper->OutputString(stream,
            wxString::Format(wxT("<paragraphformatting %s>"), paragraphStyle.c_str()));

        helper->OutputIndentation(stream, indent);
        helper->OutputString(stream, wxT("</paragraphformatting>"));

        indent --;

        helper->OutputIndentation(stream, indent);
        helper->OutputString(stream, wxT("</command>"));
    }

    indent --;

    helper->OutputIndentation(stream, indent);
    helper->OutputString(stream, wxT("</commands>"));

    indent --;

    helper->OutputIndentation(stream, indent);
    helper->OutputString(stream, wxT("</template>"));

    return true;
}

bool wxRichTextTableTemplate::LoadXML(wxRichTextXMLHelper* helper, wxXmlNode* node)
{
    m_name = node->GetAttribute(wxT("name"), wxEmptyString);
    m_description = node->GetAttribute(wxT("description"), wxEmptyString);
    m_sampleRowCount = wxAtoi(node->GetAttribute(wxT("samplerowcount"), wxEmptyString));
    m_sampleColCount = wxAtoi(node->GetAttribute(wxT("samplecolcount"), wxEmptyString));
    m_sampleText = StringToArray(node->GetAttribute(wxT("sampletext"), wxEmptyString));
    // m_defaultParagraphFormattingStyle = node->GetAttribute(wxT("parastyle"), wxEmptyString);

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        if (child->GetName() == wxT("tableformatting"))
        {
            helper->ImportStyle(m_tableAttr, child);
        }
        else if (child->GetName() == wxT("commands"))
        {
            wxXmlNode* cmdNode = child->GetChildren();
            while (cmdNode)
            {
                if (cmdNode->GetName() == wxT("command"))
                {
                    wxRichTextTableTemplateCmd cmd;
                    
                    cmd.m_name = cmdNode->GetAttribute(wxT("name"), wxEmptyString);
                    cmd.m_cmdType = wxAtoi(cmdNode->GetAttribute(wxT("cmdtype"), wxEmptyString));
                    cmd.m_cellApplicationType = wxAtoi(cmdNode->GetAttribute(wxT("celltype"), wxEmptyString));
                    cmd.m_borderMode = wxAtoi(cmdNode->GetAttribute(wxT("bordermode"), wxEmptyString));
                    cmd.m_paragraphFormattingStyle = cmdNode->GetAttribute(wxT("parastyle"), wxEmptyString);
                    cmd.m_colFrom = cmdNode->GetAttribute(wxT("colfrom"), wxEmptyString);
                    cmd.m_colTo = cmdNode->GetAttribute(wxT("colto"), wxEmptyString);
                    cmd.m_rowFrom = cmdNode->GetAttribute(wxT("rowfrom"), wxEmptyString);
                    cmd.m_rowTo = cmdNode->GetAttribute(wxT("rowto"), wxEmptyString);

                    wxXmlNode* cmdChildNode = cmdNode->GetChildren();
                    while (cmdChildNode)
                    {
                        if (cmdChildNode->GetName() == wxT("cellformatting"))
                        {
                            helper->ImportStyle(cmd.m_cellAttr, cmdChildNode);
                        }
                        else if (cmdChildNode->GetName() == wxT("paragraphformatting"))
                        {
                            helper->ImportStyle(cmd.m_paragraphFormattingAttr, cmdChildNode, true);
                        }
                        cmdChildNode = cmdChildNode->GetNext();
                    }

                    m_cmds.Add(cmd);
                }
                cmdNode = cmdNode->GetNext();
            }
        }
        child = child->GetNext();
    }
    return true;
}

// Apply the template to the table
bool wxRichTextTableTemplate::Apply(wxRichTextTable* table, wxRichTextTableApplyData& applyData) const
{
    wxRichTextAttr tableAttr(m_tableAttr);

    if (!applyData.m_filter.m_noReset)
    {
        if (!applyData.m_filter.m_borders)
            tableAttr.GetTextBoxAttr().GetBorder().Reset();

        if (!applyData.m_filter.m_margins)
            tableAttr.GetTextBoxAttr().GetMargins().Reset();

        if (!applyData.m_filter.m_backgroundColour)
            tableAttr.SetFlags(tableAttr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);

        if (!applyData.m_filter.m_size)
        {
            tableAttr.GetTextBoxAttr().GetWidth().Reset();
            tableAttr.GetTextBoxAttr().GetHeight().Reset();
        }
    }
    
    table->GetAttributes().Apply(tableAttr);

    // JACS
    if (m_cmds.GetCount() == 0)
        return true;

    int colCount = table->GetColumnCount();
    int rowCount = table->GetRowCount();

    wxArrayInt paraFormattingNote;
    paraFormattingNote.Alloc(rowCount*colCount);
    size_t i;
    for (i = 0; i < (size_t) rowCount*colCount; i++)
        paraFormattingNote.Add(0);

    int row, col;
    if (!applyData.m_filter.m_noReset)
    {
        // First reset most of the attributes.
        for (col = 0; col < colCount; col ++)
        {
            for (row = 0; row < rowCount; row ++)
            {
                wxRichTextCell* cell = table->GetCell(row, col);
                if (cell)
                {
                    wxRichTextAttr attr = cell->GetAttributes();
                    if (applyData.m_filter.m_borders)
                    {
                        attr.GetTextBoxAttr().GetBorder().Reset();
                        attr.GetTextBoxAttr().GetOutline().Reset();
                    }

                    if (applyData.m_filter.m_margins)
                    {
                        attr.GetTextBoxAttr().GetMargins().Reset();
                        attr.GetTextBoxAttr().GetPadding().Reset();
                    }

                    if (applyData.m_filter.m_backgroundColour)
                        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);

                    // We have to supply a text foreground colour or we get leak to other cells
                    if (!attr.HasTextColour())
                        attr.SetTextColour(*wxBLACK);

                    cell->GetAttributes() = attr;
                }
            }
        }
    }

    for (i = 0; i < m_cmds.GetCount(); i++)
    {
        const wxRichTextTableTemplateCmd& cmd = m_cmds[i];

        if (applyData.m_filter.m_thisCommandOnly != -1 && applyData.m_filter.m_thisCommandOnly != (int) i)
            continue;

        int colFrom = ReplaceKeywords(cmd.m_colFrom, colCount, rowCount);
        int colTo = ReplaceKeywords(cmd.m_colTo, colCount, rowCount);
        int rowFrom = ReplaceKeywords(cmd.m_rowFrom, colCount, rowCount);
        int rowTo = ReplaceKeywords(cmd.m_rowTo, colCount, rowCount);

        if ((colFrom > 0 && colTo > 0 && rowFrom > 0 && rowTo > 0) &&
            (colTo >= colFrom && rowTo >= rowFrom))
        {
            if (colFrom > colCount)
                colFrom = colCount;
            if (colTo > colCount)
                colTo = colCount;
            if (rowFrom > rowCount)
                rowFrom = rowCount;
            if (rowTo > rowCount)
                rowTo = rowCount;

            // We will interpret the borders of the attribute to be the borders
            // of the overall block of cells that we are formatting with this command.
            wxRichTextAttr cellAttrWithoutBorders = cmd.m_cellAttr;

            if (cmd.GetBorderMode() == wxRichTextTableTemplateCmd::BorderOutline)
                cellAttrWithoutBorders.GetTextBoxAttr().GetBorder().Reset();

            for (col = colFrom; col <= colTo; col ++)
            {
                for (row = rowFrom; row <= rowTo; row ++)
                {
                    if ((cmd.m_cellApplicationType == wxRichTextTableTemplateCmd::CellFormattingOddRows && ((row - rowFrom + 1) % 2) == 0) ||
                        (cmd.m_cellApplicationType == wxRichTextTableTemplateCmd::CellFormattingEvenRows && ((row - rowFrom + 1) % 2) == 1) ||
                        (cmd.m_cellApplicationType == wxRichTextTableTemplateCmd::CellFormattingOddColumns && ((col - colFrom + 1) % 2) == 0) ||
                        (cmd.m_cellApplicationType == wxRichTextTableTemplateCmd::CellFormattingEvenColumns && ((col - colFrom + 1) % 2) == 1))
                    {
                        // Skip this
                    }
                    else
                    {
                        wxRichTextAttr attr = cellAttrWithoutBorders;

                        if (cmd.GetBorderMode() == wxRichTextTableTemplateCmd::BorderOutline)
                        {
                            if (col == colFrom)
                                attr.GetTextBoxAttr().GetLeftBorder() = cmd.m_cellAttr.GetTextBoxAttr().GetLeftBorder();
                            if (col == colTo)
                                attr.GetTextBoxAttr().GetRightBorder() = cmd.m_cellAttr.GetTextBoxAttr().GetRightBorder();
                            if (row == rowFrom)
                                attr.GetTextBoxAttr().GetTopBorder() = cmd.m_cellAttr.GetTextBoxAttr().GetTopBorder();
                            if (row == rowTo)
                                attr.GetTextBoxAttr().GetBottomBorder() = cmd.m_cellAttr.GetTextBoxAttr().GetBottomBorder();
                        }

                        if (!applyData.m_filter.m_borders)
                            attr.GetTextBoxAttr().GetBorder().Reset();

                        if (!applyData.m_filter.m_margins)
                            attr.GetTextBoxAttr().GetMargins().Reset();

                        if (!applyData.m_filter.m_backgroundColour)
                            attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);

                        if (!applyData.m_filter.m_size)
                        {
                            attr.GetTextBoxAttr().GetWidth().Reset();
                            attr.GetTextBoxAttr().GetHeight().Reset();
                        }

                        wxRichTextCell* cell = table->GetCell(row-1, col-1);
                        if (cell)
                        {
                            // If no size specified, use the original size.

                            if (!attr.GetTextBoxAttr().GetWidth().IsValid())
                                attr.GetTextBoxAttr().GetWidth() = cell->GetAttributes().GetTextBoxAttr().GetWidth();

                            if (!attr.GetTextBoxAttr().GetHeight().IsValid())
                                attr.GetTextBoxAttr().GetHeight() = cell->GetAttributes().GetTextBoxAttr().GetHeight();

                            cell->GetAttributes().Apply(attr);
                        }

                        if (applyData.m_filter.m_paragraphStyle)
                        {
                            wxRichTextAttr paraAttr;
                            if (!cmd.m_paragraphFormattingStyle.IsEmpty() && applyData.m_sheet)
                            {
                                wxRichTextParagraphStyleDefinition* def = applyData.m_sheet->FindParagraphStyle(cmd.m_paragraphFormattingStyle);
                                if (def)
                                    paraAttr = def->GetStyleMergedWithBase(applyData.m_sheet);
                                else
                                {
                                    if (applyData.m_stylesNotFound.Index(cmd.m_paragraphFormattingStyle) == -1)
                                        applyData.m_stylesNotFound.Add(cmd.m_paragraphFormattingStyle);
                                }
                            }

                            if (!cmd.m_paragraphFormattingAttr.IsDefault())
                                paraAttr.Apply(cmd.m_paragraphFormattingAttr);

                            if (!paraAttr.IsDefault())
                            {
                                wxRichTextObjectList::compatibility_iterator node = cell->GetChildren().GetFirst();
                                while (node)
                                {
                                    wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
                                    if (para)
                                        para->GetAttributes().Apply(paraAttr);
                                    node = node->GetNext();
                                }

                                // Make a note that we've formatted this cell
                                paraFormattingNote[(row-1)*colCount + (col-1)] = 1;
                            }
                        }
                    }
                }
            }
        }
    }

    {
        applyData.m_cellsWithoutParagraphFormatting = 0;
        for (i = 0; i < (size_t) rowCount*colCount; i++)
        {
            if (paraFormattingNote[i] == 0)
                applyData.m_cellsWithoutParagraphFormatting ++;
        }
    }

    return true;
}

// Replace keywords in row/column specification and return integer value
int wxRichTextTableTemplate::ReplaceKeywords(const wxString& value, int colCount, int rowCount) const
{
    wxString val(value);
    val.Replace(wxT("$FIRSTCOL$"), wxT("1"));
    val.Replace(wxT("$FIRSTROW$"), wxT("1"));
    val.Replace(wxT("$LASTCOL$"), wxString::Format(wxT("%d"), colCount));
    val.Replace(wxT("$LASTROW$"), wxString::Format(wxT("%d"), rowCount));

    return wxAtoi(val);
}

// Make a string out of a list
wxString wxRichTextTableTemplate::ArrayToString(const wxArrayString& arr, const wxString& sep)
{
    wxString str;
    for (size_t i = 0; i < arr.GetCount(); i++)
    {
        wxString item = arr[i];
        if (!str.IsEmpty())
            str += sep;
        str += item;
    }
    return str;
}

// Make a list out of a string
wxArrayString wxRichTextTableTemplate::StringToArray(const wxString& str, const wxString& sep)
{
    wxArrayString arr;

    wxStringTokenizer tkz(str, sep);
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(true);
        token.Trim(false);
        arr.Add(token);
    }
    return arr;
}

// Finds a command index by name
int wxRichTextTableTemplate::FindCommandByName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_cmds.GetCount(); i++)
    {
        const wxRichTextTableTemplateCmd& cmd = m_cmds[i];
        if (cmd.m_name == name)
            return (int) i;
    }

    return -1;
}

void wxRichTextTableTemplates::Init()
{
}

void wxRichTextTableTemplates::Copy(const wxRichTextTableTemplates& templates)
{
    m_templates = templates.m_templates;
}

int wxRichTextTableTemplates::CmpFunc(wxRichTextTableTemplate** templ1, wxRichTextTableTemplate** templ2)
{
    wxString str1((*templ1)->GetName());
    wxString str2((*templ2)->GetName());

    return wxStricmp(str1, str2);
}

void wxRichTextTableTemplates::Sort()
{
    m_templates.Sort(CmpFunc);
}

int wxRichTextTableTemplates::FindByName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        if (m_templates[i].m_name == name)
            return (int) i;
    }
    return -1;
}

// Returns the table template names
wxArrayString wxRichTextTableTemplates::GetTemplateNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        arr.Add(m_templates[i].m_name);
    }
    return arr;
}

void wxRichTextTableTemplates::RemoveTemplate(int idx)
{
    m_templates.RemoveAt(idx);
}

void wxRichTextTableTemplates::Clear()
{
    m_templates.Clear();
}

bool wxRichTextTableTemplates::SaveXML(wxOutputStream& stream)
{
    wxRichTextXMLHelper helper;

    helper.SetupForSaving(wxT("UTF-8"));
    wxString version(wxT("1.0") ) ;

    wxString fileEncoding = helper.GetFileEncoding();

    wxString s;
    s.Printf(wxT("<?xml version=\"%s\" encoding=\"%s\"?>\n"),
             version.c_str(), fileEncoding.c_str());
    helper.OutputString(stream, s);
    helper.OutputString(stream, wxT("<richtexttabletemplates version=\"1.0.0.0\" xmlns=\"http://www.wxwidgets.org\">"));

    int indent = 1;

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        const wxRichTextTableTemplate& templ = GetTemplates()[i];
        templ.SaveXML(& helper, stream, indent);
    }

    helper.OutputString(stream, wxT("\n</richtexttabletemplates>"));
    helper.OutputString(stream, wxT("\n"));

    return true;
}

bool wxRichTextTableTemplates::SaveXML(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
    {
        return SaveXML(stream);
    }

    return false;
}

bool wxRichTextTableTemplates::LoadXML(wxInputStream& stream)
{
    wxXmlDocument* xmlDoc = new wxXmlDocument;
    bool success = true;

    wxString encoding(wxT("UTF-8"));

#if !wxUSE_UNICODE && wxUSE_INTL
    encoding = wxLocale::GetSystemEncodingName();
#endif

    if (!xmlDoc->Load(stream, encoding))
    {
        success = false;
    }
    else
    {
        Clear();
        wxRichTextXMLHelper helper;
        if (xmlDoc->GetRoot() && xmlDoc->GetRoot()->GetType() == wxXML_ELEMENT_NODE && xmlDoc->GetRoot()->GetName() == wxT("richtexttabletemplates"))
        {
            wxXmlNode* child = xmlDoc->GetRoot()->GetChildren();
            while (child)
            {
                if (child->GetType() == wxXML_ELEMENT_NODE)
                {
                    wxString name = child->GetName();
                    if (name == wxT("template"))
                    {
                        wxRichTextTableTemplate templ;
                        templ.LoadXML(& helper, child);

                        AddTemplate(templ);
                    }
                }

                child = child->GetNext();
            }
        }
        else
        {
            success = false;
        }
    }

    delete xmlDoc;

    Sort();

    return success;
}

bool wxRichTextTableTemplates::LoadXML(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (stream.IsOk())
    {
        return LoadXML(stream);
    }

    return false;
}

// Merges specified templates with this.
int wxRichTextTableTemplates::Merge(const wxRichTextTableTemplates& templates)
{
    int count = 0;
    size_t i;
    for (i = 0; i < templates.GetCount(); i++)
    {
        const wxRichTextTableTemplate& templ = templates.GetTemplates()[i];
        if (FindByName(templ.GetName()) == -1)
        {
            AddTemplate(templ);
            count ++;
        }
    }

    Sort();

    return count;
}

wxRichTextTableTemplateManager* wxRichTextTableTemplateManager::sm_manager = NULL;

wxRichTextTableTemplateManager::~wxRichTextTableTemplateManager()
{
    sm_manager = NULL;
}

void wxRichTextTableTemplateManager::Init()
{
    m_filename = wxT("Default.tablegallery");
    m_modified = false;
    sm_manager = this;
}

void wxRichTextTableTemplateManager::Copy(const wxRichTextTableTemplateManager& manager)
{
    m_templates = manager.m_templates;
    m_modified = true;
}

// Load gallery, by default using XML loading.
bool wxRichTextTableTemplateManager::DoLoad(wxInputStream& stream, wxRichTextTableTemplates& templates)
{
    return templates.LoadXML(stream);
}

// Load gallery, by default using XML loading.
bool wxRichTextTableTemplateManager::Load(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (stream.IsOk())
        return DoLoad(stream, m_templates);
    else
        return false;
}

// Save gallery, by default using XML saving.
bool wxRichTextTableTemplateManager::DoSave(wxOutputStream& stream, wxRichTextTableTemplates& templates)
{
    return templates.SaveXML(stream);
}

// Load gallery, by default using XML loading.
bool wxRichTextTableTemplateManager::Save(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
        return DoSave(stream, m_templates);
    else
        return false;
}

// Describe paragraph and character attributes
wxString wxRichTextTableTemplateManager::GetParagraphCharacterAttrDescription(const wxRichTextAttr& style)
{
    wxString name;

    int flags = style.GetFlags();

    if (flags & wxTEXT_ATTR_TEXT_COLOUR)
    {
        name += wxT(", ");
        wxString colName = wxTheColourDatabase->FindName(style.GetTextColour()).MakeLower();
        if (colName.IsEmpty())
            colName += _("coloured");
        colName = colName.Mid(0, 1).Upper() + colName.Mid(1);

        colName += wxT(" Text");
        name += colName;
    }

    if (flags & wxTEXT_ATTR_BACKGROUND_COLOUR)
    {
        name += wxT(", ");
        wxString colName = wxTheColourDatabase->FindName(style.GetBackgroundColour()).MakeLower();
        if (colName.IsEmpty())
            colName += _("coloured");
        colName = colName.Mid(0, 1).Upper() + colName.Mid(1);

        colName += wxT(" Background");
        name += colName;
    }

    if (flags & wxTEXT_ATTR_FONT_FACE)
    {
        name += wxT(", ");
        if (!style.GetFontFaceName().IsEmpty())
            name += style.GetFontFaceName();
        else
            name += _("Face");
    }

    if (flags & wxTEXT_ATTR_FONT_POINT_SIZE)
    {
        name += wxT(", ");
        name << style.GetFontSize();
        name += wxT("pt");
    }
    else if (flags & wxTEXT_ATTR_FONT_PIXEL_SIZE)
    {
        // We will assume that we're using the native scaling feature if
        // using wxRTC2, so we don't have to compensate for a font increment
        name += wxT(", ");
        name << style.GetFontSize();
        name += wxT("px");
    }

    if (flags & wxTEXT_ATTR_FONT_WEIGHT)
    {
        name += wxT(", ");
        if (style.GetFontWeight() == wxFONTWEIGHT_BOLD)
            name += wxT("Bold");
        else if (style.GetFontWeight() == wxFONTWEIGHT_LIGHT)
            name += wxT("Light");
        else
            name += wxT("No Bold");
    }

    if (flags & wxTEXT_ATTR_FONT_ITALIC)
    {
        name += wxT(", ");
        if (style.GetFontStyle() == wxFONTSTYLE_ITALIC)
            name += wxT("Italic");
        else if (style.GetFontStyle() == wxFONTSTYLE_SLANT)
            name += wxT("Slant");
        else
            name += wxT("No Italic");
    }

    if (flags & wxTEXT_ATTR_FONT_UNDERLINE)
    {
        name += wxT(", ");
        if (style.GetFontUnderlined())
            name += wxT("Underline");
        else
            name += wxT("No Underline");
    }

    if (flags & wxTEXT_ATTR_EFFECTS)
    {
        wxString oldName = name;
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_CAPITALS)
        {
            name += wxT(", ");
            name += wxT("Capitals");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)
        {
            name += wxT(", ");
            name += wxT("Small Capitals");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_STRIKETHROUGH)
        {
            name += wxT(", ");
            name += wxT("Strikethrough");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH)
        {
            name += wxT(", ");
            name += wxT("Double Strikethrough");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SHADOW)
        {
            name += wxT(", ");
            name += wxT("Shadow");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_EMBOSS)
        {
            name += wxT(", ");
            name += wxT("Emboss");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_OUTLINE)
        {
            name += wxT(", ");
            name += wxT("Outline");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_ENGRAVE)
        {
            name += wxT(", ");
            name += wxT("Engrave");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT)
        {
            name += wxT(", ");
            name += wxT("Superscript");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT)
        {
            name += wxT(", ");
            name += wxT("Subscript");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_RTL)
        {
            name += wxT(", ");
            name += wxT("RTL");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION)
        {
            name += wxT(", ");
            name += wxT("No Hyphenation");
        }
        // If none of the above, then add a generic name
        if (name == oldName)
        {
            name += wxT(", ");
            name += wxT("Effects");
        }
    }

    if (flags & wxTEXT_ATTR_ALIGNMENT)
    {
        name += wxT(", ");
        if (style.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
            name += wxT("Centre Alignment");
        else if (style.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
            name += wxT("Right Alignment");
        else if (style.GetAlignment() == wxTEXT_ALIGNMENT_LEFT)
            name += wxT("Left Alignment");
        else if (style.GetAlignment() == wxTEXT_ALIGNMENT_JUSTIFIED)
            name += wxT("Justification");
    }

    if (flags & wxTEXT_ATTR_LEFT_INDENT)
        name += wxT(", Left Indent");

    if (flags & wxTEXT_ATTR_RIGHT_INDENT)
        name += wxT(", Right Indent");

    if (flags & wxTEXT_ATTR_PARA_SPACING_AFTER)
        name += wxT(", Spacing After");

    if (flags & wxTEXT_ATTR_PARA_SPACING_BEFORE)
        name += wxT(", Spacing Before");

    if (flags & wxTEXT_ATTR_LINE_SPACING)
        name += wxT(", Line Spacing");

    if (flags & wxTEXT_ATTR_BULLET_STYLE)
        name += wxT(", Bullet Style");

    if (flags & wxTEXT_ATTR_BULLET_NUMBER)
        name += wxT(", Bullet Number");

    if (flags & wxTEXT_ATTR_BULLET_TEXT)
        name += wxT(", Bullet Text");

    if (flags & wxTEXT_ATTR_BULLET_NAME)
        name += wxT(", Bullet Name");

    if (flags & wxTEXT_ATTR_TABS)
        name += wxT(", Tabs");

    if (flags & wxTEXT_ATTR_PAGE_BREAK)
        name += wxT(", Page Break");

    if (flags & wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER)
        name += wxT(", Avoid Page Break After");

    if (flags & wxTEXT_ATTR_AVOID_PAGE_BREAK_BEFORE)
        name += wxT(", Avoid Page Break Before");

    if (flags & wxTEXT_ATTR_OUTLINE_LEVEL)
        name += wxT(", Outline Level");

    if (flags & wxTEXT_ATTR_LIST_STYLE_NAME)
        name += wxT(", List Style");

    if (flags & wxTEXT_ATTR_URL)
        name += wxT(", URL");

    if (name.Mid(0, 2) == wxT(", "))
        name = name.Mid(2);

    return name;
}

// Describe box attributes
wxString wxRichTextTableTemplateManager::GetBoxAttrDescription(const wxRichTextAttr& style)
{
    wxString name;

    if (!style.GetTextBoxAttr().GetLeftBorder().IsDefault() &&
        !style.GetTextBoxAttr().GetRightBorder().IsDefault() &&
        !style.GetTextBoxAttr().GetTopBorder().IsDefault() &&
        !style.GetTextBoxAttr().GetBottomBorder().IsDefault())
    {
        name << wxT(", All Borders");
    }
    else
    {
        if (!style.GetTextBoxAttr().GetLeftBorder().IsDefault())
            name << wxT(", Left Border");
        if (!style.GetTextBoxAttr().GetRightBorder().IsDefault())
            name << wxT(", Right Border");
        if (!style.GetTextBoxAttr().GetTopBorder().IsDefault())
            name << wxT(", Top Border");
        if (!style.GetTextBoxAttr().GetBottomBorder().IsDefault())
            name << wxT(", Bottom Border");
    }

    if (!style.GetTextBoxAttr().GetLeftOutline().IsDefault() &&
        !style.GetTextBoxAttr().GetRightOutline().IsDefault() &&
        !style.GetTextBoxAttr().GetTopOutline().IsDefault() &&
        !style.GetTextBoxAttr().GetBottomOutline().IsDefault())
    {
        name << wxT(", Outline");
    }
    else
    {
        if (!style.GetTextBoxAttr().GetLeftOutline().IsDefault())
            name << wxT(", Left Outline");
        if (!style.GetTextBoxAttr().GetRightOutline().IsDefault())
            name << wxT(", Right Outline");
        if (!style.GetTextBoxAttr().GetTopOutline().IsDefault())
            name << wxT(", Top Outline");
        if (!style.GetTextBoxAttr().GetBottomOutline().IsDefault())
            name << wxT(", Bottom Outline");
    }

    if (style.GetTextBoxAttr().HasCornerRadius())
        name << wxT(", Corner Radius");

    if (style.GetTextBoxAttr().GetLeftPadding().IsValid() &&
        style.GetTextBoxAttr().GetRightPadding().IsValid() &&
        style.GetTextBoxAttr().GetTopPadding().IsValid() &&
        style.GetTextBoxAttr().GetBottomPadding().IsValid())
    {
        name << wxT(", All Padding");
    }
    else
    {
        if (style.GetTextBoxAttr().GetLeftPadding().IsValid())
            name << wxT(", Left Padding");
        if (style.GetTextBoxAttr().GetRightPadding().IsValid())
            name << wxT(", Right Padding");
        if (style.GetTextBoxAttr().GetTopPadding().IsValid())
            name << wxT(", Top Padding");
        if (style.GetTextBoxAttr().GetBottomPadding().IsValid())
            name << wxT(", Bottom Padding");
    }

    if (style.GetTextBoxAttr().GetLeftMargin().IsValid() &&
        style.GetTextBoxAttr().GetRightMargin().IsValid() &&
        style.GetTextBoxAttr().GetTopMargin().IsValid() &&
        style.GetTextBoxAttr().GetBottomMargin().IsValid())
    {
        name << wxT(", All Margins");
    }
    else
    {
        if (style.GetTextBoxAttr().GetLeftMargin().IsValid())
            name << wxT(", Left Margin");
        if (style.GetTextBoxAttr().GetRightMargin().IsValid())
            name << wxT(", Right Margin");
        if (style.GetTextBoxAttr().GetTopMargin().IsValid())
            name << wxT(", Top Margin");
        if (style.GetTextBoxAttr().GetBottomMargin().IsValid())
            name << wxT(", Bottom Margin");
    }

    if (style.HasBackgroundColour())
        name << wxT(", Background Colour");

    if (style.GetTextBoxAttr().HasVerticalAlignment())
        name << wxT(", Vertical Alignment");

    if (style.GetTextBoxAttr().HasFloatMode())
        name << wxT(", Float Mode");

    if (style.GetTextBoxAttr().HasCollapseBorders())
        name << wxT(", Collapse Borders");

    if (style.GetTextBoxAttr().HasClearMode())
        name << wxT(", Clear Mode");

    if (style.GetTextBoxAttr().HasWhitespaceMode())
        name << wxT(", Text Wrap Mode");

    if (style.GetTextBoxAttr().GetSize().IsValid())
        name << wxT(", Size");

    if (style.GetTextBoxAttr().GetMaxSize().IsValid())
        name << wxT(", Max Size");

    if (style.GetTextBoxAttr().GetMinSize().IsValid())
        name << wxT(", Min Size");

    if (style.GetTextBoxAttr().GetPosition().IsValid())
        name << wxT(", Position");

    if (name.Mid(0, 2) == wxT(", "))
        name = name.Mid(2);

    return name;
}

// Add some standard templates
void wxRichTextTableTemplateManager::AddStandardTemplates()
{
    wxArrayString sampleFourStrings;
    sampleFourStrings.Add(wxT("One"));
    sampleFourStrings.Add(wxT("Two"));
    sampleFourStrings.Add(wxT("Three"));
    sampleFourStrings.Add(wxT("Four"));

    wxArrayString sampleSixteenStrings;
    sampleSixteenStrings.Add(wxT(" "));
    sampleSixteenStrings.Add(wxT("Jan"));
    sampleSixteenStrings.Add(wxT("Feb"));
    sampleSixteenStrings.Add(wxT("Mar"));
    sampleSixteenStrings.Add(wxT("Mon"));
    sampleSixteenStrings.Add(wxT("1"));
    sampleSixteenStrings.Add(wxT("2"));
    sampleSixteenStrings.Add(wxT("3"));
    sampleSixteenStrings.Add(wxT("Tue"));
    sampleSixteenStrings.Add(wxT("4"));
    sampleSixteenStrings.Add(wxT("5"));
    sampleSixteenStrings.Add(wxT("6"));
    sampleSixteenStrings.Add(wxT("Wed"));
    sampleSixteenStrings.Add(wxT("7"));
    sampleSixteenStrings.Add(wxT("8"));
    sampleSixteenStrings.Add(wxT("9"));

    wxTextAttrDimensions padding;
    padding.GetLeft().SetValue(10, wxTEXT_ATTR_UNITS_TENTHS_MM);
    padding.GetTop().SetValue(10, wxTEXT_ATTR_UNITS_TENTHS_MM);
    padding.GetRight().SetValue(10, wxTEXT_ATTR_UNITS_TENTHS_MM);
    padding.GetBottom().SetValue(10, wxTEXT_ATTR_UNITS_TENTHS_MM);

    // Note that a border has to be at least 1pt to show up at all on iBooks.

    wxTextAttrBorders mediumBorder;
    mediumBorder.SetColour(*wxBLACK);
    mediumBorder.SetWidth(100, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
    mediumBorder.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);

    // Border for cells only, since only bottom and right borders are
    // specified since not all formats support collapsing (e.g. ODT).
    wxTextAttrBorders mediumBorderCells;
    mediumBorderCells.GetLeft().Reset();
    mediumBorderCells.GetTop().Reset();    
    
    {
        wxRichTextTableTemplate templ;
        templ.SetName(wxT("Plain"));
        templ.SetDescription(wxT("A plain table with no borders or cell divisions."));
        templ.SetSampleColCount(2);
        templ.SetSampleRowCount(2);

        templ.SetSampleText(sampleFourStrings);
        templ.GetTableAttr().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        wxRichTextAttr attr; // No box attributes
        wxRichTextTableTemplateCmd cmd(wxT("No border"));
        attr.GetTextBoxAttr().GetPadding() = padding;
        cmd.SetCellAttr(attr);
        cmd.SetAllColsRows(); // apply to all cells
        cmd.GetParagraphFormattingAttr().SetParagraphSpacingAfter(0);
        templ.AddCommand(cmd);

        AddTemplate(templ);
    }

    {
        wxRichTextTableTemplate templ;
        templ.SetName(wxT("Borders"));
        templ.SetDescription(wxT("A plain table with a border around it."));
        templ.SetSampleColCount(2);
        templ.SetSampleRowCount(2);

        templ.SetSampleText(sampleFourStrings);
        templ.GetTableAttr().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        wxRichTextAttr attr;
        attr.GetTextBoxAttr().GetPadding() = padding;
        attr.GetTextBoxAttr().GetBorder() = mediumBorder;

        wxRichTextTableTemplateCmd cmd(wxT("Table border"));
        cmd.SetCellAttr(attr);
        cmd.SetAllColsRows(); // apply to all cells
        cmd.GetParagraphFormattingAttr().SetParagraphSpacingAfter(0);
        templ.AddCommand(cmd);

        AddTemplate(templ);
    }

    {
        wxRichTextTableTemplate templ;
        templ.SetName(wxT("Grid"));
        templ.SetDescription(wxT("A black border and black divisions."));
        templ.SetSampleColCount(2);
        templ.SetSampleRowCount(2);

        templ.SetSampleText(sampleFourStrings);
        templ.GetTableAttr().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        // Black outline for individual cells
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
            attr.GetTextBoxAttr().GetBorder().SetColour(*wxBLACK);
            attr.GetTextBoxAttr().GetBorder().SetWidth(100, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);

            // Reset borders we don't want
            attr.GetTextBoxAttr().GetBorder().GetLeft().Reset();
            attr.GetTextBoxAttr().GetBorder().GetTop().Reset();

            attr.GetTextBoxAttr().GetPadding() = padding;

            wxRichTextTableTemplateCmd cmd(wxT("Cell outline"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows(); // apply to all cells
            cmd.SetBorderModeCells(); // apply border to individual cells
            cmd.GetParagraphFormattingAttr().SetParagraphSpacingAfter(0);
            templ.AddCommand(cmd);
        }

        // Overall border
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
            attr.GetTextBoxAttr().GetBorder().SetColour(*wxBLACK);
            attr.GetTextBoxAttr().GetBorder().SetWidth(100, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);

            wxRichTextTableTemplateCmd cmd(wxT("Table border"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows(); // apply to all cells
            cmd.SetBorderModeOutline(); // apply border to outline
            templ.AddCommand(cmd);
        }

        AddTemplate(templ);
    }

    {
        wxRichTextTableTemplate templ;
        templ.SetName(wxT("Blue Headers"));
        templ.SetDescription(wxT("Blue headers and black divisions."));
        templ.SetSampleColCount(4);
        templ.SetSampleRowCount(4);

        templ.SetSampleText(sampleSixteenStrings);
        templ.GetTableAttr().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        // Black outline for individual cells
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
            attr.GetTextBoxAttr().GetBorder().SetColour(*wxBLACK);
            attr.GetTextBoxAttr().GetBorder().SetWidth(100, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);

            // Reset borders we don't want
            attr.GetTextBoxAttr().GetBorder().GetLeft().Reset();
            attr.GetTextBoxAttr().GetBorder().GetTop().Reset();
            attr.GetTextBoxAttr().GetPadding() = padding;

            wxRichTextTableTemplateCmd cmd(wxT("Cell outline"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows(); // apply to all cells
            cmd.SetBorderModeCells(); // apply border to individual cells
            cmd.GetParagraphFormattingAttr().SetParagraphSpacingAfter(0);
            templ.AddCommand(cmd);
        }

        wxColour blueBackground(wxColour(153,204,255));

        // Blue background for top row
        {
            wxRichTextAttr attr;
            attr.SetBackgroundColour(blueBackground);

            wxRichTextTableTemplateCmd cmd(wxT("Top Row"));
            cmd.SetCellAttr(attr);
            cmd.SetTopRow();
            cmd.SetBorderModeCells();

            // White text
            cmd.GetParagraphFormattingAttr().SetTextColour(*wxWHITE);

            templ.AddCommand(cmd);
        }

        // Blue background for left column
        {
            wxRichTextAttr attr;
            attr.SetBackgroundColour(blueBackground);

            wxRichTextTableTemplateCmd cmd(wxT("Left Column"));
            cmd.SetCellAttr(attr);
            cmd.SetLeftColumn();
            cmd.SetBorderModeCells();

            // White text
            cmd.GetParagraphFormattingAttr().SetTextColour(*wxWHITE);

            templ.AddCommand(cmd);
        }

        // Overall border
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
            attr.GetTextBoxAttr().GetBorder().SetColour(*wxBLACK);
            attr.GetTextBoxAttr().GetBorder().SetWidth(100, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);

            wxRichTextTableTemplateCmd cmd(wxT("Table border"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows(); // apply to all cells
            cmd.SetBorderModeOutline(); // apply border to outline
            templ.AddCommand(cmd);
        }

        AddTemplate(templ);
    }

    {
        wxRichTextTableTemplate templ;
        templ.SetName(wxT("Blue Divisions"));
        templ.SetDescription(wxT("Blue divisions and no borders."));
        templ.SetSampleColCount(4);
        templ.SetSampleRowCount(4);

        templ.SetSampleText(sampleSixteenStrings);
        templ.GetTableAttr().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        wxColour blueDivisionColour(wxColour(153,204,255));

        wxTextAttrBorder blueDivision;
        blueDivision.SetColour(blueDivisionColour);
        blueDivision.SetWidth(300, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
        blueDivision.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);

        // Attributes for individual cells
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetPadding() = padding;

            wxRichTextTableTemplateCmd cmd(wxT("Cell Attributes"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows(); // apply to all cells
            cmd.SetBorderModeCells(); // apply border to individual cells
            cmd.GetParagraphFormattingAttr().SetParagraphSpacingAfter(0);
            templ.AddCommand(cmd);
        }

        // Top division
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetBorder().GetBottom() = blueDivision;

            wxRichTextTableTemplateCmd cmd(wxT("Top Division"));
            cmd.SetCellAttr(attr);
            cmd.SetTopRow();
            cmd.SetBorderModeCells();

            templ.AddCommand(cmd);
        }

        // Left division
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetBorder().GetRight() = blueDivision;

            wxRichTextTableTemplateCmd cmd(wxT("Left Division"));
            cmd.SetCellAttr(attr);
            cmd.SetLeftColumn();
            cmd.SetBorderModeCells();

            templ.AddCommand(cmd);
        }

        AddTemplate(templ);
    }

    {
        wxRichTextTableTemplate templ;
        templ.SetName(wxT("Grey Stripes"));
        templ.SetDescription(wxT("Grey stripes and no borders."));
        templ.SetSampleColCount(4);
        templ.SetSampleRowCount(4);

        templ.SetSampleText(sampleSixteenStrings);
        templ.GetTableAttr().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        // Attributes for individual cells
        {
            wxRichTextAttr attr;
            attr.GetTextBoxAttr().GetPadding() = padding;

            wxRichTextTableTemplateCmd cmd(wxT("Cell Attributes"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows(); // apply to all cells
            cmd.SetBorderModeCells(); // apply border to individual cells
            cmd.GetParagraphFormattingAttr().SetParagraphSpacingAfter(0);
            templ.AddCommand(cmd);
        }

        // Light grey stripes
        {
            wxRichTextAttr attr;
            attr.SetBackgroundColour(wxColour(240, 240, 240));

            wxRichTextTableTemplateCmd cmd(wxT("Odd stripes"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows();
            cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingOddRows);
            cmd.SetBorderModeCells();

            templ.AddCommand(cmd);
        }

        // Dark grey stripes
        {
            wxRichTextAttr attr;
            attr.SetBackgroundColour(wxColour(160, 160, 160));

            wxRichTextTableTemplateCmd cmd(wxT("Even stripes"));
            cmd.SetCellAttr(attr);
            cmd.SetAllColsRows();
            cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingEvenRows);
            cmd.SetBorderModeCells();
            cmd.GetParagraphFormattingAttr().SetTextColour(*wxWHITE);

            templ.AddCommand(cmd);
        }

        AddTemplate(templ);
    }

    GetTemplates().Sort();
}

#endif
    // wxUSE_RICHTEXT
