/////////////////////////////////////////////////////////////////////////////
// Name:        tools.cpp
// Purpose:     Tool definitions
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-01
// RCS-ID:      $Id: tools.cpp,v 1.4 2007/11/19 06:58:57 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/html/htmlwin.h"

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/filename.h"
#include "wx/variant.h"
#include "wx/mimetype.h"

#include "desktop/toolsdb.h"
#include "desktop/desktopctrl.h"
#include "desktop/desktop_clock.h"
#include "desktop/bitmaps/folder32x32.xpm"

#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextautostyles.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"

long wxTool::sm_toolMenuId = TOOLSDB_ID_TOOL_MENU_FIRST;

void wxTool::Init()
{
    m_showInCafe = true;
    m_showInToolBar = false;
    m_menuId = 0;
}

void wxTool::Copy(const wxTool& tool)
{
    m_title = tool.m_title;
    m_type = tool.m_type;
    m_description = tool.m_description;
    m_location = tool.m_location;
    m_toolId = tool.m_toolId;
    m_untranslatedLocation = tool.m_untranslatedLocation;
    m_smallIconLocation = tool.m_smallIconLocation;
    m_largeIconLocation = tool.m_largeIconLocation;
    m_showInCafe = tool.m_showInCafe;
    m_showInToolBar = tool.m_showInToolBar;
    m_menuId = tool.m_menuId;
}

bool wxTool::operator== (const wxTool& tool) const
{
    return (
    m_title == tool.m_title &&
    m_type == tool.m_type &&
    m_description == tool.m_description &&
    m_location == tool.m_location &&
    m_toolId == tool.m_toolId &&
    m_smallIconLocation == tool.m_smallIconLocation &&
    m_largeIconLocation == tool.m_largeIconLocation &&
    m_showInCafe == tool.m_showInCafe &&
    m_showInToolBar == tool.m_showInToolBar &&
    m_menuId == tool.m_menuId
    );
}

wxString wxTool::MakeHtml()
{
    wxString description(m_description);
    
    description.Replace(wxT("&"), wxT("&amp;"), true);
    description.Replace(wxT(">"), wxT("&gt;"), true);
    description.Replace(wxT("<"), wxT("&lt;"), true);
    description.Replace(wxT("\r\n\r\n"), wxT("<P>"), true);
    description.Replace(wxT("\n\n"), wxT("<P>"), true);
    
    description.Replace(wxT("\n"), wxT("<BR>\n"), true);

    wxString html = wxT("<HTML><BODY>\n");
    html << wxT("<center>\n");

    if (!m_title.IsEmpty())
    {
        html << wxT("<B>") << wxGetTranslation(m_title) << wxT("</B><P>\n");
    }

    html << wxT("<font size=-1>\n");
    html << description;
    html << wxT("</font>\n");
    html << wxT("</center>\n");

    html << wxT("</BODY></HTML>\n");
    
    return html;
}

wxToolLaunchType wxTool::Launch(wxWindow* parentWindow, wxToolsDB& db)
{
    return db.Launch(parentWindow, *this);
}

void wxTool::SetLocation(const wxString& location)
{
    m_untranslatedLocation = location;
    m_location = ::wxGetTranslation(location);
}

wxString wxTool::GetUntranslatedLocation() const
{
    if (m_untranslatedLocation.IsEmpty())
        return m_location;
    else
        return m_untranslatedLocation;
}

wxString wxTool::GetTranslatedLocation() const
{
    if (m_location.IsEmpty())
        return m_untranslatedLocation;
    else
        return m_location;
}

void wxTool::AllocateId()
{
    m_menuId = sm_toolMenuId;
    sm_toolMenuId ++;
}

void wxToolsDB::Init()
{
    m_styleSheet = NULL;
    m_scaledStyleSheet = NULL;

    m_standardIconSize = wxSize(80, 50);
    m_standardIconImageSize = wxSize(32, 32);

    m_iconSize = m_standardIconSize;
    m_iconImageSize = m_standardIconImageSize;
    m_bitmapScaling = HiDPI::GetBitmapScale(NULL);
}

// Scale the icon size according to the current window DPI
void wxToolsDB::ScaleIconSize(wxWindow* win)
{
    wxSize scaledSize = HiDPI::Scale(m_standardIconImageSize, win);
    // Round to a nearby value, e.g. 32, 48
    if (scaledSize != m_standardIconImageSize)
        scaledSize = HiDPI::FindNearestStandardSize(scaledSize);

    m_iconImageSize = scaledSize;
    if (scaledSize != m_standardIconImageSize)
    {
        m_iconSize.x = int(m_standardIconSize.x * (double(scaledSize.x) / double(m_standardIconImageSize.x)));
        m_iconSize.y = int(m_standardIconSize.y * (double(scaledSize.x) / double(m_standardIconImageSize.x)));
    }
    else
    {
        m_iconSize = m_standardIconSize;
    }
}

wxToolsDB::~wxToolsDB()
{
    Clear();

    delete m_styleSheet;
    delete m_scaledStyleSheet;
}

