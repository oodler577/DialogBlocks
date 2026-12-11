/////////////////////////////////////////////////////////////////////////////
// Name:        richtextsymbolhighlight.cpp
// Purpose:     Manages definitions determining how characters/objects are
//              highlighted in an editor.
// Author:      Julian Smart
// Modified by:
// Created:     2013-01-29
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/valgen.h"
#include "wx/statline.h"
#include "wx/filesys.h"
#include "wx/wfstream.h"
#include "wx/fs_mem.h"
#include "wx/richtext/richtextctrl.h"
#include "wx/richtext/richtextsymboldlg.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/arrimpl.cpp"

#include "variantutils/variantutils.h"
#include "datautils/datautils.h"
#include "uiutils/uiutils.h"

#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextsymbolhighlight.h"
#ifdef __WXMAC__
#include "richtextutils/bitmaps/checked_mac.xpm"
#include "richtextutils/bitmaps/unchecked_mac.xpm"
#else
#include "richtextutils/bitmaps/checked_win_plain.xpm"
#include "richtextutils/bitmaps/unchecked_win_plain.xpm"
#endif

#include "uiutils/buttonsizer_replace.h"

WX_DEFINE_OBJARRAY(wxRichTextSymbolHighlightDefinitionArray);

IMPLEMENT_CLASS(wxRichTextSymbolHighlightDefinition, wxObject)

wxRichTextSymbolHighlightDefinition::wxRichTextSymbolHighlightDefinition(const wxString& name, const wxString& symbol, const wxRichTextAttr& attr,
        const wxString& descr, bool locked)
{
    Init();
    m_name = name;
    m_symbol = symbol;
    m_attributes = attr;
    m_description = descr;
    m_locked = locked;
    m_contentAttrEnabled = false;
}

void wxRichTextSymbolHighlightDefinition::Init()
{
    m_locked = false;
    m_enabled = true;
    m_replacementSymbolEnabled = true;
    m_canModifyVirtualAttributes = true;
    m_contentAttrEnabled = false;
}

void wxRichTextSymbolHighlightDefinition::Copy(const wxRichTextSymbolHighlightDefinition& def)
{
    m_name = def.m_name;
    m_symbol = def.m_symbol;
    m_replacementSymbol = def.m_replacementSymbol;
    m_description = def.m_description;
    m_attributes = def.m_attributes;
    m_locked = def.m_locked;
    m_enabled = def.m_enabled;
    m_replacementSymbolEnabled = def.m_replacementSymbolEnabled;
    m_canModifyVirtualAttributes = def.m_canModifyVirtualAttributes;
    m_contentAttrEnabled = def.m_contentAttrEnabled;
    m_contentAttributes = def.m_contentAttributes;
}

bool wxRichTextSymbolHighlightDefinition::operator==(const wxRichTextSymbolHighlightDefinition& def) const
{
    return (
    m_name == def.m_name &&
    m_symbol == def.m_symbol &&
    m_replacementSymbol == def.m_replacementSymbol &&
    m_description == def.m_description &&
    m_attributes == def.m_attributes &&
    m_locked == def.m_locked &&
    m_enabled == def.m_enabled &&
    m_replacementSymbolEnabled == def.m_replacementSymbolEnabled &&
    m_canModifyVirtualAttributes == def.m_canModifyVirtualAttributes &&
    m_contentAttrEnabled == def.m_contentAttrEnabled &&
    m_contentAttributes == def.m_contentAttributes
        );
}

IMPLEMENT_CLASS(wxRichTextSymbolHighlightManager, wxEvtHandler)

wxRichTextSymbolHighlightManager* wxRichTextSymbolHighlightManager::sm_manager = NULL;

wxRichTextSymbolHighlightManager::~wxRichTextSymbolHighlightManager()
{
    Clear();
    sm_manager = NULL;
}

void wxRichTextSymbolHighlightManager::Init()
{
    sm_manager = this;
    m_modified = false;
}

