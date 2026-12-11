/////////////////////////////////////////////////////////////////////////////
// Name:        desktopctrl.cpp
// Purpose:     A generic desktop control class based on wxPinboardCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-25
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/filename.h"
#include "wx/datetime.h"
#include "wx/mimetype.h"
#include "wx/dataobj.h"
#include "wx/clipbrd.h"
#include "wx/dnd.h"
#include "richtextutils/richtextutils.h"
#include "desktop/desktopctrl.h"
#include "desktop/desktop_clock.h"
#include "uiutils/uiutils.h"
#include "uiutils/bmpbuttonminimal.h"
#include "variantutils/variantutils.h"
#include "thumbnail/cachedimagebrowser.h"
#include "pinboard/imageshapepropertiesdialog.h"

#include "desktop/bitmaps/closetool14x14.xpm"

// Fallback image
#include "desktop/bitmaps/startbutton.xpm"

IMPLEMENT_CLASS(wxDesktopCtrl, wxPinboardCtrl)

BEGIN_EVENT_TABLE(wxDesktopCtrl, wxPinboardCtrl)
    EVT_CHAR(wxDesktopCtrl::OnChar)
    EVT_SIZE(wxDesktopCtrl::OnSize)
    EVT_LEFT_DOWN(wxDesktopCtrl::OnMouse)
    EVT_IDLE(wxDesktopCtrl::OnIdle)

    EVT_MENU(wxID_PINBOARD_ALIGN_LEFT, wxDesktopCtrl::OnAlign)
    EVT_MENU(wxID_PINBOARD_ALIGN_RIGHT, wxDesktopCtrl::OnAlign)
    EVT_MENU(wxID_PINBOARD_ALIGN_BOTTOM, wxDesktopCtrl::OnAlign)
    EVT_MENU(wxID_PINBOARD_ALIGN_TOP, wxDesktopCtrl::OnAlign)
    EVT_MENU(wxID_PINBOARD_ALIGN_NONE, wxDesktopCtrl::OnAlign)

    EVT_UPDATE_UI(wxID_PINBOARD_ALIGN_LEFT, wxDesktopCtrl::OnUpdateAlign)
    EVT_UPDATE_UI(wxID_PINBOARD_ALIGN_RIGHT, wxDesktopCtrl::OnUpdateAlign)
    EVT_UPDATE_UI(wxID_PINBOARD_ALIGN_BOTTOM, wxDesktopCtrl::OnUpdateAlign)
    EVT_UPDATE_UI(wxID_PINBOARD_ALIGN_TOP, wxDesktopCtrl::OnUpdateAlign)
    EVT_UPDATE_UI(wxID_PINBOARD_ALIGN_NONE, wxDesktopCtrl::OnUpdateAlign)

    EVT_MENU(wxID_PINBOARD_SHAPE_FONT, wxDesktopCtrl::OnShapeFont)
    EVT_UPDATE_UI(wxID_PINBOARD_SHAPE_FONT, wxDesktopCtrl::OnUpdateShapeFont)

    EVT_MENU(wxID_PINBOARD_SHOW_CAPTION, wxDesktopCtrl::OnToggleCaption)
    EVT_UPDATE_UI(wxID_PINBOARD_SHOW_CAPTION, wxDesktopCtrl::OnUpdateToggleCaption)

    EVT_MENU(wxID_PINBOARD_SHAPE_COLOUR, wxDesktopCtrl::OnShapeBackgroundColour)
    EVT_UPDATE_UI(wxID_PINBOARD_SHAPE_COLOUR, wxDesktopCtrl::OnUpdateShapeBackgroundColour)

    EVT_NOTEBOOK_PAGE_CHANGED(wxID_ANY, wxDesktopCtrl::OnPageChanged)

    EVT_MENU(wxID_DELETE, wxDesktopCtrl::OnDelete)

    EVT_MENU(wxID_DESKTOP_LAUNCH_TOOL, wxDesktopCtrl::OnLaunch)
    EVT_MENU(wxID_DESKTOP_ADD_TEXT_NOTE, wxDesktopCtrl::OnAddTextNote)
    EVT_MENU(wxID_DESKTOP_ADD_IMAGE_NOTE, wxDesktopCtrl::OnAddImageNote)
    EVT_MENU(wxID_DESKTOP_ADD_SHORTCUT, wxDesktopCtrl::OnAddShortcut)
    EVT_MENU(wxID_DESKTOP_ADD_TOOL, wxDesktopCtrl::OnAddTool)
    EVT_MENU(wxID_DESKTOP_ADD_SLIDESHOW, wxDesktopCtrl::OnAddSlideshow)

END_EVENT_TABLE()

wxDesktopCtrl::wxDesktopCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

wxDesktopCtrl::~wxDesktopCtrl()
{
    GetData()->SetPinboardCtrl(NULL);
}

bool wxDesktopCtrl::Create(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    SetScrollable(false);
    SetNormalCursor(* wxSTANDARD_CURSOR);

    wxPinboardCtrl::Create(parent, id, pos, size, style);

    m_edgeMargin = HiDPI::Scale(m_edgeMargin, this);
    m_separationX = HiDPI::Scale(m_separationX, this);
    m_separationY = HiDPI::Scale(m_separationY, this);

    m_gridSpacingX = HiDPI::Scale(m_gridSpacingX, this);
    m_gridSpacingY = HiDPI::Scale(m_gridSpacingY, this);

    SetDesktopScrollbars();
    InstallFileDropTarget();

    return true;
}

void wxDesktopCtrl::Init()
{
    m_edgeMargin = 10;
    m_separationX = 10;
    m_separationY = 10;

    m_gridSpacingX = 85;
    m_gridSpacingY = 85;

    m_needEditorResize = false;
    
    m_launchButton = NULL;
    m_editorBook = NULL;
}

// Set the scrollbars
void wxDesktopCtrl::SetDesktopScrollbars()
{
    int minPixelsX = GetMinDesktopSize().x;
    int minPixelsY = GetMinDesktopSize().y;

    if (m_editorBook && m_editorBook->IsShown())
    {
        minPixelsX = wxMax(minPixelsX, (m_editorBook->GetRect().GetRight()));
        minPixelsY = wxMax(minPixelsY, (m_editorBook->GetRect().GetBottom()));
    }

    int ppuX = HiDPI::Scale(10, this);
    int ppuY = HiDPI::Scale(10, this);
    int unitsX = minPixelsX/ppuX;
    int unitsY = minPixelsY/ppuY;
    SetScrollbars(ppuX, ppuY, unitsX, unitsY);
}

// Reset everything to factory defaults
void wxDesktopCtrl::ResetDesktop()
{
    m_launchButton = NULL;

    HideEditorBook();

    SetMinDesktopSize(GetDefaultMinDesktopSize());

    GetToolsDB()->ResetVisualProperties();

    GetToolsDB()->AdaptToLightOrDarkMode();

    GetToolsDB()->ClearAndInitializeTools();

    CreateLaunchButton();

    SetDesktopScrollbars();

    DoInitialLayout();
    DoDesktopLayout();
}

/*
 * Drop target so we can drop files on the shortcut.
 */

class wxDesktopFileDropTarget: public wxFileDropTarget
{
public:
    wxDesktopFileDropTarget(wxDesktopCtrl* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames)
    {
        return m_pOwner->OnDropFiles(x, y, filenames);
    }

private:
    wxDesktopCtrl* m_pOwner;
};

// Install file drop target
void wxDesktopCtrl::InstallFileDropTarget()
{
    SetDropTarget(new wxDesktopFileDropTarget(this));
}

// File drop behaviour
bool wxDesktopCtrl::OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames)
{
    wxSize clientSize(GetClientSize());
    size_t i;
    for (i = 0; i < filenames.GetCount(); i++)
    {
        wxString filename = filenames[i];

        wxString ext = FileUtilities::GetExtension(filename);

#ifdef __WXMSW__
        if (ext.Lower() == wxT("lnk"))
        {
            filename = FileUtilities::GetShortcutTarget(filename);
        }
#endif
        if (!filename.IsEmpty() && (wxFileExists(filename) || wxDirExists(filename)))
        {
            int tolerance = HiDPI::Scale(50, this);
            if ((x + tolerance) > clientSize.x)
                x = tolerance;
            if ((y + tolerance) > clientSize.y)
                y = tolerance;
            if (wxImageBlock::DetermineImageType(filename) != -1)
            {
                // Image
                SetMenuPosition(wxPoint(x, y));
                wxImageDesktopShape* imageShape = new wxImageDesktopShape;
                if (!wxImagePinboardShape::InsertPicture(imageShape, filename, GetData(), this))
                    delete imageShape;
            }
            else
            {
                // Shortcut
                wxString fullPath = filename;
                wxString filenameOnly = wxFileNameFromPath(fullPath);
                
                wxTool tool;
                tool.m_location = fullPath;
                tool.m_untranslatedLocation = fullPath;
                tool.m_title = filenameOnly;
                
                wxIconPinboardShape* shape = GetToolsDB()->CreateShapeForTool(tool, this);
                shape->SetPosition(wxPoint(x,y));
                shape->SetAlignment(wxPINBOARD_ALIGN_NONE);
                
                wxPinboardCommand* cmd = new wxPinboardCommand(_("New Shortcut"), GetData());
                cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, shape, NULL));
                GetData()->GetCommandProcessor()->Submit(cmd);
                
                shape->InitialLayout(this);
                shape->Refresh(GetData());
            }

            x += tolerance;
            y += tolerance;
        }
    }
    return true;
}

// Delete
void wxDesktopCtrl::OnDelete(wxCommandEvent& event)
{
    DeleteActiveShapes();
}

// Alignment
void wxDesktopCtrl::OnAlign(wxCommandEvent& event)
{
    wxList shapes;
    GetActiveShapes(shapes);

    wxPinboardShapeAlignment alignment = wxPINBOARD_ALIGN_NONE;
    if (event.GetId() == wxID_PINBOARD_ALIGN_LEFT)
        alignment = wxPINBOARD_ALIGN_LEFT;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_RIGHT)
        alignment = wxPINBOARD_ALIGN_RIGHT;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_TOP)
        alignment = wxPINBOARD_ALIGN_TOP;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_BOTTOM)
        alignment = wxPINBOARD_ALIGN_BOTTOM;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_NONE)
        alignment = wxPINBOARD_ALIGN_NONE;

    if (shapes.GetCount() > 0)
    {
        for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            shape->SetAlignment(alignment);
        }
        DoDesktopLayout(false);
    }
}

void wxDesktopCtrl::OnUpdateAlign(wxUpdateUIEvent& event)
{
    wxList shapes;
    GetActiveShapes(shapes);

    wxPinboardShapeAlignment alignment = wxPINBOARD_ALIGN_NONE;
    if (event.GetId() == wxID_PINBOARD_ALIGN_LEFT)
        alignment = wxPINBOARD_ALIGN_LEFT;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_RIGHT)
        alignment = wxPINBOARD_ALIGN_RIGHT;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_TOP)
        alignment = wxPINBOARD_ALIGN_TOP;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_BOTTOM)
        alignment = wxPINBOARD_ALIGN_BOTTOM;
    else if (event.GetId() == wxID_PINBOARD_ALIGN_NONE)
        alignment = wxPINBOARD_ALIGN_NONE;

    if (shapes.GetCount() == 1)
    {
        wxPinboardShape* shape = GetFirstShape(shapes);
        event.Check(shape->GetAlignment() == alignment);
    }
    else
    {
        event.Check(false);
    }
}

/// Create the clock
void wxDesktopCtrl::CreateClock(bool create)
{
    wxClockShape* existingClock = FindClock();

    if (create && !existingClock)
    {
        wxClockShape* shape = new wxClockShape;
        shape->SetAlignment(wxPINBOARD_ALIGN_BOTTOM);
        shape->InitialLayout(this);
        wxPinboardCommand* cmd = new wxPinboardCommand(_("New Clock"), GetData());
        cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, shape, NULL));
        GetData()->GetCommandProcessor()->Submit(cmd);
    }
    else if (!create && existingClock)
    {
        wxPinboardCommand* cmd = new wxPinboardCommand(_("Delete Clock"), GetData());
        cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_CUT_SHAPE, NULL, existingClock));
        GetData()->GetCommandProcessor()->Submit(cmd);
    }
}

/// Find the clock, if any
wxClockShape* wxDesktopCtrl::FindClock()
{
    wxClockShape* existingClock = NULL;
    for (wxList::compatibility_iterator node = GetData()->GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxClockShape* shape = wxDynamicCast(node->GetData(), wxClockShape);
        if (shape)
        {
            existingClock = shape;
            break;
        }
    }
    return existingClock;
}

