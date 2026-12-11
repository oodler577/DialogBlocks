/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/htmlchecklistbox.cpp
// Purpose:     A fancy checklistbox class
// Author:      Julian Smart
// Modified by: 
// Created:     11/29/2006 10:15:46 AM
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"
#include "wx/fs_mem.h"
#include "datautils/datautils.h"

////@begin includes
////@end includes

#include "uiutils/htmlchecklistbox.h"
#include "uiutils/uiutils.h"
#include "core/wxcompat.h"

#ifdef __WXMAC__
#include "uiutils/bitmaps/checked_mac.xpm"
#include "uiutils/bitmaps/unchecked_mac.xpm"
#else
#include "uiutils/bitmaps/checked.xpm"
#include "uiutils/bitmaps/unchecked.xpm"
#endif

#ifdef __WXMSW__
#include <windows.h>
#include "wx/msw/winundef.h"
#include "wx/msw/uxtheme.h"
#endif

// Get a reasonable themed border style
static wxBorder GetSuitableThemedBorderStyle()
{
#if defined(__WXMSW__)
#if wxUSE_UXTHEME
    // If on Windows XP/Vista, use more appropriate colours.
#if wxCHECK_VERSION(3,0,0)
    if (wxUxThemeIsActive())
#else
    if (wxUxThemeEngine::GetIfActive())
#endif
    {
#if wxCHECK_VERSION(2,8,4)
        return wxBORDER_THEME;
#else
        return wxBORDER_SIMPLE;
#endif
    }
#endif
    return wxBORDER_SUNKEN;
#else
    return wxBORDER_SUNKEN;
#endif
}

void wxHtmlCheckListBoxItem::Copy(const wxHtmlCheckListBoxItem& item)
{
    m_checked = item.m_checked;
    m_id = item.m_id;
    m_label = item.m_label;
    m_description = item.m_description;
    m_keyColour = item.m_keyColour;
}

bool wxHtmlCheckListBoxItem::operator==(const wxHtmlCheckListBoxItem& item) const
{
    return (
        m_checked == item.m_checked &&
        m_id == item.m_id &&
        m_label == item.m_label &&
        m_description == item.m_description &&
        m_keyColour == item.m_keyColour
        );
}

WX_DEFINE_OBJARRAY(wxHtmlCheckListBoxItemArray)

bool wxHtmlCheckListBoxData::operator==(const wxHtmlCheckListBoxData& data) const
{
    if (m_items.GetCount() != data.m_items.GetCount())
        return false;
        
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (!(m_items[i] == data.m_items[i]))
            return false;
    }
    
    return true;
}

void wxHtmlCheckListBoxData::Append(const wxString& label, const wxString& id, const wxString& descr, bool checked, const wxColour& keyColour)
{
    wxHtmlCheckListBoxItem item;
    item.m_label = label;
    item.m_id = id;
    item.m_description = descr;
    item.m_checked = checked;
    item.m_keyColour = keyColour;
    m_items.Add(item);
}

wxHtmlCheckListBoxItem* wxHtmlCheckListBoxData::GetItem(size_t idx) const
{
    if (idx < GetCount())
        return & m_items[idx];
    return NULL;
}

wxHtmlCheckListBoxItem* wxHtmlCheckListBoxData::FindItem(const wxString& id) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_items[i].m_id == id)
            return & m_items[i];
    }
    return NULL;
}

bool wxHtmlCheckListBoxData::IsChecked(size_t idx) const
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        return item->m_checked;
    else
        return false;
}

bool wxHtmlCheckListBoxData::IsChecked(const wxString& id) const
{
    wxHtmlCheckListBoxItem* item = FindItem(id);
    if (item)
        return item->m_checked;
    else
        return false;
}

void wxHtmlCheckListBoxData::SetChecked(const wxString& id, bool checked)
{
    wxHtmlCheckListBoxItem* item = FindItem(id);
    if (item)
        item->m_checked = checked;
}

void wxHtmlCheckListBoxData::SetChecked(size_t idx, bool checked)
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        item->m_checked = checked;
}

