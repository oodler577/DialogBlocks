/////////////////////////////////////////////////////////////////////////////
// Name:        pmutils.cpp
// Purpose:     Misc utilities
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmutils.cpp,v 1.17 2007/12/21 08:40:49 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/splitter.h"
#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/variant.h"
#include "wx/mimetype.h"
#include "wx/cshelp.h"
#include "wx/config.h"
#include "wx/filename.h"
#include "wx/filesys.h"
#include "wx/tokenzr.h"

#include "guide/pmutils.h"
#include "guide/pmmodule.h"

#include "uiutils/uitheme.h"
#include "uiutils/uiutils.h"

#ifdef __WXMSW__
#include "wx/msw/uxtheme.h"
#include <windows.h>
#include <wininet.h>
#include <DbgHelp.h>
#include "wx/msw/winundef.h"

// For access
#include <io.h>
#endif

#ifdef __UNIX__
// For access
#include <unistd.h>
#include  <sys/stat.h>
#endif

// Returns the image type, or -1, determined from the extension.
int pmDetermineImageType(const wxString& filename)
{
    wxString path, name, ext;

    wxFileName::SplitPath(filename, & path, & name, & ext);

    ext.MakeLower();
    if (ext == _T("jpg") || ext == _T("jpeg"))
        return wxBITMAP_TYPE_JPEG;
    else if (ext == _T("gif"))
        return wxBITMAP_TYPE_GIF;
    else if (ext == _T("bmp"))
        return wxBITMAP_TYPE_BMP;
    else if (ext == _T("png"))
        return wxBITMAP_TYPE_PNG;
    else if (ext == _T("xpm"))
        return wxBITMAP_TYPE_XPM;
    else if (ext == _T("pcx"))
        return wxBITMAP_TYPE_PCX;
    else if (ext == _T("tif") || ext == _T("tiff"))
        return wxBITMAP_TYPE_TIF;
#if 1 // def __WXMSW__
    else if (ext == wxT("ico"))
        return wxBITMAP_TYPE_ICO;
#endif
    else if (ext == _T("xbm"))
        return wxBITMAP_TYPE_XBM;
    else
        return -1;
}

// Returns the appropriate image extension
wxString pmDetermineImageExtension(int imageType)
{
    wxString ext;
    switch (imageType)
    {
    case wxBITMAP_TYPE_JPEG:
        ext = wxT("jpg");
        break;
    case wxBITMAP_TYPE_PNG:
        ext = wxT("png");
        break;
    case wxBITMAP_TYPE_TIF:
        ext = wxT("tif");
        break;
    case wxBITMAP_TYPE_PCX:
        ext = wxT("pcx");
        break;
    case wxBITMAP_TYPE_BMP:
        ext = wxT("bmp");
        break;
    case wxBITMAP_TYPE_GIF:
        ext = wxT("gif");
        break;
    case wxBITMAP_TYPE_XPM:
        ext = wxT("xpm");
        break;
    default:
        break;
    }
    return ext;
}

void pmDrawSunkenRect(wxDC& dc, const wxRect& rect)
{
    // Draw a 3D sunken effect

    wxPen mediumShadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxPENSTYLE_SOLID);
    wxPen darkShadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DDKSHADOW), 1, wxPENSTYLE_SOLID);
    wxPen shadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DLIGHT), 1, wxPENSTYLE_SOLID);
    wxPen lightShadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DHILIGHT), 1, wxPENSTYLE_SOLID);

    dc.SetPen(mediumShadowPen);
    dc.DrawLine(rect.GetX(), rect.GetY(),
        rect.GetX(), rect.GetBottom());
    dc.DrawLine(rect.GetX(), rect.GetY(),
        rect.GetRight(), rect.GetY());

    dc.SetPen(darkShadowPen);
    dc.DrawLine(rect.GetX()+1, rect.GetY()+1,
        rect.GetX()+1, rect.GetBottom()-1);
    dc.DrawLine(rect.GetX()+1, rect.GetY()+1,
        rect.GetRight()-1, rect.GetY()+1);

    dc.SetPen(lightShadowPen);
    dc.DrawLine(rect.GetX(), rect.GetBottom(),
        rect.GetRight()+1, rect.GetBottom());
    dc.DrawLine(rect.GetRight(), rect.GetY(),
        rect.GetRight(), rect.GetBottom()+1);

    dc.SetPen(shadowPen);
    dc.DrawLine(rect.GetX()+1, rect.GetBottom()-1,
        rect.GetRight()-1, rect.GetBottom()-1);
    dc.DrawLine(rect.GetRight()-1, rect.GetY()+1,
        rect.GetRight()-1, rect.GetBottom());
}

// Returns the string between start and end tags if found,
// setting 'str' to the remaining part.
wxString pmFindTag(wxString& str, const wxString& tag)
{
    wxString retString(wxEmptyString);

    wxString startTag(tag);
    wxString endTag(tag);

    startTag = wxString(_T("<")) + startTag;
    endTag = wxString(_T("</")) + endTag + wxString(_T(">"));

    bool isNormalTag = TRUE; // True if e.g. <P>...</P> else is e.g. <META ... >

    int first = pmStringFindInsens(str, startTag);

    if (first != -1)
    {
        wxString str1 = str.Mid(first + startTag.Length());
        if (str1.GetChar(0) == _T('>'))
        {
            isNormalTag = TRUE;
            str1 = str1.Mid(1);
        }
        else
        {
            isNormalTag = FALSE;
            if (str1.GetChar(0) == _T(' '))
                str1 = str1.Mid(1);
        }

        int last;
        if (isNormalTag)
        {
            last = pmStringFindInsens(str1, endTag);
        }
        else
        {
            last = str1.Find(_T('>'));
        }

        if (last != -1)
        {
            retString = str1.Left(last);
            if (isNormalTag)
                str = str1.Mid(last + endTag.Length());
            else
                str = str1.Mid(last + 1);

            // Do some white-space trimming
            retString.Trim(FALSE);
            retString.Trim(TRUE);

            while (retString.GetChar(0) == _T('\r') || retString.GetChar(0) == _T('\n'))
                retString = retString.Mid(1);
            while (retString.GetChar(retString.Length()-1) == _T('\r') || retString.GetChar(retString.Length()-1) == _T('\n'))
                retString = retString.Left(retString.Length() - 1);
            
            return retString;
        }
    }
    return retString;
}    

// Returns the attribute value contained in the tag.
bool pmFindTagAttributeValue(const wxString& tag, const wxString& attributeName,
                             wxString& attributeValue)
{
    wxString tag1(tag);

    int pos = pmStringFindInsens(tag1, attributeName);

    if (pos != -1)
    {
        tag1 = tag1.Mid(pos+attributeName.Length());
        tag1.Trim();
        if (tag1.GetChar(0) == _T('='))
        {
            tag1 = tag1.Mid(1);
            tag1.Trim();
            if (tag1.GetChar(0) == _T('"'))
            {
                // Between quotes
                tag1 = tag1.Mid(1);
                pos = tag1.Find(_T('"'));
                attributeValue = tag1.Left(pos);
                return TRUE;
            }
            else
            {
                // Until next space
                pos = tag1.Find(_T(' '));
                attributeValue = tag1.Left(pos);
                return TRUE;
            }
        }
    }
    attributeValue = wxEmptyString;
    return FALSE;
}