void wxDesktopCtrl::OnChar(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_DELETE && CanCut())
        DeleteActiveShapes();
    else if (event.GetKeyCode() == WXK_TAB)
    {
        Navigate(!event.ShiftDown());
    }
    else if (event.GetKeyCode() == WXK_RIGHT || event.GetKeyCode() == WXK_DOWN)
    {
        Navigate(true);
    }
    else if (event.GetKeyCode() == WXK_LEFT || event.GetKeyCode() == WXK_UP)
    {
        Navigate(false);
    }
    else if (event.GetKeyCode() == WXK_RETURN)
    {
        wxPinboardShape* shape = GetData()->GetShapeFocus();
        if (shape)
            shape->OnActivateTool(this);
    }
    else
        event.Skip();
}

void wxDesktopCtrl::OnSize(wxSizeEvent& event)
{
    DoDesktopLayout(true);
}

void wxDesktopCtrl::DoEndDragShapes(wxList& draggedShapes, const wxPoint& pos)
{
    // Find physical position on window
    wxPoint physicalPos = GetCurrentPixelScrollPosition() + pos;

    wxPinboardCtrl::DoEndDragShapes(draggedShapes, pos);

    int edgeMargin = 100;
    wxSize clientSize = GetClientSize();

    bool changedAlignment = false;
    wxUnusedVar(changedAlignment);

    for (wxList::compatibility_iterator node = draggedShapes.GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        if (physicalPos.x < edgeMargin && shape->GetAlignment() != wxPINBOARD_ALIGN_LEFT)
        {
            shape->SetAlignment(wxPINBOARD_ALIGN_LEFT);
            changedAlignment = true;
        }
        else if (physicalPos.x > (clientSize.x - edgeMargin) && shape->GetAlignment() != wxPINBOARD_ALIGN_RIGHT)
        {
            shape->SetAlignment(wxPINBOARD_ALIGN_RIGHT);
            changedAlignment = true;
        }
        else if (physicalPos.y < edgeMargin && shape->GetAlignment() != wxPINBOARD_ALIGN_TOP)
        {
            shape->SetAlignment(wxPINBOARD_ALIGN_TOP);
            changedAlignment = true;
        }
        else if (physicalPos.y > (clientSize.y - edgeMargin) && shape->GetAlignment() != wxPINBOARD_ALIGN_BOTTOM)
        {
            shape->SetAlignment(wxPINBOARD_ALIGN_BOTTOM);
            changedAlignment = true;
        }
        else
        {
            // Try rectangle in middle of screen
            wxSize sz(clientSize.x/2, clientSize.y/2);
            wxRect rect(wxPoint((clientSize.x - sz.x)/2, (clientSize.y - sz.y)/2), sz);
            if (rect.Contains(physicalPos))
            {
                shape->SetAlignment(wxPINBOARD_ALIGN_NONE);
                changedAlignment = true;
            }
        }
    }

    DoDesktopLayout();
}

/// Find the overall rect taken up by the shapes in this orientation
wxRect wxDesktopCtrl::FindOccupiedSpace(wxPinboardShapeAlignment alignment, const wxRect& rect, bool setPositions)
{
    wxList unsortedShapes, shapes;
    if (!GetData()->GetShapes().GetShapesForAlignment(alignment, unsortedShapes))
    {
        return wxRect(0, 0, 0, 0);
    }

    GetData()->GetShapes().GetSortedShapes(unsortedShapes, shapes);

    wxRect availableSpace;

    if (alignment == wxPINBOARD_ALIGN_TOP)
    {
        wxArrayInt rowHeights;

        for (int pass = 1; pass <= 2; pass++)
        {
            // Use fixed width
            
            int maxRowHeight = 0;
            int maxRight = rect.x;
            
            int x = rect.GetLeft();
            int y = rect.GetTop();

            int row = 0;

            for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
            {
                wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
                wxSize size = shape->GetSize();
                if ((x + size.x) > (rect.x + rect.GetWidth()) && x != rect.GetLeft())
                {
                    y = y + wxMax(maxRowHeight, m_gridSpacingY) + GetSeparationY();
                    x = rect.GetLeft();
                    maxRowHeight = 0;

                    row ++;
                }
                
                if (setPositions)
                {
                    wxPoint pt(wxPoint(x, y));
                    if (0) // pass == 2)
                        pt.y = pt.y + (rowHeights[row] - shape->GetSize().y)/2;

                    shape->SetPosition(pt);
                }
                
                int rightMost = x + wxMax(size.x, m_gridSpacingX) + GetSeparationX();
                if (rightMost > maxRight)
                    maxRight = rightMost;
                
                if (size.y > maxRowHeight)
                {
                    maxRowHeight = size.y;

                    if (pass == 1)
                    {
                        rowHeights.SetCount(row+1);
                        rowHeights[row] = maxRowHeight;
                    }
                }
                
                x = x + wxMax(size.x, m_gridSpacingX) + GetSeparationX();
            }

            int height = y + maxRowHeight - rect.GetTop();            
            availableSpace = wxRect(rect.x, rect.y, (maxRight - rect.x), height);
        }
        
    }
    else if (alignment == wxPINBOARD_ALIGN_BOTTOM)
    {
        wxArrayInt rowHeights;
        
        for (int pass = 1; pass <= 2; pass++)
        {
            // Use fixed width
            
            int maxRowHeight = 0;
            int maxRight = rect.x;
            
            int x = rect.GetLeft();
            int y = rect.GetBottom();
            
            int row = 0;

            for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
            {
                wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
                wxSize size = shape->GetSize();
                if ((x + size.x) > (rect.x + rect.GetWidth()) && x != rect.GetLeft())
                {
                    y = y - wxMax(maxRowHeight, m_gridSpacingY) - GetSeparationY();
                    x = rect.GetLeft();
                    maxRowHeight = 0;

                    row ++;
                }
                
                if (setPositions)
                {
                    wxPoint pt(wxPoint(x, y - shape->GetSize().y));
                    if (0) // pass == 2)
                        pt.y = pt.y + (rowHeights[row] - shape->GetSize().y)/2;

                    shape->SetPosition(pt);
                }
                
                int rightMost = x + wxMax(size.x, m_gridSpacingX) + GetSeparationX();
                if (rightMost > maxRight)
                    maxRight = rightMost;
                
                if (size.y > maxRowHeight)
                {
                    maxRowHeight = size.y;

                    if (pass == 1)
                    {
                        rowHeights.SetCount(row+1);
                        rowHeights[row] = maxRowHeight;
                    }
                }
                
                x = x + wxMax(size.x, m_gridSpacingX) + GetSeparationX();
            }
            
            int height = rect.GetBottom() - (y - maxRowHeight);
            
            availableSpace = wxRect(rect.x, rect.y, (maxRight - rect.x), height);
        }
    }
    else if (alignment == wxPINBOARD_ALIGN_LEFT)
    {
        // Use fixed height

        int maxRowWidth = 0;
        int maxBottom = rect.y;

        int x = rect.GetLeft();
        int y = rect.GetTop();

        for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            wxSize size = shape->GetSize();
            if ((y + size.y) > (rect.y + rect.GetHeight()) && y != rect.GetTop())
            {
                x = x + wxMax(maxRowWidth, m_gridSpacingX) + GetSeparationX();
                y = rect.GetTop();
                maxRowWidth = 0;
            }

            if (setPositions)
                shape->SetPosition(wxPoint(x, y));

            int bottomMost = y + wxMax(size.y, m_gridSpacingY) + GetSeparationY();
            if (bottomMost > maxBottom)
                maxBottom = bottomMost;

            if (size.x > maxRowWidth)
                maxRowWidth = size.x;
            
            y = y + wxMax(size.y, m_gridSpacingY) + GetSeparationY();
        }

        int width = x + maxRowWidth - rect.GetLeft();

        availableSpace = wxRect(rect.x, rect.y, width, rect.height);
    }
    else if (alignment == wxPINBOARD_ALIGN_RIGHT)
    {
        // Use fixed height

        int maxRowWidth = 0;
        int maxBottom = rect.y;

        int x = rect.GetRight();
        int y = rect.GetTop();

        for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            wxSize size = shape->GetSize();
            if ((y + size.y) > (rect.y + rect.GetHeight()) && y != rect.GetTop())
            {
                x = x - wxMax(maxRowWidth, m_gridSpacingX) - GetSeparationX();
                y = rect.GetTop();
                maxRowWidth = 0;
            }

            if (setPositions)
                shape->SetPosition(wxPoint(x - shape->GetSize().x, y));

            int bottomMost = y + wxMax(size.y, m_gridSpacingY) + GetSeparationY();
            if (bottomMost > maxBottom)
                maxBottom = bottomMost;

            if (size.x > maxRowWidth)
                maxRowWidth = size.x;
            
            y = y + wxMax(size.y, m_gridSpacingY) + GetSeparationY();
        }

        int width = rect.GetRight() - (x - maxRowWidth);

        availableSpace = wxRect(rect.x, rect.y, width, rect.height);
    }

    return availableSpace;
}

// Called when a command has been executed via Do or Undo
void wxDesktopCtrl::OnDoOrUndo(bool isDo, wxPinboardCommandState* state)
{
    if (!state)
    {
        DoDesktopLayout();
        return;
    }

    if (state->GetCmd() == wxPINBOARD_CMD_CUT_SHAPE || state->GetCmd() == wxPINBOARD_CMD_PASTE_SHAPE ||
        state->GetCmd() == wxPINBOARD_CMD_NEW_SHAPE || state->GetCmd() == wxPINBOARD_CMD_CHANGE_PROPERTIES || state->GetCmd() == wxPINBOARD_CMD_CHANGE_CONTENT)
    {
        wxPinboardShape* shape = state->GetShapeOnWindow() ? state->GetShapeOnWindow() : state->GetSavedState();
        if (shape && shape->IsKindOf(CLASSINFO(wxIconPinboardShape)))
        {
            DoDesktopLayout();
            GetToolsDB()->RegenerateToolMenu();
        }
    }
}

void wxDesktopCtrl::OnShapeFont(wxCommandEvent& WXUNUSED(event))
{
#if 0
    // Don't use this - doesn't correctly change current note selection,
    // and it changes all current shapes - so doesn't affect future shapes.
    ChangeFont();
#else
    // This version changes the basic font, and so will affect future
    // shapes also. It does the same as clicking on More from the
    // overall font toolbar button.

    wxRichTextScalingHelper::ChangeOverallFont(GetData(), GetToolsDB()->GetStyleSheet(), GetToolsDB()->GetScaledStyleSheet());
    GetData()->SetModified(true);
#endif
}

void wxDesktopCtrl::OnUpdateShapeFont(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void wxDesktopCtrl::OnToggleCaption(wxCommandEvent& event)
{
    ToggleCaption();
}

void wxDesktopCtrl::OnUpdateToggleCaption(wxUpdateUIEvent& event)
{
    event.Enable(true);
    event.Check(UpdateToggleCaption());
}

void wxDesktopCtrl::OnShapeBackgroundColour(wxCommandEvent& WXUNUSED(event))
{
    ChangeBackgroundColour();
}

void wxDesktopCtrl::OnUpdateShapeBackgroundColour(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void wxDesktopCtrl::DeleteActiveShapes()
{
    wxList shapes;
    GetActiveShapes(shapes);
    if (shapes.GetCount() > 0)
    {
        wxString cmdName;
        if (shapes.GetCount() == 1)
            cmdName = _("Delete Object");
        else
            cmdName = _("Delete Objects");
        
        wxPinboardCommand* cmd = new wxPinboardCommand(cmdName, GetData());
        for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            
            cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_CUT_SHAPE, NULL, shape));
        }

        GetToolsDB()->GetDesktopData().GetCommandProcessor()->Submit(cmd);
    }
}

