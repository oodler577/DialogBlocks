/////////////////////////////////////////////////////////////////////////////
// Name:        calendarctrl.h
// Purpose:     Calendar control
// Author:      Julian Smart
// Modified by:
// Created:     2008-06-14
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WC_CALENDARCTRL_H_
#define _WC_CALENDARCTRL_H_

class wxAnthemionCalendar;

enum
{
    // show Sunday as the first day of the week (default)
    wxCALENDAR_SUNDAY_FIRST               = 0x0000,

    // show Monder as the first day of the week
    wxCALENDAR_MONDAY_FIRST               = 0x0001,

    // highlight holidays
    wxCALENDAR_SHOW_HOLIDAYS              = 0x0002,

    // disable the year change control, show only the month change one
    wxCALENDAR_NO_YEAR_CHANGE             = 0x0004,

    // don't allow changing neither month nor year (implies
    // wxCAL_NO_YEAR_CHANGE)
    wxCALENDAR_NO_MONTH_CHANGE            = 0x000c,

    // use MS-style month-selection instead of combo-spin combination
    wxCALENDAR_SEQUENTIAL_MONTH_SELECTION = 0x0010,

    // show the neighbouring weeks in the previous and next month
    wxCALENDAR_SHOW_SURROUNDING_WEEKS     = 0x0020
};

/*
 * A flexible calendar control
 */

class wxAnthemionCalendarCtrl: public wxControl
{
    DECLARE_CLASS(wxAnthemionCalendarCtrl)
    DECLARE_EVENT_TABLE()
public:
    wxAnthemionCalendarCtrl() { Init(); }
    wxAnthemionCalendarCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0,
        const wxValidator& validator = wxDefaultValidator);
    ~wxAnthemionCalendarCtrl();

    /// Create
    bool Create(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0,
        const wxValidator& validator = wxDefaultValidator);

    /// Initialise
    void Init();

    /// Creates a calendar object
    virtual wxAnthemionCalendar* CreateCalendar();

    /// Get the current calendar object
    wxAnthemionCalendar* GetCalendar() const { return m_calendar; }

    /// Set the current calendar object
    void SetCalendar(wxAnthemionCalendar* calendar, bool deleteOld = true);

    /// Get best size
    virtual wxSize DoGetBestSize() const;

    /// Set date selection
    virtual void SetSelection(const wxDateTime& date, bool sendEvent = true);

    /// Set date selection without sending an event
    virtual void ChangeSelection(const wxDateTime& date) { SetSelection(date, false); }

    /// Get date selection
    wxDateTime GetSelection() const;

    /// Determine how day backgrounds will be coloured
    virtual wxColour GetDayBackgroundColour(const wxDateTime& date);

    /// Determine how day foreground (text) will be coloured
    virtual wxColour GetDayForegroundColour(const wxDateTime& date);

// Event handlers

    void OnPaint(wxPaintEvent& event);
    void OnMouseEvent(wxMouseEvent& event);
    void OnChar(wxKeyEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnEraseBackground(wxEraseEvent& event);

protected:

    wxAnthemionCalendar* m_calendar;
};

class WXDLLEXPORT wxAnthemionCalendarEvent: public wxNotifyEvent
{
public:
    wxAnthemionCalendarEvent(wxEventType commandType = wxEVT_NULL, int id = 0):
                 wxNotifyEvent(commandType, id)
    {

    }

    void SetDate(const wxDateTime& date) { m_date = date; }
    const wxDateTime& GetDate() const { return m_date; }

private:

    wxDateTime  m_date;

    DECLARE_DYNAMIC_CLASS(wxAnthemionCalendarEvent);
};

typedef void (wxEvtHandler::*wxAnthemionCalendarEventFunction)(wxAnthemionCalendarEvent&);

// ----------------------------------------------------------------------------
// calendar control events and macros for handling them
// ----------------------------------------------------------------------------

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_ANTHEMION_CALENDAR_DATE_CHANGED, 800)
END_DECLARE_EVENT_TYPES()

#define EVT_ANTHEMION_CALENDAR_DATE_CHANGED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_ANTHEMION_CALENDAR_DATE_CHANGED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxAnthemionCalendarEventFunction) & fn, (wxObject *) NULL ),