// Delete all defs
void wxRichTextSymbolHighlightManager::Clear()
{
    m_definitions.Clear();
}

// Remove a def type
void wxRichTextSymbolHighlightManager::RemoveHighlightDefinition(const wxString& name)
{
    int idx = FindHighlightDefinition(name);
    if (idx != -1)
        m_definitions.RemoveAt(idx);
}

void wxRichTextSymbolHighlightManager::RemoveHighlightDefinition(int idx)
{
    m_definitions.RemoveAt(idx);
}

// Find a def type
int wxRichTextSymbolHighlightManager::FindHighlightDefinition(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        if (m_definitions[i].GetName() == name)
            return i;
    }
    return -1;
}

// Find a def type pointer.
wxRichTextSymbolHighlightDefinition* wxRichTextSymbolHighlightManager::FindHighlightDefinitionBySymbol(const wxString& symbol) const
{
    wxRichTextSymbolHighlightHashMap::const_iterator it = m_hashMap.find(symbol);
    if (it != m_hashMap.end())
    {
        int i = it->second;
        if (i < (int) m_definitions.GetCount())
        {
            if (m_definitions[i].IsEnabled())
                return & m_definitions[i];
        }
    }
#if 0
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        if (m_definitions[i].GetSymbol() == symbol)
        {
            if (m_definitions[i].IsEnabled())
                return & m_definitions[i];
            else
                return NULL;
        }
    }
#endif
    return NULL;
}

// Find a def type pointer.
wxRichTextSymbolHighlightDefinition* wxRichTextSymbolHighlightManager::FindHighlightDefinitionByName(const wxString& name) const
{
    wxRichTextSymbolHighlightHashMap::const_iterator it = m_hashMapNames.find(name);
    if (it != m_hashMapNames.end())
    {
        int i = it->second;
        if (i < (int) m_definitions.GetCount())
        {
            if (m_definitions[i].IsEnabled())
                return & m_definitions[i];
        }
    }
#if 0
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        if (m_definitions[i].GetName() == name)
        {
            if (m_definitions[i].IsEnabled())
                return & m_definitions[i];
            else
                return NULL;
        }
    }
#endif
    return NULL;
}

void wxRichTextSymbolHighlightManager::Copy(const wxRichTextSymbolHighlightManager& manager)
{
    m_definitions = manager.m_definitions;
}

int CompareHighlightDefinitions(wxRichTextSymbolHighlightDefinition** item1, wxRichTextSymbolHighlightDefinition** item2)
{
    wxString str1((*item1)->GetName());
    wxString str2((*item2)->GetName());
    return wxStricmp(str1.c_str(), str2.c_str());
}

void wxRichTextSymbolHighlightManager::Sort()
{
    m_definitions.Sort(CompareHighlightDefinitions);

    Hash();
}

void wxRichTextSymbolHighlightManager::Hash()
{
    m_hashMap.clear();
    m_hashMapNames.clear();
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        m_hashMap[m_definitions[i].GetSymbol()] = (int) i;
        m_hashMapNames[m_definitions[i].GetName()] = (int) i;
    }
}