// Takes an entire page of HTML, and returns the tag
// that contains a matching attribute/value pair, e.g. Name="description"
wxString pmFindMatchingTag(wxString& htmlStr, const wxString& tag, const wxString& attributeName,
                             const wxString& attributeValue)
{
    wxString tagBody(wxEmptyString);
    do
    {
        tagBody = pmFindTag(htmlStr, tag);
        if (tagBody != wxEmptyString)
        {
            wxString value(wxEmptyString);
            if (pmFindTagAttributeValue(tagBody, attributeName, value))
            {
                value.MakeLower();
                wxString val2(attributeValue);
                val2.MakeLower();
                if (value == val2)
                    return tagBody;
            }
        }
    }
    while (tagBody != wxEmptyString);

    return wxEmptyString;
}

void pmRemoveNewlines(wxString& str)
{
    int pos;
    while ((pos = str.Find(_T("\r\n"))) != -1)
    {
        wxString space(wxEmptyString);
        if (str.GetChar(pos-1) != _T(' ') && str.GetChar(pos + 2) != _T(' '))
            space = _T(" ");
        str = str.Left(pos) + space + str.Mid(pos + 2);
    }
    while ((pos = str.Find(_T('\n'))) != -1)
    {
        wxString space(wxEmptyString);
        if (str.GetChar(pos-1) != _T(' ') && str.GetChar(pos + 1) != _T(' '))
            space = _T(" ");
        str = str.Left(pos) + space + str.Mid(pos + 1);
    }
}

// Insensitive string search
int pmStringFindInsens(const wxString& source, const wxString& match)
{
    size_t len = source.Length();
    size_t matchLen = match.Length();
    for (size_t i = 0; i < len; i++)
    {
        wxString toMatch(source.Mid(i, matchLen));
        if (match.CmpNoCase(toMatch) == 0)
            return i;
    }
    return -1;
}

bool pmStartsWith(const wxString& source, const wxString& match)
{
    size_t matchLen = match.Length();
    wxString toMatch(source.Mid(0, matchLen));
    if (match.CmpNoCase(toMatch) == 0)
        return TRUE;
    else
        return FALSE;
}

#ifdef __WXMSW__
// Window enumeration

wxString pmGetWindowClass(WXHWND hWnd)
{
    wxChar buf[512];

#if wxUSE_UNICODE // GetClassName is undef in pmpch.h...
    GetClassNameW((HWND) hWnd, buf, 512);
#else
    GetClassNameA((HWND) hWnd, buf, 512);
#endif

    return wxString(buf);
}

wxString pmGetWindowText(WXHWND hWnd)
{
    wxChar buf[256];
    ::GetWindowText((HWND) hWnd, buf, 256);
    return wxString(buf);
}

void pmEnumerateWindowsCallback(HWND hWnd, LPARAM lParam)
{
    wxList* list = (wxList*) lParam;
    list->Append((wxObject*) (long) hWnd);
}

void pmEnumerateWindows(wxList& list, WXHWND hWnd)
{
    ::EnumChildWindows((HWND) hWnd, (WNDENUMPROC) pmEnumerateWindowsCallback, (LPARAM) & list);
}

void pmDescribeWindows(wxList& list, int level)
{
    if (list.GetCount() == 0)
        return;

    wxString msg;
    msg.Printf(_T("Windows for level %d:"), level);
    wxLogDebug(msg);

    wxObjectList::compatibility_iterator node = list.GetFirst();
    while (node)
    {
        HWND hWnd = (HWND) node->GetData();

        wxString winClass = pmGetWindowClass((WXHWND) hWnd);
        wxString winText = pmGetWindowText((WXHWND) hWnd);

        wxString msg = winClass + wxString(_T(": ")) + winText;
        
        wxLogDebug(msg);

        node = node->GetNext();
    }
    wxLogDebug(_T("----"));
}

void pmTestEnumerateWindows(WXHWND hWnd, int level)
{
    wxString winClass = pmGetWindowClass((WXHWND) hWnd);
    wxString winText = pmGetWindowText((WXHWND) hWnd);
    wxString address;
    address.Printf(_T("Level %d, %X"), level, (int) (HWND) hWnd);
    
    wxString msg = address + wxString(_T(", ")) + winClass + wxString(_T(": ")) + winText;
    
    wxLogDebug(msg);

    if (level > 6)
        return;
    
    wxList children;
    
    pmEnumerateWindows(children, hWnd);
    // pmDescribeWindows(children, level);

    if (children.GetCount() == 0)
        return;
    
    wxObjectList::compatibility_iterator node = children.GetFirst();
    while (node)
    {
        HWND hWnd2 = (HWND) node->GetData();

        int level2 = level + 1;
        
        pmTestEnumerateWindows((WXHWND) hWnd2, level2);

        node = node->GetNext();
    }
}

// Get the first window anywhere in the hierarchy, whose
// class matches the given class.
WXHWND pmGetFirstMatchingWindowByClass(WXHWND hWnd, const wxString& classToFind)
{
    wxString winClass = pmGetWindowClass((WXHWND) hWnd);
    if (winClass == classToFind)
        return hWnd;

    wxList children;
    
    pmEnumerateWindows(children, hWnd);
    wxObjectList::compatibility_iterator node = children.GetFirst();
    while (node)
    {
        HWND hWnd2 = (HWND) node->GetData();

        WXHWND hWndRet = pmGetFirstMatchingWindowByClass((WXHWND) hWnd2, classToFind);
        if (hWndRet)
            return hWndRet;
        
        node = node->GetNext();
    }
    return 0;
}

// Get nth window of this class anywhere in the hierarchy.

static int gs_Matched = 0;

WXHWND pmGetNthMatchingWindowByClass1(WXHWND hWnd, const wxString& classToFind, int n)
{
    wxString winClass = pmGetWindowClass((WXHWND) hWnd);
    if (winClass == classToFind)
    {
        gs_Matched ++;
        if (gs_Matched == n)
            return hWnd;
    }

    wxList children;
    
    pmEnumerateWindows(children, hWnd);
    wxObjectList::compatibility_iterator node = children.GetFirst();
    while (node)
    {
        HWND hWnd2 = (HWND) node->GetData();

        WXHWND hWndRet = pmGetNthMatchingWindowByClass1((WXHWND) hWnd2, classToFind, n);
        if (hWndRet)
            return hWndRet;
        
        node = node->GetNext();
    }
    return 0;
}

WXHWND pmGetNthMatchingWindowByClass(WXHWND hWnd, const wxString& classToFind, int n)
{
    gs_Matched = 0;
    return pmGetNthMatchingWindowByClass1(hWnd, classToFind, n);
}

