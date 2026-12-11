/////////////////////////////////////////////////////////////////////////////
// Name:        pmfolder.h
// Purpose:     Folder note document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmfolder.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMFOLDER_H_
#define _PM_PMFOLDER_H_

// #include "guide/pmtextnote.h"

/*!
 * Represents a folder. Any document can be a folder,
 * but it's helpful to have it as a distinct type.
 */

class pmFolderDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmFolderDocument)

public:
 
    pmFolderDocument(const wxString& name = wxEmptyString);
    ~pmFolderDocument();

    // Init the document
    virtual bool CreateNewDocument();

    /// Clone the document.
    virtual pmDocument* Clone() ;

    virtual bool IsFolder() { return TRUE; }

    // Don't use file name for a folder with text...
    virtual bool UseFileNameAsTitle() { return FALSE; }

    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_FOLDER_ICON_ID); }

    /// Generates the heading using the note name
    virtual bool GenerateHTMLHeading(wxTextOutputStream& stream);

    /// Generates the body
    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);
protected:
};

#if 0

/*!
 * pmFolderView represents a folder view.
 */

class pmFolderView: public pmTextNoteView
{
DECLARE_DYNAMIC_CLASS(pmFolderView)
public:
   pmFolderView();
   ~pmFolderView();

protected:

DECLARE_EVENT_TABLE()
};
#endif

#endif
    // _PM_PMFOLDER_H_