// Load def definitions
bool wxRichTextSymbolHighlightManager::Load(wxInputStream& stream)
{
    m_definitions.Clear();
    if (!stream.Eof())
    {
        wxDataInputStreamEx dataStream(stream);
        wxDataStreamHelper helper(stream, dataStream);
        wxVariant var;
        int count = 0;
        while (helper.Read(var))
        {
            wxString name(var.GetName());
            if (name == wxT("def-types-count"))
                count = (int) var.GetLong();

            var.MakeNull();
        }
        int i;
        for (i = 0; i < count; i++)
        {
            wxRichTextSymbolHighlightDefinition defType;
            while (helper.Read(var))
            {
                wxString name(var.GetName());
                if (name == wxT("def-type-name"))
                    defType.SetName(var.GetString());
                else if (name == wxT("def-type-symbol"))
                    defType.SetSymbol(var.GetString());
                else if (name == wxT("def-type-replacement-symbol"))
                    defType.SetReplacementSymbol(var.GetString());
                else if (name == wxT("def-type-description"))
                    defType.SetDescription(var.GetString());
                else if (name == wxT("def-type-locked"))
                    defType.SetLocked(var.GetBool());
                else if (name == wxT("def-type-enabled"))
                    defType.SetEnabled(var.GetBool());
                else if (name == wxT("def-type-replacement-symbol-enabled"))
                    defType.SetReplacementSymbolEnabled(var.GetBool());
                else if (name == wxT("def-type-can-modify-virtual-attributes"))
                    defType.SetCanModifyVirtualAttributes(var.GetBool());
                else if (name == wxT("def-type-attr"))
                {
                    RichTextUtilities::ReadRichTextAttributes(defType.GetAttr(), stream, dataStream, true);
                }
                else if (name == wxT("def-type-content-attr-enabled"))
                    defType.SetContentAttrEnabled(var.GetBool());
                else if (name == wxT("def-type-content-attr"))
                {
                    // Using string for further attributes, for improved file robustness when an old
                    // version uses a newer file.
                    defType.SetContentAttr(RichTextUtilities::HexStringToAttributes(var.GetString()));
                }
                
                var.MakeNull();
            }
            m_definitions.Add(defType);
        }
    }
    return true;
}

// Save def definitions
bool wxRichTextSymbolHighlightManager::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((long) m_definitions.GetCount(), wxT("def-types-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        const wxRichTextSymbolHighlightDefinition& defType = m_definitions[i];
        helper.Write(defType.GetName(), wxT("def-type-name"));
        helper.Write(defType.GetSymbol(), wxT("def-type-symbol"));
        helper.Write(defType.GetReplacementSymbol(), wxT("def-type-replacement-symbol"));
        helper.Write(defType.GetDescription(), wxT("def-type-description"));
        helper.Write(defType.IsLocked(), wxT("def-type-locked"));
        helper.Write(defType.IsEnabled(), wxT("def-type-enabled"));
        helper.Write(defType.IsReplacementSymbolEnabled(), wxT("def-type-replacement-symbol-enabled"));
        helper.Write(defType.CanModifyVirtualAttributes(), wxT("def-type-can-modify-virtual-attributes"));
        helper.Write(defType.IsContentAttrEnabled(), wxT("def-type-content-attr-enabled"));

        {
            helper.Write(wxString(), wxT("def-type-attr"));
            RichTextUtilities::WriteRichTextAttributes(defType.GetAttr(), stream, dataStream);
            RichTextUtilities::WriteRichTextBoxAttributes(defType.GetAttr(), stream, dataStream);
            helper.WriteEnd(); // write end of rich text attributes
        }

        {
            // For better file compatibility, use a string for attributes
            if (!defType.GetContentAttr().IsDefault())
            {
                wxString str = RichTextUtilities::AttributesToHexString(defType.GetContentAttr());
                helper.Write(str, wxT("def-type-content-attr"));
            }
        }

        helper.WriteEnd();
    }
    return true;
}

// Save def definitions
bool wxRichTextSymbolHighlightManager::Save(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
        return Save(stream);
    else
        return false;
}

// Load def definitions
bool wxRichTextSymbolHighlightManager::Load(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (stream.IsOk())
        return Load(stream);
    else
        return false;
}

/*!
 * wxRichTextSymbolHighlightListBox class
 */

IMPLEMENT_CLASS(wxRichTextSymbolHighlightListBox, wxHtmlListBox)

BEGIN_EVENT_TABLE(wxRichTextSymbolHighlightListBox, wxHtmlListBox)
    EVT_LEFT_DOWN(wxRichTextSymbolHighlightListBox::OnLeftDown)
END_EVENT_TABLE()

int wxRichTextSymbolHighlightListBox::sm_usageCount = 0;

#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), this)