bool pmCanPasteFromBrowser()
{
    if ((pmGetProjectManager().GetProjects().GetCount() > 0) &&
        pmGetProjectManager().GetSelectedDocument() &&
        pmGetProjectManager().GetSelectedDocument()->GetProject())
    {
        
        WXHWND editCtrl = pmFindNetscapeUrlCtrl();
        if (!editCtrl)
            editCtrl = pmFindExplorerUrlCtrl();
        if (editCtrl)
        {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

bool pmPasteFromBrowser()
{
    WXHWND editCtrl = pmFindNetscapeUrlCtrl();
    if (!editCtrl)
        editCtrl = pmFindExplorerUrlCtrl();

    //wxLogDebug("Edit control: %X", (int) editCtrl);

    if (editCtrl)
    {
        ::SendMessage((HWND) editCtrl, EM_SETSEL, 0, (LPARAM) -1);
        ::SendMessage((HWND) editCtrl, WM_COPY, 0, 0);
        ::SendMessage((HWND) editCtrl, WM_COPY, 0, 0);
        
        return TRUE;
    }
    return FALSE;
}

WXHWND pmFindExplorerUrlCtrl()
{
    HWND hWnd = GetDesktopWindow();

    wxList children;
    
    pmEnumerateWindows(children, (WXHWND) hWnd);
    wxObjectList::compatibility_iterator node = children.GetFirst();
    while (node)
    {
        HWND hWnd2 = (HWND) node->GetData();

        wxString classStr = pmGetWindowClass((WXHWND) hWnd2);
        if (classStr == _T("CabinetWClass"))
        {
            WXHWND hWndRet = pmGetFirstMatchingWindowByClass((WXHWND) hWnd2, _T("Edit"));
            if (hWndRet)
                return hWndRet;
        }
        
        node = node->GetNext();
    }
    return (WXHWND) 0;
}

WXHWND pmFindNetscapeUrlCtrl()
{
    HWND hWnd = GetDesktopWindow();

    wxList children;
    
    pmEnumerateWindows(children, (WXHWND) hWnd);
    wxObjectList::compatibility_iterator node = children.GetFirst();
    while (node)
    {
        HWND hWnd2 = (HWND) node->GetData();
        wxString titleStr = pmGetWindowText((WXHWND) hWnd2);
        if (titleStr.Find(_T("Netscape")) > -1)
        {
            WXHWND hWndRet = pmGetNthMatchingWindowByClass((WXHWND) hWnd2, _T("Edit"), 3);
            if (hWndRet)
                return hWndRet;
        }
        
        node = node->GetNext();
    }
    return (WXHWND) 0;
}
#endif
// __WXMSW__

void pmOutputTextAsHTML(wxTextOutputStream& stream, const wxString& theText)
{
    wxString text(theText);
    // text.Replace(_T("\r"), wxEmptyString, TRUE);
    text.Replace(_T("\t"), _T("&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;"), TRUE);
    int i = 0;
    int len = text.Len();
    for (i = 0; i < len; i++)
    {
        wxChar ch1 = text.GetChar(i);
        if (ch1 == 10)
        {
            if (i < len)
            {
                i ++;
                wxChar ch2 = text.GetChar(i);
                if (ch2 == wxT('\n')
#ifdef __WXMAC__
                    || ch2 == wxT('\r')
#endif
                    )
                {
                    stream << _T("<P>\n");
                }
                else
                {
                    stream << _T("<BR>\n");
                    if (ch2 != 0)
                        stream << pmConvertCharacterToHTML(ch2);
                }
            }
            else stream << _T("<BR>\n");
        }
        else
            stream << pmConvertCharacterToHTML(ch1);
    }
}

// Convert a single character to an HTML equivalent
wxString pmConvertCharacterToHTML(wxChar c)
{
    if (c == _T('<'))
        return wxString(_T("&lt;"));
    else if (c == _T('>'))
        return wxString(_T("&gt;"));
    else if (c == _T('&'))
        return wxString(_T("&amp;"));
    // gcc on FreeBSD gives 'converting to execution character set: invalid argument'
    // for a Unicode build
#if 0 // ndef __FreeBSD__
    else if (c == _T('é'))
		return wxString(_T("&eacute;"));
    else if (c == _T('á'))
		return wxString(_T("&aacute;"));
#endif
    else
        return wxString(c);
}

// Find the absolute path where this application has been run from.
// argv0 is wxTheApp->argv[0]
// cwd is the current working directory (at startup)
// appVariableName is the name of a variable containing the directory for this app, e.g.
// MYAPPDIR. This is checked first.

wxString pmFindAppPath(const wxString& argv0, const wxString& cwd, const wxString& appVariableName,
                       const wxString& appName)
{
    wxString str;

    // Try appVariableName
    if (!appVariableName.IsEmpty())
    {
        str = wxGetenv(appVariableName);
        if (!str.IsEmpty())
            return str;
    }

    if (wxIsAbsolutePath(argv0))
        return wxPathOnly(argv0);
    else
    {
        // Is it a relative path?
        wxString currentDir(cwd);
        if (currentDir.Last() != wxFILE_SEP_PATH)
            currentDir += wxFILE_SEP_PATH;

        str = currentDir + argv0;
        if (wxFileExists(str))
            return wxPathOnly(str);
#ifdef __WXMAC__
            // The current directory may be above the actual
            // bundle. So if we find the bundle below it,
            // we know where we are.
            if (!appName.IsEmpty())
            {
                wxString p = currentDir + appName + wxT(".app");
                if (wxDirExists(p))
                {
                    p += wxFILE_SEP_PATH;
                    p += wxT("Content/MacOS");
                    return p;
                }
            }
#endif
    }

    // OK, it's neither an absolute path nor a relative path.
    // Search PATH.

    wxPathList pathList;
    pathList.AddEnvList(wxT("PATH"));
    str = pathList.FindAbsoluteValidPath(argv0);
    if (!str.IsEmpty())
        return wxPathOnly(str);

    // Failed
    return wxEmptyString;
}

// Adds a context-sensitive help button, for non-Windows platforms
void pmAddContextHelpButton(wxWindow* parent, wxSizer* sizer, int sizerFlags, int sizerBorder)
{
#if 0 // defined(__WXGTK__) || defined(__WXMAC__)
#ifdef __WXMAC__
    wxSize buttonSize(20, 20);
#else
    wxSize buttonSize(-1, -1);
#endif
    wxButton *contextButton = new wxContextHelpButton( parent, wxID_CONTEXT_HELP,
        wxDefaultPosition, buttonSize);
    sizer->Add( contextButton, 0, sizerFlags, sizerBorder );

    // Add a bit of space on the right, to allow for the dialog resizing
    // handle
#ifdef __WXMAC__
    sizer->Add(0, 0, 0, wxRIGHT, 10);
#endif

    contextButton->SetHelpText(_("Invokes context-sensitive help for the clicked-on window."));
#endif
}

wxOutputStream& operator <<(wxOutputStream& stream, const wxString& s)
{
    stream.Write(s, s.Length());
    return stream;
}

wxOutputStream& operator <<(wxOutputStream& stream, long l)
{
    wxString str;
    str.Printf(_T("%ld"), l);
    return stream << str;
}

wxOutputStream& operator <<(wxOutputStream& stream, const char c)
{
    wxString str;
    str.Printf(_T("%c"), c);
    return stream << str;
}

bool pmFontEnumerator::OnFacename(const wxString& name)
{
    m_faceNames.Add(name);
    return TRUE;
}

/*
 * View an HTML file
 */

bool pmViewHTMLFile(const wxString& url)
{
    return UIUtilities::ViewHTMLFile(url);
}

// Reads Unicode or ANSI string
wxString pmDataInputStream::ReadStringEx(bool fileIsUnicode)
{
#if wxUSE_UNICODE
    if (fileIsUnicode)
    {
        return ReadString();
    }
    else
    {
        size_t len;
        
        len = Read32();
        
        if (len > 0)
        {
            wxCharBuffer tmp(len + 1);
            m_input->Read(tmp.data(), len);
            tmp.data()[len] = '\0';
            // wxString str = wxString::FromAscii((const char*) tmp);
            wxString str((const char*) tmp, wxConvISO8859_1);
            return str;
        }
        else
            return wxEmptyString;
    }
#else
    if (fileIsUnicode)
    {
        size_t len;
        
        len = Read32();
        
        if (len > 0)
        {
            wxCharBuffer tmp(len + 1);
            m_input->Read(tmp.data(), len);
            tmp.data()[len] = '\0';
            wxString str(wxConvUTF8.cMB2WC(tmp.data()), *wxConvCurrent);
            return str;
        }
        else
            return wxEmptyString;
    }
    else
        return ReadString();
#endif
}


//// wxConfig/wxVariant utility functions

// Save an attribute name/value pair
bool pmSaveAttributeValue(const wxVariant& variant, wxConfigBase &cfg)
{
    bool bReturn;
    // int type = pmTYPE_UNKNOWN;
    wxString strType(variant.GetType());
    if (strType == wxT("string"))
    {
        bReturn = cfg.Write(variant.GetName(), variant.GetString());
    }
    else if (strType == wxT("long"))
    {
        bReturn = cfg.Write(variant.GetName(), (long)variant.GetLong());
    }
    else if (strType == wxT("bool"))
    {
        bReturn = cfg.Write(variant.GetName(), (bool)variant.GetBool());
    }
    else if (strType == wxT("double"))
    {
        bReturn = cfg.Write(variant.GetName(), (double)variant.GetReal());
    }
    else
    {
        wxASSERT_MSG(FALSE, _("Unrecognised type"));
        return FALSE;
    }
    return bReturn;
}

// Load a list attributes on the current path level of the specified config.
// Returns FALSE if a item was found, but we where unable to read it.
bool pmLoadAttributeValues(pmVariantArray& variantArray, wxConfigBase &cfg)
{
    long index;
    wxString entryname;
    bool bContinue;

    bContinue = cfg.GetFirstEntry(entryname, index);

    while (bContinue)
    {
        bool bResult = FALSE;
        wxVariant variant;
        
        switch (cfg.GetEntryType(entryname))
        {
        case wxConfigBase::Type_String:
            {
                wxString value;
                bResult = cfg.Read(entryname, &value);
                variant = wxVariant(value, entryname);
                break;
            }
        case wxConfigBase::Type_Integer:
            {
                long value;
                bResult = cfg.Read(entryname, &value);
                variant = wxVariant(value, entryname);
                break;
            }
        case wxConfigBase::Type_Boolean:
            {
                bool value;
                bResult = cfg.Read(entryname, &value);
                variant = wxVariant(value, entryname);
                break;
            }
        case wxConfigBase::Type_Float:
            {
                double value;
                bResult = cfg.Read(entryname, &value);
                variant = wxVariant(value, entryname);
                break;
            }
        default:
            break;
        }        

        if (!bResult)
            return FALSE;

        variantArray.Add(variant);
        bContinue = cfg.GetNextEntry(entryname, index);
    }
    
    return TRUE;
}


//// wxStream/wxVariant utility functions

// Read an attribute name/value pair
// Returns FALSE if the attribute name "END" was encountered
bool pmReadAttributeValue(wxVariant& variant, pmDataInputStream& dataStream, bool fileIsUnicode)
{
    // Attributes are stored as attribute name, attribute type, attribute value
    // wxVariant values are "string", "bool", "stringlist", "list", "double", "long"

    wxString name;
    int type = pmTYPE_UNKNOWN;

    dataStream >> name;
    dataStream >> type;

    switch (type)
    {
        case pmTYPE_STRING:
        {
            wxString value = dataStream.ReadStringEx(fileIsUnicode);
            //dataStream >> value;
            variant = wxVariant(value, name);
            break;
        }
        case pmTYPE_LONG:
        {
            int value;
            dataStream >> value;
            variant = wxVariant((long) value, name);
            break;
        }
        case pmTYPE_BOOL:
        {
            int value;
            dataStream >> value;
            variant = wxVariant((bool) (value != 0), name);
            break;
        }
        case pmTYPE_DOUBLE:
        {
            double value;
            dataStream >> value;
            variant = wxVariant(value, name);
            break;
        }
        default:
        {
            wxASSERT_MSG(FALSE, _("Unknown type when reading attribute/value"));
            return FALSE;
            break;
        }
    }
    if (name == wxT("END"))
        return FALSE;
    else
        return TRUE;
}

// Writes an attribute name/value pair
bool pmWriteAttributeValue(const wxVariant& variant, wxDataOutputStream& dataStream)
{
    int type = pmTYPE_UNKNOWN;
    wxString strType(variant.GetType());
    if (strType == wxT("string"))
    {
        type = pmTYPE_STRING;
        dataStream << variant.GetName();
        dataStream << type;
        dataStream << variant.GetString();
    }
    else if (strType == wxT("long"))
    {
        type = pmTYPE_LONG;
        dataStream << variant.GetName();
        dataStream << type;
#if 0 // def __WXMSW__
        dataStream << (long) variant.GetLong();
#else
        // TODO: see if it's ok to have this under MSW (i.e.
        // is compatible with old files)
        dataStream << (int) variant.GetLong();
#endif
    }
    else if (strType == wxT("bool"))
    {
        type = pmTYPE_BOOL;
        dataStream << variant.GetName();
        dataStream << type;
        dataStream << (int) variant.GetBool();
    }
    else if (strType == wxT("double"))
    {
        type = pmTYPE_DOUBLE;
        dataStream << variant.GetName();
        dataStream << type;
        dataStream << (double) variant.GetReal();
    }
    else
    {
        wxASSERT_MSG(FALSE, _("Unrecognised type"));
        return FALSE;
    }
    return TRUE;
}

// Write end of attributes marker
bool pmWriteAttributeEnd(wxDataOutputStream& dataStream)
{
    return pmWriteAttributeValue(wxVariant(wxT("END"), wxT("END")), dataStream);
}

//// File/stream utility functions

// Copy a fixed size of data from an input stream to an output stream,
// using a buffer to speed it up.
bool pmBufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size)
{
    static unsigned char buf[1024];
    size_t bytesLeft = size;

    while (bytesLeft > 0)
    {
        size_t bytesToRead = wxMin((size_t) 1024, bytesLeft);

        inStream.Read((void*) buf, bytesToRead);
        outStream.Write((void*) buf, bytesToRead);

        bytesLeft -= bytesToRead;
    }

    return TRUE;
}

// Copy file to stream
bool pmCopyFileToStream(wxOutputStream& stream, const wxString& filename)
{
    wxFile file;
    if (!file.Open(filename))
        return FALSE;

    size_t size = (size_t) file.Length();
    file.Close();

    wxFileInputStream inStream(filename);
    if (!inStream.Ok())
        return FALSE;

    return pmBufferedCopy(inStream, stream, size);
}

// Copy stream to new file
bool pmCopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size)
{
    wxFileOutputStream outStream(filename);
    if (!outStream.Ok())
        return FALSE;

    return pmBufferedCopy(stream, outStream, size);
}

// Allocate and read from stream as a block of memory
unsigned char* pmReadBlock(wxInputStream& stream, size_t size)
{
    unsigned char* block = new unsigned char[size];
    if (!block)
        return NULL;

    stream.Read(block, size);

    return block;
}

unsigned char* pmReadBlock(const wxString& filename, size_t size)
{
    wxFileInputStream stream(filename);
    if (!stream.Ok())
        return NULL;

    return pmReadBlock(stream, size);
}

// Write memory block to stream
bool pmWriteBlock(wxOutputStream& stream, unsigned char* block, size_t size)
{
    stream.Write((void*) block, size);
    return stream.IsOk();

}

// Write memory block to file
bool pmWriteBlock(const wxString& filename, unsigned char* block, size_t size)
{
    wxFileOutputStream outStream(filename);
    if (!outStream.Ok())
        return FALSE;

    return pmWriteBlock(outStream, block, size);
}

/*
 * Stores information about an image, in binary in-memory form
 */

pmImageBlock::pmImageBlock()
{
    Init();
}

pmImageBlock::pmImageBlock(const pmImageBlock& block)
{
    Init();
    Copy(block);
}

pmImageBlock::~pmImageBlock()
{
    if (m_data)
    {
        delete[] m_data;
    }
}

void pmImageBlock::Init()
{
    m_data = NULL;
    m_dataSize = 0;
    m_imageType = -1;
}

// Load the original image into a memory block.
// If the image is not a JPEG, we must convert it into a JPEG
// to conserve space.
// If it's not a JPEG we can make use of 'image', already scaled, so we don't have to
// load the image a 2nd time.

bool pmImageBlock::MakeImageBlock(const wxString& filename, int imageType, wxImage& image, bool convertToJPEG)
{
    m_imageType = imageType;

    wxString filenameToRead(filename);
    bool removeFile = FALSE;

    if (imageType == -1)
        return FALSE; // Could not determine image type

    if ((imageType != wxBITMAP_TYPE_JPEG) && convertToJPEG)
    {
        wxString tempFile = wxFileName::CreateTempFileName(_("image"));

        bool success = !tempFile.IsEmpty();
        wxASSERT(success);

        if (!success)
            return FALSE;

        image.SaveFile(tempFile, wxBITMAP_TYPE_JPEG);
        filenameToRead = tempFile;
        removeFile = TRUE;

        m_imageType = wxBITMAP_TYPE_JPEG;
    }
    wxFile file;
    if (!file.Open(filenameToRead))
        return FALSE;

    m_dataSize = (size_t) file.Length();
    file.Close();

    if (m_data)
        delete[] m_data;
    m_data = pmReadBlock(filenameToRead, m_dataSize);

    if (removeFile)
        wxRemoveFile(filenameToRead);

    return (m_data != NULL);
}

// Make an image block from the wxImage in the given
// format.
bool pmImageBlock::MakeImageBlock(wxImage& image, int imageType, int quality)
{
    m_imageType = imageType;
    image.SetOption(wxT("quality"), quality);

    wxString filename;

    if (imageType == -1)
        return FALSE; // Could not determine image type

    wxString tempFile = wxFileName::CreateTempFileName(_("image")) ;
    bool success = !tempFile.IsEmpty();

    wxASSERT(success);
    wxUnusedVar(success);
    
    if (!image.SaveFile(tempFile, (wxBitmapType) m_imageType))
    {
        if (wxFileExists(filename))
            wxRemoveFile(filename);
        return FALSE;
    }

    wxFile file;
    if (!file.Open(filename))
        return FALSE;

    m_dataSize = (size_t) file.Length();
    file.Close();

    if (m_data)
        delete[] m_data;
    m_data = pmReadBlock(filename, m_dataSize);

    wxRemoveFile(filename);

    return (m_data != NULL);
}


// Load from a stream. Format:
// (1) Image Type
// (2) Image block size
// (3) Image block
bool pmImageBlock::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    if (m_data)
        delete[] m_data;
    m_data = NULL;

    //wxUint32 blockSize;
    int blockSize;

    dataStream >> m_imageType;
    //    dataStream >> (wxUint32) blockSize;
    dataStream >> blockSize;

    m_dataSize = blockSize;     
    m_data = pmReadBlock(stream, blockSize);

    return (m_data != NULL);
}