wxString wxHtmlCheckListBoxData::GetId(size_t idx) const
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        return item->m_id;
    else
        return wxEmptyString;
}

wxString wxHtmlCheckListBoxData::GetLabel(size_t idx) const
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        return item->m_label;
    else
        return wxEmptyString;
}

wxString wxHtmlCheckListBoxData::GetDescription(size_t idx) const
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        return item->m_description;
    else
        return wxEmptyString;
}

wxColour wxHtmlCheckListBoxData::GetKeyColour(size_t idx) const
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        return item->m_keyColour;
    else
        return wxColour();
}

void wxHtmlCheckListBoxData::SetId(size_t idx, const wxString& id)
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        item->m_id = id;
}

void wxHtmlCheckListBoxData::SetLabel(size_t idx, const wxString& label)
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        item->m_label = label;
}

void wxHtmlCheckListBoxData::SetDescription(size_t idx, const wxString& descr)
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        item->m_description = descr;
}

void wxHtmlCheckListBoxData::SetKeyColour(size_t idx, const wxColour& keyColour)
{
    wxHtmlCheckListBoxItem* item = GetItem(idx);
    if (item)
        item->m_keyColour = keyColour;
}

/*!
 * wxHtmlCheckListBox class
 */

IMPLEMENT_CLASS(wxHtmlCheckListBox, wxHtmlListBox)

BEGIN_EVENT_TABLE(wxHtmlCheckListBox, wxHtmlListBox)
    EVT_LEFT_DOWN(wxHtmlCheckListBox::OnLeftDown)
    EVT_KEY_DOWN(wxHtmlCheckListBox::OnChar)
END_EVENT_TABLE()

#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), this)

int wxHtmlCheckListBox::sm_instanceCount = 0;

wxHtmlCheckListBox::wxHtmlCheckListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    wxBorder borderStyle = (wxBorder) (style & wxBORDER_MASK);
    if (borderStyle == wxBORDER_DEFAULT)
        style |= GetSuitableThemedBorderStyle();

    Init();

    wxHtmlListBox::Create(parent, id, pos, size, style);

    sm_instanceCount ++;

    wxBitmap bitmap1;
    wxBitmap bitmap2;
    bool found = false;

#if defined(__WXOSX_COCOA__)
    // Don't use scaling if wxHTML won't respond to it (i.e. bypass forced retina scaling
    // if no actual retina display).
    // Have to use HiDPI::OSXGetContentScaleFactor because at this point we don't
    // have a valid window. No, we've moved it after window creation now.
    //if (HiDPI::OSXGetContentScaleFactor() <= 1.0)
    if (GetContentScaleFactor() <= 1.0)
    {
        bool usingScaling = HiDPI::UsingScaling();
        HiDPI::SetUsingScaling(false);

        bitmap1 = ART_BITMAP(wxART_CHECKBOX_CHECKED);
        bitmap2 = ART_BITMAP(wxART_CHECKBOX_UNCHECKED);

        HiDPI::SetUsingScaling(usingScaling);
    }
    else
#endif
    {
        bitmap1 = ART_BITMAP(wxART_CHECKBOX_CHECKED);
        bitmap2 = ART_BITMAP(wxART_CHECKBOX_UNCHECKED);
    }

    if (bitmap1.IsOk() && bitmap2.IsOk())
        found = true;

    // Fallback/old-style art
    if (!found)
    {
#ifdef __WXMAC__
        bitmap1 = wxBitmap(checked_mac_xpm);
        bitmap2 = wxBitmap(unchecked_mac_xpm);
#else
        bitmap1 = wxBitmap(checked_xpm);
        bitmap2 = wxBitmap(unchecked_xpm);
#endif
    }

#if wxCHECK_VERSION(3,0,0)
    if (sm_instanceCount == 1)
    {
        // Add a transparent spacer
        wxImage image(2, 2, true);
        image.SetMaskColour(0, 0, 0);
        image.InitAlpha();
        wxMemoryFSHandler::AddFile(wxT("htmlchecklistbox_spacer.png"), image, wxBITMAP_TYPE_PNG);
    }