/*
 * The parts of the control
 */

typedef enum {
    wxANTHEMION_CALENDAR_PART_MONTH_YEAR,
    wxANTHEMION_CALENDAR_PART_MONTH_NAME,
    wxANTHEMION_CALENDAR_PART_MONTH_SPIN,
    wxANTHEMION_CALENDAR_PART_YEAR_NAME,
    wxANTHEMION_CALENDAR_PART_YEAR_SPIN,
    wxANTHEMION_CALENDAR_PART_DAY_NAMES,
    wxANTHEMION_CALENDAR_PART_DAY_GRID
} wxAnthemionCalendarParts;

/*
 * Hit-test codes
 */

#define wxANTHEMION_CALENDAR_HITTEST_NONE                   0x0000
#define wxANTHEMION_CALENDAR_HITTEST_DAY                    0x0001
#define wxANTHEMION_CALENDAR_HITTEST_PREVIOUS_MONTH         0x0002
#define wxANTHEMION_CALENDAR_HITTEST_NEXT_MONTH             0x0004
#define wxANTHEMION_CALENDAR_HITTEST_PREVIOUS_YEAR          0x0008
#define wxANTHEMION_CALENDAR_HITTEST_NEXT_YEAR              0x0010

/*
 * A class for rendering a calendar on a device context and processing input from it.
 * Derive from it and plug into wxAnthemionCalendarCtrl in order to
 * respond to events and determine how days will be coloured.
 */

class wxAnthemionCalendar: public wxEvtHandler
{
    DECLARE_CLASS(wxAnthemionCalendar)
    DECLARE_EVENT_TABLE()
public:
    wxAnthemionCalendar(wxWindow* win);
    ~wxAnthemionCalendar();

    /// Initialisation
    void Init();

// Public API

    /// Set date selection
    virtual void SetSelection(const wxDateTime& date, bool sendEvent = true);

    /// Set date selection without sending an event
    virtual void ChangeSelection(const wxDateTime& date) { SetSelection(date, false); }

    /// Get date selection
    wxDateTime GetSelection() const { return m_currentDate; }

    /// Determine how day backgrounds will be coloured
    virtual wxColour GetDayBackgroundColour(const wxDateTime& date);

    /// Determine how day foreground (text) will be coloured
    virtual wxColour GetDayForegroundColour(const wxDateTime& date);

    /// Set/get background colour
    virtual void SetBackgroundColour(const wxColour& colour) { m_backgroundColour = colour; }
    virtual wxColour GetBackgroundColour() const { return m_backgroundColour; }

    /// Colours to set statically

    const wxColour& GetDefaultDayBackgroundColour() const { return m_defaultDayBackgroundColour; }
    const wxColour& GetDayNameBackgroundColour() const { return m_dayNameBackgroundColour; }
    const wxColour& GetMonthBackgroundColour() const { return m_monthBackgroundColour; }

    const wxColour& GetDefaultDayForegroundColour() const { return m_defaultDayForegroundColour; }
    const wxColour& GetDayNameForegroundColour() const { return m_dayNameForegroundColour; }
    const wxColour& GetMonthForegroundColour() const { return m_monthForegroundColour; }

    const wxColour& GetGridLineColour() const { return m_gridLineColour; }

    const wxColour& GetDefaultSelectionBackgroundColour() const { return m_defaultSelectionBackgroundColour; }
    const wxColour& GetDefaultSelectionForegroundColour() const { return m_defaultSelectionForegroundColour; }

    const wxColour& GetButtonBackgroundColour() const { return m_buttonBackgroundColour; }

    const wxColour& GetInvalidDateBackgroundColour() const { return m_invalidDateBackgroundColour; }

    void SetDefaultDayBackgroundColour(const wxColour& colour) { m_defaultDayBackgroundColour = colour; }
    void SetDayNameBackgroundColour(const wxColour& colour) { m_dayNameBackgroundColour = colour; }
    void SetMonthBackgroundColour(const wxColour& colour) { m_monthBackgroundColour = colour; }

    void SetDefaultDayForegroundColour(const wxColour& colour) { m_defaultDayForegroundColour = colour; }
    void SetDayNameForegroundColour(const wxColour& colour) { m_dayNameForegroundColour = colour; }
    void SetMonthForegroundColour(const wxColour& colour) { m_monthForegroundColour = colour; }

