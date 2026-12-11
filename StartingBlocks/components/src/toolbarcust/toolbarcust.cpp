/////////////////////////////////////////////////////////////////////////////
// Name:        toolbarcust.cpp
// Purpose:     Classes for allowing the user to customise toolbars.
// Author:      Julian Smart
// Modified by:
// Created:     2006-11-28
// RCS-ID:      $Id: toolbarcust.cpp,v 1.2 2007/12/21 08:40:49 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/module.h"
#include "wx/sysopt.h"
#include "uiutils/extraids.h"
#include "toolbarcust/toolbarcust.h"
#include "imageutils/imageutils.h"
#include "fileutils/fileutils.h"

/*!
 * wxToolBarCustomisationInfoItem stores customisation information about a single tool.
 */

wxToolBarCustomisationInfoItem::wxToolBarCustomisationInfoItem()
{
    m_id = 0;

    m_kind = wxITEM_NORMAL;

    m_enabled = true;
    m_toolStyle = wxTOOL_STYLE_BUTTON;
}

wxToolBarCustomisationInfoItem::wxToolBarCustomisationInfoItem(const wxToolBarCustomisationInfoItem& item)
{
    Copy(item);
}

wxToolBarCustomisationInfoItem::~wxToolBarCustomisationInfoItem()
{
}

void wxToolBarCustomisationInfoItem::Copy(const wxToolBarCustomisationInfoItem& item)
{
    m_toolStyle = item.m_toolStyle;
    m_id = item.m_id;
    m_kind = item.m_kind;

    m_enabled = item.m_enabled;

#if wxUSE_BITMAP_BUNDLE_FOR_TOOLBAR
    m_bitmapBundle = item.m_bitmapBundle;
#else
    m_bmpNormal = item.m_bmpNormal;
#endif
    m_bmpDisabled = item.m_bmpDisabled;

    m_label = item.m_label;
    m_name = item.m_name;

    m_shortHelpString = item.m_shortHelpString;
    m_longHelpString = item.m_longHelpString;
}

/*!
 * wxToolBarCustomisationInfo stores customisation information about a single toolbar.
 */

wxToolBarCustomisationInfo::wxToolBarCustomisationInfo(const wxString& toolbarName)
{
    Init();

    m_name = toolbarName;
}

wxToolBarCustomisationInfo::wxToolBarCustomisationInfo(const wxToolBarCustomisationInfo& info)
{
    Init();

    Copy(info);
}

wxToolBarCustomisationInfo::~wxToolBarCustomisationInfo()
{
    Clear();
}

/// Initialises the class
void wxToolBarCustomisationInfo::Init()
{
    m_currentTool = -1;
    m_needsSeparator = false;
    m_toolbarEnabled = true;
    m_createdCount = 0;
    m_currentToolBar = NULL;
    m_currentAuiToolBar = NULL;
    m_canHaveLabels = false;
    m_useLabels = false;
    m_appendPosition = -1;
}

/// Clears the items
void wxToolBarCustomisationInfo::Clear()
{
    wxObjectList::compatibility_iterator node = m_toolbarItems.GetFirst();
    while (node)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) node->GetData();
        delete item;
        node = node->GetNext();
    }
    m_toolbarItems.Clear();    
}

/// Copies the object
void wxToolBarCustomisationInfo::Copy(const wxToolBarCustomisationInfo& info)
{
    Clear();

    m_toolbarEnabled = info.m_toolbarEnabled;
    m_canHaveLabels = info.m_canHaveLabels;
    m_useLabels = info.m_useLabels;
    m_name = info.m_name;

    wxObjectList::compatibility_iterator node = info.m_toolbarItems.GetFirst();
    while (node)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) node->GetData();
        m_toolbarItems.Append(new wxToolBarCustomisationInfoItem(*item));
        node = node->GetNext();
    }
}

