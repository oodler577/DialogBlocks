/////////////////////////////////////////////////////////////////////////////
// Name:        calendarctrl.cpp
// Purpose:     Calendar control
// Author:      Julian Smart
// Modified by:
// Created:     2008-06-14
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/spinctrl.h"
#include "wx/dcbuffer.h"

#include "uiutils/calendarctrl.h"
#include "uiutils/uiutils.h"

/*
 * A control for displaying a small preview of a colour or bitmap
 */

BEGIN_EVENT_TABLE(wxAnthemionCalendarCtrl, wxControl)
    EVT_PAINT(wxAnthemionCalendarCtrl::OnPaint)
    EVT_SIZE(wxAnthemionCalendarCtrl::OnSize)
    EVT_ERASE_BACKGROUND(wxAnthemionCalendarCtrl::OnEraseBackground)
    EVT_MOUSE_EVENTS(wxAnthemionCalendarCtrl::OnMouseEvent)
    EVT_CHAR(wxAnthemionCalendarCtrl::OnChar)
END_EVENT_TABLE()

DEFINE_EVENT_TYPE(wxEVT_COMMAND_ANTHEMION_CALENDAR_DATE_CHANGED)
IMPLEMENT_DYNAMIC_CLASS(wxAnthemionCalendarEvent, wxNotifyEvent)

IMPLEMENT_CLASS(wxAnthemionCalendarCtrl, wxControl)

wxAnthemionCalendarCtrl::wxAnthemionCalendarCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style,
                               const wxValidator& validator)
{
    Init();

    Create(parent, id, pos, size, style, validator);
}

/// Create
bool wxAnthemionCalendarCtrl::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style,
        const wxValidator& validator)
{
    wxBorder borderStyle = (wxBorder) (style & wxBORDER_MASK);
    if (borderStyle == wxBORDER_DEFAULT)
        borderStyle = UIUtilities::GetControlBorderStyle();

    wxControl::Create(parent, id, pos, size, style|borderStyle, validator);

    SetBackgroundStyle(wxBG_STYLE_CUSTOM);

    SetInitialSize(size);

    wxAnthemionCalendar* cal = CreateCalendar();
    SetCalendar(cal);

    return true;
}

wxAnthemionCalendarCtrl::~wxAnthemionCalendarCtrl()
{
    delete m_calendar;
}

/// Initialise
void wxAnthemionCalendarCtrl::Init()
{
    m_calendar = NULL;
}

void wxAnthemionCalendarCtrl::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxBufferedPaintDC dc(this);

    if (GetCalendar())
    {
        wxPoint pos = wxPoint(0, 0);
        wxRect rect(pos, GetSize());
        GetCalendar()->Draw(dc, this, rect);
    }
}

void wxAnthemionCalendarCtrl::OnEraseBackground(wxEraseEvent& WXUNUSED(event))
{
}

void wxAnthemionCalendarCtrl::OnMouseEvent(wxMouseEvent& event)
{
    if (GetCalendar())
    {
        GetCalendar()->ProcessMouseEvent(event, this);
    }
}

void wxAnthemionCalendarCtrl::OnChar(wxKeyEvent& event)
{
    if (GetCalendar())
    {
        GetCalendar()->ProcessCharEvent(event, this);
    }
}

void wxAnthemionCalendarCtrl::OnSize(wxSizeEvent& event)
{
    if (GetCalendar())
    {
        GetCalendar()->SetRect(wxRect(wxPoint(0, 0), GetClientSize()));
    }
}

/// Set the current calendar object
void wxAnthemionCalendarCtrl::SetCalendar(wxAnthemionCalendar* calendar, bool deleteOld)
{
    if (m_calendar && m_calendar != calendar && deleteOld)
    {
        delete m_calendar;
    }

    m_calendar = calendar;
}

/// Creates a calendar object
wxAnthemionCalendar* wxAnthemionCalendarCtrl::CreateCalendar()
{
    return new wxAnthemionCalendar(this);
}

