/////////////////////////////////////////////////////////////////////////////
// Name:        pinboarddata.cpp
// Purpose:     Pinboard data classes
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboarddata.cpp,v 1.6 2008/01/25 14:32:38 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"
#include "wx/wfstream.h"
#include "wx/mstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#if wxCHECK_VERSION(2,9,0)
#include "uiutils/uiutils.h"
#else
#include "wx/effects.h"
#endif
#include "wx/filename.h"

#if wxCHECK_VERSION(2, 5, 0)
#include "wx/xml/xml.h"
#else
#include "wx/xrc/xml.h"
#endif

#include "wx/cmdproc.h"

#include "datautils/datautils.h"
#include "fileutils/fileutils.h"
#include "variantutils/variantutils.h"
#include "uiutils/uiutils.h"
#include "richtextutils/richtextutils.h"

#include "richtextutils/richtextautostyles.h"

#include "pinboard/pinboarddata.h"
#include "pinboard/pinboardctrl.h"
#include "pinboard/pinboardrichtext.h"

IMPLEMENT_DYNAMIC_CLASS(wxPinboardData, wxEvtHandler)

//// Event handlers

BEGIN_EVENT_TABLE(wxPinboardData, wxEvtHandler)
END_EVENT_TABLE()

wxPinboardData::wxPinboardData()
{
    Init();
}

wxPinboardData::~wxPinboardData()
{
    ClearSelections();

#if 0
    if (GetCommandProcessor())
        GetCommandProcessor()->SetEditMenu(NULL);
#endif

    if (m_ownsCommandProcessor)
    {
        delete m_commandProcessor;
        m_commandProcessor = NULL;
    }
    if (m_styleSheet)
    {
        delete m_styleSheet;
        m_styleSheet = NULL;
    }
}

void wxPinboardData::Init()
{
    srand((unsigned int)time(NULL));

    m_pinboardCtrl = NULL;
    m_modified = false;
    m_currentFontIncrement = 0;

    m_focusShape = NULL;
    m_focusFlashState = false;

    m_commandProcessor = new wxCommandProcessor;
    m_ownsCommandProcessor = true;

    m_styleSheet = NULL;
}

void wxPinboardData::Copy(const wxPinboardData& data)
{
    m_modified = false;
    m_currentFontIncrement = data.m_currentFontIncrement;

    m_focusShape = NULL;
    m_focusFlashState = false;

    m_shapes = data.m_shapes;

    if (data.m_styleSheet)
    {
        if (m_styleSheet)
        {
            delete m_styleSheet;
        }
        m_styleSheet = new wxRichTextStyleSheet(* data.m_styleSheet);
    }
}

/// Add shape
void wxPinboardData::AddShape(wxPinboardShape* shape)
{
    GetShapes().AddShape(shape, this);
}

void wxPinboardData::SetCommandProcessor(wxCommandProcessor* processor, bool deleteOld)
{
    if (m_commandProcessor && deleteOld)
        delete m_commandProcessor;
    m_commandProcessor = processor;
    m_ownsCommandProcessor = false;
}

void wxPinboardData::AssignCommandProcessor(wxCommandProcessor* processor, bool deleteOld)
{
    if (m_commandProcessor && deleteOld)
        delete m_commandProcessor;
    m_commandProcessor = processor;
    m_ownsCommandProcessor = true;
}

// File saving/loading
bool wxPinboardData::Read(wxInputStream& stream, wxDataInputStreamEx& dataStream, const wxString& relativeToDir, bool readHeaderSymbol)
{
    bool hasBackgroundBlock = false;
    bool hasShapeBackgroundBlock = false;

    // Read the header info
    wxString pinboardSymbol;
    double versionNumber;
    if (readHeaderSymbol)
        dataStream >> pinboardSymbol;
    dataStream >> versionNumber;

    bool fileIsUnicode = false;

    if (pinboardSymbol.IsEmpty() || pinboardSymbol.Matches(wxT("*utf8*")))
        fileIsUnicode = true;

    wxVariant attr;

    long propertyCount = 0;
    wxUnusedVar(propertyCount);
    long shapeCount = 0;

    while (ReadAttributeValue(attr, stream, dataStream, fileIsUnicode))
    {
        wxString name(attr.GetName());
        if (name == wxT("shape-width"))
            GetVisualProperties().SetShapeSize(wxSize(attr.GetLong(), GetVisualProperties().GetShapeSize().y));
        else if (name == wxT("shape-height"))
            GetVisualProperties().SetShapeSize(wxSize(GetVisualProperties().GetShapeSize().x, attr.GetLong()));
        else if (name == wxT("property-count"))
            propertyCount = attr.GetLong();
        else if (name == wxT("shape-count"))
            shapeCount = attr.GetLong();
        else if (name == wxT("background-width"))
            GetVisualProperties().SetBackgroundSize(wxSize(attr.GetLong(), GetVisualProperties().GetBackgroundSize().y));
        else if (name == wxT("background-height"))
            GetVisualProperties().SetBackgroundSize(wxSize(GetVisualProperties().GetBackgroundSize().x, attr.GetLong()));
        else if (name == wxT("background-style"))
            GetVisualProperties().SetBackgroundStyle(attr.GetString());
        else if (name == wxT("background-colour"))
            GetVisualProperties().SetBackgroundColour(DataUtilities::HexStringToColour(attr.GetString()));
        else if (name == wxT("page-colour"))
        {
            if (!attr.GetString().IsEmpty())
                GetVisualProperties().SetPageColour(DataUtilities::HexStringToColour(attr.GetString()));
        }
        else if (name == wxT("background-filename"))
        {
            wxString filename(FileUtilities::MakeAbsolute(attr.GetString(), relativeToDir));
            GetVisualProperties().SetBackgroundBitmapFilename(filename);

            // This attribute processed for compatibility only. Images are now
            // stored in situ.
            if (!hasBackgroundBlock)
            {
                GetVisualProperties().LoadBackgroundBitmap();
            }
        }
        else if (name == wxT("background-image"))
        {
            GetVisualProperties().GetBackgroundImageBlock().Read(stream, dataStream);
            GetVisualProperties().LoadBackgroundFromBlock();
            hasBackgroundBlock = true;
        }
        else if (name == wxT("logo-filename"))
        {
            wxString filename(FileUtilities::MakeAbsolute(attr.GetString(), relativeToDir));
            GetVisualProperties().SetLogoBitmapFilename(filename);
        }
        else if (name == wxT("logo-image"))
        {
            GetVisualProperties().GetLogoImageBlock().Read(stream, dataStream);
            GetVisualProperties().LoadLogoFromBlock();
        }
        else if (name == wxT("logo-image-scale"))
        {
            GetVisualProperties().SetLogoImageScale(attr.GetDouble());
        }
        else if (name == wxT("shape-background-style"))
            GetVisualProperties().SetShapeBackgroundStyle(attr.GetString());
        else if (name == wxT("shape-background-colour"))
            GetVisualProperties().SetShapeBackgroundColour(DataUtilities::HexStringToColour(attr.GetString()));
        else if (name == wxT("shape-background-filename"))
        {
            // This attribute processed for compatibility only. Images are now
            // stored in situ.
            wxString filename(FileUtilities::MakeAbsolute(attr.GetString(), relativeToDir));
            GetVisualProperties().SetShapeBackgroundBitmapFilename(filename);

            if (!hasShapeBackgroundBlock)
                GetVisualProperties().LoadShapeBackgroundBitmap();
        }
        else if (name == wxT("shape-background-image"))
        {
            GetVisualProperties().GetShapeBackgroundImageBlock().Read(stream, dataStream);
            GetVisualProperties().LoadShapeBackgroundFromBlock();
            hasShapeBackgroundBlock = true;
        }
        else if (name == wxT("shape-font"))
        {
            GetVisualProperties().SetShapeFont(DataUtilities::StringToFont(attr.GetString()));
        }
        else if (name == wxT("caption-font"))
        {
            GetVisualProperties().SetCaptionFont(DataUtilities::StringToFont(attr.GetString()));
        }
        else if (name == wxT("shape-colour"))
        {
            GetVisualProperties().SetShapeColour(DataUtilities::HexStringToColour(attr.GetString()));
        }
        else if (name == wxT("text"))
        {
            SetText(attr.GetString());
        }
        else if (name == wxT("font-scaling"))
            m_currentFontIncrement = (int) attr.GetLong();
        else if (name == wxT("style-sheet"))
        {
            if (m_styleSheet)
                delete m_styleSheet;
            m_styleSheet = new wxRichTextStyleSheet;
            RichTextUtilities::ReadRichTextStyleSheet(m_styleSheet, stream, dataStream, true);
        }
    }

    // Read shapes
    int i;
    for (i = 0; i < shapeCount; i++)
    {
        wxVariant attr;
        ReadAttributeValue(attr, stream, dataStream, fileIsUnicode);

        wxASSERT( attr.GetName() == wxT("shape-class"));

        wxString className = attr.GetString();

        wxPinboardShape* shape = wxDynamicCast(wxCreateDynamicObject(className), wxPinboardShape);
        if (shape)
        {
            shape->Read(stream, dataStream, fileIsUnicode);
            
            GetShapes().AddShape(shape, this);
        }
    }
        
    return true;
}