/// Adds a tool
wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::AddTool(int toolid, const wxString& name,
                const wxString& label,
#if wxUSE_BITMAP_BUNDLE_FOR_TOOLBAR
                const wxBitmapPack& b,
#else
                const wxBitmap& b,
#endif
                const wxBitmap& bmpDisabled,
                wxItemKind kind,
                const wxString& shortHelp,
                const wxString& longHelp,
                int style)
{
    wxToolBarCustomisationInfoItem* item = new wxToolBarCustomisationInfoItem;
    item->m_id = toolid;
    item->m_name = name;
    item->m_label = label;
    item->m_kind = kind;
#if wxUSE_BITMAP_BUNDLE_FOR_TOOLBAR
    item->m_bitmapBundle = b;
#else
    item->m_bmpNormal = b;
#endif
    item->m_bmpDisabled = bmpDisabled;

    item->m_shortHelpString = shortHelp;
    item->m_longHelpString = longHelp;
    item->m_toolStyle = style;

    if (item->m_shortHelpString.IsEmpty())
        item->m_shortHelpString = wxGetTranslation(item->m_name);

    if (m_appendPosition != -1)
    {
        int idx = m_appendPosition;
        if (idx != -1 && idx < (int) (m_toolbarItems.GetCount()-1))
            m_toolbarItems.Insert(idx+1, item);
        else
            m_toolbarItems.Append(item);
        m_appendPosition ++;
    }
    else
        m_toolbarItems.Append(item);

    return * item;
}

/// Adds a normal button tool
wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::AddButton(int toolid, const wxString& name,
                const wxString& label,
#if wxUSE_BITMAP_BUNDLE_FOR_TOOLBAR
                const wxBitmapPack& b,
#else
                const wxBitmap& b,
#endif
                const wxString& shortHelp,
                const wxString& longHelp)
{
    return AddTool(toolid, name, label, b, wxNullBitmap, wxITEM_NORMAL, shortHelp, longHelp);
}

/// Adds a check button tool
wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::AddCheckButton(int toolid, const wxString& name,
                const wxString& label,
#if wxUSE_BITMAP_BUNDLE_FOR_TOOLBAR
                const wxBitmapPack& b,
#else
                const wxBitmap& b,
#endif
                const wxString& shortHelp,
                const wxString& longHelp)
{
    return AddTool(toolid, name, label, b, wxNullBitmap, wxITEM_CHECK, shortHelp, longHelp);
}

/// Adds a radio button tool
wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::AddRadioButton(int toolid, const wxString& name,
                const wxString& label,
#if wxUSE_BITMAP_BUNDLE_FOR_TOOLBAR
                const wxBitmapPack& b,
#else
                const wxBitmap& b,
#endif
                const wxString& shortHelp,
                const wxString& longHelp)
{
    return AddTool(toolid, name, label, b, wxNullBitmap, wxITEM_RADIO, shortHelp, longHelp);
}

/// Adds a control
wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::AddControl(int toolid, const wxString& name,
                const wxString& shortHelp,
                const wxString& longHelp)
{
    return AddTool(toolid, name, wxEmptyString, wxBitmapPack(), wxNullBitmap, wxITEM_NORMAL, shortHelp, longHelp,
        wxTOOL_STYLE_CONTROL);
}

/// Adds a separator
wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::AddSeparator()
{
    return AddTool(wxID_SEPARATOR, wxEmptyString, wxEmptyString, wxBitmapPack(), wxNullBitmap, wxITEM_NORMAL,
        wxEmptyString, wxEmptyString, wxTOOL_STYLE_SEPARATOR);
}

/// Returns the key with "prefix/" prepended if non-empty
wxString wxToolBarCustomisationInfo::GetKey(const wxString& prefix, const wxString& key) const
{
    wxString k(prefix);
    if (!k.IsEmpty())
        k += wxT("/");
    k += key;
    return k;
}

/// Saves enabled status to config
bool wxToolBarCustomisationInfo::Save(const wxString& path, wxConfigBase& config)
{
    config.Write(GetKey(path, wxT("Enabled")), IsToolBarEnabled());
    config.Write(GetKey(path, wxT("UsingLabels")), GetUseLabels());

    wxObjectList::compatibility_iterator node = m_toolbarItems.GetFirst();
    while (node)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) node->GetData();

        if (!item->IsSeparator())
        {
            config.Write(GetKey(path, item->GetName() + wxT(" Enabled")), item->IsEnabled());
        }
        
        node = node->GetNext();
    }

    return true;
}