// Find the next or previous alignment area
wxPinboardShapeAlignment wxDesktopCtrl::GetNextAlignment(wxPinboardShapeAlignment alignment, bool forward)
{
    if (forward)
    {
        if (alignment == wxPINBOARD_ALIGN_LEFT)
            return wxPINBOARD_ALIGN_BOTTOM;
        else if (alignment == wxPINBOARD_ALIGN_BOTTOM)
            return wxPINBOARD_ALIGN_RIGHT;
        else if (alignment == wxPINBOARD_ALIGN_RIGHT)
            return wxPINBOARD_ALIGN_TOP;
        else if (alignment == wxPINBOARD_ALIGN_TOP)
            return wxPINBOARD_ALIGN_NONE;
        else if (alignment == wxPINBOARD_ALIGN_NONE)
            return wxPINBOARD_ALIGN_LEFT;
    }
    else
    {
        if (alignment == wxPINBOARD_ALIGN_LEFT)
            return wxPINBOARD_ALIGN_NONE;
        else if (alignment == wxPINBOARD_ALIGN_NONE)
            return wxPINBOARD_ALIGN_TOP;
        else if (alignment == wxPINBOARD_ALIGN_TOP)
            return wxPINBOARD_ALIGN_RIGHT;
        else if (alignment == wxPINBOARD_ALIGN_RIGHT)
            return wxPINBOARD_ALIGN_BOTTOM;
        else if (alignment == wxPINBOARD_ALIGN_BOTTOM)
            return wxPINBOARD_ALIGN_LEFT;
    }
    return wxPINBOARD_ALIGN_NONE;
}

// Find the shape prior or after this one
wxPinboardShape* wxDesktopCtrl::FindNextOrPreviousShape(wxPinboardShape* shape, bool nextShape)
{
    wxPinboardShapeAlignment alignment;
    if (shape)
        alignment = shape->GetAlignment();
    else if (nextShape)
        alignment = wxPINBOARD_ALIGN_LEFT;
    else // if (!nextShape)
        alignment = wxPINBOARD_ALIGN_NONE;

    wxPinboardShapeAlignment initialAlignment = alignment;

    while (true)
    {
        wxList unsortedShapes, shapes;
        GetData()->GetShapes().GetShapesForAlignment(alignment, unsortedShapes);            
        GetData()->GetShapes().GetSortedShapes(unsortedShapes, shapes);

        if (shapes.GetCount() > 0)
        {
            if (!shape)
            {
                if (nextShape)
                    return (wxPinboardShape*) shapes.GetFirst()->GetData();
                else
                    return (wxPinboardShape*) shapes.GetLast()->GetData();
            }
            else
            {
                wxList::compatibility_iterator node = shapes.Find(shape);
                if (node && nextShape && node->GetNext())
                {
                    return (wxPinboardShape*) node->GetNext()->GetData();
                }
                else if (node && !nextShape && node->GetPrevious())
                {
                    return (wxPinboardShape*) node->GetPrevious()->GetData();
                }
                else
                {
                    // We're no longer looking for this shape in the next alignment
                    shape = NULL;
                    alignment = GetNextAlignment(alignment, nextShape);
                }
            }
        }
        else
        {
            shape = NULL;
            alignment = GetNextAlignment(alignment, nextShape);
        }

        if (alignment == initialAlignment)
            return NULL;
    }
    return NULL;
}

void wxDesktopCtrl::OnMouse(wxMouseEvent& event)
{
    if (event.LeftDown() && GetEditorBook() && GetEditorBook()->IsShown())
    {
        wxPoint mousePos = event.GetPosition();
        wxRect rect;
        GetVirtualRect(rect);
        mousePos.x += rect.x;
        mousePos.y += rect.y;
        
        wxPinboardShape* shape = FindShape(mousePos);

        if (!shape)
            HideEditorBook();
    }
    event.Skip();
}

// Tool launched
void wxDesktopCtrl::OnLaunch(wxCommandEvent& event)
{
    HideTip();
    wxIconPinboardShape* shape = wxDynamicCast(GetClickedShape(), wxIconPinboardShape);
    if (shape)
    {
        shape->GetToolInfo().Launch(wxGetTopLevelParent(this), *GetToolsDB());
    }
}


/// Do layout
bool wxDesktopCtrl::DoDesktopLayout(bool fromOnSize)
{
    wxSize clientSize;
    GetVirtualSize(& clientSize.x, & clientSize.y);

    int launchButtonHeight = 0;

    if (m_launchButton)
    {
        // TODO: don't limit the whole client area, reuse some space for the bottom row of icons

        m_launchButton->Move(wxPoint(GetEdgeMargin(), clientSize.y - m_launchButton->GetSize().y - GetEdgeMargin()));

        launchButtonHeight = m_launchButton->GetSize().y + GetSeparationY() + GetEdgeMargin();
    }

    // First do bottom and top
    wxRect rectForTop(GetEdgeMargin(), GetEdgeMargin(), clientSize.x - 2*GetEdgeMargin(), clientSize.y - 2*GetEdgeMargin());

    wxRect topRect = FindOccupiedSpace(wxPINBOARD_ALIGN_TOP, rectForTop, false);
    topRect.x = (clientSize.x - topRect.width)/2;
    wxRect topRect2 = FindOccupiedSpace(wxPINBOARD_ALIGN_TOP, topRect, true);
    wxUnusedVar(topRect2);

    wxRect rectForBottom = rectForTop;
    if (m_launchButton)
        rectForBottom.width -= (m_launchButton->GetSize().x + GetSeparationY());

    // Now see what the height of the bottom rect will be
    wxRect bottomRect = FindOccupiedSpace(wxPINBOARD_ALIGN_BOTTOM, rectForBottom, false);

    // Try centering the rectangle
    bottomRect.x = (clientSize.x - bottomRect.width)/2;
    if (m_launchButton)
        bottomRect.x = wxMax(bottomRect.x, m_launchButton->GetRect().GetRight() + GetSeparationX());
    bottomRect.y = clientSize.y - bottomRect.height - GetEdgeMargin();

    wxRect bottomRect2 = FindOccupiedSpace(wxPINBOARD_ALIGN_BOTTOM, bottomRect, true);
    wxUnusedVar(bottomRect2);

    wxRect rectForLeft = wxRect(GetEdgeMargin(), GetEdgeMargin(), clientSize.x - 2*GetEdgeMargin(), clientSize.y - 2*GetEdgeMargin());
    wxRect rectForRight = wxRect(GetEdgeMargin(), GetEdgeMargin(), clientSize.x - 2*GetEdgeMargin(), clientSize.y - 2*GetEdgeMargin());

    if (topRect.GetHeight() != 0)
    {
        // Find how much space was taken by top shapes
        rectForLeft.y = topRect.GetBottom() + GetSeparationY();
        rectForLeft.height -= (topRect.GetHeight() + GetSeparationY());

        rectForRight.y = topRect.GetBottom() + GetSeparationY();
        rectForRight.height -= (topRect.GetHeight() + GetSeparationY());
    }

    if (bottomRect.GetHeight() != 0)
    {
        // Find how much space was taken by bottom shapes
        rectForLeft.height -= (bottomRect.GetHeight() + GetSeparationY());
        rectForRight.height -= (bottomRect.GetHeight() + GetSeparationY());
    }

    rectForLeft.height -= launchButtonHeight;
    rectForRight.height -= launchButtonHeight;

    wxRect leftRect = FindOccupiedSpace(wxPINBOARD_ALIGN_LEFT, rectForLeft, true /* set positions */);
    wxUnusedVar(leftRect);

    // Now find rect for right edge

    wxRect rectForRight2 = FindOccupiedSpace(wxPINBOARD_ALIGN_RIGHT, rectForRight, false);

    if (rectForRight2.GetWidth() != 0)
    {
        rectForRight2.x = clientSize.x - rectForRight2.width - GetSeparationX();

        wxRect rightRect = FindOccupiedSpace(wxPINBOARD_ALIGN_RIGHT, rectForRight2, true /* set positions */);
        wxUnusedVar(rightRect);
    }

    if (GetEditorBook() && GetEditorBook()->IsShown())
    {
        // 2013-05-30: We definitely need this because of reentrancy problems
        // when wxScrollHelper::AdjustScrollbars() causes further size changes.
        // This is because we have the relatively rare occurrence of scrolled window
        // within a scrolled window.
#if 1 // 0 // defined(__WXMSW__) || defined(__WXGTK__)
        if (fromOnSize)
            SetNeedEditorResize(true);
        else
#endif
            PositionEditor();
    }

    SetDesktopScrollbars();

    Refresh(false);

    return true;
}

void wxDesktopCtrl::DrawShapes(wxDC& dc, wxRegion* updateRegion)
{
    wxPinboardCtrl::DrawShapes(dc, updateRegion);

    if (GetEditorBook() && GetEditorBook()->IsShown())
    {
        wxRect rect(GetEditorBook()->GetRect());

        wxPoint pos = GetCurrentPixelScrollPosition() + rect.GetPosition();
        rect.SetPosition(pos);

        //  For some reason, it interferes with borders on Mac
#ifdef __WXMAC__
        rect.x += 2;
        rect.y += 2;
        rect.width -= 4;
        rect.height -= 4;
#endif

        m_dropShadow.Draw(rect, dc);
    }
}

// Navigate forward (1) or backward (-1)
bool wxDesktopCtrl::Navigate(bool forward)
{
    wxPinboardShape* shape = GetData()->GetShapeFocus();
    wxPinboardShape* nextShape = FindNextOrPreviousShape(shape, forward);
    if (nextShape && nextShape != shape)
    {
        DeselectAll(NULL);
        GetData()->SelectShape(nextShape, true);
        SetShapeFocus(nextShape);
        if (GetToolTipsEnabled())
            ShowTip(nextShape);
    }

    return true;
}

// Copy
void wxDesktopCtrl::DoCopy()
{
    if (wxTheClipboard->Open())
    {
        wxTheClipboard->Clear();
        wxTheClipboard->Close();
    }

    wxList shapes;
    GetActiveShapes(shapes);

    if (shapes.GetCount() == 1)
    {
        wxPinboardShape* shape = GetFirstShape(shapes);
        
        GetClipboard().CopyShape(GetData(), shape);
        
        wxImagePinboardShape* imageShape = wxDynamicCast(shape, wxImagePinboardShape);
        if (imageShape)
        {
            wxImage image;
            if (imageShape->GetImageBlock().Load(image))
            {
                wxBitmap bmp = image;
                if (wxTheClipboard->Open())
                {
                    wxTheClipboard->SetData(new wxBitmapDataObject(bmp));
                    wxTheClipboard->Close();
                }
            }
            return;
        }
        else
        {
            CopyTextToClipboard(shape->GetClipboardText());
        }
    }
    else
    {
        GetClipboard().Empty();
        GetClipboard().SetTimeStamp();
        
        wxString text;
        for (wxList::compatibility_iterator node = GetData()->GetSelections().GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            GetClipboard().GetShapes().Append(shape->Clone());
            
            wxString shapeText = shape->GetClipboardText();
            if (!shapeText.IsEmpty())
            {
                if (!text.IsEmpty())
                    text += wxT("\n");
                text += shapeText;
            }
        }
        if (!text.IsEmpty())
            CopyTextToClipboard(text);
    }
}

// Copy text to the clipboard
bool wxDesktopCtrl::CopyTextToClipboard(const wxString& text)
{
    if (!text.IsEmpty())
    {
        if (wxTheClipboard->Open())
        {
            if (!wxTheClipboard->AddData(new wxTextDataObject(text)))
            {
                wxMessageBox(_("Sorry, could not add text to the clipboard."));
            }
            wxTheClipboard->Close();
            
            return true;
        }
        else
        {
            wxMessageBox(_("Sorry, could not open clipboard."), _("Note Copy Problem"),
                wxOK|wxICON_EXCLAMATION, wxGetTopLevelParent(this));
            return false;
        }
    }

    return true;
}

bool wxDesktopCtrl::CanCopy()
{
    return (GetData()->GetSelections().GetCount() > 0) || (GetClickedShape() != NULL) || (GetShapeFocus() != NULL);
}

// Cut
void wxDesktopCtrl::DoCut()
{
    DeleteActiveShapes();
}

bool wxDesktopCtrl::CanCut()
{
    return (GetData()->GetSelections().GetCount() > 0) || (GetClickedShape() != NULL) || (GetShapeFocus() != NULL);
}

// Paste
void wxDesktopCtrl::DoPaste()
{
    wxPoint pos = wxDefaultPosition;

    if (GetMenuPosition() != wxDefaultPosition)
        pos = GetMenuPosition() + GetCurrentPixelScrollPosition();
    
    if (wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            wxBitmapDataObject data;
            wxTheClipboard->GetData(data);
            wxTheClipboard->Close();
            
            wxBitmap bitmap(data.GetBitmap());
            wxImage image(bitmap.ConvertToImage());
            
            CreateImageNote(image, pos);
        }
        wxTheClipboard->Close();
    }
}