// Write to the stream
bool pmImageBlock::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    dataStream << m_imageType;
    dataStream << (wxUint32) m_dataSize;
    return pmWriteBlock(stream, m_data, m_dataSize);
}

void pmImageBlock::Copy(const pmImageBlock& block)
{
    m_imageType = block.m_imageType;
    if (m_data)
    {
        delete[] m_data;
        m_data = NULL;
    }
    m_dataSize = block.m_dataSize;
    if (m_dataSize == 0)
        return;

    m_data = new unsigned char[m_dataSize];
    unsigned int i;
    for (i = 0; i < m_dataSize; i++)
        m_data[i] = block.m_data[i];
}

//// Operators
void pmImageBlock::operator=(const pmImageBlock& block)
{
    Copy(block);
}

// Load a wxImage from the block
bool pmImageBlock::LoadFile(wxImage& image)
{
    if (!m_data)
        return FALSE;

    // Read in the image. First we have to write it to a temporary file.
    wxString tempFile = wxFileName::CreateTempFileName(_("image")) ;
    bool success = !tempFile.IsEmpty();
    wxASSERT(success);

    if (!pmWriteBlock(tempFile, m_data, m_dataSize))
    {
        return FALSE;
    }
    success = image.LoadFile(tempFile, (wxBitmapType) GetImageType());
    wxRemoveFile(tempFile);

    return success;
}