/// Load enabled status from config
bool wxToolBarCustomisationInfo::Load(const wxString& path, wxConfigBase& config)
{
    bool val = IsToolBarEnabled();
    if (config.Read(GetKey(path, wxT("Enabled")), & val))
        SetToolBarEnabled(val);

    val = GetUseLabels();
    if (config.Read(GetKey(path, wxT("UsingLabels")), & val))
        SetUseLabels(val);

    wxObjectList::compatibility_iterator node = m_toolbarItems.GetFirst();
    while (node)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) node->GetData();
        if (!item->IsSeparator())
        {
            bool val = item->IsEnabled();
            if (config.Read(GetKey(path, item->GetName() + wxT(" Enabled")), & val))
                item->Enable(val);
        }

        node = node->GetNext();
    }
    return true;
}

/// Reset to beginning of info, to be called before iterating
bool wxToolBarCustomisationInfo::Reset(wxToolBarBase* toolBar)
{
    m_currentTool = -1;
    m_needsSeparator = false;
    m_createdCount = 0;
    m_currentToolBar = toolBar;
    return true;
}

/// Reset to beginning of info, to be called before iterating
bool wxToolBarCustomisationInfo::Reset(wxAuiToolBar* toolBar)
{
    m_currentTool = -1;
    m_needsSeparator = false;
    m_createdCount = 0;
    m_currentAuiToolBar = toolBar;
    return true;
}

/// Call at the beginning of the loop
bool wxToolBarCustomisationInfo::GetNextItem()
{
    m_currentTool ++;
    while (m_currentTool < GetTotalItemCount() && (IsSeparator() || !IsEnabled()))
    {
        if (IsSeparator())
            m_needsSeparator = true;
        m_currentTool ++;
    }
    return (m_currentTool < GetTotalItemCount());
}

#if 0
static unsigned char AlphaBlend(unsigned char fg, unsigned char bg,
                                       double alpha)
{
    double result = bg + (alpha * (fg - bg));
    result = wxMax(result,   0.0);
    result = wxMin(result, 255.0);
    return (unsigned char)result;
}

static void MakeDisabled(unsigned char* r, unsigned char* g, unsigned char* b,
                                unsigned char brightness)
{
    //MakeGrey(r, g, b, brightness); // grey no-blend version
    *r = AlphaBlend(*r, brightness, 0.4);
    *g = AlphaBlend(*g, brightness, 0.4);
    *b = AlphaBlend(*b, brightness, 0.4);
}

static wxBitmap ConvertToDisabled(const wxBitmap& bitmap, unsigned char brightness = 255)
{
    wxImage image;
    if (!bitmap.IsOk())
        return image;
    wxImage imageSource(bitmap.ConvertToImage());
    wxCHECK_MSG(imageSource.IsOk(), image, wxT("invalid image"));

    const int w = imageSource.GetWidth();
    const int h = imageSource.GetHeight();
    size_t size = size_t(w) * h;
    image.Create(w, h, false);
    const unsigned char* alpha = imageSource.GetAlpha();
    if (alpha)
    {
        image.SetAlpha();
        memcpy(image.GetAlpha(), alpha, size);
    }
    const unsigned char mask_r = imageSource.GetMaskRed();
    const unsigned char mask_g = imageSource.GetMaskGreen();
    const unsigned char mask_b = imageSource.GetMaskBlue();
    const bool hasMask = imageSource.HasMask();
    if (hasMask)
        image.SetMaskColour(mask_r, mask_g, mask_b);

    const unsigned char* src = imageSource.GetData();
    unsigned char* dst = image.GetData();
    while (size--)
    {
        unsigned char r = *src++;
        unsigned char g = *src++;
        unsigned char b = *src++;
        if (!hasMask || r != mask_r || g != mask_g || b != mask_b)
            MakeDisabled(&r, &g, &b, brightness);
        *dst++ = r;
        *dst++ = g;
        *dst++ = b;
    }
    return image;
}
#endif