// Create a new image shape from an image
bool wxDesktopCtrl::CreateImageNote(const wxImage& image, const wxPoint& pos)
{
    wxBusyCursor busy;

    wxImage im(image);
    
    wxImagePinboardShape::RescaleImageIfNecessary(im, wxGetTopLevelParent(this));

    FinishAllEditing();
    wxPoint p(pos);
    if (p == wxDefaultPosition)
    {
        p = wxPoint(50, 50);
    }
    
    wxPinboardCommand* cmd = new wxPinboardCommand(_("New Picture Note"), GetData());
    wxImagePinboardShape* newShape = new wxImagePinboardShape();
    newShape->GetImageBlock().MakeImageBlock(im);
    
    newShape->SetPosition(p);

    ApplySettings(* GetData(), newShape);

    newShape->RecreateBitmapCache();
    
    cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, newShape, NULL));
    GetData()->GetCommandProcessor()->Submit(cmd);

    return true;
}

bool wxDesktopCtrl::CanPaste()
{
#ifndef __WXGTK__
    if (wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP) /* || wxTheClipboard->IsSupported(wxDF_TEXT) || wxTheClipboard->IsSupported(wxDF_UNICODETEXT) */)
        {
            wxTheClipboard->Close();
            return true;
        }
        wxTheClipboard->Close();
    }
    return false;
#else
    // Have to assume there's something to paste under wxGTK since we can't determine
    // it in idle time
    return true;
#endif
}

// Undo
void wxDesktopCtrl::DoUndo()
{
    if (GetData() && GetData()->GetCommandProcessor()->CanUndo())
    {
        GetData()->GetCommandProcessor()->Undo();
    }
}

bool wxDesktopCtrl::CanUndo()
{
    if (GetData() && GetData()->GetCommandProcessor()->CanUndo())
        return true;
    else
        return false;
}

// Redo
void wxDesktopCtrl::DoRedo()
{
    if (GetData() && GetData()->GetCommandProcessor()->CanRedo())
    {
        GetData()->GetCommandProcessor()->Redo();
    }
}

bool wxDesktopCtrl::CanRedo()
{
    if (GetData() && GetData()->GetCommandProcessor()->CanRedo())
        return true;
    else
        return false;
}

// Apply data settings to a new shape
bool wxDesktopCtrl::ApplySettings(const wxPinboardData& data, wxPinboardShape* shape)
{
    shape->SetFont(data.GetVisualProperties().GetShapeFont());
    shape->SetBackgroundColour(data.GetVisualProperties().GetShapeBackgroundColour());
    shape->SetSize(data.GetVisualProperties().GetShapeSize());

    return true;
}

void wxDesktopCtrl::ShowEditor(wxWindow* win)
{
    int pageIndex = GetEditorBook()->FindPage(win);
    if (pageIndex != wxNOT_FOUND)
    {
        ShowEditor(pageIndex);
    }
}

// Show the given editor book page
void wxDesktopCtrl::ShowEditor(int sel)
{
    FinishAllEditing();

    if (GetEditorBook())
    {
        int oldSel = GetEditorBook()->GetSelection();

        // Actually better to do the repositioning always in case something changed.
#if 0
        if (oldSel == sel && GetEditorBook()->IsShown())
        {
            if (sel != -1)
                GetEditorBook()->GetCurrentPage()->SetFocus();
            return;
        }
#endif
        OnShowEditor(oldSel, sel);

        UpdateRichTextControls(false);

        PositionEditor();
        GetEditorBook()->SetSelection(sel);

        PositionEditor();
        GetEditorBook()->Show();
        GetEditorBook()->GetCurrentPage()->SetFocus();
        
        GetEditorBook()->UpdateCloseButton();

        UpdateRichTextControls(true);

        SetDesktopScrollbars();
    
        Refresh();
    }
}

// Hide the editor notebook
void wxDesktopCtrl::HideEditorBook()
{
    if (GetEditorBook())
    {
        UpdateRichTextControls(false);
        GetEditorBook()->Hide();
        GetEditorBook()->UpdateCloseButton();

        SetFocus();

        Refresh();
    }
}

// Delete the editor notebook
void wxDesktopCtrl::DeleteEditorBook()
{
    HideEditorBook();

    if (m_editorBook)
    {
        delete m_editorBook;
        m_editorBook = NULL;
    }
}

// Create the editor notebook
void wxDesktopCtrl::CreateEditorBook()
{
    if (!m_editorBook)
    {
        m_editorBook = new wxDesktopBook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNO_BORDER);
        m_editorBook->Hide();
    }
}

void wxDesktopCtrl::OnPageChanged(wxNotebookEvent& event)
{
    if (event.GetEventObject() == GetEditorBook())
    {
    }
    else
        event.Skip();
}

// Idle time processing
void wxDesktopCtrl::OnIdle(wxIdleEvent& event)
{
    if (m_needEditorResize)
    {
        m_needEditorResize = false;

        PositionEditor();
        Refresh();
    }

    event.Skip();
}

// Return a suitable size for the book page
wxRect wxDesktopCtrl::GetBookPageRect(wxWindow* page, const wxRect& maxRect)
{
    wxRect rect(maxRect);
    if (page->IsKindOf(CLASSINFO(wxEditorContainerWindow)))
    {
        wxEditorContainerWindow* container = wxDynamicCast(page, wxEditorContainerWindow);
        if (container && container->GetUseBestSize())
        {
            wxSize bestSize = container->GetContentBestSizeForMaxSize(rect.GetSize());
#if 1
            // Allow for border
            wxSize borderSize(2,2);
#else
            wxSize borderSize = GetEditorBook()->GetSize() - GetEditorBook()->GetClientSize();
#endif

            // Allow for border
            bestSize.x += borderSize.x;
            bestSize.y += borderSize.y;

            if (bestSize.x < rect.width)
            {
                rect.x = rect.x + (rect.width - bestSize.x)/2;
                rect.width = bestSize.x;
            }
            else
                rect.width = bestSize.x;

            if (bestSize.y < rect.height)
            {
                rect.y = rect.y + (rect.height - bestSize.y)/2;
                rect.height = bestSize.y;
            }
            else
                rect.height = bestSize.y;
        }
    }
    return rect;
}

// Size and position the editor notebook
void wxDesktopCtrl::PositionEditor()
{
    if (GetEditorBook())
    {
        wxSize clientSize;
        GetVirtualSize(& clientSize.x, & clientSize.y);

        wxRect rect = wxRect(wxPoint(GetEdgeMargin(), GetEdgeMargin()), wxSize(clientSize.x - 2*GetEdgeMargin(), clientSize.y - 2*GetEdgeMargin()));
        // Allow for close button
        rect.width -= HiDPI::Scale(6, this);
        wxRect maxRect = rect;
        //wxRect maxRectIgnoringButton = rect;

        // No, we don't restrict the size here. We have no windows that need restriction - they size themselves.
#if 0
        bool restrictWidth = wxGetApp().GetSettings().m_restrictEditorWidth;
        int maxEditorWidth = wxGetApp().GetSettings().m_maxEditorWidth;

        if (restrictWidth)
        {
            if (rect.GetWidth() > maxEditorWidth)
            {
                rect.SetWidth(maxEditorWidth);
                rect.x = (clientSize.x - maxEditorWidth)/2;
            }
        }
#endif

        if (m_launchButton)
        {
            wxRect launchRect = m_launchButton->GetRect(GetData());
            if (rect.x < (launchRect.GetRight() + GetSeparationX()))
            {
                int oldX = rect.x;
                rect.x = launchRect.GetRight() + GetSeparationX();
                rect.width -= (rect.x - oldX);
            }
            if (maxRect.x < (launchRect.GetRight() + GetSeparationX()))
            {
                int oldX = maxRect.x;
                maxRect.x = launchRect.GetRight() + GetSeparationX();
                maxRect.width -= (maxRect.x - oldX);
            }
        }

        if (GetEditorBook()->GetCurrentPage())
            rect = GetBookPageRect(GetEditorBook()->GetCurrentPage(), rect);

        wxPoint pt = rect.GetPosition() - GetCurrentPixelScrollPosition();
        rect.SetPosition(pt);

        wxRect oldRect = GetEditorBook()->GetRect();

        //wxPrintf(wxT("Setting editor book size to %d, %d\n"), (int) rect.width, (int) rect.height);
        if (oldRect.GetSize() != rect.GetSize())
            GetEditorBook()->SetSize(rect);
        else
            GetEditorBook()->Move(rect.GetPosition());

        // This does seem necessary to force resize and eliminate border glitches
//#ifndef __WXMSW__
        if (oldRect.GetSize() == rect.GetSize())
            GetEditorBook()->DoSize();
//#endif

        PostPositionEditor(GetEditorBook()->GetCurrentPage());

        // TESTING: doesn't seem necessary, on Windows at least.
        // But leave for now.
        Refresh();
    }

    m_needEditorResize = false;
}

// Get the rich text control that's a child of the desktop, if any.
wxRichTextCtrlEx* wxDesktopCtrl::GetActiveRichTextCtrl()
{
    wxRichTextCtrlEx* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrlEx)), wxRichTextCtrlEx);
    return richTextCtrl;
}

// Get the rich text container window that's nearest to the active rich text control
wxRichTextEditorContainerWindow* wxDesktopCtrl::GetActiveRichTextContainer(wxRichTextCtrlEx* richTextCtrl)
{
    if (!richTextCtrl)
        richTextCtrl = GetActiveRichTextCtrl();
    if (richTextCtrl)
    {
        wxWindow* p = richTextCtrl->GetParent();
        while (p)
        {
            wxRichTextEditorContainerWindow* container = wxDynamicCast(p, wxRichTextEditorContainerWindow);
            if (container)
                return container;
            p = p->GetParent();
        }
    }
    return NULL;
}

/// Applies the style sheet and current scaling to the current rich text control, if any
bool wxDesktopCtrl::ApplyStyleSheetToCurrentRichTextCtrl(wxRichTextStyleSheet* styleSheet, int fontInc)
{
    wxDesktopRichTextEditorContainerWindow* activeContainer = wxDynamicCast(GetActiveRichTextContainer(), wxDesktopRichTextEditorContainerWindow);
    if (activeContainer)
        return activeContainer->ApplyStyleSheetToCurrentRichTextCtrl(styleSheet, fontInc);
    else
        return false;
}

/// Applies the style sheet and current scaling to the current rich text control, if any
bool wxDesktopCtrl::ApplyFontToCurrentRichTextCtrl(const wxPinboardVisualProperties& visualProperties)
{
    wxDesktopRichTextEditorContainerWindow* activeContainer = wxDynamicCast(GetActiveRichTextContainer(), wxDesktopRichTextEditorContainerWindow);
    if (activeContainer)
        return activeContainer->ApplyFontToCurrentRichTextCtrl(visualProperties);
    else
        return false;
}

// Update the rich text controls for a new editor starting, or old one finishing
void wxDesktopCtrl::UpdateRichTextControls(bool starting, bool showNow)
{
    wxRichTextDesktopWindow* desktopWindow = wxDynamicCast(GetParent(), wxRichTextDesktopWindow);
    wxASSERT(desktopWindow != NULL);

    wxRichTextEditorContainerWindow* activeContainer = GetActiveRichTextContainer();
    wxRichTextEditorContainerWindow* containerWithToolBar = wxDynamicCast(GetParent(), wxRichTextEditorContainerWindow);
    if (IsEditing() && activeContainer && containerWithToolBar && desktopWindow && desktopWindow->GetToolBarCustomisationManager())
    {
        wxToolBarCustomisationInfo* info = desktopWindow->GetToolBarCustomisationManager()->Find(wxT("Desktop Text Editor"));
        if (starting)
        {
            // activeContainer->SetToolBar(containerWithToolBar->GetToolBar());
            if (activeContainer->GetToolBar())
                activeContainer->GetToolBar()->Show(false);

            activeContainer->SetStyleComboCtrl(containerWithToolBar->GetStyleComboCtrl());
            activeContainer->SetPointSizeComboBox(containerWithToolBar->GetPointSizeComboBox());
            activeContainer->SetFaceNameComboBox(containerWithToolBar->GetFaceNameComboBox());
            // activeContainer->SetEditorEnabled(true);
            // Check this is correct
            activeContainer->UpdateStyleCombo(activeContainer->GetStyleSheetToEdit());

            if (showNow)
            {
                containerWithToolBar->GetToolBar()->Show(!info || (info->IsToolBarEnabled()));
                containerWithToolBar->PositionWindows();
            }
        }
        else
        {
            // activeContainer->SetToolBar(NULL);
            activeContainer->SetStyleComboCtrl(NULL);
            activeContainer->SetPointSizeComboBox(NULL);
            activeContainer->SetFaceNameComboBox(NULL);
            // activeContainer->SetEditorEnabled(false);
            activeContainer->UpdateStyleCombo(NULL);

            containerWithToolBar->GetToolBar()->Show(false);
            containerWithToolBar->PositionWindows();
        }
    }
}

