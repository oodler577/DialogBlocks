/////////////////////////////////////////////////////////////////////////////
// Name:        src/richtext/richtexttablepropertiesdialog.cpp
// Purpose:     A dialog for editing the properties of a table.
// Author:      Julian Smart
// Modified by: 
// Created:     21/09/2013 11:21:36
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

////@begin XPM images
////@end XPM images

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "wx/arrimpl.cpp"
#include "wx/sysopt.h"
#include "wx/richtext/richtexttablepropertiesdialog.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"

#include "wx/richtext/bitmaps/borders_none15x15.xpm"
#include "wx/richtext/bitmaps/borders_outline15x15.xpm"
#include "wx/richtext/bitmaps/borders_outline_horizontal15x15.xpm"
#include "wx/richtext/bitmaps/borders_all15x15.xpm"

// If bitmap bundle is available, use it to load scaled art
#define HAVE_BITMAPBUNDLE 1

#if HAVE_BITMAPBUNDLE
#include "../../include/uiutils/uiutils.h"
// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx
#endif

#include "../../include/uiutils/buttonsizer.h"
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

WX_DEFINE_OBJARRAY(wxRichTextTableColumnWidthDataArray);

void wxRichTextTableColumnWidthData::Copy(const wxRichTextTableColumnWidthData& data)
{
    m_valueCtrl = data.m_valueCtrl;
    m_unitsCtrl = data.m_unitsCtrl;
    m_width = data.m_width;
}

bool wxRichTextTableColumnWidthData::operator==(const wxRichTextTableColumnWidthData& data) const
{
    return (m_width == data.m_width);
}

void wxRichTextTablePropertiesData::Init()
{
    m_headerRows = 0;
    m_footerRows = 0;
    m_collapseBorders = false;
    m_wrapText = true;
    m_cellsAreHeaders = 0;
}

void wxRichTextTablePropertiesData::Copy(const wxRichTextTablePropertiesData& data)
{
    //m_name = data.m_name;
    //m_class = data.m_class;
    m_tableAttr = data.m_tableAttr;
    m_borderAttr = data.m_borderAttr;
    m_dividerAttr = data.m_dividerAttr;
    m_cellPadding = data.m_cellPadding;
    m_collapseBorders = data.m_collapseBorders;
    m_wrapText = data.m_wrapText;
    m_columnWidths = data.m_columnWidths;
    m_selectedBlock = data.m_selectedBlock;
    m_backgroundColour = data.m_backgroundColour;
    m_headerRows = data.m_headerRows;
    m_footerRows = data.m_footerRows;
    m_title = data.m_title;
    m_description = data.m_description;
    m_notes = data.m_notes;
    m_cellsAreHeaders = data.m_cellsAreHeaders;
}

bool wxRichTextTablePropertiesData::operator==(const wxRichTextTablePropertiesData& data) const
{
    if (m_columnWidths.GetCount() != data.m_columnWidths.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_columnWidths.GetCount(); i++)
        if (!(m_columnWidths[i] == data.m_columnWidths[i]))
            return false;

    return (
        //m_name == data.m_name &&
        //m_class == data.m_class &&
        m_tableAttr == data.m_tableAttr &&
        m_borderAttr == data.m_borderAttr &&
        m_dividerAttr == data.m_dividerAttr &&
        m_cellPadding == data.m_cellPadding &&
        m_collapseBorders == data.m_collapseBorders &&
        m_wrapText == data.m_wrapText &&
        m_headerRows == data.m_headerRows &&
        m_footerRows == data.m_footerRows &&
        m_backgroundColour == data.m_backgroundColour &&
        m_title == data.m_title &&
        m_description == data.m_description &&
        m_notes == data.m_notes &&
        m_cellsAreHeaders == data.m_cellsAreHeaders
    );
}

bool wxRichTextTablePropertiesData::GatherBorder(bool initialValue, wxTextAttrBorder& dest, const wxTextAttrBorder& source)
{
    if (!initialValue && !(source == dest))
    {
        // Clash: make it indeterminate. When we apply an indetermine border back to the
        // table, we'll simply ignore it and leave what's already there, which is different
        // from saying there's no border - see below.
        dest = wxTextAttrBorder();
        return false;
    }
    else
    {
        dest = source;

        if (!dest.IsValid())
        {
            // If the border is absent, then we mark this as having 'definitely no border' style,
            // i.e. REMOVE this border when we apply it back to the table.
            dest.SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);
            dest.SetWidth(0, wxTEXT_ATTR_UNITS_PIXELS);
        }
        return true;
    }
}

// Returns a border that's valid, if any. Gives priority to the first.
wxTextAttrBorder wxRichTextTablePropertiesData::ChooseBorderFromAdjacentCells(const wxTextAttrBorder& border1, const wxTextAttrBorder& border2)
{
    if (border1.IsValid())
        return border1;
    else
        return border2;
}

