/////////////////////////////////////////////////////////////////////////////
// Name:        richtextautostyles.cpp
// Purpose:     Helper class for implementing automatic styles
// Author:      Julian Smart
// Modified by:
// Created:     2007-10-03
// RCS-ID:      $Id: richtextautostyles.cpp,v 1.4 2007/11/03 20:18:49 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/datstrm.h"

#if wxUSE_RICHTEXT
#include "wx/richtext/richtextctrl.h"

#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextfootnotes.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextimagefield.h"
#endif
#include "datautils/datautils.h"

#ifdef wxHAVE_RICHTEXT2
#define wxHAVE_CONTINUATION 1
#else
#define wxHAVE_CONTINUATION 1
#endif

// Remove attributes
#if !defined(wxHAVE_RICHTEXT2) && !wxCHECK_VERSION(2,9,0)
bool wxRichTextRemoveStyle(wxRichTextAttr& destStyle, const wxRichTextAttr& style)
{
    int flags = style.GetFlags();
    int destFlags = destStyle.GetFlags();

    // We must treat text effects specially, since we must remove only some.
    if (style.HasTextEffects() && (style.GetTextEffectFlags() != 0))
    {
        int newTextEffectFlags = destStyle.GetTextEffectFlags() & ~style.GetTextEffectFlags();
        int newTextEffects = destStyle.GetTextEffects() & ~style.GetTextEffectFlags();
        destStyle.SetTextEffects(newTextEffects);
        destStyle.SetTextEffectFlags(newTextEffectFlags);

        // Don't remove wxTEXT_ATTR_EFFECTS unless the resulting flags are zero
        if (newTextEffectFlags != 0)
            flags &= ~wxTEXT_ATTR_EFFECTS;
    }

    destStyle.SetFlags(destFlags & ~flags);

    return true;
}
#endif

#if !defined(wxHAVE_RICHTEXT2)
bool wxTextAttrEqPartial(const wxRichTextAttr& attr1, const wxRichTextAttr& attr2, int flags)
{
    if ((flags & wxTEXT_ATTR_TEXT_COLOUR) && attr1.GetTextColour() != attr2.GetTextColour())
        return false;

    if ((flags & wxTEXT_ATTR_BACKGROUND_COLOUR) && attr1.GetBackgroundColour() != attr2.GetBackgroundColour())
        return false;

    if ((flags & wxTEXT_ATTR_FONT_FACE) && 
        attr1.GetFontFaceName() != attr2.GetFontFaceName())
        return false;

    if ((flags & wxTEXT_ATTR_FONT_SIZE) &&
        attr1.GetFontSize() != attr2.GetFontSize())
        return false;

    if ((flags & wxTEXT_ATTR_FONT_WEIGHT) &&
        attr1.GetFontWeight() != attr2.GetFontWeight())
        return false;

    if ((flags & wxTEXT_ATTR_FONT_ITALIC) &&
        attr1.GetFontStyle() != attr2.GetFontStyle())
        return false;

    if ((flags & wxTEXT_ATTR_FONT_UNDERLINE) &&
        attr1.GetFontUnderlined() != attr2.GetFontUnderlined())
        return false;

    if ((flags & wxTEXT_ATTR_URL) && attr1.GetURL() != attr2.GetURL())
        return false;

    if ((flags & wxTEXT_ATTR_ALIGNMENT) && attr1.GetAlignment() != attr2.GetAlignment())
        return false;

    if ((flags & wxTEXT_ATTR_LEFT_INDENT) &&
        ((attr1.GetLeftIndent() != attr2.GetLeftIndent()) || (attr1.GetLeftSubIndent() != attr2.GetLeftSubIndent())))
        return false;

    if ((flags & wxTEXT_ATTR_RIGHT_INDENT) &&
        (attr1.GetRightIndent() != attr2.GetRightIndent()))
        return false;

    if ((flags & wxTEXT_ATTR_PARA_SPACING_AFTER) &&
        (attr1.GetParagraphSpacingAfter() != attr2.GetParagraphSpacingAfter()))
        return false;

    if ((flags & wxTEXT_ATTR_PARA_SPACING_BEFORE) &&
        (attr1.GetParagraphSpacingBefore() != attr2.GetParagraphSpacingBefore()))
        return false;

    if ((flags & wxTEXT_ATTR_LINE_SPACING) &&
        (attr1.GetLineSpacing() != attr2.GetLineSpacing()))
        return false;

    if ((flags & wxTEXT_ATTR_CHARACTER_STYLE_NAME) &&
        (attr1.GetCharacterStyleName() != attr2.GetCharacterStyleName()))
        return false;

    if ((flags & wxTEXT_ATTR_PARAGRAPH_STYLE_NAME) &&
        (attr1.GetParagraphStyleName() != attr2.GetParagraphStyleName()))
        return false;

    if ((flags & wxTEXT_ATTR_LIST_STYLE_NAME) &&
        (attr1.GetListStyleName() != attr2.GetListStyleName()))
        return false;

    if ((flags & wxTEXT_ATTR_BULLET_STYLE) &&
        (attr1.GetBulletStyle() != attr2.GetBulletStyle()))
         return false;

    if ((flags & wxTEXT_ATTR_BULLET_NUMBER) &&
        (attr1.GetBulletNumber() != attr2.GetBulletNumber()))
         return false;

    if ((flags & wxTEXT_ATTR_BULLET_TEXT) &&
        (attr1.GetBulletText() != attr2.GetBulletText()) &&
        (attr1.GetBulletFont() != attr2.GetBulletFont()))
         return false;

    if ((flags & wxTEXT_ATTR_BULLET_NAME) &&
        (attr1.GetBulletName() != attr2.GetBulletName()))
         return false;

    if ((flags & wxTEXT_ATTR_TABS) &&
        !wxRichTextTabsEq(attr1.GetTabs(), attr2.GetTabs()))
        return false;

    if ((flags & wxTEXT_ATTR_PAGE_BREAK) &&
        (attr1.HasPageBreak() != attr2.HasPageBreak()))
         return false;

    if (flags & wxTEXT_ATTR_EFFECTS)
    {
        if (attr1.HasTextEffects() != attr2.HasTextEffects())
            return false;
        if (!wxRichTextBitlistsEqPartial(attr1.GetTextEffects(), attr2.GetTextEffects(), attr2.GetTextEffectFlags()))
            return false;
    }

    if ((flags & wxTEXT_ATTR_OUTLINE_LEVEL) &&
        (attr1.GetOutlineLevel() != attr2.GetOutlineLevel()))
         return false;

    return true;
}
#endif

// Avoids failing due to base style having box attributes
#ifdef wxHAVE_RICHTEXT2
bool wxTextAttrEqPartialNoBoxAttr(const wxRichTextAttr& attr1, const wxRichTextAttr& attr2, int flags)
{
    wxRichTextAttr attr3 = attr1;
    wxRichTextAttr attr4 = attr2;
    attr3.GetTextBoxAttr().Reset();
    attr4.GetTextBoxAttr().Reset();
    attr4.SetFlags(flags);
    return attr3.EqPartial(attr4, false /* strong test */);
}
#else
inline bool wxTextAttrEqPartialNoBoxAttr(const wxRichTextAttr& attr1, const wxRichTextAttr& attr2, int flags)
{
    wxRichTextAttr attr3(attr2);
    attr3.SetFlags(flags);
    return RichTextUtilities::EqPartial(attr1, attr3, false /* strong test */);
}
#endif

/*!
 * wxAutomaticStylesHelper implements a version of SetStyle that adds or removes automatic
 * styles, instead of just applying local attributes.
 */

wxAutomaticStylesHelper::wxAutomaticStylesHelper(wxRichTextCtrl* richTextCtrl)
{
    m_richTextCtrl = richTextCtrl;
    m_buffer = & richTextCtrl->GetBuffer();
    m_focusObject = m_buffer;
#ifdef wxHAVE_RICHTEXT2
    if (richTextCtrl)
        m_focusObject = richTextCtrl->GetFocusObject();
#endif
    m_containerWindow = NULL;

    // Find container for furture operations
    if (richTextCtrl)
    {
        wxWindow* w = richTextCtrl->GetParent();
        while (w)
        {
            wxRichTextEditorContainerWindow* container = wxDynamicCast(w, wxRichTextEditorContainerWindow);
            if (container)
            {
                m_containerWindow = container;
                w = NULL;
                break;
            }
            else
                w = w->GetParent();
        }
    }
}

wxAutomaticStylesHelper::wxAutomaticStylesHelper(wxRichTextBuffer* buffer)
{
    m_buffer = buffer;
    if (buffer)
        m_richTextCtrl = buffer->GetRichTextCtrl();
    else
        m_richTextCtrl = NULL;
    m_containerWindow = NULL;
    m_focusObject = buffer;
}

wxAutomaticStylesHelper::wxAutomaticStylesHelper(wxRichTextParagraphLayoutBox* box)
{
    m_richTextCtrl = NULL;
    m_containerWindow = NULL;
    m_buffer = box->GetBuffer();
    m_focusObject = box;
}

wxRichTextParagraphLayoutBox* wxAutomaticStylesHelper::GetFocusObject() const
{
    if (m_focusObject)
        return m_focusObject;
#ifdef wxHAVE_RICHTEXT2
    else if (m_richTextCtrl)
        return m_richTextCtrl->GetFocusObject();
#endif
    else
        return m_buffer;
}

// Set style, adding or removing automatic styles if necessary.
// If we change the style sheet, we will need to send an event.
// Passed range is in EXTERNAL format (as passed to wxRichTextCtrl functions).

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
bool wxAutomaticStylesHelper::SetStyle(const wxRichTextRange& r, const wxRichTextAttr& s, int flags)
{
    wxRichTextAdvancedAttr advancedAttr;
    return SetStyle(r, s, advancedAttr, flags);
}
#endif

#define wxUSE_LINK_STYLES 1

bool wxAutomaticStylesHelper::SetStyle(const wxRichTextRange& r, const wxRichTextAttr& s,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        const wxRichTextAdvancedAttr& advancedAttr,
#endif
    int flags)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();
    wxRichTextParagraphLayoutBox* focusObject = GetFocusObject();
    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    wxRichTextAttr basicStyle = focusObject->GetBasicStyle();

#ifdef wxHAVE_RICHTEXT2
    // Apply the defaults (if any) to the basic style.
    wxRichTextStyleSheetDefaults defaults(styleSheet);
    defaults.ApplyDefaults(basicStyle);
#endif

    // We take a copy of the style, so we can massage it a little before
    // the main logic.
    wxRichTextAttr style(s);

    wxRichTextRange range(r.ToInternal());

    // Named character styles can be set using the original code.
    if (style.HasCharacterStyleName())
    {
        // Since we need to take into account character styles stored in URLs,
        // let's deal with named character style application here to.
#if wxUSE_LINK_STYLES
        flags |= wxRICHTEXT_SETSTYLE_RESET;
#else
#ifdef wxHAVE_RICHTEXT2
        if (richTextCtrl)
            return richTextCtrl->GetFocusObject()->SetStyle(range, style, flags|wxRICHTEXT_SETSTYLE_RESET);
        else
            return buffer.SetStyle(range, style, flags|wxRICHTEXT_SETSTYLE_RESET);
#else
        return buffer.SetStyle(range, style, flags|wxRICHTEXT_SETSTYLE_RESET);
#endif
#endif
    }

    bool characterStyle = false;
    bool paragraphStyle = false;

    if (style.IsCharacterStyle()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        || advancedAttr.IsCharacterStyle()
#endif
        )
        characterStyle = true;
    if (style.IsParagraphStyle()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        || advancedAttr.IsParagraphStyle()
#endif
        )
        paragraphStyle = true;

    bool withUndo = ((flags & wxRICHTEXT_SETSTYLE_WITH_UNDO) != 0);
    //bool applyMinimal = ((flags & wxRICHTEXT_SETSTYLE_OPTIMIZE) != 0);
    bool parasOnly = ((flags & wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY) != 0);
    bool charactersOnly = ((flags & wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY) != 0);
    bool resetExistingStyle = ((flags & wxRICHTEXT_SETSTYLE_RESET) != 0);
    bool removeStyle = ((flags & wxRICHTEXT_SETSTYLE_REMOVE) != 0);
    bool autoOnly = ((flags & wxRICHTEXT_SETSTYLE_AUTO_ONLY) != 0);

    // This is the way to indicate that we definitely want to look at both
    // paragraph and character styles.
    if (parasOnly && charactersOnly)
    {
        characterStyle = true;
        paragraphStyle = true;
        parasOnly = false;
        charactersOnly = false;
    }

    if (!style.IsCharacterStyle() && !style.IsParagraphStyle() && !charactersOnly && !parasOnly
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        && !advancedAttr.IsCharacterStyle() && !advancedAttr.IsParagraphStyle()
#endif
        )
    {
        characterStyle = true;
        paragraphStyle = true;
    }

    bool changedStyleSheet = false;

    if (style.HasParagraphStyleName() || style.HasCharacterStyleName() || style.HasListStyleName())
        resetExistingStyle = true;

    // Apply any named paragraph style first, if any
    wxRichTextAttr wholeStyle(style);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextAdvancedAttr wholeAdvancedAttr(advancedAttr);
#endif

    if (!removeStyle && wholeStyle.HasParagraphStyleName() && styleSheet)
    {
        wxRichTextParagraphStyleDefinition* def = styleSheet->FindParagraphStyle(wholeStyle.GetParagraphStyleName());
        if (def)
        {
            wxRichTextApplyStyle(wholeStyle, def->GetStyleMergedWithBase(styleSheet));
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wholeAdvancedAttr.Apply(RichTextUtilities::GetAdvancedStyleMergedWithBase(styleSheet, def));
#endif
        }
    }

    // Limit the attributes to be set to the content to only character attributes.
    wxRichTextAttr characterAttributes(wholeStyle);
    characterAttributes.SetFlags(characterAttributes.GetFlags() & (wxTEXT_ATTR_CHARACTER) & (~wxTEXT_ATTR_URL));

    if (!removeStyle && characterAttributes.HasCharacterStyleName() && styleSheet)
    {
        wxRichTextCharacterStyleDefinition* def = styleSheet->FindCharacterStyle(characterAttributes.GetCharacterStyleName());
        if (def)
            wxRichTextApplyStyle(characterAttributes, def->GetStyleMergedWithBase(styleSheet));
    }

    // If we are applying a URL, we actually don't want to make an automatic style
    // for it; so remove the URL attributes and apply the URL separately
    if (!removeStyle && characterAttributes.HasURL())
    {
        characterAttributes.SetURL(wxEmptyString);
        characterAttributes.SetFlags(characterAttributes.GetFlags() & ~wxTEXT_ATTR_URL);
    }

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    // TODO: do we have to consider advanced attrs in same way as above? For now,
    // we don't have advanced character attributes.
