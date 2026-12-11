/////////////////////////////////////////////////////////////////////////////
// Name:        wbtools.h
// Purpose:     Stores tool definitions
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-01
// RCS-ID:      $Id: wbtools.h,v 1.1 2005/12/01 05:06:59 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBTOOLS_H_
#define _WB_WBTOOLS_H_

#ifdef __GNUG__
    #pragma interface "wbtools.cpp"
#endif

//----------------------------------------------------------------------------
// wbTool
//----------------------------------------------------------------------------

class wbTool: public wxObject
{
public:
    // constructors and destructors
    wbTool( ) ;

    wxString MakeHtml();
    bool Launch(wxWindow* parentWindow);
    void AllocateId();

    wxString    m_title;
    wxString    m_description;
    wxString    m_location;
    wxString    m_smallIconLocation;
    wxString    m_largeIconLocation;
    bool        m_showInToolPage;
    bool        m_showInToolBar;
    long        m_menuId;
};

// Database of tools.
class WXDLLEXPORT wxOutputStream;
class WXDLLEXPORT wxDataOutputStream;

class wbToolsDB: public wxObject
{
public:
    // constructors and destructors
    wbToolsDB() {};

    ~wbToolsDB() { Clear(); }

    void Clear();
    bool Read(const wxString& filename);
    bool Write(const wxString& filename);
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);
    bool Load();
    bool Save();

    int GetCount() const { return m_tools.GetCount(); }
    wbTool* GetTool(int i);
    wbTool* GetTool(const wxString& title);
    wbTool* GetToolById(long id);
    void AddTool(wbTool* tool) { m_tools.Append(tool); }
    void RemoveTool(wbTool* tool) { m_tools.DeleteObject(tool); }

    wxString MakeHtml();

    wxList  m_tools;
};


#endif
    // _WB_WBTOOLS_H_