wxRichTextSymbolHighlightListBox::wxRichTextSymbolHighlightListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
        wxHtmlListBox(parent, id, pos, size, style)
{
    m_manager = NULL;

    if (sm_usageCount == 0)
    {
        wxBitmap bitmap1;
        wxBitmap bitmap2;
        bool found = false;

#if defined(__WXOSX_COCOA__)
        // Don't use scaling if wxHTML won't respond to it (i.e. bypass forced retina scaling
        // if no actual retina display)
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
            bitmap1 = wxBitmap(checked_win_plain_xpm);
            bitmap2 = wxBitmap(unchecked_win_plain_xpm);
#endif
        }
        wxString checkedName(wxT("highlightsymbols_checked.png"));
        wxString uncheckedName(wxT("highlightsymbols_unchecked.png"));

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

        wxMemoryFSHandler::AddFile(checkedName, bitmap1, wxBITMAP_TYPE_PNG);
        wxMemoryFSHandler::AddFile(uncheckedName, bitmap2, wxBITMAP_TYPE_PNG);
    }

    sm_usageCount ++;

    SetSelectionBackground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT));
}

wxRichTextSymbolHighlightListBox::~wxRichTextSymbolHighlightListBox()
{
    sm_usageCount --;

    if (sm_usageCount == 0)
    {
        {
            wxLogNull logNull;

            wxMemoryFSHandler::RemoveFile(wxT("highlightsymbols_checked.png"));
            wxMemoryFSHandler::RemoveFile(wxT("highlightsymbols_unchecked.png"));

            wxMemoryFSHandler::RemoveFile(wxT("highlightsymbols_checked@2x.png"));
            wxMemoryFSHandler::RemoveFile(wxT("highlightsymbols_unchecked@2x.png"));
        }
    }
}

/// Returns the HTML for this item
wxString wxRichTextSymbolHighlightListBox::OnGetItem(size_t n) const
{
    wxString str;

    if (m_manager)
    {
        wxRichTextSymbolHighlightDefinition* def = m_manager->GetHighlightDefinition(n);
        if (def)
        {
            wxString name = wxGetTranslation(def->GetName());

            wxString text = DataUtilities::TextToHTML(name);

            wxString checkImage;
            wxString bgColour;
            //if (m_selections.Index(name) != wxNOT_FOUND)
            if (def->IsEnabled())
                checkImage = wxT("<img src=\"memory:highlightsymbols_checked.png\">");
            else
                checkImage = wxT("<img src=\"memory:highlightsymbols_unchecked.png\">");

            if (def->GetAttr().HasBackgroundColour())
            {
                wxString col = def->GetAttr().GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX);
                bgColour = wxT(" bgcolor=") + col;
            }
            else if (def->GetAttr().HasTextColour())
            {
                wxString col = def->GetAttr().GetTextColour().GetAsString(wxC2S_HTML_SYNTAX);
                bgColour = wxT(" bgcolor=") + col;
            }

            wxSize scaledSize = HiDPI::Scale(wxSize(20, 16), this);
            wxSize scaledSizeInner = HiDPI::Scale(wxSize(16, 16), this);
            int scaledPadding = HiDPI::Scale(6, this);

            // Relies on cellpadding in the inner table to get a colour that's not the full
            // height of the row.
            wxString textColour(UIUtilities::GetHtmlSystemTextColour());
            str = wxString::Format(wxT("<font color=\"%s\" size=-1><table border=0 cellspacing=0 cellpadding=2>\
<tr><td valign=center width=%d height=%d>%s</td><td valign=center width=%d height=%d><table cellspacing=0 cellpadding=%d>\
<tr><td valign=center width=%d height=%d %s></td></tr></table></td><td valign=center>%s</td></tr></table></font>"),
                    textColour.c_str(), scaledSize.x, scaledSize.y,
                    checkImage.c_str(),
                    scaledSizeInner.x, scaledSizeInner.y,
                    scaledPadding,
                    scaledSizeInner.x, scaledSizeInner.y,
                    bgColour.c_str(), text.c_str());
        }
    }
    else
    {
        str = wxString::Format(wxT("<b>Item %d</b>"), (int) n);
    }

    return str;
}

