/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementctrl.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/06/2006 10:44:39
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbmodule.h"
#include "wbelementctrl.h"

/*!
 * wbElementCtrl type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbElementCtrl, wxTreeCtrl )

/*!
 * wbElementCtrl constructors
 */

wbElementCtrl::wbElementCtrl( )
{
}

wbElementCtrl::wbElementCtrl( wxWindow* parent, wxWindowID id, int flags, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, flags, pos, size, style);
}

/*!
 * ElementSelector creator
 */

bool wbElementCtrl::Create( wxWindow* parent, wxWindowID id, int flags, const wxPoint& pos, const wxSize& size, long style )
{
    m_selectionFlags = flags;

#ifndef __WXMSW__
    if ((style & wxBORDER_MASK) == 0)
        style |= wxBORDER_SUNKEN;
#endif

    wxTreeCtrl::Create(parent, id, pos, size, style);

    return true;
}

/// Adds the tree content
void wbElementCtrl::AddContent(const wxString& forToolkitModule, bool force)
{
    if (!force && GetRootItem().IsOk() && forToolkitModule == GetCurrentToolkit())
        return;

    m_currentToolkit = forToolkitModule;

    DeleteAllItems();

    wxTreeItemId rootId = AddRoot(wxT("Elements"));

    size_t i;
    for (i = 0; i < wxGetApp().GetElementDescriptions().GetCount(); i++)
    {
        wbElementDescription* descr = wxGetApp().GetElementDescriptions().GetDescription(i);
        if (!descr->GetCategory().IsEmpty() && descr->GetCategory() != wxT("Custom"))
        {
            bool addElement = true;
            if (descr->GetCategory() == wxT("Managed Windows") && !HasSelectionFlag(wbELEMENT_SELECTOR_TOP_LEVEL))
                addElement = false;
            if (descr->GetCategory() == wxT("Sizers") && !HasSelectionFlag(wbELEMENT_SELECTOR_SIZERS))
                addElement = false;
            if (!descr->MatchesAppKind(forToolkitModule))
                addElement = false;

            if (addElement)
                AddElement(descr->GetCategory(), descr->GetName(), descr->GetId());
        }
    }

    AddElement(wxT("Custom"), wxT("Foreign Window"), wbID_NEW_FOREIGN);
    
    wxArrayString customControlNames;
    wxGetApp().GetCustomControlDefinitions().GetNames(customControlNames);
    for (i = 0; i < customControlNames.GetCount(); i++)
    {
        AddElement(wxT("Custom"), customControlNames[i], wbID_NEW_CUSTOM_CONTROL_START + i);
    }    

#if 0

    if (HasSelectionFlag(wbELEMENT_SELECTOR_WINDOWS))
    {
        AddElement(wxT("Static"), wxT("wxStaticText"),              wbID_NEW_STATIC_TEXT);
        
        AddElement(wxT("Static"), wxT("wxStaticBitmap"),            wbID_NEW_STATIC_BITMAP);
        AddElement(wxT("Static"), wxT("wxStaticBox"),               wbID_NEW_STATIC_BOX);
        AddElement(wxT("Static"), wxT("wxStaticLine (horizontal)"), wbID_NEW_STATIC_LINE_HORIZ);
        AddElement(wxT("Static"), wxT("wxStaticLine (vertical)"),   wbID_NEW_STATIC_LINE_VERT);
        AddElement(wxT("Static"), wxT("wxGauge"),                   wbID_NEW_GAUGE);
        AddElement(wxT("Static"), wxT("Spacer"),                    wbID_NEW_SPACER);
        
        AddElement(wxT("Buttons"), wxT("wxButton"),                 wbID_NEW_BUTTON);
        AddElement(wxT("Buttons"), wxT("wxBitmapButton"),           wbID_NEW_BITMAP_BUTTON);
        AddElement(wxT("Buttons"), wxT("wxToggleButton"),           wbID_NEW_TOGGLEBUTTON);
        AddElement(wxT("Buttons"), wxT("wxSpinButton"),             wbID_NEW_SPINBUTTON);
        AddElement(wxT("Buttons"), wxT("wxCheckBox"),               wbID_NEW_CHECKBOX);
        AddElement(wxT("Buttons"), wxT("wxRadioButton"),            wbID_NEW_RADIOBUTTON);
        AddElement(wxT("Buttons"), wxT("wxContextHelpButton"),      wbID_NEW_CONTEXT_HELP_BUTTON);
        
        AddElement(wxT("Lists"), wxT("wxListBox"),                  wbID_NEW_LISTBOX);
        AddElement(wxT("Lists"), wxT("wxListCtrl"),                 wbID_NEW_LISTCTRL);
        AddElement(wxT("Lists"), wxT("wxCheckListBox"),             wbID_NEW_CHECKLISTBOX);
        AddElement(wxT("Lists"), wxT("wxChoice"),                   wbID_NEW_CHOICE);
        AddElement(wxT("Lists"), wxT("wxComboBox"),                 wbID_NEW_COMBOBOX);
        AddElement(wxT("Lists"), wxT("wxRadioBox"),                 wbID_NEW_RADIOBOX);
#if wbUSE_COMBOCTRL
        AddElement(wxT("Lists"), wxT("wxComboCtrl"),                wbID_NEW_COMBOCTRL);
        AddElement(wxT("Lists"), wxT("wxOwnerDrawnComboBox"),       wbID_NEW_OWNERDRAWNCOMBOBOX);
#endif
#if wbUSE_SIMPLEHTMLLISTBOX
        AddElement(wxT("Lists"), wxT("wxHtmlListBox"),              wbID_NEW_HTMLLISTBOX);
        AddElement(wxT("Lists"), wxT("wxSimpleHtmlListBox"),        wbID_NEW_SIMPLEHTMLLISTBOX);
#endif
        
        AddElement(wxT("Fields"), wxT("wxTextCtrl (single-line)"),  wbID_NEW_TEXTCTRL_SINGLE);
        AddElement(wxT("Fields"), wxT("wxTextCtrl (multiline)"),    wbID_NEW_TEXTCTRL_MULTIPLE);
        
        AddElement(wxT("Range"), wxT("wxScrollBar"),                wbID_NEW_SCROLLBAR);
        AddElement(wxT("Range"), wxT("wxSpinCtrl"),                 wbID_NEW_SPINCTRL);
        AddElement(wxT("Range"), wxT("wxSpinButton"),               wbID_NEW_SPINBUTTON);
        AddElement(wxT("Range"), wxT("wxSlider"),                   wbID_NEW_SLIDER);

        AddElement(wxT("Pickers"), wxT("wxDatePickerCtrl"),         wbID_NEW_DATEPICKERCTRL);
#if wbUSE_FONTPICKER && wbUSE_COLOURPICKER && wbUSE_FILEPICKER && wbUSE_DIRPICKER
        AddElement(wxT("Pickers"), wxT("wxColourPickerCtrl"),       wbID_NEW_COLOURPICKERCTRL);
        AddElement(wxT("Pickers"), wxT("wxFontPickerCtrl"),         wbID_NEW_FONTPICKERCTRL);
        AddElement(wxT("Pickers"), wxT("wxFilePickerCtrl"),         wbID_NEW_FILEPICKERCTRL);
        AddElement(wxT("Pickers"), wxT("wxDirPickerCtrl"),          wbID_NEW_DIRPICKERCTRL);
#endif
        
        AddElement(wxT("Advanced"), wxT("wxTreeCtrl"),              wbID_NEW_TREECTRL);
        AddElement(wxT("Advanced"), wxT("wxDirCtrl"),               wbID_NEW_DIRCTRL);
        AddElement(wxT("Advanced"), wxT("wxCalendarCtrl"),          wbID_NEW_CALENDARCTRL);
        AddElement(wxT("Advanced"), wxT("wxGrid"),                  wbID_NEW_GRID);
        AddElement(wxT("Advanced"), wxT("wxGLCanvas"),              wbID_NEW_GLCANVAS);
        AddElement(wxT("Advanced"), wxT("wxHtmlWindow"),            wbID_NEW_HTML_WINDOW);
#if wbUSE_RICHTEXTCTRL
        AddElement(wxT("Advanced"), wxT("wxRichTextCtrl"),          wbID_NEW_RICHTEXTCTRL);
#endif
#if wbUSE_ANIMATIONCTRL
        AddElement(wxT("Advanced"), wxT("wxAnimationCtrl"),         wbID_NEW_ANIMATIONCTRL);
#endif
        
        AddElement(wxT("Custom"), wxT("Foreign Window"),            wbID_NEW_FOREIGN);

        wxArrayString customControlNames;
        wxGetApp().GetCustomControlDefinitions().GetNames(customControlNames);
        size_t i;
        for (i = 0; i < customControlNames.GetCount(); i++)
        {
            AddElement(wxT("Custom"), customControlNames[i], wbID_NEW_CUSTOM_CONTROL_START + i);
        }
        
        AddElement(wxT("Containers"), wxT("wxPanel"),               wbID_NEW_PANEL);
        AddElement(wxT("Containers"), wxT("wxScrolledWindow"),      wbID_NEW_SCROLLED_WINDOW);
        AddElement(wxT("Containers"), wxT("wxSplitterWindow"),      wbID_NEW_SPLITTER_WINDOW);
        AddElement(wxT("Containers"), wxT("wxSashWindow"),          wbID_NEW_SASH_WINDOW);
        AddElement(wxT("Containers"), wxT("wxSashLayoutWindow"),    wbID_NEW_SASH_LAYOUT_WINDOW);
        AddElement(wxT("Containers"), wxT("wxNotebook"),            wbID_NEW_NOTEBOOK);
        AddElement(wxT("Containers"), wxT("wxListbook"),            wbID_NEW_LISTBOOK);
        AddElement(wxT("Containers"), wxT("wxChoicebook"),          wbID_NEW_CHOICEBOOK);

#if wbUSE_TREEBOOK
        AddElement(wxT("Containers"), wxT("wxTreebook"),            wbID_NEW_TREEBOOK);
#endif
#if wbUSE_TOOLBOOK
        AddElement(wxT("Containers"), wxT("wxToolbook"),            wbID_NEW_TOOLBOOK);
#endif

#if wbUSE_AUI_SUPPORT
        AddElement(wxT("Containers"), wxT("wxAuiNotebook"),         wbID_NEW_AUINOTEBOOK);
#endif
#if wbUSE_COLLAPSIBLEPANE
        AddElement(wxT("Containers"), wxT("wxCollapsiblePane"),     wbID_NEW_COLLAPSIBLEPANE);
#endif

#if 0        
        if (HasSelectionFlag(wbELEMENT_SELECTOR_TOP_LEVEL))
        {
            AddElement(wxT("Containers"), wxT("wxWizard"),              wbID_NEW_WIZARD);
        }
#endif
        
        AddElement(wxT("Containers"), wxT("wxWizardPage"),          wbID_NEW_WIZARD_PAGE);
        
        AddElement(wxT("Bars"), wxT("wxToolBar"),                   wbID_NEW_TOOLBAR);
#if wbUSE_AUI_TOOLBAR
        AddElement(wxT("Bars"), wxT("wxAuiToolBar"),                wbID_NEW_AUITOOLBAR);
#endif
        AddElement(wxT("Bars"), wxT("wxToolBar button"),            wbID_NEW_TOOL_BUTTON);
        AddElement(wxT("Bars"), wxT("wxToolBar separator"),         wbID_NEW_TOOL_SEPARATOR);
        AddElement(wxT("Bars"), wxT("wxMenuBar"),                   wbID_NEW_MENUBAR);
        AddElement(wxT("Bars"), wxT("wxMenu"),                      wbID_NEW_MENU);
        AddElement(wxT("Bars"), wxT("wxMenu item"),                 wbID_NEW_MENU_ITEM);
        AddElement(wxT("Bars"), wxT("wxMenu separator"),            wbID_NEW_MENU_SEPARATOR);
        AddElement(wxT("Bars"), wxT("wxStatusBar"),                 wbID_NEW_STATUSBAR);
    }

    if (HasSelectionFlag(wbELEMENT_SELECTOR_SIZERS))
    {
        AddElement(wxT("Sizers"), wxT("wxBoxSizer (horizontal)"),   wbID_NEW_SIZER_BOX_HORIZ);
        AddElement(wxT("Sizers"), wxT("wxBoxSizer (vertical)"),     wbID_NEW_SIZER_BOX_VERT);
        AddElement(wxT("Sizers"), wxT("wxStaticBoxSizer (horizontal)"), wbID_NEW_SIZER_STATICBOX_HORIZ);
        AddElement(wxT("Sizers"), wxT("wxStaticBoxSizer (vertical)"), wbID_NEW_SIZER_STATICBOX_VERT);
        AddElement(wxT("Sizers"), wxT("wxGridSizer"),               wbID_NEW_SIZER_GRID);
        AddElement(wxT("Sizers"), wxT("wxFlexGridSizer"),           wbID_NEW_SIZER_FLEX);
        AddElement(wxT("Sizers"), wxT("wxGridBagSizer"),            wbID_NEW_SIZER_GRID_BAG);
        AddElement(wxT("Sizers"), wxT("wxStdDialogButtonSizer"),    wbID_NEW_STDDIALOGBUTTONSIZER);
        AddElement(wxT("Sizers"), wxT("Spacer"),                    wbID_NEW_SPACER);
    }
#endif
    
    wxTreeItemIdValue cookie;
    wxTreeItemId firstId = GetFirstChild(rootId, cookie);

    SelectItem(firstId);
    ScrollTo(firstId);
}