    void SetGridLineColour(const wxColour& colour) { m_gridLineColour = colour; }

    void SetDefaultSelectionBackgroundColour(const wxColour& colour) { m_defaultSelectionBackgroundColour = colour; }
    void SetDefaultSelectionForegroundColour(const wxColour& colour) { m_defaultSelectionForegroundColour = colour; }

    void SetButtonBackgroundColour(const wxColour& colour) { m_buttonBackgroundColour = colour; }

    void SetInvalidDateBackgroundColour(const wxColour& colour) { m_invalidDateBackgroundColour = colour; }

    /// Set position and size
    void SetRect(const wxRect& rect) { m_rect = rect; }

    /// Get position and size
    wxRect GetRect() const { return m_rect; }

    /// Set font for days
    void SetFont(const wxFont& font) { m_font = font; }

    /// Get font for days
    wxFont GetFont() const { return m_font; }

    /// Set style
    void SetStyle(long style) { m_style = style; }

    /// Get style
    long GetStyle() const { return m_style; }

    /// Set window
    void SetWindow(wxWindow* win) { m_window = win; }

    /// Get window
    wxWindow* GetWindow() const { return m_window; }

    // Margin between control edge and content
    void SetMargin(int margin) { m_margin = margin; }
    int GetMargin() const { return m_margin; }

// Implementation

    /// Draw the calendar
    virtual bool Draw(wxDC& dc, wxWindow* win, const wxRect& rect);

    /// Draw the calendar background
    virtual bool DrawBackground(wxDC& dc, wxWindow* win, const wxRect& rect);

    /// Draw the calendar month/year controls
    virtual bool DrawMonthYear(wxDC& dc, wxWindow* win, const wxRect& dayYearSpace);

    /// Draw the day titles
    virtual bool DrawDayTitles(wxDC& dc, wxWindow* win, const wxRect& dayTitleRect);

    /// Draw the days
    virtual bool DrawDays(wxDC& dc, wxWindow* win, const wxRect& dayRect);

    /// Process the mouse event
    virtual bool ProcessMouseEvent(wxMouseEvent& event, wxEvtHandler* eventSink);

    /// Process the char event
    virtual bool ProcessCharEvent(wxKeyEvent& event, wxEvtHandler* eventSink);

    /// Send a selection event
    virtual bool SendSelectionEvent(const wxDateTime& date, wxEvtHandler* eventSink);

    /// Get the rect for the specified part
    virtual wxRect GetPartRect(wxDC& dc, const wxRect& overallRect, wxAnthemionCalendarParts part) const;

    /// Get the best size given the fonts and dimensions
    virtual wxSize GetBestSize() const;

    /// Should this date be shown?
    bool IsDateShown(const wxDateTime& date) const;

    /// Get the first date to be displayed
    wxDateTime GetStartDate() const;

    /// Get button size from character height
    wxSize ComputeButtonSize(int charHeight) const;

    /// Hit test
    int HitTest(const wxPoint& pt, int& day);

protected:

    wxDateTime      m_currentDate;
    wxRect          m_rect;
    wxFont          m_font;
    wxColour        m_backgroundColour;

    wxColour        m_defaultDayBackgroundColour;
    wxColour        m_dayNameBackgroundColour;
    wxColour        m_monthBackgroundColour;

    wxColour        m_defaultDayForegroundColour;
    wxColour        m_dayNameForegroundColour;
    wxColour        m_monthForegroundColour;

    wxColour        m_gridLineColour;
    wxColour        m_defaultSelectionBackgroundColour;
    wxColour        m_defaultSelectionForegroundColour;
    wxColour        m_invalidDateBackgroundColour;

    wxColour        m_buttonBackgroundColour;

    // Margin between control edge and content
    int             m_margin;

    wxArrayString   m_weekDays;
    long            m_style;
    wxWindow*       m_window;

    wxRect          m_buttonRectPreviousMonth;
    wxRect          m_buttonRectNextMonth;

    wxRect          m_dayRects[31];
};

#endif
    // _WC_CALENDARCTRL_H_