#endif

    // If we are associated with a control, make undoable; otherwise, apply immediately
    // to the data.

    bool haveControl = (richTextCtrl != NULL);

    wxRichTextAction* action = NULL;

    if (haveControl && withUndo)
    {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        action = new wxRichTextAction(NULL, _("Change Style"), wxRICHTEXT_CHANGE_STYLE, & buffer, focusObject, richTextCtrl);
#else
        action = new wxRichTextAction(NULL, _("Change Style"), wxRICHTEXT_CHANGE_STYLE, & buffer, richTextCtrl);
#endif
        action->SetRange(range);
        action->SetPosition(richTextCtrl->GetCaretPosition());
    }

    wxRichTextObjectList::compatibility_iterator node = focusObject->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);

        if (para && para->GetChildCount() > 0)
        {
            // Stop searching if we're beyond the range of interest
            if (para->GetRange().GetStart() > range.GetEnd())
                break;

            if (!para->GetRange().IsOutside(range))
            {
                // We'll be using a copy of the paragraph to make style changes,
                // not updating the buffer directly.
                wxRichTextParagraph* newPara wxDUMMY_INITIALIZE(NULL);

                if (haveControl && withUndo)
                {
                    newPara = new wxRichTextParagraph(*para);
                    action->GetNewParagraphs().AppendChild(newPara);

                    // Also store the old ones for Undo
                    action->GetOldParagraphs().AppendChild(new wxRichTextParagraph(*para));
                }
                else
                    newPara = para;

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                if (!charactersOnly && resetExistingStyle)
                {
                    RichTextUtilities::RemoveCustomProperties(newPara, wxT("speechproperties,importantproperties"));
                }
#endif
                // If not a named style, we want to make an automatic style containing the
                // specified attributes, and inheriting from any existing named paragraph style.
                // However, if the named paragraph style is an automatic style, we need to
                // see if we can remove it (because formatting was reset back to the original named paragraph
                // style) or merge to form a new auto style.

#if wxHAVE_CONTINUATION
                bool isContinuationPara = para->GetAttributes().HasBulletStyle() && (0 != (para->GetAttributes().GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION));
#endif
                if (!charactersOnly && resetExistingStyle && s.GetFlags() == 0
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    && advancedAttr.IsDefault()
#endif
                    )
                {
                    // Resetting paragraph styles, when no attributes are specified, means
                    // removing any ad hoc styling assuming there's a suitable base style.
                    if (newPara->GetAttributes().HasParagraphStyleName() && IsAutomaticStyle(newPara->GetAttributes().GetParagraphStyleName()))
                    {
                        wxRichTextStyleDefinition* existingDef = styleSheet->FindParagraphStyle(newPara->GetAttributes().GetParagraphStyleName());
                        if (existingDef && !existingDef->GetBaseStyle().IsEmpty())
                        {
                            wxRichTextStyleDefinition* baseDef = styleSheet->FindParagraphStyle(existingDef->GetBaseStyle());
                            if (baseDef)
                            {
                                newPara->GetAttributes() = baseDef->GetStyleMergedWithBase(styleSheet);
                                newPara->GetAttributes().SetParagraphStyleName(existingDef->GetBaseStyle());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                RichTextUtilities::SetAdvancedAttributes(newPara,
                                    RichTextUtilities::GetAdvancedStyleMergedWithBase(styleSheet, baseDef));
#endif
                            }
                        }
                    }
                }

                // If we're specifying paragraphs only, then we really mean character formatting
                // to be included in the paragraph style
                else if ((paragraphStyle || parasOnly) && !charactersOnly)
                {
                    // The style under consideration can change for each paragraph, if we're specifying a style
                    // to remove.
                    wxRichTextAttr thisStyle = style;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    wxRichTextAdvancedAttr thisAdvancedStyle = advancedAttr;
#endif

                    {
                        wxString currentStyleName, baseStyleName;
                        if (para->GetAttributes().HasParagraphStyleName())
                            currentStyleName = para->GetAttributes().GetParagraphStyleName();
                        bool currentStyleIsAutomatic = para->GetAttributes().HasParagraphStyleName() && IsAutomaticStyle(currentStyleName);

                        if (!autoOnly || currentStyleIsAutomatic)
                        {
                            // We are dealing with existing automatic styles here.
                            // Do we have a base style?
                            wxRichTextParagraphStyleDefinition* existingDef = NULL;
                            wxRichTextParagraphStyleDefinition* baseStyleDef = NULL;

                            if (!currentStyleName.IsEmpty())
                            {
                                existingDef = styleSheet->FindParagraphStyle(currentStyleName);
                                if (existingDef)
                                {
                                    baseStyleName = existingDef->GetBaseStyle();
                                    if (!baseStyleName.IsEmpty())
                                        baseStyleDef = styleSheet->FindParagraphStyle(baseStyleName);
                                }
                            }

                            if (removeStyle)
                            {
                                // Removes the given style from the paragraph. So get the 'head' style
                                // and remove it. Unfortunately, if the style is somewhere else in a base style,
                                // the removal will not happen.
                                if (existingDef)
                                {
                                    thisStyle = existingDef->GetStyle();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                    thisAdvancedStyle = RichTextUtilities::GetAdvancedAttributes(existingDef);
#endif
                                }
                                else
                                {
                                    thisStyle = para->GetAttributes();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                    thisAdvancedStyle = RichTextUtilities::GetAdvancedAttributes(para);
#endif
                                }
                                wxRichTextRemoveStyle(thisStyle, style);
                                thisStyle.SetFlags(thisStyle.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                thisAdvancedStyle.RemoveStyle(advancedAttr);
#endif
                            }

                            wxRichTextListStyleDefinition* listDef = NULL;
                            wxString listStyleName = newPara->GetAttributes().GetListStyleName();
                            if (newPara->GetAttributes().HasListStyleName())
                                listDef = styleSheet->FindListStyle(newPara->GetAttributes().GetListStyleName());

                            int originalListLevel = newPara->GetAttributes().GetOutlineLevel();
                            bool haveListItem = newPara->GetAttributes().HasBulletStyle() && newPara->GetAttributes().HasListStyleName();
                            int listNumber = newPara->GetAttributes().HasBulletNumber() ? newPara->GetAttributes().GetBulletNumber() : -1;

                            // Try to guess the outline level, if it's not explicitly provided by the paragraph attributes
                            if (haveListItem && listDef && !newPara->GetAttributes().HasOutlineLevel())
                                originalListLevel = listDef->FindLevelForIndent(newPara->GetAttributes().GetLeftIndent()); // todo - should find indent of overall style

                            if (thisStyle.HasParagraphStyleName() && !haveListItem)
                            {
                                newPara->GetAttributes() = wholeStyle; // the simple case: just apply paragraph style directly
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                RichTextUtilities::SetAdvancedAttributes(newPara, wholeAdvancedAttr);
#endif
                            }
                            else if (thisStyle.HasParagraphStyleName() && haveListItem)
                            {
                                // Override the current style with the named style, applying list properties

                                // NEW 2020-05-15: no longer add indent. No other word processor does.
                                int currentIndent = 0;
                                //int currentIndent = wholeStyle.GetLeftIndent();

                                wxRichTextAttr newStyle = wholeStyle;
                                if (listDef)
                                {
                                    // Apply overall list definition style, if any
                                    wxRichTextApplyStyle(newStyle, listDef->GetStyleMergedWithBase(styleSheet));

                                    if (originalListLevel >= 0)
                                        newStyle.Apply(listDef->GetCombinedStyleForLevel(originalListLevel, styleSheet));
                                    currentIndent += newStyle.GetLeftIndent();
                                }

                                // we need to apply wholeStyle after the list item, in case it supplies an extra indent
                                // Hm, don't see why we do this, we just wipe out the list indent
                                // wxRichTextApplyStyle(newStyle, wholeStyle);
                                newStyle.SetListStyleName(newPara->GetAttributes().GetListStyleName());
                                newStyle.SetLeftIndent(currentIndent, newStyle.GetLeftSubIndent());

                                // Set the original level
                                newStyle.SetOutlineLevel(originalListLevel);

                                if (listNumber != -1)
                                    newStyle.SetBulletNumber(listNumber);

                                newPara->GetAttributes() = newStyle;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                RichTextUtilities::SetAdvancedAttributes(newPara, wholeAdvancedAttr);
#endif
                            }
                            else
                            {
                                // This branch is called when the style we're setting doesn't
                                // have a name - we're just applying the attributes.

                                // First let's deal with the case that we have an automatic style.
                                if (currentStyleIsAutomatic && existingDef)
                                {
                                    wxRichTextAttr autoStyle;
                                    if (!resetExistingStyle) // Merge with existing auto-style unless we say otherwise
                                        autoStyle = existingDef->GetStyle();

                                    // compareWith is the overall parent style (parent def + buffer basic style)
                                    // which will compare with the new auto style to see if the auto style is
                                    // necessary. If baseStyleDef relates to a list style, then it should already contain
                                    // the attributes for this level of the list - as applied previously.
                                    // (This is because the list-related auto-style duplicates the list level definition.)
                                    wxRichTextAttr compareWith = basicStyle;

                                    // 2018-08-30
                                    compareWith.SetAlignment(wxTEXT_ALIGNMENT_DEFAULT);
                                    compareWith.SetLineSpacing(0);
#ifdef wxHAVE_RICHTEXT2
                                    compareWith.RemoveFlag(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING);
#else
                                    compareWith.SetFlags(compareWith.GetFlags() & ~(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING));
#endif

                                    if (baseStyleDef)
                                    {
                                        // We have a base style: our reference style will be that 'real' style
                                        // combined with the buffer's base style. Then we can see if the new
                                        // automatic style is empty, or still required.
                                        wxRichTextApplyStyle(compareWith, baseStyleDef->GetStyleMergedWithBase(styleSheet));
                                    }
#ifdef wxHAVE_RICHTEXT2
                                    compareWith.GetTextBoxAttr().Reset();
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                    // Now do similar with the advanced attributes.
                                    wxRichTextAdvancedAttr autoAdvancedStyle, compareWithAdvanced;
                                    if (!resetExistingStyle) // Merge with existing auto-style unless we say otherwise
                                        autoAdvancedStyle = RichTextUtilities::GetAdvancedAttributes(existingDef);
                                    if (baseStyleDef)
                                        compareWithAdvanced = RichTextUtilities::GetAdvancedStyleMergedWithBase(styleSheet, baseStyleDef);
#endif

                                    // If exactly the same as the old automatic style, do nothing
                                    if (autoStyle == thisStyle
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        && autoAdvancedStyle == thisAdvancedStyle
#endif
                                        )
                                    {
                                        // nothing to do
                                    }
                                    else
                                    {

                                        // Apply the new style to the existing automatic style and see what
                                        // we get
                                        if (removeStyle)
                                            wxRichTextRemoveStyle(autoStyle, style);
                                        else
                                            wxRichTextApplyStyle(autoStyle, thisStyle);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        if (removeStyle)
                                            autoAdvancedStyle.RemoveStyle(advancedAttr);
                                        else
                                            autoAdvancedStyle.Apply(thisAdvancedStyle);
#endif

                                        // 2020-05-15: Actually, there shouldn't be any list attributes in the auto style since
                                        // we set it from the automatic style definition - so just paragraph attributes.
                                        // However, if the paragraph style was somehow missing, we might have had
                                        // to get it from the paragraph itself.

                                        // If there are list attributes in the style we're applying, then we
                                        // probably also have the combined list indent + any actual indent.
                                        bool usingExistingListAttributes = autoStyle.HasListStyleName();

                                        if (listDef)
                                        {
                                            // Remove the list level indent from the style we're going to create
                                            if (autoStyle.HasLeftIndent() && usingExistingListAttributes)
                                                autoStyle.SetLeftIndent(0, 0); // No longer adding indents, so can't deduce 
#if 0
                                            wxRichTextAttr listAttr;
                                            if (originalListLevel >= 0)
                                                listAttr = listDef->GetCombinedStyleForLevel(originalListLevel, styleSheet);
                                            if (autoStyle.HasLeftIndent() && usingExistingListAttributes && autoStyle.GetLeftIndent() >= listAttr.GetLeftIndent())
original indent
                                                autoStyle.SetLeftIndent(autoStyle.GetLeftIndent()-listAttr.GetLeftIndent(), 0);
#endif

                                            autoStyle.SetListStyleName(wxEmptyString);
                                            autoStyle.SetFlags(autoStyle.GetFlags() &
                                                ~(/* wxTEXT_ATTR_LEFT_INDENT| */
                                                wxTEXT_ATTR_BULLET_STYLE|
                                                wxTEXT_ATTR_BULLET_NUMBER|
                                                wxTEXT_ATTR_BULLET_TEXT|
                                                wxTEXT_ATTR_BULLET_NAME|
                                                wxTEXT_ATTR_OUTLINE_LEVEL|
                                                wxTEXT_ATTR_LIST_STYLE_NAME));
                                        }

#ifdef wxHAVE_RICHTEXT2
                                        // Guarding for wxRTC2 in case this messes up Jutoh 1.
                                        {
                                            // Remove styles we already have in buffer or base style
                                            wxRichTextAttr tempAttr;
                                            tempAttr.Apply(autoStyle, & compareWith);
                                            autoStyle = tempAttr;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                            wxRichTextAdvancedAttr tempAdvancedAttr;
                                            tempAdvancedAttr.Apply(autoAdvancedStyle, & compareWithAdvanced);
#endif
                                        }
#endif

                                        // Is autoStyle now already contained in compareWith? Or no flags at all?
                                        // If so, we should remove the auto style from this paragraph.
                                        bool styleSubsumedInParentOrEmpty = (((autoStyle.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME) == 0) ||
                                            wxTextAttrEqPartialNoBoxAttr(compareWith, autoStyle, autoStyle.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME));
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        bool advancedStyleSubsumedInParentOrEmpty = (autoAdvancedStyle.IsDefault() ||
                                                                                     compareWith.EqPartial(autoStyle, false /* strong test */));
#endif
                                        if (styleSubsumedInParentOrEmpty
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                            && advancedStyleSubsumedInParentOrEmpty
#endif
                                            )
                                        {
                                            // Remove the style
                                            if (!baseStyleName.IsEmpty())
                                            {
                                                newPara->GetAttributes().SetParagraphStyleName(baseStyleName);
                                                wxASSERT(baseStyleDef != NULL);
                                                if (baseStyleDef)
                                                {
                                                    newPara->GetAttributes() = baseStyleDef->GetStyleMergedWithBase(styleSheet);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                                    RichTextUtilities::SetAdvancedAttributes(newPara,
                                                        RichTextUtilities::GetAdvancedStyleMergedWithBase(styleSheet, baseStyleDef));
#endif
                                                }
                                            }
                                            else
                                            {
                                                // Blank the attributes if no base paragraph style name
                                                newPara->GetAttributes() = wxTextAttrEx();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                                RichTextUtilities::SetAdvancedAttributes(newPara, wxRichTextAdvancedAttr());
#endif
                                            }
                                        }
                                        else
                                        {
                                            // If the new auto style is different from the old auto style,
                                            // find or create a new auto style with these attributes and the same
                                            // base style. If this item is a list item, then autoStyle will contain
                                            // the list name(?) and the auto style should only match with others
                                            // with the same list name and base indent/outline number.
                                            // 2020-05-15: NO, it should be exactly as if the list wasn't there,
                                            // but we'll apply list indentation for presentation. Not to the auto style.

                                            bool createdNew = false;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                            wxRichTextParagraphStyleDefinition* newAutoStyle = FindOrCreateAutoParagraphStyle(autoStyle, autoAdvancedStyle, baseStyleName, createdNew);

                                            newPara->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);
                                            RichTextUtilities::SetAdvancedAttributes(newPara,
                                                RichTextUtilities::GetAdvancedStyleMergedWithBase(styleSheet, newAutoStyle));
#else
                                            wxRichTextParagraphStyleDefinition* newAutoStyle = FindOrCreateAutoParagraphStyle(autoStyle, baseStyleName, createdNew);
                                            newPara->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);
#endif

                                            if (createdNew)
                                                changedStyleSheet = true;

                                            wxASSERT(newPara->GetAttributes().HasParagraphStyleName());
                                            wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());
                                        }

                                        // Now apply the list attributes, if any
                                        if (listDef)
                                        {
                                            // Apply overall list definition style, if any
                                            wxRichTextApplyStyle(newPara->GetAttributes(), listDef->GetStyleMergedWithBase(styleSheet));

                                            // Problem: this will override any indent in the existing style.
                                            // So if the paragraph's attributes already contain an indent,
                                            // don't apply the indent from the list. Do the same below.

                                            // This time it's OK to add the indent because we only
                                            // got the paragraph attributes from an actual style definition,
                                            // not from the buffer.
                                            int leftIndent = newPara->GetAttributes().GetLeftIndent();

                                            wxRichTextAttr listAttr;
                                            if (originalListLevel >= 0)
                                                listAttr = listDef->GetCombinedStyleForLevel(originalListLevel, styleSheet);
                                            else
                                                listAttr = listDef->GetStyleMergedWithBase(styleSheet);

                                            wxRichTextApplyStyle(newPara->GetAttributes(), listAttr);

                                            // 2020-05-15: don't add paragraph indent
                                            //newPara->GetAttributes().SetLeftIndent(leftIndent + listAttr.GetLeftIndent(), newPara->GetAttributes().GetLeftSubIndent());
                                            newPara->GetAttributes().SetListStyleName(listStyleName);

                                            // Set the original level
                                            newPara->GetAttributes().SetOutlineLevel(originalListLevel);

                                            if (listNumber != -1)
                                                newPara->GetAttributes().SetBulletNumber(listNumber);
                                        }                                
                                    }
                                }
                                else
                                {
                                    // Current style is not automatic. We must find or create one.

                                    // First check if the style was automatic, but we lost the definition. If so,
                                    // reset the appropriate style so we forget about the missing style definition.
                                    if (currentStyleIsAutomatic && !existingDef)
                                    {
                                        // Try to find the base style and use that as a fallback
                                        if (baseStyleName.IsEmpty())
                                        {
                                            baseStyleName = currentStyleName.BeforeFirst(wxT('+'));
                                            baseStyleName.Trim();
                                            existingDef = styleSheet->FindParagraphStyle(baseStyleName);
                                            currentStyleName = baseStyleName;

                                            if (!existingDef)
                                            {
                                                baseStyleName = wxEmptyString;
                                                currentStyleName = wxEmptyString;
                                            }
                                        }

                                        newPara->GetAttributes().SetParagraphStyleName(baseStyleName);
                                        if (baseStyleName.IsEmpty())
                                        {
                                            newPara->GetAttributes().SetFlags(newPara->GetAttributes().GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
                                        }
                                        else
                                        {
                                            existingDef = styleSheet->FindParagraphStyle(baseStyleName);
                                        }
                                    }

                                    wxRichTextAttr compareWith = basicStyle;
                                    // 2018-08-30
                                    // Need to pretend that the buffer's alignment is indeterminate, or
                                    // we compare with left alignment which we may be trying to apply.
                                    compareWith.SetAlignment(wxTEXT_ALIGNMENT_DEFAULT);
                                    compareWith.SetLineSpacing(0);
#ifdef wxHAVE_RICHTEXT2
                                    compareWith.RemoveFlag(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING);
#else
                                    compareWith.SetFlags(compareWith.GetFlags() & ~(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING));
#endif

                                    wxRichTextAttr basicStyle = compareWith;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                    wxRichTextAdvancedAttr compareWithAdvanced;
#endif

                                    if (existingDef)
                                    {
                                        // Our reference style will be the 'real' style
                                        // combined with the buffer's base style.
                                        wxRichTextApplyStyle(compareWith, existingDef->GetStyleMergedWithBase(styleSheet));
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        compareWithAdvanced = RichTextUtilities::GetAdvancedAttributes(existingDef);
#endif
                                    }
                                    else
                                    {
                                        wxRichTextApplyStyle(compareWith, newPara->GetAttributes());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        compareWithAdvanced = RichTextUtilities::GetAdvancedAttributes(newPara);
#endif
                                    }

                                    wxRichTextAttr newStyle = thisStyle;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                    wxRichTextAdvancedAttr newAdvancedStyle = thisAdvancedStyle;
#endif

                                    // We need to remove list-related attributes since we
                                    // can't tell whether they're there because the old attributes
                                    // had them applied from the list attributes, or whether they
                                    // are to be applied afresh - just lose them to avoid duplication
                                    // and the wrong attributes being included in the auto-style.

                                    // Problem: we can't tell if we're applying a new indent, or
                                    // we're taking the old style, which might incorporate list indentation.
                                    // How about we check the list style name? If it exists, we're obviously
                                    // using the existing style. Check that calling code doesn't mask this attribute out.

                                    bool usingExistingListAttributes = newStyle.HasListStyleName();

                                    newStyle.SetListStyleName(wxEmptyString);
                                    newStyle.SetFlags(newStyle.GetFlags() &
                                        ~(/* wxTEXT_ATTR_LEFT_INDENT| */
                                        wxTEXT_ATTR_BULLET_STYLE|
                                        wxTEXT_ATTR_BULLET_NUMBER|
                                        wxTEXT_ATTR_BULLET_TEXT|
                                        wxTEXT_ATTR_BULLET_NAME|
                                        wxTEXT_ATTR_OUTLINE_LEVEL|
                                        wxTEXT_ATTR_LIST_STYLE_NAME));

                                    if (listDef)
                                    {
                                        // 2020-05-15: don't subtract list indent.
                                        // Remove the list level indent from the style we're going to create
                                        if (usingExistingListAttributes && newStyle.HasLeftIndent())
                                            newStyle.SetLeftIndent(0, 0);
#if 0
                                        wxRichTextAttr listAttr;
                                        if (originalListLevel >= 0)
                                            listAttr = listDef->GetCombinedStyleForLevel(originalListLevel, styleSheet);

                                                                                    newStyle.SetLeftIndent(0, 0);

                                        if (usingExistingListAttributes && newStyle.HasLeftIndent() && newStyle.GetLeftIndent() >= listAttr.GetLeftIndent())
                                            newStyle.SetLeftIndent(newStyle.GetLeftIndent()-listAttr.GetLeftIndent(), 0);
#endif
                                    }

                                    wxASSERT((newStyle.GetFlags() & wxTEXT_ATTR_LIST_STYLE_NAME) == 0);

                                    // Is the new style already contained in compareWith?
                                    // If so, do nothing.
                                    if (wxTextAttrEqPartialNoBoxAttr(compareWith, newStyle, newStyle.GetFlags()  & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        && compareWithAdvanced.EqPartial(thisAdvancedStyle, false /* strong test */)
#endif
                                        )
                                    {
                                        // nothing to do
                                    }
                                    else
                                    {
                                        // Create an autostyle
                                        bool createdNew = false;

                                        // Remove those styles already found, but only from the basicStyle - we
                                        // want to include those in the previously found style.
                                        // JACS 2010-08-29 Er, no we only want the new attributes,
                                        // not the ones in the base style as well.
                                        wxRichTextAttr emptyStyle;
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                                        emptyStyle.Apply(newStyle, & compareWith);
                                        newStyle = emptyStyle;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        wxRichTextAdvancedAttr emptyAdvancedStyle;
                                        emptyAdvancedStyle.Apply(newAdvancedStyle, & compareWithAdvanced);
                                        newAdvancedStyle = emptyAdvancedStyle;
#endif
#else
                                        newStyle = emptyStyle.Combine(newStyle, & compareWith);
#endif
                                        if (newStyle.GetFlags() != 0
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                            || !newAdvancedStyle.IsDefault()
#endif
                                            )
                                        {
                                            wxRichTextParagraphStyleDefinition* newAutoStyle =
                                                FindOrCreateAutoParagraphStyle(newStyle, 
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                                newAdvancedStyle,
#endif
                                                  currentStyleName, createdNew);
                                            newPara->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                            RichTextUtilities::SetAdvancedAttributes(newPara,
                                                RichTextUtilities::GetAdvancedStyleMergedWithBase(styleSheet, newAutoStyle));
#endif

                                            // Now apply the list attributes, if any
                                            if (listDef)
                                            {
                                                // Apply overall list definition style, if any
                                                wxRichTextApplyStyle(newPara->GetAttributes(), listDef->GetStyleMergedWithBase(styleSheet));

                                                // No, don't apply original left indent because we might
                                                // apply it for a second time after retrieving it from
                                                // the buffer only because it was previously applied from the list.
                                                // int leftIndent = newPara->GetAttributes().GetLeftIndent();

                                                wxRichTextAttr listAttr;
                                                if (originalListLevel >= 0)
                                                    listAttr = listDef->GetCombinedStyleForLevel(originalListLevel, styleSheet);
                                                wxRichTextApplyStyle(newPara->GetAttributes(), listAttr);

                                                newPara->GetAttributes().SetListStyleName(listStyleName);

                                                int leftIndent = listAttr.GetLeftIndent();

                                                // 2020-05-15: don't add original/paragraph indent
#if 0
                                                if (newStyle.HasLeftIndent())
                                                    leftIndent += newStyle.GetLeftIndent();
#endif
                                                newPara->GetAttributes().SetLeftIndent(leftIndent, newPara->GetAttributes().GetLeftSubIndent());

                                                // Set the original level
                                                newPara->GetAttributes().SetOutlineLevel(originalListLevel);

                                                if (listNumber != -1)
                                                    newPara->GetAttributes().SetBulletNumber(listNumber);
                                            }

                                            if (createdNew)
                                                changedStyleSheet = true;

                                            wxASSERT(newPara->GetAttributes().HasParagraphStyleName());
                                            wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

#if wxHAVE_CONTINUATION
                // Restore list item continuation paragraph marker, if any
                if (isContinuationPara)
                    newPara->GetAttributes().SetBulletStyle(newPara->GetAttributes().GetBulletStyle() | wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);
#endif

                // When applying paragraph styles dynamically, don't change the text objects' attributes
                // since they will computed as needed. Only apply the character styling if it's _only_
                // character styling. This policy is subject to change and might be put under user control.

                // Hm. we might well be applying a mix of paragraph and character styles, in which
                // case we _do_ want to apply character styles regardless of what para styles are set.
                // But if we're applying a paragraph style, which has some character attributes, but
                // we only want the paragraphs to hold this character style, then we _don't_ want to
                // apply the character style. So we need to be able to choose.

                if (!parasOnly && (characterStyle|charactersOnly) && range.GetStart() != newPara->GetRange().GetEnd())
                {
                    wxRichTextRange childRange(range);
                    childRange.LimitTo(newPara->GetRange());

                    // Find the starting position and if necessary split it so
                    // we can start applying a different style.
                    // TODO: check that the style actually changes or is different
                    // from style outside of range
                    wxRichTextObject* firstObject wxDUMMY_INITIALIZE(NULL);
                    wxRichTextObject* lastObject wxDUMMY_INITIALIZE(NULL);

                    if (childRange.GetStart() == newPara->GetRange().GetStart())
                        firstObject = newPara->GetChildren().GetFirst()->GetData();
                    else
                        firstObject = newPara->SplitAt(range.GetStart());
/*
                    // TODO: is this better? Avoids splitting just before end of paragraph.
                    // But still doesn't take into account setting style on empty zero-length text object.
                    if (splitPoint == newPara->GetRange().GetEnd() || splitPoint == newPara->GetRange().GetEnd()-1)
                        splitPoint = newPara->GetRange().GetEnd();
                    else
                        splitPoint ++;

  */
                    // Increment by 1 because we're apply the style one _after_ the split point
                    long splitPoint = childRange.GetEnd();
                    if (splitPoint != newPara->GetRange().GetEnd())
                        splitPoint ++;

                    // Find last object
                    if (splitPoint == newPara->GetRange().GetEnd() /* || splitPoint == (newPara->GetRange().GetEnd() - 1) */)
                        lastObject = newPara->GetChildren().GetLast()->GetData();
                    else
                        // lastObject is set as a side-effect of splitting. It's
                        // returned as the object before the new object.
                        (void) newPara->SplitAt(splitPoint, & lastObject);

                    wxASSERT(firstObject != NULL);
                    wxASSERT(lastObject != NULL);

                    if (!firstObject || !lastObject)
                        continue;

                    wxRichTextObjectList::compatibility_iterator firstNode = newPara->GetChildren().Find(firstObject);
                    wxRichTextObjectList::compatibility_iterator lastNode = newPara->GetChildren().Find(lastObject);

                    wxASSERT(firstNode);
                    wxASSERT(lastNode);

                    wxRichTextObjectList::compatibility_iterator node2 = firstNode;

                    while (node2)
                    {
                        wxRichTextObject* child = node2->GetData();
                        bool currentStyleIsAutomatic = child->GetAttributes().HasCharacterStyleName() && IsAutomaticStyle(child->GetAttributes().GetCharacterStyleName());
                        if (!autoOnly || currentStyleIsAutomatic)
                        {
#ifdef wxHAVE_RICHTEXT2
                            // Also remove custom properties
                            if (resetExistingStyle)
                            {
                                RichTextUtilities::RemoveCustomProperties(child, wxT("speechproperties,importantproperties"));
                            }

                            wxTextBoxAttr tb = child->GetAttributes().GetTextBoxAttr();

                            // 2018-03-06
                            // Reverting, because it interferes with too much and gets too complex.
#if 0
                            // Allow removing a style for a box or table, just not applying one.
                            if (child->GetClassInfo() == CLASSINFO(wxRichTextBox) ||
                                child->GetClassInfo() == CLASSINFO(wxRichTextTable) ||
                                child->GetClassInfo() == CLASSINFO(wxRichTextCell) ||
                                child->GetClassInfo() == CLASSINFO(wxRichTextImage) ||
                                child->GetClassInfo() == CLASSINFO(wxRichTextImageField))
                            {
                                if (resetExistingStyle)
                                {
                                    wxTextBoxAttr tb = child->GetAttributes().GetTextBoxAttr();

                                    // If the object has a background colour, then don't reset it.
                                    wxRichTextAttr a;
                                    if (child->GetAttributes().HasBackgroundColour())
                                        a.SetBackgroundColour(child->GetAttributes().GetBackgroundColour());

                                    child->GetAttributes() = a;
                                    child->GetAttributes().GetTextBoxAttr() = tb;
                                }

                                node2 = node2->GetNext();
                                continue;
                            }
#else
                            // Allow removing a style for a box or table, just not applying one.
                            if (child->IsKindOf(CLASSINFO(wxRichTextBox)) && !removeStyle)
                            {
                                node2 = node2->GetNext();
                                continue;
                            }
#endif
#endif

                            wxString url, existingURL;
                            if (child->GetAttributes().HasURL())
                                existingURL = child->GetAttributes().GetURL();

                            if (style.HasURL())
                            {
                                if (!removeStyle)
                                    url = style.GetURL();
                            }
                            else if (child->GetAttributes().HasURL() /* && !resetExistingStyle */) // don't remove URL
                                url = child->GetAttributes().GetURL();
#ifdef wxHAVE_RICHTEXT2
                            else if (wxRichTextSpecialObject::IsSpecialObject(child))
                                url = wxRichTextSpecialObject::GetActualURL(child);
#endif

                            if (child->GetAttributes().HasURL())
                            {
                                // We'll apply the URL afterwards, but don't let it
                                // become part of auto style.
                                child->GetAttributes().SetURL(wxEmptyString);
                                child->GetAttributes().SetFlags(child->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
                            }

                            wxRichTextAttr theseCharacterAttributes = characterAttributes;

                            // See what a straightforward application of attributes would do - if no change,
                            // then we don't need to do any more processing.
                            // Not used!
                            //wxRichTextAttr characterAttributesAfterApplication;

                            if (removeStyle)
                            {
                                // Removes the given style from the attributes
                                wxRichTextAttr childAttr = child->GetAttributes();
                                wxRichTextRemoveStyle(childAttr, characterAttributes);
                                theseCharacterAttributes = childAttr;
                                //characterAttributesAfterApplication = theseCharacterAttributes;
                            }
                            else if (resetExistingStyle)
                            {
                                // Not used!
                                //characterAttributesAfterApplication = theseCharacterAttributes;
#if wxUSE_LINK_STYLES
                                // Also apply to style encoded in link
                                if (!url.IsEmpty())
                                {
                                    wxRichTextURLParser urlParser(url);
                                    if (urlParser.HasCharacterStyle())
                                    {
                                        urlParser.SetCharacterStyle(wxEmptyString);
                                        url = urlParser.CreateContainerURL();
                                    }
                                }
#endif
                            }
                            else
                            {
                                // Not used!
                                //characterAttributesAfterApplication = child->GetAttributes();
                                //wxRichTextApplyStyle(characterAttributesAfterApplication, theseCharacterAttributes);
                            }

                            // If applying a named character style, just apply it
                            if (characterAttributes.HasCharacterStyleName())
                            {
                                wxRichTextCharacterStyleDefinition* def = styleSheet->FindCharacterStyle(characterAttributes.GetCharacterStyleName());
                                if (def)
                                {
                                    child->GetAttributes() = def->GetStyleMergedWithBase(styleSheet);
                                    child->GetAttributes().SetCharacterStyleName(characterAttributes.GetCharacterStyleName());

#if wxUSE_LINK_STYLES
                                    // Also apply to style encoded in link
                                    if (!url.IsEmpty() && !IsAutomaticStyle(characterAttributes.GetCharacterStyleName()))
                                    {
                                        wxRichTextURLParser urlParser(url);
                                        urlParser.SetCharacterStyle(characterAttributes.GetCharacterStyleName());
                                        url = urlParser.CreateContainerURL();
                                    }
#endif
                                }
                            }
                            // Check if the new style will be the same as the old
                            else if (theseCharacterAttributes == child->GetAttributes())
                            {
                                // Do nothing
                            }
                            else
                            {
                                if ((theseCharacterAttributes.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME) == 0 && (removeStyle || resetExistingStyle))
                                {
                                    // If we are only resetting automatic styles, use the base style if any
                                    if (resetExistingStyle && currentStyleIsAutomatic && autoOnly && child->GetAttributes().HasCharacterStyleName() && !child->GetAttributes().GetCharacterStyleName().IsEmpty())
                                    {
                                        // Do we have a base style?
                                        wxRichTextCharacterStyleDefinition* existingDef = styleSheet->FindCharacterStyle(child->GetAttributes().GetCharacterStyleName());

                                        if (existingDef && !existingDef->GetBaseStyle().IsEmpty())
                                        {
                                            wxString baseStyleName = existingDef->GetBaseStyle();
                                            wxRichTextCharacterStyleDefinition* baseStyleDef = styleSheet->FindCharacterStyle(baseStyleName);
                                            if (baseStyleDef)
                                            {
                                                child->GetAttributes() = baseStyleDef->GetStyleMergedWithBase(styleSheet);
                                                wxASSERT(!child->GetAttributes().GetCharacterStyleName().IsEmpty());
                                            }
                                            else
                                                child->GetAttributes() = wxTextAttrEx();
                                        }
                                        else
                                            child->GetAttributes() = wxTextAttrEx();
                                    }
                                    else
                                        child->GetAttributes() = wxTextAttrEx();
                                }
                                else if ((theseCharacterAttributes.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME) != 0)
                                {
                                    wxString currentStyleName, baseStyleName;
                                    if (child->GetAttributes().HasCharacterStyleName())
                                        currentStyleName = child->GetAttributes().GetCharacterStyleName();

                                    // Do we have a base style?
                                    wxRichTextCharacterStyleDefinition* existingDef = NULL;
                                    wxRichTextCharacterStyleDefinition* baseStyleDef = NULL;

                                    if (!currentStyleName.IsEmpty())
                                    {
                                        existingDef = styleSheet->FindCharacterStyle(currentStyleName);
                                        if (existingDef)
                                        {
                                            baseStyleName = existingDef->GetBaseStyle();
                                            if (!baseStyleName.IsEmpty())
                                                baseStyleDef = styleSheet->FindCharacterStyle(baseStyleName);
                                        }
                                    }

                                    // First let's deal with the case that we have an automatic style.
                                    if (currentStyleIsAutomatic && existingDef)
                                    {
                                        wxRichTextAttr autoStyle;
                                        if (removeStyle) // We need to consider all attributes for removal of some
                                            autoStyle = existingDef->GetStyleMergedWithBase(styleSheet);
                                        else if (!resetExistingStyle) // Merge with existing auto-style unless we say otherwise
                                            autoStyle = existingDef->GetStyle();

                                        wxRichTextAttr compareWith;

                                        compareWith = basicStyle;
                                        // 2018-08-30
                                        // Need to pretend that the buffer's alignment is indeterminate, or
                                        // we compare with left alignment which we may be trying to apply.
                                        compareWith.SetAlignment(wxTEXT_ALIGNMENT_DEFAULT);
                                        compareWith.SetLineSpacing(0);
#ifdef wxHAVE_RICHTEXT2
                                        compareWith.RemoveFlag(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING);
#else
                                        compareWith.SetFlags(compareWith.GetFlags() & ~(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING));
#endif

                                        wxRichTextApplyStyle(compareWith, newPara->GetAttributes());
#ifdef wxHAVE_RICHTEXT2
                                        compareWith.GetTextBoxAttr().Reset();
#endif

                                        if (removeStyle) // Compare whole style
                                            wxRichTextApplyStyle(compareWith, autoStyle);
                                        else if (baseStyleDef)
                                        {
                                            // We have a base style: our reference style will be that 'real' style
                                            // combined with the paragraph style and buffer's base style. Then we can see
                                            // if the new automatic style is empty, or still required.
                                            wxRichTextApplyStyle(compareWith, baseStyleDef->GetStyleMergedWithBase(styleSheet));
                                        }

                                        // If exactly the same as the old automatic style, do nothing
                                        if (autoStyle == theseCharacterAttributes)
                                        {
                                            // nothing to do
                                        }
                                        else
                                        {
                                            // Apply the new style to the existing automatic style and see what
                                            // we get
                                            if (removeStyle)
                                                autoStyle = theseCharacterAttributes;
                                            else
                                                wxRichTextApplyStyle(autoStyle, theseCharacterAttributes);

                                            // Is autoStyle now already contained in compareWith?
                                            // If so, we should remove the auto style from this paragraph.
                                            if (!removeStyle && wxTextAttrEqPartialNoBoxAttr(compareWith, autoStyle, (autoStyle.GetFlags() & wxTEXT_ATTR_CHARACTER) & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME))
                                            {
                                                // Remove the style
                                                if (!baseStyleName.IsEmpty())
                                                {
                                                    child->GetAttributes().SetCharacterStyleName(baseStyleName);
                                                    wxASSERT(baseStyleDef != NULL);
                                                    if (baseStyleDef)
                                                        child->GetAttributes() = baseStyleDef->GetStyleMergedWithBase(styleSheet);

                                                }
                                                else
                                                {
                                                    // Blank the attributes if no base character style name
                                                    child->GetAttributes() = wxTextAttrEx();
                                                }
                                            }
                                            else
                                            {
                                                // If the new auto style is different from the old auto style,
                                                // find or create a new auto style with these attributes and the same
                                                // base style.
                                                bool createdNew = false;
                                                wxRichTextCharacterStyleDefinition* newAutoStyle;
                                                if (removeStyle)
                                                    newAutoStyle = FindOrCreateAutoCharacterStyle(autoStyle, wxEmptyString, createdNew);
                                                else
                                                    newAutoStyle = FindOrCreateAutoCharacterStyle(autoStyle, baseStyleName, createdNew);

                                                child->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);

                                                if (createdNew)
                                                    changedStyleSheet = true;

                                                wxASSERT(child->GetAttributes().HasCharacterStyleName());

                                                wxASSERT(!IsAutomaticStyle(baseStyleName));
                                                wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());
                                            }                                    
                                        }
                                    }
                                    else
                                    {
                                        // Current style is not automatic. We must find or create one.

                                        // First check if we lost the definition. If so,
                                        // reset the appropriate style so we forget about the missing style definition.
                                        if (!existingDef)
                                        {
                                            child->GetAttributes().SetCharacterStyleName(wxEmptyString);
                                            child->GetAttributes().SetFlags(child->GetAttributes().GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
                                            currentStyleName = wxEmptyString;
                                        }

                                        wxRichTextAttr compareWith = basicStyle;
                                        
                                        // 2018-08-30
                                        // Need to pretend that the buffer's alignment is indeterminate, or
                                        // we compare with left alignment which we may be trying to apply.
                                        compareWith.SetAlignment(wxTEXT_ALIGNMENT_DEFAULT);
                                        compareWith.SetLineSpacing(0);
#ifdef wxHAVE_RICHTEXT2
                                        compareWith.RemoveFlag(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING);
#else
                                        compareWith.SetFlags(compareWith.GetFlags() & ~(wxTEXT_ATTR_ALIGNMENT|wxTEXT_ATTR_LINE_SPACING));
#endif

                                        wxRichTextApplyStyle(compareWith, newPara->GetAttributes());

                                        if (existingDef)
                                            wxRichTextApplyStyle(compareWith, existingDef->GetStyleMergedWithBase(styleSheet));
                                        else
                                            wxRichTextApplyStyle(compareWith, child->GetAttributes());

                                        // Is the new style already contained in compareWith?
                                        // If so, do nothing.
                                        // (But don't do the test if we're resetting existing attributes or remove the style,
                                        // because then theseCharacterAttributes contains the absolute attributes to be applied
                                        // to the child and not just the new attributes.)
                                        if (!resetExistingStyle && !removeStyle &&
                                            wxTextAttrEqPartialNoBoxAttr(compareWith, theseCharacterAttributes, (style.GetFlags() & wxTEXT_ATTR_CHARACTER) & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME))
                                        {
                                            // nothing to do
                                        }
                                        else
                                        {
                                            // Create an autostyle with the new attributes combined with the old ones
                                            bool createdNew = false;
                                            wxRichTextAttr newAttributes = child->GetAttributes();
                                            if (resetExistingStyle || removeStyle)
                                                newAttributes = theseCharacterAttributes;
                                            else
                                            {
#ifdef wxHAVE_RICHTEXT2
                                                theseCharacterAttributes.SetTextBoxAttr(child->GetAttributes().GetTextBoxAttr());
#endif
                                                wxRichTextApplyStyle(newAttributes, theseCharacterAttributes);
                                            }

                                            // BUG: FindOrCreateAutoCharacterStyle may not find an existing style with the same
                                            // attributes because newAttributes contains the COMBINED attributes of style + base,
                                            // whereas FindOrCreateAutoCharacterStyle compares the def->GetStyle() and base name only.
                                            // so newAttributes will have more attributes than the existing one it's compared against.
                                            // Only matters when applying styles to an existing, non-automatic named style.
                                            // Try using theseCharacterAttributes only.
#if 1
                                            wxRichTextCharacterStyleDefinition* newAutoStyle = NULL;
                                            if (!currentStyleName.IsEmpty() && !resetExistingStyle && !removeStyle)
                                                newAutoStyle = FindOrCreateAutoCharacterStyle(theseCharacterAttributes, currentStyleName, createdNew);
                                            else
                                                // If removing a style, don't want to add attributes to current style
                                                newAutoStyle = FindOrCreateAutoCharacterStyle(newAttributes,
                                                                wxEmptyString /* removeStyle ? baseStyleName : currentStyleName */, createdNew);
#else
                                            wxRichTextCharacterStyleDefinition* newAutoStyle = FindOrCreateAutoCharacterStyle(newAttributes, currentStyleName, createdNew);
#endif

                                            child->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);

                                            if (createdNew)
                                                changedStyleSheet = true;

                                            wxASSERT(child->GetAttributes().HasCharacterStyleName());
                                            wxASSERT(!IsAutomaticStyle(currentStyleName));
                                            wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());
                                        }
                                    }
                                }
                            }

                            if (!existingURL.IsEmpty() || !url.IsEmpty() || removeStyle)
                            {
                                // JACS: don't want to wipe out URL which is ad-hoc 'content' and not defined
                                // in a style definition.
                                // Also, if the existing URL is a special object,
                                // insert the new URL inside the special object
                                // as a property.

                                wxString newURL = url;
                                if (wxRichTextSpecialObject::IsSpecialObject(existingURL) &&
                                    !wxRichTextSpecialObject::IsSpecialObject(url))
                                {
                                    wxRichTextSpecialObject obj(existingURL);
                                    if (flags & wxRICHTEXT_SETSTYLE_RESET_URL)
                                        obj.SetProperty(wxT("URL"), wxEmptyString);
                                    else
                                    {
                                        wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
                                        if (urlParser.HasBookmark(url))
                                            urlParser.SetBookmark(url);
                                        else
                                            urlParser.SetURL(url);
                                        obj.SetProperty(wxT("URL"), urlParser.CreateContainerURL());
                                    }

                                    newURL = obj.CreateURL();
                                    child->GetAttributes().SetURL(newURL);
                                }
#ifdef wxHAVE_RICHTEXT2
                                else if (wxRichTextSpecialObject::IsSpecialObject(child))
                                {
                                    wxRichTextSpecialObject obj(child);
                                    if (flags & wxRICHTEXT_SETSTYLE_RESET_URL)
                                        obj.SetProperty(wxT("URL"), wxEmptyString);
                                    else
                                    {
                                        wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
                                        if (urlParser.HasBookmark(url))
                                            urlParser.SetBookmark(url);
                                        else
                                            urlParser.SetURL(url);
                                        obj.SetProperty(wxT("URL"), urlParser.CreateContainerURL());
                                    }

                                    obj.TransferTo(child->GetProperties());
                                }
#endif
                                else
                                {
                                    if (removeStyle && s.HasURL())
                                    {
                                        if (!existingURL.IsEmpty())
                                        {
                                            // Try to keep bookmark or link, as appropriate
                                            wxRichTextURLParser urlParser(existingURL);
                                            if (((flags & wxRICHTEXT_SETSTYLE_KEEP_BOOKMARK) == 0) && urlParser.HasBookmark())
                                            {
                                                urlParser.SetBookmark(wxEmptyString);
                                            }
                                            if (((flags & wxRICHTEXT_SETSTYLE_KEEP_LINK) == 0) && urlParser.HasURL())
                                            {
                                                urlParser.SetURL(wxEmptyString);
                                            }

                                            if (urlParser.HasBookmark() || urlParser.HasURL())
                                                child->GetAttributes().SetURL(urlParser.CreateContainerURL());
                                            else
                                            {
                                                child->GetAttributes().SetURL(wxEmptyString);
                                                child->GetAttributes().SetFlags(child->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
                                            }
                                        }
                                    }
                                    else if ((flags & wxRICHTEXT_SETSTYLE_RESET_URL) && !url.IsEmpty())
                                    {
                                        child->GetAttributes().SetURL(wxEmptyString);
                                        child->GetAttributes().SetFlags(child->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
                                    }
                                    else if (!url.IsEmpty())
                                    {
                                        child->GetAttributes().SetURL(url);
                                    }
                                }
                            }
#if wxHAVE_RICHTEXT2
                            // Restore any text box attributes
                            child->GetAttributes().GetTextBoxAttr() = tb;
#endif
                        }

                        if (node2 == lastNode)
                            break;

                        node2 = node2->GetNext();
                    }
                }
            }
        }

        node = node->GetNext();
    }

    // Do action, or delay it until end of batch.
    if (haveControl && withUndo)
        buffer.SubmitAction(action);

    if (changedStyleSheet)
    {
        NotifyStyleSheetChanged(buffer, richTextCtrl, styleSheet);
    }

#if wxHAVE_RICHTEXT2
    wxASSERT_MSG(!richTextCtrl || (richTextCtrl->GetMargins().x > 0 && richTextCtrl->GetMargins().y > 0), wxT("Margins are zero!"));
#endif

    return true;
}

/// Send a notification that the control's style sheet has changed
void wxAutomaticStylesHelper::NotifyStyleSheetChanged(wxRichTextBuffer& buffer, wxRichTextCtrl* richTextCtrl, wxRichTextStyleSheet* styleSheet)
{
    wxWindowID id = wxID_ANY;
    if (richTextCtrl)
        id = richTextCtrl->GetId();
    wxRichTextEvent event(wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED, id);
    event.SetEventObject(richTextCtrl);
    event.SetOldStyleSheet(styleSheet);
    event.SetNewStyleSheet(styleSheet);

    buffer.SendEvent(event);
}

/// Set list style. Passed range is in EXTERNAL format (as passed to wxRichTextCtrl functions).
// Do we actually need to create any automatic styles at all in this function?
// 

bool wxAutomaticStylesHelper::SetListStyle(const wxRichTextRange& r, wxRichTextListStyleDefinition* def, int flags, int startFrom, int specifiedLevel)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();
    wxRichTextParagraphLayoutBox* focusObject = GetFocusObject();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();
    wxRichTextRange range(r.ToInternal());

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    bool withUndo = ((flags & wxRICHTEXT_SETSTYLE_WITH_UNDO) != 0);
    // bool applyMinimal = ((flags & wxRICHTEXT_SETSTYLE_OPTIMIZE) != 0);
    bool specifyLevel = ((flags & wxRICHTEXT_SETSTYLE_SPECIFY_LEVEL) != 0);
    bool renumber = ((flags & wxRICHTEXT_SETSTYLE_RENUMBER) != 0);

    // Current number, if numbering
    int n = startFrom;

    bool changedStyleSheet = false;

    wxASSERT (!specifyLevel || (specifyLevel && (specifiedLevel >= 0)));

    // If we are associated with a control, make undoable; otherwise, apply immediately
    // to the data.

    bool haveControl = (GetRichTextCtrl() != NULL);

    wxRichTextAction* action = NULL;

    if (haveControl && withUndo)
    {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        action = new wxRichTextAction(NULL, _("Change List Style"), wxRICHTEXT_CHANGE_STYLE, & GetRichTextCtrl()->GetBuffer(), focusObject, GetRichTextCtrl());
#else
        action = new wxRichTextAction(NULL, _("Change List Style"), wxRICHTEXT_CHANGE_STYLE, & GetRichTextCtrl()->GetBuffer(), GetRichTextCtrl());
#endif
        action->SetRange(range);
        action->SetPosition(GetRichTextCtrl()->GetCaretPosition());
    }

    wxRichTextObjectList::compatibility_iterator node = focusObject->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);

        if (para && para->GetChildCount() > 0)
        {
            // Stop searching if we're beyond the range of interest
            if (para->GetRange().GetStart() > range.GetEnd())
                break;

            if (!para->GetRange().IsOutside(range))
            {
                // We'll be using a copy of the paragraph to make style changes,
                // not updating the buffer directly.
                wxRichTextParagraph* newPara wxDUMMY_INITIALIZE(NULL);

                if (haveControl && withUndo)
                {
                    newPara = new wxRichTextParagraph(*para);
                    action->GetNewParagraphs().AppendChild(newPara);

                    // Also store the old ones for Undo
                    action->GetOldParagraphs().AppendChild(new wxRichTextParagraph(*para));
                }
                else
                    newPara = para;

                if (def)
                {
                    // How is numbering going to work?
                    // If we are renumbering, or numbering for the first time, we need to keep
                    // track of the number for each level. But we might be simply applying a different
                    // list style.
                    // In Word, applying a style to several paragraphs, even if at different levels,
                    // reverts the level back to the same one. So we could do the same here.
                    // Renumbering will need to be done when we promote/demote a paragraph.

                    // We try to preserve the original style. If the existing style is an
                    // automatic style, we'll be replacing it, so make the base style the parent of
                    // the automatic style.
                    // If not an automatic style, then use this style as the base of the new automatic
                    // style.
                    wxString baseStyleName;
                    wxRichTextParagraphStyleDefinition* paraDef = NULL;
                    if (newPara->GetAttributes().HasParagraphStyleName())
                    {
                        paraDef = styleSheet->FindParagraphStyle(newPara->GetAttributes().GetParagraphStyleName());
                        if (paraDef)
                        {
                            if (IsAutomaticStyle(newPara->GetAttributes().GetParagraphStyleName()))
                                baseStyleName = paraDef->GetBaseStyle();
                            else
                                baseStyleName = newPara->GetAttributes().GetParagraphStyleName();
                        }
                    }

                    int originalListLevel = newPara->GetAttributes().GetOutlineLevel();
                    //bool haveListItem = newPara->GetAttributes().HasBulletStyle() && newPara->GetAttributes().HasListStyleName();

                    int thisIndent = newPara->GetAttributes().GetLeftIndent();
                    int thisLevel = specifyLevel ? specifiedLevel : originalListLevel;
                    if (!newPara->GetAttributes().HasOutlineLevel())
                        thisLevel = specifyLevel ? specifiedLevel : def->FindLevelForIndent(thisIndent);
                    bool hasOldNumber = newPara->GetAttributes().HasBulletNumber();
                    int oldNumber = newPara->GetAttributes().GetBulletNumber();

                    // Only create auto-style if we had one before
                    if (newPara->GetAttributes().HasParagraphStyleName() && !IsAutomaticStyle(newPara->GetAttributes().GetParagraphStyleName()))
                    {
                        // A style, but not an auto-style

                        wxRichTextAttr newStyle;
                        int leftIndent = 0;
                        if (paraDef)
                        {
                            newStyle = paraDef->GetStyleMergedWithBase(styleSheet);
                            leftIndent = newStyle.GetLeftIndent();
                        }

                        // Apply the overall list style, and item style for this level
                        wxRichTextAttr listAttr;
                        if (thisLevel >= 0)
                            listAttr = def->GetCombinedStyleForLevel(thisLevel, styleSheet);
                        wxRichTextApplyStyle(newStyle, listAttr);

                        newStyle.SetLeftIndent(/* leftIndent + */ listAttr.GetLeftIndent(), listAttr.GetLeftSubIndent());
                        
                        newPara->GetAttributes() = newStyle;
                        newPara->GetAttributes().SetListStyleName(def->GetName());
                        newPara->GetAttributes().SetOutlineLevel(thisLevel);
                        if (hasOldNumber)
                            newPara->GetAttributes().SetBulletNumber(oldNumber);
                    }
                    else
                    {
                        // Originally had an auto-style, or had no paragraph style: create auto-style
                        wxRichTextAttr autoStyle;

                        // Use the auto-style definition, or if non, use the original attributes
                        if (paraDef)
                            autoStyle = paraDef->GetStyleMergedWithBase(styleSheet);
                        else
                            autoStyle = newPara->GetAttributes();

                        // Remove old paragraph style name, if any
                        autoStyle.SetParagraphStyleName(wxEmptyString);
                        autoStyle.SetFlags(autoStyle.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                        // Also remove the list style name temporarily, since it's not relevant for auto-style search
                        autoStyle.SetListStyleName(wxEmptyString);
                        autoStyle.SetFlags(autoStyle.GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);

                        // Remove the bullet styles, for the same reason
                        autoStyle.SetFlags(autoStyle.GetFlags() & ~(wxTEXT_ATTR_BULLET_NUMBER|wxTEXT_ATTR_BULLET_STYLE|wxTEXT_ATTR_BULLET_TEXT|wxTEXT_ATTR_BULLET_NAME));
                        
                        bool createdNew = false;
                        wxRichTextParagraphStyleDefinition* newAutoStyle = FindOrCreateAutoParagraphStyle(autoStyle, baseStyleName, createdNew);
                        newPara->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);

                        int leftIndent = newPara->GetAttributes().GetLeftIndent();

                        // Apply the overall list style, and item style for this level
                        wxRichTextAttr listAttr;
                        if (thisLevel >= 0)
                            listAttr = def->GetCombinedStyleForLevel(thisLevel, styleSheet);
                        else
                            listAttr = def->GetStyleMergedWithBase(styleSheet);

                        wxRichTextApplyStyle(newPara->GetAttributes(), listAttr);
                        //newPara->GetAttributes().SetLeftIndent(leftIndent + listAttr.GetLeftIndent(), newPara->GetAttributes().GetLeftSubIndent());
                        newPara->GetAttributes().SetLeftIndent(listAttr.GetLeftIndent(), listAttr.GetLeftSubIndent());
                        
                        newPara->GetAttributes().SetListStyleName(def->GetName());
                        if (thisLevel >= 0)
                            newPara->GetAttributes().SetOutlineLevel(thisLevel);
                        else
                            newPara->GetAttributes().SetFlags(newPara->GetAttributes().GetFlags() & ~wxTEXT_ATTR_OUTLINE_LEVEL);
                        if (hasOldNumber)
                            newPara->GetAttributes().SetBulletNumber(oldNumber);
                        
                        if (createdNew)
                            changedStyleSheet = true;
                        
                        wxASSERT(newPara->GetAttributes().HasParagraphStyleName());
                        wxASSERT(newPara->GetAttributes().HasListStyleName());
                        wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());
                    }

                    // Now we need to do numbering
                    if (renumber)
                    {
                        newPara->GetAttributes().SetBulletNumber(n);
                    }

                    n ++;
                }
                else if (!newPara->GetAttributes().GetListStyleName().IsEmpty())
                {
                    // if def is NULL, remove list style, applying any associated paragraph style
                    // to restore the attributes

                    newPara->GetAttributes().SetListStyleName(wxEmptyString);
                    newPara->GetAttributes().SetLeftIndent(0, 0);
                    newPara->GetAttributes().SetBulletText(wxEmptyString);

                    // Eliminate the main list-related attributes
                    newPara->GetAttributes().SetFlags(newPara->GetAttributes().GetFlags() & ~wxTEXT_ATTR_LEFT_INDENT & ~wxTEXT_ATTR_BULLET_STYLE & ~wxTEXT_ATTR_BULLET_NUMBER & ~wxTEXT_ATTR_BULLET_TEXT & wxTEXT_ATTR_LIST_STYLE_NAME);

                    if (styleSheet && !newPara->GetAttributes().GetParagraphStyleName().IsEmpty())
                    {
                        wxRichTextParagraphStyleDefinition* def = styleSheet->FindParagraphStyle(newPara->GetAttributes().GetParagraphStyleName());
                        if (def)
                        {
                            newPara->GetAttributes() = def->GetStyleMergedWithBase(styleSheet);
                        }
                    }
                }
            }
        }

        node = node->GetNext();
    }

    // Do action, or delay it until end of batch.
    if (haveControl && withUndo)
        GetRichTextCtrl()->GetBuffer().SubmitAction(action);

    if (changedStyleSheet)
    {
        wxWindowID id = wxID_ANY;
        if (richTextCtrl)
            id = richTextCtrl->GetId();
        wxRichTextEvent event(wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED, id);
        event.SetEventObject(richTextCtrl);
        event.SetOldStyleSheet(styleSheet);
        event.SetNewStyleSheet(styleSheet);
        
        buffer.SendEvent(event);
    }

#if wxHAVE_RICHTEXT2
    wxASSERT_MSG(!richTextCtrl || (richTextCtrl->GetMargins().x > 0 && richTextCtrl->GetMargins().y > 0), wxT("Margins are zero!"));
#endif

    return true;
}

bool wxAutomaticStylesHelper::SetListStyle(const wxRichTextRange& range, const wxString& defName, int flags, int startFrom, int specifiedLevel)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    //wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    wxRichTextListStyleDefinition* def = styleSheet->FindListStyle(defName);
    if (def)
        return SetListStyle(range, def, flags, startFrom, specifiedLevel);
    else
        return false;
}

