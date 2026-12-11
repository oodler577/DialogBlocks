/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxybooks.cpp
// Purpose:     Book proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxybooks.cpp,v 1.17 2007/12/21 08:40:44 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/listbook.h"
#include "wx/choicebk.h"
#include "wx/xrc/xmlres.h"

#include "symbols.h"
#if wbUSE_TREEBOOK
#include "wx/treebook.h"
#endif
#if wbUSE_TOOLBOOK
#include "wx/toolbook.h"
#endif

#include "wx/xrc/xmlres.h"
#include "wx/xml/xml.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmimage.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxybooks.h"
#include "wbutils.h"
#include "wbxrcexporter.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "dialogblocks.h"

#include "wx/dynarray.h"

WX_DEFINE_USER_EXPORTED_ARRAY_SIZE_T(size_t, wbArrayTbkPageIndexes,
                                     class WXDLLIMPEXP_XRC);

#include "bitmaps/nobitmap.xpm"

IMPLEMENT_CLASS(wbBookCtrlProxy, wbControlProxy)

/// Adds the window to the parent sizer.
void wbBookCtrlProxy::AddToParentSizer()
{
#if wbUSE_AUI_SUPPORT
    AddAuiPane();
#endif

    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
    if (gridBagSizerParentProxy)
    {
        wxASSERT( gridBagSizerParentProxy->GetSizer() != NULL );

        int flag = GetSizerStyle();
        int border = GetSizerBorder();

        wxGBPosition pos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
        wxGBSpan span(GetPropertyLong(wxT("Span y")), GetPropertyLong(wxT("Span x")));
        ((wxGridBagSizer*) gridBagSizerParentProxy->GetSizer())->Add(m_window, pos, span, flag, border);
    }
    else
#endif
    if (sizerParentProxy)
    {
        wxASSERT( sizerParentProxy->GetSizer() != NULL );

        int option = GetSizerOption();
        int flag = GetSizerStyle();
        int border = GetSizerBorder();

        int index = sizerParentProxy->GetChildren().IndexOf(this);
        if ((index < (int) (sizerParentProxy->GetChildren().GetCount() - 1)) &&
            ((int)sizerParentProxy->GetSizer()->GetChildren().GetCount() > index))
        {
#if !wxCHECK_VERSION(2,5,2)
            if (m_notebookSizer)
                sizerParentProxy->GetSizer()->Insert(index, m_notebookSizer, option, flag, border);
            else
#endif
                sizerParentProxy->GetSizer()->Insert(index, m_window, option, flag, border);
        }
        else
        {
#if !wxCHECK_VERSION(2,5,2)
            if (m_notebookSizer)
                sizerParentProxy->GetSizer()->Add(m_notebookSizer, option, flag, border);
            else
#endif
                sizerParentProxy->GetSizer()->Add(m_window, option, flag, border);
        }
    }
}

/// Returns all the image filenames referenced by this object.
void wbBookCtrlProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
    if (imageType & wbIMAGE_ICON)
    {
        // Create child elements if we have any
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child)
            {
                wxString bitmapFilename = child->GetPropertyString(wxT("Tab icon"));
                wbAddNonDuplicateString(filenames, bitmapFilename);
            }
            node = node->GetNext();
        }
    }
}

/// Allows special processing for removing the child's window from this parent window.
/// The preference is for the child window not to be deleted, but if it must
/// be deleted, the function will return true. Should return false if the window
/// was not deleted.
bool wbBookCtrlProxy::OnRemoveChildWindowFromParent(wbProxy* childProxy)
{
    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(m_window);
    wbWindowProxy* childWindowProxy = wxDynamicCast(childProxy, wbWindowProxy);
    if (notebook && childWindowProxy && childWindowProxy->GetWindow())
    {
        size_t i;
        int len = notebook->GetPageCount();
        for (i = 0; i < (size_t) len; i++)
        {
            if (notebook->GetPage(i) == childWindowProxy->GetWindow())
            {
                notebook->RemovePage(i);
                return false;
            }
        }
    }
    return false;
}

/// Reinitialise the children
void wbBookCtrlProxy::Reinitialise(bool inEditor, bool createWindows)
{
    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(m_window);
    if (notebook)
    {
        // Remove and re-add pages
        // WARNING: RemovePage doesn't delete the window.
        size_t i;
        int len = notebook->GetPageCount();
        for (i = 0; i < (size_t) len; i++)
            notebook->RemovePage(0);
    }

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            // Add dynamic property in case it's missing.
            AddTabLabelProperty(child);
            
            if (notebook && !child->GetWindow() && createWindows)
                child->CreateElements(inEditor);
            wxWindow* childWindow = (wxWindow*) child->GetWindow();
            if (notebook && childWindow)
            {
                wxString tabName = ExtractLabel(child->GetPropertyString(wxT("Tab label")));
                if (!tabName)
                    tabName = wxT("Tab");
                notebook->AddPage(childWindow, tabName);
            }
        }
        node = node->GetNext();
    }
    
    CreateImageList();
    SetPageIcons();
}

/// Destroys window/sizer pointers for all children of this proxy.
bool wbBookCtrlProxy::DestroyElements()
{
#if wxCHECK_VERSION(2,9,0)
    // TODO: in 2.9, we get an assert unless all event handlers were popped.
    // We could pop them all recursively, or we could remove the pages before
    // recursively deleting.
    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(m_window);
    if (notebook)
    {
        size_t i;
        int len = notebook->GetPageCount();
        for (i = 0; i < (size_t) len; i++)
        {
            notebook->RemovePage(0);
        }
    }
    wbWindowProxy::DestroyElements();
#else
    // Overridden so only the property sheet is destroyed,
    // since it implicitly deletes the pages.
    DestroyElement();
    ResetElements();
#endif
    return true;
}