/*!
 * Class for initialising config values if they're
 * not already present.
 */

/// Initialise if entry not found.
void wxConfigInit::Init(const wxString& path, long value)
{
    if (!m_config->Exists(path))
        m_config->Write(path, value);
}

/// Initialise if entry not found.
void wxConfigInit::Init(const wxString& path, int value)
{
    if (!m_config->Exists(path))
        m_config->Write(path, value);
}

/// Initialise if entry not found.
void wxConfigInit::Init(const wxString& path, bool value)
{
    if (!m_config->Exists(path))
        m_config->Write(path, value);
}

/// Initialise if entry not found.
void wxConfigInit::Init(const wxString& path, const wxString& value)
{
    if (!m_config->Exists(path))
        m_config->Write(path, value);
}

/*!
 * A window used to wrap controls in notebooks,
 * because of a bug in wxGTK
 */

BEGIN_EVENT_TABLE(pmWrapperPanel, wxPanel)
    EVT_SIZE(pmWrapperPanel::OnSize)
END_EVENT_TABLE()
    
pmWrapperPanel::pmWrapperPanel(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size,
       long style): wxPanel(parent, id, pos, size, wxCLIP_CHILDREN)
{
    m_child = NULL;
}

pmWrapperPanel::~pmWrapperPanel()
{
}

void pmWrapperPanel::OnSize(wxSizeEvent& event)
{
    if (m_child)
        m_child->SetSize(0, 0, GetClientSize().x, GetClientSize().y);
    else
        event.Skip();
}

/*
 * pmIntValidator implementation.
 */

BEGIN_EVENT_TABLE(pmIntValidator, wxGenericValidator)
    EVT_CHAR(pmIntValidator::OnChar)
END_EVENT_TABLE()

pmIntValidator::pmIntValidator(int* val)
    :wxGenericValidator(val)
{}
pmIntValidator::pmIntValidator(const pmIntValidator& copyFrom)
    :wxGenericValidator(copyFrom)
{}

wxObject *pmIntValidator::Clone() const 
{ 
    return new pmIntValidator(*this); 
}

bool pmIntValidator::Validate(wxWindow * WXUNUSED(parent)) 
{ 
    wxTextCtrl *control = (wxTextCtrl *)m_validatorWindow;
    
    // If window is disabled, simply return
    if (!control->IsEnabled())
        return TRUE;
    
    wxString val(control->GetValue());
    if (val.IsNumber())
        return TRUE;
    else
        return FALSE;
}

void pmIntValidator::OnChar(wxKeyEvent& event)
{
    if ( m_validatorWindow )
    {
        int keyCode = event.GetKeyCode();            
        // we don't filter special keys and Delete
        if (!(keyCode < WXK_SPACE || keyCode == WXK_DELETE || keyCode > WXK_START) &&
            (!wxIsdigit(keyCode) /*&& keyCode != '.' && keyCode != ',' && keyCode != '-'*/))
        {
            if ( !wxValidator::IsSilent() )
                wxBell();                
            // eat message
            return;
        }
    }
    
    event.Skip();
}

/*
 * Various functions.
 */

// Convert a colour to a 6-digit hex string
wxString pmColourToHexString(const wxColour& col)
{
    wxString hex;

    hex += wxDecToHex(col.Red());
    hex += wxDecToHex(col.Green());
    hex += wxDecToHex(col.Blue());

    return hex;
}

// Convert a 6-char hex string or color name string into a colour object. 
wxColour pmStringToColour(const wxString &String)
{
    wxColour col(String);
    if (col.Ok())
        return col;
    if (String.Length() == 6)
        col.Set(wxHexToDec(String.Mid(0,2)) /* red   */, 
                wxHexToDec(String.Mid(2,2)) /* green */, 
                wxHexToDec(String.Mid(4,2)) /* blue  */);
    if (col.Ok())
        return col;
    else
        return *wxBLACK;
}

