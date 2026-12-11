/////////////////////////////////////////////////////////////////////////////
// Name:        richtextactivespellcheck.cpp
// Purpose:     Active spellchecking (check as you type).
//              Derive from wxRichTextActiveSpellcheck to implement
//              per application.
// Author:      Julian Smart
// Modified by:
// Created:     2021-09-11
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/richtext/richtextctrl.h"

#include "richtextutils/richtextactivespellcheck.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextcontainer.h"

IMPLEMENT_CLASS(wxRichTextActiveSpellCheck, wxObject)

wxRichTextActiveSpellCheck* wxRichTextActiveSpellCheck::sm_activeSpellCheck = NULL;

// Call this from within your OnCharacter function to check for typos.
bool wxRichTextActiveSpellCheck::ApplyLocalSpellCheck(wxRichTextCtrlEx* ctrl, long pos, wxChar charPressed)
{
    // Apply per paragraph
    if (ctrl && ctrl->GetFocusObject())
    {
        long paraPos = pos;
        if (charPressed == 10)
            paraPos --;

        wxRichTextParagraph* para = ctrl->GetFocusObject()->GetParagraphAtPosition(paraPos, false /* caret position? */);
        if (para)
        {
            wxRichTextRange range = para->GetRange();
            wxRichTextRange rangeChanged;
            if (ApplyMarkup(* ctrl->GetFocusObject(), ctrl->GetFocusObject(), pos, true, true, range, rangeChanged))
            {
                // TODO: may have to explicitly layout all content
                wxRichTextDrawingContext context(& ctrl->GetBuffer());
                ctrl->GetBuffer().Defragment(context);
                ctrl->GetBuffer().Invalidate(rangeChanged);
                ctrl->Refresh(false);

                return true;
            }
        }
    }

    // No markup changed
    return false;
}

// Call to apply the spellcheck to the whole control.
bool wxRichTextActiveSpellCheck::ApplyGlobalSpellCheck(wxRichTextCtrlEx* ctrl, long pos)
{
    if (ctrl)
    {
        wxRichTextRange rangeChanged;

        // Don't omit marking the text under caret if we're not focused, since we're evidently not typing
        if (wxWindow::FindFocus() != ctrl)
            pos = -1;

        if (ApplyMarkup(ctrl->GetBuffer(), ctrl->GetFocusObject(), pos, true, true, wxRICHTEXT_NONE, rangeChanged))
        {
            ctrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
            ctrl->Refresh(false);

            return true;
        }
    }

    // No markup changed
    return false;
}

// Call to apply the spellcheck to the whole buffer.
bool wxRichTextActiveSpellCheck::ApplyGlobalSpellCheck(wxRichTextBuffer& buffer)
{
    wxRichTextRange rangeChanged;
    if (ApplyMarkup(buffer, NULL, -1, true, true, wxRICHTEXT_NONE, rangeChanged))
    {
        wxRichTextDrawingContext context(& buffer);
        buffer.Defragment(context);

        return true;
    }

    // No markup changed
    return false;
}

// Remove markup
bool wxRichTextActiveSpellCheck::RemoveMarkup(wxRichTextBuffer& buffer)
{
    wxRichTextRange rangeChanged;
    if (ApplyMarkup(buffer, NULL, -1, false, true, wxRICHTEXT_NONE, rangeChanged))
    {
        wxRichTextDrawingContext context(& buffer);
        buffer.Defragment(context);

        return true;
    }

    // No markup changed
    return false;
}

// Create menu
wxMenu* wxRichTextActiveSpellCheck::CreateMenu(wxRichTextActiveSpellCheckHelper& helper, wxMenu* originalContextMenu)
{
    wxMenu* menu = new wxMenu;

    if (helper.GetSuggestions().GetCount() > 0)
    {
        size_t maxCount = wxMin((size_t) wxRichTextActiveSpellCheck::Get()->GetMaximumSuggestionCount(), helper.GetSuggestions().GetCount());
        size_t i;
        for (i = 0; i < maxCount; i++)
        {
            wxString suggestion(helper.GetSuggestions()[i]);
            // Escape ampersand as it means hotkey in a menu item
            suggestion.Replace(wxT("&"), wxT("&&"));
            menu->Append(wxID_RICHTEXT_SPELLCHECK_SUGGESTION1 + i, suggestion);
        }
        menu->AppendSeparator();
    }

    menu->Append(wxID_RICHTEXT_SPELLCHECK_ADD, _("&Add"));
    menu->Append(wxID_RICHTEXT_SPELLCHECK_IGNORE, _("&Ignore"));
    menu->Append(wxID_RICHTEXT_SPELLCHECK_WEB, _("&Web"));
    menu->AppendSeparator();
    // Not implementing this at present because we can't precisely check spelling from a wxRTC and cursor position.
    //menu->Append(wxID_RICHTEXT_SPELLCHECK_DIALOG, _("&Spelling..."));
    menu->Append(wxID_RICHTEXT_SPELLCHECK_OPTIONS, _("&Options..."));
    menu->AppendSubMenu(originalContextMenu, _("&More"));
    
    return menu;
}

