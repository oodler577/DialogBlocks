/////////////////////////////////////////////////////////////////////////////
// Name:        pxfolder.h
// Purpose:     Folder note document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxfolder.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMFOLDER_H_
#define _PM_PMFOLDER_H_

/*!
 * Represents a folder. Any document can be a folder,
 * but it's helpful to have it as a distinct type.
 */

class pxFolderDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxFolderDocument)

public:
 
    pxFolderDocument(const wxString& name = wxEmptyString);
    ~pxFolderDocument();

    /// Clone the document.
    virtual pxDocument* Clone(pxProject* project) ;

    virtual bool IsFolder() const { return true; }

    virtual bool ShouldSave() const { return false; }

    // Don't use file name for a folder with text...
    virtual bool UseFileNameAsTitle() { return false; }

    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_FOLDER_ICON_ID); }

    /// Generates the heading using the note name
    virtual bool GenerateHTMLHeading(wxTextOutputStream& stream);

    /// Generates the body
    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = false);
protected:
};

#endif
    // _PM_PMFOLDER_H_

