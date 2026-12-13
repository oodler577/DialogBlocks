/////////////////////////////////////////////////////////////////////////////
// Name:        sourcefile.h
// Purpose:     Source code manipulator
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-23
// RCS-ID:      $Id: sourcefile.h,v 1.6 2007/07/12 01:04:42 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_SOURCEFILE_H_
#define _WB_SOURCEFILE_H_

#include "wx/textfile.h"

class pmProject;

#define wbSOURCEFILE_REPLACE_TABS   1

/*!
 * wbSourceFile
 */

class pmProject;
class wbSourceFile: public wxObject
{
public:
// Constructors and destructors

    /// Constructor.
    wbSourceFile( pmProject* project, const wxString& filename, const wxString& encoding = wxEmptyString, long style = wbSOURCEFILE_REPLACE_TABS);

    wbSourceFile();

// Operations

    /// Create a new file.
    bool Create();

    /// Read the file from disk
    bool Read(const wxString& encoding = wxEmptyString);

    /// Write the file to disk
    bool Write(pmProject* project, const wxString& encoding = wxEmptyString, bool checkContentEquality = false);

    /// Does the file exist?
    bool Exists() const;

    /// Find the beginning and end of a section (name is appended to beginComment/endComment)
    bool FindSection(const wxString& name, int& sectionStart, int& sectionEnd);

    /// Replace a section. The specified start and end are the line numbers
    /// of the start and end comment lines.
    bool ReplaceSection(const wxString& replaceWith, int sectionStart, int sectionEnd);

    /// Find the line containing the given text.
    bool FindTextInSource(const wxString& text, int& line, int fromLine = 0);

    /// Replace text in a single line.
    bool ReplaceLine(const wxString& targetText, const wxString& replaceWith, int linePosition);

    /// Replace all occurrences of targetText with replaceWith.
    bool ReplaceText(const wxString& targetText, const wxString& replaceWith);

    /// Insert a marked section. sectionName will be appended to the
    /// section markers.
    /// If the section already exists, the text will replace that which
    /// is already in the section.
    /// insertAt is an optional position to use if there is no existing
    /// section; if -1, the text will be appended.
    bool InsertSection(const wxString& sectionName, const wxString& text, bool appendIfNotFound = FALSE, int insertAt = -1);

    /// Delete lines from 'from' to 'to'
    bool DeleteLines(size_t from, size_t to);

// Helpers

    /// Returns the full section name by appending the marker
    /// to the name.
    wxString GetFullBeginSectionName(const wxString& name) const;

    /// Returns the full section name by appending the marker
    /// to the name.
    wxString GetFullEndSectionName(const wxString& name) const;

    /// Splits the given newline-terminated text into lines
    /// and inserts at the given point.
    bool AppendAsLines(const wxString& text, int insertAt = -1);

// C++-specific helpers

    /// Find the location of the specified member function in a .cpp file.
    bool FindMemberFunction(const wxString& className, const wxString& functionName, int& line);

    /// Rename the specified member function
    bool RenameMemberFunction(const wxString& className, const wxString& oldFunctionName,
        const wxString& newFunctionName);

    /// Rename all member functions to reflect a class name change
    bool RenameMemberFunctionsForClass(const wxString& oldClassName, const wxString& newClassName);

    /// Find the start and end of the specified member function in a .cpp file,
    /// including preceding comment if there is one.
    bool FindEntireMemberFunction(const wxString& functionName, int& startLine, int& endLine);

    /// Find the location of the specified member function in a .h file.
    bool FindMemberFunctionInDeclaration(const wxString& className, const wxString& returnType, const wxString& functionName, int& line);

// Accessors

    /// Set the comment markers
    void SetCommentMarkers(const wxString& beginComment, const wxString& endComment);

    /// Set the filename
    void SetFilename(const wxString& filename) { m_filename = filename; }

    /// Get the filename
    wxString GetFilename() const { return m_filename ; }

    /// Gets the number of lines
    size_t GetLineCount() const { return m_textFile.GetLineCount(); }

    /// Gets the line text
    const wxString& GetLine(size_t i) const { return m_textFile.GetLine(i); }

    /// Sets the line text
    void SetLine(size_t i, const wxString& line) { m_textFile[i] = line; }

    /// Gets the text between the two lines
    wxString GetText(size_t from, size_t to) const ;

    /// Gets all the text between the two lines
    wxString GetAllText() const ;

    /// Sets/gets the project
    void SetProject(pmProject* project) { m_project = project; }
    pmProject* GetProject() const { return m_project; }

    /// Set/gets the encoding
    void SetEncoding(const wxString& encoding) { m_encoding = encoding; }
    const wxString& GetEncoding() const { return m_encoding; }

    /// Sets the style
    void SetStyle(long style) { m_style = style; }
    long GetStyle() const { return m_style; }

    /// Is the style present?
    bool HasStyle(long s) { return (m_style & s) != 0; }

private:
    wxTextFileType GeneratedLineType() const;

    wxTextFile  m_textFile;
    wxString    m_encoding;
    wxString    m_filename;
    wxString    m_beginCommentMarker;
    wxString    m_endCommentMarker;
    pmProject*  m_project;
    long        m_style;
};

#define wbDEFAULT_SOURCE_BEGIN_MARKER  _T("///@begin")
#define wbDEFAULT_SOURCE_END_MARKER  _T("///@end")

#endif
    // _WB_SOURCEFILE_H_