/// Allows a proxy class to take action after
/// addition of a child
void wbBookCtrlProxy::OnAddChild(wbProxy* proxy)
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows a proxy class to take action after
/// removal of a child
void wbBookCtrlProxy::OnRemoveChild(wbProxy* proxy, int flags)
{
    wbProxy::OnRemoveChild(proxy, flags);

    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbBookCtrlProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows a proxy class to take action after
/// a child has been shown in the editor
void wbBookCtrlProxy::OnShowChild(wbProxy* proxy)
{
    wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
    if (!windowProxy)
        return;

    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(m_window);
    if (!notebook)
        return;

    wxWindow* oldFocus = wxWindow::FindFocus();

    int i = 0;
    for (i = 0; i < (int) notebook->GetPageCount(); i++)
    {
        // wxGTK can set the focus to the page so avoid doing this unless necessary
        if ((notebook->GetPage(i) == windowProxy->GetWindow()) && (notebook->GetSelection() != i))
        {
            notebook->SetSelection(i);

            if (oldFocus && oldFocus == (wxWindow*) pmGetProjectManager().GetTreeCtrl())
                oldFocus->SetFocus();

            return;
        }
    }

#if 0
    int index = GetChildren().IndexOf(proxy);
    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(m_window);
    if (notebook && index != wxNOT_FOUND && index < (int) notebook->GetPageCount())
    {

        notebook->SetSelection(index);

        if (oldFocus && oldFocus == (wxWindow*) pmGetProjectManager().GetTreeCtrl())
            oldFocus->SetFocus();
    }
#endif
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbBookCtrlProxy::DoLayout()
{
    wbWindowProxy::DoLayout();

    // It seems that this is not necessary, and removing it
    // removes the bug of the notebook resizing too small when
    // the parent is trying to set its size.
#if 0
    if (GetWindow())
    {
        wxSize specifiedSizeRaw = GetSize(false); // no unit conversion
        wxSize specifiedSize = GetSize(); // unit conversion

        wxSize actualSize(GetWindow()->GetSize());
        wxSize szBest(GetWindow()->GetBestSize());
        
        wxSize sz;
        if (specifiedSizeRaw == wxSize(-1, -1))
            sz = szBest;
        else
            sz = specifiedSize;

        // 3rd possibility: size is determined by parent sizer
        // rather than by absolute size or page size.
        // Not dealing with this at present.

        // If the size is the same, it may not trigger layout
        if (sz == actualSize)
        {
            wxSizeEvent event(sz, GetWindow()->GetId());
            GetWindow()->GetEventHandler()->ProcessEvent(event);
        }
        else
            GetWindow()->SetSize(sz);
    }
#endif
}

/// Removes the Tab label property from a child if
/// necessary.
void wbBookCtrlProxy::RemoveTabLabelProperty(wbProxy* child)
{
    wbProperty* property = NULL;
    if ((property = child->GetProperties().FindProperty(wxT("Tab label"))))
    {
        child->GetProperties().RemoveProperty(property);
    }
}

/// Adds the Tab label property to a child if
/// necessary.
void wbBookCtrlProxy::AddTabLabelProperty(wbProxy* child)
{
    wbProperty* prop = child->GetProperties().FindProperty(wxT("Tab label"));
    if (!prop || !prop->IsShown())
    {
        child->GetProperties().AddProperty(
            new wbProperty(
            _("The book control tab label."),
            wxVariant(wxT("Tab"), wxT("Tab label"))),
            wxT("Member variable name")); // Insert after this property
    }
    prop = child->GetProperties().FindProperty(wxT("Tab icon"));
    if (!prop || !prop->IsShown())
    {
        child->GetProperties().AddProperty(
            new wbProperty(
            _("The book control tab icon."),
            wxVariant(wxT(""), wxT("Tab icon")), wxT("image")),
            wxT("Tab label")); // Insert after this property
    }
}

/// Generate C++ code for this element.
wxString wbBookCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString targetVersion = GetTargetVersion();

    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetWindowStylesString(GetTargetVersion(), wxT("window-style"));
    if (styleList.IsEmpty())
        styleList = wxT("0");

#if 0
	// Replace some wxNB_ styles with wxBK_ styles if 2.7 or above
    if (!targetVersion.IsEmpty() && wbVersionGe(targetVersion, wxT("2.7.0")))
	{
		styleList.Replace(wxT("wxNB_LEFT"), wxT("wxBK_LEFT"));
		styleList.Replace(wxT("wxNB_RIGHT"), wxT("wxBK_RIGHT"));
		styleList.Replace(wxT("wxNB_TOP"), wxT("wxBK_TOP"));
		styleList.Replace(wxT("wxNB_BOTTOM"), wxT("wxBK_BOTTOM"));
		styleList.Replace(wxT("wxNB_DEFAULT"), wxT("wxBK_DEFAULT"));

		styleList.Replace(wxT("wxLB_LEFT"), wxT("wxBK_LEFT"));
		styleList.Replace(wxT("wxLB_RIGHT"), wxT("wxBK_RIGHT"));
		styleList.Replace(wxT("wxLB_TOP"), wxT("wxBK_TOP"));
		styleList.Replace(wxT("wxLB_BOTTOM"), wxT("wxBK_BOTTOM"));
		styleList.Replace(wxT("wxLB_DEFAULT"), wxT("wxBK_DEFAULT"));

		styleList.Replace(wxT("wxCHB_LEFT"), wxT("wxBK_LEFT"));
		styleList.Replace(wxT("wxCHB_RIGHT"), wxT("wxBK_RIGHT"));
		styleList.Replace(wxT("wxCHB_TOP"), wxT("wxBK_TOP"));
		styleList.Replace(wxT("wxCHB_BOTTOM"), wxT("wxBK_BOTTOM"));
		styleList.Replace(wxT("wxCHB_DEFAULT"), wxT("wxBK_DEFAULT"));
	}
#endif
    
	wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateHiding(thisVariable);

    // Generate the wxImageList if necessary
    if (GenerateImageList(str, parentVariable))
    {
        str << wxT("\t") << thisVariable << wxT("->AssignImageList(") << thisVariable << wxT("ImageList);\n");
    }

    if (!IsIndependent())
    {
        str << GenerateCPPCodeHelpText(false);
        str << GenerateColourSetting(thisVariable);

        wbAddBlankLine(str);

        str << GenerateCPPChildren(thisVariable, codeStyle);
    }

    if (codeStyle & wbCODE_SIZER)
    {
        str << GenerateCPPCodeAddToParent();
    }
    wbAddBlankLine(str);

    return str;
}

/// Helper for C++ generation
wxString wbBookCtrlProxy::GenerateCPPChildren(const wxString& parentVariable, int codeStyle)
{
    wxString str;
    // Create child elements if we have any
    int iconId = 0;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            str << child->GenerateCPPCodeRecursively(codeStyle);

            str << child->GeneratePlatformConditionStart(false);

            wxString tabName = child->GetPropertyString(wxT("Tab label"));
            wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
            if (!tabIcon.IsEmpty())
            {
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName)  << wxT(", false, ") << iconId << wxT(");\n");
                iconId ++;
            }
            else
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName)  << wxT(");\n");

            str << child->GeneratePlatformConditionEnd(false);
            wbAddBlankLine(str);
        }
        node = node->GetNext();
    }

    return str;
}


/// Generate the contents of CreateControls()
wxString wbBookCtrlProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    if (codeStyle & wbCODE_XRC)
    {
        str << wbControlProxy::GenerateCPPCreateControls(codeStyle);
    }
    else
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_CODE);
        
        wxString className = GetPropertyString(wxT("Class"));
        wxString windowKind = GetWindowKind();
        wxString idName = GetPropertyString(_T("Id name"));
        
        if (GetChildren().GetCount() > 0)
            str << wxT("\t") << className << wxT("* ") << GetIdentifier() << wxT(" = this;\n\n");
        
#if wbUSE_AUI_SUPPORT
        str << GenerateCPPCodeInitAui();
#endif
        
        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
        
        str << GenerateCPPChildren(wxT("this"), codeStyle);
        
#if wbUSE_AUI_SUPPORT
        str << GenerateCPPCodeUpdateAui();
#endif
    }
    
    return str;
}

/// Gets all the icon filenames for this notebook, returning
/// the number of icons found.
int wbBookCtrlProxy::FindAllPageIcons(wxArrayString& icons, wxList& pages)
{
    int iconsFound = 0;

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child /* && child->GetWindow() */)
        {
            wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
            if (tabIcon.IsEmpty())
            {
                icons.Add(wxT(""));
                pages.Append(child);
            }
            else
            {
                icons.Add(tabIcon);
                pages.Append(child);
                iconsFound ++;
            }
        }
        node = node->GetNext();
    }
    return iconsFound;
}