/// Clear list for given range
bool wxAutomaticStylesHelper::ClearListStyle(const wxRichTextRange& range, int flags)
{
    return SetListStyle(range, NULL, flags);
}

/// Number/renumber any list elements in the given range
bool wxAutomaticStylesHelper::NumberList(const wxRichTextRange& range, wxRichTextListStyleDefinition* def, int flags, int startFrom, int specifiedLevel)
{
    return DoNumberList(range, range, 0, def, flags, startFrom, specifiedLevel);
}

/// Number/renumber any list elements in the given range. Also do promotion or demotion of items, if specified
bool wxAutomaticStylesHelper::DoNumberList(const wxRichTextRange& range, const wxRichTextRange& promotionRange, int promoteBy,
                                                wxRichTextListStyleDefinition* def, int flags, int startFrom, int specifiedLevel)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    wxRichTextParagraphLayoutBox* focusObject = GetFocusObject();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    bool withUndo = ((flags & wxRICHTEXT_SETSTYLE_WITH_UNDO) != 0);
    // bool applyMinimal = ((flags & wxRICHTEXT_SETSTYLE_OPTIMIZE) != 0);
#ifdef __WXDEBUG__
    bool specifyLevel = ((flags & wxRICHTEXT_SETSTYLE_SPECIFY_LEVEL) != 0);