void wxDesktopCtrl::OnAddTextNote(wxCommandEvent& event)
{
    FinishAllEditing();
    DeselectAll();
    
    wxRichTextPinboardShape* newShape = new wxRichTextDesktopShape();
    wxPinboardCommand* cmd = new wxPinboardCommand(_("New Note"), GetData());

    newShape->SetPosition(GetNewNotePosition());

    ApplySettings(* GetData(), newShape);

    cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, newShape, NULL));
    GetData()->GetCommandProcessor()->Submit(cmd);

    StartEditing(newShape);
}

void wxDesktopCtrl::OnAddImageNote(wxCommandEvent& event)
{
    FinishAllEditing();
    DeselectAll();

    wxString browserPath;
    wxRect rect = wxRect(wxDefaultPosition, wxDefaultSize);
    bool useStandardBrowser = false;
    wxImageCache* imageCache = NULL;
    int sashSize = 180;
    if (GetImageBrowserSettings())
    {
        browserPath = GetImageBrowserSettings()->GetImageDir();
        rect = GetImageBrowserSettings()->GetImageBrowserRect();
        useStandardBrowser = GetImageBrowserSettings()->GetUseImageBrowser();
        imageCache = GetImageBrowserSettings()->GetImageCache();
        sashSize = GetImageBrowserSettings()->GetImageBrowserSashSize();
    }

    if (useStandardBrowser)
    {
        wxString filter = _("Image Files|*.png;*.gif;*.jpeg;*.jpg;*.tif;*.tiff;*.bmp;*.xpm|All Files|*.*");
        wxFileDialog dialog(wxGetTopLevelParent(this), _("Browse for Image"), browserPath, wxEmptyString, filter, wxFD_OPEN);
        if (dialog.ShowModal() == wxID_OK)
        {
            wxString path = dialog.GetPath();
            wxImageDesktopShape* imageShape = new wxImageDesktopShape;
            
            if (!wxImagePinboardShape::InsertPicture(imageShape, path, GetData(), this))
                delete imageShape;
        }
    }
    else
    {
        wxCachedImageBrowserDialog dlg;
        dlg.SetSashSize(sashSize);
        dlg.Create(imageCache, wxGetTopLevelParent(this), wxID_ANY, _("Insert Picture"), rect.GetPosition(), rect.GetSize());
        dlg.SetSelection(browserPath);
        
        bool ok = (dlg.ShowModal() == wxID_OK);

        if (ok)
        {
            browserPath = dlg.GetSelection();

            wxArrayString selections = dlg.GetSelections();
            for (size_t i = 0; i < selections.GetCount(); i++)
            {
                wxString path = selections[i];
                
                wxImageDesktopShape* imageShape = new wxImageDesktopShape;
                
                if (!wxImagePinboardShape::InsertPicture(imageShape, path, GetData(), this))
                    delete imageShape;
            }
        }

        if (GetImageBrowserSettings())
        {
            dlg.StoreSettings(* GetImageBrowserSettings());
        }            
    }
}

void wxDesktopCtrl::OnAddShortcut(wxCommandEvent& event)
{
    FinishAllEditing();
    DeselectAll();

    wxFileDialog dialog(wxGetTopLevelParent(this), _("Select Target File"), wxEmptyString, wxEmptyString,
        _("All Files (*.*)|*.*"), wxFD_FILE_MUST_EXIST);
    if (dialog.ShowModal() == wxID_OK)
    {
        AddShortcut(dialog.GetPath());
    }
}

void wxDesktopCtrl::AddShortcut(const wxString& fullPath)
{
    FinishAllEditing();
    DeselectAll();

    wxString filename = wxFileNameFromPath(fullPath);
    
    wxTool tool;
    tool.m_location = fullPath;
    tool.m_untranslatedLocation = fullPath;
    tool.m_title = filename;
    
    wxIconPinboardShape* shape = GetToolsDB()->CreateShapeForTool(tool, this);
    shape->SetPosition(GetMenuPosition());
    
    wxPinboardCommand* cmd = new wxPinboardCommand(_("New Shortcut"), GetData());
    cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, shape, NULL));
    GetData()->GetCommandProcessor()->Submit(cmd);
    
    shape->InitialLayout(this);
    shape->Refresh(GetData());
}

void wxDesktopCtrl::OnAddTool(wxCommandEvent& event)
{
    FinishAllEditing();
    DeselectAll();

    wxTool tool;

    if (GetToolsDB()->EditToolProperties(& tool, wxGetTopLevelParent(this)))
    {
        wxIconPinboardShape* shape = GetToolsDB()->CreateShapeForTool(tool, this);
        shape->SetPosition(GetMenuPosition());
        shape->SetAlignment(wxPINBOARD_ALIGN_NONE);

        wxPinboardCommand* cmd = new wxPinboardCommand(_("New Tool"), GetData());
        cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, shape, NULL));
        GetData()->GetCommandProcessor()->Submit(cmd);
        
        shape->InitialLayout(this);
        shape->Refresh(GetData());
    }
}

void wxDesktopCtrl::OnAddSlideshow(wxCommandEvent& event)
{
    FinishAllEditing();
    DeselectAll();

    wxImageDesktopShape* newShape = new wxImageDesktopShape;
    newShape->SetPosition(GetMenuPosition());
    newShape->SetAlignment(wxPINBOARD_ALIGN_NONE);
    newShape->SetBrowseMode(wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER|wxPINBOARD_IMAGE_SHAPE_BROWSE_RANDOM);

    wxPinboardImageShapePropertiesDialog dialog(newShape, wxGetTopLevelParent(this));
    if (dialog.ShowModal() == wxID_OK)
    {
        if (!dialog.GetReplacementImageFilename().IsEmpty() && wxFileExists(dialog.GetReplacementImageFilename()))
        {
            if (newShape->GetImageBlock().MakeImageBlock(dialog.GetReplacementImageFilename(), wxImageBlock::DetermineImageType(dialog.GetReplacementImageFilename()), false))
            {
                newShape->InvalidateBitmapCache();
                newShape->RecreateBitmapCache();
                newShape->SetSizeFromBitmap();
            }
        }
        
        wxPinboardCommand* cmd = new wxPinboardCommand(_("New Slideshow Note"), GetData());
        cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, newShape, NULL));
        GetData()->GetCommandProcessor()->Submit(cmd);

        newShape->InitialLayout(this);
        newShape->Refresh(GetData());
    }
}

/*!
 * A button shape
 */

IMPLEMENT_DYNAMIC_CLASS(wxButtonPinboardShape, wxImagePinboardShape)

BEGIN_EVENT_TABLE(wxButtonPinboardShape, wxImagePinboardShape)
END_EVENT_TABLE()

wxButtonPinboardShape::wxButtonPinboardShape()
{
    Init();
}

wxButtonPinboardShape::~wxButtonPinboardShape()
{
}

void wxButtonPinboardShape::Copy(const wxButtonPinboardShape& shape)
{
    wxImagePinboardShape::Copy(shape);
}

void wxButtonPinboardShape::Init()
{
    m_contextMenu = NULL;
    // TODO: make 32x32
    //m_maxIconSize = wxSize(64, 64);
    m_maxIconSize = wxSize(32, 32);
}

// Draw the object.
void wxButtonPinboardShape::Draw(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    if (!m_bitmap.Ok())
        RecreateBitmapCache();

    wxRect contentRect = GetContentRect(data, pt);

    if (m_bitmap.Ok())
    {
#if wxCHECK_VERSION(3,1,0)
        int x = (wxMax(0, ((contentRect.GetWidth() - m_bitmap.GetScaledWidth())/2))) + contentRect.x;
        int y = (wxMax(0, ((contentRect.GetHeight() - m_bitmap.GetScaledHeight())/2))) + contentRect.y;
#else
        int x = (wxMax(0, ((contentRect.GetWidth() - m_bitmap.GetWidth())/2))) + contentRect.x;
        int y = (wxMax(0, ((contentRect.GetHeight() - m_bitmap.GetHeight())/2))) + contentRect.y;
#endif

        dc.DrawBitmap(m_bitmap, x, y, true);
    }
}

// Start editing in place
bool wxButtonPinboardShape::StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    return false;
}

// Finish editing in place
bool wxButtonPinboardShape::FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    return false;
}

// Called when the object is resized.
void wxButtonPinboardShape::OnSize(const wxSize& sz, bool duringSize)
{
    wxImagePinboardShape::OnSize(sz, duringSize);
}

// Recreate bitmap cache
bool wxButtonPinboardShape::RecreateBitmapCache(bool highQuality)
{
    if (m_bitmap.Ok())
        return true;

    // Use width to scale bitmap
    wxImage image;
    if (m_imageBlock.Load(image))
    {
        m_hasAlpha = image.HasAlpha();
        m_imageSize.x = image.GetWidth();
        m_imageSize.y = image.GetHeight();

        double bitmapScale = 1.0;
        if (HiDPI::GetBitmapScale(NULL) > 1.0)
            bitmapScale = 2.0;

#if wxCHECK_VERSION(3,1,0)
        if ((bitmapScale * GetMaxIconSize().x) == m_imageSize.x)
            m_bitmap = wxBitmap(image, -1, bitmapScale);
        else
#endif
        if (m_imageSize.x > GetMaxIconSize().x || m_imageSize.y > GetMaxIconSize().y)
        {
            double scaleFactor;
            if (m_imageSize.x > m_imageSize.y)
                scaleFactor = bitmapScale * (((double) (GetMaxIconSize().x-2)) / ((double) image.GetWidth()));
            else
                scaleFactor = bitmapScale * (((double) (GetMaxIconSize().y-2)) / ((double) image.GetHeight()));

            int x = (int) (image.GetWidth() * scaleFactor);
            int y = (int) (image.GetHeight() * scaleFactor);
            image.Rescale(x, y, highQuality ? wxIMAGE_QUALITY_HIGH : wxIMAGE_QUALITY_NORMAL);

#if wxCHECK_VERSION(3,1,0)
            m_bitmap = wxBitmap(image, -1, bitmapScale);
#else
            m_bitmap = wxBitmap(image);
#endif
        }
        else
            m_bitmap = wxBitmap(image);

        return true;
    }
    else
        return false;
}

// Perform initial layout tasks when first displayed
void wxButtonPinboardShape::InitialLayout(wxPinboardCtrl* ctrl)
{
    SetSize(m_maxIconSize + wxSize(2, 2));
}

// Write data
bool wxButtonPinboardShape::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxImagePinboardShape::Write(stream, dataStream);

    wxWriteAttributeValue(wxVariant(m_maxIconSize.x, wxT("icon-shape-max-icon-width")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(m_maxIconSize.y, wxT("icon-shape-max-icon-height")), stream, dataStream);

    wxWriteAttributeValue(wxVariant(m_contentSize.x, wxT("icon-shape-content-width")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(m_contentSize.y, wxT("icon-shape-content-height")), stream, dataStream);
    
    return true;
}

// Read data at attribute at a time
bool wxButtonPinboardShape::RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    wxString name(attr.GetName());

    if (name == wxT("icon-shape-max-icon-width"))
        m_maxIconSize.x = attr.GetLong();
    else if (name == wxT("icon-shape-max-icon-height"))
        m_maxIconSize.y = attr.GetLong();

    else if (name == wxT("icon-shape-content-width"))
        m_contentSize.x = attr.GetLong();
    else if (name == wxT("icon-shape-content-height"))
        m_contentSize.y = attr.GetLong();
    else
        return wxImagePinboardShape::RecognizeAttribute(attr, stream, dataStream, fileIsUnicode);

    return true;
}

// Shows context menu and returns true, or returns false if doesn't show a context menu
bool wxButtonPinboardShape::ShowContextMenu(wxContextMenuEvent& event, const wxPoint& pos, wxPinboardCtrl* ctrl)
{
    if (GetContextMenu())
    {
        ctrl->PopupMenu(m_contextMenu);
    }
 
    return true;
}

bool wxButtonPinboardShape::EditProperties(wxPinboardCtrl* WXUNUSED(ctrl), wxWindow* WXUNUSED(parent))
{
    return false;
}