bool wxPinboardData::Write(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& relativeToDir, bool writeHeaderSymbol)
{
    if (writeHeaderSymbol)
    {
#if wxUSE_UNICODE
        dataStream << wxString(wxT("pinboard-utf8"));
#else
        dataStream << wxString(wxT("pinboard"));
#endif
    }

    dataStream << (double) wxPINBOARD_VERSION_NUMBER;
    
    WriteAttributeValue(wxVariant((long) GetVisualProperties().GetShapeSize().x, wxT("shape-width")), stream, dataStream);
    
    WriteAttributeValue(wxVariant((long) GetVisualProperties().GetShapeSize().y, wxT("shape-height")), stream, dataStream);
    WriteAttributeValue(wxVariant((long) GetVisualProperties().GetBackgroundSize().x, wxT("background-width")), stream, dataStream);
    
    WriteAttributeValue(wxVariant((long) GetVisualProperties().GetBackgroundSize().y, wxT("background-height")), stream, dataStream);
    WriteAttributeValue(wxVariant(GetVisualProperties().GetBackgroundStyle(), wxT("background-style")), stream, dataStream);
    WriteAttributeValue(wxVariant(DataUtilities::ColourToHexString(GetVisualProperties().GetBackgroundColour()), wxT("background-colour")), stream, dataStream);
    if (GetVisualProperties().GetBackgroundColour().IsOk())
        WriteAttributeValue(wxVariant(DataUtilities::ColourToHexString(GetVisualProperties().GetPageColour()), wxT("page-colour")), stream, dataStream);

    // Write the background image block, if there is one
    if (GetVisualProperties().GetBackgroundImageBlock().GetDataSize() > 0)
    {
        WriteAttributeValue(wxVariant(wxT(""), wxT("background-image")), stream, dataStream);
        GetVisualProperties().GetBackgroundImageBlock().Write(stream, dataStream);
    }
    WriteAttributeValue(wxVariant(FileUtilities::MakeRelative(GetVisualProperties().GetBackgroundBitmapFilename(), relativeToDir), wxT("background-filename")), stream, dataStream);

    if (GetVisualProperties().GetLogoImageBlock().GetDataSize() > 0)
    {
        WriteAttributeValue(wxVariant(wxT(""), wxT("logo-image")), stream, dataStream);
        GetVisualProperties().GetLogoImageBlock().Write(stream, dataStream);
        WriteAttributeValue(wxVariant(GetVisualProperties().GetLogoImageScale(), wxT("logo-image-scale")), stream, dataStream);
    }
    WriteAttributeValue(wxVariant(FileUtilities::MakeRelative(GetVisualProperties().GetLogoBitmapFilename(), relativeToDir), wxT("logo-filename")), stream, dataStream);

    WriteAttributeValue(wxVariant(GetVisualProperties().GetShapeBackgroundStyle(), wxT("shape-background-style")), stream, dataStream);
    WriteAttributeValue(wxVariant(DataUtilities::ColourToHexString(GetVisualProperties().GetShapeBackgroundColour()), wxT("shape-background-colour")), stream, dataStream);

    // Write the shape background image block, if there is one
    if (GetVisualProperties().GetShapeBackgroundImageBlock().GetDataSize() > 0)
    {
        WriteAttributeValue(wxVariant(wxT(""), wxT("shape-background-image")), stream, dataStream);
        GetVisualProperties().GetShapeBackgroundImageBlock().Write(stream, dataStream);
    }
    WriteAttributeValue(wxVariant(FileUtilities::MakeRelative(GetVisualProperties().GetShapeBackgroundBitmapFilename(), relativeToDir), wxT("shape-background-filename")), stream, dataStream);

    WriteAttributeValue(wxVariant(DataUtilities::FontToString(GetVisualProperties().GetShapeFont()), wxT("shape-font")), stream, dataStream);
    if (GetVisualProperties().GetCaptionFont().Ok())
        WriteAttributeValue(wxVariant(DataUtilities::FontToString(GetVisualProperties().GetCaptionFont()), wxT("caption-font")), stream, dataStream);

    WriteAttributeValue(wxVariant(DataUtilities::ColourToHexString(GetVisualProperties().GetShapeColour()), wxT("shape-colour")), stream, dataStream);
    WriteAttributeValue(wxVariant(GetText(), wxT("text")), stream, dataStream);
    WriteAttributeValue(wxVariant(m_currentFontIncrement, wxT("font-scaling")), stream, dataStream);

    // Find the number of shapes that can be saved
    int count = 0;
    wxList::compatibility_iterator node = GetShapes().GetShapes().GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        if (shape->GetSaveable())
            count ++;
        node = node->GetNext();
    }

    WriteAttributeValue(wxVariant((long) count, wxT("shape-count")), stream, dataStream);
    if (m_styleSheet)
    {
        WriteAttributeValue(wxVariant(wxEmptyString, wxT("style-sheet")), stream, dataStream);
        RichTextUtilities::WriteRichTextStyleSheet(m_styleSheet, stream, dataStream);
    }
    
    WriteAttributeEnd(stream, dataStream);

    // Write shapes

    node = GetShapes().GetShapes().GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        if (shape->GetSaveable())
        {
            WriteAttributeValue(wxVariant(shape->GetClassInfo()->GetClassName(), wxT("shape-class")), stream, dataStream);
            
            shape->Write(stream, dataStream);
            
            WriteAttributeEnd(stream, dataStream);
        }
        
        node = node->GetNext();
    }

    return true;
}