bool wxRichTextTablePropertiesData::Get(wxRichTextTable* table, const wxRichTextTableBlock& block)
{
    m_selectedBlock = block;
    //m_name = table->GetProperties().GetPropertyString(wxT("Id"));
    //m_class = table->GetProperties().GetPropertyString(wxT("Class"));
    m_title = table->GetProperties().GetPropertyString(wxT("TableTitle"));
    m_description = table->GetProperties().GetPropertyString(wxT("Description"));
    m_notes = table->GetProperties().GetPropertyString(wxT("Notes"));
    if (table->GetProperties().HasProperty(wxT("HeaderRows")))
        m_headerRows = (int) table->GetProperties().GetPropertyLong(wxT("HeaderRows"));
    if (table->GetProperties().HasProperty(wxT("FooterRows")))
        m_footerRows = (int) table->GetProperties().GetPropertyLong(wxT("FooterRows"));
        
    m_tableAttr = table->GetAttributes();
    m_collapseBorders = table->GetAttributes().GetTextBoxAttr().HasCollapseBorders() && (table->GetAttributes().GetTextBoxAttr().GetCollapseBorders() == wxTEXT_BOX_ATTR_COLLAPSE_FULL);

    // *** COLUMNS
    // These are initialized by the Columns page, during creation of the column width sizers.

    // *** BORDERS

    // Distil the borders and dividers into six border objects
    
    int row, col;

    // Top
    bool started = false;
    for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
    {
        wxRichTextCell* cell = table->GetCell(m_selectedBlock.RowStart(), col);
        wxTextAttrBorder sourceBorder = cell->GetAttributes().GetTextBoxAttr().GetBorder().GetTop();

        if (m_selectedBlock.RowStart() > 0 && table->GetCell(m_selectedBlock.RowStart()-1, col)->IsShown())
            sourceBorder = ChooseBorderFromAdjacentCells(sourceBorder, table->GetCell(m_selectedBlock.RowStart()-1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom());

        if (cell->IsShown())
        {
            if (!GatherBorder(!started, m_borderAttr.GetTextBoxAttr().GetBorder().GetTop(), sourceBorder))
                break;
            started = true;
        }
    }

    // Bottom
    started = false;
    for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
    {
        wxRichTextCell* cell = table->GetCell(m_selectedBlock.RowEnd(), col);
        wxTextAttrBorder sourceBorder = cell->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom();

        if (m_selectedBlock.RowEnd() < (table->GetRowCount()-1) && table->GetCell(m_selectedBlock.RowStart()+1, col)->IsShown())
            sourceBorder = ChooseBorderFromAdjacentCells(sourceBorder, table->GetCell(m_selectedBlock.RowStart()+1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetTop());

        if (cell->IsShown())
        {
            if (!GatherBorder(!started, m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom(), sourceBorder))
                break;
            started = true;
        }
    }

    // Left
    started = false;
    for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
    {
        wxRichTextCell* cell = table->GetCell(row, m_selectedBlock.ColStart());
        wxTextAttrBorder sourceBorder = cell->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft();

        if (m_selectedBlock.ColStart() > 0 && table->GetCell(row, m_selectedBlock.ColStart()-1)->IsShown())
            sourceBorder = ChooseBorderFromAdjacentCells(sourceBorder, table->GetCell(row, m_selectedBlock.ColStart()-1)->GetAttributes().GetTextBoxAttr().GetBorder().GetRight());

        if (cell->IsShown())
        {
            if (!GatherBorder(!started, m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft(), sourceBorder))
                break;
            started = true;
        }
    }

    // Right
    started = false;
    for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
    {
        wxRichTextCell* cell = table->GetCell(row, m_selectedBlock.ColEnd());
        wxTextAttrBorder sourceBorder = cell->GetAttributes().GetTextBoxAttr().GetBorder().GetRight();

        if (m_selectedBlock.ColEnd() < (table->GetColumnCount()-1) && table->GetCell(row, m_selectedBlock.ColEnd()+1)->IsShown())
            sourceBorder = ChooseBorderFromAdjacentCells(sourceBorder, table->GetCell(row, m_selectedBlock.ColStart()+1)->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft());

        if (cell->IsShown())
        {
            if (!GatherBorder(!started, m_borderAttr.GetTextBoxAttr().GetBorder().GetRight(), sourceBorder))
                break;
            started = true;
        }
    }

    // Vertical and horizontal dividers
    bool startedVertical = false, startedHorizontal = false, stopVertical = false, stopHorizontal = false;
    for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
    {
        for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
        {
            wxRichTextCell* cell = table->GetCell(row, col);

            // Vertical
            if (col != m_selectedBlock.ColEnd() && !stopVertical)
            {
                wxTextAttrBorder sourceBorder = cell->GetAttributes().GetTextBoxAttr().GetBorder().GetRight();

                if (col < (table->GetColumnCount()-1) && table->GetCell(row, col+1)->IsShown())
                    sourceBorder = ChooseBorderFromAdjacentCells(sourceBorder, table->GetCell(row, col+1)->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft());

                if (cell->IsShown())
                {
                    // We're using the left border to store divider borders
                    if (!GatherBorder(!startedVertical, m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft(), sourceBorder))
                        stopVertical = true;
                    startedVertical = true;
                }
            }

            // Horizontal
            if (row != m_selectedBlock.RowEnd() && !stopHorizontal)
            {
                wxTextAttrBorder sourceBorder = cell->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom();

                if (row < (table->GetRowCount()-1) && table->GetCell(row+1, col)->IsShown())
                    sourceBorder = ChooseBorderFromAdjacentCells(sourceBorder, table->GetCell(row+1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetTop());

                if (cell->IsShown())
                {
                    // We're using the left border to store divider borders
                    if (!GatherBorder(!startedHorizontal, m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop(), sourceBorder))
                        stopHorizontal = true;
                    startedHorizontal = true;
                }
            }
        }
    }

    // *** CELL PADDING

    // Use the first cell in our block to initialize the padding.
    wxRichTextCell* cell = table->GetCell(m_selectedBlock.RowStart(), m_selectedBlock.ColEnd());
    if (cell)
    {
        if (cell->GetAttributes().GetTextBoxAttr().GetPadding().GetLeft().IsValid())
            m_cellPadding.GetLeft() = cell->GetAttributes().GetTextBoxAttr().GetPadding().GetLeft();
        else
            m_cellPadding.GetLeft().SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
        if (cell->GetAttributes().GetTextBoxAttr().GetPadding().GetTop().IsValid())
            m_cellPadding.GetTop() = cell->GetAttributes().GetTextBoxAttr().GetPadding().GetTop();
        else
            m_cellPadding.GetTop().SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
        if (cell->GetAttributes().GetTextBoxAttr().GetPadding().GetRight().IsValid())
            m_cellPadding.GetRight() = cell->GetAttributes().GetTextBoxAttr().GetPadding().GetRight();
        else
            m_cellPadding.GetRight().SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
        if (cell->GetAttributes().GetTextBoxAttr().GetPadding().GetBottom().IsValid())
            m_cellPadding.GetBottom() = cell->GetAttributes().GetTextBoxAttr().GetPadding().GetBottom();
        else
            m_cellPadding.GetBottom().SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
    }

    // *** BACKGROUND COLOUR

    if (cell)
    {
        if (cell->GetAttributes().HasBackgroundColour())
            m_backgroundColour = cell->GetAttributes().GetBackgroundColour();
        else
            m_backgroundColour = *wxWHITE;
    }
    
    // *** TEXT WRAPPING
    
    if (cell)
    {
        if (cell->GetAttributes().GetTextBoxAttr().HasWhitespaceMode() && (cell->GetAttributes().GetTextBoxAttr().GetWhitespaceMode() == wxTEXT_BOX_ATTR_WHITESPACE_NO_WRAP))
            m_wrapText = false;
    }

    // *** CELLS ARE HEADERS
    m_cellsAreHeaders = 2;

    int cellCount = 0;
    int cellCountHeaders = 0;

    for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
    {
        for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
        {
            wxRichTextCell* cell = table->GetCell(row, col);
            if (cell->GetProperties().HasProperty(wxT("CellHeader")) && cell->GetProperties().GetPropertyBool(wxT("CellHeader")))
                cellCountHeaders ++;

            cellCount ++;
        }
    }

    if (cellCount > 0 && (cellCountHeaders == cellCount))
        m_cellsAreHeaders = 1;
    else if (cellCount > 0 && (cellCountHeaders == 0))
        m_cellsAreHeaders = 0;
    else
        m_cellsAreHeaders = 2;

    return true;
}

bool wxRichTextTablePropertiesData::Set(wxRichTextTable* table, const wxRichTextTablePropertiesData& originalData)
{
    //table->GetProperties().SetProperty(wxT("Id"), m_name);
    //table->GetProperties().SetProperty(wxT("Class"), m_class);
    table->GetProperties().SetProperty(wxT("TableTitle"), m_title);
    table->GetProperties().SetProperty(wxT("Description"), m_description);
    table->GetProperties().SetProperty(wxT("Notes"), m_notes);

    if (m_headerRows != originalData.m_headerRows)
        table->GetProperties().SetProperty(wxT("HeaderRows"), (long) m_headerRows);
        
    if (m_footerRows != originalData.m_footerRows)
        table->GetProperties().SetProperty(wxT("FooterRows"), (long) m_footerRows);

    table->GetAttributes() = m_tableAttr;
    table->GetAttributes().GetTextBoxAttr().SetCollapseBorders(m_collapseBorders ? wxTEXT_BOX_ATTR_COLLAPSE_FULL : wxTEXT_BOX_ATTR_COLLAPSE_NONE);

    // *** COLUMNS

    size_t i;
    for (i = 0; i < m_columnWidths.GetCount(); i++)
    {
        const wxRichTextTableColumnWidthData& data = m_columnWidths[i];

        if (data.m_width.IsValid())
        {
            int row;
            for (row = 0; row < table->GetRowCount(); row ++)
            {
                wxRichTextCell* cell = table->GetCell(row, i);
                if (cell)
                {
                    if (data.m_width.GetValue() == 0)
                        cell->GetAttributes().GetTextBoxAttr().GetWidth() = wxTextAttrDimension();
                    else
                        cell->GetAttributes().GetTextBoxAttr().GetWidth() = data.m_width;
                }
            }
        }
    }

    // *** BORDERS

    if (!(m_borderAttr == originalData.m_borderAttr))
    {
        int row, col;

        // Top
        for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
        {
            wxRichTextCell* cell = table->GetCell(m_selectedBlock.RowStart(), col);
            
            wxTextAttrBorder border = m_borderAttr.GetTextBoxAttr().GetBorder().GetTop();
            if (!border.IsValid())
            {
                // Leave existing
            }
            else
            {
                // wxTEXT_BOX_ATTR_BORDER_NONE is our way of saying, explicitly remove this border.
                if (border.HasStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                    border = wxTextAttrBorder();

                cell->GetAttributes().GetTextBoxAttr().GetBorder().GetTop() = border;

                // Remove any potentially clashing border in the adjacent cell
                if (m_selectedBlock.RowStart() > 0 && table->GetCell(m_selectedBlock.RowStart()-1, col)->IsShown())
                    table->GetCell(m_selectedBlock.RowStart()-1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom() = wxTextAttrBorder();
            }
        }

        // Bottom
        for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
        {
            wxRichTextCell* cell = table->GetCell(m_selectedBlock.RowEnd(), col);
            
            wxTextAttrBorder border = m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom();
            if (!border.IsValid())
            {
                // Leave existing
            }
            else
            {
                // wxTEXT_BOX_ATTR_BORDER_NONE is our way of saying, explicitly remove this border.
                if (border.HasStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                    border = wxTextAttrBorder();

                cell->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom() = border;

                // Remove any potentially clashing border in the adjacent cell
                if (m_selectedBlock.RowEnd() < (table->GetRowCount()-1) && table->GetCell(m_selectedBlock.RowEnd()+1, col)->IsShown())
                    table->GetCell(m_selectedBlock.RowEnd()+1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetTop() = wxTextAttrBorder();
            }
        }

        // Left
        for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
        {
            wxRichTextCell* cell = table->GetCell(row, m_selectedBlock.ColStart());
            
            wxTextAttrBorder border = m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft();
            if (!border.IsValid())
            {
                // Leave existing
            }
            else
            {
                // wxTEXT_BOX_ATTR_BORDER_NONE is our way of saying, explicitly remove this border.
                if (border.HasStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                    border = wxTextAttrBorder();

                cell->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft() = border;

                // Remove any potentially clashing border in the adjacent cell
                if (m_selectedBlock.ColStart() > 0 && table->GetCell(row, m_selectedBlock.ColStart()-1)->IsShown())
                    table->GetCell(row, m_selectedBlock.ColStart()-1)->GetAttributes().GetTextBoxAttr().GetBorder().GetRight() = wxTextAttrBorder();
            }
        }

        // Right
        for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
        {
            wxRichTextCell* cell = table->GetCell(row, m_selectedBlock.ColEnd());
            
            wxTextAttrBorder border = m_borderAttr.GetTextBoxAttr().GetBorder().GetRight();
            if (!border.IsValid())
            {
                // Leave existing
            }
            else
            {
                // wxTEXT_BOX_ATTR_BORDER_NONE is our way of saying, explicitly remove this border.
                if (border.HasStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                    border = wxTextAttrBorder();

                cell->GetAttributes().GetTextBoxAttr().GetBorder().GetRight() = border;

                // Remove any potentially clashing border in the adjacent cell
                if (m_selectedBlock.ColEnd() < (table->GetColumnCount()-1) && table->GetCell(row, m_selectedBlock.ColEnd()+1)->IsShown())
                    table->GetCell(row, m_selectedBlock.ColEnd()+1)->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft() = wxTextAttrBorder();
            }
        }
    }

    // Set the dividers
    if (!(m_dividerAttr == originalData.m_dividerAttr))
    {
        int row, col;

        for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
        {
            for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
            {
                wxRichTextCell* cell = table->GetCell(row, col);

                // Vertical
                if (col != m_selectedBlock.ColEnd())
                {
                    wxTextAttrBorder border = m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft();
                    if (!border.IsValid())
                    {
                        // Leave existing
                    }
                    else
                    {
                        // wxTEXT_BOX_ATTR_BORDER_NONE is our way of saying, explicitly remove this border.
                        if (border.HasStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                            border = wxTextAttrBorder();

                        cell->GetAttributes().GetTextBoxAttr().GetBorder().GetRight() = border;

                        // Remove any potentially clashing border in the adjacent cell
                        if (col < (table->GetColumnCount()-1) && table->GetCell(row, col+1)->IsShown())
                            table->GetCell(row, col+1)->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft() = wxTextAttrBorder();
                    }
                }

                // Horizontal
                if (row != m_selectedBlock.RowEnd())
                {
                    wxTextAttrBorder border = m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop();
                    if (!border.IsValid())
                    {
                        // Leave existing
                    }
                    else
                    {
                        // wxTEXT_BOX_ATTR_BORDER_NONE is our way of saying, explicitly remove this border.
                        if (border.HasStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                            border = wxTextAttrBorder();

                        cell->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom() = border;

                        // Remove any potentially clashing border in the adjacent cell
                        if (row < (table->GetRowCount()-1) && table->GetCell(row+1, col)->IsShown())
                            table->GetCell(row+1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetTop() = wxTextAttrBorder();
                    }
                }
            }
        }
    }

    // *** CELL PADDING

    if (!(m_cellPadding == originalData.m_cellPadding))
    {
        int row, col;
        for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
        {
            for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
            {
                wxRichTextCell* cell = table->GetCell(row, col);
                cell->GetAttributes().GetTextBoxAttr().GetPadding() = m_cellPadding;
            }
        }
    }

    // *** BACKGROUND COLOUR
    
    if (!(m_backgroundColour == originalData.m_backgroundColour))
    {
        int row, col;
        for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
        {
            for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
            {
                wxRichTextCell* cell = table->GetCell(row, col);
                cell->GetAttributes().SetBackgroundColour(m_backgroundColour);
                if (!m_backgroundColour.Ok())
                    cell->GetAttributes().RemoveFlag(wxTEXT_ATTR_BACKGROUND_COLOUR);
            }
        }
    }

    // *** TEXT WRAPPING
    
    if (!(m_wrapText == originalData.m_wrapText))
    {
        int row, col;
        for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
        {
            for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
            {
                wxRichTextCell* cell = table->GetCell(row, col);
                if (m_wrapText)
                {
                    cell->GetAttributes().GetTextBoxAttr().SetWhitespaceMode(wxTEXT_BOX_ATTR_WHITESPACE_NONE);
                    cell->GetAttributes().GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_WHITESPACE);
                }
                else
                    cell->GetAttributes().GetTextBoxAttr().SetWhitespaceMode(wxTEXT_BOX_ATTR_WHITESPACE_NO_WRAP);
            }
        }
    }

    // *** CELLS ARE HEADERS
    int row, col;
    if (originalData.m_cellsAreHeaders != m_cellsAreHeaders && m_cellsAreHeaders != 2)
    {
        for (row = m_selectedBlock.RowStart(); row <= m_selectedBlock.RowEnd(); row++)
        {
            for (col = m_selectedBlock.ColStart(); col <= m_selectedBlock.ColEnd(); col++)
            {
                wxRichTextCell* cell = table->GetCell(row, col);
                cell->GetProperties().SetProperty(wxT("CellHeader"), (m_cellsAreHeaders == 1));
            }
        }
    }

    return true;
}

BEGIN_EVENT_TABLE(wxRichTextTableBorderPreviewCtrl, wxWindow)
    EVT_PAINT(wxRichTextTableBorderPreviewCtrl::OnPaint)
    EVT_SIZE(wxRichTextTableBorderPreviewCtrl::OnSize)
    EVT_LEFT_DOWN(wxRichTextTableBorderPreviewCtrl::OnLeftClick)
    EVT_RIGHT_DOWN(wxRichTextTableBorderPreviewCtrl::OnRightClick)
END_EVENT_TABLE()

wxRichTextTableBorderPreviewCtrl::wxRichTextTableBorderPreviewCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style)
{
    if ((style & wxBORDER_MASK) == wxBORDER_DEFAULT)
        style |= wxBORDER_THEME;

    wxRichTextTableBorderPreviewCtrl::Create(parent, id, pos, sz, style);
    SetBackgroundColour(*wxWHITE);

    UpdateControl();
}

// Make sure the control will reflect the settings, and refresh.
void wxRichTextTableBorderPreviewCtrl::UpdateControl()
{
    wxSize clientSize = GetClientSize();
    int border = 10;
    m_boxRect = wxRect(border, border, clientSize.x - 2*border, clientSize.y - 2*border);

    m_currentBorderAttr.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
    m_currentBorderAttr.SetWidth(1, wxTEXT_ATTR_UNITS_PIXELS);
    m_currentBorderAttr.SetColour(*wxBLACK);

    UpdateRenderedAttributes();
    CreateSensitiveRects();
    Refresh();
}

void wxRichTextTableBorderPreviewCtrl::OnSize(wxSizeEvent& WXUNUSED(event))
{
    UpdateControl();
}

void wxRichTextTableBorderPreviewCtrl::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    if (m_boxRect.width == 0)
        return;

    // Draw a representation for the cell backgrounds first
    int cellMargin = 5;
    wxColour cellBackground(200, 200, 200);
    wxBrush brush(cellBackground);
    dc.SetBrush(brush);
    dc.SetPen(*wxTRANSPARENT_PEN);

    // Top-left
    dc.DrawRectangle(m_boxRect.x + cellMargin, m_boxRect.y + cellMargin, m_boxRect.width/2 - 2*cellMargin, m_boxRect.height/2 - 2*cellMargin);
    // Top-right
    dc.DrawRectangle(m_boxRect.x + m_boxRect.width/2 + cellMargin, m_boxRect.y + cellMargin, m_boxRect.width/2 - 2*cellMargin, m_boxRect.height/2 - 2*cellMargin);
    // Bottom-left
    dc.DrawRectangle(m_boxRect.x + cellMargin, m_boxRect.y + m_boxRect.height/2 + cellMargin, m_boxRect.width/2 - 2*cellMargin, m_boxRect.height/2 - 2*cellMargin);
    // Bottom-right
    dc.DrawRectangle(m_boxRect.x + m_boxRect.width/2 + cellMargin, m_boxRect.y + m_boxRect.height/2 + cellMargin, m_boxRect.width/2 - 2*cellMargin, m_boxRect.height/2 - 2*cellMargin);

    wxTextAttrDimensionConverter converter(dc);

    // Draw the dividers next
    wxTextAttrBorders horizontalDivider;
    horizontalDivider.m_top = m_renderedDividerAttr.GetTextBoxAttr().GetBorder().m_top;
    wxRect horizontalDividerRect(m_boxRect.x, m_boxRect.y + m_boxRect.height/2, m_boxRect.width, m_boxRect.height/2);
    if (horizontalDivider.m_top.HasWidth())
    {
        int pixels = converter.GetPixels(horizontalDivider.m_top.GetWidth());
        horizontalDividerRect.y -= pixels/2;
    }

    wxTextAttrBorders verticalDivider;
    verticalDivider.m_left = m_renderedDividerAttr.GetTextBoxAttr().GetBorder().m_left;
    wxRect verticalDividerRect(m_boxRect.x + m_boxRect.width/2, m_boxRect.y, m_boxRect.width/2, m_boxRect.height);
    if (verticalDivider.m_left.HasWidth())
    {
        int pixels = converter.GetPixels(verticalDivider.m_left.GetWidth());
        verticalDividerRect.x -= pixels/2;
    }

    wxRichTextAttr attr;
    wxRichTextObject::DrawBorder(dc, NULL, attr, horizontalDivider, horizontalDividerRect);
    wxRichTextObject::DrawBorder(dc, NULL, attr, verticalDivider, verticalDividerRect);

    // Finally, draw the overall border
    wxRichTextObject::DrawBorder(dc, NULL, attr, m_renderedBorderAttr.GetTextBoxAttr().GetBorder(), m_boxRect);
}

void wxRichTextTableBorderPreviewCtrl::ProcessClick(const wxPoint& pos, const wxMouseEvent& mouseEvent)
{
    bool applyCurrentStyle = mouseEvent.CmdDown() || mouseEvent.RightDown();
    bool setCurrentStyle = !applyCurrentStyle && mouseEvent.ShiftDown();
    int intArg = -1;

    int hit = HitTest(pos);
    if (hit != -1)
    {
        wxTextAttrBorder* border = GetBorder(hit);
        if (border)
        {
            if (applyCurrentStyle)
            {
                //if (border->HasStyle() && border->GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
                {
                    (*border) = m_currentBorderAttr;
                }
            }
            else if (setCurrentStyle)
            {
                // Pass the current border number to the calling code in order to
                // get it to set the controls to the border's attributes
                if (border->HasStyle() && border->GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
                {
                    intArg = hit;
                }
            }
            else
            {
                // Cycle: on -> off -> indeterminate -> on
                if (!border->HasStyle()) // indeterminate
                {
                    (*border) = m_currentBorderAttr;
                }
                else if (border->HasStyle() && border->GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
                {
                    // This means 'off' (will be explicitly removed when we apply to the table)
                    border->SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);
                    border->SetWidth(0, wxTEXT_ATTR_UNITS_PIXELS);
                }
                else if (border->HasStyle() && border->GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                {
                    // Make indeterminate (will not be applied to the table)
                    (*border) = wxTextAttrBorder();
                }
                else
                {
                    // Should not reach here
                    wxASSERT(false);
                }
            }

            UpdateControl();

            // Send an event to the parent
            wxCommandEvent event(wxEVT_COMMAND_BUTTON_CLICKED, GetId());
            event.SetEventObject(this);
            event.SetInt(intArg);

#if wxCHECK_VERSION(2,9,0)
            ProcessWindowEvent(event);
#else
            GetEventHandler()->ProcessEvent(event);
#endif
        }
    }
}

void wxRichTextTableBorderPreviewCtrl::OnLeftClick(wxMouseEvent& event)
{
    ProcessClick(event.GetPosition(), event);
}

void wxRichTextTableBorderPreviewCtrl::OnRightClick(wxMouseEvent& event)
{
    ProcessClick(event.GetPosition(), event);
}

// Update the attributes for actual drawing, from original attributes
// plus application of a suitable representation for indeterminate borders
void wxRichTextTableBorderPreviewCtrl::UpdateRenderedAttributes()
{
    m_renderedBorderAttr = m_borderAttr;
    m_renderedDividerAttr = m_dividerAttr;

    wxTextAttrBorder indeterminate;
    indeterminate.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
    indeterminate.SetWidth(4, wxTEXT_ATTR_UNITS_PIXELS);
    indeterminate.SetColour(wxColour(200, 200, 200));

    if (!m_renderedBorderAttr.GetTextBoxAttr().GetLeftBorder().HasStyle())
        m_renderedBorderAttr.GetTextBoxAttr().GetLeftBorder() = indeterminate;

    if (!m_renderedBorderAttr.GetTextBoxAttr().GetTopBorder().HasStyle())
        m_renderedBorderAttr.GetTextBoxAttr().GetTopBorder() = indeterminate;

    if (!m_renderedBorderAttr.GetTextBoxAttr().GetRightBorder().HasStyle())
        m_renderedBorderAttr.GetTextBoxAttr().GetRightBorder() = indeterminate;

    if (!m_renderedBorderAttr.GetTextBoxAttr().GetBottomBorder().HasStyle())
        m_renderedBorderAttr.GetTextBoxAttr().GetBottomBorder() = indeterminate;

    if (!m_renderedDividerAttr.GetTextBoxAttr().GetLeftBorder().HasStyle())
        m_renderedDividerAttr.GetTextBoxAttr().GetLeftBorder() = indeterminate;

    if (!m_renderedDividerAttr.GetTextBoxAttr().GetTopBorder().HasStyle())
        m_renderedDividerAttr.GetTextBoxAttr().GetTopBorder() = indeterminate;
}

// Gets a pointer to the border for a given identifier
wxTextAttrBorder* wxRichTextTableBorderPreviewCtrl::GetBorder(int id)
{
    if (id == 0)
        return & m_borderAttr.GetTextBoxAttr().GetBorder().m_top;
    else if (id == 1)
        return & m_borderAttr.GetTextBoxAttr().GetBorder().m_right;
    else if (id == 2)
        return & m_borderAttr.GetTextBoxAttr().GetBorder().m_bottom;
    else if (id == 3)
        return & m_borderAttr.GetTextBoxAttr().GetBorder().m_left;
    else if (id == 4)
        return & m_dividerAttr.GetTextBoxAttr().GetBorder().m_top;
    else if (id == 5)
        return & m_dividerAttr.GetTextBoxAttr().GetBorder().m_left;

    return NULL;
}

// Creates the mouse-sensitive rectangle array
void wxRichTextTableBorderPreviewCtrl::CreateSensitiveRects()
{
    int tolerance = 6;

    // Top
    m_sensitiveRects.Add(wxRect(m_boxRect.x, m_boxRect.y - tolerance, m_boxRect.width, tolerance*2));

    // Right
    m_sensitiveRects.Add(wxRect(m_boxRect.x + m_boxRect.width - tolerance, m_boxRect.y, tolerance*2, m_boxRect.height));

    // Bottom
    m_sensitiveRects.Add(wxRect(m_boxRect.x, m_boxRect.y + m_boxRect.height - tolerance, m_boxRect.width, tolerance*2));

    // Left
    m_sensitiveRects.Add(wxRect(m_boxRect.x - tolerance, m_boxRect.y, tolerance*2, m_boxRect.height));

    // Horizontal
    m_sensitiveRects.Add(wxRect(m_boxRect.x, m_boxRect.y + m_boxRect.height/2 - tolerance, m_boxRect.width, tolerance*2));

    // Vertical
    m_sensitiveRects.Add(wxRect(m_boxRect.x + m_boxRect.width/2 - tolerance, m_boxRect.y, tolerance*2, m_boxRect.height));
}

// Hit-testing. 0: top, 1: right, 2: bottom, 3: left, 4: horizontal, 5: vertical, -1, none.
int wxRichTextTableBorderPreviewCtrl::HitTest(const wxPoint& pt) const
{
    size_t i;
    for (i = 0; i < m_sensitiveRects.GetCount(); i++)
    {
        if (m_sensitiveRects[i].Contains(pt))
            return (int) i;
    }
    return -1;
}

/*!
 * wxRichTextTablePropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesDialog, wxDialog )

IMPLEMENT_HELP_PROVISION( wxRichTextTablePropertiesDialog )

bool wxRichTextTablePropertiesDialog::sm_showToolTips = false;
bool wxRichTextTablePropertiesDialog::sm_showBordersPageTip = true;
bool wxRichTextTablePropertiesDialog::sm_showHeaderFooterControls = true;
int wxRichTextTablePropertiesDialog::sm_pageSelection = 0;

/*!
 * wxRichTextTablePropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesDialog, wxDialog )

////@begin wxRichTextTablePropertiesDialog event table entries
    EVT_NOTEBOOK_PAGE_CHANGED( ID_RICHTEXTTABLEPROPERTIESDIALOG_NOTEBOOK, wxRichTextTablePropertiesDialog::OnRichtexttablepropertiesdialogNotebookPageChanged )
    EVT_BUTTON( wxID_HELP, wxRichTextTablePropertiesDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextTablePropertiesDialog::OnHelpUpdate )
////@end wxRichTextTablePropertiesDialog event table entries

END_EVENT_TABLE()

wxRichTextTablePropertiesPageFactory* wxRichTextTablePropertiesDialog::sm_pageFactory = NULL;

/*!
 * wxRichTextTablePropertiesDialog constructors
 */

wxRichTextTablePropertiesDialog::wxRichTextTablePropertiesDialog()
{
    Init();
}

wxRichTextTablePropertiesDialog::wxRichTextTablePropertiesDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wxRichTextTablePropertiesDialog creator
 */

bool wxRichTextTablePropertiesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_ignoreEvents = true;

////@begin wxRichTextTablePropertiesDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextTablePropertiesDialog creation

    if (sm_pageSelection >= 0 && sm_pageSelection < (int) m_pageNotebook->GetPageCount())
    {
        m_pageNotebook->SetSelection(sm_pageSelection);
    }
    
    m_ignoreEvents = false;

    return true;
}


/*!
 * wxRichTextTablePropertiesDialog destructor
 */

wxRichTextTablePropertiesDialog::~wxRichTextTablePropertiesDialog()
{
////@begin wxRichTextTablePropertiesDialog destruction
////@end wxRichTextTablePropertiesDialog destruction
}

// Sets the page factory
void wxRichTextTablePropertiesDialog::SetPropertiesPageFactory(wxRichTextTablePropertiesPageFactory* factory)
{
    if (sm_pageFactory && sm_pageFactory != factory)
        delete sm_pageFactory;
    sm_pageFactory = factory;
}    

/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesDialog::Init()
{
    m_editable = true;
    m_ignoreEvents = false;
    m_table = NULL;

////@begin wxRichTextTablePropertiesDialog member initialisation
    m_pageNotebook = NULL;
    m_tablePage = NULL;
    m_columnsPage = NULL;
    m_bordersPage = NULL;
    m_spacingPage = NULL;
    m_backgroundPage = NULL;
    m_descriptionPage = NULL;
#if defined(__NONE__)
    m_advancedPage = NULL;
#endif
////@end wxRichTextTablePropertiesDialog member initialisation
}

// Returns this dialog given a child page
wxRichTextTablePropertiesDialog* wxRichTextTablePropertiesDialog::Get(wxWindow* child)
{
    wxWindow* p = child->GetParent();
    while (p)
    {
        wxRichTextTablePropertiesDialog* d = wxDynamicCast(p, wxRichTextTablePropertiesDialog);
        if (d)
            return d;
        p = p->GetParent();
    }
    return NULL;
}

/*!
 * Control creation for wxRichTextTablePropertiesDialog
 */

void wxRichTextTablePropertiesDialog::CreateControls()
{    
#if defined(__WXMAC__)
    if (wxSystemOptions::HasOption(wxT("WindowVariant")))
        SetWindowVariant((wxWindowVariant) wxSystemOptions::GetOptionInt(wxT("WindowVariant")));
    else
        SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

////@begin wxRichTextTablePropertiesDialog content construction
    wxRichTextTablePropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_pageNotebook = new wxNotebook( itemDialog1, ID_RICHTEXTTABLEPROPERTIESDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    m_tablePage = new wxRichTextTablePropertiesTablePage( m_pageNotebook, wxRichTextTablePropertiesTablePage::ID_RICHTEXTTABLEPROPERTIESDIALOG_TABLE_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_pageNotebook->AddPage(m_tablePage, _("Table"));

    m_columnsPage = new wxRichTextTablePropertiesColumnsPage( m_pageNotebook, wxRichTextTablePropertiesColumnsPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_COLUMNS_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_pageNotebook->AddPage(m_columnsPage, _("Columns"));

    m_bordersPage = new wxRichTextTablePropertiesBordersPage( m_pageNotebook, wxRichTextTablePropertiesBordersPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_pageNotebook->AddPage(m_bordersPage, _("Borders"));

    m_spacingPage = new wxRichTextTablePropertiesSpacingPage( m_pageNotebook, wxRichTextTablePropertiesSpacingPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_SPACING_PAGE, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
    m_pageNotebook->AddPage(m_spacingPage, _("Spacing"));

    m_backgroundPage = new wxRichTextTablePropertiesBackgroundPage( m_pageNotebook, wxRichTextTablePropertiesBackgroundPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_PAGE, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
    m_pageNotebook->AddPage(m_backgroundPage, _("Background"));

    m_descriptionPage = new wxRichTextTablePropertiesDescriptionPage( m_pageNotebook, wxRichTextTablePropertiesDescriptionPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_DESCRIPTION_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_pageNotebook->AddPage(m_descriptionPage, _("Description"));

#if defined(__NONE__)
    m_advancedPage = new wxRichTextTablePropertiesAdvancedPage( m_pageNotebook, wxRichTextTablePropertiesAdvancedPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_ADVANCED_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
#endif
#if defined(__NONE__)
    m_pageNotebook->AddPage(m_advancedPage, _("Advanced"));
#endif

    itemBoxSizer3->Add(m_pageNotebook, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer182 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer182, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton183 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton183->SetHelpText(_("Confirms your choices."));
    if (wxRichTextTablePropertiesDialog::ShowToolTips())
        itemButton183->SetToolTip(_("Confirms your choices."));
    itemStdDialogButtonSizer182->AddButton(itemButton183);

    wxButton* itemButton184 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton184->SetHelpText(_("Cancels this operation."));
    if (wxRichTextTablePropertiesDialog::ShowToolTips())
        itemButton184->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer182->AddButton(itemButton184);

    wxButton* itemButton185 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton185->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextTablePropertiesDialog::ShowToolTips())
        itemButton185->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer182->AddButton(itemButton185);

    itemStdDialogButtonSizer182->Realize();

////@end wxRichTextTablePropertiesDialog content construction

    if (GetPropertiesPageFactory())
    {
        GetPropertiesPageFactory()->CreateAdditionalPages(this, m_pageNotebook);
        GetPropertiesPageFactory()->Get(this, GetTable(), m_data.m_selectedBlock);
    }
}

// Sets the original table to be edited
void wxRichTextTablePropertiesDialog::SetTable(wxRichTextTable* table, const wxRichTextTableBlock& block)
{
    m_table = table;
    m_originalData.Get(table, block);
    m_data = m_originalData;

    // Can't get data for factory yet, since page may not be created.
}

// Were any changes made?
bool wxRichTextTablePropertiesDialog::HasChanges() const
{
    if (GetPropertiesPageFactory() && GetPropertiesPageFactory()->HasChanges(this, m_table))
        return true;

    return !(m_data == m_originalData);
}
    
// Apply changes
bool wxRichTextTablePropertiesDialog::ApplyChanges(wxRichTextCtrl* ctrl)
{
    if (!GetTable())
        return false;

    wxRichTextTable* newTable = wxDynamicCast(GetTable()->Clone(), wxRichTextTable);
    if (!newTable)
        return false;

    m_data.Set(newTable, m_originalData);

    if (GetPropertiesPageFactory())
        GetPropertiesPageFactory()->Set(this, newTable);

    wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Table Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), GetTable()->GetParentContainer(), ctrl);

    action->SetOldAndNewObjects(GetTable(), newTable);
    action->SetPosition(GetTable()->GetRange().GetStart());
    action->SetRange(GetTable()->GetRange());
    ctrl->GetBuffer().SubmitAction(action);

    return true;
}

// Find a page by class
wxWindow* wxRichTextTablePropertiesDialog::FindPage(wxClassInfo* info) const
{
    size_t i;
    for (i = 0; i < m_pageNotebook->GetPageCount(); i++)
    {
        wxWindow* w = m_pageNotebook->GetPage(i);
        if (w && w->GetClassInfo() == info)
            return w;
    }
    return NULL;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTablePropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTablePropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTablePropertiesDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesDialog icon retrieval
}

void wxRichTextTablePropertiesDialog::DoShowHelp()
{
    if ((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization())
        ShowHelp(this);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextTablePropertiesDialog::OnHelpClick( wxCommandEvent& event )
{
    DoShowHelp();
}

/*!
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextTablePropertiesDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization());
}

// Transfer data
bool wxRichTextTablePropertiesDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    return true;
}
    
// Transfer data
bool wxRichTextTablePropertiesDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();

    return true;
}

wxString wxRichTextTablePropertiesDialog::CreateBlockScopeMessage(const wxString& context)
{
    wxString msg(wxString::Format(_("%s will apply to"), context.c_str()));
    msg += wxT(" ");
    if (m_data.m_selectedBlock.ColStart() == 0 && m_data.m_selectedBlock.ColEnd() == (GetTable()->GetColumnCount()-1) &&
        m_data.m_selectedBlock.RowStart() == 0 && m_data.m_selectedBlock.RowEnd() == (GetTable()->GetRowCount()-1))
    {
        msg += _("the whole table");
    }
    else
    {
        if (m_data.m_selectedBlock.RowStart() == m_data.m_selectedBlock.RowEnd())
            msg += wxString::Format(_("row %d"), int(m_data.m_selectedBlock.RowStart()+1));
        else
            msg += wxString::Format(_("rows %d to %d"), int(m_data.m_selectedBlock.RowStart()+1),
            int(m_data.m_selectedBlock.RowEnd()+1));

        msg += wxT(", ");

        if (m_data.m_selectedBlock.ColStart() == m_data.m_selectedBlock.ColEnd())
            msg += wxString::Format(_("column %d"), int(m_data.m_selectedBlock.ColStart()+1));
        else        
            msg += wxString::Format(_("columns %d to %d"), int(m_data.m_selectedBlock.ColStart()+1), int(m_data.m_selectedBlock.ColEnd()+1));
    }
    msg += wxT(".");
    return msg;
}

// Does this table have redundant (hidden) rows and columns?
bool wxRichTextTablePropertiesDialog::HasRedundantRowsOrColumns(wxRichTextTable* table, int& redundantRowCount, int& redundantColumnCount) const
{
    redundantRowCount = 0;
    redundantColumnCount = 0;

    int i, j;
    for (i = 0; i < table->GetColumnCount(); i++)
    {
        int span = -1;
        for (j = 0; j < table->GetRowCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(j, i);
            if (cell)
            {
                if (span == -1)
                {
                    span = cell->GetColSpan();
                    if (span < 2) // no spanning, give up for this column
                    {
                        span = -1;
                        break;
                    }
                }
                else
                {
                    if (cell->GetColSpan() != span) // different spanning, give up
                    {
                        span = -1;
                        break;
                    }
                }
            }
        }
        if (span > 1)
            redundantColumnCount += (span - 1);
    }

    for (i = 0; i < table->GetRowCount(); i++)
    {
        int span = -1;
        for (j = 0; j < table->GetColumnCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(i, j);
            if (cell)
            {
                if (span == -1)
                {
                    span = cell->GetRowSpan();
                    if (span < 2) // no spanning, give up for this column
                        break;
                }
                else
                {
                    if (cell->GetRowSpan() != span) // different spanning, give up
                        break;
                }
            }
        }
        if (span > 1)
            redundantRowCount += (span - 1);
    }

    return redundantColumnCount > 0 || redundantRowCount > 0;
}

/*!
 * wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_NOTEBOOK
 */

void wxRichTextTablePropertiesDialog::OnRichtexttablepropertiesdialogNotebookPageChanged( wxNotebookEvent& event )
{
    if (!m_ignoreEvents)
    {
        sm_pageSelection = event.GetSelection();
    }
}

/*!
 * wxRichTextTablePropertiesTablePage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesTablePage, wxPanel )

/*!
 * wxRichTextTablePropertiesTablePage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesTablePage, wxPanel )

////@begin wxRichTextTablePropertiesTablePage event table entries
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxSetClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxSetUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxClearClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxClearUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_HEADER, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_UPDATE_UI( ID_STATIC_HEADER, wxRichTextTablePropertiesTablePage::OnStaticHeaderUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_ROWS, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogHeaderRowsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_FOOTER, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_UPDATE_UI( ID_STATIC_FOOTER, wxRichTextTablePropertiesTablePage::OnStaticFooterUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_FOOTER_ROWS, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogFooterRowsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_CELLS, wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogUpdateEditable )
////@end wxRichTextTablePropertiesTablePage event table entries

END_EVENT_TABLE()


/*!
 * wxRichTextTablePropertiesTablePage constructors
 */

wxRichTextTablePropertiesTablePage::wxRichTextTablePropertiesTablePage()
{
    Init();
}

wxRichTextTablePropertiesTablePage::wxRichTextTablePropertiesTablePage(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}


/*!
 * wxRichTextTablePropertiesTablePage creator
 */

bool wxRichTextTablePropertiesTablePage::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
////@begin wxRichTextTablePropertiesTablePage creation
    wxPanel::Create(parent, id, pos, size, style);
    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wxRichTextTablePropertiesTablePage creation
    return true;
}


/*!
 * wxRichTextTablePropertiesTablePage destructor
 */

wxRichTextTablePropertiesTablePage::~wxRichTextTablePropertiesTablePage()
{
////@begin wxRichTextTablePropertiesTablePage destruction
////@end wxRichTextTablePropertiesTablePage destruction
}

/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesTablePage::Init()
{
////@begin wxRichTextTablePropertiesTablePage member initialisation
    m_innerSizer = NULL;
    m_infoCtrl = NULL;
    m_headersAndFootersSizer = NULL;
    m_repeatHeaderCtrl = NULL;
    m_repeatFooterCtrl = NULL;
    m_headerCellsCtrl = NULL;
    m_cellHeadersWillApplyToCtrl = NULL;
////@end wxRichTextTablePropertiesTablePage member initialisation
}

/*!
 * Control creation for wxRichTextTablePropertiesTablePage
 */

void wxRichTextTablePropertiesTablePage::CreateControls()
{    
////@begin wxRichTextTablePropertiesTablePage content construction
    wxRichTextTablePropertiesTablePage* itemPanel5 = this;

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemPanel5->SetSizer(itemBoxSizer6);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer8, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemPanel5, wxID_STATIC, _("Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText9->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer8->Add(itemStaticText9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine10 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer8->Add(itemStaticLine10, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer11 = new wxFlexGridSizer(0, 2, 0, 0);
    m_innerSizer->Add(itemFlexGridSizer11, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText1 = new wxStaticText( itemPanel5, wxID_STATIC, _("About:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText1, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_infoCtrl = new wxStaticText( itemPanel5, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_infoCtrl->Wrap(wxDLG_UNIT(itemPanel5, wxSize(200, -1)).x);
    itemFlexGridSizer11->Add(m_infoCtrl, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Box properties:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer11->Add(itemBoxSizer13, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemPanel5, ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET, _("&Set"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton14->SetHelpText(_("Sets the overall table attributes."));
    if (wxRichTextTablePropertiesTablePage::ShowToolTips())
        itemButton14->SetToolTip(_("Sets the overall table attributes."));
    itemBoxSizer13->Add(itemButton14, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemPanel5, ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR, _("C&lear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton15->SetHelpText(_("Clears the attributes."));
    if (wxRichTextTablePropertiesTablePage::ShowToolTips())
        itemButton15->SetToolTip(_("Clears the attributes."));
    itemBoxSizer13->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemFlexGridSizer11->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemPanel5, wxID_STATIC, _("Use these settings to add a further border and set other properties for the table."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText17->Wrap(wxDLG_UNIT(itemPanel5, wxSize(200, -1)).x);
    itemFlexGridSizer11->Add(itemStaticText17, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemFlexGridSizer11->AddGrowableCol(1);

    m_innerSizer->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_headersAndFootersSizer = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(m_headersAndFootersSizer, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    m_headersAndFootersSizer->Add(itemBoxSizer20, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText21 = new wxStaticText( itemPanel5, wxID_STATIC, _("Header and footer"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText21->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer20->Add(itemStaticText21, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine22 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer20->Add(itemStaticLine22, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxHORIZONTAL);
    m_headersAndFootersSizer->Add(itemBoxSizer23, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer23->Add(itemBoxSizer24, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_repeatHeaderCtrl = new wxCheckBox( itemPanel5, ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_HEADER, _("Repeat &header:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_repeatHeaderCtrl->SetValue(false);
    m_repeatHeaderCtrl->SetHelpText(_("Check for a repeating header."));
    if (wxRichTextTablePropertiesTablePage::ShowToolTips())
        m_repeatHeaderCtrl->SetToolTip(_("Check for a repeating header."));
    itemBoxSizer24->Add(m_repeatHeaderCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer26, 0, wxALIGN_LEFT, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer26->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText28 = new wxStaticText( itemPanel5, ID_STATIC_HEADER, _("The first"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer26->Add(itemStaticText28, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl29 = new wxSpinCtrl( itemPanel5, ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_ROWS, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100, 0 );
    itemSpinCtrl29->SetHelpText(_("The number of rows to use as a header."));
    if (wxRichTextTablePropertiesTablePage::ShowToolTips())
        itemSpinCtrl29->SetToolTip(_("The number of rows to use as a header."));
    itemBoxSizer26->Add(itemSpinCtrl29, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText30 = new wxStaticText( itemPanel5, ID_STATIC_HEADER, _("rows"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer26->Add(itemStaticText30, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer23->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer23->Add(itemBoxSizer32, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_repeatFooterCtrl = new wxCheckBox( itemPanel5, ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_FOOTER, _("Repeat &footer:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_repeatFooterCtrl->SetValue(false);
    m_repeatFooterCtrl->SetHelpText(_("Check for a repeating footer."));
    if (wxRichTextTablePropertiesTablePage::ShowToolTips())
        m_repeatFooterCtrl->SetToolTip(_("Check for a repeating footer."));
    itemBoxSizer32->Add(m_repeatFooterCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer32->Add(itemBoxSizer34, 0, wxALIGN_LEFT, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer34->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText36 = new wxStaticText( itemPanel5, ID_STATIC_FOOTER, _("The last"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer34->Add(itemStaticText36, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl37 = new wxSpinCtrl( itemPanel5, ID_RICHTEXTTABLEPROPERTIESDIALOG_FOOTER_ROWS, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100, 0 );
    itemSpinCtrl37->SetHelpText(_("The number of rows to use as a footer."));
    if (wxRichTextTablePropertiesTablePage::ShowToolTips())
        itemSpinCtrl37->SetToolTip(_("The number of rows to use as a footer."));
    itemBoxSizer34->Add(itemSpinCtrl37, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText38 = new wxStaticText( itemPanel5, ID_STATIC_FOOTER, _("rows"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer34->Add(itemStaticText38, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_headersAndFootersSizer->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer40 = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(itemBoxSizer40, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer41 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer40->Add(itemBoxSizer41, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText42 = new wxStaticText( itemPanel5, wxID_STATIC, _("Cell headers"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText42->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer41->Add(itemStaticText42, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine43 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer41->Add(itemStaticLine43, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_headerCellsCtrl = new wxCheckBox( itemPanel5, ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_CELLS, _("The selected cells are hea&der cells"), wxDefaultPosition, wxDefaultSize, wxCHK_3STATE|wxCHK_ALLOW_3RD_STATE_FOR_USER );
    m_headerCellsCtrl->SetValue(false);
    m_headerCellsCtrl->SetHelpText(_("Check to specify whether the selected cells are header cells or not."));
    if (wxRichTextTablePropertiesTablePage::ShowToolTips())
        m_headerCellsCtrl->SetToolTip(_("Check to specify whether the selected cells are header cells or not."));
    itemBoxSizer40->Add(m_headerCellsCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_cellHeadersWillApplyToCtrl = new wxStaticText( itemPanel5, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer40->Add(m_cellHeadersWillApplyToCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    // Set validators
    itemSpinCtrl29->SetValidator( wxGenericValidator(& m_headerRows) );
    itemSpinCtrl37->SetValidator( wxGenericValidator(& m_footerRows) );
////@end wxRichTextTablePropertiesTablePage content construction

    if (!wxRichTextTablePropertiesDialog::GetShowHeaderFooterControls())
    {
        m_innerSizer->Show(m_headersAndFootersSizer, false);
    }
}

// Transfer data
bool wxRichTextTablePropertiesTablePage::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();
    
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    if (m_repeatHeaderCtrl->GetValue())
        d->m_data.m_headerRows = m_headerRows;
    else
        d->m_data.m_headerRows = 0;

    if (m_repeatFooterCtrl->GetValue())
        d->m_data.m_footerRows = m_footerRows;
    else
        d->m_data.m_footerRows = 0;

    d->m_data.m_cellsAreHeaders = (int) m_headerCellsCtrl->Get3StateValue();

    return true;
}
    
// Transfer data
bool wxRichTextTablePropertiesTablePage::TransferDataToWindow()
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    if (d->m_data.m_headerRows == 0)
    {
        m_headerRows = 1;
        m_repeatHeaderCtrl->SetValue(false);
    }
    else
    {
        m_headerRows = d->m_data.m_headerRows;
        m_repeatHeaderCtrl->SetValue(true);
    }

    if (d->m_data.m_footerRows == 0)
    {
        m_footerRows = 1;
        m_repeatFooterCtrl->SetValue(false);
    }
    else
    {
        m_footerRows = d->m_data.m_footerRows;
        m_repeatFooterCtrl->SetValue(true);
    }
 
    m_headerCellsCtrl->Set3StateValue((wxCheckBoxState) d->m_data.m_cellsAreHeaders);
    wxString msg = d->CreateBlockScopeMessage(_("Cell header changes"));
    m_cellHeadersWillApplyToCtrl->SetLabel(msg);

    if (d->GetTable())
    {
        wxString info;
        info << wxString::Format(_("This table has %d rows and %d columns."), d->GetTable()->GetRowCount(), d->GetTable()->GetColumnCount());
        info << wxT(" ");
        info << d->CreateBlockScopeMessage(_("Cell changes"));

        if (d->m_data.m_selectedBlock.ColStart() == d->m_data.m_selectedBlock.ColEnd() &&
            d->m_data.m_selectedBlock.RowStart() == d->m_data.m_selectedBlock.RowEnd())
        {
            wxRichTextCell* cell = d->GetTable()->GetCell(d->m_data.m_selectedBlock.RowStart(), d->m_data.m_selectedBlock.ColStart());
            if (cell)
            {
                int rowSpan = cell->GetRowSpan();
                int colSpan = cell->GetColSpan();

                if (rowSpan > 1 || colSpan > 1)
                {
                    info << wxT(" ");
                    info << wxString::Format(_("The cell at row %d, column %d spans"), (d->m_data.m_selectedBlock.RowStart()+1), (d->m_data.m_selectedBlock.ColStart()+1));
                    info << wxT(" ");
                    if (rowSpan > 1)
                        info << wxString::Format(_("%d rows"), rowSpan);
                    if (colSpan > 1)
                    {
                        if (rowSpan > 1)
                            info << wxT(" ") << _("and");
                        info << wxT(" ") << wxString::Format(_("%d columns"), colSpan);
                    }
                    info << wxT(".");
                }
            }
        }

        int rows = 0, cols = 0;
        if (d->HasRedundantRowsOrColumns(d->GetTable(), rows, cols))
        {
            if (rows > 0)
                info << wxT(" ") << wxString::Format(_("There are %d hidden rows."), rows);
            if (cols > 0)
                info << wxT(" ") << wxString::Format(_("There are %d hidden columns."), cols);
        }

        m_infoCtrl->SetLabel(info);
        m_infoCtrl->Wrap(wxDLG_UNIT(this, wxSize(200, -1)).x);

        Layout();
    }

    wxPanel::TransferDataToWindow();

    return true;
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextTablePropertiesTablePage::ShowToolTips()
{
    return wxRichTextTablePropertiesDialog::Get(this)->ShowToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTablePropertiesTablePage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTablePropertiesTablePage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTablePropertiesTablePage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesTablePage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesTablePage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesTablePage icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET
 */

void wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxSetClick( wxCommandEvent& event )
{
    wxRichTextSizePage::ShowMinMaxSizeControls(true);
    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowFloatingControls(true);
    wxRichTextSizePage::ShowAlignmentControls(false);
    wxRichTextSizePage::ShowMoveObjectControls(false);
    
    int pages = wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND;
    
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
        
    // Store changes we made to the width
    d->m_columnsPage->TransferDataFromWindow();

    wxRichTextFormattingDialog formatDlg(pages, d);
    formatDlg.SetStyle(d->m_data.m_tableAttr);
    bool success = false;
    if (formatDlg.ShowModal() == wxID_OK)
    {
        d->m_data.m_tableAttr = formatDlg.GetAttributes();

        // The changes may have affected the width
        d->m_columnsPage->TransferDataToWindow();

        success = true;
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET
 */

void wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxSetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR
 */

void wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxClearClick( wxCommandEvent& event )
{
    wxRichTextTablePropertiesDialog::Get(this)->m_data.m_tableAttr = wxRichTextAttr();

    // The changes may have affected the width
    wxRichTextTablePropertiesDialog::Get(this)->m_columnsPage->TransferDataToWindow();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR
 */

void wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogBoxClearUpdate( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable() && !wxRichTextTablePropertiesDialog::Get(this)->m_data.m_tableAttr.IsDefault());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_ROWS
 */

void wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogHeaderRowsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_repeatHeaderCtrl->GetValue() && wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_FOOTER_ROWS
 */

void wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogFooterRowsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_repeatFooterCtrl->GetValue() && wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_STATIC_HEADER
 */

void wxRichTextTablePropertiesTablePage::OnStaticHeaderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_repeatHeaderCtrl->GetValue() && wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_STATIC_FOOTER
 */

void wxRichTextTablePropertiesTablePage::OnStaticFooterUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_repeatFooterCtrl->GetValue() && wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_HEADER
 */

void wxRichTextTablePropertiesTablePage::OnRichtexttablepropertiesdialogUpdateEditable( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxRichTextTablePropertiesColumnsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesColumnsPage, wxPanel )

/*!
 * wxRichTextTablePropertiesColumnsPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesColumnsPage, wxPanel )

////@begin wxRichTextTablePropertiesColumnsPage event table entries
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_ALL_COLUMNS, wxRichTextTablePropertiesColumnsPage::OnRichtexttablepropertiesdialogClearAllColumnsClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_ALL_COLUMNS, wxRichTextTablePropertiesColumnsPage::OnRichtexttablepropertiesdialogUpdateEditablle )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_CHECKBOX, wxRichTextTablePropertiesColumnsPage::OnRichtexttablepropertiesdialogUpdateEditablle )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_TEXTCTRL, wxRichTextTablePropertiesColumnsPage::OnRichtexttablepropertiesdialogWidthTextctrlUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_UNITS, wxRichTextTablePropertiesColumnsPage::OnRichtextWidthUnitsUpdate )
////@end wxRichTextTablePropertiesColumnsPage event table entries

END_EVENT_TABLE()

/*!
 * wxRichTextTablePropertiesColumnsPage constructors
 */

wxRichTextTablePropertiesColumnsPage::wxRichTextTablePropertiesColumnsPage()
{
    Init();
}

wxRichTextTablePropertiesColumnsPage::wxRichTextTablePropertiesColumnsPage(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wxRichTextTablePropertiesColumnsPage creator
 */

bool wxRichTextTablePropertiesColumnsPage::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
////@begin wxRichTextTablePropertiesColumnsPage creation
    wxPanel::Create(parent, id, pos, size, style);
    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wxRichTextTablePropertiesColumnsPage creation
    return true;
}

/*!
 * wxRichTextTablePropertiesColumnsPage destructor
 */

wxRichTextTablePropertiesColumnsPage::~wxRichTextTablePropertiesColumnsPage()
{
////@begin wxRichTextTablePropertiesColumnsPage destruction
////@end wxRichTextTablePropertiesColumnsPage destruction
}


/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesColumnsPage::Init()
{
////@begin wxRichTextTablePropertiesColumnsPage member initialisation
    m_columnsWindow = NULL;
    m_columnsSizer = NULL;
    m_clearColumnWidths = NULL;
    m_widthCheckbox = NULL;
    m_widthText = NULL;
    m_widthUnits = NULL;
////@end wxRichTextTablePropertiesColumnsPage member initialisation
}

/*!
 * Control creation for wxRichTextTablePropertiesColumnsPage
 */

void wxRichTextTablePropertiesColumnsPage::CreateControls()
{    
////@begin wxRichTextTablePropertiesColumnsPage content construction
    wxRichTextTablePropertiesColumnsPage* itemPanel46 = this;

    wxBoxSizer* itemBoxSizer47 = new wxBoxSizer(wxVERTICAL);
    itemPanel46->SetSizer(itemBoxSizer47);

    wxBoxSizer* itemBoxSizer48 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer47->Add(itemBoxSizer48, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer49 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer48->Add(itemBoxSizer49, 0, wxGROW, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxStaticText* itemStaticText50 = new wxStaticText( itemPanel46, wxID_STATIC, _("Column widths"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText50->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer49->Add(itemStaticText50, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine51 = new wxStaticLine( itemPanel46, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer49->Add(itemStaticLine51, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    m_columnsWindow = new wxScrolledWindow( itemPanel46, ID_RICHTEXTTABLEPROPERTIESDIALOG_COLUMNS_WINDOW, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxHSCROLL|wxVSCROLL|wxTAB_TRAVERSAL );
    itemBoxSizer48->Add(m_columnsWindow, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);
    m_columnsWindow->SetScrollbars(1, 0, 10, 0);
    m_columnsSizer = new wxBoxSizer(wxHORIZONTAL);
    m_columnsWindow->SetSizer(m_columnsSizer);

    m_columnsWindow->SetMinSize(wxDLG_UNIT(itemPanel46, wxSize(67, 49)));

    wxBoxSizer* itemBoxSizer54 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer48->Add(itemBoxSizer54, 0, wxGROW, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    m_clearColumnWidths = new wxButton( itemPanel46, ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_ALL_COLUMNS, _("Clear &All Column Widths"), wxDefaultPosition, wxDefaultSize, 0 );
    m_clearColumnWidths->SetHelpText(_("Removes all column widths by setting them to zero."));
    if (wxRichTextTablePropertiesColumnsPage::ShowToolTips())
        m_clearColumnWidths->SetToolTip(_("Removes all column widths by setting them to zero."));
    itemBoxSizer54->Add(m_clearColumnWidths, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    itemBoxSizer48->Add(wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel46, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxBOTTOM, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer57 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer48->Add(itemBoxSizer57, 0, wxGROW, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxStaticText* itemStaticText58 = new wxStaticText( itemPanel46, wxID_STATIC, _("Table width"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText58->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer57->Add(itemStaticText58, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine59 = new wxStaticLine( itemPanel46, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer57->Add(itemStaticLine59, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer60 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer48->Add(itemFlexGridSizer60, 0, wxGROW, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    m_widthCheckbox = new wxCheckBox( itemPanel46, ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_CHECKBOX, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_widthCheckbox->SetValue(false);
    m_widthCheckbox->SetHelpText(_("Check to specify a table width."));
    if (wxRichTextTablePropertiesColumnsPage::ShowToolTips())
        m_widthCheckbox->SetToolTip(_("Check to specify a table width."));
    itemFlexGridSizer60->Add(m_widthCheckbox, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer62 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer60->Add(itemBoxSizer62, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    m_widthText = new wxTextCtrl( itemPanel46, ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_TEXTCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel46, wxSize(33, -1)), 0 );
    m_widthText->SetHelpText(_("The object width."));
    if (wxRichTextTablePropertiesColumnsPage::ShowToolTips())
        m_widthText->SetToolTip(_("The object width."));
    itemBoxSizer62->Add(m_widthText, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxArrayString m_widthUnitsStrings;
    m_widthUnitsStrings.Add(_("px"));
    m_widthUnitsStrings.Add(_("cm"));
    m_widthUnitsStrings.Add(_("%"));
    m_widthUnits = new wxComboBox( itemPanel46, ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_UNITS, _("px"), wxDefaultPosition, wxDLG_UNIT(itemPanel46, wxSize(40, -1)), m_widthUnitsStrings, wxCB_READONLY );
    m_widthUnits->SetStringSelection(_("px"));
    m_widthUnits->SetHelpText(_("Units for the object width."));
    if (wxRichTextTablePropertiesColumnsPage::ShowToolTips())
        m_widthUnits->SetToolTip(_("Units for the object width."));
    itemBoxSizer62->Add(m_widthUnits, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    itemFlexGridSizer60->Add(wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel46, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    wxStaticText* itemStaticText66 = new wxStaticText( itemPanel46, wxID_STATIC, _("If the table width is not set, it will be determined by the column widths."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText66->Wrap(wxDLG_UNIT(itemPanel46, wxSize(200, -1)).x);
    itemFlexGridSizer60->Add(itemStaticText66, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel46, wxSize(3, -1)).x);

    itemFlexGridSizer60->AddGrowableCol(1);

////@end wxRichTextTablePropertiesColumnsPage content construction

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    
    if (d->GetTable())
    {
        size_t i;
        for (i = 0; i < (size_t) d->GetTable()->GetColumnCount(); i++)
        {
            wxRichTextTableColumnWidthData widthData;
            widthData.m_width = d->GetTable()->GetCell(0, i)->GetAttributes().GetTextBoxAttr().GetWidth();
            if (!widthData.m_width.IsValid())
                widthData.m_width.SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
            
            wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
            m_columnsSizer->Add(sizer, 0, wxALL|wxALIGN_CENTRE_VERTICAL, 0);
            wxStaticText* columnNumber = new wxStaticText(m_columnsWindow, wxID_STATIC,
                wxString::Format(wxT("%d"), (int) (i+1)));
            wxFont font = columnNumber->GetFont();
            font.SetWeight(wxFONTWEIGHT_BOLD);
            columnNumber->SetFont(font);

            sizer->Add(columnNumber, 0, wxALL|wxALIGN_CENTRE_HORIZONTAL, HiDPI::Scale(5, this));
            
            wxBoxSizer* horizSizer = new wxBoxSizer(wxHORIZONTAL);
            sizer->Add(horizSizer, 0, wxALL|wxEXPAND);
            
            wxArrayString units;
            units.Add(_("px"));
            units.Add(_("cm"));
            units.Add(_("%"));
            
            widthData.m_valueCtrl = new wxTextCtrl(m_columnsWindow, wxID_ANY, wxEmptyString, wxDefaultPosition,
                //wxSize(HiDPI::Scale(50, this), -1)
                wxDLG_UNIT(m_columnsWindow, wxSize(30, -1)));
            widthData.m_unitsCtrl = new wxComboBox(m_columnsWindow, wxID_ANY, wxEmptyString, wxDefaultPosition,
                //wxSize(HiDPI::Scale(60, this), -1),
                wxDLG_UNIT(m_columnsWindow, wxSize(40, -1)),
                units, wxCB_READONLY);
            //widthData.m_unitsCtrl->Append(_("px"));
            //widthData.m_unitsCtrl->Append(_("cm"));
            //widthData.m_unitsCtrl->Append(_("%"));
            horizSizer->Add(widthData.m_valueCtrl, 0, wxTOP|wxBOTTOM|wxLEFT, HiDPI::Scale(5, this));
            horizSizer->Add(widthData.m_unitsCtrl, 0, wxALL, HiDPI::Scale(5, this));
            
            d->m_data.m_columnWidths.Add(widthData);
            
            widthData.m_valueCtrl->Enable(d->GetEditable());
            widthData.m_unitsCtrl->Enable(d->GetEditable());
        }

        d->m_originalData = d->m_data;
    }
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextTablePropertiesColumnsPage::ShowToolTips()
{
    return wxRichTextTablePropertiesDialog::Get(this)->ShowToolTips();
}

// Transfer data
bool wxRichTextTablePropertiesColumnsPage::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    size_t i;
    for (i = 0; i < d->m_data.m_columnWidths.GetCount(); i++)
    {
        wxRichTextTableColumnWidthData& data = d->m_data.m_columnWidths[i];
        
        if (!data.m_valueCtrl->IsEmpty())
        {
            wxRichTextFormattingDialog::GetDimensionValue(data.m_width,
                data.m_valueCtrl, data.m_unitsCtrl, NULL);        
        }
    }
    
    wxRichTextFormattingDialog::GetDimensionValue(d->m_data.m_tableAttr.GetTextBoxAttr().GetWidth(),
        m_widthText, m_widthUnits, m_widthCheckbox);
    
    return true;
}
    
// Transfer data
bool wxRichTextTablePropertiesColumnsPage::TransferDataToWindow()
{
    wxPanel::TransferDataToWindow();

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    size_t i;
    for (i = 0; i < d->m_data.m_columnWidths.GetCount(); i++)
    {
        wxRichTextTableColumnWidthData& data = d->m_data.m_columnWidths[i];

        if (data.m_width.IsValid())
        {
            wxRichTextFormattingDialog::SetDimensionValue(data.m_width,
                data.m_valueCtrl, data.m_unitsCtrl, NULL);
        }
    }

    wxRichTextFormattingDialog::SetDimensionValue(d->m_data.m_tableAttr.GetTextBoxAttr().GetWidth(),
        m_widthText, m_widthUnits, m_widthCheckbox);
    
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTablePropertiesColumnsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTablePropertiesColumnsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTablePropertiesColumnsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesColumnsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesColumnsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesColumnsPage icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_TEXTCTRL
 */

void wxRichTextTablePropertiesColumnsPage::OnRichtexttablepropertiesdialogWidthTextctrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_widthCheckbox->GetValue() && wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_UNITS
 */

void wxRichTextTablePropertiesColumnsPage::OnRichtextWidthUnitsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_widthCheckbox->GetValue() && wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_CHECKBOX
 */

void wxRichTextTablePropertiesColumnsPage::OnRichtexttablepropertiesdialogUpdateEditablle( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_ALL_COLUMNS
 */

void wxRichTextTablePropertiesColumnsPage::OnRichtexttablepropertiesdialogClearAllColumnsClick( wxCommandEvent& event )
{
    TransferDataFromWindow();

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    size_t i;
    for (i = 0; i < d->m_data.m_columnWidths.GetCount(); i++)
    {
        wxRichTextTableColumnWidthData& data = d->m_data.m_columnWidths[i];

        data.m_width.SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);

        {
            wxRichTextFormattingDialog::SetDimensionValue(data.m_width,
                data.m_valueCtrl, data.m_unitsCtrl, NULL);
        }
    }
    TransferDataToWindow();
}

/*!
 * wxRichTextTablePropertiesBordersPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesBordersPage, wxPanel )

/*!
 * wxRichTextTablePropertiesBordersPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesBordersPage, wxPanel )

////@begin wxRichTextTablePropertiesBordersPage event table entries
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_CONTROL, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_NONE, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersNoneClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_NONE, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersOutlineClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE_HORIZONTAL, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersOutlineHorizontalClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE_HORIZONTAL, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_ALL, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersAllClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_ALL, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_RESTORE_BORDERS, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogRestoreBordersClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_RESTORE_BORDERS, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_TEXT( ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_WIDTH, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogLineWidthTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_WIDTH, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_COMBOBOX( ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_UNITS, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogLineUnitsSelected )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_UNITS, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_COMBOBOX( ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_STYLE, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogLineStyleSelected )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_STYLE, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_COLOUR, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_SET_ALL_LINE_PROPERTIES, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogSetAllLinePropertiesClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_SET_ALL_LINE_PROPERTIES, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_BUTTON( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDER_TIPS, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBorderTipsClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDER_TIPS, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_COLLAPSE_BORDERS, wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable )
////@end wxRichTextTablePropertiesBordersPage event table entries

    EVT_BUTTON(ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_COLOUR, wxRichTextTablePropertiesBordersPage::OnLineColourSwatch)
    EVT_BUTTON(ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_CONTROL, wxRichTextTablePropertiesBordersPage::OnBorderClick)
END_EVENT_TABLE()

/*!
 * wxRichTextTablePropertiesBordersPage constructors
 */

wxRichTextTablePropertiesBordersPage::wxRichTextTablePropertiesBordersPage()
{
    Init();
}

wxRichTextTablePropertiesBordersPage::wxRichTextTablePropertiesBordersPage(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wxRichTextTablePropertiesBordersPage creator
 */

bool wxRichTextTablePropertiesBordersPage::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
////@begin wxRichTextTablePropertiesBordersPage creation
    wxPanel::Create(parent, id, pos, size, style);
    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wxRichTextTablePropertiesBordersPage creation
    return true;
}

/*!
 * wxRichTextTablePropertiesBordersPage destructor
 */

wxRichTextTablePropertiesBordersPage::~wxRichTextTablePropertiesBordersPage()
{
////@begin wxRichTextTablePropertiesBordersPage destruction
////@end wxRichTextTablePropertiesBordersPage destruction
}

/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesBordersPage::Init()
{
    m_ignoreEvents = false;
    m_lineProperties.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
    m_lineProperties.SetWidth(1, wxTEXT_ATTR_UNITS_PIXELS);
    m_lineProperties.SetColour(*wxBLACK);
    
////@begin wxRichTextTablePropertiesBordersPage member initialisation
    m_bordersCtrl = NULL;
    m_lineWidthCtrl = NULL;
    m_lineUnitsCtrl = NULL;
    m_lineStyleCtrl = NULL;
    m_lineColourCtrl = NULL;
    m_tipsParentSizer = NULL;
    m_tipsButton = NULL;
    m_bordersWillApplyToCtrl = NULL;
////@end wxRichTextTablePropertiesBordersPage member initialisation
}

/*!
 * Control creation for wxRichTextTablePropertiesBordersPage
 */

void wxRichTextTablePropertiesBordersPage::CreateControls()
{    
////@begin wxRichTextTablePropertiesBordersPage content construction
    wxRichTextTablePropertiesBordersPage* itemPanel67 = this;

    wxBoxSizer* itemBoxSizer68 = new wxBoxSizer(wxVERTICAL);
    itemPanel67->SetSizer(itemBoxSizer68);

    wxBoxSizer* itemBoxSizer69 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer68->Add(itemBoxSizer69, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer70 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer69->Add(itemBoxSizer70, 0, wxGROW, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer71 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer70->Add(itemBoxSizer71, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer72 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer71->Add(itemBoxSizer72, 0, wxGROW, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticText* itemStaticText73 = new wxStaticText( itemPanel67, wxID_STATIC, _("Line arrangement"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText73->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer72->Add(itemStaticText73, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine74 = new wxStaticLine( itemPanel67, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer72->Add(itemStaticLine74, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    m_bordersCtrl = new wxRichTextTableBorderPreviewCtrl( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_CONTROL, wxDefaultPosition, wxDLG_UNIT(itemPanel67, wxSize(120, 100)), 0 );
    itemBoxSizer71->Add(m_bordersCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer76 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer71->Add(itemBoxSizer76, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton77 = new wxBitmapButton( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_NONE, itemPanel67->GetBitmapResource(wxT("borders_none15x15.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton77->SetHelpText(_("No borders."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        itemBitmapButton77->SetToolTip(_("No borders."));
    itemBoxSizer76->Add(itemBitmapButton77, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton78 = new wxBitmapButton( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE, itemPanel67->GetBitmapResource(wxT("borders_outline15x15.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton78->SetHelpText(_("Outline borders."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        itemBitmapButton78->SetToolTip(_("Outline borders."));
    itemBoxSizer76->Add(itemBitmapButton78, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton79 = new wxBitmapButton( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE_HORIZONTAL, itemPanel67->GetBitmapResource(wxT("borders_outline_horizontal15x15.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton79->SetHelpText(_("Outline borders and horizontal dividers."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        itemBitmapButton79->SetToolTip(_("Outline borders and horizontal dividers."));
    itemBoxSizer76->Add(itemBitmapButton79, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton80 = new wxBitmapButton( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_ALL, itemPanel67->GetBitmapResource(wxT("borders_all15x15.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton80->SetHelpText(_("All borders."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        itemBitmapButton80->SetToolTip(_("All borders."));
    itemBoxSizer76->Add(itemBitmapButton80, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxButton* itemButton81 = new wxButton( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_RESTORE_BORDERS, _("&Restore Original Arrangement"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton81->SetHelpText(_("Restores the original border arrangement."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        itemButton81->SetToolTip(_("Restores the original border arrangement."));
    itemBoxSizer71->Add(itemButton81, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    itemBoxSizer70->Add(wxDLG_UNIT(itemPanel67, wxSize(13, -1)).x, wxDLG_UNIT(itemPanel67, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer83 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer70->Add(itemBoxSizer83, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer84 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer83->Add(itemBoxSizer84, 0, wxGROW, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticText* itemStaticText85 = new wxStaticText( itemPanel67, wxID_STATIC, _("Line properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText85->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer84->Add(itemStaticText85, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine86 = new wxStaticLine( itemPanel67, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer84->Add(itemStaticLine86, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer87 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer83->Add(itemFlexGridSizer87, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticText* itemStaticText88 = new wxStaticText( itemPanel67, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer87->Add(itemStaticText88, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer89 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer87->Add(itemBoxSizer89, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    m_lineWidthCtrl = new wxTextCtrl( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel67, wxSize(33, -1)), 0 );
    m_lineWidthCtrl->SetHelpText(_("The line width."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        m_lineWidthCtrl->SetToolTip(_("The line width."));
    itemBoxSizer89->Add(m_lineWidthCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxArrayString m_lineUnitsCtrlStrings;
    m_lineUnitsCtrlStrings.Add(_("px"));
    m_lineUnitsCtrlStrings.Add(_("cm"));
    m_lineUnitsCtrlStrings.Add(_("pt"));
    m_lineUnitsCtrl = new wxComboBox( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_UNITS, _("px"), wxDefaultPosition, wxDLG_UNIT(itemPanel67, wxSize(40, -1)), m_lineUnitsCtrlStrings, wxCB_READONLY );
    m_lineUnitsCtrl->SetStringSelection(_("px"));
    m_lineUnitsCtrl->SetHelpText(_("Units for the line width."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        m_lineUnitsCtrl->SetToolTip(_("Units for the line width."));
    itemBoxSizer89->Add(m_lineUnitsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticText* itemStaticText92 = new wxStaticText( itemPanel67, wxID_STATIC, _("&Style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer87->Add(itemStaticText92, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxArrayString m_lineStyleCtrlStrings;
    m_lineStyleCtrl = new wxComboBox( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_lineStyleCtrlStrings, wxCB_READONLY );
    m_lineStyleCtrl->SetHelpText(_("The line style."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        m_lineStyleCtrl->SetToolTip(_("The line style."));
    itemFlexGridSizer87->Add(m_lineStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticText* itemStaticText94 = new wxStaticText( itemPanel67, wxID_STATIC, _("C&olour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer87->Add(itemStaticText94, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    m_lineColourCtrl = new wxRichTextColourSwatchCtrl( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_COLOUR, wxDefaultPosition, wxDLG_UNIT(itemPanel67, wxSize(27, 12)), wxBORDER_THEME );
    m_lineColourCtrl->SetHelpText(_("The line colour."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        m_lineColourCtrl->SetToolTip(_("The line colour."));
    itemFlexGridSizer87->Add(m_lineColourCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    itemFlexGridSizer87->Add(wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel67, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    m_tipsParentSizer = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer87->Add(m_tipsParentSizer, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxButton* itemButton98 = new wxButton( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_SET_ALL_LINE_PROPERTIES, _("Set Properties for &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton98->SetHelpText(_("Sets all active borders to these values."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        itemButton98->SetToolTip(_("Sets all active borders to these values."));
    m_tipsParentSizer->Add(itemButton98, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    m_tipsButton = new wxButton( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDER_TIPS, _("?"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_tipsButton->SetHelpText(_("Shows tips on using this dialog."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        m_tipsButton->SetToolTip(_("Shows tips on using this dialog."));
    m_tipsParentSizer->Add(m_tipsButton, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    itemFlexGridSizer87->AddGrowableCol(1);

    itemBoxSizer83->Add(wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel67, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer101 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer83->Add(itemBoxSizer101, 0, wxGROW, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticText* itemStaticText102 = new wxStaticText( itemPanel67, wxID_STATIC, _("Border mode"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText102->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer101->Add(itemStaticText102, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine103 = new wxStaticLine( itemPanel67, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer101->Add(itemStaticLine103, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox104 = new wxCheckBox( itemPanel67, ID_RICHTEXTTABLEPROPERTIESDIALOG_COLLAPSE_BORDERS, _("Collapse &borders"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox104->SetValue(false);
    itemCheckBox104->SetHelpText(_("Check to merge cell and table borders."));
    if (wxRichTextTablePropertiesBordersPage::ShowToolTips())
        itemCheckBox104->SetToolTip(_("Check to merge cell and table borders."));
    itemBoxSizer83->Add(itemCheckBox104, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    itemBoxSizer69->Add(wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel67, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    m_bordersWillApplyToCtrl = new wxStaticText( itemPanel67, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    itemBoxSizer69->Add(m_bordersWillApplyToCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel67, wxSize(3, -1)).x);

    // Set validators
    itemCheckBox104->SetValidator( wxGenericValidator(& wxRichTextTablePropertiesDialog::Get(this)->m_data.m_collapseBorders) );
////@end wxRichTextTablePropertiesBordersPage content construction

    // On Mac, a single question mark doesn't show, for some reason.
#ifdef __WXMAC__
    m_tipsButton->SetLabel(_("Tips"));
#endif

    if (!wxRichTextTablePropertiesDialog::GetShowBordersPageTip())
        m_tipsParentSizer->Show(m_tipsButton, false);

    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_NONE); m_borderStyleNames.Add(_("None"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_SOLID); m_borderStyleNames.Add(_("Solid"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_DOTTED); m_borderStyleNames.Add(_("Dotted"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_DASHED); m_borderStyleNames.Add(_("Dashed"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_DOUBLE); m_borderStyleNames.Add(_("Double"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_GROOVE); m_borderStyleNames.Add(_("Groove"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_RIDGE); m_borderStyleNames.Add(_("Ridge"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_INSET); m_borderStyleNames.Add(_("Inset"));
    m_borderStyles.Add(wxTEXT_BOX_ATTR_BORDER_OUTSET); m_borderStyleNames.Add(_("Outset"));

    m_ignoreEvents = true;
    m_lineStyleCtrl->Freeze();
    m_lineStyleCtrl->Append(m_borderStyleNames);
    m_lineStyleCtrl->Thaw();    
    m_ignoreEvents = false;    
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextTablePropertiesBordersPage::ShowToolTips()
{
    return wxRichTextTablePropertiesDialog::Get(this)->ShowToolTips();
}

// Transfer data
bool wxRichTextTablePropertiesBordersPage::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();

    TransferLineStylePropertiesFromWindow();
    
    return true;
}
    
// Transfer data
bool wxRichTextTablePropertiesBordersPage::TransferDataToWindow()
{
    wxPanel::TransferDataToWindow();

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    // Try to guess initial line properties
    if (IsBorderPresent(d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft()))
        m_lineProperties = d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft();
    else if (IsBorderPresent(d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop()))
        m_lineProperties = d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop();
    else if (IsBorderPresent(d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight()))
        m_lineProperties = d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight();
    else if (IsBorderPresent(d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom()))
        m_lineProperties = d->m_data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom();
    else if (IsBorderPresent(d->m_data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft()))
        m_lineProperties = d->m_data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft();
    else if (IsBorderPresent(d->m_data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop()))
        m_lineProperties = d->m_data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop();

    m_bordersCtrl->SetCurrentBorderAttributes(m_lineProperties);
    m_bordersCtrl->SetBorderAttributes(d->m_data.m_borderAttr);
    m_bordersCtrl->SetDividerAttributes(d->m_data.m_dividerAttr);
    m_bordersCtrl->UpdateRenderedAttributes();

    TransferLineStylePropertiesToWindow();

    wxString msg = d->CreateBlockScopeMessage(_("Border changes"));
    m_bordersWillApplyToCtrl->SetLabel(msg);

    return true;
}

/*!
 * Get bitmap resources
 */

#if HAVE_BITMAPBUNDLE
#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), this)
#endif

wxBitmap wxRichTextTablePropertiesBordersPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval

#if HAVE_BITMAPBUNDLE
    if (name == wxT("borders_none15x15.xpm"))
    {
        wxBitmap bitmap(ART_BITMAP(wxART_RICHTEXT_BORDERS_NONE));
        return bitmap;
    }
    else if (name == wxT("borders_outline15x15.xpm"))
    {
        wxBitmap bitmap(ART_BITMAP(wxART_RICHTEXT_BORDERS_OUTLINE));
        return bitmap;
    }
    else if (name == wxT("borders_outline_horizontal15x15.xpm"))
    {
        wxBitmap bitmap(ART_BITMAP(wxART_RICHTEXT_BORDERS_OUTLINE_HORIZONTAL));
        return bitmap;
    }
    else if (name == wxT("borders_all15x15.xpm"))
    {
        wxBitmap bitmap(ART_BITMAP(wxART_RICHTEXT_BORDERS_ALL));
        return bitmap;
    }    
#endif

    // XPM fallbacks

////@begin wxRichTextTablePropertiesBordersPage bitmap retrieval
    wxUnusedVar(name);
    if (name == wxT("borders_none15x15.xpm"))
    {
        wxBitmap bitmap(borders_none15x15_xpm);
        return bitmap;
    }
    else if (name == wxT("borders_outline15x15.xpm"))
    {
        wxBitmap bitmap(borders_outline15x15_xpm);
        return bitmap;
    }
    else if (name == wxT("borders_outline_horizontal15x15.xpm"))
    {
        wxBitmap bitmap(borders_outline_horizontal15x15_xpm);
        return bitmap;
    }
    else if (name == wxT("borders_all15x15.xpm"))
    {
        wxBitmap bitmap(borders_all15x15_xpm);
        return bitmap;
    }
    return wxNullBitmap;
////@end wxRichTextTablePropertiesBordersPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesBordersPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesBordersPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesBordersPage icon retrieval
}

// Set the border controls
void wxRichTextTablePropertiesBordersPage::SetBorderValue(wxTextAttrBorder& border, wxTextCtrl* widthValueCtrl, wxComboBox* widthUnitsCtrl, wxCheckBox* checkBox,
        wxComboBox* styleCtrl, wxRichTextColourSwatchCtrl* colourCtrl, const wxArrayInt& borderStyles)
{
    if (!border.IsValid())
    {
        if (checkBox)
            checkBox->Set3StateValue(wxCHK_UNDETERMINED);
        widthValueCtrl->SetValue(wxT("0"));
        widthUnitsCtrl->SetSelection(0);
        colourCtrl->SetColour(*wxBLACK);
        colourCtrl->Refresh();
        styleCtrl->SetSelection(0);
    }
    else
    {
        wxArrayInt units;
        units.Add(wxTEXT_ATTR_UNITS_PIXELS);
        units.Add(wxTEXT_ATTR_UNITS_TENTHS_MM);
        units.Add(wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
        
        wxRichTextFormattingDialog::SetDimensionValue(border.GetWidth(), widthValueCtrl, widthUnitsCtrl, checkBox, & units);

        int sel = borderStyles.Index(border.GetStyle());
        if (sel == -1)
            sel = 1;
        styleCtrl->SetSelection(sel);        
        colourCtrl->SetColour(border.GetColour());
        colourCtrl->Refresh();

        if (checkBox)
        {
            if (sel == 0)
                checkBox->Set3StateValue(wxCHK_UNCHECKED);
            else
                checkBox->Set3StateValue(wxCHK_CHECKED);
        }
    }
}

// Get data from the border controls
void wxRichTextTablePropertiesBordersPage::GetBorderValue(wxTextAttrBorder& border, wxTextCtrl* widthValueCtrl, wxComboBox* widthUnitsCtrl, wxCheckBox* checkBox,
        wxComboBox* styleCtrl, wxRichTextColourSwatchCtrl* colourCtrl, const wxArrayInt& borderStyles)
{
    wxArrayInt units;
    units.Add(wxTEXT_ATTR_UNITS_PIXELS);
    units.Add(wxTEXT_ATTR_UNITS_TENTHS_MM);
    units.Add(wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);

    wxRichTextFormattingDialog::GetDimensionValue(border.GetWidth(), widthValueCtrl, widthUnitsCtrl, checkBox, & units);

    int sel = styleCtrl->GetSelection();
    border.SetColour(colourCtrl->GetColour());

    if (checkBox && checkBox->Get3StateValue() == wxCHK_UNDETERMINED)
    {
        // When we apply the attributes, we won't apply this one, to leave the original unchanged.
        border.Reset();
        // borderToReset.Reset();
    }
    else if (checkBox && checkBox->Get3StateValue() == wxCHK_UNCHECKED)
    {
        // We make a note to reset this attribute.
        // borderToReset.GetWidth().MakeValid();
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);
    }
    else
    {
        // borderToReset.Reset(); // Don't reset this, in case we were going to previously.
        if (sel != -1)
            border.SetStyle(borderStyles[sel]);
    }
}

// Is this border present?
bool wxRichTextTablePropertiesBordersPage::IsBorderPresent(const wxTextAttrBorder& border)
{
    return border.HasStyle() && border.GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE;
}

// Transfer line style properties from window
bool wxRichTextTablePropertiesBordersPage::TransferLineStylePropertiesFromWindow()
{
    GetBorderValue(m_lineProperties, m_lineWidthCtrl, m_lineUnitsCtrl, NULL, m_lineStyleCtrl, m_lineColourCtrl, m_borderStyles);

    return true;
}

// Transfer line style properties to window
bool wxRichTextTablePropertiesBordersPage::TransferLineStylePropertiesToWindow()
{
    m_ignoreEvents = true;
    SetBorderValue(m_lineProperties, m_lineWidthCtrl, m_lineUnitsCtrl, NULL, m_lineStyleCtrl, m_lineColourCtrl, m_borderStyles);
    m_ignoreEvents = false;

    return true;
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_WIDTH
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogLineWidthTextUpdated( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        TransferLineStylePropertiesFromWindow();
        m_bordersCtrl->SetCurrentBorderAttributes(m_lineProperties);
    }
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_UNITS
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogLineUnitsSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        TransferLineStylePropertiesFromWindow();
        m_bordersCtrl->SetCurrentBorderAttributes(m_lineProperties);
    }
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_STYLE
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogLineStyleSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        TransferLineStylePropertiesFromWindow();
        m_bordersCtrl->SetCurrentBorderAttributes(m_lineProperties);
    }
}

void wxRichTextTablePropertiesBordersPage::OnLineColourSwatch(wxCommandEvent& event)
{
    if (!m_ignoreEvents)
    {
        TransferLineStylePropertiesFromWindow();
        m_bordersCtrl->SetCurrentBorderAttributes(m_lineProperties);
    }
}

void wxRichTextTablePropertiesBordersPage::OnBorderClick(wxCommandEvent& event)
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxRichTextTablePropertiesData& data = d->m_data;

    if (event.GetInt() > -1)
    { 
        m_lineProperties = * (m_bordersCtrl->GetBorder(event.GetInt()));
        TransferLineStylePropertiesToWindow();
        m_bordersCtrl->SetCurrentBorderAttributes(m_lineProperties);
    }
    else
    {
        // Make our attributes reflect the ones in the control
        data.m_borderAttr = m_bordersCtrl->GetBorderAttributes();
        data.m_dividerAttr = m_bordersCtrl->GetDividerAttributes();
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_SET_ALL_LINE_PROPERTIES
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogSetAllLinePropertiesClick( wxCommandEvent& event )
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxRichTextTablePropertiesData& data = d->m_data;

    if (data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft().HasStyle() && data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft().GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
        data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft() = m_lineProperties;
    if (data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop().HasStyle() && data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop().GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
        data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop() = m_lineProperties;
    if (data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight().HasStyle() && data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight().GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
        data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight() = m_lineProperties;
    if (data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom().HasStyle() && data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom().GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
        data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom() = m_lineProperties;

    if (data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft().HasStyle() && data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft().GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
        data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft() = m_lineProperties;
    if (data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop().HasStyle() && data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop().GetStyle() != wxTEXT_BOX_ATTR_BORDER_NONE)
        data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop() = m_lineProperties;

    m_bordersCtrl->SetBorderAttributes(data.m_borderAttr);
    m_bordersCtrl->SetDividerAttributes(data.m_dividerAttr);
    m_bordersCtrl->UpdateControl();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_RESTORE_BORDERS
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogRestoreBordersClick( wxCommandEvent& event )
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxRichTextTablePropertiesData& data = d->m_data;
    wxRichTextTablePropertiesData& originalData = d->m_originalData;

    data.m_borderAttr = originalData.m_borderAttr;
    data.m_dividerAttr = originalData.m_dividerAttr;

    m_bordersCtrl->SetBorderAttributes(data.m_borderAttr);
    m_bordersCtrl->SetDividerAttributes(data.m_dividerAttr);
    m_bordersCtrl->UpdateControl();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDER_TIPS
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBorderTipsClick( wxCommandEvent& event )
{
    wxString msg;
    msg += _("Click on a line to cycle through line/no line/no change.\n\n");
    msg += _("The line will take on the new line properties when it is clicked.\n\n");
    msg += _("Right-click or control-click to update a line to the current line properties, or click Set Properties for All to change the style for all lines.\n\n");
    msg += _("Shift-click over a line to transfer that line's properties to the width, style and colour controls.\n\n");
    msg += _("Lines that won't be changed are shown as thick grey lines.");
    
    wxMessageBox(msg, _("Borders"), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_NONE
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersNoneClick( wxCommandEvent& event )
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxRichTextTablePropertiesData& data = d->m_data;
    
    wxTextAttrBorder noBorder;
    noBorder.SetWidth(0);
    noBorder.SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);

    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft() = noBorder;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop() = noBorder;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight() = noBorder;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom() = noBorder;

    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft() = noBorder;
    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop() = noBorder;

    m_bordersCtrl->SetBorderAttributes(data.m_borderAttr);
    m_bordersCtrl->SetDividerAttributes(data.m_dividerAttr);
    m_bordersCtrl->UpdateControl();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersOutlineClick( wxCommandEvent& event )
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxRichTextTablePropertiesData& data = d->m_data;
    
    wxTextAttrBorder noBorder;
    noBorder.SetWidth(0);
    noBorder.SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);

    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom() = m_lineProperties;

    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft() = noBorder;
    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop() = noBorder;

    m_bordersCtrl->SetBorderAttributes(data.m_borderAttr);
    m_bordersCtrl->SetDividerAttributes(data.m_dividerAttr);
    m_bordersCtrl->UpdateControl();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE_HORIZONTAL
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersOutlineHorizontalClick( wxCommandEvent& event )
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxRichTextTablePropertiesData& data = d->m_data;
    
    wxTextAttrBorder noBorder;
    noBorder.SetWidth(0);
    noBorder.SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);

    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom() = m_lineProperties;

    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft() = noBorder;
    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop() = m_lineProperties;

    m_bordersCtrl->SetBorderAttributes(data.m_borderAttr);
    m_bordersCtrl->SetDividerAttributes(data.m_dividerAttr);
    m_bordersCtrl->UpdateControl();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_ALL
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogBordersAllClick( wxCommandEvent& event )
{
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxRichTextTablePropertiesData& data = d->m_data;
    
    wxTextAttrBorder noBorder;
    noBorder.SetWidth(0);
    noBorder.SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);

    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetLeft() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetTop() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetRight() = m_lineProperties;
    data.m_borderAttr.GetTextBoxAttr().GetBorder().GetBottom() = m_lineProperties;

    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetLeft() = m_lineProperties;
    data.m_dividerAttr.GetTextBoxAttr().GetBorder().GetTop() = m_lineProperties;

    m_bordersCtrl->SetBorderAttributes(data.m_borderAttr);
    m_bordersCtrl->SetDividerAttributes(data.m_dividerAttr);
    m_bordersCtrl->UpdateControl();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_CONTROL
 */

void wxRichTextTablePropertiesBordersPage::OnRichtexttablepropertiesdialogUpdateEditable( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxRichTextTablePropertiesSpacingPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesSpacingPage, wxPanel )

/*!
 * wxRichTextTablePropertiesSpacingPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesSpacingPage, wxPanel )

////@begin wxRichTextTablePropertiesSpacingPage event table entries
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING_UNITS, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_RIGHT_PADDING, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_RIGHT_PADDING_UNITS, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING_UNITS, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING_UNITS, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_WRAP_TEXT, wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate )
////@end wxRichTextTablePropertiesSpacingPage event table entries

END_EVENT_TABLE()

/*!
 * wxRichTextTablePropertiesSpacingPage constructors
 */

wxRichTextTablePropertiesSpacingPage::wxRichTextTablePropertiesSpacingPage()
{
    Init();
}

wxRichTextTablePropertiesSpacingPage::wxRichTextTablePropertiesSpacingPage(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wxRichTextTablePropertiesSpacingPage creator
 */

bool wxRichTextTablePropertiesSpacingPage::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
////@begin wxRichTextTablePropertiesSpacingPage creation
    wxPanel::Create(parent, id, pos, size, style);
    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wxRichTextTablePropertiesSpacingPage creation
    return true;
}

/*!
 * wxRichTextTablePropertiesSpacingPage destructor
 */

wxRichTextTablePropertiesSpacingPage::~wxRichTextTablePropertiesSpacingPage()
{
////@begin wxRichTextTablePropertiesSpacingPage destruction
////@end wxRichTextTablePropertiesSpacingPage destruction
}

/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesSpacingPage::Init()
{
////@begin wxRichTextTablePropertiesSpacingPage member initialisation
#if defined(__NONE__)
    m_applySpacingCtrl = NULL;
#endif
    m_leftPaddingCheckbox = NULL;
    m_paddingLeft = NULL;
    m_unitsPaddingLeft = NULL;
    m_rightPaddingCheckbox = NULL;
    m_paddingRight = NULL;
    m_unitsPaddingRight = NULL;
    m_topPaddingCheckbox = NULL;
    m_paddingTop = NULL;
    m_unitsPaddingTop = NULL;
    m_bottomPaddingCheckbox = NULL;
    m_paddingBottom = NULL;
    m_unitsPaddingBottom = NULL;
    m_wrapTextCtrl = NULL;
    m_applyChangesToCtrl = NULL;
////@end wxRichTextTablePropertiesSpacingPage member initialisation
}

/*!
 * Control creation for wxRichTextTablePropertiesSpacingPage
 */

void wxRichTextTablePropertiesSpacingPage::CreateControls()
{    
////@begin wxRichTextTablePropertiesSpacingPage content construction
    wxRichTextTablePropertiesSpacingPage* itemPanel107 = this;

    wxBoxSizer* itemBoxSizer108 = new wxBoxSizer(wxVERTICAL);
    itemPanel107->SetSizer(itemBoxSizer108);

    wxBoxSizer* itemBoxSizer109 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer108->Add(itemBoxSizer109, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer110 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer109->Add(itemBoxSizer110, 0, wxGROW, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxStaticText* itemStaticText111 = new wxStaticText( itemPanel107, wxID_STATIC, _("Spacing to cell contents"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText111->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer110->Add(itemStaticText111, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine112 = new wxStaticLine( itemPanel107, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer110->Add(itemStaticLine112, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    itemBoxSizer109->Add(wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel107, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

#if defined(__NONE__)
    m_applySpacingCtrl = new wxCheckBox( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_APPLY_SPACING, _("&Apply spacing"), wxDefaultPosition, wxDefaultSize, 0 );
    m_applySpacingCtrl->SetValue(false);
    itemBoxSizer109->Add(m_applySpacingCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

#endif

    wxBoxSizer* itemBoxSizer115 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer109->Add(itemBoxSizer115, 0, wxGROW, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

#if defined(__NONE__)
    itemBoxSizer115->Add(wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel107, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

#endif

    wxFlexGridSizer* itemFlexGridSizer117 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer115->Add(itemFlexGridSizer117, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_leftPaddingCheckbox = new wxStaticText( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING_CHECKBOX, _("&Left:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer117->Add(m_leftPaddingCheckbox, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer119 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer117->Add(itemBoxSizer119, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_paddingLeft = new wxTextCtrl( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(43, -1)), 0 );
    m_paddingLeft->SetHelpText(_("The left spacing size."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_paddingLeft->SetToolTip(_("The left spacing size."));
    itemBoxSizer119->Add(m_paddingLeft, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxArrayString m_unitsPaddingLeftStrings;
    m_unitsPaddingLeftStrings.Add(_("px"));
    m_unitsPaddingLeftStrings.Add(_("cm"));
    m_unitsPaddingLeft = new wxComboBox( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING_UNITS, _("px"), wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(40, -1)), m_unitsPaddingLeftStrings, wxCB_READONLY );
    m_unitsPaddingLeft->SetStringSelection(_("px"));
    m_unitsPaddingLeft->SetHelpText(_("Units for the left spacing."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_unitsPaddingLeft->SetToolTip(_("Units for the left spacing."));
    itemBoxSizer119->Add(m_unitsPaddingLeft, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_rightPaddingCheckbox = new wxStaticText( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_PADDING_CHECKBOX, _("&Right:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer117->Add(m_rightPaddingCheckbox, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer123 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer117->Add(itemBoxSizer123, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_paddingRight = new wxTextCtrl( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_RIGHT_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(43, -1)), 0 );
    m_paddingRight->SetHelpText(_("The right spacing size."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_paddingRight->SetToolTip(_("The right spacing size."));
    itemBoxSizer123->Add(m_paddingRight, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxArrayString m_unitsPaddingRightStrings;
    m_unitsPaddingRightStrings.Add(_("px"));
    m_unitsPaddingRightStrings.Add(_("cm"));
    m_unitsPaddingRight = new wxComboBox( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_RIGHT_PADDING_UNITS, _("px"), wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(40, -1)), m_unitsPaddingRightStrings, wxCB_READONLY );
    m_unitsPaddingRight->SetStringSelection(_("px"));
    m_unitsPaddingRight->SetHelpText(_("Units for the right spacing."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_unitsPaddingRight->SetToolTip(_("Units for the right spacing."));
    itemBoxSizer123->Add(m_unitsPaddingRight, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_topPaddingCheckbox = new wxStaticText( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING_CHECKBOX, _("&Top:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer117->Add(m_topPaddingCheckbox, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer127 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer117->Add(itemBoxSizer127, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_paddingTop = new wxTextCtrl( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(43, -1)), 0 );
    m_paddingTop->SetHelpText(_("The top spacing size."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_paddingTop->SetToolTip(_("The top spacing size."));
    itemBoxSizer127->Add(m_paddingTop, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxArrayString m_unitsPaddingTopStrings;
    m_unitsPaddingTopStrings.Add(_("px"));
    m_unitsPaddingTopStrings.Add(_("cm"));
    m_unitsPaddingTop = new wxComboBox( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING_UNITS, _("px"), wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(40, -1)), m_unitsPaddingTopStrings, wxCB_READONLY );
    m_unitsPaddingTop->SetStringSelection(_("px"));
    m_unitsPaddingTop->SetHelpText(_("Units for the top spacing."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_unitsPaddingTop->SetToolTip(_("Units for the top spacing."));
    itemBoxSizer127->Add(m_unitsPaddingTop, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_bottomPaddingCheckbox = new wxStaticText( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING_CHECKBOX, _("&Bottom:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer117->Add(m_bottomPaddingCheckbox, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer131 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer117->Add(itemBoxSizer131, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_paddingBottom = new wxTextCtrl( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(43, -1)), 0 );
    m_paddingBottom->SetHelpText(_("The bottom spacing size."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_paddingBottom->SetToolTip(_("The bottom spacing size."));
    itemBoxSizer131->Add(m_paddingBottom, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    wxArrayString m_unitsPaddingBottomStrings;
    m_unitsPaddingBottomStrings.Add(_("px"));
    m_unitsPaddingBottomStrings.Add(_("cm"));
    m_unitsPaddingBottom = new wxComboBox( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING_UNITS, _("px"), wxDefaultPosition, wxDLG_UNIT(itemPanel107, wxSize(40, -1)), m_unitsPaddingBottomStrings, wxCB_READONLY );
    m_unitsPaddingBottom->SetStringSelection(_("px"));
    m_unitsPaddingBottom->SetHelpText(_("Units for the bottom spacing."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_unitsPaddingBottom->SetToolTip(_("Units for the bottom spacing."));
    itemBoxSizer131->Add(m_unitsPaddingBottom, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    itemFlexGridSizer117->Add(wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel107, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_wrapTextCtrl = new wxCheckBox( itemPanel107, ID_RICHTEXTTABLEPROPERTIESDIALOG_WRAP_TEXT, _("&Wrap text"), wxDefaultPosition, wxDefaultSize, 0 );
    m_wrapTextCtrl->SetValue(false);
    m_wrapTextCtrl->SetHelpText(_("Clear to keep cell content all on one line, if possible."));
    if (wxRichTextTablePropertiesSpacingPage::ShowToolTips())
        m_wrapTextCtrl->SetToolTip(_("Clear to keep cell content all on one line, if possible."));
    itemFlexGridSizer117->Add(m_wrapTextCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    itemBoxSizer109->Add(wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel107, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    m_applyChangesToCtrl = new wxStaticText( itemPanel107, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    itemBoxSizer109->Add(m_applyChangesToCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel107, wxSize(3, -1)).x);

    // Set validators
    m_wrapTextCtrl->SetValidator( wxGenericValidator(& wxRichTextTablePropertiesDialog::Get(this)->m_data.m_wrapText) );
////@end wxRichTextTablePropertiesSpacingPage content construction

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    wxString msg = d->CreateBlockScopeMessage(_("Changes"));
    m_applyChangesToCtrl->SetLabel(msg);
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextTablePropertiesSpacingPage::ShowToolTips()
{
    return wxRichTextTablePropertiesDialog::Get(this)->ShowToolTips();
}

// Transfer data
bool wxRichTextTablePropertiesSpacingPage::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();
    
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    wxRichTextFormattingDialog::GetDimensionValue(d->m_data.m_cellPadding.GetLeft(),
        m_paddingLeft, m_unitsPaddingLeft, NULL);
    wxRichTextFormattingDialog::GetDimensionValue(d->m_data.m_cellPadding.GetTop(),
        m_paddingTop, m_unitsPaddingTop, NULL);    
    wxRichTextFormattingDialog::GetDimensionValue(d->m_data.m_cellPadding.GetRight(),
        m_paddingRight, m_unitsPaddingRight, NULL);
    wxRichTextFormattingDialog::GetDimensionValue(d->m_data.m_cellPadding.GetBottom(),
        m_paddingBottom, m_unitsPaddingBottom, NULL);    
        
    return true;
}
    
// Transfer data
bool wxRichTextTablePropertiesSpacingPage::TransferDataToWindow()
{
    wxPanel::TransferDataToWindow();

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);

    wxRichTextFormattingDialog::SetDimensionValue(d->m_data.m_cellPadding.GetLeft(),
        m_paddingLeft, m_unitsPaddingLeft, NULL);
    wxRichTextFormattingDialog::SetDimensionValue(d->m_data.m_cellPadding.GetTop(),
        m_paddingTop, m_unitsPaddingTop, NULL);    
    wxRichTextFormattingDialog::SetDimensionValue(d->m_data.m_cellPadding.GetRight(),
        m_paddingRight, m_unitsPaddingRight, NULL);
    wxRichTextFormattingDialog::SetDimensionValue(d->m_data.m_cellPadding.GetBottom(),
        m_paddingBottom, m_unitsPaddingBottom, NULL);    
    
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTablePropertiesSpacingPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTablePropertiesSpacingPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTablePropertiesSpacingPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesSpacingPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesSpacingPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesSpacingPage icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_WRAP_TEXT
 */

void wxRichTextTablePropertiesSpacingPage::OnRichtexttablepropertiesdialogEditableUpdate( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

/*!
 * wxRichTextTablePropertiesBackgroundPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesBackgroundPage, wxPanel )

/*!
 * wxRichTextTablePropertiesBackgroundPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesBackgroundPage, wxPanel )

////@begin wxRichTextTablePropertiesBackgroundPage event table entries
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_COLOUR, wxRichTextTablePropertiesBackgroundPage::OnRichtexttablepropertiesdialogEditableUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_BACKGROUND, wxRichTextTablePropertiesBackgroundPage::OnRichtexttablepropertiesdialogEditableUpdate )
////@end wxRichTextTablePropertiesBackgroundPage event table entries

END_EVENT_TABLE()

/*!
 * wxRichTextTablePropertiesBackgroundPage constructors
 */

wxRichTextTablePropertiesBackgroundPage::wxRichTextTablePropertiesBackgroundPage()
{
    Init();
}

wxRichTextTablePropertiesBackgroundPage::wxRichTextTablePropertiesBackgroundPage(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wxRichTextTablePropertiesBackgroundPage creator
 */

bool wxRichTextTablePropertiesBackgroundPage::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
////@begin wxRichTextTablePropertiesBackgroundPage creation
    wxPanel::Create(parent, id, pos, size, style);
    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wxRichTextTablePropertiesBackgroundPage creation
    return true;
}

/*!
 * wxRichTextTablePropertiesBackgroundPage destructor
 */

wxRichTextTablePropertiesBackgroundPage::~wxRichTextTablePropertiesBackgroundPage()
{
////@begin wxRichTextTablePropertiesBackgroundPage destruction
////@end wxRichTextTablePropertiesBackgroundPage destruction
}

/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesBackgroundPage::Init()
{
////@begin wxRichTextTablePropertiesBackgroundPage member initialisation
    m_backgroundColourCtrl = NULL;
    m_clearBackgroundCtrl = NULL;
    m_backgroundColourAppliesToCtrl = NULL;
////@end wxRichTextTablePropertiesBackgroundPage member initialisation
}

/*!
 * Control creation for wxRichTextTablePropertiesBackgroundPage
 */

void wxRichTextTablePropertiesBackgroundPage::CreateControls()
{    
////@begin wxRichTextTablePropertiesBackgroundPage content construction
    wxRichTextTablePropertiesBackgroundPage* itemPanel138 = this;

    wxBoxSizer* itemBoxSizer139 = new wxBoxSizer(wxVERTICAL);
    itemPanel138->SetSizer(itemBoxSizer139);

    wxBoxSizer* itemBoxSizer140 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer139->Add(itemBoxSizer140, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer141 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer140->Add(itemBoxSizer141, 0, wxGROW, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    wxStaticText* itemStaticText142 = new wxStaticText( itemPanel138, wxID_STATIC, _("Background colour"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText142->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer141->Add(itemStaticText142, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine143 = new wxStaticLine( itemPanel138, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer141->Add(itemStaticLine143, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    itemBoxSizer140->Add(wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel138, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer145 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer140->Add(itemFlexGridSizer145, 0, wxGROW, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    wxStaticText* itemStaticText146 = new wxStaticText( itemPanel138, wxID_STATIC, _("C&olour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer145->Add(itemStaticText146, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    m_backgroundColourCtrl = new wxRichTextColourSwatchCtrl( itemPanel138, ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_COLOUR, wxDefaultPosition, wxDLG_UNIT(itemPanel138, wxSize(133, 25)), wxBORDER_THEME );
    m_backgroundColourCtrl->SetHelpText(_("The background colour."));
    if (wxRichTextTablePropertiesBackgroundPage::ShowToolTips())
        m_backgroundColourCtrl->SetToolTip(_("The background colour."));
    itemFlexGridSizer145->Add(m_backgroundColourCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    itemFlexGridSizer145->Add(wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel138, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    m_clearBackgroundCtrl = new wxCheckBox( itemPanel138, ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_BACKGROUND, _("Clear &background"), wxDefaultPosition, wxDefaultSize, 0 );
    m_clearBackgroundCtrl->SetValue(false);
    m_clearBackgroundCtrl->SetHelpText(_("Check to clear the background colour."));
    if (wxRichTextTablePropertiesBackgroundPage::ShowToolTips())
        m_clearBackgroundCtrl->SetToolTip(_("Check to clear the background colour."));
    itemFlexGridSizer145->Add(m_clearBackgroundCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    itemFlexGridSizer145->AddGrowableCol(1);

    itemBoxSizer140->Add(wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel138, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

    m_backgroundColourAppliesToCtrl = new wxStaticText( itemPanel138, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    itemBoxSizer140->Add(m_backgroundColourAppliesToCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel138, wxSize(3, -1)).x);

////@end wxRichTextTablePropertiesBackgroundPage content construction

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    wxString msg = d->CreateBlockScopeMessage(_("Background colour changes"));
    m_backgroundColourAppliesToCtrl->SetLabel(msg);

    m_clearBackgroundCtrl->SetValue(false);
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextTablePropertiesBackgroundPage::ShowToolTips()
{
    return wxRichTextTablePropertiesDialog::Get(this)->ShowToolTips();
}

// Transfer data
bool wxRichTextTablePropertiesBackgroundPage::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();
    
    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    d->m_data.m_backgroundColour = m_backgroundColourCtrl->GetColour();

    if (m_clearBackgroundCtrl->GetValue())
        d->m_data.m_backgroundColour = wxColour();

    return true;
}
    
// Transfer data
bool wxRichTextTablePropertiesBackgroundPage::TransferDataToWindow()
{
    wxPanel::TransferDataToWindow();

    wxRichTextTablePropertiesDialog* d = wxRichTextTablePropertiesDialog::Get(this);
    m_backgroundColourCtrl->SetColour(d->m_data.m_backgroundColour);
    m_backgroundColourCtrl->Refresh();
    
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTablePropertiesBackgroundPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTablePropertiesBackgroundPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTablePropertiesBackgroundPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesBackgroundPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesBackgroundPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesBackgroundPage icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_COLOUR
 */

void wxRichTextTablePropertiesBackgroundPage::OnRichtexttablepropertiesdialogEditableUpdate( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

#if 0

/*!
 * wxRichTextTablePropertiesAdvancedPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesAdvancedPage, wxPanel )

/*!
 * wxRichTextTablePropertiesAdvancedPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesAdvancedPage, wxPanel )

////@begin wxRichTextTablePropertiesAdvancedPage event table entries
#if defined(__NONE__)
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_ID, wxRichTextTablePropertiesAdvancedPage::OnRichtexttablepropertiesdialogEditableUpdate )
#endif

#if defined(__NONE__)
    EVT_UPDATE_UI( ID_RICHTEXTTABLEPROPERTIESDIALOG_CLASS, wxRichTextTablePropertiesAdvancedPage::OnRichtexttablepropertiesdialogEditableUpdate )
#endif

////@end wxRichTextTablePropertiesAdvancedPage event table entries

END_EVENT_TABLE()


/*!
 * wxRichTextTablePropertiesAdvancedPage constructors
 */

wxRichTextTablePropertiesAdvancedPage::wxRichTextTablePropertiesAdvancedPage()
{
    Init();
}

wxRichTextTablePropertiesAdvancedPage::wxRichTextTablePropertiesAdvancedPage(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wxRichTextTablePropertiesAdvancedPage creator
 */

bool wxRichTextTablePropertiesAdvancedPage::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
////@begin wxRichTextTablePropertiesAdvancedPage creation
    wxPanel::Create(parent, id, pos, size, style);
    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wxRichTextTablePropertiesAdvancedPage creation
    return true;
}

/*!
 * wxRichTextTablePropertiesAdvancedPage destructor
 */

wxRichTextTablePropertiesAdvancedPage::~wxRichTextTablePropertiesAdvancedPage()
{
////@begin wxRichTextTablePropertiesAdvancedPage destruction
////@end wxRichTextTablePropertiesAdvancedPage destruction
}

/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesAdvancedPage::Init()
{
////@begin wxRichTextTablePropertiesAdvancedPage member initialisation
////@end wxRichTextTablePropertiesAdvancedPage member initialisation
}

/*!
 * Control creation for wxRichTextTablePropertiesAdvancedPage
 */

void wxRichTextTablePropertiesAdvancedPage::CreateControls()
{    
////@begin wxRichTextTablePropertiesAdvancedPage content construction
    wxRichTextTablePropertiesAdvancedPage* itemPanel171 = this;

    wxBoxSizer* itemBoxSizer172 = new wxBoxSizer(wxVERTICAL);
    itemPanel171->SetSizer(itemBoxSizer172);

    wxBoxSizer* itemBoxSizer173 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer172->Add(itemBoxSizer173, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer174 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer173->Add(itemBoxSizer174, 0, wxGROW, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxStaticText* itemStaticText175 = new wxStaticText( itemPanel171, wxID_STATIC, _("Advanced properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText175->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer174->Add(itemStaticText175, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine176 = new wxStaticLine( itemPanel171, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer174->Add(itemStaticLine176, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer177 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer173->Add(itemFlexGridSizer177, 0, wxGROW, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxStaticText* itemStaticText178 = new wxStaticText( itemPanel171, wxID_STATIC, _("&Id:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer177->Add(itemStaticText178, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl179 = new wxTextCtrl( itemPanel171, ID_RICHTEXTTABLEPROPERTIESDIALOG_ID, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel171, wxSize(100, -1)), 0 );
    itemTextCtrl179->SetHelpText(_("An optional table identifier."));
    if (wxRichTextTablePropertiesAdvancedPage::ShowToolTips())
        itemTextCtrl179->SetToolTip(_("An optional table identifier."));
    itemFlexGridSizer177->Add(itemTextCtrl179, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxStaticText* itemStaticText180 = new wxStaticText( itemPanel171, wxID_STATIC, _("Cl&ass:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer177->Add(itemStaticText180, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl181 = new wxTextCtrl( itemPanel171, ID_RICHTEXTTABLEPROPERTIESDIALOG_CLASS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel171, wxSize(100, -1)), 0 );
    itemTextCtrl181->SetHelpText(_("Optional CSS class."));
    if (wxRichTextTablePropertiesAdvancedPage::ShowToolTips())
        itemTextCtrl181->SetToolTip(_("Optional CSS class."));
    itemFlexGridSizer177->Add(itemTextCtrl181, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel171, wxSize(3, -1)).x);

    itemFlexGridSizer177->AddGrowableCol(1);

    // Set validators
#if defined(__NONE__)
    itemTextCtrl179->SetValidator( wxGenericValidator(& wxRichTextTablePropertiesDialog::Get(this)->m_data.m_name) );
#endif
#if defined(__NONE__)
    itemTextCtrl181->SetValidator( wxGenericValidator(& wxRichTextTablePropertiesDialog::Get(this)->m_data.m_class) );
#endif
////@end wxRichTextTablePropertiesAdvancedPage content construction
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextTablePropertiesAdvancedPage::ShowToolTips()
{
    return wxRichTextTablePropertiesDialog::Get(this)->ShowToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTablePropertiesAdvancedPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTablePropertiesAdvancedPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTablePropertiesAdvancedPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesAdvancedPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesAdvancedPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesAdvancedPage icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_ID
 */

void wxRichTextTablePropertiesAdvancedPage::OnRichtexttablepropertiesdialogEditableUpdate( wxUpdateUIEvent& event )
{
    event.Enable(wxRichTextTablePropertiesDialog::Get(this)->GetEditable());
}

#endif


/*!
 * wxRichTextTablePropertiesDescriptionPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTablePropertiesDescriptionPage, wxPanel )


/*!
 * wxRichTextTablePropertiesDescriptionPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTablePropertiesDescriptionPage, wxPanel )

////@begin wxRichTextTablePropertiesDescriptionPage event table entries
////@end wxRichTextTablePropertiesDescriptionPage event table entries

END_EVENT_TABLE()

/*!
 * wxRichTextTablePropertiesDescriptionPage constructors
 */

wxRichTextTablePropertiesDescriptionPage::wxRichTextTablePropertiesDescriptionPage()
{
    Init();
}

wxRichTextTablePropertiesDescriptionPage::wxRichTextTablePropertiesDescriptionPage(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wxRichTextTablePropertiesDescriptionPage creator
 */

bool wxRichTextTablePropertiesDescriptionPage::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
////@begin wxRichTextTablePropertiesDescriptionPage creation
    wxPanel::Create(parent, id, pos, size, style);
    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wxRichTextTablePropertiesDescriptionPage creation
    return true;
}


/*!
 * wxRichTextTablePropertiesDescriptionPage destructor
 */

wxRichTextTablePropertiesDescriptionPage::~wxRichTextTablePropertiesDescriptionPage()
{
////@begin wxRichTextTablePropertiesDescriptionPage destruction
////@end wxRichTextTablePropertiesDescriptionPage destruction
}

/*!
 * Member initialisation
 */

void wxRichTextTablePropertiesDescriptionPage::Init()
{
////@begin wxRichTextTablePropertiesDescriptionPage member initialisation
    m_titleCtrl = NULL;
    m_descriptionCtrl = NULL;
    m_notesCtrl = NULL;
////@end wxRichTextTablePropertiesDescriptionPage member initialisation
}


/*!
 * Control creation for wxRichTextTablePropertiesDescriptionPage
 */

void wxRichTextTablePropertiesDescriptionPage::CreateControls()
{    
////@begin wxRichTextTablePropertiesDescriptionPage content construction
    wxRichTextTablePropertiesDescriptionPage* itemPanel152 = this;

    wxBoxSizer* itemBoxSizer153 = new wxBoxSizer(wxVERTICAL);
    itemPanel152->SetSizer(itemBoxSizer153);

    wxBoxSizer* itemBoxSizer154 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer153->Add(itemBoxSizer154, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer155 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer154->Add(itemBoxSizer155, 0, wxGROW, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticText* itemStaticText156 = new wxStaticText( itemPanel152, wxID_STATIC, _("Title"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText156->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer155->Add(itemStaticText156, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine157 = new wxStaticLine( itemPanel152, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer155->Add(itemStaticLine157, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    m_titleCtrl = new wxTextCtrl( itemPanel152, ID_RICHTEXTTABLEPROPERTIESDIALOG_TITLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_titleCtrl->SetHelpText(_("A title to be used for accessibility purposes."));
    if (wxRichTextTablePropertiesDescriptionPage::ShowToolTips())
        m_titleCtrl->SetToolTip(_("A title to be used for accessibility purposes."));
    itemBoxSizer154->Add(m_titleCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    itemBoxSizer154->Add(wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel152, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer160 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer154->Add(itemBoxSizer160, 0, wxGROW, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticText* itemStaticText161 = new wxStaticText( itemPanel152, wxID_STATIC, _("Description"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText161->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer160->Add(itemStaticText161, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine162 = new wxStaticLine( itemPanel152, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer160->Add(itemStaticLine162, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    m_descriptionCtrl = new wxTextCtrl( itemPanel152, ID_RICHTEXTTABLEPROPERTIESDIALOG_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel152, wxSize(-1, 37)), wxTE_MULTILINE|wxTE_RICH );
    m_descriptionCtrl->SetHelpText(_("A description to be used for accessibility purposes."));
    if (wxRichTextTablePropertiesDescriptionPage::ShowToolTips())
        m_descriptionCtrl->SetToolTip(_("A description to be used for accessibility purposes."));
    itemBoxSizer154->Add(m_descriptionCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    itemBoxSizer154->Add(wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel152, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer165 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer154->Add(itemBoxSizer165, 0, wxGROW, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticText* itemStaticText166 = new wxStaticText( itemPanel152, wxID_STATIC, _("Notes"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText166->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer165->Add(itemStaticText166, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine167 = new wxStaticLine( itemPanel152, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer165->Add(itemStaticLine167, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    m_notesCtrl = new wxTextCtrl( itemPanel152, ID_RICHTEXTTABLEPROPERTIESDIALOG_NOTES, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel152, wxSize(-1, 37)), wxTE_MULTILINE|wxTE_RICH );
    itemBoxSizer154->Add(m_notesCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticText* itemStaticText169 = new wxStaticText( itemPanel152, wxID_STATIC, _("The title and description are used to help readers with disabilities, and are not generally shown to the sighted reader."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText169->Wrap(wxDLG_UNIT(itemPanel152, wxSize(267, -1)).x);
    itemBoxSizer154->Add(itemStaticText169, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    wxStaticText* itemStaticText170 = new wxStaticText( itemPanel152, wxID_STATIC, _("Notes are purely for reference and do not appear in the finished file."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText170->Wrap(wxDLG_UNIT(itemPanel152, wxSize(267, -1)).x);
    itemBoxSizer154->Add(itemStaticText170, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel152, wxSize(3, -1)).x);

    // Set validators
    m_titleCtrl->SetValidator( wxGenericValidator(& wxRichTextTablePropertiesDialog::Get(this)->m_data.m_title) );
    m_descriptionCtrl->SetValidator( wxGenericValidator(& wxRichTextTablePropertiesDialog::Get(this)->m_data.m_description) );
    m_notesCtrl->SetValidator( wxGenericValidator(& wxRichTextTablePropertiesDialog::Get(this)->m_data.m_notes) );
////@end wxRichTextTablePropertiesDescriptionPage content construction
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextTablePropertiesDescriptionPage::ShowToolTips()
{
    return wxRichTextTablePropertiesDialog::Get(this)->ShowToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTablePropertiesDescriptionPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTablePropertiesDescriptionPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTablePropertiesDescriptionPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTablePropertiesDescriptionPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTablePropertiesDescriptionPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTablePropertiesDescriptionPage icon retrieval
}