wxSize wbBookCtrlProxy::FindPageIconSize()
{
    wxArrayString icons;
    wxList pages;
    int n = FindAllPageIcons(icons, pages);
    wxUnusedVar(n);

    return FindPageIconSize(icons);
}

wxSize wbBookCtrlProxy::FindPageIconSize(const wxArrayString& icons)
{
    int iconWidth = 16;
    int iconHeight = 16;

    if (icons.GetCount() > 0 && GetPertinentProxy() && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
    {
        // Use the first icon to guess the width and height for the wxImageList
        wxString folder = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder();
        wxString imageFile = icons[0];
        if (!wxIsAbsolutePath(imageFile))
            imageFile = folder + wxFILE_SEP_PATH + imageFile;
        
        if (wxFileExists(imageFile))
        {
            wxLogNull logNull;
            wxImage image(imageFile, wxBITMAP_TYPE_ANY);
            if (image.Ok())
            {
                iconWidth = image.GetWidth();
                iconHeight = image.GetHeight();

                if (iconWidth == 16 && iconHeight < 16)
                    iconHeight = 16;
            }
        }
    }
    return wxSize(iconWidth, iconHeight);
}

/// Generates the image list, return true if one was 'created'
bool wbBookCtrlProxy::GenerateImageList(wxString& str, const wxString& parentVariable)
{
    wxArrayString icons;
    wxList pages;
    int n = FindAllPageIcons(icons, pages);

    int iconWidth = 16;
    int iconHeight = 16;

    if (n > 0 && GetPertinentProxy()->GetDocument()->GetProject())
    {

        // Use the first icon to guess the width and height for the wxImageList
        wxString folder = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder();
        wxString imageFile = icons[0];
        if (!wxIsAbsolutePath(imageFile))
            imageFile = folder + wxFILE_SEP_PATH + imageFile;
        
        if (wxFileExists(imageFile))
        {
            wxLogNull logNull;
            wxImage image(imageFile, wxBITMAP_TYPE_ANY);
            if (image.Ok())
            {
                iconWidth = image.GetWidth();
                iconHeight = image.GetHeight();

                if (iconWidth == 16 && iconHeight < 16)
                    iconHeight = 16;
            }
        }

        wxString thisVariable = GetIdentifierOrMember();
        str << wxT("\twxImageList* ") << thisVariable << wxT("ImageList = new wxImageList(") << iconWidth << wxT(", ") << iconHeight << wxT(", true, ") << n << wxT(");\n");
        str << wxT("\t{\n");

        size_t i;
        for (i = 0; i < icons.GetCount(); i++)
        {
            wxString filename(icons[i]);
            //wbWindowProxy* windowProxy = (wbWindowProxy*) pages[i];

            wbWindowProxy* bitmapSource = this;

            if (!filename.IsEmpty())
            {
                str << wxT("\t\twxIcon ") << thisVariable << wxT("Icon") << i << wxT("(") << GenerateBitmapAssignment(filename, bitmapSource, false) << wxT(");\n");
                str << wxT("\t\t") << thisVariable << wxT("ImageList->Add(") << thisVariable << wxT("Icon") << i << wxT(");\n");
            }
        }

        str << wxT("\t}\n");
        return true;
    }
    else
        return false;    
}

/// Creates the image list, return true if one was created
bool wbBookCtrlProxy::CreateImageList()
{
    wxArrayString icons;
    wxList pages;
    int n = FindAllPageIcons(icons, pages);
    wxSize iconSize = FindPageIconSize(icons);

    if (n > 0)
    {
        if (m_imageList)
        {
            m_imageList->RemoveAll();
        }
        else
        {
            m_imageList = new wxImageList(iconSize.x, iconSize.y, true, n);
        }
        size_t i;
        for (i = 0; i < icons.GetCount(); i++)
        {
            wxString filename(icons[i]);
            if (!filename.IsEmpty())
            {
                wxIcon icon;
                if (!LoadIconOrResource(icon, filename))
                    icon = wxIcon(nobitmap_xpm);
                m_imageList->Add(icon);
            }
            else
            {
#if wbUSE_TOOLBOOK
                if (m_window && m_window->IsKindOf(CLASSINFO(wxToolbook)))
                {
                    wxIcon icon(nobitmap_xpm);
                    m_imageList->Add(icon);
                }
#endif
            }
        }

        if (m_window)
        {
            ((wxBookCtrlBase*) m_window)->SetImageList(m_imageList);
        }

        return true;

    }
    else if (m_imageList)
    {
        if (m_window)
        {
            ((wxBookCtrlBase*) m_window)->SetImageList(NULL);
        }
        delete m_imageList;
        m_imageList = NULL;
        return false;
    }
    return false;
}

/// Sets the page icons
bool wbBookCtrlProxy::SetPageIcons()
{
    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(m_window);
    if (!notebook)
        return false;

    wxArrayString icons;
    wxList pages;
    int n = FindAllPageIcons(icons, pages);
    if (n > 0)
    {
        int i = 0;
        int page = 0;
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child && child->GetWindow())
            {
                wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
                if (!tabIcon.IsEmpty())
                {
                    notebook->SetPageImage(page, i);
                    i ++;
                }
                page ++;
            }
            node = node->GetNext();
        }
        return true;
    }
    else
        return false;    
}

/// Make an English description of the control or sizer.
wxString wbBookCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));

    wxString str;

    str << wxT("This ") << className;
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height.");
    else
        str << wxT(" height=") << height << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

/// Get the window styles using CombineStylesString
wxString wbBookCtrlProxy::GetWindowStylesString(const wxString& targetVersion, const wxString& styleTag)
{
    wxString styleList = wbProxy::GetWindowStylesString(targetVersion, styleTag);

    // Replace some wxNB_ styles with wxBK_ styles if 2.7 or above
    if (!targetVersion.IsEmpty() && wbVersionGe(targetVersion, wxT("2.7.0")))
	{
		styleList.Replace(wxT("wxNB_LEFT"), wxT("wxBK_LEFT"));
		styleList.Replace(wxT("wxNB_RIGHT"), wxT("wxBK_RIGHT"));
		styleList.Replace(wxT("wxNB_TOP"), wxT("wxBK_TOP"));
		styleList.Replace(wxT("wxNB_BOTTOM"), wxT("wxBK_BOTTOM"));
		styleList.Replace(wxT("wxNB_DEFAULT"), wxT("wxBK_DEFAULT"));

		styleList.Replace(wxT("wxLB_LEFT"), wxT("wxBK_LEFT"));
		styleList.Replace(wxT("wxLB_RIGHT"), wxT("wxBK_RIGHT"));
		styleList.Replace(wxT("wxLB_TOP"), wxT("wxBK_TOP"));
		styleList.Replace(wxT("wxLB_BOTTOM"), wxT("wxBK_BOTTOM"));
		styleList.Replace(wxT("wxLB_DEFAULT"), wxT("wxBK_DEFAULT"));

		styleList.Replace(wxT("wxCHB_LEFT"), wxT("wxBK_LEFT"));
		styleList.Replace(wxT("wxCHB_RIGHT"), wxT("wxBK_RIGHT"));
		styleList.Replace(wxT("wxCHB_TOP"), wxT("wxBK_TOP"));
		styleList.Replace(wxT("wxCHB_BOTTOM"), wxT("wxBK_BOTTOM"));
		styleList.Replace(wxT("wxCHB_DEFAULT"), wxT("wxBK_DEFAULT"));
	}
    return styleList;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbBookCtrlProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbControlProxy::IntegrityCheck(errors);

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorBadChildCount))
    {
        if (GetChildren().GetCount() == 0)
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorBadChildCount, this);
            wxString text(_("There should be at least one child in a book control."));
            inst.SetExtraDescription(text);
            errors.Add(inst);
        }
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorMisplacedSizer))
    {
        int sizerCount = 0;
        size_t i;
        for (i = 0; i < GetChildCount(); i++)
        {
            wbSizerProxy* sizerProxy = wxDynamicCast(GetChild(i), wbSizerProxy);
            if (sizerProxy)
                sizerCount ++;
        }
        if (sizerCount > 0)
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorMisplacedSizer, this);
            wxString text(_("Book controls do their own child layout."));
            inst.SetExtraDescription(text);
            errors.Add(inst);
        }
    }
}
#endif