/// Creates a tool using the current info. Also implicitly creates a separator
/// if appropriate.
bool wxToolBarCustomisationInfo::CreateTool()
{
    if (!m_currentToolBar && !m_currentAuiToolBar)
        return false;
    
    if (m_needsSeparator && m_createdCount > 0)
    {
        if (m_currentToolBar)
            m_currentToolBar->AddSeparator();
        else if (m_currentAuiToolBar)
            m_currentAuiToolBar->AddSeparator();
    }
    
    m_needsSeparator = false;
    m_createdCount ++;

    wxToolBarCustomisationInfoItem& item = GetCurrentItem();
    wxSize toolBitmapSize;

    if (m_currentToolBar)
        toolBitmapSize = m_currentToolBar->GetToolBitmapSize();
    else
        toolBitmapSize = m_currentAuiToolBar->GetToolBitmapSize();

    wxBitmap bitmap;
#if wxUSE_BITMAP_BUNDLE_FOR_TOOLBAR
    if (toolBitmapSize.GetWidth() >= 0)
    {
        int idx = item.GetBitmapBundle().FindOrCreateBitmapIndex(toolBitmapSize);
        if (idx != -1)
            bitmap = item.GetBitmapBundle().GetBitmap(idx);
        else
            return false;
    }
    else
    {
        if (item.GetBitmapBundle().GetFirstBitmap())
            bitmap = * (item.GetBitmapBundle().GetFirstBitmap());
        else
            return false;
    }
#else
    wxBitmap bitmap = item.GetNormalBitmap();
#endif

    if (m_currentToolBar)
    {
        return NULL != m_currentToolBar->AddTool(item.GetId(), item.GetLabel(),
            bitmap, item.GetDisabledBitmap(), item.GetKind(),
            item.GetShortHelp(), item.GetLongHelp());
    }
    else if (m_currentAuiToolBar)
    {
#if wxCHECK_VERSION(3,1,4) && defined(__WXMAC__)
        // Currently on Mac, cannot make a decent disabled bitmap tool out of
        // an XPM because it simply breaks when converting from wxBitmap to wxImage to wxBitmap.
        // Have to create a near-enough disabled bitmap by drawing it. So if using XPMs in an application,
        // set osx.auitoolbar.nodisabled to 1.
        if (wxSystemOptions::GetOptionInt(wxT("osx.auitoolbar.nodisabled")) == 1)
        {
            wxBitmap newBitmap(bitmap.GetScaledWidth(), bitmap.GetScaledHeight());
            {
                wxMemoryDC dc;
                dc.SelectObject(newBitmap);
                dc.SetBackground(wxBrush(wxColour(192,192,192)));
                dc.Clear();
                dc.DrawBitmap(bitmap, 0, 0, true);
                dc.SelectObject(wxNullBitmap);
            }
            wxBitmap disabledBitmap = newBitmap.ConvertToDisabled();

            m_currentAuiToolBar->AddTool(item.GetId(), item.GetLabel(),
                bitmap, disabledBitmap, item.GetKind(),
                item.GetShortHelp(), item.GetLongHelp(), (wxObject*) NULL);
        }
        else
#endif
        m_currentAuiToolBar->AddTool(item.GetId(), item.GetLabel(),
            bitmap, item.GetDisabledBitmap(), item.GetKind(),
            item.GetShortHelp(), item.GetLongHelp(), (wxObject*) NULL);
        return true;
    }
    else
        return false;
}

/// Creates a tool using the current info. Also implicitly creates a separator
/// if appropriate.
bool wxToolBarCustomisationInfo::CreateTool(wxControl* control)
{
    if (!m_currentToolBar && !m_currentAuiToolBar)
        return false;
    
    if (m_needsSeparator && m_createdCount > 0)
    {
        if (m_currentToolBar)
            m_currentToolBar->AddSeparator();
        else if (m_currentAuiToolBar)
            m_currentAuiToolBar->AddSeparator();
    }

    m_needsSeparator = false;
    m_createdCount ++;
   
    if (m_currentToolBar)
        return NULL != m_currentToolBar->AddControl(control);
    else if (m_currentAuiToolBar)
    {
        m_currentAuiToolBar->AddControl(control);
        return true;
    }
    else
        return false;
}

/// True if the current tool is a control
bool wxToolBarCustomisationInfo::IsControl() const
{
    return GetCurrentItem().IsControl();
}

/// True if the current tool is a button
bool wxToolBarCustomisationInfo::IsButton() const
{
    return GetCurrentItem().IsButton();
}

/// True if the current tool is a separator
bool wxToolBarCustomisationInfo::IsSeparator() const
{
    return GetCurrentItem().IsSeparator();
}

/// True if the current tool is enabled
bool wxToolBarCustomisationInfo::IsEnabled() const
{
    const wxToolBarCustomisationInfoItem& item = GetCurrentItem();
    return item.IsEnabled();
}

/// Get total number of items
int wxToolBarCustomisationInfo::GetTotalItemCount() const
{
    return m_toolbarItems.GetCount();
}