// Process menu events. Return true if processed.
bool wxRichTextActiveSpellCheck::OnMenu(wxRichTextActiveSpellCheckHelper& helper, wxCommandEvent& event)
{
    if (event.GetId() >= wxID_RICHTEXT_SPELLCHECK_SUGGESTION1 && event.GetId() <= wxID_RICHTEXT_SPELLCHECK_SUGGESTION5)
    {
        // Replace with suggestion
        wxString word = helper.GetSuggestions()[event.GetId() - wxID_RICHTEXT_SPELLCHECK_SUGGESTION1];

        if (helper.GetSpellCheckContextObject())
        {
            helper.GetControl()->SetFocusObject(helper.GetSpellCheckContextObject()->GetContainer());
            wxRichTextRange range(helper.GetWordPosition(), helper.GetWordPosition() + helper.GetWord().Length());
            helper.GetControl()->BeginBatchUndo(_("Replace Word"));
            helper.GetControl()->Delete(range);
            helper.GetControl()->WriteText(word);
            helper.GetControl()->EndBatchUndo();

            helper.Refresh();

            UpdateForCorrection(helper.GetControl(), helper.GetWord());
        }

        return true;
    }
    else if (event.GetId() == wxID_RICHTEXT_SPELLCHECK_ADD)
    {
        AddWord(helper.GetControl(), helper.GetWord());

        helper.Refresh();

        UpdateForCorrection(helper.GetControl(), helper.GetWord());
        
        return true;
    }
    else if (event.GetId() == wxID_RICHTEXT_SPELLCHECK_IGNORE)
    {
        IgnoreWord(helper.GetControl(), helper.GetWord());

        helper.Refresh();

        UpdateForCorrection(helper.GetControl(), helper.GetWord());
        
        return true;
    }
    else if (event.GetId() == wxID_RICHTEXT_SPELLCHECK_DIALOG)
    {
        ShowDialog(helper.GetControl());
        
        helper.Refresh();
        return true;
    }
    else if (event.GetId() == wxID_RICHTEXT_SPELLCHECK_OPTIONS)
    {
        if (ShowOptions(helper.GetControl()))
            helper.Refresh();
        return true;
    }
    else if (event.GetId() == wxID_RICHTEXT_SPELLCHECK_WEB)
    {
        SearchWeb(helper.GetControl(), helper.GetWord());
        return true;
    }
    else
        return false; // not processed
}

bool wxRichTextActiveSpellCheck::OnUpdateMenu(wxRichTextActiveSpellCheckHelper& helper, wxUpdateUIEvent& event)
{
    return true;
}

/// wxRichTextActiveSpellCheckHelper

// Inform that a character event happened
bool wxRichTextActiveSpellCheckHelper::InformCharacter(long pos, wxChar ch)
{
    if (wxRichTextActiveSpellCheck::Get() && wxRichTextActiveSpellCheck::Get()->IsEnabled())
    {
        // If we have no pending updates, and we're about to process the local spellcheck, then
        // don't initiate/continue a delayed update, since it's not necessary.
        // If, however, we have an update pending, and we are processing immediately, then delay the
        // the next full update by the current delay value so it doesn't quickly do a full update.
        if (((wxRichTextActiveSpellCheck::Get()->GetUpdateMode() & wxRichTextActiveSpellCheck::DelayedUpdate)) &&
            (!(wxRichTextActiveSpellCheck::Get()->GetUpdateMode() & wxRichTextActiveSpellCheck::ImmediateUpdate)) ||
            (m_pendingUpdate != 0))
        {
            m_pendingUpdate = wxGetLocalTimeMillis();
        }

        if (GetControl() && wxRichTextActiveSpellCheck::Get()->GetUpdateMode() & wxRichTextActiveSpellCheck::ImmediateUpdate)
        {
            wxRichTextActiveSpellCheck::Get()->ApplyLocalSpellCheck(GetControl(), pos, ch);
        }
    }

    return true;
}