bool wxButtonPinboardShape::FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    if (wxImagePinboardShape::FinishEditingCaption(ctrl, data, cancelEdit))
    {
        return true;
    }
    else
        return false;
}

// Get the tooltip
wxString wxButtonPinboardShape::GetToolTip() const
{
    if (m_toolTip.IsEmpty())
        return wxEmptyString;

    wxHelpTopic helpTopic(wxEmptyString, wxHELP_TOPIC_FLAGS_NONE);
    helpTopic.Body(m_toolTip);
    // helpTopic.TextSize(0); // 0 is normal size. Default is -1.
    return helpTopic.GetHtml();
}

/*!
 * An icon shape
 */

IMPLEMENT_DYNAMIC_CLASS(wxIconPinboardShape, wxImagePinboardShape)

BEGIN_EVENT_TABLE(wxIconPinboardShape, wxImagePinboardShape)
END_EVENT_TABLE()

wxIconPinboardShape::wxIconPinboardShape()
{
    Init();
}

wxIconPinboardShape::~wxIconPinboardShape()
{
}

void wxIconPinboardShape::Copy(const wxIconPinboardShape& shape)
{
    wxImagePinboardShape::Copy(shape);

    m_tool = shape.m_tool;
}

void wxIconPinboardShape::Init()
{
    m_maxIconSize = wxSize(32, 32);
}

// Draw the object.
void wxIconPinboardShape::Draw(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    if (!m_bitmap.Ok())
        RecreateBitmapCache();

    //if (!IsCaptionShown() && (flags & (wxPINBOARD_DRAW_FOCUSED|wxPINBOARD_DRAW_SELECTED)))
    // DrawBackground(dc, data, flags, pt);

    wxRect contentRect = GetContentRect(data, pt);

    //dc.SetPen(*wxBLACK_PEN);
    //dc.SetBrush(*wxWHITE_BRUSH);
    //dc.DrawRoundedRectangle(contentRect, 5);

    DrawCaption(dc, data, flags, pt);

#if 0
    wxRect captionRect = GetCaptionRect(data, pt);
    // wxColour greyColour(128, 128, 128);
    wxColour greyColour(100, 100, 100);
    wxPen greyPen(greyColour);
    dc.SetPen(greyPen);
    dc.SetBrush(* wxTRANSPARENT_BRUSH);
    dc.DrawRectangle(captionRect);
#endif

    if (m_bitmap.Ok())
    {
#if wxCHECK_VERSION(3,1,0)
        int x = (wxMax(0, ((contentRect.GetWidth() - m_bitmap.GetScaledWidth())/2))) + contentRect.x;
        int y = (wxMax(0, ((contentRect.GetHeight() - m_bitmap.GetScaledHeight())/2))) + contentRect.y;
#else
        int x = (wxMax(0, ((contentRect.GetWidth() - m_bitmap.GetWidth())/2))) + contentRect.x;
        int y = (wxMax(0, ((contentRect.GetHeight() - m_bitmap.GetHeight())/2))) + contentRect.y;
#endif

        dc.DrawBitmap(m_bitmap, x, y, true);
    }
}

// Start editing in place
bool wxIconPinboardShape::StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    return false;
}

// Finish editing in place
bool wxIconPinboardShape::FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    return false;
}

// Called when the object is resized.
void wxIconPinboardShape::OnSize(const wxSize& sz, bool duringSize)
{
    wxImagePinboardShape::OnSize(sz, duringSize);
}

// Recreate bitmap cache
bool wxIconPinboardShape::RecreateBitmapCache(bool highQuality)
{
    if (m_bitmap.Ok())
        return true;

    // Use width to scale bitmap
    wxImage image;
    if (m_imageBlock.Load(image))
    {
        m_hasAlpha = image.HasAlpha();
        m_imageSize.x = image.GetWidth();
        m_imageSize.y = image.GetHeight();

        double bitmapScale = 1.0;
        if (HiDPI::GetBitmapScale(NULL) > 1.0)
            bitmapScale = 2.0;

#if wxCHECK_VERSION(3,1,0)
        if ((bitmapScale * GetMaxIconSize().x) == m_imageSize.x)
            m_bitmap = wxBitmap(image, -1, bitmapScale);
        else
#endif
        if (m_imageSize.x > GetMaxIconSize().x || m_imageSize.y > GetMaxIconSize().y)
        {
            double scaleFactor;
            if (m_imageSize.x > m_imageSize.y)
                scaleFactor = bitmapScale * (((double) GetMaxIconSize().x) / ((double) image.GetWidth()));
            else
                scaleFactor = bitmapScale * (((double) GetMaxIconSize().y) / ((double) image.GetHeight()));

            int x = (int) (image.GetWidth() * scaleFactor);
            int y = (int) (image.GetHeight() * scaleFactor);
            image.Rescale(x, y, highQuality ? wxIMAGE_QUALITY_HIGH : wxIMAGE_QUALITY_NORMAL);

#if wxCHECK_VERSION(3,1,0)
            m_bitmap = wxBitmap(image, -1, bitmapScale);
#else
            m_bitmap = wxBitmap(image);
#endif
        }
        else
            m_bitmap = wxBitmap(image);

        return true;
    }
    else
        return false;
}

// Perform initial layout tasks when first displayed
void wxIconPinboardShape::InitialLayout(wxPinboardCtrl* ctrl)
{
    SetCaption(GetToolInfo().m_title, ctrl);    
    SetSize(wxSize(GetContentSize().x, GetContentSize().y + GetCaptionHeight() + 3));
}

// Tool activated
bool wxIconPinboardShape::OnActivateTool(wxPinboardCtrl* ctrl)
{
    ctrl->HideTip();
    wxDesktopCtrl* desktop = wxDynamicCast(ctrl, wxDesktopCtrl);
    if (!desktop)
        return false;
    wxToolLaunchType launchResult = GetToolInfo().Launch(wxGetTopLevelParent(ctrl), * (desktop->GetToolsDB()));
    if (launchResult == wxTOOL_LAUNCH_EXTERNAL)
    {
        wxHelpTopic topic;
        topic.Body(_("Please wait while the external application launches."));
        wxString toolTip = topic.GetHtml();

        wxPoint pt = GetPosition();
        
        wxRect vrect;
        ctrl->GetVirtualRect(vrect);
        pt.x -= vrect.x;
        pt.y += vrect.y;
        
        pt = ctrl->ClientToScreen(pt);
        
        wxRect rect(pt, GetSize());
        
        ctrl->ShowTip(toolTip, rect);
    }
    else if (launchResult == wxTOOL_LAUNCH_FAILED)
    {
        wxMessageBox(_("\
Sorry, this command failed. Edit the properties of this tool\n\
using Properties on the context menu, clear the existing\n\
command, and browse for the application or document.\n\n\
If this shortcut is for an application such as OpenOffice.org,\n\
you may need to download and install the application first."), _("Tool Problem"), wxOK|wxICON_INFORMATION);
        return false;
    }

    return true;
}