// Read an attribute name/value pair
// Returns false if the attribute name "END" was encountered
bool wxPinboardData::ReadAttributeValue(wxVariant& variant, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    return wxReadAttributeValue(variant, stream, dataStream, fileIsUnicode);
}

// Writes an attribute name/value pair
bool wxPinboardData::WriteAttributeValue(const wxVariant& variant, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteAttributeValue(variant, stream, dataStream);
}

// Write end of attributes marker
bool wxPinboardData::WriteAttributeEnd(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteAttributeEnd(stream, dataStream);
}

// Select or deselect a shape
void wxPinboardData::SelectShape(wxPinboardShape* shape, bool select)
{
    shape->SetSelected(select);
    if (select)
    {
        if (!m_selections.Member(shape))
            m_selections.Append(shape);
    }
    else
    {
        m_selections.DeleteObject(shape);
    }
}

// If 'shape' is NULL, assume we want all selections
void wxPinboardData::GetAllSelectedShapes(wxPinboardShape* shape, wxList& shapes) const
{
    if (shape)
        shapes.Append(shape);

    if (!shape || shape->IsSelected())
    {
        wxList::compatibility_iterator node = m_selections.GetFirst();
        while (node)
        {
            wxPinboardShape* shape2 = (wxPinboardShape*) node->GetData();
            if (shape2 != shape)
                shapes.Append(shape2);
            node = node->GetNext();
        }
    }
}

void wxPinboardData::DeleteDocSelection()
{
    if (GetSelections().GetCount() > 0)
    {
        wxString name = GetPinboardCtrl()->GetCommandName(wxTRANSLATE("Delete"), true, wxTRANSLATE("Delete Notes"));
        wxPinboardCommand* cmd = new wxPinboardCommand(name, this);
        wxList::compatibility_iterator node = GetSelections().GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();                     
            cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_CUT_SHAPE, NULL, shape));
            node = node->GetNext();
        }
        GetCommandProcessor()->Submit(cmd);
    }
    else if (GetShapeFocus())
    {
        wxString name = GetPinboardCtrl()->GetCommandName(wxTRANSLATE("Delete"), false, wxTRANSLATE("Delete Note"));
        wxPinboardCommand* cmd = new wxPinboardCommand(name, this);
        cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_CUT_SHAPE, NULL, GetShapeFocus()));
        GetCommandProcessor()->Submit(cmd);
    }
}

// Do initial sizing of shapes, e.g. since font may have changed since being saved and transferred
// to a different computer.
void wxPinboardData::DoInitialSizing(wxPinboardCtrl* ctrl)
{
    wxList::compatibility_iterator node = GetShapes().GetShapes().GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        if (shape->IsCaptionShown())
        {
            // This will force resize if necessary
            shape->ShowCaption(true, this);
        }

        node = node->GetNext();
    }
}

/// Check the selection is valid
bool wxPinboardData::CheckSelectionValid()
{
    bool dangling = false;
    wxList::compatibility_iterator node = m_selections.GetFirst();
    while (node)
    {
        wxList::compatibility_iterator next = node->GetNext();
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        if (!m_shapes.GetShapes().Find(shape))
        {
            m_selections.DeleteNode(node);
            dangling = true;
        }
        
        node = next;
    }

    if (dangling)
    {
        wxLogError(_("Corrected a selection inconsistency.\nPlease report your last few operations to jutoh@anthemion.co.uk."));
    }

    return !dangling;
}

// Apply specified settings to all shapes
bool wxPinboardData::ApplySettingsToShapes(bool applyFont, bool applyBackgroundColour, int oldFontInc, int newFontInc, wxRichTextStyleSheet* scaledStyleSheet)
{
    for (wxList::compatibility_iterator node = GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        
        if (applyFont)
        {
            shape->SetFont(GetVisualProperties().GetShapeFont());
            shape->SetTextColour(GetVisualProperties().GetShapeColour());

            // We changed the font scaling - rescale the buffer.
            wxRichTextPinboardShape* textShape = wxDynamicCast(shape, wxRichTextPinboardShape);
            if (textShape)
            {
                if (newFontInc != oldFontInc)
                {
                    // ScaleBuffer was a no-op. Assume that's what we meant.
                    //wxRichTextEditorContainerWindow::ScaleBuffer(textShape->GetBuffer(), newFontInc - oldFontInc);
                    
                    if (scaledStyleSheet)
                    {
                        wxAutomaticStylesHelper helper(& textShape->GetBuffer());
                        helper.ApplyStyleSheet(scaledStyleSheet);
                    }
                }

                textShape->SaveBuffer();
#if !defined(wxHAVE_RICHTEXT2)
                textShape->GetBuffer().SetDirty(true);
#endif
                textShape->GetBuffer().Invalidate();
            }
        }

        if (applyBackgroundColour)
            shape->SetBackgroundColour(GetVisualProperties().GetShapeBackgroundColour());
    }

    SetCurrentFontScale(newFontInc);

    return true;
}