#endif

    wxString checkedName(wxT("htmlchecklistbox_checked.png"));
    wxString uncheckedName(wxT("htmlchecklistbox_unchecked.png"));

    // We might be in always-on retina mode, even if the current display doesn't
    // merit it, and the wxHTML code only looks at GetContentScaleFactor(), so
    // ensure we will match what wxHTML is doing.
#if defined(__WXOSX_COCOA__)
    if (GetContentScaleFactor() > 1.0)
#endif
    {
        checkedName = HiDPI::MakeScaledBitmapName(checkedName, bitmap1);
        uncheckedName = HiDPI::MakeScaledBitmapName(uncheckedName, bitmap2);
    }

    if (sm_instanceCount == 1)
    {
        wxMemoryFSHandler::AddFile(checkedName, bitmap1, wxBITMAP_TYPE_PNG);
        wxMemoryFSHandler::AddFile(uncheckedName, bitmap2, wxBITMAP_TYPE_PNG);
    }

    SetIntrusiveSelection(true);
}

wxHtmlCheckListBox::~wxHtmlCheckListBox()
{
    if (sm_instanceCount == 1)
    {
        wxLogNull logNull;
        wxMemoryFSHandler::RemoveFile(wxT("htmlchecklistbox_checked.png"));
        wxMemoryFSHandler::RemoveFile(wxT("htmlchecklistbox_unchecked.png"));
        wxMemoryFSHandler::RemoveFile(wxT("htmlchecklistbox_checked@2x.png"));
        wxMemoryFSHandler::RemoveFile(wxT("htmlchecklistbox_unchecked@2x.png"));

#if wxCHECK_VERSION(3,0,0)
        wxMemoryFSHandler::RemoveFile(wxT("htmlchecklistbox_spacer.png"));
#endif
    }

    sm_instanceCount --;
}

void wxHtmlCheckListBox::Init()
{
    m_showCheckBoxes = true;
    m_showKeyColours = false;
    m_convertToHTML = true;
    m_descriptionIndent = 0;
    m_labelTextSizeIncrement = 0;
    m_descriptionTextSizeIncrement = -1;

    if (UIUtilities::UsingDarkTheme())
        m_descriptionTextColour = UIUtilities::GetWindowText2DarkTheme();
    else
        m_descriptionTextColour = UIUtilities::GetWindowText2();
}

// Set whether the selection will be highlighted clearly
void wxHtmlCheckListBox::SetIntrusiveSelection(bool isIntrusive)
{
    // Seems to be a problem on OSX/Cocoa where the background becomes black.
    if (isIntrusive)
    {
        SetSelectionBackground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT));
        SetSelectedTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT));
    }
    else
    {
        SetSelectionBackground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
        SetSelectedTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    }
}

wxColour wxHtmlCheckListBox::GetSelectedTextBgColour(const wxColour& bg) const
{
    return GetSelectionBackground();
}

wxColour wxHtmlCheckListBox::GetSelectedTextColour(const wxColour& fg) const
{
    return m_selTextColour;
}

void wxHtmlCheckListBox::OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const
{
#if 0 // defined(__WXMAC__) && wxCHECK_VERSION(3,0,0)
    wxHtmlListBox::OnDrawBackground(dc, rect, n);
    return;
#endif

    // we need to render selected and current items differently
    const bool isSelected = IsSelected(n),
               isCurrent = IsCurrent(n);
    if ( isSelected || isCurrent )
    {
        if ( isSelected )
        {
#if wxCHECK_VERSION(3,0,0)
            // For some reason is black otherwise on OSX/Cocoa/wxWidgets 3
            dc.SetBrush(wxBrush(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT), wxBRUSHSTYLE_SOLID));
#else
            dc.SetBrush(wxBrush(GetSelectionBackground(), wxBRUSHSTYLE_SOLID));
#endif
        }
        else // !selected
        {
            dc.SetBrush(*wxTRANSPARENT_BRUSH);
        }

        wxPen darkPen(UIUtilities::GetGreySelectionOutline());

        dc.SetPen(*(isCurrent ? & darkPen : wxTRANSPARENT_PEN));
        dc.SetLogicalFunction(wxCOPY);
        dc.DrawRectangle(rect);
    }
    //else: do nothing for the normal items
}