// Invoke app for file type
// Eventually we should allow the user to select an app.
bool pmInvokeAppForFile(const wxString& filename)
{
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);

    wxFileType *ft = wxTheMimeTypesManager->GetFileTypeFromExtension(ext);
    if ( !ft )
    {
        wxString msg;
        msg.Printf(_("Sorry, could not determine what application to invoke for extension %s\nYou may need to edit your MIME types."),
            ext.c_str());
        wxMessageBox(msg, _("Application Invocation"), wxICON_EXCLAMATION|wxOK);
        return FALSE;
    }

    wxString cmd;
    bool ok = ft->GetOpenCommand(&cmd,
                                 wxFileType::MessageParameters(filename, _T("")));
    delete ft;

    ok = (wxExecute(cmd, wxEXEC_ASYNC) != 0);

    return ok;
}

#ifdef DBHLPAPI
#define wbRECENT_PLATFORM_SDK 1
#else
#define wbRECENT_PLATFORM_SDK 0
#endif

#ifdef __WXMSW__
// Try to retrieve the title and description from a web page
// we've just visited with IE.
bool pmGetWebPageInfo(const wxString& url, wxString& title, wxString& description)
{
    wxString rawURL(url);
    rawURL = rawURL.BeforeFirst('#');
    rawURL = rawURL.BeforeFirst('?');
    bool success = FALSE;
    
    /*
    * Try to find the HTML file in the cache, and
    * extract interesting information from it.
    */
    
    DWORD MAX_CACHE_ENTRY_INFO_SIZE=4096;
    
    DWORD bufSize = MAX_CACHE_ENTRY_INFO_SIZE;
    INTERNET_CACHE_ENTRY_INFO *info = (LPINTERNET_CACHE_ENTRY_INFO) new char[bufSize];
    memset(info, 0, bufSize);
    info->dwStructSize = bufSize;
    
    // In Feb 2003 Platform SDK, the first argument is a wide string and therefore needs
    // no conversion to ASCII.
#ifdef UNICODE
#if wbRECENT_PLATFORM_SDK
    BOOL bResult = RetrieveUrlCacheEntryFile(rawURL /* .ToAscii() */, info, &bufSize, 0);
#else
    BOOL bResult = RetrieveUrlCacheEntryFile(rawURL.ToAscii(), info, &bufSize, 0);
#endif
#else
    BOOL bResult = RetrieveUrlCacheEntryFile(rawURL.c_str(), info, &bufSize, 0);
#endif
    
    // If not found, try again after prepending http:// to the address.
    if (!bResult && !pmStartsWith(rawURL, wxT("http://")))
    {
        rawURL = wxString(wxT("http://")) + rawURL;
#ifdef UNICODE
#if wbRECENT_PLATFORM_SDK
        bResult = RetrieveUrlCacheEntryFile(rawURL /* .ToAscii() */, info, &bufSize, 0);
#else
        bResult = RetrieveUrlCacheEntryFile(rawURL.ToAscii(), info, &bufSize, 0);
#endif
#else
        bResult = RetrieveUrlCacheEntryFile(rawURL.c_str(), info, &bufSize, 0);
#endif
    }
    
    wxString fileName(wxEmptyString);
    
    if (bResult)
    {
        fileName = info->lpszLocalFileName;
    }
    else if (!pmStartsWith(rawURL, wxT("http://")) && rawURL.Contains(wxT("\\")) &&
        wxFileExists(rawURL))
    {
        // Try as local file
        fileName = rawURL;
    }
    
    if (fileName != wxEmptyString)
    {
        // Now we want to read the file into a string
        // and find the title.
        wxFile file(fileName);
        if (file.IsOpened())
        {
            off_t len = file.Length();
            char* s = new char[len + 1];
            file.Read((void*) s, len);
            s[len] = 0;
            
            wxString htmlStr = wxConvLocal.cMB2WX(s);
            
            wxString t = pmFindTag(htmlStr, wxT("TITLE"));
            if (t != wxEmptyString)
            {
                pmRemoveNewlines(t);
                title = t;
            }
            
            // pmFindTag is destructive to htmlStr,
            // so take another string.
            wxString htmlStr2 = wxConvLocal.cMB2WX(s);
            
            // Find description, if any
            wxString metaTag = pmFindMatchingTag(htmlStr2,
                wxT("META"), wxT("NAME"), wxT("DESCRIPTION"));
            
            if (metaTag != wxEmptyString)
            {
                pmFindTagAttributeValue(metaTag, wxT("CONTENT"), description);
                pmRemoveNewlines(description);
            }
            
            // Find keywords, if any, and append to the description.
            wxString htmlStr3 = wxConvLocal.cMB2WX(s);
            
            wxString metaTag2 = pmFindMatchingTag(htmlStr3,
                wxT("META"), wxT("NAME"), wxT("KEYWORDS"));
            
            if (metaTag2 != wxEmptyString)
            {
                wxString keywords;
                pmFindTagAttributeValue(metaTag2, wxT("CONTENT"), keywords);
                pmRemoveNewlines(keywords);
                
                if (description == wxEmptyString)
                    description = keywords;
                else
                {
                    description += wxT("\n\nKeywords: ");
                    description += keywords;
                }
            }            
            
            delete[] s;
            success = TRUE;
        }
    }
    else
    {
        // Couldn't get the filename for the cached page: fail silently
        /*
        long err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND)
        wxMessageBox("File not found!");
        else if (err == ERROR_INSUFFICIENT_BUFFER)
        wxMessageBox("Insufficient buffer!");
        else
        wxMessageBox("Unknown error!");
        */
    }
    delete[] (char*)info;
    return success;
}
#endif
    
const wxString pm_g_unixPathString(wxT("/"));
const wxString pm_g_nativePathString(wxFILE_SEP_PATH);

// Returns the native path for a file URL
wxString pmURLToNativePath( const wxString& url ) 
{
#if 1 // wxCHECK_VERSION(2, 5, 0)
    wxFileName filename = wxFileSystem::URLToFileName(url);
    return filename.GetFullPath();
#else

	wxString path = url;

	if ( path.Find(wxT("file://")) == 0 )
	{
		path = path.Mid(7);
	}
    else if ( path.Find(wxT("file:")) == 0 )
	{
		path = path.Mid(5);
	}
	// Remove preceding double slash on Mac Classic
#if defined(__WXMAC__) && !defined(__UNIX__)
    else if ( path.Find(wxT("//")) == 0 )
        path = path.Mid(2);
#endif
    
    path.Replace(wxT("%25"), wxT("%"));
    path.Replace(wxT("%3A"), wxT(":"));

#ifdef __WXMSW__
	// file urls either start with a forward slash (local harddisk),
    // otherwise they have a servername/sharename notation,
    // which only exists on msw and corresponds to a unc
	if ( path[0u] == wxT('/') && path [1u] != wxT('/'))
	{
		path = path.Mid(1);
	}
	else if ( (url.Find(wxT("file://")) == 0) &&
              (path.Find(wxT('/')) != wxNOT_FOUND) &&
              (path.Length() > 1) && (path[1u] != wxT(':')) )
	{
		path = wxT("//") + path;
	}
#endif

	path.Replace(g_unixPathString, g_nativePathString);

	return wxFileName(path, wxPATH_NATIVE);

#if 0    
    wxString path = url ;

	if ( path.Find(wxT("file://")) == 0 )
	{
		path = path.Mid(7) ;
	}
	// file urls either start with a forward slash (local harddisk),
    // otherwise they have a servername/sharename notation,
    // which only exists on msw and corresponds to a unc
	if ( path[0u] == wxT('/') && path [1u] != wxT('/'))
	{
		path = path.Mid(1) ;
	}
#ifdef __WXMSW__
	else if ( (url.Find(wxT("file://")) == 0) &&
              (path.Find(wxT('/')) != wxNOT_FOUND) &&
              (path.Length() > 1) && (path[1u] != wxT(':')) )
	{
		path = wxT("\\\\") + path ;
	}
#endif
	path.Replace(pm_g_unixPathString, pm_g_nativePathString) ;

	return path ;
#endif
#endif
}