/// Get number of enabled items
int wxToolBarCustomisationInfo::GetEnabledItemCount() const
{
    int i;
    int count = 0;
    for (i = 0; i < GetTotalItemCount(); i++)
    {
        const wxToolBarCustomisationInfoItem& item = GetItem(i);
        if (item.IsEnabled())
            count ++;
    }
    return count;
}

/// Gets the nth item
const wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::GetItem(int n) const
{
    wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) m_toolbarItems.Item(n)->GetData();
    return *item;
}

wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::GetItem(int n)
{
    wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) m_toolbarItems.Item(n)->GetData();
    return *item;
}

/// Gets the current item
const wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::GetCurrentItem() const
{
    const wxToolBarCustomisationInfoItem& item = GetItem(m_currentTool);
    return item;
}

wxToolBarCustomisationInfoItem& wxToolBarCustomisationInfo::GetCurrentItem()
{
    wxToolBarCustomisationInfoItem& item = GetItem(m_currentTool);
    return item;
}

/// Finds a tool by name
wxToolBarCustomisationInfoItem* wxToolBarCustomisationInfo::Find(const wxString& name) const
{
    int i;
    for (i = 0; i < GetTotalItemCount(); i++)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) m_toolbarItems.Item(i)->GetData();
        if (item->GetName() == name)
            return item;
    }
    return NULL;
}

/// Finds a tool by id
wxToolBarCustomisationInfoItem* wxToolBarCustomisationInfo::Find(int id) const
{
    int i;
    for (i = 0; i < GetTotalItemCount(); i++)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) m_toolbarItems.Item(i)->GetData();
        if (item->GetId() == id)
            return item;
    }
    return NULL;
}

/// Finds the position of tool by id
int wxToolBarCustomisationInfo::FindIndex(int id) const
{
    int i;
    for (i = 0; i < GetTotalItemCount(); i++)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) m_toolbarItems.Item(i)->GetData();
        if (item->GetId() == id)
            return i;
    }
    return -1;
}

// Determine the best tool bitmap size based on available bitmaps,
// DPI, and user/application preferences.
wxSize wxToolBarCustomisationInfo::DetermineToolBitmapSize(const wxSize& targetSize, const wxWindow* win) const
{
    // Use the bitmaps in the first tool to figure out what sizes we have available
    wxSize scaledSize = HiDPI::Scale(targetSize, win);
    if (m_toolbarItems.GetCount() > 0)
    {
        wxToolBarCustomisationInfoItem* item = (wxToolBarCustomisationInfoItem*) m_toolbarItems.Item(0)->GetData();
        int idx = item->GetBitmapBundle().FindIndexOfNearestSize(scaledSize);
        if (idx != -1)
        {
#if wxCHECK_VERSION(3,1,0)
            wxSize sz = wxSize(item->GetBitmapBundle().GetBitmap(idx).GetScaledWidth(), item->GetBitmapBundle().GetBitmap(idx).GetScaledHeight());
#else
            wxSize sz = wxSize(item->GetBitmapBundle().GetBitmap(idx).GetWidth(), item->GetBitmapBundle().GetBitmap(idx).GetHeight());
#endif
            return sz;
        }
    }

    // If all else fails, assume standard bitmaps.
    return HiDPI::FindNearestStandardSize(scaledSize);
}

/*!
 * wxToolBarCustomisationManager manages multiple customisation information.
 */

wxToolBarCustomisationManager::wxToolBarCustomisationManager()
{
}

wxToolBarCustomisationManager::~wxToolBarCustomisationManager()
{
    Clear();
}

/// Initialises the class
void wxToolBarCustomisationManager::Init()
{
}

/// Clears the items
void wxToolBarCustomisationManager::Clear()
{
    wxObjectList::compatibility_iterator node = m_infos.GetFirst();
    while (node)
    {
        wxToolBarCustomisationInfo* item = (wxToolBarCustomisationInfo*) node->GetData();
        delete item;
        node = node->GetNext();
    }
    m_infos.Clear();    
}

/// Adds information about a toolbar
void wxToolBarCustomisationManager::Add(wxToolBarCustomisationInfo* info)
{
    m_infos.Append(info);
}

/// Finds information about a toolbar
wxToolBarCustomisationInfo* wxToolBarCustomisationManager::Find(const wxString& name) const
{
    int i;
    for (i = 0; i < GetCount(); i++)
    {
        wxToolBarCustomisationInfo* item = (wxToolBarCustomisationInfo*) m_infos.Item(i)->GetData();
        if (item->GetName() == name)
            return item;
    }
    return NULL;
}