/// Updates the list, for example if the manager list changed
void wxRichTextSymbolHighlightListBox::UpdateDefinitions()
{
    if (m_manager)
    {
        SetItemCount(m_manager->GetCount());
        RefreshAll();
    }
}

// Get icon for index
wxRichTextSymbolHighlightDefinition* wxRichTextSymbolHighlightListBox::GetDefinition(size_t i) const
{
    if (m_manager && (int) i < m_manager->GetCount())
    {
        return m_manager->GetHighlightDefinition(i);
    }
    return NULL;
}

void wxRichTextSymbolHighlightListBox::OnLeftDown(wxMouseEvent& event)
{
#if wxCHECK_VERSION(3,0,0)
    int item = VirtualHitTest(event.GetPosition().y);
#else
    int item = HitTest(event.GetPosition());
#endif

    if ( item != wxNOT_FOUND && (event.GetPosition().x < HiDPI::Scale(25, this)))
    {
        if (m_manager)
        {
            wxRichTextSymbolHighlightDefinition* def = m_manager->GetHighlightDefinition((size_t) item);
            if (def)
            {
                bool wasSelected = def->IsEnabled();
                def->SetEnabled(!wasSelected);
                m_manager->SetModified(true);

                //Select(def->GetName(), ! wasSelected, true);
                //RefreshAll();
#if wxCHECK_VERSION(2,9,0)
                RefreshRow(item);
#else
                RefreshLine(item);
#endif

                wxCommandEvent cmdEvent(wxEVT_COMMAND_CHECKLISTBOX_TOGGLED, GetId());
                GetEventHandler()->ProcessEvent(cmdEvent);
            }
        }
    }

    event.Skip();
}

/*
 * wxRichTextSymbolHighlightPropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextSymbolHighlightPropertiesDialog, wxScrollingDialog )


/*
 * wxRichTextSymbolHighlightPropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextSymbolHighlightPropertiesDialog, wxScrollingDialog )

////@begin wxRichTextSymbolHighlightPropertiesDialog event table entries
    EVT_UPDATE_UI( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_NAME, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogNameUpdate )
    EVT_TEXT( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolUpdate )
    EVT_BUTTON( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolSetClick )
    EVT_UPDATE_UI( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolSetUpdate )
    EVT_TEXT( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolUpdate )
    EVT_BUTTON( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolSetClick )
    EVT_UPDATE_UI( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolSetUpdate )
    EVT_BUTTON( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_ATTRIBUTES, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSetAttributesClick )
    EVT_BUTTON( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_ATTRIBUTES, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogResetAttributesClick )
    EVT_BUTTON( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSetContentAttributesClick )
    EVT_UPDATE_UI( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSetContentAttributesUpdate )
    EVT_BUTTON( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogResetContentAttributesClick )
    EVT_UPDATE_UI( ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES, wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogResetContentAttributesUpdate )
    EVT_BUTTON( wxID_OK, wxRichTextSymbolHighlightPropertiesDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxRichTextSymbolHighlightPropertiesDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextSymbolHighlightPropertiesDialog::OnHelpUpdate )
////@end wxRichTextSymbolHighlightPropertiesDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextSymbolHighlightPropertiesDialog::sm_uiCustomization = NULL;
long               wxRichTextSymbolHighlightPropertiesDialog::sm_helpId = -1;

/*
 * wxRichTextSymbolHighlightPropertiesDialog constructors
 */

wxRichTextSymbolHighlightPropertiesDialog::wxRichTextSymbolHighlightPropertiesDialog()
{
    Init();
}

wxRichTextSymbolHighlightPropertiesDialog::wxRichTextSymbolHighlightPropertiesDialog( const wxRichTextSymbolHighlightDefinition& def, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(def, parent, id, caption, pos, size, style);
}


/*
 * wxRichTextSymbolHighlightPropertiesDialog creator
 */