/// Get best size
wxSize wxAnthemionCalendarCtrl::DoGetBestSize() const
{
    if (m_calendar)
        return m_calendar->GetBestSize();
    else
        return GetSize();
}

/// Set date selection
void wxAnthemionCalendarCtrl::SetSelection(const wxDateTime& date, bool sendEvent)
{
    if (m_calendar)
        m_calendar->SetSelection(date, sendEvent);
}

/// Get date selection
wxDateTime wxAnthemionCalendarCtrl::GetSelection() const
{
    if (m_calendar)
        return m_calendar->GetSelection();
    else
        return wxDateTime();
}

/// Determine how day backgrounds will be coloured
wxColour wxAnthemionCalendarCtrl::GetDayBackgroundColour(const wxDateTime& date)
{
    if (date.GetYear() == GetSelection().GetYear() && date.GetMonth() == GetSelection().GetMonth() && date.GetDay() == GetSelection().GetDay())
        return m_calendar->GetDefaultSelectionBackgroundColour();
    else
        return m_calendar->GetDefaultDayBackgroundColour();
}

/// Determine how day foreground (text) will be coloured
wxColour wxAnthemionCalendarCtrl::GetDayForegroundColour(const wxDateTime& date)
{
    if (date.GetYear() == GetSelection().GetYear() && date.GetMonth() == GetSelection().GetMonth() && date.GetDay() == GetSelection().GetDay())
        return m_calendar->GetDefaultSelectionForegroundColour();
    else
        return m_calendar->GetDefaultDayForegroundColour();
}


/*
 * A class for rendering a calendar on a device context and processing input from it.
 * Derive from it and plug into wxAnthemionCalendarCtrl in order to
 * respond to events and determine how days will be coloured.
 */

IMPLEMENT_CLASS(wxAnthemionCalendar, wxEvtHandler)

BEGIN_EVENT_TABLE(wxAnthemionCalendar, wxEvtHandler)
END_EVENT_TABLE()

wxAnthemionCalendar::wxAnthemionCalendar(wxWindow* win)
{
    Init();

    m_window = win;
}

wxAnthemionCalendar::~wxAnthemionCalendar()
{
}

/// Initialisation
void wxAnthemionCalendar::Init()
{
    m_font = *wxNORMAL_FONT;

    m_margin = 2;
    m_backgroundColour = *wxWHITE;

    m_defaultDayBackgroundColour = wxColour(200, 218, 242);
    m_dayNameBackgroundColour = wxColour(60, 120, 200);
    m_monthBackgroundColour = wxColour(192, 0, 0);

    m_defaultDayForegroundColour = *wxBLACK;
    m_dayNameForegroundColour = *wxWHITE;
    m_monthForegroundColour = *wxWHITE;

    m_defaultSelectionBackgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
    m_defaultSelectionForegroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT);

    m_buttonBackgroundColour = *wxWHITE;

    m_invalidDateBackgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_3DDKSHADOW);

    m_gridLineColour = wxColour(192, 192, 192);

    m_style = 0;
    m_currentDate = wxDateTime::Now();

    wxDateTime::WeekDay wd;
    for ( wd = wxDateTime::Sun; wd < wxDateTime::Inv_WeekDay; wxNextWDay(wd) )
    {
        m_weekDays.Add(wxDateTime::GetWeekDayName(wd, wxDateTime::Name_Abbr));
    }
}

/// Set date selection
void wxAnthemionCalendar::SetSelection(const wxDateTime& date, bool sendEvent)
{
    if (m_currentDate.IsValid() &&
        date.GetYear() == m_currentDate.GetYear() &&
        date.GetMonth() == m_currentDate.GetMonth() &&
        date.GetDay() == m_currentDate.GetDay())
        return;

    m_currentDate = date;

    if (GetWindow())
        GetWindow()->RefreshRect(GetRect(), false);

    if (sendEvent)
    {
        if (!SendSelectionEvent(date, this))
            SendSelectionEvent(date, m_window);
    }
}

