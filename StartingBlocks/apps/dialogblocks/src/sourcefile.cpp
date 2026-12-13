/////////////////////////////////////////////////////////////////////////////
// Name:        sourcefile.cpp
// Purpose:     Source code manipulator
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-23
// RCS-ID:      $Id: sourcefile.cpp,v 1.13 2007/08/17 23:23:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/log.h"

#include "symbols.h"
#include "sourcefile.h"
#include "wbutils.h"
#include "dialogblocks.h"

#if wbUSE_CUSTOM_COMMANDS
#include "wbcustomcommand.h"
#endif

#include "guide/pmdocview.h"
#include "guide/pmproject.h"
#include "guide/pmprojman.h"
#include "guide/pmproject.h"


/*!
 * wbSourceFile
 */

/// Constructor.
wbSourceFile::wbSourceFile( pmProject* project, const wxString& filename, const wxString& encoding, long style )
{
    m_style = style;
    m_encoding = encoding;
    m_filename = filename;
    m_beginCommentMarker = wbDEFAULT_SOURCE_BEGIN_MARKER ;
    m_endCommentMarker = wbDEFAULT_SOURCE_END_MARKER;
    m_project = project;
}

/// We'll set the text explicitly if using this one
wbSourceFile::wbSourceFile()
{
    m_style = wbSOURCEFILE_REPLACE_TABS;
    m_beginCommentMarker = wbDEFAULT_SOURCE_BEGIN_MARKER ;
    m_endCommentMarker = wbDEFAULT_SOURCE_END_MARKER;
    m_project = NULL;
}

/// Read the file from disk
bool wbSourceFile::Read(const wxString& encoding)
{
    wxString enc = encoding;
    if (enc.IsEmpty())
        enc = m_encoding;

    if (enc.IsEmpty() || enc == wxT("<System>"))
        return m_textFile.Open(m_filename);
    else
    {
        // TODO: how do we open this in ANSI mode?
        wxCSConv conv(enc);
        return m_textFile.Open(m_filename, conv);
    }
}

/// Create a new file.
bool wbSourceFile::Create()
{
    return m_textFile.Create(m_filename);
}

/// Write the file to disk
bool wbSourceFile::Write(pmProject* project, const wxString& encoding, bool checkContentEquality)
{
#if wbUSE_CUSTOM_COMMANDS
    wxLogNull log;
    if (!wbGetIgnoreReadOnly() && wbIsReadOnly(m_filename))
    {
        wbCustomCommandParameters params;
        params.m_eventId = wxT("write-to-readonly-file");
        
        if (project)
        {
            params.m_fullProjectPath = project->GetFilename();
            params.m_projectDir = project->GetProjectFolder();
            params.m_projectName = wxFileNameFromPath(project->GetFilename());
        }
        
        params.m_filename = m_filename;
        
        wxGetApp().GetCustomCommandDefinitions().ProcessEvent(params);
    }
#endif

    if (!wbGetIgnoreReadOnly() && wbIsReadOnly(m_filename))
        return false;

    wxString enc = encoding;
    if (enc.IsEmpty())
        enc = m_encoding;

    if (checkContentEquality && wxFileExists(m_filename))
    {
        wxTextFile existingFile;
        bool existingFileOk = false;
        if (enc.IsEmpty())
            existingFileOk = existingFile.Open(m_filename);
        else
        {
            wxCSConv conv(enc);
            existingFileOk = existingFile.Open(m_filename, conv);
        }

        if (existingFileOk)
        {
            bool different = false;
            if (existingFile.GetLineCount() == m_textFile.GetLineCount())
            {
                size_t i;
                for (i = 0; i < existingFile.GetLineCount(); i++)
                {
                    if (existingFile.GetLine(i) != m_textFile.GetLine(i))
                    {
                        different = true;
                        break;
                    }
                }

                if (!different)
                {
                    // No need to save - the content is identical
                    return true;
                }
            }
        }
    }

    // Preserve the original line breaks around user-authored content.
    // Newly inserted lines use the project setting.
    if (enc.IsEmpty() || enc == wxT("<System>"))
        return m_textFile.Write(wxTextFileType_None);

    wxCSConv conv(enc);
    return m_textFile.Write(wxTextFileType_None, conv);
}