bool wxRichTextSymbolHighlightPropertiesDialog::Create( const wxRichTextSymbolHighlightDefinition& def, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_definition = def;

////@begin wxRichTextSymbolHighlightPropertiesDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextSymbolHighlightPropertiesDialog creation
    return true;
}


/*
 * wxRichTextSymbolHighlightPropertiesDialog destructor
 */

wxRichTextSymbolHighlightPropertiesDialog::~wxRichTextSymbolHighlightPropertiesDialog()
{
////@begin wxRichTextSymbolHighlightPropertiesDialog destruction
////@end wxRichTextSymbolHighlightPropertiesDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextSymbolHighlightPropertiesDialog::Init()
{
    m_ignoreUpdates = false;
////@begin wxRichTextSymbolHighlightPropertiesDialog member initialisation
    m_highlightNameCtrl = NULL;
    m_symbolCtrl = NULL;
    m_replacementSymbolCtrl = NULL;
    m_styleButtonSizer = NULL;
    m_setContentStyle = NULL;
    m_resetContentStyle = NULL;
    m_previewCtrl = NULL;
////@end wxRichTextSymbolHighlightPropertiesDialog member initialisation
}

/*
 * Control creation for wxRichTextSymbolHighlightPropertiesDialog
 */

void wxRichTextSymbolHighlightPropertiesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextSymbolHighlightPropertiesDialog content construction
    wxRichTextSymbolHighlightPropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Highlight name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_highlightNameCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(167, -1)), 0 );
    m_highlightNameCtrl->SetHelpText(_("The name of the highlight item."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        m_highlightNameCtrl->SetToolTip(_("The name of the highlight item."));
    itemBoxSizer3->Add(m_highlightNameCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer6 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer6, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Symbol to highlight:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText7, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer8, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_symbolCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_symbolCtrl->SetHelpText(_("The symbol to highlight."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        m_symbolCtrl->SetToolTip(_("The symbol to highlight."));
    itemBoxSizer8->Add(m_symbolCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton10->SetHelpText(_("Choose a symbol."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Choose a symbol."));
    itemBoxSizer8->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Replacement symbol:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText11, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer12, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_replacementSymbolCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_replacementSymbolCtrl->SetHelpText(_("An optional symbol to replace the highlighted symbol."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        m_replacementSymbolCtrl->SetToolTip(_("An optional symbol to replace the highlighted symbol."));
    itemBoxSizer12->Add(m_replacementSymbolCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton14->SetHelpText(_("Choose a symbol."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Choose a symbol."));
    itemBoxSizer12->Add(itemButton14, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_styleButtonSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(m_styleButtonSizer, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton16 = new wxButton( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_ATTRIBUTES, _("&Set Style"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Changes the highlighting style."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Changes the highlighting style."));
    m_styleButtonSizer->Add(itemButton16, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton17 = new wxButton( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_ATTRIBUTES, _("&Reset Style"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Resets the highlighting style."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Resets the highlighting style."));
    m_styleButtonSizer->Add(itemButton17, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_setContentStyle = new wxButton( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES, _("Set C&ontent Style"), wxDefaultPosition, wxDefaultSize, 0 );
    m_setContentStyle->SetHelpText(_("Changes the style for associated content, such as commented text."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        m_setContentStyle->SetToolTip(_("Changes the style for associated content, such as commented text."));
    m_styleButtonSizer->Add(m_setContentStyle, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_resetContentStyle = new wxButton( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES, _("Rese&t Content Style"), wxDefaultPosition, wxDefaultSize, 0 );
    m_resetContentStyle->SetHelpText(_("Resets the style for associated content, such as commented text."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        m_resetContentStyle->SetToolTip(_("Resets the style for associated content, such as commented text."));
    m_styleButtonSizer->Add(m_resetContentStyle, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText20 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Preview:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText20, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_previewCtrl = new wxRichTextCtrl( itemDialog1, ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_PREVIEW, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, 37)), wxTE_READONLY|wxWANTS_CHARS|UIUtilities::GetControlBorderStyle() );
    itemBoxSizer3->Add(m_previewCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine22 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine22, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer23 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer23, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton24 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton24->SetHelpText(_("Confirms your changes."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        itemButton24->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer23->AddButton(itemButton24);

    wxButton* itemButton25 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetHelpText(_("Cancels your changes."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer23->AddButton(itemButton25);

    wxButton* itemButton26 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton26->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips())
        itemButton26->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer23->AddButton(itemButton26);

    itemStdDialogButtonSizer23->Realize();

    // Set validators
    m_highlightNameCtrl->SetValidator( wxGenericValidator(& m_definition.m_name) );
    m_symbolCtrl->SetValidator( wxGenericValidator(& m_definition.m_symbol) );
    m_replacementSymbolCtrl->SetValidator( wxGenericValidator(& m_definition.m_replacementSymbol) );
////@end wxRichTextSymbolHighlightPropertiesDialog content construction

    m_highlightNameCtrl->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextSymbolHighlightPropertiesDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

bool wxRichTextSymbolHighlightPropertiesDialog::TransferDataToWindow()
{
    m_ignoreUpdates = true;
    wxScrollingDialog::TransferDataToWindow();
    m_ignoreUpdates = false;
    
    UpdatePreview();

    return true;
}

void wxRichTextSymbolHighlightPropertiesDialog::UpdatePreview()
{
    TransferDataFromWindow();

#ifdef wxHAVE_RICHTEXT2
    m_previewCtrl->SetFocusObject(& m_previewCtrl->GetBuffer());
#endif
    m_previewCtrl->Clear();
    
    wxString symbol;
    if (!m_definition.GetReplacementSymbol().IsEmpty())
        symbol = m_definition.GetReplacementSymbol();
    else
        symbol = m_definition.GetSymbol();

    wxRichTextAttr attr = m_definition.GetAttr();

#ifdef wxHAVE_RICHTEXT2
    if (symbol.IsEmpty() || !attr.GetTextBoxAttr().IsDefault())
    {
        if (!attr.GetTextBoxAttr().IsDefault())
        {
            wxRichTextBox* box = m_previewCtrl->WriteTextBox(attr);
            box->GetParent()->GetAttributes().SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
            m_previewCtrl->SetFocusObject(box);
        }

        // Also serve to ensure this gets applied as a paragraph style, so
        // borders show.
        attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
        attr.SetParagraphSpacingAfter(0);
        attr.SetParagraphSpacingBefore(0);

        wxRichTextAttr paraAttr(attr);
        paraAttr.GetTextBoxAttr().Reset();

        // Have to draw the text on its own if we have box attributes,
        // since they must be drawn around the whole paragraph.
        if (symbol.IsEmpty())
            symbol = wxT("ABCdef");
        m_previewCtrl->WriteText(symbol);
        m_previewCtrl->SetStyle(0, symbol.Length()+1, paraAttr);

        m_previewCtrl->SetFocusObject(NULL);
    }
    else
#endif
    if (!symbol.IsEmpty())
    {    
        wxString first = wxT("abcd ");
        wxString last = wxT(" efgh");
        int len1 = first.Length();

        wxString text;

        int len = symbol.Length();
        if (len > 0)
            text = first + symbol + last;

        m_previewCtrl->SetValue(text);        
        m_previewCtrl->SetStyle(len1, len1+len, attr);

        wxRichTextAttr attr2;
        attr2.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
        attr2.SetParagraphSpacingAfter(0);
        attr2.SetParagraphSpacingBefore(0);
        m_previewCtrl->SetStyle(0, m_previewCtrl->GetLastPosition()+1, attr2);        
    }

    if (m_definition.IsContentAttrEnabled())
    {
        m_previewCtrl->SetInsertionPointEnd();
        m_previewCtrl->SetDefaultStyle(wxRichTextAttr());
        m_previewCtrl->Newline();
        int pos = m_previewCtrl->GetLastPosition();
        m_previewCtrl->WriteText(_("Content style"));
        wxRichTextAttr attr;
        attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
        attr.SetParagraphSpacingAfter(0);
        attr.SetParagraphSpacingBefore(10);
        m_previewCtrl->SetStyleEx(wxRichTextRange(pos, m_previewCtrl->GetLastPosition()+1), attr, wxRICHTEXT_SETSTYLE_RESET);
        m_previewCtrl->SetStyle(pos, m_previewCtrl->GetLastPosition()+1, m_definition.GetContentAttr());
    }
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextSymbolHighlightPropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextSymbolHighlightPropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextSymbolHighlightPropertiesDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextSymbolHighlightPropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextSymbolHighlightPropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextSymbolHighlightPropertiesDialog icon retrieval
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolSetClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString currentFontName = GetFont().GetFaceName();
    wxSymbolPickerDialog dlg(m_symbolCtrl->GetValue(), wxEmptyString, currentFontName, this);

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            m_symbolCtrl->SetValue(dlg.GetSymbol());
            UpdatePreview();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolSetClick( wxCommandEvent& event )
{
    wxString currentFontName = GetFont().GetFaceName();
    wxSymbolPickerDialog dlg(m_replacementSymbolCtrl->GetValue(), wxEmptyString, currentFontName, this);

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            m_replacementSymbolCtrl->SetValue(dlg.GetSymbol());
            UpdatePreview();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_ATTRIBUTES
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSetAttributesClick( wxCommandEvent& WXUNUSED(event) )
{
    int pages = wxRICHTEXT_FORMAT_FONT;
#ifdef wxHAVE_RICHTEXT2
    pages |= wxRICHTEXT_FORMAT_BORDERS;
#endif
    wxRichTextFormattingDialog formatDlg(pages, GetParent(), GetTitle());
    wxRichTextCustomColours customColours(& formatDlg);
    formatDlg.SetAttributes(m_definition.GetAttr());
    
    if (formatDlg.ShowModal() == wxID_OK)
    {
        m_definition.SetAttr(formatDlg.GetAttributes());
        
        UpdatePreview();
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (m_ignoreUpdates)
        return;
    UpdatePreview();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (m_ignoreUpdates)
        return;
    UpdatePreview();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnOkClick( wxCommandEvent& event )
{
    if (m_highlightNameCtrl->GetValue().IsEmpty())
    {
        wxMessageBox(_("Please enter a name for this item."), _("Highlight Properties"), wxOK|wxICON_INFORMATION, this);
        return;
    }
    
    event.Skip();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_NAME
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_definition.IsLocked());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_definition.IsLocked());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_definition.IsReplacementSymbolEnabled());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSymbolSetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_definition.IsLocked());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolSetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_definition.IsReplacementSymbolEnabled());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_ATTRIBUTES
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogResetAttributesClick( wxCommandEvent& event )
{
    m_definition.SetAttr(wxRichTextAttr());

    UpdatePreview();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSetContentAttributesClick( wxCommandEvent& event )
{
    int pages = wxRICHTEXT_FORMAT_FONT;
    wxRichTextFormattingDialog formatDlg(pages, GetParent(), GetTitle());
    wxRichTextCustomColours customColours(& formatDlg);
    formatDlg.SetAttributes(m_definition.GetContentAttr());
    
    if (formatDlg.ShowModal() == wxID_OK)
    {
        m_definition.SetContentAttr(formatDlg.GetAttributes());
        
        UpdatePreview();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogSetContentAttributesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_definition.IsContentAttrEnabled());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogResetContentAttributesClick( wxCommandEvent& event )
{
    m_definition.SetContentAttr(wxRichTextAttr());

    UpdatePreview();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES
 */

void wxRichTextSymbolHighlightPropertiesDialog::OnRichtextsymbolhighlightpropertiesdialogResetContentAttributesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_definition.IsContentAttrEnabled());
}