// Returns the file URL for a native path
wxString pmNativePathToURL( const wxString& path ) 
{
#if 1 // wxCHECK_VERSION(2, 5, 0)
    return wxFileSystem::FileNameToURL(path);
#else
    wxString url = path ;
#ifndef __UNIX__
    // unc notation, wxMSW
    if ( url.Find(wxT("\\\\")) == 0 ) 
    {
        url = url.Mid(2);
    }
    else
    {
        url = wxT("/") + url;
#ifdef __WXMAC__
        url = wxT("/") + url;
#endif

    }
#endif

    url.Replace(g_nativePathString, g_unixPathString);
    url.Replace(wxT("%"), wxT("%25"));
    url.Replace(wxT(":"), wxT("%3A"));
    url = wxT("file:") + url;
    return url;
#endif
}

// Is read-only?
bool pmIsReadOnly(const wxString& filename)
{
    if (!wxFileExists(filename))
        return FALSE;

    int result = wxAccess(filename, 02);
    return (result != 0);
}

/// Notify modules that the file is read-only
bool pmNotifyReadOnly(pmProject* project, const wxString& filename)
{
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (node->GetData()->OnFileReadOnly(project, filename))
            return true;
    }
    return false;
}

/// Create a temporary file that sets the umask correctly
wxString pmCreateTempFileName(const wxString& prefix, const wxString& originalFilename)
{
    wxString tmpFilename = wxFileName::CreateTempFileName(prefix);

#ifdef __UNIX__
    // the temp file should have the same permissions as the original one
    mode_t mode;

    wxStructStat st;
    if ( !originalFilename.IsEmpty() && stat( (const char*) originalFilename.fn_str(), &st) == 0 )
    {
        mode = st.st_mode;
    }
    else
    {
        // file probably didn't exist, just give it the default mode _using_
        // user's umask (new files creation should respect umask)
        mode_t mask = umask(0777);
        mode = 0666 & ~mask;
        umask(mask);
    }

    if ( chmod( (const char*) tmpFilename.fn_str(), mode) == -1 )
    {
        wxLogSysError(_("Failed to set temporary file permissions"));
    }
#endif // Unix

    return tmpFilename;
}

// Create stream, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the stream:
// it will have been deleted.
bool pmSafelyCreateFileOutputStream(wxFileOutputStream** stream, const wxString& filename, wxWindow* parent, const wxString& msg, const wxString& title)
{
    wxString msg1(msg);
    wxString title1(title);

    if (msg1.IsEmpty())
        msg1 = _("Sorry, could not write to %s.\nTry again?");
    if (title1.IsEmpty())
        title1 = _("File Saving Problem");

    if (!parent)
        parent = wxTheApp->GetTopWindow();

    while (true)
    {
        wxLogNull logNull;
        *stream = new wxFileOutputStream(filename);
        if ((*stream)->Ok())
            return true;

        delete (*stream);
        (*stream) = NULL;

        if (wxNO == wxMessageBox(wxString::Format(msg1, filename.c_str()), title1, wxYES_NO|wxICON_QUESTION, parent))
            return false;
    }

    return false;
}

// Create file, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the file:
// it will have been deleted.
bool pmSafelyCreateFile(wxFFile** file, const wxString& filename, wxWindow* parent, const wxString& msg, const wxString& title)
{
    wxString msg1(msg);
    wxString title1(title);

    if (msg1.IsEmpty())
        msg1 = _("Sorry, could not write to %s.\nTry again?");
    if (title1.IsEmpty())
        title1 = _("File Saving Problem");

    if (!parent)
        parent = wxTheApp->GetTopWindow();

    while (true)
    {
        *file = new wxFFile(filename, wxT("w"));
        if ((*file)->IsOpened())
            return true;

        delete (*file);
        (*file) = NULL;

        if (wxNO == wxMessageBox(wxString::Format(msg1, filename.c_str()), title1, wxYES_NO|wxICON_QUESTION, parent))
            return false;
    }

    return false;
}

// Create file, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the file:
// it will have been deleted.
bool pmSafelyCreateFile(wxFile** file, const wxString& filename, wxWindow* parent, const wxString& msg, const wxString& title)
{
    wxString msg1(msg);
    wxString title1(title);

    if (msg1.IsEmpty())
        msg1 = _("Sorry, could not write to %s.\nTry again?");
    if (title1.IsEmpty())
        title1 = _("File Saving Problem");

    if (!parent)
        parent = wxTheApp->GetTopWindow();

    while (true)
    {
        *file = new wxFile(filename, wxFile::write);
        if ((*file)->IsOpened())
            return true;

        delete (*file);
        (*file) = NULL;

        if (wxNO == wxMessageBox(wxString::Format(msg1, filename.c_str()), title1, wxYES_NO|wxICON_QUESTION, parent))
            return false;
    }

    return false;
}

// Copy temp filename to target filename prompting if the rename/copy failed.
// If backupFilename was non-empty, it will first be deleted before the copy if it
// exists, and the old targetFilename will be copied to backupFilename before
// targetFilename is overwritten.
bool pmSafelyCopyFile(const wxString& tempFilename, const wxString& targetFilename, const wxString& backupFilename, bool leaveBackup, wxWindow* parent)
{
    // Remove the old .bak file
    if (!backupFilename.IsEmpty() && wxFileExists(backupFilename))
        wxRemoveFile(backupFilename);
    
    // Copy the old file to the .bak.
    // Don't prompt about backing up even if an error occurs: it's not
    // too important and it may confuse the user.

    if (leaveBackup)
    {
        if (wxFileExists(targetFilename))
        {
            if (!wxRenameFile(targetFilename, backupFilename))
            {
                wxCopyFile(targetFilename, backupFilename);
                wxRemoveFile(targetFilename);
            }
        }
    }
    else if (wxFileExists(targetFilename))
    {
        wxRemoveFile(targetFilename);
    }
    
    // Finally, copy the temporary file to the proper filename
    if (!wxRenameFile(tempFilename, targetFilename))
    {
        while (true)
        {
            if (wxCopyFile(tempFilename, targetFilename))
            {
                wxRemoveFile(tempFilename);
                return true;
            }
            else
            {
                wxString msg(wxString::Format(_("Sorry, could not write to %s.\nTry again?"), targetFilename.c_str()));
                wxString title(_("File Saving"));
                if (!parent)
                    parent = wxTheApp->GetTopWindow();                

                if (wxNO == wxMessageBox(msg, title, wxYES_NO|wxICON_QUESTION, parent))
                    return false;
            }
        }
    }
    
    return true;    
}

/// Do the encoding conversion on a raw buffer (e.g. read from a file); if
/// the data couldn't be encoded, try some fallbacks.

// Put UTF-8 after ISO, because sometimes using wxCSConv("utf-8") can return
// a string even if it wasn't actually converted properly. This gives a chance
// for other, more likely, fallback encodings to be tried.