/// Returns the HTML for this item
wxString wxHtmlCheckListBox::OnGetItem(size_t n) const
{
    wxString html;
    html << wxT("<html><head><meta charset=\"UTF-8\"></head><body leftmargin=4 topmargin=0 rightmargin=4 bottommargin=0>");
    html << wxT("<p>");
    html << wxT("<font color=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\">");

    wxHtmlCheckListBoxItem* item = m_data.GetItem(n);
    if (item)
    {
#if 0
        if (item.IsSeparator())
        {
            str = wxT("<hr>");
        }
        else
#endif
        {        
            wxString label = item->m_label;
            wxString translatedLabel = wxGetTranslation(label);
            if (GetConvertToHTML() && translatedLabel.Find(wxT("<a href")) == wxNOT_FOUND)
                DataUtilities::ConvertTextToHTML(translatedLabel);

            wxString descr = item->m_description;
            if (GetConvertToHTML() && descr.Find(wxT("<a href")) == wxNOT_FOUND)
                DataUtilities::ConvertTextToHTML(descr);

            int scaledWidth = HiDPI::Scale(20, this);
            int scaledHeight = scaledWidth;
            
            wxString checkImage;
            if (item->m_checked)
                checkImage = wxT("<img src=\"memory:htmlchecklistbox_checked.png\">");
            else
                checkImage = wxT("<img src=\"memory:htmlchecklistbox_unchecked.png\">");

            bool useSpacer = false;
#if wxCHECK_VERSION(3,0,0)
            useSpacer = true;
#endif

            html << wxT("<table cellspacing=1 cellpadding=1 border=0><tr>");
            if (m_showCheckBoxes)
            {
                // Shift the checkbox down a bit for better centre alignment with text
                if (useSpacer)
                    html << wxString::Format(wxT("<td valign=center width=%d height=%d><table cellspacing=0 cellpadding=0 border=0><tr><td><img src=\"memory:htmlchecklistbox_spacer.png\"></td></tr><tr><td>"), scaledWidth, scaledHeight) << checkImage << wxT("</td></tr></table></td>");
                else
                    html << wxString::Format(wxT("<td valign=center width=%d height=%d>"), scaledWidth, scaledHeight) << checkImage << wxT("</td>");
            }

            if (m_showKeyColours)
            {
                html << wxT("<td width=") << HiDPI::ScaleHtmlDimension(15, this);

                if (item->m_keyColour.IsOk())
                {
                    wxString keyColour = item->m_keyColour.GetAsString(wxC2S_HTML_SYNTAX);
                    html << wxT(" bgcolor=\"") << keyColour << wxT("\"");
                }
                html << wxT(">");

                html << wxT("</td>");
                html << wxT("<td width=") << HiDPI::ScaleHtmlDimension(5, this) << wxT("></td>");
            }

            html << wxT("<td valign=center>");

            bool hasFont = (m_labelTextColour.IsOk() || (m_labelTextSizeIncrement != 0));
            if (hasFont)
            {
                html << wxT("<font");

                if (m_labelTextSizeIncrement > 0)
                    html << wxT(" size=+") << m_labelTextSizeIncrement;
                else if (m_labelTextSizeIncrement < 0)
                    html << wxT(" size=") << m_labelTextSizeIncrement;

                if (m_labelTextColour.IsOk())
                    html << wxT(" color=\"") << m_labelTextColour.GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");

                html << wxT(">");
            }

            html << translatedLabel;

            if (hasFont)
                html << wxT("</font>");

            html << wxT("</td></tr>");
            html << wxT("</table>");

            if (!descr.IsEmpty())
            {
                html << wxT("<table cellspacing=1 cellpadding=1>");
                //html << wxT("<br>");
                html << wxT("<tr>");
                if (m_showCheckBoxes)
                    html << wxString::Format(wxT("<td valign=top width=%d height=%d></td>"), HiDPI::Scale(20, this), HiDPI::Scale(16, this));
                else if (m_descriptionIndent > 0)
                    html << wxT("<td valign=top width=") << HiDPI::Scale(m_descriptionIndent, this) << wxT("></td>");
             
                html << wxT("<td valign=top>");

                bool hasFont = (m_descriptionTextColour.IsOk() || (m_descriptionTextSizeIncrement != 0));
                if (hasFont)
                {
                    html << wxT("<font");
                    if (m_descriptionTextSizeIncrement > 0)
                        html << wxT(" size=+") << m_descriptionTextSizeIncrement;
                    else if (m_descriptionTextSizeIncrement < 0)
                        html << wxT(" size=") << m_descriptionTextSizeIncrement;

                    if (m_descriptionTextColour.IsOk())
                        html << wxT(" color=\"") << m_descriptionTextColour.GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
                    html << wxT(">");
                }

                html << descr;

                if (hasFont)
                    html << wxT("</font>");

                html << wxT("</td>");
                html << wxT("</tr>");
                html << wxT("</table>");
            }
        }
    }
    else
    {
        html = wxString::Format(wxT("<b>Item %d</b>"), (int) n);
    }
    html << wxT("</font>");
    html << wxT("</p>");
    html << wxT("</body></html>");

    return html;
}