/// Does the file exist?
bool wbSourceFile::Exists() const
{
    return m_textFile.Exists();
}

/// Find the beginning and end of a section (name is appended to beginComment/endComment)
bool wbSourceFile::FindSection(const wxString& name, int& sectionStart, int& sectionEnd)
{
    wxString beginName(GetFullBeginSectionName(name));
    wxString endName(GetFullEndSectionName(name));

    int beginLine = -1;
    int endLine = -1;

    int i = 0;
    while (i < (int) m_textFile.GetLineCount())
    {
        wxString line(m_textFile.GetLine(i));
        line.Trim(TRUE); line.Trim(FALSE);

        if (line == beginName)
        {
            beginLine = i;
            break;
        }
        else
            i ++;
    }
    if (i == (int) m_textFile.GetLineCount())
        return FALSE;

    while (i < (int) m_textFile.GetLineCount())
    {
        wxString line(m_textFile.GetLine(i));
        line.Trim(TRUE); line.Trim(FALSE);

        if (line == endName)
        {
            endLine = i;
            break;
        }
        else
            i ++;
    }
    sectionStart = beginLine;
    sectionEnd = endLine;

    bool found;

    if ((beginLine != -1) && (endLine != -1))
        found = TRUE;
    else
        found = FALSE;
    return found;
}

/// Replace a section. The specified start and end are the line numbers
/// of the start and end comment lines.
bool wbSourceFile::ReplaceSection(const wxString& replaceWith, int sectionStart, int sectionEnd)
{
    wxASSERT( sectionEnd > sectionStart );
    
    wxASSERT (sectionEnd < (int) m_textFile.GetLineCount() && sectionStart < (int) m_textFile.GetLineCount());

    int insertAt = sectionStart+1;
    int toDelete = sectionEnd - (sectionStart+1);

    int i;
    for (i = 0; i < toDelete; i++)
        m_textFile.RemoveLine(insertAt);

    AppendAsLines(replaceWith, insertAt);

    return TRUE;

}

/// Find the line containing the given text.
bool wbSourceFile::FindTextInSource(const wxString& text, int& line, int fromLine)
{
    int i = 0;
    for (i = fromLine; i < (int) m_textFile.GetLineCount(); i++)
    {
        wxString strLine(m_textFile.GetLine(i));
        if (strLine.Find(text) > -1 || strLine.Matches(text))
        {
            line = i;
            return TRUE;
        }
    }
    return FALSE;
}

/// Replace all occurrences of targetText with replaceWith.
bool wbSourceFile::ReplaceText(const wxString& targetText, const wxString& replaceWith)
{
    int i = 0;
    int replacementCount = 0;
    for (i = 0; i < (int) m_textFile.GetLineCount(); i++)
    {
        wxString line(m_textFile.GetLine(i));
        int c = line.Replace(targetText, replaceWith);
        if (c > 0)
            m_textFile.GetLine(i) = line;
        replacementCount += c;
    }
    return (replacementCount > 0);
}

/// Replace text in a single line.
bool wbSourceFile::ReplaceLine(const wxString& targetText, const wxString& replaceWith, int linePosition)
{
    wxString line(m_textFile.GetLine(linePosition));
    int c = line.Replace(targetText, replaceWith);
    if (c > 0)
        m_textFile.GetLine(linePosition) = line;
    return (c > 0);
}


/// Insert a marked section. sectionName will be appended to the
/// section markers.
/// If the section already exists, the text will replace that which
/// is already in the section.
bool wbSourceFile::InsertSection(const wxString& sectionName, const wxString& text, bool appendIfNotFound, int insertAt)
{
    wxString beginName(GetFullBeginSectionName(sectionName));
    wxString endName(GetFullEndSectionName(sectionName));

    int startSection = -1;
    int endSection = -1;

    wxString text1(text);
    if (HasStyle(wbSOURCEFILE_REPLACE_TABS) && GetProject())
        wbReplaceTabs(text1, GetProject());

    bool found = FindSection(sectionName, startSection, endSection);

    if (found)
    {
        return ReplaceSection(text1, startSection, endSection);
    }
    else if (appendIfNotFound)
    {
        if (insertAt == -1)
        {
            AppendAsLines(beginName, -1);
            AppendAsLines(text1, -1);
            AppendAsLines(endName, -1);
        }
        else
        {
            m_textFile.InsertLine(beginName, insertAt, GeneratedLineType());
            
            int originalNoLines = m_textFile.GetLineCount();
            AppendAsLines(text1, insertAt + 1);
            int newNoLines = m_textFile.GetLineCount();
            
            m_textFile.InsertLine(endName, insertAt + 1 + (newNoLines - originalNoLines),
                                  GeneratedLineType());
        }
        return TRUE;
    }
    else
    {
        wxString msg;
        msg.Printf(_("Section not found: %s"), (const wxChar*) sectionName);
        wxLogDebug(msg);
        return FALSE;
    }
    return FALSE;
}