/// Draw the calendar
bool wxAnthemionCalendar::Draw(wxDC& dc, wxWindow* win, const wxRect& rect)
{
    DrawBackground(dc, win, rect);

    wxRect monthYearRect, dayTitlesRect, dayRect;

    monthYearRect = GetPartRect(dc, rect, wxANTHEMION_CALENDAR_PART_MONTH_YEAR);
    dayTitlesRect = GetPartRect(dc, rect, wxANTHEMION_CALENDAR_PART_DAY_NAMES);
    dayRect = GetPartRect(dc, rect, wxANTHEMION_CALENDAR_PART_DAY_GRID);

    DrawMonthYear(dc, win, monthYearRect);
    DrawDayTitles(dc, win, dayTitlesRect);
    DrawDays(dc, win, dayRect);

    return true;
}

/// Draw the calendar background
bool wxAnthemionCalendar::DrawBackground(wxDC& dc, wxWindow* win, const wxRect& rect)
{
    wxBrush brush(GetBackgroundColour());
    wxPen pen(GetBackgroundColour());

    dc.SetPen(pen);
    dc.SetBrush(brush);
    dc.DrawRectangle(rect);

    return true;
}

/// Draw the calendar month/year controls
bool wxAnthemionCalendar::DrawMonthYear(wxDC& dc, wxWindow* win, const wxRect& dayYearSpace)
{
    dc.SetTextForeground(m_monthForegroundColour);
    dc.SetFont(GetFont());

    dc.SetBrush(wxBrush(m_monthBackgroundColour));
    dc.SetPen(wxPen(m_monthBackgroundColour));
    dc.DrawRectangle(dayYearSpace);

    int charHeight = dc.GetCharHeight();

    wxSize buttonSize = ComputeButtonSize(charHeight);

    int buttonWidth = buttonSize.x;
    int buttonHeight = buttonSize.y;
    int buttonSeparation = 3;

    int edgeMargin = 0; // margin already catered for when dayYearSpace computed

    // Allocate half of the available width to each of the month and year

    if (GetSelection().IsValid())
    {
        // Draw buttons
        wxRect leftButtonRect(dayYearSpace.x + 1, dayYearSpace.y + (dayYearSpace.height - buttonHeight)/2,
            buttonWidth, buttonHeight);

        m_buttonRectPreviousMonth = leftButtonRect;

        wxRect rightButtonRect(dayYearSpace.x + 1 + buttonSeparation + buttonWidth, dayYearSpace.y + (dayYearSpace.height - buttonHeight)/2,
            buttonWidth, buttonHeight);

        m_buttonRectNextMonth = rightButtonRect;

        dc.SetBrush(wxBrush(m_buttonBackgroundColour));
        dc.SetPen(wxPen(m_buttonBackgroundColour));

        wxPoint leftButtonPoints[3];
        leftButtonPoints[0] = wxPoint(leftButtonRect.x, leftButtonRect.y + buttonHeight/2);
        leftButtonPoints[1] = wxPoint(leftButtonRect.x + buttonWidth, leftButtonRect.y);
        leftButtonPoints[2] = wxPoint(leftButtonRect.x + buttonWidth, leftButtonRect.y + buttonHeight);
        dc.DrawPolygon(3, leftButtonPoints);

        wxPoint rightButtonPoints[3];
        rightButtonPoints[0] = wxPoint(rightButtonRect.x + buttonWidth, rightButtonRect.y + buttonHeight/2);
        rightButtonPoints[1] = wxPoint(rightButtonRect.x, rightButtonRect.y);
        rightButtonPoints[2] = wxPoint(rightButtonRect.x, rightButtonRect.y + buttonHeight);
        dc.DrawPolygon(3, rightButtonPoints);

        wxString monthName = wxDateTime::GetMonthName(GetSelection().GetMonth());
        wxString yearName = wxString::Format(wxT("%d"), GetSelection().GetYear());

        int monthWidth, monthHeight;
        dc.GetTextExtent(monthName, & monthWidth, & monthHeight);

        int monthButtonWidth = 1 + 2*buttonSeparation + 2*buttonWidth;

        int x = dayYearSpace.x + edgeMargin + monthButtonWidth + wxMax(0, ((dayYearSpace.width/2) - (monthWidth-monthButtonWidth))/2);
        int y = dayYearSpace.y + wxMax(0, (dayYearSpace.GetHeight() - charHeight)/2);
        dc.DrawText(monthName, x, y);

        int yearWidth, yearHeight;
        dc.GetTextExtent(yearName, & yearWidth, & yearHeight);

        int yearX = dayYearSpace.x + dayYearSpace.width/2 + wxMax(0, ((dayYearSpace.width/2) - yearWidth)/2);
        int yearY = dayYearSpace.y + wxMax(0, (dayYearSpace.GetHeight() - yearHeight)/2);

        dc.DrawText(yearName, yearX, yearY);
    }

    return true;
}