void wxHtmlCheckListBox::Thaw()
{
    wxHtmlListBox::Thaw();

    UpdateList();
}

void wxHtmlCheckListBox::SelectNone()
{
    Freeze();
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        SetChecked(i, false);
    }
    Thaw();
}

void wxHtmlCheckListBox::SelectAll()
{
    Freeze();
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        SetChecked(i, true);
    }
    Thaw();
}

/// Updates the list, for example if the icon list changed
void wxHtmlCheckListBox::UpdateList()
{
    // Only do if necessary, since it sets the first scroll line
    if (GetItemCount() != m_data.GetCount())
        SetItemCount(m_data.GetCount());
    RefreshAll();
}

wxArrayInt wxHtmlCheckListBox::GetSelections() const
{
    wxArrayInt selections;
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (IsChecked(i))
            selections.Add((int) i);
    }
    return selections;
}

void wxHtmlCheckListBox::OnLeftDown(wxMouseEvent& event)
{
#if wxCHECK_VERSION(3,0,0)
    int i = VirtualHitTest(event.GetPosition().y);
#else
    int i = HitTest(event.GetPosition());
#endif

    //wxMessageBox(wxString::Format(wxT("hit = %d, x = %d, y = %d"), i, event.GetPosition().x, event.GetPosition().y));

    if ( i != wxNOT_FOUND && (event.GetPosition().x < HiDPI::Scale(25, this)))
    {
        wxHtmlCheckListBoxItem* item = m_data.GetItem(i);
        if (item)
        {
            item->m_checked = !item->m_checked;
            RefreshAll();
        
            wxCommandEvent cmdEvent(wxEVT_COMMAND_CHECKLISTBOX_TOGGLED, GetId());
            cmdEvent.SetInt(i);
            cmdEvent.SetEventObject(this);
            GetEventHandler()->ProcessEvent(cmdEvent);
        }
    }

    event.Skip();
}

// Process space for toggling checkbox
void wxHtmlCheckListBox::OnChar(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_SPACE)
    {
        int sel = GetSelection();
        if (sel != wxNOT_FOUND)
            SetChecked(sel, !IsChecked(sel));
        RefreshAll();

        wxCommandEvent cmdEvent(wxEVT_COMMAND_CHECKLISTBOX_TOGGLED, GetId());
        cmdEvent.SetInt(sel);
        cmdEvent.SetEventObject(this);
        GetEventHandler()->ProcessEvent(cmdEvent);
    }
    else
        event.Skip();
}