/// Finds the nth info for the given name
int wxToolBarCustomisationManager::FindIndex(const wxString& name) const
{
    int i;
    for (i = 0; i < GetCount(); i++)
    {
        wxToolBarCustomisationInfo* item = (wxToolBarCustomisationInfo*) m_infos.Item(i)->GetData();
        if (item->GetName() == name)
            return i;
    }
    return -1;
}


/// Gets the nth record
wxToolBarCustomisationInfo* wxToolBarCustomisationManager::GetNth(int n) const
{
    wxToolBarCustomisationInfo* item = (wxToolBarCustomisationInfo*) m_infos.Item(n)->GetData();
    return item;
}

/// Saves enabled status to config
bool wxToolBarCustomisationManager::Save(const wxString& path, wxConfigBase& config)
{
    int i;
    for (i = 0; i < GetCount(); i++)
    {
        wxToolBarCustomisationInfo* item = (wxToolBarCustomisationInfo*) m_infos.Item(i)->GetData();
        wxString thisPath = path;
        if (!thisPath.IsEmpty())
            thisPath += wxT("/");
        thisPath += item->GetName();

        item->Save(thisPath, config);
    }
    return true;
}

/// Load enabled status from config
bool wxToolBarCustomisationManager::Load(const wxString& path, wxConfigBase& config)
{
    int i;
    for (i = 0; i < GetCount(); i++)
    {
        wxToolBarCustomisationInfo* item = (wxToolBarCustomisationInfo*) m_infos.Item(i)->GetData();
        wxString thisPath = path;
        if (!thisPath.IsEmpty())
            thisPath += wxT("/");
        thisPath += item->GetName();

        item->Load(thisPath, config);
    }
    return true;
}

/*!
 * A toolbar that sends an event to itself when requesting customisation
 */

IMPLEMENT_CLASS(wxCustomisableToolBar, wxToolBar)

BEGIN_EVENT_TABLE(wxCustomisableToolBar, wxToolBar)
    EVT_RIGHT_DOWN(wxCustomisableToolBar::OnRightDown)
END_EVENT_TABLE()

wxMenu*  wxCustomisableToolBar::sm_menu = NULL;
long     wxCustomisableToolBar::sm_commandId = -1;

wxCustomisableToolBar::wxCustomisableToolBar(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style)
{
    //wxMessageBox(wxString::Format(wxT("wxID_CUSTOMIZE_TOOLBAR = %d"), wxID_CUSTOMIZE_TOOLBAR));
    Init();
    Create(parent, id, pos, sz, style);

#if 0 // def __WXMSW__
    int majorVersion, minorVersion;
    wxGetOsVersion(& majorVersion, & minorVersion);
    if (majorVersion >= 6)
    {
        SetBackgroundColour(GetBackgroundColour());
    }
#endif

}

wxCustomisableToolBar::~wxCustomisableToolBar()
{
    if (sm_menu)
        sm_menu->SetInvokingWindow(NULL);
    Disconnect(sm_commandId, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(wxCustomisableToolBar::OnCustomise));
}

bool wxCustomisableToolBar::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style)
{
    wxToolBar::Create(parent, id, pos, sz, style);

    //SetToolBitmapSize(HiDPI::Scale(wxSize(16,16), this));

    return true;
}

void wxCustomisableToolBar::Init()
{
    // m_menu = NULL;
    m_expandToFitParent = false;

    if (sm_commandId == -1)
        sm_commandId = wxID_ON_CUSTOMIZE;

    Connect(sm_commandId, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(wxCustomisableToolBar::OnCustomise));
}

void wxCustomisableToolBar::OnCustomise(wxCommandEvent& WXUNUSED(event))
{
    wxCommandEvent cmdEvent(wxEVT_COMMAND_MENU_SELECTED, wxID_CUSTOMIZE_TOOLBAR);
    cmdEvent.SetString(m_customisationName);

    GetEventHandler()->ProcessEvent(cmdEvent);
}

void wxCustomisableToolBar::OnRightDown(wxMouseEvent& WXUNUSED(event))
{
    if (!m_customisationName.IsEmpty())
    {
        if (!sm_menu)
        {
            sm_menu = new wxMenu;
            sm_menu->Append(sm_commandId, _("Customise..."));
        }

        wxPoint pt = wxGetMousePosition();
        wxPoint ptClient = ScreenToClient(pt);
        PopupMenu(sm_menu, ptClient);        
    }
}