// Apply style sheet to all shapes
bool wxPinboardData::ApplyStyleSheetToShapes(wxRichTextStyleSheet* styleSheet)
{
    for (wxList::compatibility_iterator node = GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxRichTextPinboardShape* textShape = wxDynamicCast(shape, wxRichTextPinboardShape);
        if (textShape)
        {            
            wxAutomaticStylesHelper helper(& textShape->GetBuffer());
            helper.ApplyStyleSheet(styleSheet);

#if !defined(wxHAVE_RICHTEXT2)
            textShape->GetBuffer().SetDirty(true);
#endif
            textShape->GetBuffer().Invalidate();
        }
    }
    return true;
}

/*
 * Implementation of command classes
 */

wxPinboardCommand::wxPinboardCommand(const wxString& name, wxPinboardData *doc,
                                   wxPinboardCommandState* onlyState, bool ignoreFirstTime):
    wxCommand(true, name)
{
    m_data = doc;
    m_cmdId = 0;
    m_ignoreThis = ignoreFirstTime;
    
    if (onlyState)
    {
        AddState(onlyState);
    }
}

wxPinboardCommand::wxPinboardCommand(int cmdId, const wxString& name, wxPinboardData *doc):
    wxCommand(true, name)
{
    m_data = doc;
    m_cmdId = cmdId;
    m_ignoreThis = false;
}

wxPinboardCommand::~wxPinboardCommand()
{
    wxList::compatibility_iterator node = m_states.GetFirst();
    while (node)
    {
        wxPinboardCommandState* state = (wxPinboardCommandState*) node->GetData();
        delete state;
        node = node->GetNext();
    }
}

void wxPinboardCommand::AddState(wxPinboardCommandState* state)
{
    state->m_data = m_data;
    m_states.Append(state);
}

// Insert a state at the beginning of the list
void wxPinboardCommand::InsertState(wxPinboardCommandState* state)
{
    state->m_data = m_data;
    m_states.Insert(state);
}

wxPinboardCommandState* wxPinboardCommand::FindStateByShape(wxPinboardShape* piece)
{
    wxList::compatibility_iterator node = m_states.GetFirst();
    while (node)
    {
        wxPinboardCommandState* state = (wxPinboardCommandState*) node->GetData();
        if (piece == state->GetShapeOnWindow() || piece == state->GetSavedState())
            return state;
        node = node->GetNext();
    }
    return NULL;
}

// Find the state by command
wxPinboardCommandState* wxPinboardCommand::FindStateByCmd(int cmd)
{
    wxList::compatibility_iterator node = m_states.GetFirst();
    while (node)
    {
        wxPinboardCommandState* state = (wxPinboardCommandState*) node->GetData();
        if (cmd == state->GetCmd())
            return state;
        node = node->GetNext();
    }
    return NULL;
}

bool wxPinboardCommand::Do()
{
    bool success = DoAndUndo(true);
    return success;
}

bool wxPinboardCommand::Undo()
{
    return DoAndUndo(false);
}

bool wxPinboardCommand::DoAndUndo(bool doCmd)
{
    m_data->OnDataModified();

    if (doCmd && m_ignoreThis)
    {
        // Ignore first command
        m_ignoreThis = false;

        // Experimental: don't do this, because it can cause unwanted side-effects.
        // TODO: TEST this still works OK in fixed layout etc.
#if 0
        if (m_data->GetPinboardCtrl())
            m_data->GetPinboardCtrl()->OnDoOrUndo(doCmd, NULL);
#endif

        return true;
    }

    if (m_data->GetPinboardCtrl())
        m_data->GetPinboardCtrl()->FinishAllEditing();

    // Now delegate the command (mostly) to the command states
    bool refresh = false;

    wxList::compatibility_iterator node = doCmd ? m_states.GetFirst() : m_states.GetLast();
    while (node)
    {
        wxPinboardCommandState* state = (wxPinboardCommandState*) node->GetData();
        state->MustRefresh(false);
        if (! (doCmd ? state->Do() : state->Undo()) )
            return false;

        if (state->NeedsRefresh())
            refresh = true;

        if (m_data->GetPinboardCtrl())
            m_data->GetPinboardCtrl()->OnDoOrUndo(doCmd, state);

        node = doCmd ? node->GetNext() : node->GetPrevious();
    }

    // Refresh the window
    if (refresh && m_data->GetPinboardCtrl())
        m_data->GetPinboardCtrl()->RefreshCtrl();

    if (m_data->GetPinboardCtrl())
        m_data->GetPinboardCtrl()->CalculateScrollbars();

    m_data->SetModified(true);

#if 1 // def __WXDEBUG__
    // Check that all the objects in the selection are also in the main list of shapes
    m_data->CheckSelectionValid();
#endif

    return true;
}

// Find all pieces which are associated with wxPINBOARD_CMD_MOVE states
bool wxPinboardCommand::FindShapesToMove(wxList& list)
{
#if 0
    wxList::compatibility_iterator node = m_states.GetLast();
    while (node)
    {
        wxPinboardCommandState* state = (wxPinboardCommandState*) node->GetData();
        if (state->GetCmd() == wxPINBOARD_CMD_MOVE_SHAPE)
        {
            if (state->GetSavedState()->GetPosition(m_data) != state->GetShapeOnWindow()->GetPosition(m_data))
                list.Append(state->GetShapeOnWindow());
        }
        node = node->GetPrevious();
    }
    return (list.GetCount() > 0);
#endif
    return false;
}

/*
 * wxPinboardCommandState
 */

IMPLEMENT_CLASS(wxPinboardCommandState, wxObject)

bool wxPinboardCommandState::sm_needsRefresh = false;

void wxPinboardCommandState::Init()
{
    m_cmd = 0;
    m_data = NULL;
    m_savedState = NULL;
    m_shapeOnWindow = NULL;
}

void wxPinboardCommandState::Create(const wxString& name, int cmd, wxPinboardShape* savedState, wxPinboardShape* shapeOnWindow)
{
    Init();

    m_name = name;
    m_cmd = cmd;
    m_savedState = savedState;
    m_shapeOnWindow = shapeOnWindow;
#if 0
    m_elementFrom = 0;
    m_elementCount = 0;
#endif
}

void wxPinboardCommandState::Create(const wxString& name, int cmd, const wxRect& rect, wxPinboardShape* shapeOnWindow)
{
    Init();

    m_name = name;
    m_cmd = cmd;
    m_rect = rect;
    m_shapeOnWindow = shapeOnWindow;
}

void wxPinboardCommandState::Create(const wxString& name, int cmd, const wxString& sound, const wxString& reverseSound)
{
    Init();

    m_name = name;
    m_cmd = cmd;
    m_sound = sound;
    m_reverseSound = reverseSound;
#if 0
    m_elementFrom = 0;
    m_elementCount = 0;
#endif
}

void wxPinboardCommandState::Create(const wxString& name, int cmd)
{
    Init();

    m_name = name;
    m_cmd = cmd;
}