void wxToolsDB::Clear()
{
    if (m_desktopData.GetPinboardCtrl())
    {
        m_desktopData.GetPinboardCtrl()->FinishAllEditing();
        m_desktopData.GetPinboardCtrl()->DeselectAll();
    }

    m_desktopData.SetShapeFocus(NULL);
    if (m_desktopData.GetCommandProcessor())
        m_desktopData.GetCommandProcessor()->ClearCommands();
    m_desktopData.GetShapes().ClearShapes();
}

void wxToolsDB::AddTool(wxTool* tool, wxWindow* win)
{
    wxIconPinboardShape* shape = CreateShapeForTool(* tool, win);
    GetDesktopData().GetShapes().AddShape(shape, & GetDesktopData());

    delete tool;
}

wxIconPinboardShape* wxToolsDB::CreateShapeForTool(const wxTool& tool, wxWindow* win)
{
    int iconWidth = m_iconSize.x;
    int iconHeight = m_iconSize.y;
    //int standardIconWidth = m_iconImageSize.x;
    //int maxIconWidth = int(1.5 * m_iconImageSize.x);

    int x = 20;
    int y = 20;
    
    wxIconPinboardShape* shape = new wxIconPinboardShape;
    shape->SetToolInfo(tool);

    shape->LoadToolImage(*this);

    shape->SetSize(wxSize(iconWidth, iconHeight));
    shape->SetContentSize(wxSize(iconWidth, iconHeight));
    //shape->SetMaxIconSize(wxSize(maxIconWidth, maxIconWidth));
    // Let's use this for specifying the actual (logical) pixel size of the
    // icon. We can then use this to determine how to scale bitmaps, whether
    // regular or 2x for Mac.
    shape->SetMaxIconSize(m_iconImageSize);
    shape->Show(tool.m_showInCafe);

    shape->SetStyle(wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW|wxPINBOARD_SHAPE_STYLE_MULTILINE_CAPTION);    

    if (tool.m_type == wxT("Document"))
        shape->SetAlignment(wxPINBOARD_ALIGN_RIGHT);
    //else if (tool.m_type == wxT("FileOperation") && !joHasSmallScreen())
    //    shape->SetAlignment(wxPINBOARD_ALIGN_BOTTOM);
    else
        shape->SetAlignment(wxPINBOARD_ALIGN_LEFT);
    
    // Problem - we need the window to exist at this point.
    shape->SetCaption(shape->GetToolInfo().m_title, /* this */ NULL);
    
    shape->SetSize(wxSize(iconWidth, iconHeight + shape->GetCaptionHeight() + 3));
    
    shape->wxPinboardShape::ShowCaption(true, & GetDesktopData());
    shape->SetPosition(wxPoint(x, y));
    
    return shape;
}

bool wxToolsDB::RefreshShape(wxWindow* win, wxIconPinboardShape* shape)
{
    int iconWidth = m_iconSize.x;
    int iconHeight = m_iconSize.y;
    //int standardIconWidth = m_iconImageSize.x;
    
    shape->LoadToolImage(*this);

    shape->SetSize(wxSize(iconWidth, iconHeight));
    shape->SetContentSize(wxSize(iconWidth, iconHeight));

    //shape->SetMaxIconSize(wxSize(maxIconWidth, maxIconWidth));
    // Let's use this for specifying the actual pixel size of the
    // icon. We can then use this to determine how to scale bitmaps, whether
    // regular or 2x for Mac.
    shape->SetMaxIconSize(m_iconImageSize);
    shape->InvalidateBitmapCache();

#if 0
    shape->SetStyle(wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW|wxPINBOARD_SHAPE_STYLE_MULTILINE_CAPTION);    
    if (tool.m_type == wxT("Document"))
        shape->SetAlignment(wxPINBOARD_ALIGN_RIGHT);
    //else if (tool.m_type == wxT("FileOperation") && !joHasSmallScreen())
    //    shape->SetAlignment(wxPINBOARD_ALIGN_BOTTOM);
    else
        shape->SetAlignment(wxPINBOARD_ALIGN_LEFT);
    
    // Problem - we need the window to exist at this point.
    shape->SetCaption(shape->GetToolInfo().m_title, /* this */ NULL);
#endif

    shape->SetSize(wxSize(iconWidth, iconHeight + shape->GetCaptionHeight() + 3));
    
    //shape->wxPinboardShape::ShowCaption(true, & GetDesktopData());
    
    return true;
}

void wxToolsDB::RemoveTool(wxTool* tool)
{
    wxIconPinboardShape* shape = FindShapeFromTool(tool);
    if (shape)
    {
        if (shape == m_desktopData.GetShapeFocus())
            m_desktopData.SetShapeFocus(NULL);
        m_desktopData.GetShapes().RemoveShape(shape);
    }
}