/// Find the location of the specified member function in a .cpp file.
bool wbSourceFile::FindMemberFunction(const wxString& className, const wxString& functionName, int& line)
{
    wxString searchFor(className + wxT("::") + functionName);
    return FindTextInSource(searchFor, line);
}

/// Rename the specified member function
bool wbSourceFile::RenameMemberFunction(const wxString& className, const wxString& oldFunctionName,
                                        const wxString& newFunctionName)
{
    wxString searchFor(className + wxT("::") + oldFunctionName);
    wxString replaceWith(className + wxT("::") + newFunctionName);
    int line = -1;
    if (FindTextInSource(searchFor, line))
    {
        int count = m_textFile[line].Replace(searchFor, replaceWith);
        return (count > 0);
    }
    else
        return FALSE;
}

/// Rename all member functions to reflect a class name change
bool wbSourceFile::RenameMemberFunctionsForClass(const wxString& oldClassName, const wxString& newClassName)
{
    wxString searchFor(oldClassName + wxT("::"));
    wxString replaceWith(newClassName + wxT("::"));
    return ReplaceText(searchFor, replaceWith);
}

/// Find the start and end of the specified member function in a .cpp file,
/// including preceding comment if there is one.
bool wbSourceFile::FindEntireMemberFunction(const wxString& functionName, int& startLine, int& endLine)
{
    wxString toSearch = wxT("void ") + functionName + wxT("(");

    if (!FindTextInSource(toSearch, startLine))
        return FALSE;

    // Save the position of the start of the function block.
    int functionStart = startLine + 1;

    int beforeComment = startLine - 1;
    bool keepGoing = TRUE;

    while (beforeComment >= 0 && keepGoing)
    {
        wxString text = m_textFile[beforeComment];
        if (text.IsEmpty())
        {
            // Keep going
            beforeComment --;
        }
        else if (text.Find(wxT("*/")) > -1)
        {
            // End of comment -- try to find start.
            if (text.Find(wxT("/*")) > -1)
            {
                keepGoing = FALSE;
                startLine = beforeComment;
            }
            else
            {
                beforeComment --;
                while (beforeComment >= 0 && keepGoing)
                {
                    text = m_textFile[beforeComment];
                    if (text.Find(wxT("/*")) > -1)
                    {
                        keepGoing = FALSE;
                        startLine = beforeComment;
                    }
                    else
                    {
                        // Eat comment
                        beforeComment --;
                    }
                }
            }
        }
        else if (text.Find(wxT("}")) > -1)
        {
            // Found a previous function and no comment
            startLine = beforeComment + 1;
            keepGoing = false;
        }
        else
        {
            beforeComment --;
        }
    }

    // Now try to find the end of the function
    endLine = functionStart;

    keepGoing = TRUE;

    int braceLevel = 0;
    int maxBraces = 0;

    bool found = false;
    while ((size_t) endLine < m_textFile.GetLineCount() && keepGoing)
    {
        wxString text = m_textFile[endLine];

        int startBraceCount = text.Freq(wxT('{'));
        int endBraceCount = text.Freq(wxT('}'));

        maxBraces += (startBraceCount + endBraceCount);
        braceLevel += (startBraceCount - endBraceCount);

        if (maxBraces > 0 && braceLevel == 0)
        {
            found = true;
            keepGoing = FALSE;
        }
        else
        {
            endLine ++;
        }
    }
    if ((size_t) endLine >= m_textFile.GetLineCount())
        endLine = m_textFile.GetLineCount() - 1;

    return found;
}