#endif

    bool renumber = ((flags & wxRICHTEXT_SETSTYLE_RENUMBER) != 0);

    // Max number of levels
    const int maxLevels = 10;

    // The level we're looking at now
    int currentLevel = -1;

    // The item number for each level
    int levels[maxLevels];
    int i;

    // Reset all numbering
    for (i = 0; i < maxLevels; i++)
    {
        if (startFrom != -1)
            levels[i] = startFrom-1;
        else if (renumber) // start again
            levels[i] = 0;
        else
            levels[i] = -1; // start from the number we found, if any
    }

    wxASSERT(!specifyLevel || (specifyLevel && (specifiedLevel >= 0)));

    // If we are associated with a control, make undoable; otherwise, apply immediately
    // to the data.

    bool haveControl = (GetRichTextCtrl() != NULL);

    wxRichTextAction* action = NULL;

    if (haveControl && withUndo)
    {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        action = new wxRichTextAction(NULL, _("Renumber List"), wxRICHTEXT_CHANGE_STYLE, & GetRichTextCtrl()->GetBuffer(), focusObject, GetRichTextCtrl());
#else
        action = new wxRichTextAction(NULL, _("Renumber List"), wxRICHTEXT_CHANGE_STYLE, & GetRichTextCtrl()->GetBuffer(), GetRichTextCtrl());
#endif
        action->SetRange(range);
        action->SetPosition(GetRichTextCtrl()->GetCaretPosition());
    }

    wxRichTextObjectList::compatibility_iterator node = focusObject->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);

        if (para && para->GetChildCount() > 0)
        {
            // Stop searching if we're beyond the range of interest
            if (para->GetRange().GetStart() > range.GetEnd())
                break;

            if (!para->GetRange().IsOutside(range))
            {
                // We'll be using a copy of the paragraph to make style changes,
                // not updating the buffer directly.
                wxRichTextParagraph* newPara wxDUMMY_INITIALIZE(NULL);

                if (haveControl && withUndo)
                {
                    newPara = new wxRichTextParagraph(*para);
                    action->GetNewParagraphs().AppendChild(newPara);

                    // Also store the old ones for Undo
                    action->GetOldParagraphs().AppendChild(new wxRichTextParagraph(*para));
                }
                else
                    newPara = para;

#if wxHAVE_CONTINUATION
                bool isContinuationPara = para->GetAttributes().HasBulletStyle() && (0 != (para->GetAttributes().GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION));
#endif

                wxRichTextListStyleDefinition* defToUse = def;
                if (!defToUse)
                {
                    if (styleSheet && !newPara->GetAttributes().GetListStyleName().IsEmpty())
                        defToUse = styleSheet->FindListStyle(newPara->GetAttributes().GetListStyleName());
                }

                if (defToUse)
                {
                    //wxRichTextParagraphStyleDefinition* paraDef = NULL;
                    int thisIndent = newPara->GetAttributes().GetLeftIndent();
                    int thisLevel;
                    if (specifiedLevel != -1)
                        thisLevel = specifiedLevel;
                    else if (newPara->GetAttributes().HasOutlineLevel())
                        thisLevel = newPara->GetAttributes().GetOutlineLevel();
                    else
                        thisLevel = defToUse->FindLevelForIndent(thisIndent);

                    bool hasNumber = newPara->GetAttributes().HasBulletNumber();
                    int originalNumber = newPara->GetAttributes().GetBulletNumber();

                    bool doPromote = ((promoteBy != 0) && !para->GetRange().IsOutside(promotionRange));

                    // Do promotion if specified
                    if (doPromote)
                    {
                        thisLevel = thisLevel - promoteBy;
                        if (thisLevel < 0)
                            thisLevel = 0;
                        if (thisLevel > 9)
                            thisLevel = 9;
                    }

                    if (currentLevel == -1)
                        currentLevel = thisLevel;
                    
                    // Same level as before, do nothing except increment level's number afterwards
                    if (currentLevel == thisLevel)
                    {
                    }
                    // A deeper level: start renumbering all levels after current level
                    else if (thisLevel > currentLevel)
                    {
                        for (i = currentLevel+1; i <= thisLevel; i++)
                        {
                            levels[i] = 0;
                        }
                        currentLevel = thisLevel;
                    }
                    else if (thisLevel < currentLevel)
                    {
                        currentLevel = thisLevel;
                    }
                    
                    // Use the current numbering if -1 and we have a bullet number already
                    if (levels[currentLevel] == -1)
                    {
                        if (newPara->GetAttributes().HasBulletNumber())
                            levels[currentLevel] = newPara->GetAttributes().GetBulletNumber();
                        else
                            levels[currentLevel] = 1;
                    }
                    else
                    {
#if wxHAVE_CONTINUATION
                        if (!isContinuationPara)
#endif
                            levels[currentLevel] ++;
                    }

#if defined(wxHAVE_RICHTEXT2)
                    wxRichTextAttr newStyle;
#else
                    wxTextAttrEx newStyle;
#endif
                    if (newPara->GetAttributes().HasParagraphStyleName())
                    {
                        wxRichTextParagraphStyleDefinition* paraDef = styleSheet->FindParagraphStyle(newPara->GetAttributes().GetParagraphStyleName());
                        if (paraDef)
                            newStyle = paraDef->GetStyleMergedWithBase(styleSheet);
                        else
                            newStyle = newPara->GetAttributes();
                    }
                    else
                        newStyle = newPara->GetAttributes();

                    // Apply the overall list style, and item style for this level
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                    wxRichTextAttr listStyle;
                    if (thisLevel >= 0)
                        listStyle = defToUse->GetCombinedStyleForLevel(thisLevel, styleSheet);
                    newStyle.Apply(listStyle);
#else
                    wxTextAttrEx listStyle;
                    if (thisLevel >= 0)
                        listStyle = defToUse->GetCombinedStyleForLevel(thisLevel, styleSheet);
                    wxRichTextApplyStyle(newStyle, listStyle);
#endif

                    // OK, we've (re)applied the style, now let's get the numbering right.

                    if (renumber || doPromote)
                        newStyle.SetBulletNumber(levels[currentLevel]);
                    else if (hasNumber)
                        newStyle.SetBulletNumber(originalNumber);

                    newStyle.SetListStyleName(defToUse->GetName());
                    newStyle.SetOutlineLevel(thisLevel);

                    // Create the bullet text if an outline list
                    if (listStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_OUTLINE)
                    {
                        wxString text;
                        for (i = 0; i <= currentLevel; i++)
                        {
                            if (!text.IsEmpty())
                                text += wxT(".");
                            text += wxString::Format(wxT("%d"), levels[i]);
                        }
                        newStyle.SetBulletText(text);
                    }

                    newPara->GetAttributes() = newStyle;

#if wxHAVE_CONTINUATION
                    // Restore list item continuation paragraph marker, if any
                    if (isContinuationPara)
                        newPara->GetAttributes().SetBulletStyle(newPara->GetAttributes().GetBulletStyle() | wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);
#endif
                }
            }
        }

        node = node->GetNext();
    }

    // Do action, or delay it until end of batch.
    if (haveControl && withUndo)
        GetRichTextCtrl()->GetBuffer().SubmitAction(action);

    return true;
}

bool wxAutomaticStylesHelper::NumberList(const wxRichTextRange& range, const wxString& defName, int flags, int startFrom, int specifiedLevel)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    // wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    wxRichTextListStyleDefinition* def = NULL;
    if (!defName.IsEmpty())
        def = styleSheet->FindListStyle(defName);
    return NumberList(range, def, flags, startFrom, specifiedLevel);
}

/// Promote the list items within the given range. promoteBy can be a positive or negative number, e.g. 1 or -1
bool wxAutomaticStylesHelper::PromoteList(int promoteBy, const wxRichTextRange& range, wxRichTextListStyleDefinition* def, int flags, int specifiedLevel)
{
    // TODO
    // One strategy is to first work out the range within which renumbering must occur. Then could pass these two ranges
    // to NumberList with a flag indicating promotion is required within one of the ranges.
    // Find first and last paragraphs in range. Then for first, calculate new indentation and look back until we find
    // a paragraph that either has no list style, or has one that is different or whose indentation is less.
    // We start renumbering from the para after that different para we found. We specify that the numbering of that
    // list position will start from 1.
    // Similarly, we look after the last para in the promote range for an indentation that is less (or no list style).
    // We can end the renumbering at this point.

    // For now, only renumber within the promotion range.

    return DoNumberList(range, range, promoteBy, def, flags, 1, specifiedLevel);
}

bool wxAutomaticStylesHelper::PromoteList(int promoteBy, const wxRichTextRange& range, const wxString& defName, int flags, int specifiedLevel)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    //wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    wxRichTextListStyleDefinition* def = NULL;
    if (!defName.IsEmpty())
        def = styleSheet->FindListStyle(defName);
    return PromoteList(promoteBy, range, def, flags, specifiedLevel);
}

/// Add or remove list formatting preserving bullets or numbering
bool wxAutomaticStylesHelper::DoListify(const wxRichTextRange& range, const wxString& bulletListName, const wxString& numberListName, int flags, bool listify)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    wxRichTextParagraphLayoutBox* focusObject = GetFocusObject();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    wxRichTextListStyleDefinition* bulletDef = NULL;
    if (!bulletListName.IsEmpty())
        bulletDef = styleSheet->FindListStyle(bulletListName);

    wxRichTextListStyleDefinition* numberDef = NULL;
    if (!numberListName.IsEmpty())
        numberDef = styleSheet->FindListStyle(numberListName);

    bool withUndo = ((flags & wxRICHTEXT_SETSTYLE_WITH_UNDO) != 0);
    // bool applyMinimal = ((flags & wxRICHTEXT_SETSTYLE_OPTIMIZE) != 0);
#ifdef __WXDEBUG__
    bool specifyLevel = ((flags & wxRICHTEXT_SETSTYLE_SPECIFY_LEVEL) != 0);
#endif

    // If we are associated with a control, make undoable; otherwise, apply immediately
    // to the data.

    bool haveControl = (GetRichTextCtrl() != NULL);

    wxRichTextParagraphLayoutBox paragraphs;

    int changeCount = 0;
    int newStylesCount = 0;

    wxRichTextRange actualRange(range);

    wxRichTextObjectList::compatibility_iterator node = focusObject->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);

        if (para && para->GetChildCount() > 0)
        {
            // Stop searching if we're beyond the range of interest
            if (para->GetRange().GetStart() > range.GetEnd())
                break;

            if (!para->GetRange().IsOutside(range))
            {
                if (para->GetRange().GetStart() < actualRange.GetStart())
                    actualRange.SetStart(para->GetRange().GetStart());

                actualRange.SetEnd(para->GetRange().GetEnd());

                // We'll be using a copy of the paragraph to make style changes,
                // not updating the buffer directly.
                wxRichTextParagraph* newPara wxDUMMY_INITIALIZE(NULL);

                if (haveControl && withUndo)
                {
                    newPara = new wxRichTextParagraph(*para);
                    paragraphs.AppendChild(newPara);
                }
                else
                    newPara = para;

#if wxHAVE_CONTINUATION
                bool isContinuationPara = para->GetAttributes().HasBulletStyle() && (0 != (para->GetAttributes().GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION));
#endif

                if (listify)
                {
                    // Listify
                    if (!para->GetAttributes().HasListStyleName())
                    {
                        wxRichTextPlainText *text = wxDynamicCast(newPara->GetChild(0), wxRichTextPlainText);
                        if (text)
                        {
                            wxString str(text->GetText());
                            // Trim space from start
                            str.Trim(false);

                            wxRichTextAttr listAttr;
                            listAttr.SetFlags(wxTEXT_ATTR_BULLET_STYLE);
                            listAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_ALIGN_RIGHT);

                            int bulletFlags = 0;
                            bool hasLeftParenthesis = false;
                            if (!str.IsEmpty() && str[0] == wxT('('))
                            {
                                str = str.Mid(1);
                                listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_PARENTHESES);
                                hasLeftParenthesis = true;
                            }

                            if (!str.IsEmpty())
                            {
                                int number = 0;
                                wxString token;
                                bool haveNumber = false;
                                bool haveBullet = false;
                                if (::wxIsdigit(str[0]))
                                {
                                    while (!str.IsEmpty())
                                    {
                                        wxChar ch = str[0];
                                        if (wxIsdigit(ch))
                                        {
                                            token = token + ch;
                                            str = str.Mid(1);
                                        }
                                        else
                                            break;
                                    }
                                    listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_ARABIC);
                                    listAttr.SetBulletNumber(wxAtoi(token));
                                    haveNumber = true;
                                }
                                else if (wxIsalpha(str[0]) && str.Length() > 1 && !wxIsalpha(str[1]))
                                {
                                    token = str[0];
                                    str = str.Mid(1);
                                    if (token == wxT("o"))
                                    {
                                        listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_STANDARD);
                                        listAttr.SetBulletName(wxT("standard/circle-outline"));
                                        haveBullet = true;
                                    }
                                    else
                                    {
                                        if (::wxIsupper(token[0]))
                                        {
                                            listAttr.SetBulletNumber(int(token[0]) - 64);
                                            listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER);
                                        }
                                        else
                                        {
                                            listAttr.SetBulletNumber(int(token[0]) - 96);
                                            listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER);
                                        }

                                        haveNumber = true;
                                    }
                                }
                                else if (str.Length() > 1 && ((DataUtilities::Iswhitespace(str[1]) || str[1] == wxT(')') || str[1] == wxT('.'))))
                                {
                                    token = str.Mid(0, 1);
                                    str = str.Mid(1);

                                    if (token == wxT("*") || token == wxT("-") || token == wxT("~"))
                                    {
                                        listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_STANDARD);
                                        listAttr.SetBulletName(wxT("standard/circle"));
                                    }
                                    else
                                    {
                                        listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_SYMBOL);
                                        listAttr.SetBulletText(token);
                                    }

                                    haveBullet = true;
                                }

                                if (haveNumber || haveBullet)
                                {
                                    str.Trim(false);
                                    if (!str.IsEmpty() && str[0] == wxT(')'))
                                    {
                                        if (!hasLeftParenthesis)
                                            listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS);
                                        str = str.Mid(1);
                                    }
                                    if (!str.IsEmpty() && str[0] == wxT('.'))
                                    {
                                        listAttr.SetBulletStyle(listAttr.GetBulletStyle()|wxTEXT_ATTR_BULLET_STYLE_PERIOD);
                                        str = str.Mid(1);
                                    }
                                    str.Trim(false);

                                    text->SetText(str);
                                    changeCount ++;

                                    // Set the list style
                                    bool created = false;
                                    wxRichTextListStyleDefinition* listDef = FindOrCreateListStyle(styleSheet, listAttr, created);
                                    if (listDef)
                                    {
                                        if (created)
                                        {
                                            newStylesCount ++;
                                        }

                                        wxRichTextAttr allListAttr = listDef->GetCombinedStyleForLevel(0, styleSheet);

#if wxHAVE_RICHTEXT2
                                        newPara->GetAttributes().Apply(allListAttr);
#else
                                        wxRichTextApplyStyle(newPara->GetAttributes(), allListAttr);
#endif
                                        if (listAttr.GetBulletNumber())
                                            newPara->GetAttributes().SetBulletNumber(listAttr.GetBulletNumber());
                                        newPara->GetAttributes().SetOutlineLevel(0);
                                        newPara->GetAttributes().SetListStyleName(listDef->GetName());
                                    }
                                }
                            }
                        }
                    }
                }
                else
                {
                    // Delistify
                    if (para->GetAttributes().HasListStyleName() && !newPara->GetAttributes().GetListStyleName().IsEmpty())
                    {
                        wxString currentlistDefName(newPara->GetAttributes().GetListStyleName());
                        wxRichTextListStyleDefinition* listDef = styleSheet->FindListStyle(currentlistDefName);
                        if (listDef)
                        {
                            if (!isContinuationPara)
                            {
                                wxString str(RichTextUtilities::GetListBulletText(newPara->GetAttributes()));
                                str << wxT(" ");
                                wxRichTextPlainText *text = wxDynamicCast(newPara->GetChild(0), wxRichTextPlainText);
                                if (text)
                                    text->SetText(str + text->GetText());
                                else
                                {
                                    text = new wxRichTextPlainText(str);
                                    newPara->InsertChild(text, newPara->GetChild(0));
                                }
                            }

                            // TODO: do we want to apply the list item indent to the current paragraph?
                            // For now, we should apply the correct indent

                            wxRichTextParagraphStyleDefinition* paraDef = styleSheet->FindParagraphStyle(newPara->GetAttributes().GetParagraphStyleName());
                            if (paraDef)
                            {
                                wxRichTextAttr paraAttr;
#ifdef wxHAVE_RICHTEXT2
                                wxRichTextStyleSheetDefaults defaults(styleSheet);
                                defaults.ApplyDefaults(paraAttr);
#endif
                                paraAttr.Apply(paraDef->GetStyleMergedWithBase(styleSheet));

                                newPara->GetAttributes() = paraAttr;
                            }

                            newPara->GetAttributes().SetListStyleName(wxEmptyString);
                            newPara->GetAttributes().SetBulletStyle(0);
                            newPara->GetAttributes().SetBulletFont(wxEmptyString);
                            newPara->GetAttributes().SetBulletNumber(0);
                            newPara->GetAttributes().SetBulletName(wxEmptyString);
                            newPara->GetAttributes().SetBulletText(wxEmptyString);
#ifdef wxHAVE_RICHTEXT2
                            newPara->GetAttributes().RemoveFlag(wxTEXT_ATTR_LIST_STYLE_NAME|wxTEXT_ATTR_BULLET_STYLE|wxTEXT_ATTR_BULLET_NUMBER|wxTEXT_ATTR_BULLET_NAME|wxTEXT_ATTR_BULLET_NAME);
#else
                            newPara->GetAttributes().SetFlags(newPara->GetAttributes().GetFlags() & ~(wxTEXT_ATTR_LIST_STYLE_NAME|wxTEXT_ATTR_BULLET_STYLE|wxTEXT_ATTR_BULLET_NUMBER|wxTEXT_ATTR_BULLET_NAME|wxTEXT_ATTR_BULLET_NAME));
#endif

                            changeCount ++;
                        }
                    }
                }
            }
        }

        node = node->GetNext();
    }

    // Do action, or delay it until end of batch.
    if (haveControl && withUndo)
    {
        // Might be no commands to do
        if (changeCount == 0)
        {
            // Do nothing
        }
        else
        {
            wxString cmdName;
            if (listify)
                cmdName = _("Listify");
            else
                cmdName = _("Delistify");
            paragraphs.UpdateRanges();
            
            GetRichTextCtrl()->BeginBatchUndo(cmdName);
            GetRichTextCtrl()->GetBuffer().DeleteRangeWithUndo(actualRange, GetRichTextCtrl());
            GetRichTextCtrl()->GetBuffer().InsertParagraphsWithUndo(actualRange.GetStart(), paragraphs, GetRichTextCtrl());
            GetRichTextCtrl()->EndBatchUndo();
        }
    }

    if (newStylesCount > 0)
    {
        wxWindowID id = wxID_ANY;
        if (GetRichTextCtrl())
            id = GetRichTextCtrl()->GetId();
        wxRichTextEvent event(wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED, id);
        event.SetEventObject(GetRichTextCtrl());
        event.SetOldStyleSheet(styleSheet);
        event.SetNewStyleSheet(styleSheet);
        
        buffer.SendEvent(event);
    }

    return true;
}

bool wxAutomaticStylesHelper::Listify(const wxRichTextRange& range, const wxString& bulletListName, const wxString& numberListName, int flags, bool listify)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    return DoListify(range, bulletListName, numberListName, flags, listify);
}

/// Find or create a list style definition whose level 1 attributes match these.
wxRichTextListStyleDefinition* wxAutomaticStylesHelper::FindOrCreateListStyle(wxRichTextStyleSheet* sheet, wxRichTextAttr& listAttr1, bool& createdStyle)
{
    wxRichTextAttr listAttr(listAttr1);
    listAttr.SetBulletNumber(0);
#ifdef wxHAVE_RICHTEXT2
    listAttr.RemoveFlag(wxTEXT_ATTR_BULLET_NUMBER);
#else
    listAttr.SetFlags(listAttr.GetFlags() & ~wxTEXT_ATTR_BULLET_NUMBER);
#endif

    createdStyle = false;
    int i;
    for (i = 0; i < int(sheet->GetListStyleCount()); i++)
    {
        wxRichTextListStyleDefinition* def = sheet->GetListStyle(i);
        if (def->GetLevelAttributes(0)->GetBulletStyle() == listAttr.GetBulletStyle() &&
            def->GetLevelAttributes(0)->GetBulletName() == listAttr.GetBulletName() &&
            def->GetLevelAttributes(0)->GetBulletText() == listAttr.GetBulletText())
        {
            return def;
        }
    }
    wxString prefix;
    if (listAttr.GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_SYMBOL|wxTEXT_ATTR_BULLET_STYLE_STANDARD))
        prefix = wxT("Bullet List");
    else
        prefix = wxT("Numbered List");
    i = 1;
    wxString formatStr = prefix + wxT(" %d");
    wxString name = wxString::Format(formatStr, i);
    while (sheet->FindListStyle(name))
    {
        i ++;
        name = wxString::Format(formatStr, i);
    }

    // Make all levels pretty much the same for now.
    wxRichTextListStyleDefinition* def = new wxRichTextListStyleDefinition(name);
    for (i = 0; i < 10; i++)
    {
        wxRichTextAttr attr(listAttr);
        attr.SetLeftIndent((i+1)*60, 60);

        (*def->GetLevelAttributes(i)) = attr;
    }
    sheet->AddListStyle(def);

    createdStyle = true;
    return def;
}

/// Apply the style sheet to the buffer, for example if the styles have changed.
bool wxAutomaticStylesHelper::ApplyStyleSheet(wxRichTextStyleSheet* styleSheet)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    //wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();

    wxASSERT(styleSheet != NULL);
    if (!styleSheet)
        return false;

    wxRichTextFastStyleSheet fastStyleSheet(styleSheet);
    wxRichTextFontTable fontTable;

    int foundCount = 0;

    ApplyStyleSheet(styleSheet, buffer, fastStyleSheet, fontTable, foundCount);

    return foundCount != 0;
}