void wxToolsDB::DeleteTool(wxTool* tool)
{
    wxIconPinboardShape* shape = FindShapeFromTool(tool);
    if (shape)
    {
        bool needsRefresh = m_desktopData.GetPinboardCtrl() != NULL;

        if (shape == m_desktopData.GetShapeFocus())
            m_desktopData.SetShapeFocus(NULL);
        m_desktopData.GetShapes().RemoveShape(shape);
        delete shape;

        //if (GetMainFrame() && GetMainFrame()->GetHomeWindow() && GetMainFrame()->GetHomeWindow()->GetDesktopWindow())
        if (needsRefresh)
        {
            m_desktopData.GetPinboardCtrl()->RefreshCtrl();
        }
    }
}

int wxToolsDB::GetCount() const
{
    wxList tools;
    FindIconTools(tools);
    return (int) tools.GetCount();
}

wxIconPinboardShape* wxToolsDB::FindShapeFromTool(wxTool* tool)
{
    for (wxList::compatibility_iterator node = m_desktopData.GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxIconPinboardShape* iconShape = wxDynamicCast(shape, wxIconPinboardShape);
        if (iconShape && (& iconShape->GetToolInfo() == tool))
        {
            return iconShape;
        }
    }
    return NULL;
}

void wxToolsDB::FindIconTools(wxList& tools) const
{
    for (wxList::compatibility_iterator node = m_desktopData.GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxIconPinboardShape* iconShape = wxDynamicCast(shape, wxIconPinboardShape);
        if (iconShape)
        {
            tools.Append(iconShape);
        }
    }
}

wxClockShape* wxToolsDB::FindClock() const
{
    for (wxList::compatibility_iterator node = m_desktopData.GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxClockShape* clockShape = wxDynamicCast(shape, wxClockShape);
        if (clockShape)
        {
            return clockShape;
        }
    }
    return NULL;
}

wxTool* wxToolsDB::GetTool(int i) const
{
    wxList tools;
    FindIconTools(tools);
    wxIconPinboardShape* iconShape = (wxIconPinboardShape*) tools.Item(i)->GetData();
    if (iconShape)
        return (wxTool*) & iconShape->GetToolInfo();
    else
        return NULL;
}

wxTool* wxToolsDB::GetToolById(long id) const
{
    for (wxList::compatibility_iterator node = m_desktopData.GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxIconPinboardShape* iconShape = wxDynamicCast(shape, wxIconPinboardShape);
        if (iconShape && iconShape->GetToolInfo().m_menuId == id)
        {
            return (wxTool*) & iconShape->GetToolInfo();
        }
    }
    return NULL;
}

wxTool* wxToolsDB::GetTool(const wxString& title) const
{
    for (wxList::compatibility_iterator node = m_desktopData.GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxIconPinboardShape* iconShape = wxDynamicCast(shape, wxIconPinboardShape);
        if (iconShape && iconShape->GetToolInfo().m_title == title)
        {
            return (wxTool*) & iconShape->GetToolInfo();
        }
    }
    return NULL;
}

// Finds a tool by location or tool id
wxTool* wxToolsDB::GetToolByLocation(const wxString& location) const
{
    for (wxList::compatibility_iterator node = m_desktopData.GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxIconPinboardShape* iconShape = wxDynamicCast(shape, wxIconPinboardShape);
        if (iconShape && ((iconShape->GetToolInfo().GetUntranslatedLocation() == location) ||
                          (iconShape->GetToolInfo().GetToolId() == location)))
        {
            return (wxTool*) & iconShape->GetToolInfo();
        }
    }
    return NULL;
}

bool wxToolsDB::AddToolsFromList(wxList& tools, wxWindow* win)
{
    for (wxList::compatibility_iterator node = tools.GetFirst(); node; node = node->GetNext())
    {
        wxTool* tool = (wxTool*) node->GetData();
        AddTool(tool, win);
    }
    return true;
}

// Load an appropriate tool image
bool wxToolsDB::LoadDocumentImage(const wxString& location, wxImage& image, const wxSize& iconSize)
{
    if (wxDirExists(location))
    {
        wxBitmap bitmap = wxArtProvider::GetBitmap(wxART_FOLDER, wxART_OTHER, iconSize);
        if (bitmap.IsOk())
        {
            image = bitmap.ConvertToImage();
            return true;
        }
        else
        {
            image = wxImage(folder32x32_xpm);
            return true;
        }
    }

#if wxUSE_MIMETYPE
    wxString extension = FileUtilities::GetExtension(location);
    if (extension.IsEmpty())
        return false;

    wxFileType *ft = wxTheMimeTypesManager->GetFileTypeFromExtension(extension);
    if (ft)
    {
        wxIconLocation iconLoc;
        wxIcon ic;
        
        {
            wxLogNull logNull;
            if ( ft && ft->GetIcon(&iconLoc) )
            {
                ic = wxIcon( iconLoc );
                wxBitmap bitmap;
                bitmap.CopyFromIcon(ic);
                image = bitmap.ConvertToImage();

                if (iconSize.x != image.GetWidth())
                {
                    int newW = iconSize.x;
                    int newH = int(image.GetHeight() * (double)iconSize.x/double(image.GetWidth()));
                    image.Rescale(newW, newH, wxIMAGE_QUALITY_HIGH);
                }

                return true;
            }
        }
    }
#endif
    return false;
}