#define AVAILABLE_CHARSETS \
    _T(":iso-8859-1:iso-8859-2:iso-8859-3:iso-8859-4:iso-8859-5")\
    _T(":iso-8859-6:iso-8859-7:iso-8859-8:iso-8859-9:iso-8859-10")\
    _T(":iso-8859-11:iso-8859-12:iso-8859-13:iso-8859-14:iso-8859-15:")\
    _T(":utf-8:koi8-r:windows-1250:windows-1251:windows-1252:windows-1253:")\
    _T(":windows-1254:windows-1255:windows-1256:windows-1257:")

bool pmDoEncodingConversion(char* buf, int len, const wxString& encoding, wxString& str, const wxString& filename, int options)
{
    if (len == 0)
    {
        str = wxEmptyString;
        return true;
    }
    
#if wxUSE_UNICODE
    
    wxString specifiedEncoding = encoding;
    
    if (encoding.IsEmpty() || encoding == wxT("<System>"))
    {
        str = wxString(buf, wxConvUTF8);
        specifiedEncoding = wxT("utf-8");
    }
    else
    {
        wxCSConv conv(encoding);
        str = wxString(buf, conv);
    }
    
    if (str.Length() == 0)
    {
        // The encoding failed: try different encodings
        wxStringTokenizer tkn(AVAILABLE_CHARSETS, _T(":"), wxTOKEN_STRTOK);
        wxArrayString encodings;
        
        while (tkn.HasMoreTokens())
        {
            wxString strToken = tkn.GetNextToken();
            encodings.Add(strToken);
        }
        
        encodings.Add(wxT("<local>"));
        size_t i;
        for (i = 0; i < encodings.GetCount(); i++)
        {
            wxString thisEncoding(encodings[i]);
            if (thisEncoding == wxT("<local>"))
            {
                str = wxString(buf, *wxConvCurrent);
                thisEncoding = _("the current character set");
            }
            else
            {
                wxCSConv conv(thisEncoding);
                str = wxString(buf, conv);
            }
            
            if (str.Length() > 0)
            {
                if ((options & pmREAD_TEXT_TRY_ENCODINGS_SILENTLY) == 0)
                {
                    wxString msg;
                    msg.Printf(_("%s could not be loaded using the specified encoding, %s.\n%s was used instead."),
                        filename.c_str(), specifiedEncoding.c_str(), thisEncoding.c_str());
                    wxLogError(msg);
                }
                
                return true;
            }
        }
        wxString msg;
        msg.Printf(_("%s could not be loaded using the specified encoding, %s."),
            filename.c_str(), specifiedEncoding.c_str());
        wxLogError(msg);
        
        return false;
    }
    return true;
    
#else
    
    // Don't bother doing any sophisticated checking in ANSI mode,
    // just revert to FromAscii if the encoding conversion didn't work.
    if (encoding.IsEmpty() || encoding == wxT("<System>"))
        str = wxString::FromAscii(buf);
    else
    {
        wxCSConv conv(encoding);
        str = wxString(conv.cMB2WC(buf), *wxConvCurrent);
        
        if (str.Length() == 0)
            str = wxString::FromAscii(buf);
        
        return (str.Length() != 0);
    }
    
    return true;
#endif
}

/// Read the text from a file to a string
bool pmReadText(const wxString& filename, wxString& str, const wxString& encoding, int options)
{
    wxFile file(filename, wxFile::read);
    if (!file.IsOpened())
        return FALSE;
    
    int len = file.Length();
    
    char* buf = new char[len + 1];
    file.Read(buf, len);
    buf[len] = 0;
    
    bool success = pmDoEncodingConversion(buf, len, encoding, str, filename, options);
    
    delete[] buf;
    
    return success;
}

/// Get an appropriate control border style
wxBorder pmGetControlBorderStyle()
{
#if wxCHECK_VERSION(2,9,0)
    return wxBORDER_THEME;
#else
#ifdef __WXMSW__
#if defined(__POCKETPC__) || defined(__SMARTPHONE__)
    return wxBORDER_SIMPLE;
#elif wxUSE_UXTHEME
    if (wxUxThemeEngine::GetIfActive())
        return wxBORDER_THEME;
#endif
    return wxBORDER_SUNKEN;
#else
    return wxBORDER_SUNKEN;
#endif
#endif
}

/// Encode image data as base 64. It should be the image data as stored on disk.
/// The return value must be deleted by the calling function after use.
wxChar* pmEncodeImageBase64( unsigned char* input, size_t in_len )
{
    // elements of enc64 array must be 8 bit values
    // otherwise encoder will fail
    // hmmm.. Does wxT macro define a char as 16 bit value
    // when compiling with UNICODE option?
    static const wxChar enc64[] = wxT("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/");
    wxChar* output = new wxChar[4*((in_len+2)/3)+1];
    wxChar* p = output;

    while( in_len-- > 0 )
    {
        register wxChar a, b;

        a = *input++;

        *p++ = enc64[ (a >> 2) & 0x3f ];

        if( in_len-- == 0 )
        {
            *p++ = enc64[ (a << 4 ) & 0x30 ];
            *p++ = '=';
            *p++ = '=';
            break;
        }

        b = *input++;

        *p++ = enc64[(( a << 4 ) | ((b >> 4) &0xf )) & 0x3f];

        if( in_len-- == 0 )
        {
            *p++ = enc64[ (b << 2) & 0x3f ];
            *p++ = '=';
            break;
        }

        a = *input++;

        *p++ = enc64[ ((( b << 2 ) & 0x3f ) | ((a >> 6)& 0x3)) & 0x3f ];

        *p++ = enc64[ a & 0x3f ];
    }
    *p = 0;

    return output;
}

/// Encode image data as base 64. The return value must be deleted by the calling function after use.
wxChar* pmEncodeImageBase64(const wxString& filename)
{
    pmImageBlock imageBlock;
    wxImage image;
    if (imageBlock.MakeImageBlock(filename, pmDetermineImageType(filename), image, false /* don't convert to JPEG */))
    {
        return pmEncodeImageBase64(imageBlock.GetData(), imageBlock.GetDataSize());
    }
    else
        return NULL;
}

/// Get the MIME type for the image type
wxString pmGetImageMimeType(int imageType)
{
    switch(imageType)
    {
    case wxBITMAP_TYPE_BMP:
        return wxT("image/bmp");
    case wxBITMAP_TYPE_TIF:
        return wxT("image/tiff");
    case wxBITMAP_TYPE_GIF:
        return wxT("image/gif");
    case wxBITMAP_TYPE_PNG:
        return wxT("image/png");
    case wxBITMAP_TYPE_JPEG:
        return wxT("image/jpeg");
    case wxBITMAP_TYPE_XPM:
        return wxT("image/xpm");
    case wxBITMAP_TYPE_PCX:
        return wxT("image/pcx");
    default:
        return wxT("image/unknown");
    }
}

/// Intelligent strip extension: don't strip before a separator,
/// and don't strip if the 'extension' is different from the passed extension
/// that we expect - can be comma-separated list.
bool pmStripExtension(wxString& path, const wxString& validExtensions)
{
    wxString p, name, ext;
    wxFileName::SplitPath(path, &p, &name, &ext);

    if (!validExtensions.IsEmpty() && !ext.IsEmpty() && validExtensions.Find(ext) == wxNOT_FOUND)
        return false;
    else if (!ext.IsEmpty())
    {
        path = path.Left(path.Length() - ext.Length() - 1);
        return true;
    }
    else
        return false;
}

// Apply theme colours if necessary, where appropriate for non-modal windows
void pmApplyThemeColours(wxWindow* win)
{
#ifdef __WXMSW__
    if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
    {
        win->SetBackgroundColour(pmGetProjectManager().GetUITheme()->GetColour(wxSYS_COLOUR_3DFACE));
    }
#endif
}