/// Draw the day titles
bool wxAnthemionCalendar::DrawDayTitles(wxDC& dc, wxWindow* win, const wxRect& dayTitleRect)
{
    dc.SetTextForeground(m_dayNameForegroundColour);
    dc.SetFont(GetFont());

    dc.SetBrush(wxBrush(m_dayNameBackgroundColour));
    dc.SetPen(wxPen(m_dayNameBackgroundColour));
    dc.DrawRectangle(dayTitleRect);

    int cellWidth = dayTitleRect.GetWidth() / 7;
    int cellHeight = dayTitleRect.GetHeight();

    bool startOnMonday = (GetStyle() & wxCALENDAR_MONDAY_FIRST) != 0;
    for ( int wd = 0; wd < 7; wd++ )
    {
        size_t n;
        if ( startOnMonday )
            n = wd == 6 ? 0 : wd + 1;
        else
            n = wd;

        wxString weekDay = m_weekDays[n];

        int w, h;
        dc.GetTextExtent(weekDay, & w, & h);

        int cellLeft = dayTitleRect.x + wd*cellWidth;
        int x = cellLeft + wxMax(0, (cellWidth - w)/2);
        int y = dayTitleRect.y + wxMax(0, (cellHeight - h)/2);

        dc.DrawText(weekDay, x, y);
    }

    return true;
}