wxPinboardCommandState::~wxPinboardCommandState()
{
    if (m_savedState)
        delete m_savedState;
}

bool wxPinboardCommandState::Do()
{
    wxPinboardData* data = (wxPinboardData*) m_data;

    switch (m_cmd)
    {
    case wxPINBOARD_CMD_MOVE_SHAPE:
        {
            wxASSERT( (m_shapeOnWindow != NULL) );
            wxASSERT( (m_data != NULL) );

            wxRect oldRect = m_shapeOnWindow->GetRect();
            m_shapeOnWindow->SetPosition(m_rect.GetPosition());
            m_shapeOnWindow->SetSize(m_rect.GetSize());
            m_rect = oldRect;

            m_shapeOnWindow->SwapPositionInfo(this);

            if (m_shapeOnWindow->GetSize() != m_rect.GetSize())
            {
                m_shapeOnWindow->OnSize(m_shapeOnWindow->GetSize(), false);
            }

            m_data->SetModified(true);

            MustRefresh();

            break;
        }
    case wxPINBOARD_CMD_CHANGE_PROPERTIES:
    case wxPINBOARD_CMD_CHANGE_CONTENT:
        {
            // At this point we have been given a new shape
            // just like the old one but with a changed position.
            // It's now time to apply that change to the
            // shape on the window, saving the old state.
            // NOTE: this is general enough to work with MOST attribute
            // changes!

            wxASSERT( (m_shapeOnWindow != NULL) );
            wxASSERT( (m_savedState != NULL) ); // This is the new shape with changed colour
            wxASSERT( (m_data != NULL) );

            wxSize oldSize = m_shapeOnWindow->GetSize();

            // Save the old state
            wxPinboardShape* tempShape = m_shapeOnWindow->Clone();

            // Apply the saved state to the shape on the pinboard window, by copying.
            m_shapeOnWindow->Assign(* m_savedState);

            // Delete this state now it's been used (m_shapeOnWindow currently holds this state)
            // The saved state shouldn't be the focus object at this point, but
            // do this check just in case.
            if (m_data->GetShapeFocus() == m_savedState)
                m_data->SetShapeFocus(NULL);
            delete m_savedState;
            
            // Remember the previous state
            m_savedState = tempShape;
            m_savedState->MakeActive(false, data->GetPinboardCtrl());
            
            // Need to determine selection by what is in the selection list,
            // rather than what the m_selections member says.
            m_shapeOnWindow->SetSelected((data->GetSelections().Member(m_shapeOnWindow) != 0));
            
            m_data->SetModified(true);

            // Do we need OnSize to be called?
            if (oldSize != m_shapeOnWindow->GetSize())
                m_shapeOnWindow->OnSize(m_shapeOnWindow->GetSize(), false);

            if (m_shapeOnWindow->IsCaptionShown() && m_shapeOnWindow->GetCaptionHeight() == 0)
                m_shapeOnWindow->ShowCaption(true, m_data);

            if (m_cmd == wxPINBOARD_CMD_CHANGE_PROPERTIES)
                m_shapeOnWindow->OnPropertiesChanged(data->GetPinboardCtrl());

            if (m_cmd == wxPINBOARD_CMD_CHANGE_PROPERTIES && m_shapeOnWindow->GetCaption() != m_savedState->GetCaption())
                m_shapeOnWindow->OnCaptionChanged(data->GetPinboardCtrl());

            if (m_cmd == wxPINBOARD_CMD_CHANGE_CONTENT)
                m_shapeOnWindow->OnContentChanged(data->GetPinboardCtrl());

            MustRefresh();

            break;
        }
    case wxPINBOARD_CMD_CUT_SHAPE:
        {
            wxASSERT( m_shapeOnWindow != NULL );
            wxASSERT( m_savedState == NULL );
            if (m_shapeOnWindow->IsSelected() || m_data->GetSelections().Find(m_shapeOnWindow))
                m_data->SelectShape(m_shapeOnWindow, false);

            if (m_data->GetPinboardCtrl()->IsEditing())
                m_data->GetPinboardCtrl()->FinishEditing(m_data->GetPinboardCtrl()->GetEditedShape());

            if (m_data->GetShapeFocus() == m_shapeOnWindow)
                m_data->SetShapeFocus(NULL);

            m_shapeOnWindow->MakeActive(false, m_data->GetPinboardCtrl());

            m_data->GetShapes().GetShapes().DeleteObject(m_shapeOnWindow);

            m_savedState = m_shapeOnWindow;
            m_shapeOnWindow = NULL;
            m_data->SetModified(true);

            MustRefresh();

            break;
        }

    case wxPINBOARD_CMD_NEW_SHAPE:
    case wxPINBOARD_CMD_PASTE_SHAPE:
        {
            wxASSERT( m_shapeOnWindow == NULL );
            wxASSERT( m_savedState != NULL );

            m_data->GetShapes().AddShape(m_savedState, m_data);

            m_shapeOnWindow = m_savedState;
            m_savedState = NULL;

            m_data->SetModified(true);
            if (m_shapeOnWindow->IsCaptionShown() && m_shapeOnWindow->GetCaptionHeight() == 0)
                m_shapeOnWindow->ShowCaption(true, m_data);

            m_shapeOnWindow->MakeActive(true, m_data->GetPinboardCtrl());
            m_shapeOnWindow->Refresh(m_data);

            //GetPinboardCtrl()->EnsureVisible(m_shapeOnWindow, false);
            break;
        }

    case wxPINBOARD_CMD_SOUND:
        {
            if (!m_sound.IsEmpty())
            {
                // wxGetApp().GetSettings().PlaySound(m_sound);
            }
            break;
        }
  }

  return true;
}