void wxCustomisableToolBar::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    if (m_expandToFitParent)
    {
        wxWindow* parent = GetParent();
        wxSize sz = parent->GetClientSize();
        
        if (width != -1)
            width = sz.x;
    }

    wxToolBar::DoSetSize(x, y, width, height, sizeFlags);
}

void wxCustomisableToolBar::OnInternalIdle()
{
    wxToolBar::OnInternalIdle();
}

void wxCustomisableToolBar::CleanUpMenu()
{
    delete sm_menu;
    sm_menu = NULL;
}

wxSize wxCustomisableToolBar::DoGetBestSize() const
{
#ifdef __WXMAC__
    // Gives a better height than leaving it to the toolbar
    return ComputeBestSize();
#elif 0 // defined(__WXMSW__)
    // On 125% scaling on Windows in auto scale mode (no hidpi), any combox
    // controls can be created with a larger font even though the bitmaps haven't been scaled.
    wxSize maxSize = wxToolBar::DoGetBestSize();
    int toolbarMargin = 4;
    int controlMargin = 2;

    size_t i;
    for (i = 0; i < GetToolsCount(); i++)
    {
        wxToolBarToolBase* tool = (wxToolBarToolBase*) m_tools.Item(i)->GetData();
        if (tool->IsControl())
        {
            int y = tool->GetControl()->GetSize().y;
            if ((y + toolbarMargin + controlMargin) > maxSize.y)
                maxSize.y = y + toolbarMargin + controlMargin;
        }
    }

    return maxSize;
#elif defined(__WXMSW__)
    wxSize sz = wxToolBar::DoGetBestSize();
    return sz;
#else
    return wxToolBar::DoGetBestSize();
#endif
}

// must be called after all buttons have been created to finish toolbar
// initialisation
bool wxCustomisableToolBar::Realize()
{
    wxToolBar::Realize();

#ifdef __WXMSW__
    InvalidateBestSize();
#if 0
    SetInitialSize(GetBestSize());
    wxSize sz = GetSize();
    SetSize(sz.x, GetBestSize().y);
#endif
#endif

    return true;
}

wxSize wxCustomisableToolBar::ComputeBestSize() const
{
    // EXPERIMENTAL

#ifdef __WXMSW__
    int toolbarMargin = 4;
    int buttonMargin = 7;
    int controlMargin = 2;
    int separatorMargin = 8;
#elif defined(__WXMAC__)
    int toolbarMargin = 4;
    int buttonMargin = 7;
    int controlMargin = 2;
    int separatorMargin = 8;
#else // if defined(__WXGTK__)
    int toolbarMargin = 4;
    int buttonMargin = 7;
    int controlMargin = 2;
    int separatorMargin = 8;
#endif

    wxSize sz(toolbarMargin, GetSize().y);
    wxSize buttonSize(GetToolBitmapSize());
#if defined(__WXMAC__)
    sz.y = buttonSize.y + 13;
#endif

    int i;
    for (i = 0; i < (int) GetToolsCount(); i++)
    {
        wxToolBarToolBase* tool = (wxToolBarToolBase*) m_tools.Item(i)->GetData();
        if (tool->IsButton())
        {
            sz.x += buttonSize.x;
            sz.x += buttonMargin;
        }
        else if (tool->IsSeparator())
        {
            sz.x += separatorMargin;
        }
        else if (tool->IsControl())
        {
            sz.x += tool->GetControl()->GetSize().x;
            sz.x += controlMargin;
        }
    }
    return sz;
}


IMPLEMENT_CLASS(wxCustomisableAuiToolBar, wxAuiToolBar)

BEGIN_EVENT_TABLE(wxCustomisableAuiToolBar, wxAuiToolBar)
    EVT_AUITOOLBAR_RIGHT_CLICK(-1, wxCustomisableAuiToolBar::OnRightClick)
END_EVENT_TABLE()

wxMenu*  wxCustomisableAuiToolBar::sm_menu = NULL;
long     wxCustomisableAuiToolBar::sm_commandId = -1;

wxCustomisableAuiToolBar::wxCustomisableAuiToolBar(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style):
    wxAuiToolBar(parent, id, pos, sz, style)
{
    Init();

    //SetToolBitmapSize(HiDPI::Scale(wxSize(16,16), this));
}