/// Draw the days
bool wxAnthemionCalendar::DrawDays(wxDC& dc, wxWindow* win, const wxRect& dayRect)
{
    dc.SetFont(GetFont());

    int cellWidth = dayRect.GetWidth() / 7;
    int cellHeight = dayRect.GetHeight() / 6;

    int dateHeight = dc.GetCharHeight();

    wxDateTime date = GetStartDate();
    int y = dayRect.y;

    dc.SetBrush(wxBrush(m_invalidDateBackgroundColour));
    dc.SetPen(wxPen(m_invalidDateBackgroundColour));
    wxRect dayRect2 = dayRect;
    dayRect2.height --; // not entirely sure why this is necessary
    dc.DrawRectangle(dayRect2);

    size_t i;
    for (i = 0; i < 31; i++)
    {
        m_dayRects[i] = wxRect(0, 0, 0, 0);
    }

    for ( size_t nWeek = 1; nWeek <= 6; nWeek++, y += cellHeight )
    {
        for ( int wd = 0; wd < 7; wd++ )
        {
            if ( IsDateShown(date) )
            {
                wxColour backgroundColour = GetDayBackgroundColour(date);
                wxColour foregroundColour = GetDayForegroundColour(date);

                dc.SetTextForeground(foregroundColour);

                // don't use wxDate::Format() which prepends 0s
                unsigned int day = date.GetDay();
                wxString dayStr = wxString::Format(_T("%u"), day);
                wxCoord width;
                dc.GetTextExtent(dayStr, &width, (wxCoord *)NULL);

#if 0
                bool changedColours = false,
                     changedFont = false;

                bool isSel = false;
                wxCalendarDateAttr *attr = NULL;

                if ( date.GetMonth() != m_date.GetMonth() || !IsDateInRange(date) )
                {
                    // surrounding week or out-of-range
                    // draw "disabled"
                    // dc.SetTextForeground(m_colSorrounding);
                    // changedColours = true;
                }
                else
                {
                    isSel = date.IsSameDate(m_date);
                    attr = m_attrs[day - 1];

                    if ( isSel )
                    {
                        dc.SetTextForeground(m_colHighlightFg);
                        dc.SetTextBackground(m_colHighlightBg);

                        changedColours = true;
                    }
                    else if ( attr )
                    {
                        wxColour colFg, colBg;

                        if ( attr->IsHoliday() )
                        {
                            colFg = m_colHolidayFg;
                            colBg = m_colHolidayBg;
                        }
                        else
                        {
                            colFg = attr->GetTextColour();
                            colBg = attr->GetBackgroundColour();
                        }

                        if ( colFg.Ok() )
                        {
                            dc.SetTextForeground(colFg);
                            changedColours = true;
                        }

                        if ( colBg.Ok() )
                        {
                            dc.SetTextBackground(colBg);
                            changedColours = true;
                        }

                        if ( attr->HasFont() )
                        {
                            dc.SetFont(attr->GetFont());
                            changedFont = true;
                        }
                    }
                }
#endif
                wxCoord cellLeft = wd*cellWidth + dayRect.x;
                wxCoord thisCellWidth = cellWidth;

                // Make sure the cell goes to the edge
                if (wd == 6)
                {
                    thisCellWidth = dayRect.x + dayRect.width - cellLeft - 1;
                }

                wxCoord x = cellLeft + (thisCellWidth - width) / 2;
                wxCoord dayY = y + (cellHeight - dateHeight)/2;

                wxRect dayRect(cellLeft, y, thisCellWidth, cellHeight);
                wxRect dayRectBackground(cellLeft+1, y+1, thisCellWidth-1, cellHeight-1);

                m_dayRects[(int) date.GetDay()-1] = dayRect;

                dc.SetBrush(wxBrush(backgroundColour));
                dc.SetPen(wxPen(backgroundColour));
                dc.DrawRectangle(dayRectBackground);

                dc.SetPen(wxPen(m_gridLineColour));

                wxDateTime previousWeek = date;
                previousWeek.Subtract(wxDateSpan(0, 0, 1));

                wxDateTime previousDay = date;
                previousDay.Subtract(wxDateSpan(0, 0, 0, 1));

                if (nWeek == 1 || (!IsDateShown(previousWeek)))
                {
                    // Top edge
                    dc.DrawLine(dayRect.x, dayRect.y, dayRect.x + dayRect.width, dayRect.y);
                }
                if (wd == 0 || (!IsDateShown(previousDay)))
                {
                    // Left edge
                    dc.DrawLine(dayRect.x, dayRect.y, dayRect.x, dayRect.y + dayRect.height);
                }

                // Right edge
                dc.DrawLine(dayRect.x + dayRect.width, dayRect.y, dayRect.x + dayRect.width, dayRect.y + dayRect.height + 1);

                // Bottom edge
                dc.DrawLine(dayRect.x, dayRect.y + dayRect.height, dayRect.x + dayRect.width, dayRect.y + dayRect.height);

                dc.DrawText(dayStr, x, dayY);

#if 0
                if ( !isSel && attr && attr->HasBorder() )
                {
                    wxColour colBorder;
                    if ( attr->HasBorderColour() )
                    {
                        colBorder = attr->GetBorderColour();
                    }
                    else
                    {
                        colBorder = GetForegroundColour();
                    }

                    wxPen pen(colBorder, 1, wxSOLID);
                    dc.SetPen(pen);
                    dc.SetBrush(*wxTRANSPARENT_BRUSH);

                    switch ( attr->GetBorder() )
                    {
                        case wxCAL_BORDER_SQUARE:
                            dc.DrawRectangle(x - 2, y,
                                             width + 4, m_heightRow);
                            break;

                        case wxCAL_BORDER_ROUND:
                            dc.DrawEllipse(x - 2, y,
                                           width + 4, m_heightRow);
                            break;

                        default:
                            wxFAIL_MSG(_T("unknown border type"));
                    }
                }

                if ( changedColours )
                {
                    dc.SetTextForeground(GetForegroundColour());
                    dc.SetTextBackground(GetBackgroundColour());
                }

                if ( changedFont )
                {
                    dc.SetFont(GetFont());
                }
#endif
            }
            //else: just don't draw it

            date += wxDateSpan::Day();
        }
    }
    return true;
}