bool wxPinboardCommandState::Undo()
{
    //wxPinboardData* data = (wxPinboardData*) m_data;

    switch (m_cmd)
    {
    case wxPINBOARD_CMD_CHANGE_PROPERTIES:
    case wxPINBOARD_CMD_CHANGE_CONTENT:
    case wxPINBOARD_CMD_MOVE_SHAPE:
        {
            // Exactly like the Do case; we're just swapping states.
            Do();
            break;
        }
    case wxPINBOARD_CMD_SOUND:
        {
            if (!m_reverseSound.IsEmpty())
            {
                // wxGetApp().GetSettings().PlaySound(m_reverseSound);
            }
            break;
        }
    case wxPINBOARD_CMD_CUT_SHAPE:
        {
            wxASSERT( m_savedState != NULL );
            wxASSERT( m_shapeOnWindow == NULL );

            if (m_data->GetPinboardCtrl()->IsEditing())
                m_data->GetPinboardCtrl()->FinishEditing(m_data->GetPinboardCtrl()->GetEditedShape());

            m_data->GetShapes().AddShape(m_savedState, m_data);

            m_shapeOnWindow = m_savedState;
            m_savedState = NULL;

            m_shapeOnWindow->MakeActive(true, m_data->GetPinboardCtrl());

            if (m_shapeOnWindow->IsCaptionShown() && m_shapeOnWindow->GetCaptionHeight() == 0)
                m_shapeOnWindow->ShowCaption(true, m_data);

            m_shapeOnWindow->Refresh(m_data);
            m_data->SetModified(true);
            break;
        }
    case wxPINBOARD_CMD_PASTE_SHAPE:
    case wxPINBOARD_CMD_NEW_SHAPE:
        {
            wxASSERT( m_shapeOnWindow != NULL );
            wxASSERT( m_savedState == NULL );
            if (m_shapeOnWindow->IsSelected() || m_data->GetSelections().Find(m_shapeOnWindow))
                m_data->SelectShape(m_shapeOnWindow, false);

            if (m_data->GetPinboardCtrl()->IsEditing())
                m_data->GetPinboardCtrl()->FinishEditing(m_data->GetPinboardCtrl()->GetEditedShape());

            if (m_data->GetShapeFocus() == m_shapeOnWindow)
                m_data->SetShapeFocus(NULL);

            m_data->GetShapes().GetShapes().DeleteObject(m_shapeOnWindow);
            m_shapeOnWindow->MakeActive(false, m_data->GetPinboardCtrl());

            m_savedState = m_shapeOnWindow;
            m_shapeOnWindow = NULL;
            m_savedState->Refresh(m_data, true);
            m_data->SetModified(true);
            break;
        }
  }
  return true;
}

/*
* wxPinboardClipboard
*/

wxPinboardClipboard::wxPinboardClipboard()
{
}

wxPinboardClipboard::wxPinboardClipboard(const wxPinboardClipboard& info):
wxPinboardShapes(info)
{
}

wxPinboardClipboard::~wxPinboardClipboard()
{
}

void wxPinboardClipboard::operator= (const wxPinboardClipboard& info)
{
    SetTimeStamp();

    wxPinboardShapes::operator=(info);
}

bool wxPinboardClipboard::IsEmpty() const
{
    return GetShapes().GetCount() == 0;
}

void wxPinboardClipboard::Empty()
{
    ClearShapes();
}

// Copy selections to clipboard
void wxPinboardClipboard::operator= (const wxPinboardData& data)
{
    Empty();
    
    SetTimeStamp();

    for (wxList::compatibility_iterator node = data.GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxPinboardShape* newShape = shape->Clone();

        GetShapes().Append(newShape);
    }    
}

// Copy the single shape to the clipboard
void wxPinboardClipboard::CopyShape(wxPinboardData* data, wxPinboardShape* shape)
{
    Empty();

    SetTimeStamp();

    GetShapes().Append(shape->Clone());
}

/*
 * Visual properties
 */

void wxPinboardVisualProperties::Init()
{
    m_backgroundStyle = wxPINBOARD_DEFAULT_BACKGROUND_STYLE;
    m_backgroundColour = wxPINBOARD_DEFAULT_BACKGROUND_COLOUR ;

    m_shapeBackgroundStyle = wxPINBOARD_SHAPE_DEFAULT_BACKGROUND_STYLE;
    m_shapeBackgroundColour = wxPINBOARD_SHAPE_DEFAULT_BACKGROUND_COLOUR;
    m_shapeColour = wxPINBOARD_SHAPE_DEFAULT_LABEL_COLOUR;
    m_shapeFont = wxPINBOARD_SHAPE_DEFAULT_LABEL_FONT;
    m_captionFont = wxPINBOARD_SHAPE_DEFAULT_CAPTION_FONT;
    m_shapeSize = wxSize(wxPINBOARD_SHAPE_WIDTH, wxPINBOARD_SHAPE_HEIGHT);
    m_backgroundSize = wxDefaultSize;
    m_focusOutlineColour = wxPINBOARD_FOCUS_OUTLINE_COLOUR;
    m_focusOutlineStyle = wxSOLID;
    m_dragOutlineStyle = wxDOT;

    wxString faceName = m_shapeFont.GetFaceName();
    //wxLogDebug(wxT("Shape face name: %s"), faceName.c_str());

    m_tileBackground = true;
    m_logoImageScale = 1.0;
}

#if 0
// Use defaults if the current filename settings aren't found
void wxPinboardVisualProperties::CheckBitmapFilenames()
{
    if (!m_backgroundBitmapFilename.IsEmpty() && !wxFileExists(m_backgroundBitmapFilename))
        m_backgroundBitmapFilename = wxGetApp().GetSettings().GetBackgroundsFolder() + wxFILE_SEP_PATH + wxPINBOARD_DEFAULT_BACKGROUND_BITMAP;
    if (!m_shapeBackgroundBitmapFilename.IsEmpty() && !wxFileExists(m_shapeBackgroundBitmapFilename))
        m_shapeBackgroundBitmapFilename = wxGetApp().GetSettings().GetBackgroundsFolder() + wxFILE_SEP_PATH + wxPINBOARD_SHAPE_DEFAULT_BACKGROUND_BITMAP;
}
#endif

// Check fonts and initialise them if necessary
void wxPinboardVisualProperties::CheckFonts()
{
    if (!m_shapeFont.Ok())
        m_shapeFont = wxPINBOARD_SHAPE_DEFAULT_LABEL_FONT;
    if (!m_captionFont.Ok())
        m_captionFont = wxPINBOARD_SHAPE_DEFAULT_CAPTION_FONT;
}

void wxPinboardVisualProperties::Copy(const wxPinboardVisualProperties& prop)
{
    m_shapeBackgroundStyle = prop.m_shapeBackgroundStyle;
    m_shapeBackgroundColour = prop.m_shapeBackgroundColour;
    m_shapeBackgroundBitmapFilename = prop.m_shapeBackgroundBitmapFilename;
    m_shapeBackgroundBitmap = prop.m_shapeBackgroundBitmap;

    m_logoBitmap = prop.m_logoBitmap;
    m_logoBitmapFilename = prop.m_logoBitmapFilename;
    m_logoImageBlock = prop.m_logoImageBlock;
    m_logoImageScale = prop.m_logoImageScale;

    m_backgroundStyle = prop.m_backgroundStyle;
    m_backgroundColour = prop.m_backgroundColour;
    m_pageColour = prop.m_pageColour;
    m_backgroundBitmap = prop.m_backgroundBitmap;
    m_backgroundBitmapFilename = prop.m_backgroundBitmapFilename;

    m_backgroundImageBlock = prop.m_backgroundImageBlock;
    m_shapeBackgroundImageBlock = prop.m_shapeBackgroundImageBlock;

    m_shapeColour = prop.m_shapeColour;
    m_shapeFont = prop.m_shapeFont;
    m_captionFont = prop.m_captionFont;
    m_focusOutlineColour = prop.m_focusOutlineColour;
    m_focusOutlineStyle = prop.m_focusOutlineStyle;
    m_dragOutlineStyle = prop.m_dragOutlineStyle;

    m_shapeSize = prop.m_shapeSize;
    m_backgroundSize = prop.m_backgroundSize;
    m_tileBackground = prop.m_tileBackground;
}