/// Find the location of the specified member function in a .h file.
bool wbSourceFile::FindMemberFunctionInDeclaration(const wxString& className, const wxString& returnType, const wxString& functionName, int& line)
{
    wxString classSignature = wxT("*class*") + className + wxT(":*");
    int classStart = -1;
    if (!FindTextInSource(classSignature, classStart))
        return false;

    // Find the line at the end of the class
    int classEnd = -1;

    int i;
    for (i = classStart+1; i < (int) GetLineCount(); i++)
    {
        const wxString& line = GetLine(i);
        if (line.Matches(wxT("};*")) || line.Matches(wxT("*class*:*")))
        {
            classEnd = i;
            break;
        }
    }
    if (classEnd == -1)
        classEnd = ((int) GetLineCount()) - 1;

    wxString matchString(wxT("*") + returnType + wxT("*") + functionName + wxT("*(*"));
    for (i = classStart; i < classEnd; i++)
    {
        if (GetLine(i).Matches(matchString))
        {
            line = i;
            return true;
        }
    }

    return false;
}


/// Set the comment markers
void wbSourceFile::SetCommentMarkers(const wxString& beginComment, const wxString& endComment)
{
    m_beginCommentMarker = beginComment;
    m_endCommentMarker = endComment;
}

/// Returns the full section name by appending the marker
/// to the name.
wxString wbSourceFile::GetFullBeginSectionName(const wxString& name) const
{
    return m_beginCommentMarker + wxT(" ") + name;
}

/// Returns the full section name by appending the marker
/// to the name.
wxString wbSourceFile::GetFullEndSectionName(const wxString& name) const
{
    return m_endCommentMarker + wxT(" ") + name;
}

wxTextFileType wbSourceFile::GeneratedLineType() const
{
    return wbResolveTextFileType(wbGetTextFileType(GetProject())) == wbTextFileType_Windows
        ? wxTextFileType_Dos : wxTextFileType_Unix;
}

/// Splits the given newline-terminated text into lines
/// and inserts at the given point.
bool wbSourceFile::AppendAsLines(const wxString& text, int insertAt)
{
    int currentInsertionPos = insertAt;

    wxString text1(text);
    if (HasStyle(wbSOURCEFILE_REPLACE_TABS) && GetProject())
        wbReplaceTabs(text1, GetProject());
    text1.Replace(wxT("\r"), wxEmptyString);
    const wxTextFileType lineType = GeneratedLineType();
    size_t lineCount = m_textFile.GetLineCount();
    if (insertAt == -1 && !text1.IsEmpty() && lineCount &&
        m_textFile.GetLineType(lineCount - 1) == wxTextFileType_None)
    {
        // Add a separator if the generator inserts code after a final
        // user line that had no terminator.
        wxString lastLine = m_textFile.GetLine(lineCount - 1);
        m_textFile.RemoveLine(lineCount - 1);
        m_textFile.AddLine(lastLine, lineType);
    }

    while (!text1.IsEmpty())
    {
        int pos = text1.Find(wxT('\n'));
        if (pos != wxNOT_FOUND)
        {
            wxString line(text1.Left(pos));
            text1 = text1.Mid(pos+1);
            if (insertAt == -1)
                m_textFile.AddLine(line, lineType);
            else
            {
                m_textFile.InsertLine(line, currentInsertionPos, lineType);
                currentInsertionPos ++;
            }
        }
        else
        {
            if (insertAt == -1)
                m_textFile.AddLine(text1, lineType);
            else
                m_textFile.InsertLine(text1, currentInsertionPos, lineType);
            text1 = wxEmptyString;

        }
    }
    return TRUE;
}

/// Gets the text between the two lines
wxString wbSourceFile::GetText(size_t from, size_t to) const
{
    wxString text;
    size_t i;
    for (i = from; i <= to; i++)
    {
        wxString line = GetLine(i);
        text += line;
        text += wxT("\n");
    }
    return text;
}

/// Gets all the text between the two lines
wxString wbSourceFile::GetAllText() const
{
    return GetText(0, GetLineCount() - 1);
}

/// Delete lines from 'from' to 'to'
bool wbSourceFile::DeleteLines(size_t from, size_t to)
{
    int toDelete = (to - from) + 1;

    int i;
    for (i = 0; i < toDelete; i++)
        m_textFile.RemoveLine(from);
    return TRUE;
}