/// Process the mouse event
bool wxAnthemionCalendar::ProcessMouseEvent(wxMouseEvent& event, wxEvtHandler* eventSink)
{
    wxPoint pt = event.GetPosition();
    if (event.LeftDown())
    {
        if (m_window)
            m_window->SetFocus();

        int day;
        int hit = HitTest(pt, day);
        if (hit == wxANTHEMION_CALENDAR_HITTEST_PREVIOUS_MONTH)
        {
            wxDateTime newDate = m_currentDate;
            newDate.Subtract(wxDateSpan(0, 1));
            SetSelection(newDate);
        }
        else if (hit == wxANTHEMION_CALENDAR_HITTEST_NEXT_MONTH)
        {
            wxDateTime newDate = m_currentDate;
            newDate.Add(wxDateSpan(0, 1));
            SetSelection(newDate);
        }
        else if (hit == wxANTHEMION_CALENDAR_HITTEST_DAY)
        {
            wxDateTime newDate = m_currentDate;
            newDate.SetDay(day);
            SetSelection(newDate);
        }
    }

    return true;
}

/// Process the char event
bool wxAnthemionCalendar::ProcessCharEvent(wxKeyEvent& event, wxEvtHandler* eventSink)
{
    if (event.GetKeyCode() == WXK_LEFT)
    {
        wxDateTime date(GetSelection());
        date.Subtract(wxDateSpan(0, 0, 0, 1));
        SetSelection(date);
    }
    else if (event.GetKeyCode() == WXK_RIGHT)
    {
        wxDateTime date(GetSelection());
        date.Add(wxDateSpan(0, 0, 0, 1));
        SetSelection(date);
    }
    else if (event.GetKeyCode() == WXK_UP)
    {
        wxDateTime date(GetSelection());
        date.Subtract(wxDateSpan(0, 0, 1));
        SetSelection(date);
    }
    else if (event.GetKeyCode() == WXK_DOWN)
    {
        wxDateTime date(GetSelection());
        date.Add(wxDateSpan(0, 0, 1));
        SetSelection(date);
    }
    else if (event.GetKeyCode() == WXK_HOME)
    {
        wxDateTime date(wxDateTime::Now());
        SetSelection(date);
    }
    else if (event.GetKeyCode() == WXK_PAGEDOWN)
    {
        wxDateTime date(GetSelection());
        date.Add(wxDateSpan(0, 1));
        SetSelection(date);
    }
    else if (event.GetKeyCode() == WXK_PAGEUP)
    {
        wxDateTime date(GetSelection());
        date.Subtract(wxDateSpan(0, 1));
        SetSelection(date);
    }

    return true;
}

/// Send a selection event
bool wxAnthemionCalendar::SendSelectionEvent(const wxDateTime& date, wxEvtHandler* eventSink)
{
    wxAnthemionCalendarEvent event(wxEVT_COMMAND_ANTHEMION_CALENDAR_DATE_CHANGED, m_window->GetId());
    event.SetDate(date);
    return eventSink->ProcessEvent(event);
}