bool wxPinboardVisualProperties::operator== (const wxPinboardVisualProperties& prop) const
{
    return (m_shapeBackgroundStyle == prop.m_shapeBackgroundStyle &&
            m_shapeBackgroundColour == prop.m_shapeBackgroundColour &&
            m_shapeBackgroundBitmapFilename == prop.m_shapeBackgroundBitmapFilename &&
            m_backgroundStyle == prop.m_backgroundStyle &&
            m_backgroundColour == prop.m_backgroundColour &&
            m_pageColour == prop.m_pageColour &&
            m_backgroundBitmapFilename == prop.m_backgroundBitmapFilename &&
            m_logoBitmapFilename == prop.m_logoBitmapFilename &&
            m_logoImageScale == prop.m_logoImageScale &&
            m_shapeColour == prop.m_shapeColour &&
            m_shapeFont == prop.m_shapeFont &&
            m_captionFont == prop.m_captionFont &&
            m_shapeSize == prop.m_shapeSize &&
            m_backgroundSize == prop.m_backgroundSize &&
            m_tileBackground == prop.m_tileBackground &&
            m_focusOutlineColour == prop.m_focusOutlineColour &&
            m_focusOutlineStyle == prop.m_focusOutlineStyle &&
            m_dragOutlineStyle == prop.m_dragOutlineStyle
            );
}

bool wxPinboardVisualProperties::LoadBackgroundBitmap(bool force)
{   
    if (force || GetBackgroundStyle() == wxT("Bitmap"))
    {
        bool ok = false;
        if (!m_backgroundBitmapFilename.IsEmpty() && wxFileExists(m_backgroundBitmapFilename))
        {
            wxImage image;
            if (m_backgroundImageBlock.MakeImageBlock(m_backgroundBitmapFilename, wxImageBlock::DetermineImageType(m_backgroundBitmapFilename), image, false))
            {
                if (image.LoadFile(m_backgroundBitmapFilename, (wxBitmapType) wxImageBlock::DetermineImageType(m_backgroundBitmapFilename)))
                {
                    wxBitmap bitmap = wxBitmap(image);
                    if (bitmap.Ok())
                    {
                        SetBackgroundBitmap(bitmap);
                        ok = true;
                    }
                }
            }
        }
        if (!ok)
        {
            SetBackgroundStyle(wxT("Colour"));
        }
        return ok;
    }
    else
        return true;
}

// TODO: consider using wxImageScaler::ResampleBilinear. See what quality is like.

bool wxPinboardVisualProperties::LoadBackgroundFromBlock(bool force)
{
    if (force || GetBackgroundStyle() == wxT("Bitmap"))
    {
        if (m_backgroundImageBlock.GetDataSize() > 0)
        {
            wxImage image;
            if (m_backgroundImageBlock.Load(image))
            {
                if (m_backgroundSize != wxDefaultSize && image.GetWidth() > 0 && image.GetHeight() > 0 &&
                    (m_backgroundSize.x != image.GetWidth() || m_backgroundSize.y != image.GetHeight()))
                {
                    int newX, newY;
                    double scaleFactorX = ((double) (m_backgroundSize.x)) / ((double) image.GetWidth());
                    double scaleFactorY = ((double) (m_backgroundSize.y)) / ((double) image.GetHeight());

                    // Use the smallest scale factor to fit both dimensions
                    if (scaleFactorX < scaleFactorY)
                    {
                        newX = m_backgroundSize.x;
                        newY = int((double(image.GetHeight()) * scaleFactorX) + 0.5);
                    }
                    else
                    {
                        newX = int((double(image.GetWidth()) * scaleFactorY) + 0.5);
                        newY = m_backgroundSize.y;
                    }
                    image.Rescale(newX, newY, wxIMAGE_QUALITY_HIGH);
                }

                wxBitmap bitmap = wxBitmap(image);
                if (bitmap.Ok())
                {
                    SetBackgroundBitmap(bitmap);
                    return true;
                }
            }
        }
        SetBackgroundStyle(wxT("Colour"));
        return false;
    }
    else
        return true;
}