// Write data
bool wxIconPinboardShape::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxImagePinboardShape::Write(stream, dataStream);

    wxTool* tool = & m_tool;

    wxWriteAttributeValue(wxVariant(tool->m_title, wxT("tool-title")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(tool->m_description, wxT("tool-description")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(tool->m_location, wxT("tool-location")), stream, dataStream);
    if (!tool->m_toolId.IsEmpty())
        wxWriteAttributeValue(wxVariant(tool->m_toolId, wxT("tool-id")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(tool->m_untranslatedLocation, wxT("tool-untranslated-location")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(tool->m_smallIconLocation, wxT("tool-small-icon-location")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(tool->m_largeIconLocation, wxT("tool-large-icon-location")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(tool->m_showInCafe, wxT("tool-show-in-cafe")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(tool->m_showInToolBar, wxT("tool-show-in-toolbar")), stream, dataStream);

    wxWriteAttributeValue(wxVariant(m_maxIconSize.x, wxT("icon-shape-max-icon-width")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(m_maxIconSize.y, wxT("icon-shape-max-icon-height")), stream, dataStream);

    wxWriteAttributeValue(wxVariant(m_contentSize.x, wxT("icon-shape-content-width")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(m_contentSize.y, wxT("icon-shape-content-height")), stream, dataStream);
    
    return true;
}

// Read data at attribute at a time
bool wxIconPinboardShape::RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    wxString name(attr.GetName());

    wxTool* tool = & m_tool;

    if (name == wxT("icon-shape-max-icon-width"))
        m_maxIconSize.x = attr.GetLong();
    else if (name == wxT("icon-shape-max-icon-height"))
        m_maxIconSize.y = attr.GetLong();

    else if (name == wxT("icon-shape-content-width"))
        m_contentSize.x = attr.GetLong();
    else if (name == wxT("icon-shape-content-height"))
        m_contentSize.y = attr.GetLong();

    else if (name == wxT("tool-title"))
        tool->m_title = attr.GetString();
    else if (name == wxT("tool-description"))
        tool->m_description = attr.GetString();
    else if (name == wxT("tool-location"))
    {
        tool->m_location = attr.GetString();
        if (tool->m_untranslatedLocation.IsEmpty())
            tool->m_untranslatedLocation = tool->m_location;
    }
    else if (name == wxT("tool-untranslated-location"))
        tool->m_untranslatedLocation = attr.GetString();
    else if (name == wxT("tool-id"))
        tool->m_toolId = attr.GetString();
    else if (name == wxT("tool-small-icon-location"))
        tool->m_smallIconLocation = attr.GetString();
    else if (name == wxT("tool-large-icon-location"))
        tool->m_largeIconLocation = attr.GetString();
    else if (name == wxT("tool-show-in-cafe"))
        tool->m_showInCafe = attr.GetBool();
    else if (name == wxT("tool-show-in-toolbar"))
        tool->m_showInToolBar = attr.GetBool();
    else
        return wxImagePinboardShape::RecognizeAttribute(attr, stream, dataStream, fileIsUnicode);
    
    return true;
}

void wxIconPinboardShape::PostRead()
{
    wxImagePinboardShape::PostRead();

    m_tool.AllocateId();
}

// Create context menu
wxMenu* wxIconPinboardShape::CreateContextMenu(wxPinboardCtrl* ctrl)
{
    wxDesktopCtrl* desktop = wxDynamicCast(ctrl, wxDesktopCtrl);
    if (desktop)
        return desktop->CreateContextMenu(this);
    else
        return NULL;
}

bool wxIconPinboardShape::EditProperties(wxPinboardCtrl* ctrl, wxWindow* parent)
{
    wxTool newTool(m_tool);
    if (!parent)
        parent = wxGetTopLevelParent(ctrl);

    wxDesktopCtrl* desktop = wxDynamicCast(ctrl, wxDesktopCtrl);
    if (!desktop)
        return false;

    if (desktop->GetToolsDB()->EditToolProperties(& newTool, wxGetTopLevelParent(ctrl)) && !(newTool == m_tool))
    {
        wxIconPinboardShape* newShape = wxDynamicCast(Clone(), wxIconPinboardShape);
        newShape->GetToolInfo() = newTool;
        newShape->Show(newShape->GetToolInfo().m_showInCafe);
        newShape->SetCaption(newShape->GetToolInfo().m_title);
    
        wxPinboardCommand* cmd = new wxPinboardCommand(_("Change Properties"), ctrl->GetData());
        cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_CHANGE_PROPERTIES, newShape, this));
        ctrl->GetData()->GetCommandProcessor()->Submit(cmd);

        return true;
    }
    else
        return false;
}

/// Called after properties have been been changed
void wxIconPinboardShape::OnPropertiesChanged(wxPinboardCtrl* ctrl)
{
    wxPinboardShape::OnPropertiesChanged(ctrl);

    wxDesktopCtrl* desktop = wxDynamicCast(ctrl, wxDesktopCtrl);
    if (!desktop)
        return;

    LoadToolImage(* (desktop->GetToolsDB()));

    ctrl->RefreshCtrl();
}

bool wxIconPinboardShape::FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    if (wxImagePinboardShape::FinishEditingCaption(ctrl, data, cancelEdit))
    {
        m_tool.m_title = GetCaption();
        return true;
    }
    else
        return false;
}

// Load an appropriate tool image
bool wxIconPinboardShape::LoadToolImage(wxToolsDB& tools)
{
    InvalidateBitmapCache();

    wxImage image;
    wxString imageLocation = m_tool.m_largeIconLocation;
    if (!imageLocation.IsEmpty())
    {
        tools.LoadToolImage(imageLocation, image);
    }
    else
    {
        wxToolsDB::LoadDocumentImage(m_tool.m_location, image, tools.GetIconImageSize());
    }
    
    if (!image.IsOk())
        image = tools.GetDefaultIcon();
    
    SetImage(image);

    return true;
}

// Get the tooltip
wxString wxIconPinboardShape::GetToolTip() const
{
    wxHelpTopic helpTopic(m_tool.m_title, wxHELP_TOPIC_FLAGS_NONE);

    wxString body = m_tool.m_description;

    helpTopic.Body(body);

    //helpTopic.TextSize(0); // 0 is normal size. Default is -1.
    return helpTopic.GetHtml();
}

/*!
 * A shape for showing images and slideshows
 */

IMPLEMENT_DYNAMIC_CLASS(wxImageDesktopShape, wxImagePinboardShape)

wxMenu* wxImageDesktopShape::CreateContextMenu(wxPinboardCtrl* ctrl)
{
    wxDesktopCtrl* desktop = wxDynamicCast(ctrl, wxDesktopCtrl);
    if (desktop)
        return desktop->CreateContextMenu(this);
    else
        return NULL;
}

/*!
 * A button shape
 */

IMPLEMENT_DYNAMIC_CLASS(wxStartButtonPinboardShape, wxButtonPinboardShape)

BEGIN_EVENT_TABLE(wxStartButtonPinboardShape, wxImagePinboardShape)
END_EVENT_TABLE()

wxStartButtonPinboardShape::wxStartButtonPinboardShape()
{
    Init();
}

wxStartButtonPinboardShape::~wxStartButtonPinboardShape()
{
}

// Left click - show the menu
bool wxStartButtonPinboardShape::OnLeftClickTool(wxPinboardCtrl* ctrl)
{
    ShowMenu(ctrl);
    return true;
}

// Show the menu
bool wxStartButtonPinboardShape::ShowMenu(wxPinboardCtrl* ctrl)
{
    if (m_contextMenu)
        delete m_contextMenu;

    wxDesktopCtrl* desktop = wxDynamicCast(ctrl, wxDesktopCtrl);
    if (!desktop)
        return false;

    m_contextMenu = desktop->CreateContextMenu(this);
    if (m_contextMenu)
    {
        // wxPoint pt = GetPhysicalPosition(ctrl);

        ctrl->PopupMenu(m_contextMenu);
    }

    return true;
}

// Tool activated (double-click or return)
bool wxStartButtonPinboardShape::OnActivateTool(wxPinboardCtrl* ctrl)
{
    ShowMenu(ctrl);
    return true;
}


// Shows context menu and returns true, or returns false if doesn't show a context menu
bool wxStartButtonPinboardShape::ShowContextMenu(wxContextMenuEvent& event, const wxPoint& pos, wxPinboardCtrl* ctrl)
{
#if 0
    if (GetContextMenu())
        ctrl->PopupMenu(m_contextMenu);
#endif
    return true;
}

/*!
 * A rich text shape
 */

IMPLEMENT_DYNAMIC_CLASS(wxRichTextDesktopShape, wxRichTextPinboardShape)

// Start editing in place
bool wxRichTextDesktopShape::StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    wxRichTextEditorContainerWindow* parent = wxDynamicCast(ctrl->GetParent(), wxRichTextEditorContainerWindow);
    if (parent && parent->GetToolBar())
    {
        wxDesktopCtrl* desktopCtrl = wxDynamicCast(ctrl, wxDesktopCtrl);
        if (desktopCtrl)
            desktopCtrl->HideEditorBook();

        parent->SetFontSizeIncrement(data->GetCurrentFontScale());

        //wxPoint pt = parent->GetToolBar()->GetPosition();

        parent->GetToolBar()->Show(true);
        parent->SetEditorEnabled(true);
        parent->PositionWindows();
    }
    return wxRichTextPinboardShape::StartEditing(ctrl, data);
}

// Finish editing in place
bool wxRichTextDesktopShape::FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    wxRichTextEditorContainerWindow* parent = wxDynamicCast(ctrl->GetParent(), wxRichTextEditorContainerWindow);
    if (parent && parent->GetToolBar())
    {
        parent->GetToolBar()->Show(false);
        parent->SetEditorEnabled(false);
        parent->PositionWindows();
    }
    return wxRichTextPinboardShape::FinishEditing(ctrl, data, cancelEdit);
}

// Must derive from this to create a suitable container window
wxRichTextEditorContainerWindow* wxRichTextDesktopShape::CreateContainerWindow(wxWindow* parent, wxRichTextEditorContainerWindow* originalWindow) const
{
    wxRichTextDesktopWindow* desktopWindow = wxDynamicCast(parent->GetParent(), wxRichTextDesktopWindow);
    if (desktopWindow)
    {
        if (!originalWindow)
            originalWindow = new wxDesktopRichTextEditorContainerWindow(desktopWindow, desktopWindow->GetImageCache(), parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNO_BORDER);
    }
    else
    {
        wxASSERT(false);
    }

    // must update these in case toolbar was recreated in the meantime
    originalWindow->SetToolBar(desktopWindow->GetToolBar());
    originalWindow->SetStyleComboCtrl(desktopWindow->GetStyleComboCtrl());
    originalWindow->SetPointSizeComboBox(desktopWindow->GetPointSizeComboBox());
    originalWindow->SetFaceNameComboBox(desktopWindow->GetFaceNameComboBox());
    originalWindow->SetFullSize(true);

    return originalWindow;
}

IMPLEMENT_ABSTRACT_CLASS(wxDesktopBook, wxExternalControllerBook)

BEGIN_EVENT_TABLE(wxDesktopBook, wxExternalControllerBook)
    EVT_SIZE(wxDesktopBook::OnSize)
    EVT_MOVE(wxDesktopBook::OnMove)
END_EVENT_TABLE()

/*
 * A container for buttons (initially just the close button)
 */

class wxDesktopBookButtonContainer: public wxWindow
{
public:
    wxDesktopBookButtonContainer(wxDesktopBook* desktop, wxWindow* parent): wxWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE|wxTRANSPARENT_WINDOW)
    {
        m_book = desktop;
        SetBackgroundStyle(wxBG_STYLE_CUSTOM);
    }

    ~wxDesktopBookButtonContainer()
    {
        m_book->SetContainer(NULL);
    }

    wxDesktopBook* m_book;

    void OnEraseBackground(wxEraseEvent& event) {}

    DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(wxDesktopBookButtonContainer, wxWindow)
    EVT_ERASE_BACKGROUND(wxDesktopBookButtonContainer::OnEraseBackground)
END_EVENT_TABLE()

// ----------------------------------------------------------------------------
// constructors and destructors
// ----------------------------------------------------------------------------

void wxDesktopBook::Init()
{
    m_useCloseButton = false;

    m_closeButtonContainer = NULL;
    m_closeButton = NULL;
}

bool wxDesktopBook::Create(wxWindow *parent,
                       wxWindowID id,
                       const wxPoint& pos,
                       const wxSize& size,
                       long style,
                       const wxString& name)
{
    if (!wxExternalControllerBook::Create
                     (
                        parent,
                        id,
                        pos,
                        size,
                        style,
                        name
                     ))
        return false;

    return true;
}

wxDesktopBook::~wxDesktopBook()
{
    if (m_closeButtonContainer)
    {
        delete m_closeButtonContainer;
    }
}

#if 1 // wxCHECK_VERSION(3,0,0)
#define ART_CLOSEBUTTON(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 14, 18, 20, 24, 28).GetBitmap(wxSize(14,14), this)
#else
#define ART_CLOSEBUTTON(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 14).GetBitmap(wxSize(14,14), this)
#endif

// create close button
void wxDesktopBook::CreateCloseButton()
{
    if (!m_closeButtonContainer)
    {
        m_closeButtonContainer = new wxDesktopBookButtonContainer(this, GetParent());
        if (!IsShown())
            m_closeButtonContainer->Show(false);

        wxBitmap bitmap(ART_CLOSEBUTTON(wxDESKTOP_ART_CLOSE_BUTTON));

        // Fallback
        if (!bitmap.IsOk())
            bitmap = wxBitmap(closetool14x14_xpm);

        m_closeButton = new wxBitmapButtonMinimal(m_closeButtonContainer, wxID_ANY, bitmap, wxPoint(0, 0), wxBitmapGetScaledSize(bitmap));

#if 0
        wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
        m_closeButtonContainer->SetSizer(sizer);
        sizer->Add(m_closeButton, 1, wxEXPAND);
#endif
        m_closeButtonContainer->SetSize(m_closeButton->GetSize());
        UpdateCloseButton();

        m_closeButton->Connect(m_closeButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(wxDesktopBook::OnButton), NULL, this);
    }
}

void wxDesktopBook::SetUseCloseButton(bool show)
{
    m_useCloseButton = show;

    if (show)
    {
        if (!m_closeButtonContainer)
        {
            CreateCloseButton();
            if (IsShown())
                m_closeButtonContainer->Show(true);
        }
        else if (IsShown())
            m_closeButtonContainer->Show(true);
    }
    else
    {
        if (m_closeButtonContainer)
            m_closeButtonContainer->Show(false);
    }
}

// set the size and position of the close window container
void wxDesktopBook::UpdateCloseButton()
{
    if (m_useCloseButton)
    {
        if (IsShown())
        {
            wxPoint pt;
            pt.x = GetRect().GetRight()+1;
            pt.y = GetRect().GetTop();
            
            m_closeButtonContainer->Move(pt);

            if (!m_closeButtonContainer->IsShown())
                m_closeButtonContainer->Show(true);
        }
        else
        {
            if (m_closeButtonContainer->IsShown())
                m_closeButtonContainer->Show(false);
        }
    }
}

// Size event
void wxDesktopBook::OnSize(wxSizeEvent& event)
{
    DoSize();

    if (m_useCloseButton)
        UpdateCloseButton();
}

// Move event
void wxDesktopBook::OnMove(wxMoveEvent& event)
{
    if (m_useCloseButton)
        UpdateCloseButton();
}

// Button event
void wxDesktopBook::OnButton(wxCommandEvent& event)
{
    if (m_closeButton && event.GetId() == m_closeButton->GetId())
    {
        wxDesktopCtrl* desktopCtrl = wxDynamicCast(GetParent(), wxDesktopCtrl);
        if (desktopCtrl)
            desktopCtrl->HideEditorBook();
    }
    else
        event.Skip();
}

/// Create the launch button
void wxDesktopCtrl::CreateLaunchButton()
{
    // Should be NULL, else we're leaking an object.
    // If we do delete it prematurely, e.g. be resetting the desktop, must NULL the object.
    wxASSERT(m_launchButton == NULL);

    m_launchButton = new wxStartButtonPinboardShape;

    wxImage image = GetArtImage(wxDESKTOP_ART_LAUNCH_BUTTON);

    if (!image.Ok())
        image = wxImage(startbutton_xpm);

    m_launchButton->SetImage(image);
    // No, might double-size for Mac/GTK+3, so assume is original size specified in start button class,
    // i.e. 32x32.
    //m_launchButton->SetMaxIconSize(wxSize(image.GetWidth(), image.GetHeight()));
    m_launchButton->SetMaxIconSize(GetToolsDB()->GetIconImageSize());
    m_launchButton->SetStyle(0);
    m_launchButton->SetAlignment(wxPINBOARD_ALIGN_NONE);
    m_launchButton->InitialLayout(this);
    m_launchButton->SetSaveable(false);
    m_launchButton->SetToolTip(_("Click here for help and tools."));
    
    m_launchButton->SetPosition(wxPoint(5, 5));
    
    GetData()->GetShapes().AddShape(m_launchButton, GetData());
}

/*
 * wxRichTextDesktopWindow implementation
 */

IMPLEMENT_CLASS(wxRichTextDesktopWindow, wxRichTextEditorContainerWindow)

BEGIN_EVENT_TABLE(wxRichTextDesktopWindow, wxRichTextEditorContainerWindow)
    EVT_MENU(wxID_COPY,                         wxRichTextDesktopWindow::OnCopy)
    EVT_MENU(wxID_CUT,                          wxRichTextDesktopWindow::OnCut)
    EVT_MENU(wxID_PASTE,                        wxRichTextDesktopWindow::OnPaste)
    EVT_MENU(wxID_UNDO,                         wxRichTextDesktopWindow::OnUndo)
    EVT_MENU(wxID_REDO,                         wxRichTextDesktopWindow::OnRedo)

    EVT_UPDATE_UI(wxID_COPY,                    wxRichTextDesktopWindow::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_CUT,                     wxRichTextDesktopWindow::OnUpdateCut)
    EVT_UPDATE_UI(wxID_PASTE,                   wxRichTextDesktopWindow::OnUpdatePaste)
    EVT_UPDATE_UI(wxID_UNDO,                    wxRichTextDesktopWindow::OnUpdateUndo)
    EVT_UPDATE_UI(wxID_REDO,                    wxRichTextDesktopWindow::OnUpdateRedo)

    EVT_UPDATE_UI(wxID_COPY,                    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_CUT,                     wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_PASTE,                   wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_UNDO,                    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_REDO,                    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_BOLD,                wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_ITALIC,              wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_UNDERLINE,           wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_RESET_CHARACTER_STYLE, wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_CLEAR_DIRECT_FORMATTING, wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_LEFT_ALIGN,          wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_RIGHT_ALIGN,         wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_CENTRE_ALIGN,        wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_INDENT_LESS,         wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_INDENT_MORE,         wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_PROMOTE,             wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_DEMOTE,              wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_RENUMBER,            wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_LINESPACING_SINGLE,  wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_LINESPACING_HALF,    wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_LINESPACING_DOUBLE,  wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_TEXT_COLOUR,         wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_TEXT_PROPERTIES,     wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_PARAGRAPH_PROPERTIES,wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_BULLETED_LIST,       wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_NUMBERED_LIST,       wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_CLEAR_LIST,          wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_INSERT_SYMBOL,       wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_INSERT_FAVOURITE_SYMBOL,  wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_INSERT_URL,          wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_INSERT_PICTURE,      wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_BULLETS_AND_NUMBERING,wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_CHOOSE_STYLE,        wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_EDIT_STYLES,         wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_FONTNAMEBOX(wxID_RICHTEXT_TEXT_FONT,       wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_COMBOBOX(wxID_RICHTEXT_TEXT_SIZE,       wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_BOLD,           wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_ITALIC,         wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_UNDERLINE,      wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_RESET_CHARACTER_STYLE, wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_CLEAR_DIRECT_FORMATTING, wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_LEFT_ALIGN,     wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_RIGHT_ALIGN,    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_CENTRE_ALIGN,   wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_INDENT_LESS,    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_INDENT_MORE,    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_PROMOTE,        wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_DEMOTE,         wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_RENUMBER,       wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_LINESPACING_SINGLE,  wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_LINESPACING_HALF,    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_LINESPACING_DOUBLE,  wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_COLOUR,    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_PROPERTIES,wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_PARAGRAPH_PROPERTIES,wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_BULLETED_LIST,  wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_NUMBERED_LIST,  wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_CLEAR_LIST,     wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_SYMBOL,  wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_FAVOURITE_SYMBOL,  wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_URL,     wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_PICTURE, wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_BULLETS_AND_NUMBERING,wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_FONT,      wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_SIZE,      wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_STYLE,          wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_COPY,                    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_CUT,                     wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_PASTE,                   wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_UNDO,                    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_REDO,                    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_CHOOSE_STYLE,   wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_EDIT_STYLES,    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_MENU,         wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_MENU,    wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)

    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_LARGER,             wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_SMALLER,            wxRichTextDesktopWindow::OnRedirectCommandToDocument)
    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_MORE,               wxRichTextDesktopWindow::OnRedirectCommandToDocument)

    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_LARGER,        wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_SMALLER,       wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_MORE,          wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument)
END_EVENT_TABLE()

wxRichTextDesktopWindow::wxRichTextDesktopWindow(wxToolsDB& toolsDB, const wxString& toolbarName, wxImageCache* imageCache, wxToolBarCustomisationManager& customisationManager,
        wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, const long style):
            wxRichTextEditorContainerWindow(toolbarName, imageCache, parent, id, pos, size, style|wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ALWAYS)
{
    SetName(wxT("Desktop Window"));

    m_customisationManager = & customisationManager;

    m_desktopCtrl = toolsDB.CreateDesktopCtrl(this);

    SetContentWindow(m_desktopCtrl);
    SetFullSize(true);

    SetHelpText(m_desktopCtrl->GetHelpText());
  
    wxString richTextToolBarName = toolbarName;

    // NOTE: we now parent this toolbar on the actual desktop control, so we no longer
    // have to jump the desktop down and up again. The toolbar overlays the desktop,
    // while we're editing the note.
    // Actually this doesn't work well (toolbar scrolls with the desktop, covers the scrollbars,
    // and means we would have to adjust the content window position), so try a different
    // approach - place it at the bottom.

    SetContainerExtraStyle(GetContainerExtraStyle()|wxEDITOR_EXTRA_STYLE_TOOLBARS_AT_BOTTOM|wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ON_DEMAND);

    wxBestCustomisableToolBar* toolBar = new wxBestCustomisableToolBar(this, -1, wxPoint(0, -40), wxDefaultSize, wxNO_BORDER|wxTB_FLAT|wxTB_NODIVIDER|wxTB_NOALIGN );
    toolBar->SetCustomisationName(richTextToolBarName);

    wxToolBarCustomisationInfo* info = customisationManager.Find(richTextToolBarName);
    if (info)
    {
        toolBar->SetToolBitmapSize(info->DetermineToolBitmapSize(wxSize(16,16), toolBar));
        CreateStandardToolBar(info, toolBar);
    }

    // Make sure the toolbar is off-window so when we show it, it doesn't cause a flicker
    GetToolBar()->Move(wxPoint(0, -40));

    GetToolBar()->Show(false);
}

wxRichTextDesktopWindow::~wxRichTextDesktopWindow()
{
}

void wxRichTextDesktopWindow::OnRedirectCommandToDocument(wxCommandEvent& event)
{
    if (IsBeingDeleted())
        return;

    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        event.Skip();
}

void wxRichTextDesktopWindow::OnUpdateRedirectCommandToDocument(wxUpdateUIEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        if (richTextCtrl->ProcessWindowEvent(event))
#else
        if (richTextCtrl->ProcessEvent(event))
#endif
            return;
    }
    event.Skip();
    event.Enable(false);
}