/// Get the rect for the specified part
wxRect wxAnthemionCalendar::GetPartRect(wxDC& dc, const wxRect& overallRect, wxAnthemionCalendarParts part) const
{
    wxRect monthYearRect, dayNamesRect, dayGridRect;

    dc.SetFont(GetFont());

    // Find space required for month and year

    int maxMonthWidth = 0;
    int maxMonthHeight = dc.GetCharHeight();
    int innerMargin = m_margin;
    int monthYearGap = 5;

    wxSize buttonSize = ComputeButtonSize(maxMonthHeight);

    int buttonWidth = buttonSize.x;

    int buttonSeparation = 3;

    wxDateTime::Month m;
    for (m = wxDateTime::Jan; m < wxDateTime::Inv_Month; wxNextMonth(m))
    {
        wxString monthName = wxDateTime::GetMonthName(m);
        int w, h;
        dc.GetTextExtent(monthName, & w, & h);
        if (w > maxMonthWidth)
            maxMonthWidth = w;
    }

    maxMonthWidth += 2*buttonWidth + 2*buttonSeparation;

    int maxYearWidth, maxYearHeight;
    dc.GetTextExtent(wxT("XXXX"), & maxYearWidth, & maxYearHeight);

    int maxMonthYearHeight = wxMax(maxMonthHeight, maxYearHeight);
    int maxMonthYearWidth = (wxMax(maxMonthWidth, maxYearWidth)) * 2 + monthYearGap;

    monthYearRect = wxRect(overallRect.x + innerMargin, overallRect.y + innerMargin, overallRect.GetWidth() - 2 * innerMargin, maxMonthYearHeight + 2*innerMargin);

    if (monthYearRect.width < maxMonthYearWidth + 2*innerMargin)
        monthYearRect.width = maxMonthYearWidth + 2*innerMargin;

    // Find space required for day of the week names
    int maxWeekDayWidth = 0;
    int maxCellWidth = 0;
    int maxCellHeight = dc.GetCharHeight();
    size_t i;

    for (i = 0; i < 7; i++)
    {
        int w, h;
        dc.GetTextExtent(m_weekDays[i], & w, & h);
        if (w > maxWeekDayWidth)
            maxWeekDayWidth = w;
    }

    // Allow some margin
    maxCellWidth = maxWeekDayWidth + 8;

    int minNamesWidth = maxCellWidth * 7 + 6;

    dayNamesRect = wxRect(overallRect.x + innerMargin, monthYearRect.GetBottom() + innerMargin,
                          overallRect.GetWidth() - 2 * innerMargin, maxCellHeight + 2*innerMargin);

    if (dayNamesRect.width < minNamesWidth + 2*innerMargin)
        dayNamesRect.width = minNamesWidth + 2*innerMargin;

    // Finally, find the rectangle for the dates
    // We know the width from the names section.
    dayGridRect = wxRect(overallRect.x + innerMargin, dayNamesRect.GetBottom() + innerMargin,
                         dayNamesRect.width, overallRect.GetBottom() - (dayNamesRect.GetBottom() + innerMargin));

    // Make the grid cells square
    int minDateGridHeight = 6 * maxCellWidth + 5 ;
    if (dayGridRect.height < minDateGridHeight)
        dayGridRect.height = minDateGridHeight;

    // Now make sure the rects match up
    int maxWidth = wxMax(monthYearRect.width, dayNamesRect.width);
    monthYearRect.width = maxWidth;
    dayNamesRect.width = maxWidth;
    dayGridRect.width = maxWidth;

    if (part == wxANTHEMION_CALENDAR_PART_MONTH_YEAR)
        return monthYearRect;
    else if (part == wxANTHEMION_CALENDAR_PART_DAY_NAMES)
        return dayNamesRect;
    else if (part == wxANTHEMION_CALENDAR_PART_DAY_GRID)
        return dayGridRect;
    else
        return wxRect();
}

/// Get button size from character height
wxSize wxAnthemionCalendar::ComputeButtonSize(int charHeight) const
{
    int buttonHeight = (int) (charHeight * 0.8);
    int buttonWidth = (int) ((2.0 * buttonHeight) / 4.0 + 0.5);

    return wxSize(buttonWidth, buttonHeight);
}