bool wxAutomaticStylesHelper::ApplyStyleSheet(wxRichTextStyleSheet* styleSheet,
                                              wxRichTextParagraphLayoutBox& container,
                                              wxRichTextFastStyleSheet& fastStyleSheet,
                                              wxRichTextFontTable& fontTable, int& foundCount)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxASSERT(styleSheet != NULL);
    if (!styleSheet)
        return false;

    wxRichTextAttr basicAttr(container.GetBasicStyle());
    if (container.GetBasicStyle().HasParagraphStyleName())
    {
        wxRichTextParagraphStyleDefinition* paraDef = fastStyleSheet.FindParagraphStyle(container.GetBasicStyle().GetParagraphStyleName());
        if (paraDef)
        {
            basicAttr.Apply(fastStyleSheet.GetStyleMergedWithBase(paraDef));
            container.SetBasicStyle(basicAttr);
            foundCount ++;
        }
    }

    if (container.GetBasicStyle().HasCharacterStyleName())
    {
        wxRichTextCharacterStyleDefinition* charDef = fastStyleSheet.FindCharacterStyle(container.GetBasicStyle().GetCharacterStyleName());
        if (charDef)
        {
            basicAttr.Apply(fastStyleSheet.GetStyleMergedWithBase(charDef));
            container.SetBasicStyle(basicAttr);
            foundCount ++;
        }
    }

#ifdef wxHAVE_RICHTEXT2
    wxRichTextStyleSheetDefaults sheetDefaults(styleSheet);
    if (sheetDefaults.ApplyDefaults(basicAttr))
        container.SetBasicStyle(basicAttr);
#endif

    wxRichTextObjectList::compatibility_iterator node = container.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);

#ifdef wxHAVE_RICHTEXT2
        wxRichTextParagraphLayoutBox* c = wxDynamicCast(node->GetData(), wxRichTextParagraphLayoutBox);
        if (c && c->IsTopLevel())
        {
            ApplyStyleSheet(styleSheet,
                            *c,
                            fastStyleSheet,
                            fontTable,
                            foundCount);
        }
#endif

        if (para)
        {
            // Combine paragraph and list styles. If there is a list style in the original attributes,
            // the current indentation overrides anything else and is used to find the item indentation.
            // Also, for applying paragraph styles, consider having 2 modes: (1) we merge with what we have,
            // thereby taking into account all user changes, (2) reset the style completely (except for indentation/list
            // exception as above).
            // Problem: when changing from one list style to another, there's a danger that the level info will get lost.
            // So when changing a list style interactively, could retrieve level based on current style, then
            // set appropriate indent and apply new style.

            wxRichTextListStyleDefinition* listDef = NULL;
            if (para->GetAttributes().HasListStyleName())
                listDef = fastStyleSheet.FindListStyle(para->GetAttributes().GetListStyleName());

            wxRichTextParagraphStyleDefinition* paraDef = NULL;
            wxString originalParagraphStyleName = para->GetAttributes().GetParagraphStyleName();
            if (para->GetAttributes().HasParagraphStyleName())
                paraDef = fastStyleSheet.FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());

            int originalListLevel = para->GetAttributes().GetOutlineLevel();
            //bool haveListItem = para->GetAttributes().HasBulletStyle() && para->GetAttributes().HasListStyleName();
            // May have an outline but no list style (e.g. when applying automatic numbering)
            bool hasListLevel = para->GetAttributes().HasOutlineLevel() && para->GetAttributes().GetOutlineLevel() > -1; // && para->GetAttributes().HasListStyleName();

            bool hasNumber = para->GetAttributes().HasBulletNumber();
            int oldNumber = para->GetAttributes().GetBulletNumber();

            int oldBulletStyle = para->GetAttributes().GetBulletStyle();
            wxString oldBulletText = para->GetAttributes().GetBulletText();
            
            int currentIndent = para->GetAttributes().GetLeftIndent();
            if (!para->GetAttributes().HasOutlineLevel() && listDef)
            {
                originalListLevel = listDef->FindLevelForIndent(currentIndent);
                wxASSERT(originalListLevel != -1);
            }

#if wxHAVE_CONTINUATION
            bool isContinuationPara = para->GetAttributes().HasBulletStyle() && (0 != (para->GetAttributes().GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION));
#endif

            if (paraDef && !listDef)
            {
                wxRichTextAttr attr = fastStyleSheet.GetStyleMergedWithBase(paraDef);
                para->GetAttributes() = wxMakeTextAttrEx(attr, fontTable);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                RichTextUtilities::SetAdvancedAttributes(para, fastStyleSheet.GetAdvancedStyleMergedWithBase(paraDef));
#endif

                foundCount ++;
            }
            else if (listDef && !paraDef)
            {
                if (originalListLevel > -1)
                {
                    wxRichTextAttr attr = fastStyleSheet.GetStyleMergedWithBase(listDef);
                    para->GetAttributes() = wxMakeTextAttrEx(attr, fontTable);

                    // Apply the style for this level
                    attr.Apply(* listDef->GetLevelAttributes(originalListLevel));

                    // In case we had a paragraph style, but it wasn't found - restore it.
                    if (!originalParagraphStyleName.IsEmpty())
                        attr.SetParagraphStyleName(originalParagraphStyleName);

                    foundCount ++;
                }
            }
            else if (listDef && paraDef)
            {
                if (originalListLevel > -1)
                {
                    // Combines overall list style, style for level, and paragraph style
                    wxRichTextAttr levelAttr(*listDef->GetLevelAttributes(originalListLevel));
                    wxRichTextAttr attr;
                    int listLeftIndent = levelAttr.GetLeftIndent();
                    int listLeftSubIndent = levelAttr.GetLeftSubIndent();

                    // Apply paragraph style, e.g. from paragraph style definition
                    wxRichTextAttr paraAttr = fastStyleSheet.GetStyleMergedWithBase(paraDef);
                    attr.Apply(paraAttr);

                    // Apply the overall paragraph style in the list definition, if any
                    attr.Apply(fastStyleSheet.GetStyleMergedWithBase(listDef));

                    // Apply the individual level attributes, so they override any others.
                    attr.Apply(levelAttr);

                    // NEW 2020-05-15: no longer add indent. No other word processor does.
                    attr.SetLeftIndent(listLeftIndent, listLeftSubIndent);
                    //attr.SetLeftIndent(listLeftIndent + paraAttr.GetLeftIndent(), listLeftSubIndent);

                    para->GetAttributes() = wxMakeTextAttrEx(attr, fontTable);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    RichTextUtilities::SetAdvancedAttributes(para, fastStyleSheet.GetAdvancedStyleMergedWithBase(paraDef));
#endif

                    foundCount ++;
                }
            }

#if wxHAVE_CONTINUATION
            // Restore list item continuation paragraph marker, if any
            if (isContinuationPara)
                para->GetAttributes().SetBulletStyle(para->GetAttributes().GetBulletStyle() | wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);
#endif

            if (hasNumber)
                para->GetAttributes().SetBulletNumber(oldNumber);

            // Account for bullet attributes set from the application and not via list definition
            if (!listDef)
            {
                if (!para->GetAttributes().HasBulletStyle() && oldBulletStyle != 0)
                    para->GetAttributes().SetBulletStyle(oldBulletStyle);
                if (!para->GetAttributes().HasBulletText() && !oldBulletText.IsEmpty())
                    para->GetAttributes().SetBulletText(oldBulletText);
            }
            
            // JACS 2017-01-31: try not to set OLD level unless we either have a list style
            // or we are in auto-numbering mode
            if (hasListLevel && (listDef || !oldBulletText.IsEmpty()))
                para->GetAttributes().SetOutlineLevel(originalListLevel);

            // JACS 2010-05-04 - apply character styles too.
            wxRichTextObjectList::compatibility_iterator childNode = para->GetChildren().GetFirst();
            while (childNode)
            {
                wxRichTextObject* obj = childNode->GetData();
                if (obj->GetAttributes().HasCharacterStyleName())
                {
                    wxString url;
                    if (obj->GetAttributes().HasURL())
                        url = obj->GetAttributes().GetURL();

                    wxRichTextCharacterStyleDefinition* def = fastStyleSheet.FindCharacterStyle(obj->GetAttributes().GetCharacterStyleName());
                    if (def)
                    {
#ifdef wxHAVE_RICHTEXT2
                        // Save text box attributes
                        wxTextBoxAttr textBox = obj->GetAttributes().GetTextBoxAttr();
#endif
                        obj->GetAttributes() = wxMakeTextAttrEx(fastStyleSheet.GetStyleMergedWithBase(def), fontTable);

#ifdef wxHAVE_RICHTEXT2
                        // Restore text box attributes
                        obj->GetAttributes().GetTextBoxAttr() = textBox;
#endif

                        // JACS: don't want to wipe out URL which is ad-hoc 'content' and not defined
                        // in a style definition.
                        if (!url.IsEmpty())
                            obj->GetAttributes().SetURL(url);
                    }
                }

#ifdef wxHAVE_RICHTEXT2
                if (RichTextUtilities::CanHaveBoxStyle(obj))
                {
                    if (RichTextUtilities::GetBoxAttributes(obj).GetTextBoxAttr().HasBoxStyleName())
                    {
                        wxRichTextBoxStyleDefinition* def = fastStyleSheet.FindBoxStyle(RichTextUtilities::GetBoxAttributes(obj).GetTextBoxAttr().GetBoxStyleName());
                        if (def)
                        {
                            wxRichTextAttr attr = fastStyleSheet.GetStyleMergedWithBase(def);
                            RichTextUtilities::SetBoxAttributes(obj, attr);
                        }
                    }
                }

                if (obj->IsTopLevel())
                {
                    wxRichTextParagraphLayoutBox* container2 = wxDynamicCast(obj, wxRichTextParagraphLayoutBox);
                    if (container2)
                    {
                        ApplyStyleSheet(styleSheet,
                                        *container2,
                                        fastStyleSheet,
                                        fontTable,
                                        foundCount);
                    }
                }
#endif

                childNode = childNode->GetNext();
            }
        }

        node = node->GetNext();
    }

    return foundCount != 0;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
/// Apply style to selection or current cursor position
bool wxAutomaticStylesHelper::ApplyToSelection(const wxRichTextAttr& style, int flags)
{
    wxRichTextAdvancedAttr advancedStyle;
    return ApplyToSelection(style, advancedStyle, flags);
}
#endif

/// Apply style to selection or current cursor position
bool wxAutomaticStylesHelper::ApplyToSelection(const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedStyle,
#endif
    int flags)
{
    if (!GetBuffer() || !GetBuffer()->GetRichTextCtrl())
        return false;

#ifdef wxHAVE_RICHTEXT2
    if (GetRichTextCtrl()->HasUnfocusedSelection() && !GetRichTextCtrl()->HasSelection())
    {
        wxRichTextSelection selection = GetRichTextCtrl()->GetSelection();

        if (selection.GetCount() > 1)
            GetRichTextCtrl()->BeginBatchUndo(_("Change Style"));

        // We assume for now that if the container is not the same as the focus object, then
        // we have selected a series of containers, so we have to get the whole range of each of
        // the objects indexed by the ranges. I.e. the range only identifies the object.
        wxRichTextParagraphLayoutBox* container = selection.GetContainer();
        if (container)
        {
            size_t i;
            for (i = 0; i < selection.GetCount(); i++)
            {
                wxRichTextRange range = selection.GetRange(i);
                wxRichTextParagraphLayoutBox* focusObject = wxDynamicCast(container->GetChildAtPosition(range.GetStart()), wxRichTextParagraphLayoutBox);

                if (focusObject)
                {
                    SetFocusObject(focusObject);
                    SetStyle(focusObject->GetOwnRange().FromInternal(), style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                        advancedStyle,
#endif
                        flags);
                }
            }
        }

        if (selection.GetCount() > 1)
            GetRichTextCtrl()->EndBatchUndo();
        return true;
    }
    else
#endif
    {
        if (flags & wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY)
        {
            if (GetRichTextCtrl()->HasSelection())
            {
                wxRichTextRange range = GetSelectionOrParagraphRange();
                return SetStyle(range, style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    advancedStyle,
#endif
                    flags);
            }
            else
            {
                // TODO! for advanced attributes
                SetAndShowDefaultStyle(style);
                return true;
            }
        }
        else
        {
            wxRichTextRange range = GetSelectionOrParagraphRange();
            return SetStyle(range, style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    advancedStyle,
#endif
                    flags);
        }
    }
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
bool wxAutomaticStylesHelper::ApplyToSelection(const wxRichTextRange& range, const wxRichTextAttr& style, int flags)
{
    return SetStyle(range, style, flags);
}
#endif

bool wxAutomaticStylesHelper::ApplyToSelection(const wxRichTextRange& range, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                               const wxRichTextAdvancedAttr& advancedStyle,
#endif
                                               int flags)
{
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    return SetStyle(range, style, advancedStyle, flags);
#else
    return SetStyle(range, style, flags);
#endif
}

#ifdef wxHAVE_RICHTEXT2
/// Set box style. Passed range is in EXTERNAL format (as passed to wxRichTextCtrl functions).
/// Pass NULL to remove box style.
bool wxAutomaticStylesHelper::SetBoxStyle(const wxRichTextRange& r, wxRichTextBoxStyleDefinition* def, int flags)
{
    wxASSERT(GetBuffer() != NULL);
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = * GetBuffer();
    //wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();
    wxRichTextParagraphLayoutBox* focusObject = GetFocusObject();

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();
    wxRichTextRange range(r.ToInternal());
    wxRichTextAttr attr;
    if (def)
    {
        attr = def->GetStyleMergedWithBase(styleSheet);
        attr.GetTextBoxAttr().SetBoxStyleName(def->GetName());
    }

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    // If we are associated with a control, make undoable; otherwise, apply immediately
    // to the data.
    bool withUndo = ((flags & wxRICHTEXT_SETSTYLE_WITH_UNDO) != 0);
    bool haveControl = (GetRichTextCtrl() != NULL);
    int actionCount = 0;

    wxRichTextIterator it(focusObject, wxRichTextIterator::NORECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj->GetRange().GetStart() > range.GetEnd())
            break;

        if (!obj->GetRange().IsOutside(range) && RichTextUtilities::CanHaveBoxStyle(obj))
        {
            if (withUndo && haveControl)
            {
                if (actionCount == 0)
                    buffer.BeginBatchUndo(_("Change Box Style"));

                wxRichTextObject* clone = obj->Clone();

                if (def)
                    RichTextUtilities::SetBoxAttributes(clone, attr);
                else if (clone->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
                {
                    clone->GetAttributes().GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                    clone->GetAttributes().GetTextBoxAttr().SetFlags(clone->GetAttributes().GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                }

                wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Box Style"), wxRICHTEXT_CHANGE_OBJECT, & buffer, obj->GetParentContainer(), GetRichTextCtrl());
                action->SetOldAndNewObjects(obj, clone);
                action->SetPosition(obj->GetRange().GetStart());
                action->SetRange(obj->GetRange());
                buffer.SubmitAction(action);
                actionCount ++;
            }
            else
            {
                if (def)
                    RichTextUtilities::SetBoxAttributes(obj, attr);
                else
                {
                    obj->GetAttributes().GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                    obj->GetAttributes().GetTextBoxAttr().SetFlags(obj->GetAttributes().GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                }
            }
        }

        it.NextObject();
    }
    
    if (actionCount > 0)
        buffer.EndBatchUndo();

    return true;
}

bool wxAutomaticStylesHelper::ApplyBoxStyle(wxRichTextBoxStyleDefinition* def)
{
    //wxRichTextParagraphLayoutBox* focusObject = GetRichTextCtrl()->GetFocusObject();
    wxRichTextAttr attr = def->GetStyleMergedWithBase(GetRichTextCtrl()->GetStyleSheet());

    wxRichTextRange range = GetRichTextCtrl()->GetSelectionRange();
    SetBoxStyle(range, def);

    return true;
}
#endif

// Given a character position at which there is a list style, find the range
// encompassing the same list style by looking backwards and forwards.
wxRichTextRange wxAutomaticStylesHelper::FindRangeForList(long pos, bool& isNumberedList)
{
    wxRichTextParagraphLayoutBox* focusObject = GetFocusObject();
    wxRichTextRange range = wxRichTextRange(-1, -1);
    wxRichTextParagraph* para = focusObject->GetParagraphAtPosition(pos);
    if (!para || !para->GetAttributes().HasListStyleName())
        return range;
    else
    {
        wxString listStyle = para->GetAttributes().GetListStyleName();
        range = para->GetRange();

        isNumberedList = para->GetAttributes().HasBulletNumber();

        // Search back
        wxRichTextObjectList::compatibility_iterator initialNode = focusObject->GetChildren().Find(para);
        if (initialNode)
        {
            wxRichTextObjectList::compatibility_iterator startNode = initialNode->GetPrevious();
            while (startNode)
            {
                wxRichTextParagraph* p = wxDynamicCast(startNode->GetData(), wxRichTextParagraph);
                if (p)
                {
                    if (!p->GetAttributes().HasListStyleName() || p->GetAttributes().GetListStyleName() != listStyle)
                        break;
                    else
                        range.SetStart(p->GetRange().GetStart());
                }

                startNode = startNode->GetPrevious();
            }

            // Search forward
            wxRichTextObjectList::compatibility_iterator endNode = initialNode->GetNext();
            while (endNode)
            {
                wxRichTextParagraph* p = wxDynamicCast(endNode->GetData(), wxRichTextParagraph);
                if (p)
                {
                    if (!p->GetAttributes().HasListStyleName() || p->GetAttributes().GetListStyleName() != listStyle)
                        break;
                    else
                        range.SetEnd(p->GetRange().GetEnd());
                }

                endNode = endNode->GetNext();
            }
        }
    }
    return range;
}

/// Gets the selection or if none, the range for the paragraph at the caret position
wxRichTextRange wxAutomaticStylesHelper::GetSelectionOrParagraphRange()
{
    wxRichTextRange range;
    if (GetRichTextCtrl()->HasSelection())
        range = GetRichTextCtrl()->GetSelectionRange();
    else
    {
        wxRichTextParagraphLayoutBox* focusObject = GetFocusObject();
        wxRichTextParagraph* para = focusObject->GetParagraphAtPosition(GetRichTextCtrl()->GetCaretPosition()+1);
        if (!para)
            return range;
        range = para->GetRange().FromInternal();
    }
    return range;
}

/// Replacement for wxRichTextCtrl's SetAndShowDefaultStyle, that uses named character styles

/// TODO: add a flag to indicate removal, and special-case text effects so we remove the relevant
/// special effect flag regardless of what's in the paragraph style.

bool wxAutomaticStylesHelper::SetAndShowDefaultStyle(const wxRichTextAttr& attr1 /*, bool remove */)
{
    if (!GetRichTextCtrl()->HasSelection())
    {
        wxRichTextAttr attr(attr1);
        wxRichTextAttr currentDefaultStyle(GetRichTextCtrl()->GetDefaultStyleEx());
        wxRichTextAttr attrAtCursor;
        attrAtCursor.SetFlags(wxTEXT_ATTR_CHARACTER);

        long pos = GetRichTextCtrl()->GetAdjustedCaretPosition(GetRichTextCtrl()->GetCaretPosition());
        if (GetRichTextCtrl()->GetUncombinedStyle(pos, attrAtCursor))
        {
            // First check if the new style is already contained in the overall style, in which case do nothing
            // NOTE: we must have the attributes as well as the character style name
            wxRichTextAttr overallStyle;
            GetRichTextCtrl()->GetStyle(pos, overallStyle);
            wxRichTextApplyStyle(overallStyle, GetRichTextCtrl()->GetDefaultStyleEx());

            if (wxTextAttrEqPartialNoBoxAttr(overallStyle, attr, (attr.GetFlags() & wxTEXT_ATTR_CHARACTER) & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME))
                return true;

            // NEW 2013-09-08: check against paragraph style, and if the style is already contained in that,
            // eliminate from attr because it would be redundant. So if we removed bold style and it became 'normal',
            // because normal is, well, normal, we remove it from the default style and the style we're trying
            // to set.
            wxRichTextAttr paraStyle;
            paraStyle.SetFlags(wxTEXT_ATTR_PARAGRAPH);
            int flagsToRemove = 0;
            int textEffectsFlagsToRemove = 0;
            if (GetRichTextCtrl()->GetStyle(pos, paraStyle))
            {
                if (wxTextAttrEqPartialNoBoxAttr(paraStyle, attr, (attr.GetFlags() & wxTEXT_ATTR_CHARACTER) & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME))
                {
                    currentDefaultStyle.SetFlags(currentDefaultStyle.GetFlags() & ~attr.GetFlags());
                    flagsToRemove = attr.GetFlags();
                }

                if (attr.HasTextEffects() && attr.GetTextEffectFlags() != 0 && attr.GetTextEffects() == 0)
                {
                    textEffectsFlagsToRemove = attr.GetTextEffectFlags();
                    if (0 == (currentDefaultStyle.GetTextEffectFlags() & ~textEffectsFlagsToRemove))
                        flagsToRemove |= wxTEXT_ATTR_EFFECTS;

                    // Want to set the (additional) effects to zero, but if we have different effects still present,
                    // we'll want to keep them.
                    attr.SetTextEffectFlags(0);
                    attr.SetTextEffects(0);
                }

                if (flagsToRemove != 0)
                {
                    currentDefaultStyle.SetFlags(currentDefaultStyle.GetFlags() & ~flagsToRemove);
                    attr.SetFlags(0);
                }
            }

            // If it's a named character style, use this as the base style for an
            // auto-style
            wxRichTextCharacterStyleDefinition* def = NULL;
            wxString baseStyle;
            wxRichTextAttr newAttr;

            // When the user clicks on the control, or uses the keyboard to navigate,
            // the control calls SetDefaultStyleToCursorStyle() which takes the uncombined
            // style (i.e., the character style at the cursor position without any paragraph
            // or base style). When this is called, any accumulated styles due to clicking on
            // styles (e.b. bold, italic) will be forgotten.
            //
            // When the user clicks on a style button, this style should be combined with the
            // existing default style so we accumulate the style. So clicking on bold then italic
            // will result in bold and italic when we start typing.
            //
            // So, we need to get the accumulated character style but remove from it any of the
            // current content style. Let's say the cursor is on a piece of text that has the
            // named character style "Red". Then the user clicks on Italic, then on Bold.
            // Our goal is to set the default style to an automatic style "Red + Italic + Bold"
            // with base style Red.
            // Or if there was no character style at the current position, the automatic style
            // would be "Current + Italic + Bold", with no base style.
            //
            // To achieve this, in this function we first isolate the current default style
            // (accumulated from the user pressing style buttons) from the underlying character
            // content style. We do this by applying the default style to an empty style with reference
            // to the content style (attributes that are the same as the content are ignored).
            // Then we create an auto style with the remaining attributes and inheriting from
            // the underlying style (if any, and if named).

            wxRichTextAttr defaultStyle;

            wxRichTextApplyStyle(defaultStyle, currentDefaultStyle, & attrAtCursor);
            wxRichTextApplyStyle(defaultStyle, attr);

            wxString url;
            if (attrAtCursor.HasURL() && !wxRichTextSpecialObject::IsSpecialObject(url))
                url = attrAtCursor.GetURL();

            // If we know we're actually removing flags, then do it explicitly
            if (flagsToRemove)
                attrAtCursor.SetFlags(attrAtCursor.GetFlags() & ~flagsToRemove);

            if (attrAtCursor.HasTextEffects() && textEffectsFlagsToRemove)
            {
                attrAtCursor.SetTextEffects(attrAtCursor.GetTextEffects() & ~textEffectsFlagsToRemove);
                attrAtCursor.SetTextEffectFlags(attrAtCursor.GetTextEffectFlags() & ~textEffectsFlagsToRemove);
                if (attrAtCursor.GetTextEffectFlags() == 0)
                {
                    attrAtCursor.SetFlags(attrAtCursor.GetFlags() & ~wxTEXT_ATTR_EFFECTS);
                }
            }

            // Now we have the accumulated default style, combined with our new style.

            if (attrAtCursor.HasCharacterStyleName() && !attrAtCursor.GetCharacterStyleName().IsEmpty())
            {
                def = GetRichTextCtrl()->GetStyleSheet()->FindCharacterStyle(attrAtCursor.GetCharacterStyleName());
                if (def)
                {
                    if (IsAutomaticStyle(attrAtCursor.GetCharacterStyleName()))
                    {
                        // Combine with what's there
                        wxRichTextApplyStyle(newAttr, attrAtCursor);
                        wxRichTextApplyStyle(newAttr, defaultStyle);

                        baseStyle = def->GetBaseStyle();
                    }
                    else
                    {
                        // Our new automatic style will be simply what we're specifying, and inheriting
                        // from what was there.
                        wxRichTextApplyStyle(newAttr, defaultStyle);
                        baseStyle = attrAtCursor.GetCharacterStyleName();
                    }
                }
                else
                {
                    //  Fallback if we can't find the definition - merge with what's there
                    wxRichTextApplyStyle(newAttr, attrAtCursor);
                    wxRichTextApplyStyle(newAttr, defaultStyle);
                }
            }
            else
            {
                // No existing named character style - merge with what's there already
                newAttr = attrAtCursor;
                wxRichTextApplyStyle(newAttr, defaultStyle);
            }

            newAttr.SetURL(wxEmptyString);
            newAttr.SetFlags(newAttr.GetFlags() & ~wxTEXT_ATTR_URL);

            if ((newAttr.GetFlags() & (~wxTEXT_ATTR_CHARACTER_STYLE_NAME)) == 0)
            {
                newAttr.SetCharacterStyleName(wxEmptyString);
                newAttr.SetFlags(0);

                if (!url.IsEmpty())
                    newAttr.SetURL(url);

                GetRichTextCtrl()->SetDefaultStyle(newAttr);
                GetRichTextCtrl()->SetCaretPositionForDefaultStyle(GetRichTextCtrl()->GetCaretPosition());
            }
            else
            {
                // Check for the 'new' attributes all being included in the base style, e.g. "Small Caps + Bold" becoming
                // "Small Caps".
                // TODO: remove attributes that occur in the base definition first. Then, if the remaining attributes are zero,
                // just use the base definition.

                if (!baseStyle.IsEmpty())
                {
                    wxRichTextCharacterStyleDefinition* baseDef = GetRichTextCtrl()->GetStyleSheet()->FindCharacterStyle(baseStyle);
                    if (baseDef)
                    {
                        wxRichTextAttr baseAttr = baseDef->GetStyleMergedWithBase(GetRichTextCtrl()->GetStyleSheet());

                        // Use Apply to remove redundant attributes from newAttr, i.e. those that already occur in the base def.
                        wxRichTextAttr targetAttr;
                        targetAttr.Apply(newAttr, & baseAttr);
                        newAttr = targetAttr;

                        if (wxTextAttrEqPartialNoBoxAttr(baseAttr, newAttr, (newAttr.GetFlags() & wxTEXT_ATTR_CHARACTER) & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME))
                        {
                            newAttr = baseAttr;
                            newAttr.SetCharacterStyleName(baseStyle);
                            if (!url.IsEmpty())
                                newAttr.SetURL(url);
                            GetRichTextCtrl()->SetDefaultStyle(newAttr);
                            GetRichTextCtrl()->SetCaretPositionForDefaultStyle(GetRichTextCtrl()->GetCaretPosition());
                            return true;
                        }
                    }
                }

                bool createdNew = false;
                wxRichTextCharacterStyleDefinition* newAutoStyle = FindOrCreateAutoCharacterStyle(newAttr, baseStyle, createdNew);
                wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());

    #ifdef __WXDEBUG__
                wxString s(newAutoStyle->GetName());
                wxLogDebug(wxT("Using auto style %s"), s.c_str());
    #endif

                // Get the full set of attributes
                wxRichTextAttr fullStyle = newAutoStyle->GetStyleMergedWithBase(GetRichTextCtrl()->GetStyleSheet());
                if (!url.IsEmpty())
                    fullStyle.SetURL(url);

                GetRichTextCtrl()->SetDefaultStyle(fullStyle);
                GetRichTextCtrl()->SetCaretPositionForDefaultStyle(GetRichTextCtrl()->GetCaretPosition());

                // Send event to notify of style sheet change
                if (createdNew)
                {
                    wxRichTextEvent event(wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED, GetRichTextCtrl()->GetId());
                    event.SetEventObject(GetRichTextCtrl());
                    event.SetOldStyleSheet(GetRichTextCtrl()->GetStyleSheet());
                    event.SetNewStyleSheet(GetRichTextCtrl()->GetStyleSheet());
                
                    GetRichTextCtrl()->GetBuffer().SendEvent(event);
                }
            }
        }
    }
    return false;
}

/// If there are any styles without names (permanent or automatic), creates automatic styles for them.
bool wxAutomaticStylesHelper::EnsureStylesAreNamed(int flags)
{
    if (!GetBuffer())
        return false;

    wxRichTextBuffer& buffer = *GetBuffer();
    wxRichTextCtrl* richTextCtrl = buffer.GetRichTextCtrl();
    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return false;

    bool changedStyleSheet = false;
    bool changedBuffer = false;

    EnsureStylesAreNamed(styleSheet, buffer, changedBuffer, changedStyleSheet);

    if (!changedBuffer)
    {
        return true;
    }

    if (changedStyleSheet)
    {
        wxWindowID id = wxID_ANY;
        if (richTextCtrl)
            id = richTextCtrl->GetId();
        wxRichTextEvent event(wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED, id);
        event.SetEventObject(richTextCtrl);
        event.SetOldStyleSheet(styleSheet);
        event.SetNewStyleSheet(styleSheet);
        
        buffer.SendEvent(event);
    }

    return true;
}

/// If there are any styles without names (permanent or automatic), creates automatic styles for them.
bool wxAutomaticStylesHelper::EnsureStylesAreNamed(wxRichTextStyleSheet* styleSheet, wxRichTextParagraphLayoutBox& container,
                                                   bool& changedBuffer, bool& changedStyleSheet)
{
    if (!GetBuffer())
        return false;

    if (!styleSheet)
        return false;

    wxRichTextObjectList::compatibility_iterator node = container.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);

#ifdef wxHAVE_RICHTEXT2
        wxRichTextParagraphLayoutBox* c = wxDynamicCast(node->GetData(), wxRichTextParagraphLayoutBox);
        if (c && c->IsTopLevel())
        {
            EnsureStylesAreNamed(styleSheet, *c, changedBuffer, changedStyleSheet);
        }
#endif

        if (para && para->GetChildCount() > 0)
        {
            // We'll be using a copy of the paragraph to make style changes,
            // not updating the buffer directly.
            wxRichTextParagraph* newPara wxDUMMY_INITIALIZE(NULL);
            
            newPara = para;
            
            // If not a named style, we want to make an automatic style containing the
            // specified attributes.
            
            if (newPara->GetAttributes().GetFlags() != 0)
            {
                if (!newPara->GetAttributes().HasParagraphStyleName())
                {
                    bool createdNew = false;
                    wxRichTextParagraphStyleDefinition* newAutoStyle = FindOrCreateAutoParagraphStyle(newPara->GetAttributes(), wxEmptyString, createdNew);
                    newPara->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);
                    
                    if (createdNew)
                        changedStyleSheet = true;

                    changedBuffer = true;
                    
                    wxASSERT(newPara->GetAttributes().HasParagraphStyleName());
                    wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());
                }
            }
            
            wxRichTextObjectList::compatibility_iterator node2 = newPara->GetChildren().GetFirst();
            while (node2)
            {
                wxRichTextObject* child = node2->GetData();
                
                if ((child->GetAttributes().GetFlags()&~wxTEXT_ATTR_URL) != 0 && !child->GetAttributes().HasCharacterStyleName())
                {
                    wxString url;
                    if (child->GetAttributes().HasURL())
                    {
                        url = child->GetAttributes().GetURL();
                        child->GetAttributes().SetFlags(child->GetAttributes().GetFlags()&~wxTEXT_ATTR_URL);
                    }

                    bool createdNew = false;
                    wxRichTextCharacterStyleDefinition* newAutoStyle = FindOrCreateAutoCharacterStyle(child->GetAttributes(), wxEmptyString, createdNew);
                    child->GetAttributes() = newAutoStyle->GetStyleMergedWithBase(styleSheet);

                    if (!url.IsEmpty())
                        child->GetAttributes().SetURL(url);

                    changedBuffer = true;
                    
                    if (createdNew)
                        changedStyleSheet = true;
                    
                    wxASSERT(child->GetAttributes().HasCharacterStyleName());                    
                    wxASSERT(!newAutoStyle->GetStyle().HasListStyleName());
                }
#ifdef wxHAVE_RICHTEXT2
                if (child->IsTopLevel())
                {
                    wxRichTextParagraphLayoutBox* container2 = wxDynamicCast(child, wxRichTextParagraphLayoutBox);
                    if (container2)
                    {
                        EnsureStylesAreNamed(styleSheet, *container2, changedBuffer, changedStyleSheet);
                    }
                }
#endif

                node2 = node2->GetNext();
            }
        }
        
        node = node->GetNext();
    }

    return true;
}