IMPLEMENT_DYNAMIC_CLASS(wbNotebookProxy, wbBookCtrlProxy)

/// Destroys the sizer.
bool wbNotebookProxy::DestroyElement()
{
    if (m_window)
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
        if (dialogDoc)
        {
            wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
            if (view && view->GetDialogScrolledWindow()->GetDialogPanel() == m_window)
            {
                view->GetDialogScrolledWindow()->SetDialogPanel(NULL);
            }
        }

#if wbUSE_AUI_SUPPORT
        if (IsAuiChild())
            RemoveAuiPane();
#endif
        
        // bool inEditor = m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler));
        wbSizerProxy* parentSizerProxy = wxDynamicCast(m_parent, wbSizerProxy);

        if (parentSizerProxy && parentSizerProxy->GetSizer())
        {
#if !wxCHECK_VERSION(2,5,2)
            if (m_notebookSizer)
                parentSizerProxy->GetSizer()->Remove(m_notebookSizer);
            else
#endif
                parentSizerProxy->GetSizer()->Detach(m_window);
        }
        PopMouseHandler();
        wxWindow* win = m_window;

        bool alreadyDestroyed = false;

        // Before the window is actually destroyed, remove
        // it from e.g. a wxNotebook or wxToolBar parent.
        if (GetParent())
            alreadyDestroyed = GetParent()->OnRemoveChildWindowFromParent(GetPertinentProxy());

        m_window = NULL;

        if (!alreadyDestroyed)
            win->Destroy();

#if 0
        m_window = NULL;

        wbBookCtrlProxy* parentNotebookProxy = wxDynamicCast(m_parent, wbBookCtrlProxy);
        if (parentNotebookProxy && parentNotebookProxy->GetWindow() && parentNotebookProxy->GetWindow()->IsShown())
        {
            parentNotebookProxy->Reinitialise(inEditor, false); // don't create windows on demand
        }

        win->Destroy();
#endif
    }
    if (m_imageList)
    {
        delete m_imageList;
        m_imageList = NULL;
    }
    return true;
}

/// Creates the element.
bool wbNotebookProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

#if !wxCHECK_VERSION(2,5,2)
    m_notebookSizer = NULL;
#endif
    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxNotebook* notebook = new wxNotebook(parent, -1, pt, sz, style
#ifdef __WXMSW__
            // Works around a loop bug in Windows: hangs when Ctrl-Tabbing
            |wxTAB_TRAVERSAL
#endif
            );
        m_window = notebook;
        HideIfNecessary(inEditor, m_window);

#if !wxCHECK_VERSION(2,5,2)
        bool useNotebookSizer = GetPropertyBool(wxT("Notebook sizer"));
        if (useNotebookSizer)
        {
            m_notebookSizer = new wxNotebookSizer(notebook);
        }
#endif

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds the window to the parent sizer.
void wbNotebookProxy::AddToParentSizer()
{
#if wbUSE_AUI_SUPPORT
    AddAuiPane();
#endif

    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
    if (gridBagSizerParentProxy)
    {
        wxASSERT( gridBagSizerParentProxy->GetSizer() != NULL );

        int flag = GetSizerStyle();
        int border = GetSizerBorder();

        wxGBPosition pos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
        wxGBSpan span(GetPropertyLong(wxT("Span y")), GetPropertyLong(wxT("Span x")));
        ((wxGridBagSizer*) gridBagSizerParentProxy->GetSizer())->Add(m_window, pos, span, flag, border);
    }
    else
#endif
    if (sizerParentProxy)
    {
        wxASSERT( sizerParentProxy->GetSizer() != NULL );

        int option = GetSizerOption();
        int flag = GetSizerStyle();
        int border = GetSizerBorder();

        int index = sizerParentProxy->GetChildren().IndexOf(this);
        if ((index < (int) (sizerParentProxy->GetChildren().GetCount() - 1)) &&
            ((int)sizerParentProxy->GetSizer()->GetChildren().GetCount() > index))
        {
#if !wxCHECK_VERSION(2,5,2)
            if (m_notebookSizer)
                sizerParentProxy->GetSizer()->Insert(index, m_notebookSizer, option, flag, border);
            else
#endif
                sizerParentProxy->GetSizer()->Insert(index, m_window, option, flag, border);
        }
        else
        {
#if !wxCHECK_VERSION(2,5,2)
            if (m_notebookSizer)
                sizerParentProxy->GetSizer()->Add(m_notebookSizer, option, flag, border);
            else
#endif
                sizerParentProxy->GetSizer()->Add(m_window, option, flag, border);
        }
    }
}

/// Find the sizer item for this element.
wxSizerItem* wbNotebookProxy::FindSizerItem()
{
#if !wxCHECK_VERSION(2,5,2)
    bool useNotebookSizer = GetPropertyBool(wxT("Notebook sizer"));
    if (useNotebookSizer && m_notebookSizer)
    {
        wbSizerProxy* sizerProxy = wxDynamicCast(GetParent(), wbSizerProxy);
        // wbWindowProxy* thisWindowProxy = wxDynamicCast(this, wbWindowProxy);
        if (sizerProxy && sizerProxy->GetSizer())
        {
#if wxCHECK_VERSION(2, 5, 0)
            wxSizerItemList& children = sizerProxy->GetSizer()->GetChildren();
            wxSizerItemList::Node* node = children.GetFirst();
#else
            wxList& children = sizerProxy->GetSizer()->GetChildren();
            wxObjectList::compatibility_iterator node = children.GetFirst();
#endif
            while (node)
            {
                wxSizerItem* item = (wxSizerItem*) node->GetData();
                if (item->GetSizer() == m_notebookSizer)
                    return item;
                
                node = node->GetNext();
            }
        }
    }
    else
#endif
        return wbProxy::FindSizerItem();

    return NULL;
}