/// Get the best size given the fonts and dimensions
wxSize wxAnthemionCalendar::GetBestSize() const
{
    wxSize bestSize;

    wxRect monthYearRect, dayTitlesRect, dayRect;

    wxRect rect(0, 0, 0, 0);

    wxScreenDC dc;

    monthYearRect = GetPartRect(dc, rect, wxANTHEMION_CALENDAR_PART_MONTH_YEAR);
    dayTitlesRect = GetPartRect(dc, rect, wxANTHEMION_CALENDAR_PART_DAY_NAMES);
    dayRect = GetPartRect(dc, rect, wxANTHEMION_CALENDAR_PART_DAY_GRID);

    bestSize = wxSize(monthYearRect.width + 2 *m_margin, monthYearRect.height + dayTitlesRect.height + dayRect.height + 2*m_margin /* gaps between sections */ + 2*m_margin);

    return bestSize;
}

/// Get the first date to be displayed
wxDateTime wxAnthemionCalendar::GetStartDate() const
{
    wxDateTime::Tm tm = m_currentDate.GetTm();

    wxDateTime date = wxDateTime(1, tm.mon, tm.year);

    // rewind back
    date.SetToPrevWeekDay(GetStyle() & wxCALENDAR_MONDAY_FIRST
                          ? wxDateTime::Mon : wxDateTime::Sun);

    if ( GetStyle() & wxCALENDAR_SHOW_SURROUNDING_WEEKS )
    {
        // We want to offset the calendar if we start on the first..
        if ( date.GetDay() == 1 )
        {
            date -= wxDateSpan::Week();
        }
    }

    return date;
}

/// Should this date be shown?
bool wxAnthemionCalendar::IsDateShown(const wxDateTime& date) const
{
    if ( !(GetStyle() & wxCALENDAR_SHOW_SURROUNDING_WEEKS) )
    {
        return date.GetMonth() == m_currentDate.GetMonth();
    }
    else
    {
        return true;
    }
}

/// Determine how day backgrounds will be coloured
wxColour wxAnthemionCalendar::GetDayBackgroundColour(const wxDateTime& date)
{
    wxAnthemionCalendarCtrl* ctrl = wxDynamicCast(m_window, wxAnthemionCalendarCtrl);
    if (ctrl)
        return ctrl->GetDayBackgroundColour(date);

    if (date.GetYear() == m_currentDate.GetYear() && date.GetMonth() == m_currentDate.GetMonth() && date.GetDay() == m_currentDate.GetDay())
        return m_defaultSelectionBackgroundColour;
    else
        return m_defaultDayBackgroundColour;
}

/// Determine how day foreground (text) will be coloured
wxColour wxAnthemionCalendar::GetDayForegroundColour(const wxDateTime& date)
{
    wxAnthemionCalendarCtrl* ctrl = wxDynamicCast(m_window, wxAnthemionCalendarCtrl);
    if (ctrl)
        return ctrl->GetDayForegroundColour(date);

    if (date.GetYear() == m_currentDate.GetYear() && date.GetMonth() == m_currentDate.GetMonth() && date.GetDay() == m_currentDate.GetDay())
        return m_defaultSelectionForegroundColour;
    else
        return m_defaultDayForegroundColour;
}

/// Hit test
int wxAnthemionCalendar::HitTest(const wxPoint& pt, int& day)
{
    day = -1;

    if (m_buttonRectPreviousMonth.Contains(pt))
    {
        return wxANTHEMION_CALENDAR_HITTEST_PREVIOUS_MONTH;
    }
    else if (m_buttonRectNextMonth.Contains(pt))
    {
        return wxANTHEMION_CALENDAR_HITTEST_NEXT_MONTH;
    }

    size_t i;
    for (i = 0; i < 31; i++)
    {
        if (m_dayRects[i].Contains(pt))
        {
            day = i+1;
            return wxANTHEMION_CALENDAR_HITTEST_DAY;
        }
    }

    return wxANTHEMION_CALENDAR_HITTEST_NONE;
}