/// Is this style an automatic style?
bool wxAutomaticStylesHelper::IsAutomaticStyle(const wxString& styleName)
{
    return styleName.Find(wxT("+")) != wxNOT_FOUND;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
wxRichTextParagraphStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoParagraphStyle(const wxRichTextAttr& style, const wxString& baseStyleName,
                                                                                            bool& createdNewStyle, const wxString& overrideName, bool shortName,
                                                                                            double fontScale)
{
    wxRichTextAdvancedAttr advancedStyle;
    return FindOrCreateAutoParagraphStyle(style, advancedStyle, baseStyleName, createdNewStyle, overrideName, shortName, fontScale);
}
#endif

/// Find or create an automatic paragraph style for the given attributes and given base style
wxRichTextParagraphStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoParagraphStyle(const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedStyle,
#endif
    const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName, bool shortName, double fontScale)
{
    wxASSERT(m_buffer != NULL);
    if (!GetBuffer())
        return NULL;

    wxRichTextBuffer& buffer = * m_buffer;

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    return FindOrCreateAutoParagraphStyle(styleSheet, style, advancedStyle, baseStyleName, createdNewStyle, overrideName, shortName, fontScale);
#else
    return FindOrCreateAutoParagraphStyle(styleSheet, style, baseStyleName, createdNewStyle, overrideName, shortName, fontScale);
#endif
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
/// Find or create an automatic paragraph style for the given attributes and given base style
wxRichTextParagraphStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoParagraphStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& baseStyleName,
                                                                                            bool& createdNewStyle, const wxString& overrideName, bool shortName, double fontScale)
{
    wxRichTextAdvancedAttr advancedStyle;
    return FindOrCreateAutoParagraphStyle(styleSheet, style, advancedStyle, baseStyleName, createdNewStyle, overrideName, shortName, fontScale);
}
#endif

/// Find or create an automatic paragraph style for the given attributes and given base style
wxRichTextParagraphStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoParagraphStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedStyle,
#endif
    const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName, bool shortName, double fontScale)
{
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    //int thisFlags = style.GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_BULLET_NUMBER);
    wxRichTextAttr thisStyle = style;

#if wxHAVE_CONTINUATION
    if (thisStyle.HasBulletStyle())
        thisStyle.SetBulletStyle(thisStyle.GetBulletStyle() & ~wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);
#endif

    // Hm. Is this what we want to do?
    // Added 2012-07-05 since I think we don't want to store the number with the automatic style
    //thisStyle.SetFlags(thisStyle.GetFlags() & ~wxTEXT_ATTR_BULLET_NUMBER);
    thisStyle.SetFlags(thisStyle.GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_BULLET_NUMBER));

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxASSERT(!thisStyle.IsDefault() || !advancedStyle.IsDefault());
#else
    wxASSERT(thisStyle.GetFlags() != 0);
#endif

    size_t i;
    for (i = 0; i < styleSheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = styleSheet->GetParagraphStyle(i);

        // 2013-03-06 Only use non-auto-named-style if generating short names
        if (IsAutomaticStyle(def->GetName()) || (shortName && def->GetName().Find(overrideName) == 0))
        {
            // Don't reuse a style marked as unique
            bool uniqueName = false;
#ifdef wxHAVE_RICHTEXT2
            uniqueName = def->GetProperties().HasProperty(wxT("UniqueName")) && def->GetProperties().GetPropertyBool(wxT("UniqueName"));
#endif

            if (!uniqueName)
            {
                wxRichTextAttr defAttr(def->GetStyle());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                wxRichTextAdvancedAttr advancedDefAttr;
                advancedDefAttr.CopyFrom(def->GetProperties());
#endif
                defAttr.SetFlags(defAttr.GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_BULLET_NUMBER));
#if 1
                if (def->GetBaseStyle() == baseStyleName && thisStyle == defAttr
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    && advancedStyle == advancedDefAttr
#endif
                    )
#else
                // Since we want to ignore some styles (that aren't pertinent), we use wxTextAttrEqPartial
                int flags = def->GetStyle().GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_BULLET_NUMBER);
                if (def->GetBaseStyle() == baseStyleName && flags == thisFlags &&
                    wxTextAttrEqPartialNoBoxAttr(thisStyle, def->GetStyle(), flags)
#ifdef wxHAVE_RICHTEXT2
                    && thisStyle.GetTextBoxAttr() == def->GetStyle().GetTextBoxAttr()
#endif
                    )
#endif
                {
                    // We may be associating a font scale to implement nested lists, indicating
                    // the scaled context in order to generate appropriate CSS. In which case,
                    // test the font scale property as well.
                    if (fontScale < 0.0 && RichTextUtilities::HasDefinitionProperty(def, wxT("font-scale")))
                    {
                        // Skip - negative fontScale means we don't want to reuse a definition with a font scale
                    }
                    else if (fontScale > 0.0)
                    {
                        double fontScale2 = RichTextUtilities::GetDefinitionPropertyDouble(def, wxT("font-scale"));
                        if (fontScale2 == fontScale)
                        {
                            createdNewStyle = false;
                            return def;
                        }
                    }
                    else
                    {
                        createdNewStyle = false;
                        return def;
                    }
                }
            }
        }
    }

    wxString newStyleName;
    
    if (shortName)
    {
        // Keep this separate from old code since behaviour is a bit different:
        // don't want brackets in shortest possible name.
        wxString name(overrideName);
        if (name.IsEmpty())
            name = wxT("P");
        wxString newStyleName2 = name;
        int j = 1;
        while (ParagraphStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = name + wxT(" ") + strJ;
            j ++;
        }
        newStyleName = newStyleName2;
    }
    else
    {
        newStyleName = CreateAutoStyleName(thisStyle,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                           advancedStyle,
#endif
                                           baseStyleName, overrideName);

        wxString newStyleName2 = newStyleName;

        int j = 1;
        while (ParagraphStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = newStyleName + wxT(" (") + strJ + wxT(")");
            j ++;
        }
        newStyleName = newStyleName2;
    }

    wxRichTextParagraphStyleDefinition* def = new wxRichTextParagraphStyleDefinition(newStyleName);
    def->SetStyle(thisStyle);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (!advancedStyle.IsDefault())
        RichTextUtilities::SetAdvancedAttributes(def, advancedStyle);
#endif
    def->GetStyle().SetParagraphStyleName(newStyleName);
    def->SetBaseStyle(baseStyleName);

    if (fontScale > 0.0)
        RichTextUtilities::SetDefinitionProperty(def, wxT("font-scale"), fontScale);

    styleSheet->AddParagraphStyle(def);

    createdNewStyle = true;

    return def;
}

// Override this to determine whether this style will clash with another in the style sheet.
// For example, an HTML writer may check whether the converted style name will clash.
bool wxAutomaticStylesHelper::ParagraphStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name)
{
    return (sheet->FindParagraphStyle(name) != NULL);
}

bool wxAutomaticStylesHelper::CharacterStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name)
{
    return (sheet->FindCharacterStyle(name) != NULL);
}