/// Adds properties.
void wbNotebookProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_NOTEBOOK"), -1, wxT("wxNotebook"));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to create a wxNotebookSizer for this notebook control, if you wish the notebook to reflect the maximum page size. If checked, you must provide sizers for your child pages, or the layout will not work. This setting is not necessary in wxWidgets 2.5.2 and above."),
        wxVariant((bool) false, wxT("Notebook sizer")),
        wxT("") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies default tab placement (usually the same as wxNB_TOP)."),
            wxVariant((bool) true, wxT("wxNB_DEFAULT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxNB_DEFAULT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the top of the notebook."),
            wxVariant((bool) false, wxT("wxNB_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxNB_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the bottom of the notebook. This style is not supported under Windows XP."),
            wxVariant((bool) false, wxT("wxNB_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxNB_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the left of the notebook. This style is not supported under Windows XP."),
            wxVariant((bool) false, wxT("wxNB_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxNB_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the right of the notebook. This style is not supported under Windows XP."),
            wxVariant((bool) false, wxT("wxNB_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxNB_RIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("All tabs will have same width. Windows only."),
            wxVariant((bool) false, wxT("wxNB_FIXEDWIDTH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxNB_FIXEDWIDTH));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Check to allow several rows of tabs. Windows only."),
            wxVariant((bool) false, wxT("wxNB_MULTILINE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxNB_MULTILINE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Check to display pages using a solid colour on Windows XP."),
            wxVariant((bool) false, wxT("wxNB_NOPAGETHEME")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxNB_NOPAGETHEME));

        // No longer relevant
#if 0
        GetProperties().AddProperty(
            new wbProperty(
            _("Check to use a flat, property sheet style under Windows CE."),
            wxVariant((bool) false, wxT("wxNB_FLAT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxNB_FLAT));
#endif
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

#if !wxCHECK_VERSION(2,5,3)
    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(200, wbTO_DIALOG, parent), false);
#endif
//    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
}

/// Called when the user has changed a property.
wbApplyValue wbNotebookProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbBookCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

#if !wxCHECK_VERSION(2,5,2)
    if (prop->GetName() == wxT("Notebook sizer"))
    {
        if (recreate && IsVisibleForPlatform())
            GetPertinentProxy()->RecreateElementHierarchy();
    }
#endif

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbNotebookProxy::GenerateCPPCode(int codeStyle)
{
    wxString targetVersion = GetTargetVersion();
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetWindowStylesString(GetTargetVersion(), wxT("window-style"));
    if (styleList.IsEmpty())
        styleList = wxT("0");

#if 0
	// Replace some wxNB_ styles with wxBK_ styles if 2.7 or above
    if (!targetVersion.IsEmpty() && wbVersionGe(targetVersion, wxT("2.7.0")))
	{
		styleList.Replace(wxT("wxNB_LEFT"), wxT("wxBK_LEFT"));
		styleList.Replace(wxT("wxNB_RIGHT"), wxT("wxBK_RIGHT"));
		styleList.Replace(wxT("wxNB_TOP"), wxT("wxBK_TOP"));
		styleList.Replace(wxT("wxNB_BOTTOM"), wxT("wxBK_BOTTOM"));
		styleList.Replace(wxT("wxNB_DEFAULT"), wxT("wxBK_DEFAULT"));
	}
#endif

    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    bool useSizer = GetPropertyBool(wxT("Notebook sizer"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateHiding(thisVariable);

    if (useSizer && !targetVersion.IsEmpty() && wbVersionGe(wxT("2.5.1"), targetVersion))
    {
        str << wxT("#if !wxCHECK_VERSION(2,5,2)\n");
        str << wxT("\twxNotebookSizer* ") << thisVariable << wxT("Sizer = new wxNotebookSizer(") << thisVariable << wxT(");\n");
        str << wxT("#endif\n");
    }

    // Generate the wxImageList if necessary
    if (GenerateImageList(str, parentVariable))
    {
        str << wxT("\t") << thisVariable << wxT("->AssignImageList(") << thisVariable << wxT("ImageList);\n");
    }

    if (!IsIndependent())
    {
        str << GenerateCPPCodeHelpText(false);
        str << GenerateColourSetting(thisVariable);
        
        wbAddBlankLine(str);
        
        str << GenerateCPPChildren(thisVariable, codeStyle);
    }

    if (codeStyle & wbCODE_SIZER)
    {
        wxString targetVersion = GetTargetVersion();
        if (useSizer && !targetVersion.IsEmpty() && wbVersionGe(wxT("2.5.1"), targetVersion))
        {
            str << wxT("#if !wxCHECK_VERSION(2,5,2)\n");

            // Use the sizer, not the window
            wxString varName(thisVariable + wxT("Sizer"));
            str << GenerateCPPCodeAddToParent(varName);
            str << wxT("#else\n");
            str << GenerateCPPCodeAddToParent();
            str << wxT("#endif\n");
        }
        else
            str << GenerateCPPCodeAddToParent();
    }
    wbAddBlankLine(str);

    return str;
}

/// Helper for C++ generation
wxString wbNotebookProxy::GenerateCPPChildren(const wxString& parentVariable, int codeStyle)
{
    wxString str;

    // Create child elements if we have any
    int iconId = 0;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            str << child->GenerateCPPCodeRecursively(codeStyle);

            str << child->GeneratePlatformConditionStart(false);

            wxString tabName = child->GetPropertyString(wxT("Tab label"));
            wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
            if (!tabIcon.IsEmpty())
            {
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName)  << wxT(", false, ") << iconId << wxT(");\n");
                iconId ++;
            }
            else
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName)  << wxT(");\n");

            str << child->GeneratePlatformConditionEnd(false);
            wbAddBlankLine(str);
        }
        node = node->GetNext();
    }
    return str;
}

void wbNotebookProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGED,
        wxT("wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGED"),
        wxT("EVT_NOTEBOOK_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page changes."));

    infos->AddInfo(
        wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGING,
        wxT("wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGING"),
        wxT("EVT_NOTEBOOK_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to change. You can veto the page change by calling Veto()."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbListbookProxy, wbBookCtrlProxy)

/// Creates the element.
bool wbListbookProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxListbook* notebook = new wxListbook(parent, -1, pt, sz, style
#ifdef __WXMSW__
            // Works around a loop bug in Windows: hangs when Ctrl-Tabbing
            |wxTAB_TRAVERSAL
#endif
            );
        m_window = notebook;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbListbookProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_LISTBOOK"), -1, wxT("wxListbook"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Use default controller placement (top on Mac, left on other platforms)."),
            wxVariant((bool) true, wxT("wxLB_DEFAULT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbook-tab-placement"), // exclusivity group name
            wxLB_DEFAULT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the top of the listbook."),
            wxVariant((bool) false, wxT("wxLB_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbook-tab-placement"), // exclusivity group name
            wxLB_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the bottom of the listbook."),
            wxVariant((bool) false, wxT("wxLB_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbook-tab-placement"), // exclusivity group name
            wxLB_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the left of the notebook."),
            wxVariant((bool) false, wxT("wxLB_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbook-tab-placement"), // exclusivity group name
            wxLB_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the right of the notebook."),
            wxVariant((bool) false, wxT("wxLB_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbook-tab-placement"), // exclusivity group name
            wxLB_RIGHT));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

#if !wxCHECK_VERSION(2,5,3)
    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(200, wbTO_DIALOG, parent), false);
#endif
//    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
}

void wbListbookProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_LISTBOOK_PAGE_CHANGED,
        wxT("wxEVT_COMMAND_LISTBOOK_PAGE_CHANGED"),
        wxT("EVT_LISTBOOK_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxListbookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page changes."));

    infos->AddInfo(
        wxEVT_COMMAND_LISTBOOK_PAGE_CHANGING,
        wxT("wxEVT_COMMAND_LISTBOOK_PAGE_CHANGING"),
        wxT("EVT_LISTBOOK_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxListbookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to change. You can veto the page change by calling Veto()."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbChoicebookProxy, wbBookCtrlProxy)

/// Creates the element.
bool wbChoicebookProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxChoicebook* notebook = new wxChoicebook(parent, -1, pt, sz, style
#if 0 // def __WXMSW__
            // Works around a loop bug in Windows: hangs when Ctrl-Tabbing
            |wxTAB_TRAVERSAL
#endif
            );
        m_window = notebook;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbChoicebookProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_CHOICEBOOK"), -1, wxT("wxChoicebook"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the top of the listbook."),
            wxVariant((bool) false, wxT("wxCHB_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("choicebook-tab-placement"), // exclusivity group name
            wxCHB_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the bottom of the listbook."),
            wxVariant((bool) false, wxT("wxCHB_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("choicebook-tab-placement"), // exclusivity group name
            wxCHB_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the left of the notebook."),
            wxVariant((bool) false, wxT("wxCHB_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("choicebook-tab-placement"), // exclusivity group name
            wxCHB_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the right of the notebook."),
            wxVariant((bool) false, wxT("wxCHB_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("choicebook-tab-placement"), // exclusivity group name
            wxCHB_RIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Use default controlle placement (top)."),
            wxVariant((bool) true, wxT("wxCHB_DEFAULT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("choicebook-tab-placement"), // exclusivity group name
            wxCHB_DEFAULT));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

#if !wxCHECK_VERSION(2,5,3)
    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(200, wbTO_DIALOG, parent), false);
#endif
//    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
}

void wbChoicebookProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_CHOICEBOOK_PAGE_CHANGED,
        wxT("wxEVT_COMMAND_CHOICEBOOK_PAGE_CHANGED"),
        wxT("EVT_CHOICEBOOK_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxChoicebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page changes."));

    infos->AddInfo(
        wxEVT_COMMAND_CHOICEBOOK_PAGE_CHANGING,
        wxT("wxEVT_COMMAND_CHOICEBOOK_PAGE_CHANGING"),
        wxT("EVT_CHOICEBOOK_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxChoicebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to change. You can veto the page change by calling Veto()."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#if wbUSE_TREEBOOK

IMPLEMENT_DYNAMIC_CLASS(wbTreebookProxy, wbBookCtrlProxy)

/// Creates the element.
bool wbTreebookProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxTreebook* notebook = new wxTreebook(parent, -1, pt, sz, style
#if 0 // def __WXMSW__
            // Works around a loop bug in Windows: hangs when Ctrl-Tabbing
            |wxTAB_TRAVERSAL
#endif
            );
        m_window = notebook;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbTreebookProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_TREEBOOK"), -1, wxT("wxTreebook"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Use the default controller placement (top)."),
            wxVariant((bool) true, wxT("wxBK_DEFAULT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("treebook-tab-placement"), // exclusivity group name
            wxBK_DEFAULT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the top of the listbook."),
            wxVariant((bool) false, wxT("wxBK_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("treebook-tab-placement"), // exclusivity group name
            wxBK_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the bottom of the listbook."),
            wxVariant((bool) false, wxT("wxBK_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("treebook-tab-placement"), // exclusivity group name
            wxBK_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the left of the notebook."),
            wxVariant((bool) false, wxT("wxBK_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("treebook-tab-placement"), // exclusivity group name
            wxBK_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the right of the notebook."),
            wxVariant((bool) false, wxT("wxBK_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("treebook-tab-placement"), // exclusivity group name
            wxBK_RIGHT));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

void wbTreebookProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_TREEBOOK_PAGE_CHANGED,
        wxT("wxEVT_COMMAND_TREEBOOK_PAGE_CHANGED"),
        wxT("EVT_TREEBOOK_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxTreebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page changes."));

    infos->AddInfo(
        wxEVT_COMMAND_TREEBOOK_PAGE_CHANGING,
        wxT("wxEVT_COMMAND_TREEBOOK_PAGE_CHANGING"),
        wxT("EVT_TREEBOOK_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxTreebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to change. You can veto the page change by calling Veto()."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Reinitialise the children
void wbTreebookProxy::Reinitialise(bool inEditor, bool createWindows)
{
    wxTreebook* notebook = wxDynamicCast(m_window, wxTreebook);
    if (notebook)
    {
        // Have to delete the pages of a treebook, because RemovePage deletes
        // subpages and we can't do anything about that.

        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child)
            {
                child->ResetElements();
            }

            node = node->GetNext();
        }

        while (notebook->GetPageCount() > 0)
            notebook->DeletePage(0);
    }

    wbArrayTbkPageIndexes treeContext;

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            int depth = child->GetPropertyLong(wxT("Tab level"));

            // Add dynamic property in case it's missing.
            AddTabLabelProperty(child);
            
            if (notebook && !child->GetWindow() && createWindows)
                child->CreateElements(inEditor);
            wxWindow* childWindow = (wxWindow*) child->GetWindow();
            if (notebook && childWindow)
            {
                wxString tabName = ExtractLabel(child->GetPropertyString(wxT("Tab label")));
                if (!tabName)
                    tabName = wxT("Tab");

                if (depth <= (int) treeContext.GetCount())
                {
                    // then add the page to the corresponding parent
                    if (depth < (int) treeContext.Count())
                        treeContext.RemoveAt(depth, treeContext.Count() - depth );
                    if (depth == 0)
                    {
                        notebook->AddPage(childWindow, tabName);
                    }
                    else
                    {
                        notebook->InsertSubPage(treeContext.Item(depth - 1), childWindow, tabName);
                        notebook->ExpandNode(treeContext.Item(depth - 1), true);
                    }
                    
                    treeContext.Add(notebook->GetPageCount() - 1);
                }
                else
                {
                    // TODO: warning, wrong depth
                    depth = 0;

                    notebook->AddPage(childWindow, tabName);
                }
            }
        }
        node = node->GetNext();
    }

    if (notebook)
        notebook->InvalidateBestSize();
    
    CreateImageList();
    SetPageIcons();
}

// Adds the Tab label property to a child if
// necessary.
void wbTreebookProxy::AddTabLabelProperty(wbProxy* child)
{
    wbBookCtrlProxy::AddTabLabelProperty(child);

    wbProperty* prop = child->GetProperties().FindProperty(wxT("Tab level"));
    if (!prop || !prop->IsShown())
    {
        child->GetProperties().AddProperty(
            new wbProperty(
            _("The toolbook control subpage level."),
            wxVariant(0, wxT("Tab level"))),
            wxT("Tab icon")); // Insert after this property
    }
}

/// Removes the Tab label property from a child if
/// necessary.
void wbTreebookProxy::RemoveTabLabelProperty(wbProxy* child)
{
    wbBookCtrlProxy::RemoveTabLabelProperty(child);

    wbProperty* property = NULL;
    if ((property = child->GetProperties().FindProperty(wxT("Tab level"))))
    {
        child->GetProperties().RemoveProperty(property);
    }
}

/// Helper for C++ generation
wxString wbTreebookProxy::GenerateCPPChildren(const wxString& parentVariable, int codeStyle)
{
    wbArrayTbkPageIndexes treeContext;

    wxString str;
    // Create child elements if we have any
    int iconId = 0;
    int childId = 0;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            int depth = child->GetPropertyLong(wxT("Tab level"));

            str << child->GenerateCPPCodeRecursively(codeStyle);

            str << child->GeneratePlatformConditionStart(false);

            wxString tabName = child->GetPropertyString(wxT("Tab label"));
            wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));

            if (depth > (int) treeContext.GetCount())
            {
                // TODO: warning that the depth is wrong
                depth = 0;
            }

            // then add the page to the corresponding parent
            if ( depth < (int) treeContext.Count() )
                treeContext.RemoveAt(depth, treeContext.Count() - depth );
            
            if (depth == 0)
            {
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName);
                if (!tabIcon.IsEmpty())
                    str << wxT(", false, ") << iconId << wxT(");\n");
                else
                    str << wxT(");\n");
                
            }
            else
            {
                int parentId = treeContext.Item(depth - 1);
                
                str << wxT("\t") << parentVariable << wxT("->InsertSubPage(") << parentId << wxT(", ") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName);
                if (!tabIcon.IsEmpty())
                    str << wxT(", false, ") << iconId << wxT(");\n");
                else
                    str << wxT(");\n");
            }
            
            treeContext.Add(childId);

            childId ++;                

            str << child->GeneratePlatformConditionEnd(false);
            wbAddBlankLine(str);
        }
        node = node->GetNext();
    }

    return str;
}


#endif
	// wbUSE_TREEBOOK

#if wbUSE_TOOLBOOK

IMPLEMENT_DYNAMIC_CLASS(wbToolbookProxy, wbBookCtrlProxy)

/// Creates the element.
bool wbToolbookProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxToolbook* notebook = new wxToolbook(parent, -1, pt, sz, style
#if 0 // def __WXMSW__
            // Works around a loop bug in Windows: hangs when Ctrl-Tabbing
            |wxTAB_TRAVERSAL
#endif
            );
        m_window = notebook;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbToolbookProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_TOOLBOOK"), -1, wxT("wxToolbook"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Use the default controller placement (top)."),
            wxVariant((bool) true, wxT("wxBK_DEFAULT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("toolbook-tab-placement"), // exclusivity group name
            wxBK_DEFAULT));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

void wbToolbookProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_TOOLBOOK_PAGE_CHANGED,
        wxT("wxEVT_COMMAND_TOOLBOOK_PAGE_CHANGED"),
        wxT("EVT_TOOLBOOK_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxToolbookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page changes."));

    infos->AddInfo(
        wxEVT_COMMAND_TOOLBOOK_PAGE_CHANGING,
        wxT("wxEVT_COMMAND_TOOLBOOK_PAGE_CHANGING"),
        wxT("EVT_TOOLBOOK_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxToolbookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to change. You can veto the page change by calling Veto()."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Reinitialise the children
void wbToolbookProxy::Reinitialise(bool inEditor, bool createWindows)
{
    int i;
    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(m_window);
    if (notebook)
    {
        // Remove and re-add pages
        // WARNING: RemovePage doesn't delete the window.
        int len = notebook->GetPageCount();
        for (i = 0; i < len; i++)
            notebook->RemovePage(0);

        notebook->SetImageList(NULL);
    }

    CreateImageList();
    if (notebook && m_imageList)
        notebook->SetImageList(m_imageList);
    
    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    i = 0;
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            // Add dynamic property in case it's missing.
            AddTabLabelProperty(child);
            
            if (notebook && !child->GetWindow() && createWindows)
                child->CreateElements(inEditor);
            wxWindow* childWindow = (wxWindow*) child->GetWindow();
            if (notebook && childWindow)
            {
                wxString tabName = ExtractLabel(child->GetPropertyString(wxT("Tab label")));
                if (!tabName)
                    tabName = wxT("Tab");
                notebook->AddPage(childWindow, tabName, false, i);
            }
        }
        i ++;
        node = node->GetNext();
    }
}

#endif
	// wbUSE_TOOLBOOK


/* Custom control notebook
 */

IMPLEMENT_DYNAMIC_CLASS(wbCustomBookProxy, wbNotebookProxy)

wbCustomBookProxy::wbCustomBookProxy()
{
    m_definition = NULL;
    SetTreeTitle(wxT("Custom book"));
}

wbCustomBookProxy::wbCustomBookProxy(const wbCustomBookProxy& proxy): wbNotebookProxy(proxy)
{
    if (proxy.m_definition)
        m_definition = new wbCustomControlDefinition(*proxy.m_definition);
    else
        m_definition = NULL;
    m_customControlClassName = proxy.m_customControlClassName;
}

wbCustomBookProxy::~wbCustomBookProxy()
{
    if (m_definition)
        delete m_definition;
    m_definition = NULL;
}

void wbCustomBookProxy::CreateBasic(wbProxy* parent)
{
    if (!m_definition && !m_customControlClassName.IsEmpty())
    {
        InitializeFromDefinition(m_customControlClassName);
    }
    wbNotebookProxy::CreateBasic(parent);
}

#if 0
/// Destroys the sizer.
bool wbCustomBookProxy::DestroyElement()
{
    return wbNotebookProxy::DestroyElement();
}
#endif

/// Creates the element.
bool wbCustomBookProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxNotebook* notebook = new wxNotebook(parent, -1, pt, sz, style
#ifdef __WXMSW__
            // Works around a loop bug in Windows: hangs when Ctrl-Tabbing
            |wxTAB_TRAVERSAL
#endif
            );
        m_window = notebook;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

#ifndef wxBK_TOP
#define wxBK_TOP wxNB_TOP
#define wxBK_BOTTOM wxNB_BOTTOM
#define wxBK_LEFT wxNB_LEFT
#define wxBK_RIGHT wxNB_RIGHT
#define wxBK_DEFAULT wxNB_DEFAULT
#endif

/// Adds properties.
void wbCustomBookProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_BOOK"), -1, wxT("wxCustomBook"));

    if (m_definition)
        m_definition->AddCustomProperties(this);

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        if (m_definition)
            m_definition->AddCustomStyles(this);

        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies default tab placement (usually the same as wxBK_TOP)."),
            wxVariant((bool) true, wxT("wxBK_DEFAULT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxBK_DEFAULT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the top of the notebook."),
            wxVariant((bool) false, wxT("wxBK_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxBK_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the bottom of the notebook. This style is not supported under Windows XP."),
            wxVariant((bool) false, wxT("wxBK_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxBK_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the left of the notebook. This style is not supported under Windows XP."),
            wxVariant((bool) false, wxT("wxBK_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxBK_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the right of the notebook. This style is not supported under Windows XP."),
            wxVariant((bool) false, wxT("wxBK_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxBK_RIGHT));
                
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    if (m_definition)
    {
        SetPropertyString(wxT("Class"), m_definition->m_name);
        SetPropertyString(wxT("Base class"), m_definition->m_name);

        SetPropertyString(wxT("Custom arguments"), m_definition->m_customArguments);
        SetPropertyString(wxT("Custom ctor arguments"), m_definition->m_customCtorArguments);
/*
        defaultWidth = m_definition->m_defaultWidth;
        defaultHeight = m_definition->m_defaultHeight;
        if (!m_definition->m_borderStyle.IsEmpty() && GetProperties().FindProperty(m_definition->m_borderStyle))
            SetPropertyBool(m_definition->m_borderStyle, (bool) true, false);
*/
        SetPropertyBool(wxT("wxNO_BORDER"), false, false);
    }
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
}

/// Called when the user has changed a property.
wbApplyValue wbCustomBookProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbBookCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbCustomBookProxy::GenerateCPPCode(int codeStyle)
{
    wxString targetVersion = GetTargetVersion();
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");

    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    // Generate property setting
    if (m_definition)
        str << m_definition->GeneratePropertySetting(this, thisVariable);

    str << GenerateHiding(thisVariable);

    // Generate the wxImageList if necessary
    if (GenerateImageList(str, parentVariable))
    {
        str << wxT("\t") << thisVariable << wxT("->AssignImageList(") << thisVariable << wxT("ImageList);\n");
    }

    if (!IsIndependent())
    {
        str << GenerateCPPCodeHelpText(false);
        str << GenerateColourSetting(thisVariable);

        wbAddBlankLine(str);

        str << GenerateCPPChildren(thisVariable, codeStyle);
    }

    if (codeStyle & wbCODE_SIZER)
    {
        str << GenerateCPPCodeAddToParent();
    }
    wbAddBlankLine(str);

    return str;
}

/// Helper for C++ generation
wxString wbCustomBookProxy::GenerateCPPChildren(const wxString& parentVariable, int codeStyle)
{
    wxString str;

    // Create child elements if we have any
    int iconId = 0;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            str << child->GenerateCPPCodeRecursively(codeStyle);

            str << child->GeneratePlatformConditionStart(false);

            wxString tabName = child->GetPropertyString(wxT("Tab label"));
            wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
            if (!tabIcon.IsEmpty())
            {
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName)  << wxT(", false, ") << iconId << wxT(");\n");
                iconId ++;
            }
            else
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << child->GetIdentifierOrMember() << wxT(", ") << GenerateQuotedString(tabName)  << wxT(");\n");

            str << child->GeneratePlatformConditionEnd(false);
            wbAddBlankLine(str);
        }
        node = node->GetNext();
    }
    return str;
}

void wbCustomBookProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    if (m_definition)
        m_definition->EnumerateEventHandlers(this, infos);

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Returns all the include files needed by this object.
void wbCustomBookProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
    wbWindowProxy::EnumerateIncludeFilesH(includes);

    if (m_definition && !m_definition->m_includeFilename.IsEmpty())
    {
        if (includes.Index(m_definition->m_includeFilename) == wxNOT_FOUND)
            includes.Add(m_definition->m_includeFilename);
    }
}

/// Get the C++ base class name
wxString wbCustomBookProxy::GetCPPBaseClassName()
{
    return wbWindowProxy::GetCPPBaseClassName();
}

void wbCustomBookProxy::InitializeFromDefinition(const wxString& defName)
{
    wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(defName);
    if (def)
    {
        if (m_definition)
            delete m_definition;

        m_customControlClassName = defName;
        m_definition = new wbCustomControlDefinition(*def);
    }
}

/// Defines an XRC handler for custom control

class WXDLLIMPEXP_XRC wbCustomBookXmlHandler : public wxXmlResourceHandler
{
DECLARE_DYNAMIC_CLASS(wbCustomBookXmlHandler )
public:
    wbCustomBookXmlHandler ();
    virtual wxObject *DoCreateResource();
    virtual bool CanHandle(wxXmlNode *node);

    bool m_isInside;
    wxNotebook *m_notebook;
};

void wbInitCustomBookHandler(wxXmlResource* res)
{
    res->AddHandler(new wbCustomBookXmlHandler);
}

IMPLEMENT_DYNAMIC_CLASS(wbCustomBookXmlHandler, wxXmlResourceHandler)

wbCustomBookXmlHandler::wbCustomBookXmlHandler()
: wxXmlResourceHandler(),
  m_isInside(false),
  m_notebook(NULL)

{
//    XRC_ADD_STYLE(wxCHK_2STATE);
    XRC_ADD_STYLE(wxBK_DEFAULT);
    XRC_ADD_STYLE(wxBK_LEFT);
    XRC_ADD_STYLE(wxBK_RIGHT);
    XRC_ADD_STYLE(wxBK_TOP);
    XRC_ADD_STYLE(wxBK_BOTTOM);

    AddWindowStyles();
}

wxObject *wbCustomBookXmlHandler::DoCreateResource()
{
    size_t i;
    for (i = 0; i < wxGetApp().GetCustomControlDefinitions().GetCount(); i++)
    {
        wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().GetDefinition(i);

        if (!m_isInside && def->m_isBook && m_class == def->m_name)
        {
            XRC_MAKE_INSTANCE(nb, wxNotebook)
                
                nb->Create(m_parentAsWindow,
                GetID(),
                GetPosition(), GetSize(),
                GetStyle(wxT("style")),
                GetName());
            
            SetupWindow(nb);
            
            wxNotebook *old_par = m_notebook;
            m_notebook = nb;
            bool old_ins = m_isInside;
            m_isInside = true;
            CreateChildren(m_notebook, true/*only this handler*/);
            m_isInside = old_ins;
            m_notebook = old_par;
            
            return nb;
        }
        
        if (m_isInside && def->m_isBook && m_class == def->m_bookPageClassName)
        {
            wxXmlNode *n = GetParamNode(wxT("object"));
            
            if ( !n )
                n = GetParamNode(wxT("object_ref"));
            
            if (n)
            {
                bool old_ins = m_isInside;
                m_isInside = false;
                wxObject *item = CreateResFromNode(n, m_notebook, NULL);
                m_isInside = old_ins;
                wxWindow *wnd = wxDynamicCast(item, wxWindow);
                
                if (wnd)
                {
                    m_notebook->AddPage(wnd, GetText(wxT("label")),
                        GetBool(wxT("selected")));
                    if ( HasParam(wxT("bitmap")) )
                    {
                        wxBitmap bmp = GetBitmap(wxT("bitmap"), wxART_OTHER);
                        wxImageList *imgList = m_notebook->GetImageList();
                        if ( imgList == NULL )
                        {
                            imgList = new wxImageList( bmp.GetWidth(), bmp.GetHeight() );
                            m_notebook->AssignImageList( imgList );
                        }
                        int imgIndex = imgList->Add(bmp);
                        m_notebook->SetPageImage(m_notebook->GetPageCount()-1, imgIndex );
                    }
                }
                else
                    wxLogError(wxT("Error in resource."));
                return wnd;
            }
            else
            {
                wxLogError(wxT("Error in resource: no control within notebook's <page> tag."));
                return NULL;
            }
        }
    }
    return NULL;
}

bool wbCustomBookXmlHandler::CanHandle(wxXmlNode *node)
{
    size_t i;
    for (i = 0; i < wxGetApp().GetCustomControlDefinitions().GetCount(); i++)
    {
        wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().GetDefinition(i);

        wxString className = node->GetAttribute(wxT("class"), wxEmptyString);

        if (!m_isInside && def->m_isBook && IsOfClass(node, def->m_name))
            return true;

        if (m_isInside && def->m_isBook && IsOfClass(node, def->m_bookPageClassName))
            return true;
    }

    return false;
}