// Call when content was updated in some other way, e.g. paste
bool wxRichTextActiveSpellCheckHelper::InformEdit()
{
    if (wxRichTextActiveSpellCheck::Get() && wxRichTextActiveSpellCheck::Get()->IsEnabled() && (wxRichTextActiveSpellCheck::Get()->GetUpdateMode() & wxRichTextActiveSpellCheck::DelayedUpdate))
    {
        m_pendingUpdate = wxGetLocalTimeMillis();
    }

    return true;
}

// Call from OnIdle handler
bool wxRichTextActiveSpellCheckHelper::ProcessIdle()
{
    if (m_pendingUpdate != 0 && wxRichTextActiveSpellCheck::Get() && wxRichTextActiveSpellCheck::Get()->IsEnabled() && (wxGetLocalTimeMillis() > (m_pendingUpdate + wxRichTextActiveSpellCheck::Get()->GetUpdateDelay())))
    {
        ProcessPendingUpdate();
    }

    return true;
}

// Call to process any pending update immediately
bool wxRichTextActiveSpellCheckHelper::ProcessPendingUpdate()
{
    if (wxRichTextActiveSpellCheck::Get() && m_pendingUpdate != 0)
    {
        m_pendingUpdate = 0;

        wxRichTextActiveSpellCheck::Get()->ApplyGlobalSpellCheck(GetControl(), GetControl()->GetCaretPosition()+1);
    }

    return true;
}

// Refresh immediately
bool wxRichTextActiveSpellCheckHelper::Refresh(bool all)
{
    if (wxRichTextActiveSpellCheck::Get())
    {
        m_pendingUpdate = 0;

        wxRichTextActiveSpellCheck::Get()->ApplyGlobalSpellCheck(GetControl(), all ? -1 : GetControl()->GetCaretPosition()+1);
    }

    return true;
}

// Process the menu, returning a new menu if we returned a special menu, with
// the old menu appended as a submenu.
wxMenu* wxRichTextActiveSpellCheckHelper::PossiblyCreateSpellingMenu(wxMenu* originalContextMenu, const wxPoint& pt)
{
    if (!GetControl())
        return NULL;

    wxRichTextObject* obj = RichTextUtilities::FindLeafObjectForContextMenuEvent(GetControl(), pt);
    if (wxRichTextActiveSpellCheck::Get() && obj && obj->GetProperties().HasProperty(wxT("_spell-markup")))
    {
        m_word = obj->GetProperties().GetPropertyString(wxT("_spell-markup"));

        // Find the first object with this property, in case it comprises several objects

        wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
        if (parent)
        {
            wxRichTextObjectList::compatibility_iterator node = parent->GetChildren().Find(obj);
            while (node)
            {
                wxRichTextObject* o = node->GetData();
                if (o->GetProperties().HasProperty(wxT("_spell-markup")) && o->GetProperties().GetPropertyString(wxT("_spell-markup")) == m_word)
                {
                    obj = o;
                    node = node->GetPrevious();
                }
                else
                    break;
            }
        }

        m_spellCheckContextObject = obj;

        m_wordPosition = obj->GetRange().GetStart();
        m_suggestions = wxRichTextActiveSpellCheck::Get()->GetSuggestions(m_word);

        wxMenu* menu = wxRichTextActiveSpellCheck::Get()->CreateMenu(*this, originalContextMenu);
        return menu;
    }
    else
        return NULL;
}

// Process menu events
void wxRichTextActiveSpellCheckHelper::OnMenu(wxCommandEvent& event)
{
    if (wxRichTextActiveSpellCheck::Get())
        wxRichTextActiveSpellCheck::Get()->OnMenu(*this, event);
}

void wxRichTextActiveSpellCheckHelper::OnUpdateMenu(wxUpdateUIEvent& event)
{
    // Nothing to do AFAIK: all options should be valid
    if (wxRichTextActiveSpellCheck::Get())
        wxRichTextActiveSpellCheck::Get()->OnUpdateMenu(*this, event);
}