/// Find tree item by name
wxTreeItemId wbElementCtrl::FindItemForName(wxTreeItemId root, const wxString& sSearchFor)
{
	wxTreeItemIdValue cookie;
	wxTreeItemId search;
	wxTreeItemId item = GetFirstChild( root, cookie );
	wxTreeItemId child;
 
	while ( item.IsOk() )
	{
		wxString sData = GetItemText(item);
		if( sSearchFor.CompareTo(sData) == 0 )
		{
			return item;
		}

		if( ItemHasChildren( item ) )
		{
			wxTreeItemId search = FindItemForName( item, sSearchFor );
			if( search.IsOk() )
			{
				return search;
			}
		}
		item = GetNextChild( root, cookie);
	}
 
	/* Not found */
	wxTreeItemId dummy;
	return dummy;
}

/// Set selection by name
bool wbElementCtrl::SetSelection(const wxString& name)
{
    wxTreeItemId id = FindItemForName(GetRootItem(), name);
    if (id.IsOk())
    {
        SelectItem(id);
        EnsureVisible(id);

        return true;
    }
    else
        return false;
}

/// Gets the selected element name
wxString wbElementCtrl::GetSelectedElementName()
{
    wxTreeItemId id = GetSelection();
    if (id.IsOk())
    {
        wxString label = GetItemText(id);
        return label;
    }
    return wxEmptyString;
}