void wxRichTextDesktopWindow::OnCopy(wxCommandEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        GetDesktopCtrl()->DoCopy();
}

void wxRichTextDesktopWindow::OnCut(wxCommandEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        GetDesktopCtrl()->DoCut();
}

void wxRichTextDesktopWindow::OnPaste(wxCommandEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        GetDesktopCtrl()->DoPaste();
}

void wxRichTextDesktopWindow::OnUpdateCopy(wxUpdateUIEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        event.Enable(GetDesktopCtrl()->CanCopy());    
}

void wxRichTextDesktopWindow::OnUpdateCut(wxUpdateUIEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        event.Enable(GetDesktopCtrl()->CanCut());    
}

void wxRichTextDesktopWindow::OnUpdatePaste(wxUpdateUIEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        event.Enable(GetDesktopCtrl()->CanPaste());    
}

void wxRichTextDesktopWindow::OnUndo(wxCommandEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        GetDesktopCtrl()->DoUndo();
}

void wxRichTextDesktopWindow::OnRedo(wxCommandEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
        GetDesktopCtrl()->DoRedo();
}

void wxRichTextDesktopWindow::OnUpdateUndo(wxUpdateUIEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
    {
        event.Enable(GetDesktopCtrl()->CanUndo());
        event.SetText(GetDesktopCtrl()->GetData()->GetCommandProcessor()->GetUndoMenuLabel());
    }
}

void wxRichTextDesktopWindow::OnUpdateRedo(wxUpdateUIEvent& event)
{
    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(this, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrl);
    if (richTextCtrl && GetDesktopCtrl()->IsEditing())
    {
#if wxCHECK_VERSION(2,9,0)
        richTextCtrl->ProcessWindowEvent(event);
#else
        richTextCtrl->ProcessEvent(event);
#endif
    }
    else
    {
        event.Enable(GetDesktopCtrl()->CanRedo());
        event.SetText(GetDesktopCtrl()->GetData()->GetCommandProcessor()->GetRedoMenuLabel());
    }
}

/// Recreate the toolbars with the current settings
void wxRichTextDesktopWindow::RefreshToolbars()
{
    // Whether we show the toolbar depends on whether there's an active rich text editor
    bool editorIsActive = (GetDesktopCtrl()->IsEditing() && GetDesktopCtrl()->GetActiveRichTextContainer() != NULL);

    if (m_customisationManager)
    {
        wxToolBarCustomisationInfo* info = m_customisationManager->Find(GetToolBarName());
        if (info)
        {
            RefreshToolbar(info);
            GetDesktopCtrl()->UpdateRichTextControls(true, false /* don't show now, just update variables */);
        }
    }

    if (!editorIsActive)
        GetToolBar()->Show(false);

    Update();
}

/// Show or hide the toolbar
void wxRichTextDesktopWindow::UpdateVisibility()
{
    if (m_customisationManager)
    {
        wxToolBarCustomisationInfo* info = m_customisationManager->Find(GetToolBarName());
        bool editorIsActive = GetDesktopCtrl()->IsEditing() && (GetDesktopCtrl()->GetActiveRichTextContainer() != NULL);
        if (info && GetToolBar() && editorIsActive)
        {
            GetToolBar()->Show(info->IsToolBarEnabled());
            Update();
        }
    }
}


/*
 * wxDesktopRichTextEditorContainerWindow implementation
 */

IMPLEMENT_CLASS(wxDesktopRichTextEditorContainerWindow, wxScalingPinboardRichTextContainerWindow)

BEGIN_EVENT_TABLE(wxDesktopRichTextEditorContainerWindow, wxScalingPinboardRichTextContainerWindow)
    EVT_RICHTEXT_STYLESHEET_CHANGED(wxID_ANY,   wxDesktopRichTextEditorContainerWindow::OnChangeStyleSheet)
END_EVENT_TABLE()

wxDesktopRichTextEditorContainerWindow::wxDesktopRichTextEditorContainerWindow(wxRichTextDesktopWindow* desktopWindow, wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, const long style):
  wxScalingPinboardRichTextContainerWindow(wxT("Desktop Text Editor"), imageCache, parent, id, pos, size, style)
{
      m_desktopWindow = desktopWindow;
}

wxDesktopRichTextEditorContainerWindow::~wxDesktopRichTextEditorContainerWindow()
{
}

/// Override to get the style sheet to edit
wxRichTextStyleSheet* wxDesktopRichTextEditorContainerWindow::GetStyleSheetToEdit() const
{
    return m_desktopWindow->GetDesktopCtrl()->GetToolsDB()->GetStyleSheet();
}

/// Override to mark the data as modified
void wxDesktopRichTextEditorContainerWindow::SetModified(bool modified)
{
    m_desktopWindow->GetDesktopCtrl()->GetToolsDB()->GetDesktopData().SetModified(true);
}

/// Override to get the scaled style sheet
wxRichTextStyleSheet* wxDesktopRichTextEditorContainerWindow::GetScaledStyleSheet() const
{
    return m_desktopWindow->GetDesktopCtrl()->GetToolsDB()->GetScaledStyleSheet();
}

/// Respond to changes in the style sheet, for example addition of automatic styles
// TODO: must somehow purge unused automatic styles for all richtext objects.
void wxDesktopRichTextEditorContainerWindow::OnChangeStyleSheet(wxRichTextEvent& event)
{
    if (GetRichTextCtrl())
    {
        if (event.GetId() == GetRichTextCtrl()->GetId())
        {
            wxRichTextStyleSheet* scaledSheet = GetScaledStyleSheet();
            wxRichTextStyleSheet* originalSheet = GetStyleSheetToEdit();

            wxRichTextStyleSheet* tempSheet = new wxRichTextStyleSheet(* (GetRichTextCtrl()->GetStyleSheet()));
            ScaleStyleSheet(tempSheet, 1.0, - GetDesktopWindow()->GetDesktopCtrl()->GetData()->GetCurrentFontScale());
            RichTextUtilities::MergeStyleSheets(tempSheet, originalSheet, true /* override existing */, true /* automatic only */, false /* delete auto first */);
            delete tempSheet;

            wxRichTextScalingHelper::ApplyStyleSheetScaling(originalSheet, scaledSheet, 0, GetDesktopWindow()->GetDesktopCtrl()->GetData()->GetCurrentFontScale(), true /* reset */);
        
            ApplyStyleSheet(scaledSheet);

            UpdateStyleUI(NULL);
        }
        else
            event.Skip();
    }
}