bool wxPinboardVisualProperties::LoadLogoBitmap(bool WXUNUSED(force))
{   
    wxString doubleResolutionFilename;
    if (!m_logoBitmapFilename.IsEmpty())
    {
        doubleResolutionFilename = m_logoBitmapFilename;
        wxString ext = FileUtilities::GetExtension(doubleResolutionFilename);
        FileUtilities::StripExtension(doubleResolutionFilename);
        doubleResolutionFilename << wxT("@2x.") << ext;

        double scale = 1.0;
#if wxCHECK_VERSION(3,0,0) && defined(__WXMAC__)
        if (HiDPI::GetBitmapScale(NULL) > 1.0)
            scale = 2.0;
#else
        scale = HiDPI::GetContentScaleFactorXY(NULL);
        //if (scale != 1.0 && ((scale - 1.0) < 0.25))
        //    scale = 1.0;
#endif

        if (scale > 1.0 && wxFileExists(doubleResolutionFilename))
        {
            wxImage image2;
            // TODO: we load/save image block later, which will defeat this scaling,
            // so we need to save the actual size we intend to use for the logo.
            // OR, save the bitmap scale
            // TODO also: put this code somewhere common so we can apply it generally.
            // Loads file or double-scale file into image block, optionally making a bitmap
            // which may be scaled on Mac.
            // bool LoadHiDPIImageIntoImageBlock(wxImageBlock& imageBlock, const wxString& filename, double& scale, wxBitmap* bitmap);
            if (m_logoImageBlock.MakeImageBlock(doubleResolutionFilename, wxImageBlock::DetermineImageType(doubleResolutionFilename), image2, false))
            {
                if (m_logoImageBlock.Load(image2))
                {
                    m_logoImageScale = scale;

#if wxCHECK_VERSION(3,0,0) && defined(__WXMAC__)
                    SetLogoBitmap(wxBitmap(image2, -1, scale));
                    return true;
#else
                    // Actual scale factor for the image is a combination of the DPI scale
                    // and the scale of our double-sized image (x2). So if our DPI scale is 2,
                    // and we have a double-sized image, we scale by 1, i.e we don't scale.
                    // If our DPI scale factor is 1.5, and we have a 2x image, our actual scale
                    // factor is 1.5 / 2, i.e. 0.75.

                    m_logoImageScale = 2.0; // our logo is double-sized
                    
                    scale = scale / 2.0;
                    if (scale != 1.0)
                        image2.Rescale(int(scale * image2.GetWidth()), int(scale * image2.GetHeight()), wxIMAGE_QUALITY_HIGH);
                    SetLogoBitmap(wxBitmap(image2));
                    return true;
#endif
                }
            }
        }

        m_logoImageScale = 1.0;
        
        if (wxFileExists(m_logoBitmapFilename))
        {
            wxImage image;
            if (m_logoImageBlock.MakeImageBlock(m_logoBitmapFilename, wxImageBlock::DetermineImageType(m_logoBitmapFilename), image, false))
            {
                if (m_logoImageBlock.Load(image))
                {
#ifndef __WXMAC__
                    if (scale > 1.0)
                        image.Rescale(int(scale * image.GetWidth()), int(scale * image.GetHeight()), wxIMAGE_QUALITY_HIGH);
#endif
                    wxBitmap bitmap = wxBitmap(image);
                    if (bitmap.Ok())
                    {
                        SetLogoBitmap(bitmap);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool wxPinboardVisualProperties::LoadLogoFromBlock(bool WXUNUSED(force))
{
    if (m_logoImageBlock.GetDataSize() > 0)
    {
        wxImage image;
        if (m_logoImageBlock.Load(image))
        {
            if (m_logoImageScale > 1.0)
            {
#if wxCHECK_VERSION(3,0,0) && defined(__WXMAC__)
                SetLogoBitmap(wxBitmap(image, -1, m_logoImageScale));
#else
                double scale = HiDPI::GetContentScaleFactorXY(NULL) / m_logoImageScale ;
                if (scale > 1.0)
                    image.Rescale(scale * image.GetWidth(), scale * image.GetHeight(), wxIMAGE_QUALITY_HIGH);
                SetLogoBitmap(wxBitmap(image));
#endif
                return true;
            }
            else
            {
#if !defined(__WXMAC__)
                double scale = HiDPI::GetContentScaleFactorXY(NULL);
                if (scale > 1.0)
                    image.Rescale(scale * image.GetWidth(), scale * image.GetHeight(), wxIMAGE_QUALITY_HIGH);
#endif

                wxBitmap bitmap = wxBitmap(image);
                if (bitmap.Ok())
                {
                    SetLogoBitmap(bitmap);
                    return true;
                }
            }
        }
    }
    return false;
}

bool wxPinboardVisualProperties::LoadShapeBackgroundFromBlock(bool force)
{
    if (force || GetShapeBackgroundStyle() == wxT("Bitmap"))
    {
        if (m_shapeBackgroundImageBlock.GetDataSize() > 0)
        {
            wxImage image;
            if (m_shapeBackgroundImageBlock.Load(image))
            {
                wxBitmap bitmap = wxBitmap(image);
                if (bitmap.Ok())
                {
                    SetShapeBackgroundBitmap(bitmap);
                    return true;
                }
            }
        }
        SetShapeBackgroundStyle(wxT("Colour"));
        return false;
    }
    else
        return true;
}

bool wxPinboardVisualProperties::LoadShapeBackgroundBitmap(bool force)
{   
    if (force || GetShapeBackgroundStyle() == wxT("Bitmap"))
    {
        bool ok = false;
        if (!m_shapeBackgroundBitmapFilename.IsEmpty() && wxFileExists(m_shapeBackgroundBitmapFilename))
        {
            wxImage image;
            if (m_shapeBackgroundImageBlock.MakeImageBlock(m_shapeBackgroundBitmapFilename, wxImageBlock::DetermineImageType(m_shapeBackgroundBitmapFilename), image, false))
            {
                if (image.LoadFile(m_shapeBackgroundBitmapFilename, (wxBitmapType) wxImageBlock::DetermineImageType(m_shapeBackgroundBitmapFilename)))
                {
                    wxBitmap bitmap = wxBitmap(image);
                    if (bitmap.Ok())
                    {
                        SetShapeBackgroundBitmap(bitmap);
                        ok = true;
                    }
                }
            }
        }
        if (!ok)
        {
            SetShapeBackgroundStyle(wxT("Colour"));
        }
        return ok;
    }
    else
        return true;
}

/*!
 * The data object for wxPinboardData
 */

const wxChar *wxPinboardDataObject::ms_pinboardFormatId = wxT("wxPinboard");

wxPinboardDataObject::wxPinboardDataObject(wxPinboardData* pinboardData)
{
    m_pinboardData = pinboardData;

    // this string should uniquely identify our format, but is otherwise
    // arbitrary
    m_formatPinboard.SetId(GetPinboardFormatId());

    SetFormat(m_formatPinboard);
}

wxPinboardDataObject::~wxPinboardDataObject()
{
    delete m_pinboardData;
}

// after a call to this function, the data is owned by the caller and it
// is responsible for deleting it!
wxPinboardData* wxPinboardDataObject::GetPinboardData()
{
    wxPinboardData* data = m_pinboardData;
    m_pinboardData = NULL;

    return data;
}

wxDataFormat wxPinboardDataObject::GetPreferredFormat(Direction WXUNUSED(dir)) const
{
    return m_formatPinboard;
}

size_t wxPinboardDataObject::GetDataSize() const
{
    if (!m_pinboardData)
        return 0;

    wxMemoryOutputStream stream;
    wxDataOutputStream dataStream(stream);
    m_pinboardData->Write(stream, dataStream, wxEmptyString);

    return stream.GetLength();
}

bool wxPinboardDataObject::GetDataHere(void *pBuf) const
{
    if (!pBuf || !m_pinboardData)
        return false;

    wxMemoryOutputStream stream;
    wxDataOutputStream dataStream(stream);
    m_pinboardData->Write(stream, dataStream, wxEmptyString);

    stream.CopyTo((char*) pBuf, stream.GetLength());

    return true;
}

bool wxPinboardDataObject::SetData(size_t len, const void *buf)
{
    wxDELETE(m_pinboardData);

    m_pinboardData = new wxPinboardData;
    wxMemoryInputStream stream(buf, len);

    wxDataInputStreamEx dataStream(stream);
    if (!m_pinboardData->Read(stream, dataStream, wxEmptyString))
    {
        wxDELETE(m_pinboardData);
        return false;
    }
    else
        return true;
}