bool wxAutomaticStylesHelper::BoxStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name)
{
#ifdef wxHAVE_RICHTEXT2
    return (sheet->FindBoxStyle(name) != NULL);
#else
    return false;
#endif
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
wxRichTextParagraphStyleDefinition* wxAutomaticStylesHelper::CreateUniqueAutoParagraphStyle(
        wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& baseStyleName,
        const wxString& overrideName, const wxString& appendName, bool shortName)
{
    wxRichTextAdvancedAttr advancedStyle;

    return CreateUniqueAutoParagraphStyle(styleSheet, style, advancedStyle, baseStyleName,
        overrideName, appendName, shortName);
}
#endif

/// Create an automatic paragraph style for the given attributes and given base style;
/// create a unique automatic style that won't be reused by FindOrCreateAutoParagraphStyle.
/// If appendName is not empty, it will be appended separated by " + "
wxRichTextParagraphStyleDefinition* wxAutomaticStylesHelper::CreateUniqueAutoParagraphStyle(
        wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        const wxRichTextAdvancedAttr& advancedStyle,
#endif
        const wxString& baseStyleName, const wxString& overrideName, const wxString& appendName, bool shortName)
{
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    wxRichTextAttr thisStyle = style;

#if wxHAVE_CONTINUATION
    if (thisStyle.HasBulletStyle())
        thisStyle.SetBulletStyle(thisStyle.GetBulletStyle() & ~wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);
#endif

    thisStyle.SetFlags(thisStyle.GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_BULLET_NUMBER));

    wxString newStyleName;
    
    if (shortName)
    {
        // Keep this separate from old code since behaviour is a bit different:
        // don't want brackets in shortest possible name.
        wxString name(overrideName);
        if (name.IsEmpty())
            name = wxT("P");
        wxString newStyleName2 = name;
        int j = 1;
        while (ParagraphStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = name + wxT(" ") + strJ;
            j ++;
        }
        newStyleName = newStyleName2;
    }
    else
    {
        newStyleName = CreateAutoStyleName(thisStyle,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            advancedStyle,
#endif
            baseStyleName, overrideName);
        if (!appendName.IsEmpty())
            newStyleName << wxT(" + ") << appendName;
        wxString newStyleName2 = newStyleName;

        int j = 1;
        while (ParagraphStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = newStyleName + wxT(" (") + strJ + wxT(")");
            j ++;
        }
        newStyleName = newStyleName2;
    }

    wxRichTextParagraphStyleDefinition* def = new wxRichTextParagraphStyleDefinition(newStyleName);
    def->SetStyle(thisStyle);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (!advancedStyle.IsDefault())
        RichTextUtilities::SetAdvancedAttributes(def, advancedStyle);
#endif
    def->GetStyle().SetParagraphStyleName(newStyleName);
    def->SetBaseStyle(baseStyleName);

#ifdef wxHAVE_RICHTEXT2
    def->GetProperties().SetProperty(wxT("UniqueName"), true);
#endif

    styleSheet->AddParagraphStyle(def);

    return def;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
/// Find or create an automatic character style for the given attributes and given base style
wxRichTextCharacterStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoCharacterStyle(const wxRichTextAttr& style, const wxString& baseStyleName,
                                                                                            bool& createdNewStyle, const wxString& overrideName, bool shortName)
{
    wxASSERT(m_buffer != NULL);
    if (!GetBuffer())
        return NULL;

    wxRichTextBuffer& buffer = * m_buffer;

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    wxRichTextAdvancedAttr advancedStyle;
    return FindOrCreateAutoCharacterStyle(styleSheet, style, advancedStyle, baseStyleName, createdNewStyle, overrideName, shortName);
}
#endif

/// Find or create an automatic character style for the given attributes and given base style
wxRichTextCharacterStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoCharacterStyle(
    const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedStyle,
#endif
    const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName, bool shortName)
{
    wxASSERT(m_buffer != NULL);
    if (!GetBuffer())
        return NULL;

    wxRichTextBuffer& buffer = * m_buffer;

    wxRichTextStyleSheet* styleSheet = buffer.GetStyleSheet();

    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    return FindOrCreateAutoCharacterStyle(styleSheet, style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        advancedStyle,
#endif
        baseStyleName, createdNewStyle, overrideName, shortName);
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
/// Find or create an automatic character style for the given attributes and given base style
wxRichTextCharacterStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoCharacterStyle(
    wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style,
    const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName, bool shortName, wxRichTextProperties* properties)
{
    wxRichTextAdvancedAttr advancedStyle;
    return FindOrCreateAutoCharacterStyle(styleSheet, style, advancedStyle, baseStyleName, createdNewStyle,
        overrideName, shortName, properties
        );
}
#endif

/// Find or create an automatic character style for the given attributes and given base style
wxRichTextCharacterStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoCharacterStyle(
    wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedStyle,
#endif
    const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName, bool shortName
#ifdef wxHAVE_RICHTEXT2
                                                                                            , wxRichTextProperties* properties
#endif
                                                                                            )
{
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    int thisFlags = style.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME;
    wxTextAttrEx thisStyle = style;
    thisStyle.SetFlags(thisFlags);

    size_t i;
    for (i = 0; i < styleSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = styleSheet->GetCharacterStyle(i);

        // 2013-03-06 Only use non-auto-named-style if generating short names
        if (IsAutomaticStyle(def->GetName()) || (shortName && def->GetName().Find(overrideName) == 0))
        {
            wxRichTextAttr defAttr(def->GetStyle());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxRichTextAdvancedAttr advancedDefAttr;
            advancedDefAttr.CopyFrom(def->GetProperties());
#endif
            defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

            if (def->GetBaseStyle() == baseStyleName && defAttr == thisStyle
#ifdef wxHAVE_RICHTEXT2
                && (!properties || ((*properties) == def->GetProperties()))
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                && advancedStyle == advancedDefAttr
#endif

                )
            {
                createdNewStyle = false;
                return def;
            }
        }
    }

    wxString newStyleName;
    if (shortName)
    {
        // Keep this separate from old code since behaviour is a bit different:
        // don't want brackets in shortest possible name.
        wxString name(overrideName);
        if (name.IsEmpty())
            name = wxT("C");
        wxString newStyleName2 = name;
        int j = 1;
        while (CharacterStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = name + wxT(" ") + strJ;
            j ++;
        }
        newStyleName = newStyleName2;
    }
    else
    {
        newStyleName = CreateAutoStyleName(style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            advancedStyle,
#endif
            baseStyleName, overrideName);

        wxString newStyleName2 = newStyleName;

        int j = 1;
        while (CharacterStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = newStyleName + wxT(" (") + strJ + wxT(")");
            j ++;
        }
        newStyleName = newStyleName2;
    }

    wxRichTextCharacterStyleDefinition* def = new wxRichTextCharacterStyleDefinition(newStyleName);
    def->SetStyle(style);
#ifdef wxHAVE_RICHTEXT2
    if (properties)
        def->SetProperties(* properties);
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (!advancedStyle.IsDefault())
        RichTextUtilities::SetAdvancedAttributes(def, advancedStyle);
#endif
    def->GetStyle().SetCharacterStyleName(newStyleName);
    def->SetBaseStyle(baseStyleName);
    styleSheet->AddCharacterStyle(def);

    createdNewStyle = true;

    return def;
}

// Similar to FindOrCreateAutoCharacterStyle, but creates a non-automatic style so we can be sure
// that we won't rename it.
wxRichTextCharacterStyleDefinition* wxAutomaticStylesHelper::FindOrCreateCharacterStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        const wxRichTextAdvancedAttr& advancedStyle,
#endif
        const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName, bool shortName
#ifdef wxHAVE_RICHTEXT2
                                                                                            , wxRichTextProperties* properties, bool partialMatch
#endif
        )
{
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    int thisFlags = style.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME;
    wxRichTextAttr thisStyle = style;
    thisStyle.SetFlags(thisFlags);

    size_t i;
    for (i = 0; i < styleSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = styleSheet->GetCharacterStyle(i);

        if (!IsAutomaticStyle(def->GetName()))
        {
            wxRichTextAttr defAttr(def->GetStyle());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxRichTextAdvancedAttr advancedDefAttr;
            advancedDefAttr.CopyFrom(def->GetProperties());
#endif
            defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

#ifdef wxHAVE_RICHTEXT2
            bool propertyMatch = true;
            if (properties && !partialMatch)
                propertyMatch = ((*properties) == def->GetProperties());
            else if (properties && partialMatch)
                propertyMatch = RichTextUtilities::PartialPropertyMatch(*properties, def->GetProperties());
#endif

            if (def->GetBaseStyle() == baseStyleName && defAttr == thisStyle
#ifdef wxHAVE_RICHTEXT2
                && propertyMatch
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                && advancedStyle == advancedDefAttr
#endif

                )
            {
                createdNewStyle = false;
                return def;
            }
        }
    }

    wxString newStyleName;
    if (shortName)
    {
        // Keep this separate from old code since behaviour is a bit different:
        // don't want brackets in shortest possible name.
        wxString name(overrideName);
        if (name.IsEmpty())
            name = wxT("C");
        wxString newStyleName2 = name;
        int j = 1;
        while (CharacterStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = name + wxT(" ") + strJ;
            j ++;
        }
        newStyleName = newStyleName2;
    }
    else
    {
        wxASSERT(!overrideName.IsEmpty());

        newStyleName = overrideName;
        if (newStyleName.IsEmpty())
            newStyleName = wxT("Char");

        wxString newStyleName2 = newStyleName;

        int j = 1;
        while (CharacterStyleNameClashes(styleSheet, newStyleName2))
        {
            wxString strJ(wxString::Format(wxT("%d"), j));
            newStyleName2 = newStyleName + wxT(" ") + strJ;
            j ++;
        }
        newStyleName = newStyleName2;
    }

    wxRichTextCharacterStyleDefinition* def = new wxRichTextCharacterStyleDefinition(newStyleName);
    def->SetStyle(style);
#ifdef wxHAVE_RICHTEXT2
    if (properties)
        def->SetProperties(* properties);
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (!advancedStyle.IsDefault())
        RichTextUtilities::SetAdvancedAttributes(def, advancedStyle);
#endif
    def->GetStyle().SetCharacterStyleName(newStyleName);
    def->SetBaseStyle(baseStyleName);
    styleSheet->AddCharacterStyle(def);

    createdNewStyle = true;

    return def;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
// Create a suitable name for an automatic style
wxString wxAutomaticStylesHelper::CreateAutoStyleName(const wxRichTextAttr& style, const wxString& baseStyleName, const wxString& overrideName)
{
    wxRichTextAdvancedAttr advancedStyle;
    return DoCreateAutoStyleName(style, advancedStyle, baseStyleName, overrideName, GetContainerWindow() ? GetContainerWindow()->GetFontSizeIncrement() : 0);
}
#endif

// Create a suitable name for an automatic style
wxString wxAutomaticStylesHelper::CreateAutoStyleName(const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedStyle,
#endif
    const wxString& baseStyleName, const wxString& overrideName)
{
    return DoCreateAutoStyleName(style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        advancedStyle,
#endif
        baseStyleName, overrideName, GetContainerWindow() ? GetContainerWindow()->GetFontSizeIncrement() : 0);
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
wxString wxAutomaticStylesHelper::DoCreateAutoStyleName(const wxRichTextAttr& style, const wxString& baseStyleName,
                                                      const wxString& overrideName, int fontSizeInc)
{
    wxRichTextAdvancedAttr advancedStyle;
    return DoCreateAutoStyleName(style, advancedStyle, baseStyleName, overrideName, fontSizeInc);
}
#endif

// Create a suitable name for an automatic style
wxString wxAutomaticStylesHelper::DoCreateAutoStyleName(const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedStyle,
#endif
    const wxString& baseStyleName, const wxString& overrideName, int fontSizeInc)
{
    wxString name(baseStyleName);
    if (!overrideName.IsEmpty())
        name = overrideName;

    if (name.IsEmpty())
        name += wxT("Current");

    int flags = style.GetFlags();

    if (flags & wxTEXT_ATTR_TEXT_COLOUR)
    {
        name += wxT(" + ");
        wxString colName = wxTheColourDatabase->FindName(style.GetTextColour()).MakeLower();
        if (colName.IsEmpty())
            colName += _("coloured");
        colName = colName.Mid(0, 1).Upper() + colName.Mid(1);

        colName += wxT(" Text");
        name += colName;
    }

    if (flags & wxTEXT_ATTR_BACKGROUND_COLOUR)
    {
        name += wxT(" + ");
        wxString colName = wxTheColourDatabase->FindName(style.GetBackgroundColour()).MakeLower();
        if (colName.IsEmpty())
            colName += _("coloured");
        colName = colName.Mid(0, 1).Upper() + colName.Mid(1);

        colName += wxT(" Background");
        name += colName;
    }

    if (flags & wxTEXT_ATTR_FONT_FACE)
    {
        name += wxT(" + ");
        if (!style.GetFontFaceName().IsEmpty())
            name += style.GetFontFaceName();
        else
            name += _("Face");
    }
#ifdef wxHAVE_RICHTEXT2
    if (flags & wxTEXT_ATTR_FONT_POINT_SIZE)
    {
        int inc = fontSizeInc;
        name += wxT(" + ");
        name << style.GetFontSize() - inc;
        name += wxT("pt");
    }
    else if (flags & wxTEXT_ATTR_FONT_PIXEL_SIZE)
    {
        // We will assume that we're using the native scaling feature if
        // using wxRTC2, so we don't have to compensate for a font increment
        name += wxT(" + ");
        name << style.GetFontSize();
        name += wxT("px");
    }
#else
    if (flags & wxTEXT_ATTR_FONT_SIZE)
    {
        int inc = fontSizeInc;
        name += wxT(" + ");
        name << style.GetFontSize() - inc;
        name += wxT("pt");
    }
#endif

    if (flags & wxTEXT_ATTR_FONT_WEIGHT)
    {
        name += wxT(" + ");
        if (style.GetFontWeight() == wxFONTWEIGHT_BOLD)
            name += wxT("Bold");
        else if (style.GetFontWeight() == wxFONTWEIGHT_LIGHT)
            name += wxT("Light");
        else
            name += wxT("No Bold");
    }

    if (flags & wxTEXT_ATTR_FONT_ITALIC)
    {
        name += wxT(" + ");
        if (style.GetFontStyle() == wxFONTSTYLE_ITALIC)
            name += wxT("Italic");
        else if (style.GetFontStyle() == wxFONTSTYLE_SLANT)
            name += wxT("Slant");
        else
            name += wxT("No Italic");
    }

    if (flags & wxTEXT_ATTR_FONT_UNDERLINE)
    {
        name += wxT(" + ");
        if (style.GetFontUnderlined())
            name += wxT("Underline");
        else
            name += wxT("No Underline");
    }

    if (flags & wxTEXT_ATTR_EFFECTS)
    {
#if 1
        wxString oldName = name;
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_CAPITALS)
        {
            name += wxT(" + ");
            name += wxT("Capitals");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)
        {
            name += wxT(" + ");
            name += wxT("Small Capitals");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_STRIKETHROUGH)
        {
            name += wxT(" + ");
            name += wxT("Strikethrough");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH)
        {
            name += wxT(" + ");
            name += wxT("Double Strikethrough");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SHADOW)
        {
            name += wxT(" + ");
            name += wxT("Shadow");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_EMBOSS)
        {
            name += wxT(" + ");
            name += wxT("Emboss");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_OUTLINE)
        {
            name += wxT(" + ");
            name += wxT("Outline");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_ENGRAVE)
        {
            name += wxT(" + ");
            name += wxT("Engrave");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT)
        {
            name += wxT(" + ");
            name += wxT("Superscript");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT)
        {
            name += wxT(" + ");
            name += wxT("Subscript");
        }
#ifdef wxHAVE_RICHTEXT2
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_RTL)
        {
            name += wxT(" + ");
            name += wxT("RTL");
        }
        if (style.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION)
        {
            name += wxT(" + ");
            name += wxT("No Hyphenation");
        }
#endif
        // If none of the above, then add a generic name
        if (name == oldName)
        {
            name += wxT(" + ");
            name += wxT("Effects");
        }
#else
        name += wxT(" + ");
        name += wxT("Effects");
#endif
    }

    if (flags & wxTEXT_ATTR_ALIGNMENT)
    {
        name += wxT(" + ");
        if (style.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
            name += wxT("Centre Alignment");
        else if (style.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
            name += wxT("Right Alignment");
        else if (style.GetAlignment() == wxTEXT_ALIGNMENT_LEFT)
            name += wxT("Left Alignment");
        else if (style.GetAlignment() == wxTEXT_ALIGNMENT_JUSTIFIED)
            name += wxT("Justification");
    }

    if (flags & wxTEXT_ATTR_LEFT_INDENT)
    {
        name += wxT(" + ");
        name += wxT("Left Indent");
    }

    if (flags & wxTEXT_ATTR_RIGHT_INDENT)
    {
        name += wxT(" + ");
        name += wxT("Right Indent");
    }

    if (flags & wxTEXT_ATTR_PARA_SPACING_AFTER)
    {
        name += wxT(" + ");
        name += wxT("Spacing After");
    }

    if (flags & wxTEXT_ATTR_PARA_SPACING_BEFORE)
    {
        name += wxT(" + ");
        name += wxT("Spacing Before");
        //name << style.GetParagraphSpacingBefore();
    }

    if (flags & wxTEXT_ATTR_LINE_SPACING)
    {
        name += wxT(" + ");
        name += wxT("Line Spacing");
        //name << style.GetParagraphSpacingAfter();
    }

    if (flags & wxTEXT_ATTR_BULLET_STYLE)
    {
        name += wxT(" + ");
        name += wxT("Bullet Style");
    }

    if (flags & wxTEXT_ATTR_BULLET_NUMBER)
    {
        name += wxT(" + ");
        name += wxT("Bullet Number");
    }

    if (flags & wxTEXT_ATTR_BULLET_TEXT)
    {
        name += wxT(" + ");
        name += wxT("Bullet Text");
    }

    if (flags & wxTEXT_ATTR_BULLET_NAME)
    {
        name += wxT(" + ");
        name += wxT("Bullet Name");
    }

    if (flags & wxTEXT_ATTR_TABS)
    {
        name += wxT(" + ");
        name += wxT("Tabs");
    }

    if (flags & wxTEXT_ATTR_PAGE_BREAK)
    {
        name += wxT(" + ");
        name += wxT("Page Break");
    }

    if (flags & wxTEXT_ATTR_OUTLINE_LEVEL)
    {
        name += wxT(" + ");
        name += wxT("Outline Level");
    }

    if (flags & wxTEXT_ATTR_LIST_STYLE_NAME)
    {
        name += wxT(" + List Style");
    }

    if (flags & wxTEXT_ATTR_URL)
    {
        // Do we ever want to have a URL as part of an automatic style?
        wxASSERT(false); 
        name += wxT(" + URL");
    }

#ifdef wxHAVE_RICHTEXT2
    if (!style.GetTextBoxAttr().GetLeftBorder().IsDefault() &&
        !style.GetTextBoxAttr().GetRightBorder().IsDefault() &&
        !style.GetTextBoxAttr().GetTopBorder().IsDefault() &&
        !style.GetTextBoxAttr().GetBottomBorder().IsDefault())
    {
        name << wxT(" + All Borders");
    }
    else
    {
        if (!style.GetTextBoxAttr().GetLeftBorder().IsDefault())
            name << wxT(" + Left Border");
        if (!style.GetTextBoxAttr().GetRightBorder().IsDefault())
            name << wxT(" + Right Border");
        if (!style.GetTextBoxAttr().GetTopBorder().IsDefault())
            name << wxT(" + Top Border");
        if (!style.GetTextBoxAttr().GetBottomBorder().IsDefault())
            name << wxT(" + Bottom Border");
    }

    if (!style.GetTextBoxAttr().GetLeftOutline().IsDefault() &&
        !style.GetTextBoxAttr().GetRightOutline().IsDefault() &&
        !style.GetTextBoxAttr().GetTopOutline().IsDefault() &&
        !style.GetTextBoxAttr().GetBottomOutline().IsDefault())
    {
        name << wxT(" + Outline");
    }
    else
    {
        if (!style.GetTextBoxAttr().GetLeftOutline().IsDefault())
            name << wxT(" + Left Outline");
        if (!style.GetTextBoxAttr().GetRightOutline().IsDefault())
            name << wxT(" + Right Outline");
        if (!style.GetTextBoxAttr().GetTopOutline().IsDefault())
            name << wxT(" + Top Outline");
        if (!style.GetTextBoxAttr().GetBottomOutline().IsDefault())
            name << wxT(" + Bottom Outline");
    }

    if (style.GetTextBoxAttr().HasCornerRadius())
        name << wxT(" + Corner Radius");

    if (style.GetTextBoxAttr().GetLeftPadding().IsValid() &&
        style.GetTextBoxAttr().GetRightPadding().IsValid() &&
        style.GetTextBoxAttr().GetTopPadding().IsValid() &&
        style.GetTextBoxAttr().GetBottomPadding().IsValid())
    {
        name << wxT(" + All Padding");
    }
    else
    {
        if (style.GetTextBoxAttr().GetLeftPadding().IsValid())
            name << wxT(" + Left Padding");
        if (style.GetTextBoxAttr().GetRightPadding().IsValid())
            name << wxT(" + Right Padding");
        if (style.GetTextBoxAttr().GetTopPadding().IsValid())
            name << wxT(" + Top Padding");
        if (style.GetTextBoxAttr().GetBottomPadding().IsValid())
            name << wxT(" + Bottom Padding");
    }

    if (style.GetTextBoxAttr().GetLeftMargin().IsValid() &&
        style.GetTextBoxAttr().GetRightMargin().IsValid() &&
        style.GetTextBoxAttr().GetTopMargin().IsValid() &&
        style.GetTextBoxAttr().GetBottomMargin().IsValid())
    {
        name << wxT(" + All Margins");
    }
    else
    {
        if (style.GetTextBoxAttr().GetLeftMargin().IsValid())
            name << wxT(" + Left Margin");
        if (style.GetTextBoxAttr().GetRightMargin().IsValid())
            name << wxT(" + Right Margin");
        if (style.GetTextBoxAttr().GetTopMargin().IsValid())
            name << wxT(" + Top Margin");
        if (style.GetTextBoxAttr().GetBottomMargin().IsValid())
            name << wxT(" + Bottom Margin");
    }

    if (style.GetTextBoxAttr().HasVerticalAlignment())
        name << wxT(" + Vertical Alignment");

    if (style.GetTextBoxAttr().HasCollapseBorders())
        name << wxT(" + Collapse Borders");

    if (style.GetTextBoxAttr().HasFloatMode())
        name << wxT(" + Float Mode");

    if (style.GetTextBoxAttr().HasClearMode())
        name << wxT(" + Clear Mode");

    if (style.GetTextBoxAttr().HasWhitespaceMode())
        name << wxT(" + Text Wrap Mode");

    if (style.GetTextBoxAttr().GetSize().IsValid())
        name << wxT(" + Size");
    else
    {
        if (style.GetTextBoxAttr().GetSize().GetWidth().IsValid())
            name << wxT(" + Width");

        if (style.GetTextBoxAttr().GetSize().GetHeight().IsValid())
            name << wxT(" + Height");
    }

    if (style.GetTextBoxAttr().GetMaxSize().IsValid())
        name << wxT(" + Max Size");
    else
    {
        if (style.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid())
            name << wxT(" + Max Width");

        if (style.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid())
            name << wxT(" + Max Height");
    }

    if (style.GetTextBoxAttr().GetMinSize().IsValid())
        name << wxT(" + Min Size");
    else
    {
        if (style.GetTextBoxAttr().GetMinSize().GetWidth().IsValid())
            name << wxT(" + Min Width");

        if (style.GetTextBoxAttr().GetMinSize().GetHeight().IsValid())
            name << wxT(" + Min Height");
    }

    if (style.GetTextBoxAttr().GetPosition().IsValid())
        name << wxT(" + Position");
    else
    {
        if (style.GetTextBoxAttr().GetPosition().GetLeft().IsValid())
            name << wxT(" + Left");
        if (style.GetTextBoxAttr().GetPosition().GetRight().IsValid())
            name << wxT(" + Right");
        if (style.GetTextBoxAttr().GetPosition().GetTop().IsValid())
            name << wxT(" + Top");
        if (style.GetTextBoxAttr().GetPosition().GetBottom().IsValid())
            name << wxT(" + Bottom");
    }

    if (style.HasFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER))
        name << wxT(" + Avoid Page Break After");

    if (style.HasFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_BEFORE))
        name << wxT(" + Avoid Page Break Before");

#if wxRICHTEXT_USE_SHADOW
    if (style.GetTextBoxAttr().GetShadow().IsValid())
    {
        if (style.GetTextBoxAttr().GetShadow().GetOffsetX().IsValid())
            name << wxT(" + Shadow Offset X");
        if (style.GetTextBoxAttr().GetShadow().GetOffsetY().IsValid())
            name << wxT(" + Shadow Offset Y");
        if (style.GetTextBoxAttr().GetShadow().GetSpread().IsValid())
            name << wxT(" + Shadow Spread");
        if (style.GetTextBoxAttr().GetShadow().GetBlurDistance().IsValid())
            name << wxT(" + Shadow Blur Distance");
        if (style.GetTextBoxAttr().GetShadow().GetOpacity().IsValid())
            name << wxT(" + Shadow Opacity");
        if (style.GetTextBoxAttr().GetShadow().HasColour())
            name << wxT(" + Shadow Colour");
    }
#endif

#endif

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (advancedStyle.HasDropCaps())
        name << wxT(" + Drop Caps");
#endif

    return name;
}

// Create a suitable string for attributes present (without values).
// For now, not box attributes.

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
wxString wxAutomaticStylesHelper::CreateAttributesPresentString(const wxRichTextAttr& style)
{
    wxRichTextAdvancedAttr advancedStyle;
    return CreateAttributesPresentString(style, advancedStyle);
}
#endif

wxString wxAutomaticStylesHelper::CreateAttributesPresentString(const wxRichTextAttr& style
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    , const wxRichTextAdvancedAttr& advancedStyle
#endif
    )
{
    wxString name(wxT("Current"));
    int flags = style.GetFlags();

    if (flags & wxTEXT_ATTR_TEXT_COLOUR)
    {
        name += wxT(" + ");
        name += wxT("Text Colour");
    }

    if (flags & wxTEXT_ATTR_BACKGROUND_COLOUR)
    {
        name += wxT(" + ");
        name += wxT("Background Colour");
    }

    if (flags & wxTEXT_ATTR_FONT_FACE)
    {
        name += wxT(" + ");
        name += wxT("Font Face");
    }
#ifdef wxHAVE_RICHTEXT2
    if (flags & wxTEXT_ATTR_FONT_POINT_SIZE)
    {
        name += wxT(" + ");
        name += wxT("Text Size");
    }
    else if (flags & wxTEXT_ATTR_FONT_PIXEL_SIZE)
    {
        name += wxT(" + ");
        name += wxT("Text Size");
    }
#else
    if (flags & wxTEXT_ATTR_FONT_SIZE)
    {
        name += wxT(" + ");
        name += wxT("Text Size");
    }
#endif

    if (flags & wxTEXT_ATTR_FONT_WEIGHT)
    {
        name += wxT(" + ");
        name += wxT("Weight");
    }

    if (flags & wxTEXT_ATTR_FONT_ITALIC)
    {
        name += wxT(" + ");
        name += wxT("Italic");
    }

    if (flags & wxTEXT_ATTR_FONT_UNDERLINE)
    {
        name += wxT(" + ");
        name += wxT("Underline");
    }

    if (flags & wxTEXT_ATTR_EFFECTS)
    {
        name += wxT(" + ");
        name += wxT("Effects");
    }

    if (flags & wxTEXT_ATTR_ALIGNMENT)
    {
        name += wxT(" + ");
        name += wxT("Alignment");
    }

    if (flags & wxTEXT_ATTR_LEFT_INDENT)
    {
        name += wxT(" + ");
        name += wxT("Left Indent");
    }

    if (flags & wxTEXT_ATTR_RIGHT_INDENT)
    {
        name += wxT(" + ");
        name += wxT("Right Indent");
    }

    if (flags & wxTEXT_ATTR_PARA_SPACING_AFTER)
    {
        name += wxT(" + ");
        name += wxT("Spacing After");
    }

    if (flags & wxTEXT_ATTR_PARA_SPACING_BEFORE)
    {
        name += wxT(" + ");
        name += wxT("Spacing Before");
    }

    if (flags & wxTEXT_ATTR_LINE_SPACING)
    {
        name += wxT(" + ");
        name += wxT("Line Spacing");
    }

    if (flags & wxTEXT_ATTR_BULLET_STYLE)
    {
        name += wxT(" + ");
        name += wxT("Bullet Style");
    }

    if (flags & wxTEXT_ATTR_BULLET_NUMBER)
    {
        name += wxT(" + ");
        name += wxT("Bullet Number");
    }

    if (flags & wxTEXT_ATTR_BULLET_TEXT)
    {
        name += wxT(" + ");
        name += wxT("Bullet Text");
    }

    if (flags & wxTEXT_ATTR_BULLET_NAME)
    {
        name += wxT(" + ");
        name += wxT("Bullet Name");
    }

    if (flags & wxTEXT_ATTR_TABS)
    {
        name += wxT(" + ");
        name += wxT("Tabs");
    }

    if (flags & wxTEXT_ATTR_PAGE_BREAK)
    {
        name += wxT(" + ");
        name += wxT("Page Break");
    }

    if (flags & wxTEXT_ATTR_OUTLINE_LEVEL)
    {
        name += wxT(" + ");
        name += wxT("Outline Level");
    }

    if (flags & wxTEXT_ATTR_LIST_STYLE_NAME)
    {
        name += wxT(" + ");
        name += wxT("List Style");
    }

    if (flags & wxTEXT_ATTR_URL)
    {
        // Do we ever want to have a URL as part of an automatic style?
        wxASSERT(false); 
        name += wxT(" + URL");
    }

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (advancedStyle.HasDropCaps())
        name << wxT(" + Drop Caps");
#endif
    return name;
}


#ifdef wxHAVE_RICHTEXT2
// Find or create a box style for the given attributes.
// We assume that this is only used temporarily when generating output, since we don't
// maintain automatic box styles in the same way we do with paragraph and character styles.
// So we don't have to generate an 'automatic' name.
// Use the other version (without a 'counter' argument) if you want to use a base style
// and automatic naming.
wxRichTextBoxStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoBoxStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& rootName,
                                                                                            bool& createdNewStyle, int& counter, wxRichTextProperties* properties)
{
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    wxRichTextAttr boxAttr1 = style;
    boxAttr1.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
    boxAttr1.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

    size_t i;
    for (i = 0; i < styleSheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = styleSheet->GetBoxStyle(i);

        wxRichTextAttr boxAttr2 = def->GetStyleMergedWithBase(styleSheet);

        boxAttr2.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
        boxAttr2.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

        // Also make sure our root names are the same, in case we treat some
        // styles differently from others (in particular table versus cell styles
        // where tables may be optimized differently)
        if (boxAttr1 == boxAttr2 &&
            boxAttr1.HasBackgroundColour() == boxAttr2.HasBackgroundColour() &&
            boxAttr1.GetBackgroundColour() == boxAttr2.GetBackgroundColour() &&
            def->GetName().Find(rootName) != wxNOT_FOUND &&
            ((properties == NULL) || ((*properties) == def->GetProperties())) &&
            !(def->GetProperties().HasProperty(wxT("UniqueName")) && def->GetProperties().GetPropertyBool(wxT("UniqueName"))))
        {
            createdNewStyle = false;
            return def;
        }
    }

    wxString newStyleName = wxString::Format(wxT("%s%d"), rootName.c_str(), counter);

    while (BoxStyleNameClashes(styleSheet, newStyleName))
    {
        counter ++;
        newStyleName = wxString::Format(wxT("%s%d"), rootName.c_str(), counter);
    }

    boxAttr1.GetTextBoxAttr().SetBoxStyleName(newStyleName);

    wxRichTextBoxStyleDefinition* def = new wxRichTextBoxStyleDefinition(newStyleName);
    def->SetStyle(boxAttr1);
    if (properties)
        def->SetProperties(* properties);

    styleSheet->AddBoxStyle(def);

    createdNewStyle = true;

    return def;
}

// Create a unique box style for the given attributes.
wxRichTextBoxStyleDefinition* wxAutomaticStylesHelper::CreateUniqueAutoBoxStyle(
    wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& rootName, int& counter)
{
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    wxRichTextAttr boxAttr1 = style;
    boxAttr1.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
    boxAttr1.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

    wxString newStyleName = wxString::Format(wxT("%s%d"), rootName.c_str(), counter);

    while (BoxStyleNameClashes(styleSheet, newStyleName))
    {
        counter ++;
        newStyleName = wxString::Format(wxT("%s%d"), rootName.c_str(), counter);
    }

    boxAttr1.GetTextBoxAttr().SetBoxStyleName(newStyleName);

    wxRichTextBoxStyleDefinition* def = new wxRichTextBoxStyleDefinition(newStyleName);
    def->SetStyle(boxAttr1);
#ifdef wxHAVE_RICHTEXT2
    def->GetProperties().SetProperty(wxT("UniqueName"), true);
#endif

    styleSheet->AddBoxStyle(def);

    return def;
}