wxCustomisableAuiToolBar::~wxCustomisableAuiToolBar()
{
    if (sm_menu)
        sm_menu->SetInvokingWindow(NULL);
    Disconnect(sm_commandId, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(wxCustomisableAuiToolBar::OnCustomise));
}

bool wxCustomisableAuiToolBar::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style)
{
    wxAuiToolBar::Create(parent, id, pos, sz, style);

    //SetToolBitmapSize(HiDPI::Scale(wxSize(16,16), this));

    return true;
}

void wxCustomisableAuiToolBar::AddTool(int tool_id,
                 const wxString& label,
                 const wxBitmap& bitmap,
                 const wxBitmap& disabled_bitmap,
                 wxItemKind kind,
                 const wxString& short_help_string,
                 const wxString& long_help_string)
{
    wxAuiToolBar::AddTool(tool_id, label, bitmap, disabled_bitmap, kind, short_help_string, long_help_string, NULL);
}

void wxCustomisableAuiToolBar::Init()
{
    UIUtilities::SetStandardWindowVariant(this);

    if (sm_commandId == -1)
        sm_commandId = wxID_ON_CUSTOMIZE;

    Connect(sm_commandId, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(wxCustomisableAuiToolBar::OnCustomise));
}

void wxCustomisableAuiToolBar::OnCustomise(wxCommandEvent& WXUNUSED(event))
{
    wxCommandEvent cmdEvent(wxEVT_COMMAND_MENU_SELECTED, wxID_CUSTOMIZE_TOOLBAR);
    cmdEvent.SetString(m_customisationName);

    GetEventHandler()->ProcessEvent(cmdEvent);
}

void wxCustomisableAuiToolBar::OnRightClick(wxAuiToolBarEvent& WXUNUSED(event))
{
    if (!m_customisationName.IsEmpty())
    {
        if (!sm_menu)
        {
            sm_menu = new wxMenu;
            sm_menu->Append(sm_commandId, _("Customise..."));
        }

        wxPoint pt = wxGetMousePosition();
        wxPoint ptClient = ScreenToClient(pt);
        PopupMenu(sm_menu, ptClient);        
    }
}

void wxCustomisableAuiToolBar::CleanUpMenu()
{
    delete sm_menu;
    sm_menu = NULL;
}

wxSize wxCustomisableAuiToolBar::ComputeBestSize() const
{
    // EXPERIMENTAL
#if 1
    return GetMinSize();
#else

#ifdef __WXMSW__
    int toolbarMargin = 4;
    int buttonMargin = 7;
    int controlMargin = 2;
    int separatorMargin = 8;
#elif defined(__WXMAC__)
    int toolbarMargin = 4;
    int buttonMargin = 7;
    int controlMargin = 2;
    int separatorMargin = 8;
#else // if defined(__WXGTK__)
    int toolbarMargin = 4;
    int buttonMargin = 7;
    int controlMargin = 2;
    int separatorMargin = 8;
#endif

    wxSize sz(toolbarMargin, GetSize().y);
    wxSize buttonSize(GetToolBitmapSize());
#if defined(__WXMAC__)
    sz.y = buttonSize.y + 13;
#endif

    int i;
    for (i = 0; i < (int) GetToolsCount(); i++)
    {
        wxToolBarToolBase* tool = (wxToolBarToolBase*) m_tools.Item(i)->GetData();
        if (tool->IsButton())
        {
            sz.x += buttonSize.x;
            sz.x += buttonMargin;
        }
        else if (tool->IsSeparator())
        {
            sz.x += separatorMargin;
        }
        else if (tool->IsControl())
        {
            sz.x += tool->GetControl()->GetSize().x;
            sz.x += controlMargin;
        }
    }
    return sz;
#endif
}

// A module to clean up the custom toolbar menu

class wxCustomisableToolBarModule: public wxModule
{
DECLARE_DYNAMIC_CLASS(wxCustomisableToolBarModule)
public:
    wxCustomisableToolBarModule() {}
    bool OnInit() { return true; };
    void OnExit() { wxCustomisableToolBar::CleanUpMenu(); wxCustomisableAuiToolBar::CleanUpMenu(); }
};

IMPLEMENT_DYNAMIC_CLASS(wxCustomisableToolBarModule, wxModule)