/// Gets the selected element's category name
wxString wbElementCtrl::GetSelectedElementCategory()
{
    wxTreeItemId id = GetItemParent(GetSelection());
    if (id != GetRootItem())
    {
        return GetItemText(id);
    }
    return wxEmptyString;
}


/// Gets the selected element name
int wbElementCtrl::GetSelectedElementId()
{
    wxTreeItemId id = GetSelection();
    if (id.IsOk())
    {
        wxString label = GetItemText(id);
        return FindIdForName(label);
    }
    return -1;
}

/// Is a valid element selected? (Might be intermediate node)
bool wbElementCtrl::HasValidSelection()
{
    wxTreeItemId id = GetSelection();
    if (!id.IsOk())
        return false;

    if ((id == GetRootItem()) || (GetItemParent(id) == GetRootItem()))
        return false;
    else
        return true;
}

/// Adds an element to the tree
wxTreeItemId wbElementCtrl::AddElement(const wxString& category, const wxString& elementName, int id)
{
    m_elementNames.Add(elementName);
    m_elementIds.Add(id);

    wxTreeItemId rootId = GetRootItem();
    wxTreeItemId parentId;

    wxTreeItemIdValue cookie;
    wxTreeItemId child = GetFirstChild(rootId, cookie);
    while (child.IsOk())
    {
        wxString label = GetItemText(child);
        if (label == category)
        {
            parentId = child;
            break;
        }
        child = GetNextChild(rootId, cookie);
    }

    if (!parentId.IsOk())
    {
        parentId = AppendItem(rootId, category);
        SetItemBold(parentId);
    }

    wxTreeItemId elementId = AppendItem(parentId, elementName);

    if (!IsExpanded(parentId))
        Expand(parentId);

    return elementId;
}

/// Find id for name
int wbElementCtrl::FindIdForName(const wxString& elementName)
{
    size_t i;
    for (i = 0; i < m_elementNames.GetCount(); i++)
    {
        if (m_elementNames[i] == elementName)
            return m_elementIds[i];
    }
    return -1;
}