// This version allows for base styles and doesn't take a counter argument.
wxRichTextBoxStyleDefinition* wxAutomaticStylesHelper::FindOrCreateAutoBoxStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& baseStyleName,
                                                                                            bool& createdNewStyle)
{
    wxASSERT(styleSheet != NULL);

    if (!styleSheet)
        return NULL;

    wxRichTextAttr boxAttr1 = style;
    boxAttr1.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
    boxAttr1.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

    size_t i;
    for (i = 0; i < styleSheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = styleSheet->GetBoxStyle(i);

        wxRichTextAttr boxAttr2 = def->GetStyleMergedWithBase(styleSheet);

        boxAttr2.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
        boxAttr2.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

        if (boxAttr1 == boxAttr2 &&
            boxAttr1.HasBackgroundColour() == boxAttr2.HasBackgroundColour() &&
            boxAttr1.GetBackgroundColour() == boxAttr2.GetBackgroundColour()
            )
        {
            createdNewStyle = false;
            return def;
        }
    }

    wxString newStyleNameBase = DoCreateAutoStyleName(boxAttr1, baseStyleName);
    wxString newStyleName = newStyleNameBase;
    int counter = 1;
    while (BoxStyleNameClashes(styleSheet, newStyleName))
    {
        wxString strNum(wxString::Format(wxT("%d"), (int) counter));
        newStyleName = newStyleNameBase + wxT(" (") + strNum + wxT(")");
        counter ++;
    }

    boxAttr1.GetTextBoxAttr().SetBoxStyleName(newStyleName);

    wxRichTextBoxStyleDefinition* def = new wxRichTextBoxStyleDefinition(newStyleName);
    def->SetStyle(boxAttr1);
    def->SetBaseStyle(baseStyleName);

    styleSheet->AddBoxStyle(def);

    createdNewStyle = true;

    return def;
}
#endif

// Find or create a paragraph style definition that differs from the base style as little as possible.
wxRichTextParagraphStyleDefinition* wxAutomaticStylesHelper::CreateMinimalParagraphStyle(wxRichTextStyleSheet* sheet, const wxRichTextAttr& attr, const wxString& baseStyle1, bool& createdNew)
{
    createdNew = false;
    wxRichTextAttr minAttr;
    wxRichTextAttr baseAttr;
    wxRichTextParagraphStyleDefinition* baseDef = NULL;
    wxString baseStyle(baseStyle1);
    if (!baseStyle.IsEmpty())
    {
        baseDef = sheet->FindParagraphStyle(baseStyle);

        // Don't use an automatic style as a base style
        if (IsAutomaticStyle(baseStyle))
        {
            if (baseDef)
            {
                baseStyle = baseDef->GetBaseStyle();
                if (!baseStyle.IsEmpty())
                    baseDef = sheet->FindParagraphStyle(baseStyle);
            }
        }

        if (baseDef)
        {
            baseAttr = baseDef->GetStyleMergedWithBase(sheet);
            baseAttr.SetFlags(baseAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
        }
    }

    if (!baseAttr.IsDefault())
    {
        minAttr.Apply(attr, & baseAttr);
        // If there are no attributes that were not in the base style, it means we can just use the base syle.
        if (minAttr.IsDefault())
            return baseDef;
    }
    else
        baseAttr = attr;

    return FindOrCreateAutoParagraphStyle(sheet, minAttr, baseStyle, createdNew);
}

// Filter out unused styles from a set of buffers
bool wxAutomaticStylesHelper::RemoveUnusedStyles(wxList& buffers, wxRichTextStyleSheet* sheet)
{
    wxArrayString paraStyles;
    wxArrayInt paraStylesCount;

    wxArrayString charStyles;
    wxArrayInt charStylesCount;

    wxRichTextFastStyleSheet fastSheet(sheet);

    size_t i;
    for (i = 0; i < buffers.GetCount(); i++)
    {
        wxRichTextBuffer* buffer = wxDynamicCast(buffers[i], wxRichTextBuffer);
        if (buffer)
        {
            RemoveUnusedStylesHelper(buffer, fastSheet,
                paraStyles, paraStylesCount, charStyles, charStylesCount);
        }
    }

    wxArrayString paraDefsToDelete;

    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);

        if (paraStyles.Index(def->GetName()) == wxNOT_FOUND)
            paraDefsToDelete.Add(def->GetName());
    }

    for (i = 0; i < paraDefsToDelete.GetCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = fastSheet.FindParagraphStyle(paraDefsToDelete[i]);
        if (def)
            fastSheet.RemoveParagraphStyle(def, true);
    }

    wxArrayString charDefsToDelete;

    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);

        if (charStyles.Index(def->GetName()) == wxNOT_FOUND)
            charDefsToDelete.Add(def->GetName());
    }

    for (i = 0; i < charDefsToDelete.GetCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = fastSheet.FindCharacterStyle(charDefsToDelete[i]);
        if (def)
            fastSheet.RemoveCharacterStyle(def, true);
    }

    return true;
}

// Filter out unused styles
bool wxAutomaticStylesHelper::RemoveUnusedStyles(wxRichTextBuffer* buffer, wxRichTextStyleSheet* sheet)
{
    wxList buffers;
    buffers.Append(buffer);
    return RemoveUnusedStyles(buffers, sheet);
}

// Filter out unused styles
void wxAutomaticStylesHelper::RemoveUnusedStylesHelper(wxRichTextParagraphLayoutBox* buffer, wxRichTextFastStyleSheet& fastSheet,
    wxArrayString& paraStyles, wxArrayInt& paraStylesCount, wxArrayString& charStyles, wxArrayInt& charStylesCount)
{
    wxRichTextIterator it(buffer);
    it.FirstParagraph();

    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        
#if 0 // def wxHAVE_RICHTEXT2
        wxRichTextParagraphLayoutBox* c = wxDynamicCast(node->GetData(), wxRichTextParagraphLayoutBox);
        if (c && c->IsTopLevel())
        {
            RemoveUnusedStylesHelper(c, fastSheet, paraStyles, paraStylesCount, charStyles, charStylesCount);
        }
#endif

        if (para)
        {
            if (para->GetAttributes().HasParagraphStyleName())
            {
                wxString name = para->GetAttributes().GetParagraphStyleName();

                // Make sure all base styles are also included
                wxArrayString dealtWith;

                while (!name.IsEmpty() && dealtWith.Index(name) == wxNOT_FOUND) // detect loops
                {
                    int idx = paraStyles.Index(name);
                    if (idx == wxNOT_FOUND)
                    {
                        paraStyles.Add(name);
                        paraStylesCount.Add(0);
                        idx = paraStyles.GetCount()-1;
                    }
                    paraStylesCount[idx] ++;
                    
                    dealtWith.Add(name);
                    
                    wxRichTextParagraphStyleDefinition* def = fastSheet.FindParagraphStyle(name);
                    if (def)
                        name = def->GetBaseStyle();
                    else
                        name = wxEmptyString;
                }
            }
            
            wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
            
            while (node2)
            {
                wxRichTextObject* child = node2->GetData();

                if (child->GetAttributes().HasCharacterStyleName())
                {
                    wxString name = child->GetAttributes().GetCharacterStyleName();

                    // Make sure all base styles are also included
                    wxArrayString dealtWith;
                    
                    while (!name.IsEmpty() && dealtWith.Index(name) == wxNOT_FOUND) // detect loops
                    {
                        int idx = charStyles.Index(name);
                        if (idx == wxNOT_FOUND)
                        {
                            charStyles.Add(name);
                            charStylesCount.Add(0);
                            idx = charStyles.GetCount()-1;
                        }
                        charStylesCount[idx] ++;
                        
                        dealtWith.Add(name);
                        
                        wxRichTextCharacterStyleDefinition* def = fastSheet.FindCharacterStyle(name);
                        if (def)
                            name = def->GetBaseStyle();
                        else
                            name = wxEmptyString;
                    }
                }

#if 0 // def wxHAVE_RICHTEXT2
                if (child->IsTopLevel())
                {
                    wxRichTextParagraphLayoutBox* container2 = wxDynamicCast(child, wxRichTextParagraphLayoutBox);
                    if (container2)
                    {
                        RemoveUnusedStylesHelper(container2, fastSheet, paraStyles, paraStylesCount, charStyles, charStylesCount);
                    }
                }
#endif
                if (wxRichTextSpecialObject::IsSpecialObject(child))
                {
                    // Recurse into footnotes
                    wxRichTextSpecialObject specialObject(child);
                    if (specialObject.GetName() == wxT("footnote"))
                    {
                        wxRichTextFootnote footnote;
                        footnote.CopyFrom(specialObject);
                        if (footnote.GetParagraphs().GetChildCount() > 0)
                        {
                            RemoveUnusedStylesHelper(& footnote.GetParagraphs(), fastSheet,
                                paraStyles, paraStylesCount, charStyles, charStylesCount);
                        }
                    }
                }
                
                node2 = node2->GetNext();
            }
        }
        it.NextParagraph();
    }
}

// Transfer the styles from source buffer and style sheet, to the destination.

/*

  While we're extracting the footnote, find all automatic styles (para, char).
  For each one:
  
    - if the name is in the mapping, replace name (in text or para object) with 2nd in mapping.
    OR
    - if the name doesn't exist in the endnotes sheet, copy the style to the endnotes sheet.
    OR
    - if the attributes and base style are identical to one already in the endnotes stylesheet,
      do nothing
    OR
    - if the attributes and/or base style are different to one of the same name in the endnotes stylesheet,
      create a unique style name, add to a mapping (for this section only), add style to endnotes stylesheet
      with new name.

  */
bool wxAutomaticStylesHelper::TransferStyles(wxRichTextStyleSheet* destSheet)
{
    wxArrayString   mappingFromPara;
    wxArrayString   mappingToPara;

    wxArrayString   mappingFromChar;
    wxArrayString   mappingToChar;

    wxASSERT(m_buffer != NULL);
    wxASSERT(m_buffer->GetStyleSheet() != NULL);
    wxASSERT(destSheet != NULL);

    if (!m_buffer || !m_buffer->GetStyleSheet() || !destSheet)
        return false;

    wxRichTextFastStyleSheet fastSourceSheet(m_buffer->GetStyleSheet());
    wxRichTextFastStyleSheet fastDestSheet(destSheet);

    TransferStyles(*m_buffer,
                   mappingFromPara,
                   mappingToPara,
                   mappingFromChar,
                   mappingToChar,
                   fastSourceSheet,
                   fastDestSheet);

    return true;
}

bool wxAutomaticStylesHelper::TransferStyles(wxRichTextParagraphLayoutBox& container,
                                             wxArrayString& mappingFromPara,
                                             wxArrayString& mappingToPara,
                                             wxArrayString& mappingFromChar,
                                             wxArrayString& mappingToChar,
                                             wxRichTextFastStyleSheet& fastSourceSheet,
                                             wxRichTextFastStyleSheet& fastDestSheet)
{
    wxRichTextObjectList::compatibility_iterator node = container.GetChildren().GetFirst();
    while (node)
    {
#ifdef wxHAVE_RICHTEXT2
        wxRichTextParagraphLayoutBox* c = wxDynamicCast(node->GetData(), wxRichTextParagraphLayoutBox);
        if (c && c->IsTopLevel())
        {
            TransferStyles(*c, mappingFromPara, mappingToPara, mappingFromChar, mappingToChar, fastSourceSheet, fastDestSheet);
        }
#endif
        wxRichTextCompositeObject* child = wxDynamicCast(node->GetData(), wxRichTextCompositeObject);
        if (child)
        {
            if (child->GetAttributes().HasParagraphStyleName() && !child->GetAttributes().GetParagraphStyleName().IsEmpty() && IsAutomaticStyle(child->GetAttributes().GetParagraphStyleName()))
            {
                wxString styleName(child->GetAttributes().GetParagraphStyleName());

                int idx = mappingFromPara.Index(styleName);
                if (idx != wxNOT_FOUND)
                {
                    child->GetAttributes().SetParagraphStyleName(mappingToPara[idx]);
                }
                else
                {
                    wxRichTextParagraphStyleDefinition* destinationDef = fastDestSheet.FindParagraphStyle(styleName);
                    wxRichTextParagraphStyleDefinition* sourceDef = fastSourceSheet.FindParagraphStyle(styleName);
                    
                    if (!destinationDef)
                    {
                        // Add this style to the destination sheet, and continue to use the same name.
                        if (sourceDef)
                            fastDestSheet.AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* sourceDef));
                    }
                    else
                    {
                        // If there already is a definition in the destination sheet, and the attributes match,
                        // do nothing.
                        if (destinationDef && sourceDef)
                        {
                            if (destinationDef->GetBaseStyle() == sourceDef->GetBaseStyle() &&
                                destinationDef->GetStyle() == sourceDef->GetStyle())
                            {
                                // Fine, do nothing
                            }
                            else
                            {
                                // We have a clash of style name so we need to create a new name
                                wxString rootName = sourceDef->GetName().BeforeFirst(wxT('(')).Trim();
                                wxString name = rootName;
                                int j = 1;
                                while (fastDestSheet.FindParagraphStyle(name))
                                {
                                    wxString strJ(wxString::Format(wxT("%d"), j));
                                    name = rootName + wxT(" (") + strJ + wxT(")");
                                    j ++;
                                }
                                
                                wxRichTextParagraphStyleDefinition* def = new wxRichTextParagraphStyleDefinition(name);
                                def->SetStyle(sourceDef->GetStyle());
                                def->GetStyle().SetParagraphStyleName(name);
                                def->SetBaseStyle(sourceDef->GetBaseStyle());
                                def->SetNextStyle(sourceDef->GetNextStyle());
                                
                                fastDestSheet.AddParagraphStyle(def);

                                mappingFromPara.Add(sourceDef->GetName());
                                mappingToPara.Add(name);
                            }
                        }
                    }
                }
            }

            wxRichTextObjectList::compatibility_iterator paraNode = child->GetChildren().GetFirst();
            while (paraNode)
            {
                wxRichTextObject* leaf = paraNode->GetData();

                if (leaf->GetAttributes().HasCharacterStyleName() && !leaf->GetAttributes().GetCharacterStyleName().IsEmpty() && IsAutomaticStyle(leaf->GetAttributes().GetCharacterStyleName()))
                {
                    wxString styleName(leaf->GetAttributes().GetCharacterStyleName());
                    
                    int idx = mappingFromChar.Index(styleName);
                    if (idx != wxNOT_FOUND)
                    {
                        leaf->GetAttributes().SetParagraphStyleName(mappingToChar[idx]);
                    }
                    else
                    {
                        wxRichTextCharacterStyleDefinition* destinationDef = fastDestSheet.FindCharacterStyle(styleName);
                        wxRichTextCharacterStyleDefinition* sourceDef = fastSourceSheet.FindCharacterStyle(styleName);
                        
                        if (!destinationDef)
                        {
                            // Add this style to the destination sheet, and continue to use the same name.
                            if (sourceDef)
                                fastDestSheet.AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* sourceDef));
                        }
                        else
                        {
                            // If there already is a definition in the destination sheet, and the attributes match,
                            // do nothing.
                            if (destinationDef && sourceDef)
                            {
                                if (destinationDef->GetBaseStyle() == sourceDef->GetBaseStyle() &&
                                    destinationDef->GetStyle() == sourceDef->GetStyle())
                                {
                                    // Fine, do nothing
                                }
                                else
                                {
                                    // We have a clash of style name so we need to create a new name
                                    wxString rootName = sourceDef->GetName().BeforeFirst(wxT('(')).Trim();
                                    wxString name = rootName;
                                    int j = 1;
                                    while (fastDestSheet.FindCharacterStyle(name))
                                    {
                                        wxString strJ(wxString::Format(wxT("%d"), j));
                                        name = rootName + wxT(" (") + strJ + wxT(")");
                                        j ++;
                                    }
                                    
                                    wxRichTextCharacterStyleDefinition* def = new wxRichTextCharacterStyleDefinition(name);
                                    def->SetStyle(sourceDef->GetStyle());
                                    def->GetStyle().SetCharacterStyleName(name);
                                    def->SetBaseStyle(sourceDef->GetBaseStyle());
                                    
                                    fastDestSheet.AddCharacterStyle(def);
                                    
                                    mappingFromChar.Add(sourceDef->GetName());
                                    mappingToChar.Add(name);
                                }
                            }
                        }
                    }
                }
#ifdef wxHAVE_RICHTEXT2
                if (leaf->IsTopLevel())
                {
                    wxRichTextParagraphLayoutBox* container2 = wxDynamicCast(leaf, wxRichTextParagraphLayoutBox);
                    if (container2)
                    {
                        TransferStyles(*container2,
                                       mappingFromPara,
                                       mappingToPara,
                                       mappingFromChar,
                                       mappingToChar,
                                       fastSourceSheet,
                                       fastDestSheet);
                    }
                }
#endif                
                paraNode = paraNode->GetNext();
            }
        }

        node = node->GetNext();
    }

    return true;
}

// Only used in W.C.

/*! wxAutoStyleLists
 */

/// Merge the styles from lists into this object (used to accumulate list of all
/// auto styles actually used in a document)
void wxAutoStyleLists::Merge(const wxAutoStyleLists& lists)
{
    size_t i;
    for (i = 0; i < lists.m_paragraphStyles.GetCount(); i++)
    {
        AddParagraphStyle(lists.m_paragraphStyles[i]);
    }
    for (i = 0; i < lists.m_characterStyles.GetCount(); i++)
    {
        AddCharacterStyle(lists.m_characterStyles[i]);
    }
}
 
/// Add all auto styles to this list, having first cleared the lists
void wxAutoStyleLists::GetAutoStyles(wxRichTextCtrl* richTextCtrl)
{
    Clear();

    wxRichTextBuffer& buffer = richTextCtrl->GetBuffer();

    GetAutoStyles(buffer);
}

void wxAutoStyleLists::GetAutoStyles(wxRichTextParagraphLayoutBox& container)
{
    wxRichTextObjectList::compatibility_iterator node = container.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
#ifdef wxHAVE_RICHTEXT2
        wxRichTextParagraphLayoutBox* c = wxDynamicCast(node->GetData(), wxRichTextParagraphLayoutBox);
        if (c && c->IsTopLevel())
        {
            GetAutoStyles(*c);
        }
#endif

        if (para && para->GetChildCount() > 0)
        {
            if (para->GetAttributes().HasParagraphStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()))
                AddParagraphStyle(para->GetAttributes().GetParagraphStyleName());
            
            wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
            
            while (node2)
            {
                wxRichTextObject* child = node2->GetData();
                
                if (child->GetAttributes().HasCharacterStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(child->GetAttributes().GetCharacterStyleName()))
                    AddCharacterStyle(child->GetAttributes().GetCharacterStyleName());

#ifdef wxHAVE_RICHTEXT2
                if (child->IsTopLevel())
                {
                    wxRichTextParagraphLayoutBox* container2 = wxDynamicCast(child, wxRichTextParagraphLayoutBox);
                    if (container2)
                    {
                        GetAutoStyles(*container2);
                    }
                }
#endif
                
                node2 = node2->GetNext();
            }
        }
        
        node = node->GetNext();
    }
}

void wxAutoStyleLists::AddParagraphStyle(const wxString& style)
{
    if (m_paragraphStyles.Index(style) == wxNOT_FOUND)
        m_paragraphStyles.Add(style);
}

void wxAutoStyleLists::AddCharacterStyle(const wxString& style)
{
    if (m_characterStyles.Index(style) == wxNOT_FOUND)
        m_characterStyles.Add(style);
}

#if 0

// Sets and gets the base indent for a paragraph, which is the actual indent without the
// indent added by the list definition. Stores it in/retrieves it from the upper part of
// the outline attribute.
void wxTextAttrSetBaseIndent(wxRichTextAttr& attr, int baseParaIndent)
{
    attr.SetOutlineLevel((baseParaIndent << 2) + wxTextAttrGetListLevel(attr));
}

void wxTextAttrSetBaseIndent(wxTextAttrEx& attr, int baseParaIndent)
{
    attr.SetOutlineLevel((baseParaIndent << 2) + wxTextAttrGetListLevel(attr));
}

int wxTextAttrGetBaseIndent(wxRichTextAttr& attr)
{
    return ((attr.GetOutlineLevel() & 0xFF) >> 2);
}

int wxTextAttrGetBaseIndent(wxTextAttrEx& attr)
{
    return ((attr.GetOutlineLevel() & 0xFF) >> 2);
}

// Sets and gets the list level for a paragraph. Stores it in/retrieves it from the lower
// part of the outline attribute.
void wxTextAttrSetListLevel(wxRichTextAttr& attr, int listLevel)
{
    attr.SetOutlineLevel((wxTextAttrGetBaseIndent(attr) << 2) + listLevel);
}

void wxTextAttrSetListLevel(wxTextAttrEx& attr, int listLevel)
{
    attr.SetOutlineLevel((wxTextAttrGetBaseIndent(attr) << 2) + listLevel);
}

int wxTextAttrGetListLevel(wxRichTextAttr& attr)
{
    return (attr.GetOutlineLevel() & 0xFF);
}

int wxTextAttrGetListLevel(wxTextAttrEx& attr)
{
    return (attr.GetOutlineLevel() & 0xFF);
}

// Does this attribute have a base indent?
bool wxTextAttrHasBaseIndent(wxRichTextAttr& attr)
{
    return attr.HasOutlineLevel();
}

bool wxTextAttrHasBaseIndent(wxTextAttrEx& attr)
{
    return attr.HasOutlineLevel();
}

// Does this attribute have a list level?
bool wxTextAttrHasListLevel(wxRichTextAttr& attr)
{
    return attr.HasOutlineLevel();
}

bool wxTextAttrHasListLevel(wxTextAttrEx& attr)
{
    return attr.HasOutlineLevel();
}

#endif

void wxRichTextStoredAutomaticStyles::Copy(const wxRichTextStoredAutomaticStyles& styles)
{
    m_automaticParagraphStyles = styles.m_automaticParagraphStyles;
    m_automaticCharacterStyles = styles.m_automaticParagraphStyles;
    m_automaticBoxStyles = styles.m_automaticParagraphStyles;
}

/// Clear this store
void wxRichTextStoredAutomaticStyles::Clear()
{
    m_automaticParagraphStyles.Clear();
    m_automaticCharacterStyles.Clear();
    m_automaticBoxStyles.Clear();
}

/// Merge from one store into this one
void wxRichTextStoredAutomaticStyles::Merge(const wxRichTextStoredAutomaticStyles& styles)
{
    size_t i;
    for (i = 0; i < styles.GetAutomaticParagraphStyles().GetCount(); i++)
    {
        const wxString& s = styles.GetAutomaticParagraphStyles()[i];
        if (m_automaticParagraphStyles.Index(s) == wxNOT_FOUND)
            m_automaticParagraphStyles.Add(s);
    }
    for (i = 0; i < styles.GetAutomaticCharacterStyles().GetCount(); i++)
    {
        const wxString& s = styles.GetAutomaticCharacterStyles()[i];
        if (m_automaticCharacterStyles.Index(s) == wxNOT_FOUND)
            m_automaticCharacterStyles.Add(s);
    }
    for (i = 0; i < styles.GetAutomaticBoxStyles().GetCount(); i++)
    {
        const wxString& s = styles.GetAutomaticBoxStyles()[i];
        if (m_automaticBoxStyles.Index(s) == wxNOT_FOUND)
            m_automaticBoxStyles.Add(s);
    }
}

/// Purge automatic styles not in this store
int wxRichTextStoredAutomaticStyles::PurgeUnused(wxRichTextStyleSheet* sheet) const
{
    if (!sheet)
        return 0;

    return RichTextUtilities::PurgeUnusedAutomaticStyles(sheet, NULL,
        m_automaticParagraphStyles, m_automaticCharacterStyles, m_automaticBoxStyles);
}

// Populate automatic styles from a buffer, after clearing.
bool wxRichTextStoredAutomaticStyles::ClearAndPopulate(const wxRichTextBuffer& buffer)
{
    Clear();
    return Populate(buffer);
}

/// Populate automatic styles from a buffer
bool wxRichTextStoredAutomaticStyles::Populate(const wxRichTextBuffer& buffer)
{

    {
        wxRichTextIterator it(& buffer);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* obj = it.GetCurrentParagraph();
            if (obj->GetAttributes().HasParagraphStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetParagraphStyleName()))
            {
                if (m_automaticParagraphStyles.Index(obj->GetAttributes().GetParagraphStyleName()) == wxNOT_FOUND)
                    m_automaticParagraphStyles.Add(obj->GetAttributes().GetParagraphStyleName());
            }
            
            it.NextParagraph();
        }
    }

    {
        wxRichTextIterator it(& buffer);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            if (obj->GetAttributes().HasCharacterStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()))
            {
                if (m_automaticCharacterStyles.Index(obj->GetAttributes().GetCharacterStyleName()) == wxNOT_FOUND)
                    m_automaticCharacterStyles.Add(obj->GetAttributes().GetCharacterStyleName());
            }
#ifdef wxHAVE_RICHTEXT2
            if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName()))
            {
                if (m_automaticBoxStyles.Index(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName()) == wxNOT_FOUND)
                    m_automaticBoxStyles.Add(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
            }
#endif
            
            it.NextObject();
        }
    }

    return true;
}

#endif
    // wxUSE_RICHTEXT
