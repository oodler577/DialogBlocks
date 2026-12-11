/////////////////////////////////////////////////////////////////////////////
// Name:        datautils.cpp
// Purpose:     Miscellaneous utility functions
// Author:      Julian Smart
// Modified by:
// Created:     30/1/2000
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __WXMSW__
#include <malloc.h>
// Needs 8.1 SDK
// #include <VersionHelpers.h>
#endif

#include "wx/tokenzr.h"

#include "datautils/datautils.h"
#include "datautils/appresources.h"

wxGeneralPurposeStringHashMap DataUtilities::sm_accentNormalizerHashMap;
bool DataUtilities::sm_verboseLogging = false;

// Returns true if pt is wholly contained within rect
bool DataUtilities::PtInRect(const wxRect& rect, const wxPoint& pt)
{
    return (pt.x >= rect.GetLeft() && pt.x <= rect.GetRight() &&
        pt.y >= rect.GetTop() && pt.y <= rect.GetBottom()) ;
}

// Returns true if rect2 is wholly contained within rect1
bool DataUtilities::WhollyContains(const wxRect& rect1, const wxRect& rect2)
{
    // Check if all 4 corners are contained within the rectangle
    wxPoint pt1(rect2.GetLeft(), rect2.GetTop());
    wxPoint pt2(rect2.GetRight(), rect2.GetTop());
    wxPoint pt3(rect2.GetRight(), rect2.GetBottom());
    wxPoint pt4(rect2.GetLeft(), rect2.GetBottom());

    return PtInRect(rect1, pt1) && PtInRect(rect1, pt2) && 
        PtInRect(rect1, pt3) && PtInRect(rect1, pt4) ;
}

// Calculate the area that contains both rectangles
wxRect DataUtilities::CombineRectangles(const wxRect& rect1, const wxRect& rect2)
{
    wxRect rect;

    int right1 = rect1.GetRight();
    int bottom1 = rect1.GetBottom();
    int right2 = rect2.GetRight();
    int bottom2 = rect2.GetBottom();
    
    wxPoint topLeft = wxPoint(wxMin(rect1.x, rect2.x), wxMin(rect1.y, rect2.y));
    wxPoint bottomRight = wxPoint(wxMax(right1, right2), wxMax(bottom1, bottom2));
    
    rect.x = topLeft.x; rect.y = topLeft.y;
    rect.SetRight(bottomRight.x);
    rect.SetBottom(bottomRight.y);

    return rect;
}

// Convert a colour to a 6-digit hex string
wxString DataUtilities::ColourToHexString(const wxColour& col)
{
    wxString hex;

    hex += wxDecToHex(col.Red());
    hex += wxDecToHex(col.Green());
    hex += wxDecToHex(col.Blue());

    return hex;
}

// Convert 6-digit hex string to a colour
wxColour DataUtilities::HexStringToColour(const wxString& hex)
{
    unsigned int r = 0;
    unsigned int g = 0;
    unsigned int b = 0;
    r = wxHexToDec(hex.Mid(0, 2));
    g = wxHexToDec(hex.Mid(2, 2));
    b = wxHexToDec(hex.Mid(4, 2));

    return wxColour(r, g, b);
}

// Convert 2 or 4-digit hex number to decimal
int DataUtilities::HexToDec(const wxString& hex)
{
    if (hex.Length() == 2 || hex.Length() == 1)
    {
        wxString hex1(hex);
        if (hex1.Length() == 1)
            hex1 = wxString(wxT("0")) + hex1;
        return wxHexToDec(hex1);
    }
    else if (hex.Length() == 4 || hex.Length() == 3)
    {
        wxString hex1(hex);
        if (hex1.Length() == 3)
            hex1 = wxString(wxT("0")) + hex1;
        wxString a(hex1.Mid(0, 2));
        wxString b(hex1.Mid(2, 2));
        return wxHexToDec(b) + (256*wxHexToDec(a));
    }
    else
        return 0;
}

// Convert a wxFont to a string
wxString DataUtilities::FontToString(const wxFont& font)
{
    wxString str;
    str.Printf(wxT("%d,%d,%d,%d,%d,%s"), (int) font.GetPointSize(),
        (int) font.GetFamily(), (int) font.GetStyle(), (int) font.GetWeight(),
        (int) font.GetUnderlined(), font.GetFaceName().c_str());

    return str;
}

// Convert a bold value to the value appropriate for the current
// version of wxWidgets used to compile this file.
/*
                                2.8-3.1.1 3.1.2+ (ish)
  wxNORMAL/wxFONTWEIGHT_NORMAL  90        400
  wxLIGHT/wxFONTWEIGHT_LIGHT    91        300
  wxBOLD/wxFONTWEIGHT_BOLD      92        700

  See also richtextutils.cpp
*/

int DataUtilities::ConvertBoldToCurrentValue(int iWeight)
{
    if (iWeight == 90)
        iWeight = (int) wxFONTWEIGHT_NORMAL;
    else if (iWeight == 91)
        iWeight = (int) wxFONTWEIGHT_LIGHT;
    else if (iWeight == 92)
        iWeight = (int) wxFONTWEIGHT_BOLD;
    else if (iWeight == 400)
        iWeight = wxFONTWEIGHT_NORMAL;
    else if (iWeight == 300)
        iWeight = wxFONTWEIGHT_LIGHT;
    else if (iWeight == 700)
        iWeight = wxFONTWEIGHT_BOLD;

#if !wxCHECK_VERSION(3,1,2)
    if (iWeight >= 100 && iWeight < 300)
        iWeight = wxFONTWEIGHT_LIGHT;
    else if (iWeight > 300 && iWeight < 400)
        iWeight = wxFONTWEIGHT_NORMAL;
    else if (iWeight > 400 && iWeight < 1000)
        iWeight = wxFONTWEIGHT_BOLD;
#endif

    return iWeight;
}

// Convert to old-style bold specification for maximum compatibility
int DataUtilities::ConvertBoldToStandardValue(int iWeight)
{
    if (iWeight == 400)
        iWeight = wxNORMAL;
    else if (iWeight == 300)
        iWeight = wxLIGHT;
    else if (iWeight == 700)
        iWeight = wxBOLD;

    else if (iWeight >= 100 && iWeight < 300)
        iWeight = wxLIGHT;
    else if (iWeight > 300 && iWeight < 400)
        iWeight = wxNORMAL;
    else if (iWeight > 400 && iWeight < 1000)
        iWeight = wxBOLD;

    return iWeight;
}

// Convert a string to a wxFont
wxFont DataUtilities::StringToFont(const wxString& str)
{
    int pointSize = 12;
    wxFontFamily family = wxFONTFAMILY_SWISS;
    wxFontStyle style = wxFONTSTYLE_NORMAL;
    wxFontWeight weight = wxFONTWEIGHT_NORMAL;
    int underlined = 0;
    wxString facename(wxT(""));

    wxStringTokenizer tkz(str, wxT(","));
    int i = 0;
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();

        if (i == 0)
        {
            pointSize = wxAtoi(token);
#if defined(__WXGTK__)
            if (pointSize < 8)
                pointSize = 8;
            if (pointSize == 9)
                pointSize = 10;
#elif defined(__WXMAC__)
            if (pointSize < 9)
                pointSize = 9;
#endif            
        }
        else if (i == 1)
            family = (wxFontFamily) wxAtoi(token);
        else if (i == 2)
            style = (wxFontStyle) wxAtoi(token);
        else if (i == 3)
        {
            int iWeight = wxAtoi(token);

            iWeight = ConvertBoldToCurrentValue(iWeight);

            weight = (wxFontWeight) iWeight;
        }
        else if (i == 4)
            underlined = wxAtoi(token);
        else if (i == 5)
        {
            facename = token;
#if defined(__WXGTK__)
            if (facename == wxT("Arial"))
                facename = wxT("helvetica");
#endif
        }
        i ++;

    }
    return wxFont(pointSize, family, style, weight, (underlined != 0), facename);
}

// Strips whitespace from beginning and end
wxString DataUtilities::StripWhitespace(const wxString& str, int stripKind, bool onlyNewlines)
{
    wxString newString(str);
    int i;
    int len = str.Length();
    if (stripKind & wxSTRIP_START)
    {
        for (i = 0; i < len; i++)
        {
            wxChar ch = str[i];
            bool skip = onlyNewlines ? (ch == wxT('\r') || ch == wxT('\n')) : 
                            (ch == wxT('\r') || ch == wxT('\n') || ch == wxT('\t') || ch == wxT(' ') || ch == (wxChar) 160);

            if (skip)
                newString = newString.Mid(1);
            else
                break;
        }
    }
    if (stripKind & wxSTRIP_END)
    {
        for (i = len-1; i >= 0; i--)
        {
            wxChar ch = str[i];
            bool skip = onlyNewlines ? (ch == wxT('\r') || ch == wxT('\n')) : 
                            (ch == wxT('\r') || ch == wxT('\n') || ch == wxT('\t') || ch == wxT(' ') || ch == (wxChar) 160);
            if (skip)
                newString = newString.Left(newString.Length() - 1);
            else
                break;
        }
    }
    return newString;
}

// Gets the whitespace from the start or end, and returns the whitespace string.
wxString DataUtilities::GetAndStripWhitespace(wxString& str, int stripKind)
{
    wxASSERT(stripKind != (wxSTRIP_START|wxSTRIP_END));
    wxString whitespace;
    wxString newString(str);
    int i;
    int len = str.Length();
    if (stripKind & wxSTRIP_START)
    {
        for (i = 0; i < len; i++)
        {
            wxChar ch = str[i];
            bool skip = (ch == wxT('\r') || ch == wxT('\n') || ch == wxT('\t') || ch == wxT(' ') || ch == (wxChar) 160);

            if (skip)
            {
                newString = newString.Mid(1);
                whitespace += ch;
            }
            else
                break;
        }
    }
    if (stripKind & wxSTRIP_END)
    {
        for (i = len-1; i >= 0; i--)
        {
            wxChar ch = str[i];
            bool skip = (ch == wxT('\r') || ch == wxT('\n') || ch == wxT('\t') || ch == wxT(' ') || ch == (wxChar) 160);
            if (skip)
            {
                newString = newString.Left(newString.Length() - 1);
                whitespace = wxString(ch) + whitespace;
            }
            else
                break;
        }
    }
    if (str.Length() != newString.Length())
        str = newString;
    return whitespace;
}

// Replaces non-space whitespace with spaces
wxString DataUtilities::NormaliseWhitespace(const wxString& str)
{
    wxString newString(str);
    int i;
    int len = str.Length();
    for (i = 0; i < len; i++)
    {
        wxChar ch = str[i];
        bool repl = (ch == wxT('\r') || ch == wxT('\n') || ch == wxT('\t') || ch == (wxChar) 29 || ch == (wxChar) 160);

        if (repl)
            newString[i] = wxT(' ');
    }

    return newString;
}

bool DataUtilities::Iswhitespace(wxChar ch)
{
    return (ch == wxT('\n') || ch == wxT(' ') || ch == wxT('\t') || ch == (wxChar) 160 ||
        ch == (wxChar) 8201 || ch == (wxChar) 8198 || ch == (wxChar) 8239);
}

wxString DataUtilities::CapitaliseFirst(const wxString& str)
{
    if (str.IsEmpty())
        return str;

    wxString str2 = str.Mid(0, 1).Upper() + str.Mid(1);
    return str2;
}

// Match 'matchText' against 'matchAgainst', optionally constraining to
// whole-word only.
bool DataUtilities::MatchString(const wxString& matchAgainst, const wxString& matchText, bool wholeWordOnly, int* position)
{
    // Fast operation if not matching against whole words only
    if (!wholeWordOnly)
    {
        int p = matchAgainst.Find(matchText);
        if (position)
            *position = p;
        return (p != -1);
    }

    wxString left(matchAgainst);
    bool success = false;
    int pos = 0;
    int matchTextLen = (int) matchText.Length();
    while (!success && !matchAgainst.IsEmpty())
    {
        pos = left.Find(matchText);
        if (pos == -1)
            return false;

        bool firstCharOK = false;
        bool lastCharOK = false;
        if (pos == 0 || !wxIsalnum(left[(size_t) (pos-1)]))
            firstCharOK = true;

        if (((pos + matchTextLen) == (int) left.Length()) || !wxIsalnum(left[(size_t) (pos + matchTextLen)]))
            lastCharOK = true;

        if (firstCharOK && lastCharOK)
            success = true;

        left = left.Mid(pos+1);
    }
    if (position)
        *position = pos;
    return success;
}

// Match 'matchText' against 'matchAgainst', optionally constraining to
// whole-word only.
bool DataUtilities::MatchString(const wxString& matchAgainst, const wxString& matchText, bool wholeWordOnly, bool matchCase, int* position)
{
    if (matchCase)
        return MatchString(matchAgainst, matchText, wholeWordOnly, position);
    else
    {
        wxString str1(matchAgainst);
        wxString str2(matchText);
        str1.MakeLower();
        str2.MakeLower();

        return MatchString(str1, str2, wholeWordOnly, position);
    }
}

// returns true if the string matches the pattern which may contain '*' and
// '?' metacharacters (as usual, '?' matches any character and '*' any number
// of them). You can escape wild characters with backslash.
// This is a version of wxString::Matches but with escapes.
bool DataUtilities::MatchesWild(const wxString& mask1, const wxString& toMatch1)
{
    wxString mask(mask1);
    wxString toMatch(toMatch1);

    wxString standInStar, standInQuery;
    standInStar += (wxChar) 0x01;
    standInQuery += (wxChar) 0x02;
    mask.Replace(wxT("\\*"), standInStar);
    toMatch.Replace(wxT("*"), standInStar);
    mask.Replace(wxT("\\?"), standInQuery);
    toMatch.Replace(wxT("?"), standInQuery);

    return toMatch.Matches(mask);
#if 0

    // the char currently being checked
    const wxChar *pszMask = mask.c_str();
    const wxChar *pszTxt = toMatch.c_str();
    
    // the last location where '*' matched
    const wxChar *pszLastStarInText = NULL;
    const wxChar *pszLastStarInMask = NULL;
    
    bool escaped = false;
    
match:
    for ( ; *pszMask != wxT('\0'); pszMask++, pszTxt++ ) {
        switch ( *pszMask ) {
        case wxT('\\'):
            {
                if (!escaped)
                {
                    pszTxt--;
                    escaped = true;
                }
                else
                {
                    if ( *pszMask != *pszTxt )
                        return false;
                }
                break;
            }
        case wxT('?'):
            {
                if (escaped)
                {
                    escaped = false;
                    if ( *pszMask != *pszTxt )
                        return false;
                }
                else
                {
                    if ( *pszTxt == wxT('\0') )
                        return false;
                }
                
                // pszTxt and pszMask will be incremented in the loop statement
                
                break;
            }
        case wxT('*'):
            {
                if (escaped)
                {
                    escaped = false;
                    if ( *pszMask != *pszTxt )
                        return false;
                }
                else
                {
                    // remember where we started to be able to backtrack later
                    pszLastStarInText = pszTxt;
                    pszLastStarInMask = pszMask;
                    
                    // ignore special chars immediately following this one
                    // (should this be an error?)
                    while ( *pszMask == wxT('*') || *pszMask == wxT('?') )
                        pszMask++;
                    
                    // if there is nothing more, match
                    if ( *pszMask == wxT('\0') )
                        return true;
                    
                    // are there any other metacharacters in the mask?
                    size_t uiLenMask;
                    const wxChar *pEndMask = wxStrpbrk(pszMask, wxT("*?"));
                    
                    if ( pEndMask != NULL ) {
                        // we have to match the string between two metachars
                        uiLenMask = pEndMask - pszMask;
                    }
                    else {
                        // we have to match the remainder of the string
                        uiLenMask = wxStrlen(pszMask);
                    }
                    
                    wxString strToMatch(pszMask, uiLenMask);
                    const wxChar* pMatch = wxStrstr(pszTxt, strToMatch);
                    if ( pMatch == NULL )
                        return false;
                    
                    // -1 to compensate "++" in the loop
                    pszTxt = pMatch + uiLenMask - 1;
                    pszMask += uiLenMask - 1;
                }
                break;
            }
            
        default:
            {
                if (escaped)
                    escaped = false;
                
                if ( *pszMask != *pszTxt )
                    return false;
                break;
            }
        }
    }
    
    // match only if nothing left
    if ( *pszTxt == wxT('\0') )
        return true;
    
    // if we failed to match, backtrack if we can
    if ( pszLastStarInText ) {
        pszTxt = pszLastStarInText + 1;
        pszMask = pszLastStarInMask;
        
        pszLastStarInText = NULL;
        
        // don't bother resetting pszLastStarInMask, it's unnecessary
        
        goto match;
    }
    
    return false;
#endif
}

// Get HTML background colours for system colours
wxString DataUtilities::GetHtmlSystemBackgroundColour()
{
    wxString col = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW).GetAsString(wxC2S_HTML_SYNTAX);
    return col;
}

// Get HTML text colour for system colours
wxString DataUtilities::GetHtmlSystemTextColour()
{
    wxString col = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT).GetAsString(wxC2S_HTML_SYNTAX);
    return col;
}

// Get background and text body colours
wxString DataUtilities::GetHtmlSystemBodyColours()
{
    wxString str;
    str << wxT("bgcolor=\"") << GetHtmlSystemBackgroundColour() << wxT("\" text=\"") << GetHtmlSystemTextColour() << wxT("\"");
    return str;
}

// Strips invalid "--" sequences from an HTML comment
wxString DataUtilities::MakeHtmlCommentValid(const wxString& comment)
{
    wxString str(comment);
    str.Replace(wxT("--"), wxT(" "));
    return str;
}

// Make a string out of a list
wxString DataUtilities::ArrayToString(const wxArrayString& arr, const wxString& sep)
{
    wxString str;
    for (size_t i = 0; i < arr.GetCount(); i++)
    {
        wxString item = arr[i];
        if (!str.IsEmpty())
            str += sep;
        str += item;
    }
    return str;
}

// Make a list out of a string
wxArrayString DataUtilities::StringToArray(const wxString& str, const wxString& sep)
{
    wxArrayString arr;

    wxStringTokenizer tkz(str, sep);
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(true);
        token.Trim(false);
        arr.Add(token);
    }
    return arr;
}

// Split a string without losing whitespace
wxArrayString DataUtilities::SplitString(const wxString& value, const wxString& sep)
{
    wxArrayString strings;
    wxString valueTemp = value;
    while (!valueTemp.IsEmpty())
    {
        int idx = valueTemp.Find(sep);
        if (idx == wxNOT_FOUND)
        {
            strings.Add(valueTemp);
            valueTemp = wxEmptyString;
            break;
        }
        else
        {
            strings.Add(valueTemp.Mid(0, idx));
            valueTemp = valueTemp.Mid(idx+1);
        }
    }
    return strings;
}

// Are any elements of this array in the string?
int DataUtilities::ArrayElementsInString(const wxString& str, const wxArrayString& arr, bool caseInsensitive)
{
    wxString matchStr(str);
    if (caseInsensitive)
        matchStr.MakeLower();

    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        wxString s(arr[i]);
        if (caseInsensitive)
            s.MakeLower();
        if (matchStr.Contains(s))
            return i;
    }
    return wxNOT_FOUND;
}

// Merge an array into another array
void DataUtilities::MergeArrays(wxArrayString& dest, const wxArrayString& other)
{
    size_t i;
    for (i = 0; i < other.GetCount(); i++)
    {
        if (dest.Index(other[i]) == wxNOT_FOUND)
            dest.Add(other[i]);
    }
}

// Remove duplicates
void DataUtilities::RemoveDuplicates(wxArrayString& dest)
{
    wxArrayString arr;
    MergeArrays(arr, dest);
    dest = arr;
}

// Append array
void DataUtilities::AppendArray(wxArrayString& dest, const wxArrayString& other)
{
    size_t i;
    for (i = 0; i < other.GetCount(); i++)
    {
        dest.Add(other[i]);
    }
}

// Reverse array
wxArrayString DataUtilities::ReverseArray(const wxArrayString& arr)
{
    wxArrayString arr2;
    int i;
    for (i = int(arr.GetCount())-1; i >= 0; i--)
        arr2.Add(arr[i]);
    return arr2;
}

// Find string in array, case insensitively
int DataUtilities::FindCaseInsensitive(const wxArrayString& arr, const wxString& str)
{
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        if (arr[i].IsSameAs(str, false /* case insensitive */))
            return (int) i;
    }
    return -1;
}

// See http://en.wikipedia.org/wiki/List_of_XML_and_HTML_character_entity_references

void DataUtilities::ConvertTextToHTML(wxString& str)
{
    str.Replace(wxT("&"), wxT("&amp;"));
    str.Replace(wxT("<"), wxT("&lt;"));
    str.Replace(wxT(">"), wxT("&gt;"));    

#if 0
    // Characters that can be pasted from Word
    // Actually they should be OK if document is in UTF.
    
    wxString toReplace(wxT(" "));

#if wxUSE_UNICODE
    // Inverted comma
    toReplace[0] = (wxChar) 8220;
    str.Replace(toReplace, wxT("'"));
    
    toReplace[0] = (wxChar) 8221;
    str.Replace(toReplace, wxT("'"));
    
    // Double inverted comma
    toReplace[0] = (wxChar) 8216;
    str.Replace(toReplace, wxT("\""));
    
    toReplace[0] = (wxChar) 8217;
    str.Replace(toReplace, wxT("\""));
    
    // Hyphen
    toReplace[0] = (wxChar) 8211;
    str.Replace(toReplace, wxT("-"));
#else
    // Inverted comma
    toReplace[0] = (wxChar) 0x92;
    str.Replace(toReplace, wxT("'"));
    
    toReplace[0] = (wxChar) 0x91;
    str.Replace(toReplace, wxT("'"));
    
    // Double inverted comma
    toReplace[0] = (wxChar) 0x93;
    str.Replace(toReplace, wxT("\""));
    
    toReplace[0] = (wxChar) 0x94;
    str.Replace(toReplace, wxT("\""));
    
    // Hyphen
    toReplace[0] = (wxChar) 0x96;
    str.Replace(toReplace, wxT("-"));
#endif
#endif
}

// Escape text for URL
wxString DataUtilities::EscapeText(const wxString& str)
{
    wxString str2;

    size_t i;
    for (i = 0; i < str.Length(); i++)
    {
        wxChar ch = str[i];
        if (ch < 256)
        {
            if (wxIsalnum(ch))
                str2 << ch;
            else
                str2 << wxT("%") << wxDecToHex(ch);
        }
        else
        {
            int i1 = ch/256;
            int i2 = 0xFF & ch;
            str2 << wxT("%E2") << wxDecToHex(i1) << wxDecToHex(i2);
        }
    }

    return str2;
}

// Different implementation, that only escapes specific characters.
// EscapeText() may generate garbage for code > 255
wxString DataUtilities::EscapeText2(const wxString& str)
{
    wxString text(str);
    text.Replace(wxT("%"), wxT("%25")); // Do first!!

    text.Replace(wxT("#"), wxT("%23"));
    text.Replace(wxT(":"), wxT("%3A"));
    text.Replace(wxT("&"), wxT("%26"));
    text.Replace(wxT("!"), wxT("%21"));
    text.Replace(wxT("$"), wxT("%24"));
    text.Replace(wxT("'"), wxT("%27"));
    text.Replace(wxT("("), wxT("%28"));
    text.Replace(wxT(")"), wxT("%29"));
    text.Replace(wxT("*"), wxT("%2A"));
    text.Replace(wxT("+"), wxT("%2B"));
    text.Replace(wxT(","), wxT("%2C"));
    text.Replace(wxT("/"), wxT("%2F"));
    text.Replace(wxT(";"), wxT("%3B"));
    text.Replace(wxT("="), wxT("%3D"));
    text.Replace(wxT("?"), wxT("%3F"));
    text.Replace(wxT("@"), wxT("%40"));
    text.Replace(wxT("["), wxT("%5B"));
    text.Replace(wxT("]"), wxT("%5D"));
    text.Replace(wxT("\""), wxT("%22"));

    return text;
}

/// Count frequency of character
int DataUtilities::Freq(const wxString& str, wxChar ch)
{
    int count = 0;
    size_t len = (size_t) str.Length();
    size_t i;
    for (i = 0; i < len; i++)
    {
        if (str[i] == ch)
            count ++;
    }
    return count;
}

/// Convert number (1 to 26) to letter
wxString DataUtilities::ConvertNumberToLetter(int n)
{
    wxASSERT( n > 0 && n < 27);

    if (n <= 0 || n > 26)
        return wxEmptyString;

    static const wxChar letters[] = { wxT('a'), wxT('b'), wxT('c'), wxT('d'), wxT('e'), wxT('f'), wxT('g'), wxT('h'), wxT('i'), wxT('j'), wxT('k'), wxT('l'), wxT('m'), wxT('n'), wxT('o'), wxT('p'), wxT('q'), wxT('r'), wxT('s'), wxT('t'), wxT('u'), wxT('v'), wxT('w'), wxT('x'), wxT('y'), wxT('z') };

    return letters[n-1];
}

/// Convert number (1 to 26) to letter
wxString DataUtilities::ConvertNumberToLetterAdvanced(int n, bool upperCase)
{
    if (n <= 0)
    {
        return wxEmptyString;
    }

	int baseLowerLetters = ((int) wxT('a')) - 1;
	int baseUpperLetters = ((int) wxT('A')) - 1;
	int baseLetters;

	if (!upperCase)
		baseLetters = baseLowerLetters;
	else
		baseLetters = baseUpperLetters;

	int letter = ((n-1) % 26) + 1 + baseLetters;
	int repetitions = (int) ceil(float(n) / 26.0);
	wxString str((size_t) repetitions, (wxChar) letter);
	return str;
}

/// Convert number to Roman numeral
wxString DataUtilities::ConvertNumberToRomanNumeral(int n)
{
    static wxArrayInt decimalNumbers;
    static wxArrayString romanNumbers;

    // Clean up arrays
    if (n == -1)
    {
        decimalNumbers.Clear();
        romanNumbers.Clear();
        return wxEmptyString;
    }

    if (decimalNumbers.GetCount() == 0)
    {
        #define stAddDecRom(n, r) decimalNumbers.Add(n); romanNumbers.Add(r);

        stAddDecRom(1000, wxT("M"));
        stAddDecRom(900, wxT("CM"));
        stAddDecRom(500, wxT("D"));
        stAddDecRom(400, wxT("CD"));
        stAddDecRom(100, wxT("C"));
        stAddDecRom(90, wxT("XC"));
        stAddDecRom(50, wxT("L"));
        stAddDecRom(40, wxT("XL"));
        stAddDecRom(10, wxT("X"));
        stAddDecRom(9, wxT("IX"));
        stAddDecRom(5, wxT("V"));
        stAddDecRom(4, wxT("IV"));
        stAddDecRom(1, wxT("I"));
    }

    int i = 0;
    wxString roman;

    while (n > 0 && i < 13)
    {
        if (n >= decimalNumbers[i])
        {
            n -= decimalNumbers[i];
            roman += romanNumbers[i];
        }
        else
        {
            i ++;
        }
    }
    if (roman.IsEmpty())
        roman = wxT("0");
    return roman;
}

// Is this string all digits?
bool DataUtilities::IsAllDigits(const wxString& str)
{
    int len = str.Length();
    int i;
    for (i = 0; i < len; i++)
    {
        if (!wxIsdigit(str[i]))
            return false;
    }
    return true;
}

// Is this string all digits or a decimal point?
bool DataUtilities::IsAllDigitsOrDecimalPoint(const wxString& str)
{
    int len = str.Length();
    int i;
    for (i = 0; i < len; i++)
    {
        if (!wxIsdigit(str[i]) && str[i] != wxT('.'))
            return false;
    }
    return true;
}    

// Is this string all alphanumeric?
bool DataUtilities::IsAllAlpha(const wxString& str)
{
    int len = str.Length();
    int i;
    for (i = 0; i < len; i++)
    {
        if (!wxIsalpha(str[i]))
            return false;
    }
    return true;
}    

// Trim leading zeroes
void DataUtilities::TrimLeadingZeroes(wxString& str)
{
    int i = 0;
    while (!str.IsEmpty() && str[i] == wxT('0'))
        str = str.Mid(1);
}

// Like wxString::Find, but from a specific position in the string.
int DataUtilities::FindFrom(const wxString& s, int pos, const wxString& toFind)
{
    int len = s.Length();
    int toFindLen = toFind.Length();

    if (pos >= len)
        return wxNOT_FOUND;

    int j;
    for (j = pos; j < len - toFindLen; j++)
    {
        // wxString substr(s.Mid(j));
        bool success = true;
        int i;
        for (i = 0; i < toFindLen; i++)
        {
            wxChar ch = toFind[i];
            if (s[j+i] != ch)
            {
                success = false;
                break;
            }
#if 0
            else
            {
                int dummy = 0;
                dummy ++;
            }
#endif
        }

        if (success)
            return j;
    }

    return wxNOT_FOUND;
}

// Convert to title case
wxString DataUtilities::MakeTitleCase(const wxString& text)
{
    wxString text2 = text;
    size_t i;
    int lastChar = -1;
    for (i = 0; i < text2.Length(); i++)
    {
        wxChar ch = text2[i];
        if (wxIsalpha(ch))
        {
            if (lastChar == -1 || lastChar == wxT(' ') || lastChar == wxT('/') || lastChar == wxT('-'))
                text2[i] = wxToupper(text2[i]);
            else
                text2[i] = wxTolower(text2[i]);
        }
        lastChar = ch;
    }
    return text2;
}

// Remove bad characters, such as field separators, that will cause problems when loading.
void DataUtilities::RemoveBadCharacters(wxString& str)
{
    wxString gsChar;
    gsChar << (wxChar) 29;

    // Remove crappy GS (group separator) character that sometimes gets pasted.
    str.Replace(gsChar, wxEmptyString);
}

/// Convert a string to an array of lines
wxArrayString DataUtilities::StringToLines(const wxString& text)
{
    wxArrayString lines;
    wxString text1(text);
    while (!text1.IsEmpty())
    {
        int idx = text1.Find(wxT('\n'));
        if (idx == -1)
        {
            lines.Add(text1);
            text1 = wxEmptyString;
        }
        else
        {
            lines.Add(text1.Left(idx));
            text1 = text1.Mid(idx+1);
        }
    }
    return lines;
}

/// Check the heap status
bool DataUtilities::HeapCheck()
{
#ifdef __WXMSW__
    wxLogDebug( wxT("Checking heap...") );
    // Check heap status
    int heapstatus = _heapchk();
    switch( heapstatus )
    {
    case _HEAPOK:
        //printf(" OK - heap is fine\n" );
        wxLogDebug( wxT("Heap is fine.") );
        break;
    case _HEAPEMPTY:
        wxLogDebug( wxT("Heap is empty.") );
        break;
    case _HEAPBADBEGIN:
        wxLogDebug( wxT("ERROR - bad start of heap.") );
        return false;
        break;
    case _HEAPBADNODE:
        wxLogDebug( wxT("ERROR - bad node in heap.") );
        return false;
        break;
    }
#endif
    return true;
}

// Convert a string containing a simple decimal to a double in a locale-independent manner
double DataUtilities::LocaleIndependentStringToDouble(const wxString& str1)
{
    wxString str(str1);
    // In case it's in European format
    str.Replace(wxT(","), wxT("."));

    double d = 0.0;
    long integerPart = wxAtoi(str.BeforeFirst(wxT('.')));
    d += (double) integerPart;
    if (str.Find(wxT(".")) != wxNOT_FOUND)
    {
        wxString decimalPartStr = str.AfterLast(wxT('.'));

        double accumulatedFraction = 0.0;
        double divideBy = 10.0;

        size_t i;
        for (i = 0; i < decimalPartStr.Length(); i++)
        {
            wxString numStr = decimalPartStr.Mid(i, 1);
            if (wxIsdigit(numStr[0]))
            {
                long digit = wxAtoi(numStr);
                accumulatedFraction = accumulatedFraction + (double(digit) / divideBy);

                divideBy *= 10.0;
            }
        }

        d += accumulatedFraction;
    }

    if (str1.Length() > 0 && str1[0] == wxT('-'))
        d = - d;

    return d;
}

// Make sure any commas in  number are converted to points
wxString DataUtilities::NormalizeDecimal(const wxString& str)
{
    wxString str2(str);
    str2.Replace(wxT(","), wxT("."));
    return str2;
}

double DataUtilities::Round(double number,int place)
{
    int i;
    for (i = 0; i < place; i++)
    {
        number = number*10;
    }

    number = floor(number + 0.5);

    for (i = 0; i < place; i++)
    {
        number = number/10.0;
    }

    return number;
}

// Round to an integer
int DataUtilities::RoundToInt(float number)
{
    if (number > 0.0)
        return (int) (number + 0.5);
    else
        return (int) (number - 0.5);
}

int DataUtilities::RoundToInt(double number)
{
    if (number > 0.0)
        return (int) (number + 0.5);
    else
        return (int) (number - 0.5);
}

// Approximately equal
bool DataUtilities::ApproxEq(int n1, int n2, int tolerance)
{
    int diff = abs(n2 - n1);
    return (diff <= tolerance);
}

// Are these 2 integer arrays equal?
bool DataUtilities::Eq(const wxArrayInt& arr1, const wxArrayInt& arr2)
{
    if (arr1.GetCount() != arr2.GetCount())
        return false;

    size_t i;
    for (i = 0; i < arr1.GetCount(); i++)
        if (arr1[i] != arr2[i])
            return false;
    return true;
}

// Make a string array out of an integer array
wxArrayString DataUtilities::IntegerArrayToStringArray(const wxArrayInt& arr)
{
    wxArrayString arrStr;
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
        arrStr.Add(wxString::Format(wxT("%d"), arr[i]));
    return arrStr;
}
    
// Make an integer array out of a string array
wxArrayInt DataUtilities::StringArrayToIntegerArray(const wxArrayString& arr)
{
    wxArrayInt arrInt;
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
        arrInt.Add(wxAtoi(arr[i]));
    return arrInt;
}

// Array used in DecToHex conversion routine.
static char hexArray[] = "0123456789ABCDEF";

// Convert decimal integer to 2-character hex string
void DataUtilities::DecToHex(int dec, char* buf)
{
    int firstDigit = (int)(dec/16.0);
    int secondDigit = (int)(dec - (firstDigit*16.0));
    buf[0] = hexArray[firstDigit];
    buf[1] = hexArray[secondDigit];
}

// Convert decimal integer to 4-character hex string
wxString DataUtilities::DecToHex4(int dec)
{
    char buf[5];
    int n1 = dec/256;
    int n2 = dec - n1*256;

    DecToHex(n1, buf);
    DecToHex(n2, buf+2);

    buf[4] = 0;

    wxString str = wxString::FromAscii(buf);
    return str;
}

// Convert string to bool
bool DataUtilities::StringToBool(const wxString& value)
{
    wxString value1(value.Lower());
    return (value1 == wxT("true") || value1 == wxT("yes") || value1 == wxT("1"));
}

// Convert string to long
long DataUtilities::StringToLong(const wxString& value)
{
    return wxAtol(value);
}

// Generates a UUID in 8-4-4-4-12 format
// from: http://stackoverflow.com/questions/2174768/clinuxgenerating-uuids-in-linux
wxString DataUtilities::GenerateUUID()
{
#if 0
    // Numbers can still be less than 4 digits long sometimes
    wxString uuid = wxString::Format(wxT("%0x%0x-%0x-%0x-%0x-%0x%0x%0x"), 
        rand(), rand(),                 // Generates a 64-bit Hex number
        rand(),                         // Generates a 32-bit Hex number
        ((rand() & 0x0fff) | 0x4000),   // Generates a 32-bit Hex number of the form 4xxx (4 indicates the UUID version)
        rand() % 0x3fff + 0x8000,       // Generates a 32-bit Hex number in the range [0x8000, 0xbfff]
        rand(), rand(), rand());        // Generates a 96-bit Hex number
#endif

    wxString uuid;
    uuid << DecToHex4(rand() & 0xFFFF) << DecToHex4(rand() & 0xFFFF) << wxT("-");          // Generates a 64-bit Hex number
    uuid << DecToHex4(rand() & 0xFFFF) << wxT("-");                               // Generates a 32-bit Hex number
    uuid << DecToHex4((rand() & 0x0fff) | 0x4000) << wxT("-");           // Generates a 32-bit Hex number of the form 4xxx (4 indicates the UUID version)
    uuid << DecToHex4(rand() % 0x3fff + 0x8000) << wxT("-");             // Generates a 32-bit Hex number in the range [0x8000, 0xbfff]
    uuid << DecToHex4(rand() & 0xFFFF) << DecToHex4(rand() & 0xFFFF) << DecToHex4(rand() & 0xFFFF); // Generates a 96-bit Hex number

    uuid.MakeLower();

    return uuid;
}

// Is this a valid UUID?
bool DataUtilities::IsValidUUID(const wxString& uuid)
{
    size_t i;
    for (i = 0; i < uuid.Length(); i++)
    {
        wxChar ch = uuid[i];
        if (ch != wxT('-') && !wxIsdigit(ch) && !wxIsalpha(ch))
            return false;
    }
    return true;
}

// Generates a random number with the given number of 4-hex groups
wxString DataUtilities::GenerateRandomHexNumber(int noGroups)
{
    wxString hex;
    int i;
    for (i = 0; i < noGroups; i++)
    {
        hex << DecToHex4(rand() & 0xFFFF);
    }
    return hex;
}

// Returns the initials for the given name
wxString DataUtilities::GetInitialsForName(const wxString& name)
{
    wxString initials;
    wxArrayString arr(DataUtilities::StringToArray(name, wxT(" ")));
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        wxString w(arr[i]);
        if (!w.IsEmpty())
        {
            wxString initial = w.Mid(0, 1).Upper();
            if (wxIsalnum(initial[0]))
                initials += initial;
        }
    }
    return initials;
}

// Scale size to fit while retaining aspect ratio
wxSize DataUtilities::ScaleSizeToFit(const wxSize& originalSize, const wxSize& targetSize)
{
    double scaleFactor = 1.0;

    wxSize newSize;

    if (originalSize.GetWidth() > targetSize.GetWidth() || originalSize.GetHeight() > targetSize.GetHeight())
    {
        if (originalSize.GetWidth() > originalSize.GetHeight())
            scaleFactor = ((double)targetSize.GetWidth())/((double)originalSize.GetWidth());
        else
            scaleFactor = ((double)targetSize.GetHeight())/((double)originalSize.GetHeight());
    }

    if (scaleFactor != 1.0)
        newSize = wxSize((int) (scaleFactor * originalSize.GetWidth()), (int) (scaleFactor * originalSize.GetHeight()));
    else
        newSize = originalSize;
    return newSize;
}

// Get operating system description
wxString DataUtilities::GetOsDescription()
{
#ifdef __WXMSW__
    wxString descr = wxGetOsDescription();
    // Don't yet have Windows 10
#if 0
    if (IsWindows10OrGreater())
    {
        descr.Replace(wxT("Windows NT 6.2"), wxT("Windows 10"));
    }
#endif
    return descr;
#else
    return wxGetOsDescription();
#endif
}

// Get more helpful string for operating system
wxString DataUtilities::GetMoreHelpfulOSVersion(const wxString& os1)
{
    wxString os(os1);
    os.Replace(wxT("Windows NT 5.0"), wxT("Windows 2000"));
    os.Replace(wxT("Windows NT 5.1"), wxT("Windows XP (32-bit)"));
    os.Replace(wxT("Windows NT 5.2"), wxT("Windows XP (64-bit)"));
    os.Replace(wxT("Windows NT 6.0"), wxT("Windows Vista"));
    os.Replace(wxT("Windows NT 6.1"), wxT("Windows 7"));
    os.Replace(wxT("Windows NT 6.2"), wxT("Windows 8+"));
    os.Replace(wxT("Windows NT 6.3"), wxT("Windows 8.1"));
    os.Replace(wxT("Windows NT 10.0"), wxT("Windows 10"));

    // Don't really need this much detail
    int idx = os.Find(wxT(" (build"));
    if (idx != wxNOT_FOUND)
        os = os.Left(idx);
    return os;
}

// Normalize accented characters to Ascii characters
wxString DataUtilities::RemoveAccents(const wxString& str, bool preserveLength)
{
    if (sm_accentNormalizerHashMap.empty())
        InitializeRemoveAccents();

    wxString newStr;
    int i;
    int len = str.Length();
    newStr.Alloc(len);
    bool changed = false;
    for (i = 0; i < len; i++)
    {
        wxString s = str.Mid(i, 1);
        wxGeneralPurposeStringHashMap::iterator entry = sm_accentNormalizerHashMap.find(s);
        if (entry == sm_accentNormalizerHashMap.end() || (preserveLength && entry->second.Length() != 1))
        {
            newStr += s;
        }
        else
        {
            newStr += entry->second;
            changed = true;
        }
    }

    return changed ? newStr : str;
}

#define duADDCHAR(a, b) sm_accentNormalizerHashMap[wxString((wxChar)a)] = b

// Initialize hashmap for removing accents
// See: http://www.brill.com/downloads/Latin-and-IPA.pdf
void DataUtilities::InitializeRemoveAccents()
{
    // lower case a

    duADDCHAR(0x00E1, wxT("a")); // lower a acute
    duADDCHAR(0x00E0, wxT("a")); // lower a grave
    duADDCHAR(0x00E2, wxT("a")); // lower a hat
    duADDCHAR(0x00E4, wxT("a")); // lower a umlaut
    duADDCHAR(0x00E3, wxT("a")); // lower a tilde
    duADDCHAR(0x0101, wxT("a")); // lower a bar
    duADDCHAR(0x0103, wxT("a")); // lower a cup
    duADDCHAR(0x01CE, wxT("a")); // lower a sharper cup
    duADDCHAR(0x00E5, wxT("a")); // lower a circle
    duADDCHAR(0x0201, wxT("a")); // lower a quotes
    duADDCHAR(0x0203, wxT("a"));
    duADDCHAR(0x0227, wxT("a"));
    duADDCHAR(0x1E9A, wxT("a"));
    duADDCHAR(0x1EA3, wxT("a"));
    duADDCHAR(0x2C65, wxT("a"));
    duADDCHAR(0x0105, wxT("a"));
    duADDCHAR(0x1EA1, wxT("a"));
    duADDCHAR(0x1E01, wxT("a"));
    duADDCHAR(0x1D8F, wxT("a"));
    duADDCHAR(0x1D90, wxT("a"));
    duADDCHAR(0x01FB, wxT("a"));
    duADDCHAR(0x1EA5, wxT("a"));
    duADDCHAR(0x1EA7, wxT("a"));
    duADDCHAR(0x1EA9, wxT("a"));
    duADDCHAR(0x1EAB, wxT("a"));
    duADDCHAR(0x1EAD, wxT("a"));
    duADDCHAR(0x1EAF, wxT("a"));
    duADDCHAR(0x1EB1, wxT("a"));
    duADDCHAR(0x1EB3, wxT("a"));
    duADDCHAR(0x1EB5, wxT("a"));
    duADDCHAR(0x1EB7, wxT("a"));
    duADDCHAR(0x01E1, wxT("a"));

    // upper case a

    duADDCHAR(0x00C1, wxT("A"));
    duADDCHAR(0x00C0, wxT("A"));
    duADDCHAR(0x00C2, wxT("A"));
    duADDCHAR(0x00C4, wxT("A"));
    duADDCHAR(0x00C3, wxT("A"));
    duADDCHAR(0x0100, wxT("A"));
    duADDCHAR(0x0102, wxT("A"));
    duADDCHAR(0x01CD, wxT("A"));
    duADDCHAR(0x00C5, wxT("A"));
    duADDCHAR(0x0200, wxT("A"));
    duADDCHAR(0x0202, wxT("A"));
    duADDCHAR(0x0226, wxT("A"));
    duADDCHAR(0x1EA2, wxT("A"));
    duADDCHAR(0x023A, wxT("A"));
    duADDCHAR(0x0104, wxT("A"));
    duADDCHAR(0x1EA0, wxT("A"));
    duADDCHAR(0x1E00, wxT("A"));
    duADDCHAR(0x01FA, wxT("A"));
    duADDCHAR(0x1EA4, wxT("A"));
    duADDCHAR(0x1EA6, wxT("A"));
    duADDCHAR(0x1EA8, wxT("A"));
    duADDCHAR(0x1EAA, wxT("A"));
    duADDCHAR(0x1EAC, wxT("A"));
    duADDCHAR(0x1EAE, wxT("A"));
    duADDCHAR(0x1EB0, wxT("A"));
    duADDCHAR(0x1EB2, wxT("A"));
    duADDCHAR(0x1EB4, wxT("A"));
    duADDCHAR(0x1EB6, wxT("A"));
    duADDCHAR(0x01DE, wxT("A"));
    duADDCHAR(0x01E0, wxT("A"));

    // lower case ae
    duADDCHAR(0x00E6, wxT("ae"));
    duADDCHAR(0x1D02, wxT("ae"));

    // upper case AE
    duADDCHAR(0x00C6, wxT("AE"));

    // lower case aa
    duADDCHAR(0xA733, wxT("aa"));

    // upper case AA
    duADDCHAR(0xA732, wxT("AA"));

    // lower case ao
    duADDCHAR(0xA735, wxT("ao"));

    // upper case AO
    duADDCHAR(0xA734, wxT("AO"));

    // lower case au
    duADDCHAR(0xA737, wxT("au"));

    // upper case AU
    duADDCHAR(0xA736, wxT("AU"));

    // lower case b
    duADDCHAR(0x1E03, wxT("b"));
    duADDCHAR(0x0253, wxT("b"));
    duADDCHAR(0x0183, wxT("b"));
    duADDCHAR(0x0180, wxT("b"));
    duADDCHAR(0x1D6C, wxT("b"));
    duADDCHAR(0x1E05, wxT("b"));
    duADDCHAR(0x1E07, wxT("b"));
    duADDCHAR(0x1D80, wxT("b"));
    duADDCHAR(0x0185, wxT("b"));

    // lower case B
    duADDCHAR(0x1E02, wxT("B"));
    duADDCHAR(0x0181, wxT("B"));
    duADDCHAR(0x0182, wxT("B"));
    duADDCHAR(0x0243, wxT("B"));
    duADDCHAR(0x1E04, wxT("B"));
    duADDCHAR(0x1E06, wxT("B"));
    duADDCHAR(0x0184, wxT("B"));

    // lower case c
    duADDCHAR(0x0107, wxT("c"));
    duADDCHAR(0x0109, wxT("c"));
    duADDCHAR(0x010D, wxT("c"));
    duADDCHAR(0x010B, wxT("c"));
    duADDCHAR(0x0188, wxT("c"));
    duADDCHAR(0x023C, wxT("c"));
    duADDCHAR(0xA73F, wxT("c"));
    duADDCHAR(0x00E7, wxT("c"));
    duADDCHAR(0x0255, wxT("c"));
    duADDCHAR(0x1E09, wxT("c"));

    // upper case C
    duADDCHAR(0x0106, wxT("C"));
    duADDCHAR(0x0108, wxT("C"));
    duADDCHAR(0x010A, wxT("C"));
    duADDCHAR(0x0187, wxT("C"));
    duADDCHAR(0x023B, wxT("C"));
    duADDCHAR(0xA73E, wxT("C"));
    duADDCHAR(0x00C7, wxT("C"));
    duADDCHAR(0x1E08, wxT("C"));

    // lower case d
    duADDCHAR(0x1D05, wxT("d"));
    duADDCHAR(0x1D48, wxT("d"));
    duADDCHAR(0x1E9F, wxT("d"));
    duADDCHAR(0x018D, wxT("d"));
    duADDCHAR(0x010F, wxT("d"));
    duADDCHAR(0x0111, wxT("d"));
    duADDCHAR(0x1D6D, wxT("d"));
    duADDCHAR(0x1E0B, wxT("d"));
    duADDCHAR(0x0257, wxT("d"));
    duADDCHAR(0x1D91, wxT("d"));
    duADDCHAR(0x018C, wxT("d"));
    duADDCHAR(0xA771, wxT("d"));
    duADDCHAR(0x1E0D, wxT("d"));
    duADDCHAR(0x1E0F, wxT("d"));
    duADDCHAR(0x1E11, wxT("d"));
    duADDCHAR(0x1E13, wxT("d"));
    duADDCHAR(0x0256, wxT("d"));
    duADDCHAR(0x0221, wxT("d"));
    duADDCHAR(0x1D81, wxT("d"));

    // upper case D
    duADDCHAR(0x1D30, wxT("D"));
    duADDCHAR(0x010E, wxT("D"));
    duADDCHAR(0x0110, wxT("D"));
    duADDCHAR(0x1E0A, wxT("D"));
    duADDCHAR(0x018A, wxT("D"));
    duADDCHAR(0x018B, wxT("D"));
    duADDCHAR(0x1E0C, wxT("D"));
    duADDCHAR(0x1E0E, wxT("D"));
    duADDCHAR(0x1E10, wxT("D"));
    duADDCHAR(0x1E12, wxT("D"));
    duADDCHAR(0x0189, wxT("D"));

    // db
    duADDCHAR(0x0238, wxT("db"));

    // lower case dz
    duADDCHAR(0x02A3, wxT("dz"));
    duADDCHAR(0x02A5, wxT("dz"));
    duADDCHAR(0x02A4, wxT("dz"));
    duADDCHAR(0x01F3, wxT("dz"));
    duADDCHAR(0x01C6, wxT("dz"));
    
    // upper case Dz
    duADDCHAR(0x01F2, wxT("Dz"));
    duADDCHAR(0x01C5, wxT("Dz"));
    
    // lower case e
    duADDCHAR(0x1D07, wxT("e"));
    duADDCHAR(0x1D49, wxT("e"));
    duADDCHAR(0x2091, wxT("e"));
    duADDCHAR(0x0259, wxT("e"));
    duADDCHAR(0x1D4A, wxT("e"));
    duADDCHAR(0x2094, wxT("e"));
    duADDCHAR(0x01DD, wxT("e"));
    duADDCHAR(0x2C7B, wxT("e"));
    duADDCHAR(0x1D95, wxT("e"));
    duADDCHAR(0x0258, wxT("e"));
    duADDCHAR(0x025A, wxT("e"));
    duADDCHAR(0x025B, wxT("e"));
    duADDCHAR(0x1D4B, wxT("e"));
    duADDCHAR(0x1D93, wxT("e"));
    duADDCHAR(0x1D08, wxT("e"));
    duADDCHAR(0x1D4C, wxT("e"));
    duADDCHAR(0x1D94, wxT("e"));
    duADDCHAR(0x025C, wxT("e"));
    duADDCHAR(0x1D9F, wxT("e"));
    duADDCHAR(0x024D, wxT("e"));
    duADDCHAR(0x025E, wxT("e"));
    duADDCHAR(0x029A, wxT("e"));
    duADDCHAR(0x2C7B, wxT("e"));
    duADDCHAR(0x00E9, wxT("e"));
    duADDCHAR(0x00E8, wxT("e"));
    duADDCHAR(0x00EA, wxT("e"));
    duADDCHAR(0x00EB, wxT("e"));
    duADDCHAR(0x1EBD, wxT("e"));
    duADDCHAR(0x0113, wxT("e"));
    duADDCHAR(0x0115, wxT("e"));
    duADDCHAR(0x011B, wxT("e"));
    duADDCHAR(0x0205, wxT("e"));
    duADDCHAR(0x0207, wxT("e"));
    duADDCHAR(0x0117, wxT("e"));
    duADDCHAR(0x1EBB, wxT("e"));
    duADDCHAR(0x2C78, wxT("e"));
    duADDCHAR(0x0247, wxT("e"));
    duADDCHAR(0x0119, wxT("e"));
    duADDCHAR(0x1EB9, wxT("e"));
    duADDCHAR(0x0229, wxT("e"));
    duADDCHAR(0x1E19, wxT("e"));
    duADDCHAR(0x1E1B, wxT("e"));
    duADDCHAR(0x1D92, wxT("e"));
    duADDCHAR(0x1E17, wxT("e"));
    duADDCHAR(0x1E15, wxT("e"));
    duADDCHAR(0x1E1D, wxT("e"));
    duADDCHAR(0x1EBF, wxT("e"));
    duADDCHAR(0x1EC1, wxT("e"));
    duADDCHAR(0x1EC3, wxT("e"));
    duADDCHAR(0x1EC5, wxT("e"));
    duADDCHAR(0x1EC7, wxT("e"));

    // upper case E
    duADDCHAR(0x1D31, wxT("E"));
    duADDCHAR(0x018F, wxT("E"));
    duADDCHAR(0x1D32, wxT("E"));
    duADDCHAR(0x018E, wxT("E"));
    duADDCHAR(0x0190, wxT("E"));
    duADDCHAR(0x00C9, wxT("E"));
    duADDCHAR(0x00C8, wxT("E"));
    duADDCHAR(0x00CA, wxT("E"));
    duADDCHAR(0x00CB, wxT("E"));
    duADDCHAR(0x1EBC, wxT("E"));
    duADDCHAR(0x0112, wxT("E"));
    duADDCHAR(0x0114, wxT("E"));
    duADDCHAR(0x011A, wxT("E"));
    duADDCHAR(0x0204, wxT("E"));
    duADDCHAR(0x0206, wxT("E"));
    duADDCHAR(0x0116, wxT("E"));
    duADDCHAR(0x1EBA, wxT("E"));
    duADDCHAR(0x0246, wxT("E"));
    duADDCHAR(0x0118, wxT("E"));
    duADDCHAR(0x1EB8, wxT("E"));
    duADDCHAR(0x0228, wxT("E"));
    duADDCHAR(0x1E18, wxT("E"));
    duADDCHAR(0x1E1A, wxT("E"));
    duADDCHAR(0x1E16, wxT("E"));
    duADDCHAR(0x1E14, wxT("E"));
    duADDCHAR(0x1E1C, wxT("E"));
    duADDCHAR(0x1EBE, wxT("E"));
    duADDCHAR(0x1EC0, wxT("E"));
    duADDCHAR(0x1EC2, wxT("E"));
    duADDCHAR(0x1EC4, wxT("E"));

    // lower case f
    duADDCHAR(0xA730, wxT("f"));
    duADDCHAR(0x1DA0, wxT("f"));
    duADDCHAR(0x0192, wxT("f"));
    duADDCHAR(0x025F, wxT("f"));
    duADDCHAR(0x1DA1, wxT("f"));
    duADDCHAR(0x0278, wxT("f"));
    duADDCHAR(0x2C77, wxT("f"));
    duADDCHAR(0x1E1F, wxT("f"));
    duADDCHAR(0x1D6E, wxT("f"));
    duADDCHAR(0x1D82, wxT("f"));
    duADDCHAR(0x02A9, wxT("f"));

    // upper case F
    duADDCHAR(0x0191, wxT("F"));
    duADDCHAR(0xA7FB, wxT("F"));
    duADDCHAR(0x1E1E, wxT("F"));

    // lower case g
    duADDCHAR(0x0067, wxT("g"));
    duADDCHAR(0x0261, wxT("g"));
    duADDCHAR(0x1DA2, wxT("g"));
    duADDCHAR(0x1D79, wxT("g"));
    duADDCHAR(0x0262, wxT("g"));
    duADDCHAR(0x1D4D, wxT("g"));
    duADDCHAR(0x1D77, wxT("g"));
    duADDCHAR(0x0263, wxT("g"));
    duADDCHAR(0x02E0, wxT("g"));
    duADDCHAR(0x0264, wxT("g"));

    // upper case G
    duADDCHAR(0xA77D, wxT("G"));
    duADDCHAR(0x1D33, wxT("G"));
    duADDCHAR(0x0194, wxT("G"));
    duADDCHAR(0x01F4, wxT("G"));
    duADDCHAR(0x011C, wxT("G"));
    duADDCHAR(0x1E20, wxT("G"));
    duADDCHAR(0x011E, wxT("G"));
    duADDCHAR(0x01E6, wxT("G"));
    duADDCHAR(0x0120, wxT("G"));
    duADDCHAR(0x0193, wxT("G"));
    duADDCHAR(0x0122, wxT("G"));
    duADDCHAR(0x01E4, wxT("G"));

    // lower case h
    duADDCHAR(0x0265, wxT("h"));
    duADDCHAR(0x1DA3, wxT("h"));
    duADDCHAR(0x02A3, wxT("h"));
    duADDCHAR(0x02AF, wxT("h"));
    duADDCHAR(0x029C, wxT("h"));
    duADDCHAR(0x02B0, wxT("h"));
    duADDCHAR(0x2C76, wxT("h"));
    duADDCHAR(0x0125, wxT("h"));
    duADDCHAR(0x1E27, wxT("h"));
    duADDCHAR(0x021F, wxT("h"));
    duADDCHAR(0x1E23, wxT("h"));
    duADDCHAR(0x0127, wxT("h"));
    duADDCHAR(0x0266, wxT("h"));
    duADDCHAR(0x02B1, wxT("h"));
    duADDCHAR(0x0267, wxT("h"));
    duADDCHAR(0xA727, wxT("h"));
    duADDCHAR(0x1E25, wxT("h"));
    duADDCHAR(0x1E29, wxT("h"));
    duADDCHAR(0x2C68, wxT("h"));
    duADDCHAR(0x1E2B, wxT("h"));
    duADDCHAR(0x1E96, wxT("h"));
    duADDCHAR(0x0195, wxT("h"));

    // upper case H
    duADDCHAR(0x1D34, wxT("H"));
    duADDCHAR(0x2C75, wxT("H"));
    duADDCHAR(0x0124, wxT("H"));
    duADDCHAR(0x1E26, wxT("H"));
    duADDCHAR(0x021E, wxT("H"));
    duADDCHAR(0x1E22, wxT("H"));
    duADDCHAR(0x0126, wxT("H"));
    duADDCHAR(0xA726, wxT("H"));
    duADDCHAR(0x1E24, wxT("H"));
    duADDCHAR(0x2C67, wxT("H"));
    duADDCHAR(0x1E2A, wxT("H"));
    duADDCHAR(0x01F6, wxT("H"));

    // lower case i
    duADDCHAR(0x2071, wxT("i"));
    duADDCHAR(0x026A, wxT("i"));
    duADDCHAR(0x1DA6, wxT("i"));
    duADDCHAR(0x1D7B, wxT("i"));
    duADDCHAR(0x1DA7, wxT("i"));
    duADDCHAR(0x1D62, wxT("i"));
    duADDCHAR(0x1D09, wxT("i"));
    duADDCHAR(0x1D4E, wxT("i"));
    duADDCHAR(0x0131, wxT("i"));
    duADDCHAR(0x0130, wxT("i"));
    duADDCHAR(0x0269, wxT("i"));
    duADDCHAR(0x1DA5, wxT("i"));
    duADDCHAR(0x1D7C, wxT("i"));
    duADDCHAR(0x00ED, wxT("i"));
    duADDCHAR(0x00EC, wxT("i"));
    duADDCHAR(0x00EE, wxT("i"));
    duADDCHAR(0x00EF, wxT("i"));
    duADDCHAR(0x0129, wxT("i"));
    duADDCHAR(0x012B, wxT("i"));
    duADDCHAR(0x012D, wxT("i"));
    duADDCHAR(0x01D0, wxT("i"));
    duADDCHAR(0x0209, wxT("i"));
    duADDCHAR(0x020B, wxT("i"));
    duADDCHAR(0x1EC9, wxT("i"));
    duADDCHAR(0x0268, wxT("i"));
    duADDCHAR(0x1DA4, wxT("i"));
    duADDCHAR(0x012F, wxT("i"));
    duADDCHAR(0x1ECB, wxT("i"));
    duADDCHAR(0x1E2D, wxT("i"));
    duADDCHAR(0x1D96, wxT("i"));
    duADDCHAR(0x1E2F, wxT("i"));

    // upper case I
    duADDCHAR(0x1D35, wxT("I"));
    duADDCHAR(0x0197, wxT("I"));
    duADDCHAR(0xA7FE, wxT("I"));
    duADDCHAR(0x0196, wxT("I"));
    duADDCHAR(0x00CD, wxT("I"));
    duADDCHAR(0x00CC, wxT("I"));
    duADDCHAR(0x00CE, wxT("I"));
    duADDCHAR(0x00CF, wxT("I"));
    duADDCHAR(0x0128, wxT("I"));
    duADDCHAR(0x012A, wxT("I"));
    duADDCHAR(0x012C, wxT("I"));
    duADDCHAR(0x01CF, wxT("I"));
    duADDCHAR(0x0208, wxT("I"));
    duADDCHAR(0x020A, wxT("I"));
    duADDCHAR(0x1EC8, wxT("I"));
    duADDCHAR(0x0197, wxT("I"));
    duADDCHAR(0x012E, wxT("I"));
    duADDCHAR(0x1ECA, wxT("I"));
    duADDCHAR(0x1E2C, wxT("I"));
    duADDCHAR(0x1E2E, wxT("I"));

    // lower case ij
    duADDCHAR(0x0133, wxT("ij"));

    // upper case IJ
    duADDCHAR(0x0132, wxT("IJ"));

    // lower case j
    duADDCHAR(0x1D0A, wxT("j"));
    duADDCHAR(0x02B2, wxT("j"));
    duADDCHAR(0x2C7C, wxT("j"));
    duADDCHAR(0x0237, wxT("j"));
    duADDCHAR(0x025F, wxT("j"));
    duADDCHAR(0x1DA1, wxT("j"));
    duADDCHAR(0x0135, wxT("j"));
    duADDCHAR(0x01F0, wxT("j"));
    duADDCHAR(0x0249, wxT("j"));
    duADDCHAR(0x029D, wxT("j"));
    duADDCHAR(0x1DA8, wxT("j"));

    // upper case J
    duADDCHAR(0x1D36, wxT("J"));
    duADDCHAR(0x0134, wxT("J"));
    duADDCHAR(0x0248, wxT("J"));

    // lower case k
    duADDCHAR(0x1D0B, wxT("k"));
    duADDCHAR(0x1D4F, wxT("k"));
    duADDCHAR(0x029E, wxT("k"));
    duADDCHAR(0x0138, wxT("k"));
    duADDCHAR(0x1E31, wxT("k"));
    duADDCHAR(0x01E9, wxT("k"));
    duADDCHAR(0x0199, wxT("k"));
    duADDCHAR(0xA741, wxT("k"));
    duADDCHAR(0xA743, wxT("k"));
    duADDCHAR(0xA745, wxT("k"));
    duADDCHAR(0x1E33, wxT("k"));
    duADDCHAR(0x1E35, wxT("k"));
    duADDCHAR(0x0137, wxT("k"));
    duADDCHAR(0x1D84, wxT("k"));
    duADDCHAR(0x2C6A, wxT("k"));

    // upper case K
    duADDCHAR(0x1D37, wxT("K"));
    duADDCHAR(0x1E30, wxT("K"));
    duADDCHAR(0x01E8, wxT("K"));
    duADDCHAR(0x0198, wxT("K"));
    duADDCHAR(0xA740, wxT("K"));
    duADDCHAR(0xA742, wxT("K"));
    duADDCHAR(0xA744, wxT("K"));
    duADDCHAR(0x1E32, wxT("K"));
    duADDCHAR(0x1E34, wxT("K"));
    duADDCHAR(0x0136, wxT("K"));
    duADDCHAR(0x2C69, wxT("K"));

    // lower case l
    duADDCHAR(0x029F, wxT("l"));
    duADDCHAR(0x1DAB, wxT("l"));
    duADDCHAR(0x02E1, wxT("l"));
    duADDCHAR(0xA747, wxT("l"));
    duADDCHAR(0x013A, wxT("l"));
    duADDCHAR(0x013E, wxT("l"));
    duADDCHAR(0x0140, wxT("l"));
    duADDCHAR(0xA749, wxT("l"));
    duADDCHAR(0x0142, wxT("l"));
    duADDCHAR(0x1D0C, wxT("l"));
    duADDCHAR(0x019A, wxT("l"));
    duADDCHAR(0x026B, wxT("l"));
    duADDCHAR(0x026C, wxT("l"));
    duADDCHAR(0x2C61, wxT("l"));
    duADDCHAR(0xA772, wxT("l"));
    duADDCHAR(0x1E37, wxT("l"));
    duADDCHAR(0x013C, wxT("l"));
    duADDCHAR(0x1E3B, wxT("l"));
    duADDCHAR(0x1E3D, wxT("l"));
    duADDCHAR(0x0234, wxT("l"));
    duADDCHAR(0x1D85, wxT("l"));
    duADDCHAR(0x1DAA, wxT("l"));
    duADDCHAR(0x026D, wxT("l"));
    duADDCHAR(0x1DA9, wxT("l"));
    duADDCHAR(0x1E39, wxT("l"));
    duADDCHAR(0x019B, wxT("l"));

    // upper case L
    duADDCHAR(0x1D38, wxT("L"));
    duADDCHAR(0xA746, wxT("L"));
    duADDCHAR(0x0139, wxT("L"));
    duADDCHAR(0x013D, wxT("L"));
    duADDCHAR(0x013F, wxT("L"));
    duADDCHAR(0xA748, wxT("L"));
    duADDCHAR(0x0141, wxT("L"));
    duADDCHAR(0x023D, wxT("L"));
    duADDCHAR(0x2C62, wxT("L"));
    duADDCHAR(0x2C60, wxT("L"));
    duADDCHAR(0x1E36, wxT("L"));
    duADDCHAR(0x013B, wxT("L"));
    duADDCHAR(0x1E3A, wxT("L"));
    duADDCHAR(0x1E3C, wxT("L"));
    duADDCHAR(0x1E38, wxT("L"));

    // lower case ll
    duADDCHAR(0x1EFB, wxT("ll"));

    // upper case ll
    duADDCHAR(0x1EFA, wxT("LL"));

    // ls
    duADDCHAR(0x02AA, wxT("ls"));

    // lz
    duADDCHAR(0x02AB, wxT("lz"));
    duADDCHAR(0x02AE, wxT("lz"));

    // lj
    duADDCHAR(0x01C9, wxT("lj"));
    duADDCHAR(0x01C8, wxT("Lj"));

    // lower case m
    duADDCHAR(0x1D0D, wxT("m"));
    duADDCHAR(0x1D50, wxT("m"));
    duADDCHAR(0x026F, wxT("m"));
    duADDCHAR(0x1D5A, wxT("m"));
    duADDCHAR(0x0270, wxT("m"));
    duADDCHAR(0x1DAD, wxT("m"));
    duADDCHAR(0x1D1F, wxT("m"));
    duADDCHAR(0x1E3F, wxT("m"));
    duADDCHAR(0x1E41, wxT("m"));
    duADDCHAR(0x1D6F, wxT("m"));
    duADDCHAR(0xA773, wxT("m"));
    duADDCHAR(0x1E43, wxT("m"));
    duADDCHAR(0x0271, wxT("m"));
    duADDCHAR(0x1DAC, wxT("m"));
    duADDCHAR(0x1D86, wxT("m"));

    // upper case M
    duADDCHAR(0xA7FD, wxT("M"));
    duADDCHAR(0x1D39, wxT("M"));
    duADDCHAR(0x019C, wxT("M"));
    duADDCHAR(0xA7FF, wxT("M"));
    duADDCHAR(0x1E3E, wxT("M"));
    duADDCHAR(0x1E40, wxT("M"));
    duADDCHAR(0x1E42, wxT("M"));
    duADDCHAR(0x2C6E, wxT("M"));

    // lower case n
    duADDCHAR(0x0274, wxT("n"));
    duADDCHAR(0x207F, wxT("n"));
    duADDCHAR(0x1DB0, wxT("n"));
    duADDCHAR(0x1D0E, wxT("n"));
    duADDCHAR(0x0144, wxT("n"));
    duADDCHAR(0x01F9, wxT("n"));
    duADDCHAR(0x00F1, wxT("n"));
    duADDCHAR(0x0148, wxT("n"));
    duADDCHAR(0x1E45, wxT("n"));
    duADDCHAR(0x0149, wxT("n"));
    duADDCHAR(0x1D70, wxT("n"));
    duADDCHAR(0xA774, wxT("n"));
    duADDCHAR(0x1E47, wxT("n"));
    duADDCHAR(0x1E49, wxT("n"));
    duADDCHAR(0x0146, wxT("n"));
    duADDCHAR(0x1E4B, wxT("n"));
    duADDCHAR(0x0235, wxT("n"));
    duADDCHAR(0x1D87, wxT("n"));
    duADDCHAR(0x014B, wxT("n"));
    duADDCHAR(0x1D51, wxT("n"));
    duADDCHAR(0x0273, wxT("n"));
    duADDCHAR(0x1DAF, wxT("n"));
    duADDCHAR(0x0272, wxT("n"));
    duADDCHAR(0x1DAE, wxT("n"));
    duADDCHAR(0x019E, wxT("n"));

    // upper case N
    duADDCHAR(0x1D3A, wxT("N"));
    duADDCHAR(0x1D3B, wxT("N"));
    duADDCHAR(0x0143, wxT("N"));
    duADDCHAR(0x01F8, wxT("N"));
    duADDCHAR(0x00D1, wxT("N"));
    duADDCHAR(0x0147, wxT("N"));
    duADDCHAR(0x1E44, wxT("N"));
    duADDCHAR(0x1E46, wxT("N"));
    duADDCHAR(0x1E48, wxT("N"));
    duADDCHAR(0x0145, wxT("N"));
    duADDCHAR(0x1E4A, wxT("N"));
    duADDCHAR(0x014A, wxT("N"));
    duADDCHAR(0x019D, wxT("N"));
    duADDCHAR(0x0220, wxT("N"));

    // nj
    duADDCHAR(0x01CC, wxT("nj"));
    duADDCHAR(0x01CB, wxT("Nj"));

    // lower case o
    duADDCHAR(0x1D0F, wxT("o"));
    duADDCHAR(0x1D52, wxT("o"));
    duADDCHAR(0x2092, wxT("o"));
    duADDCHAR(0x1D11, wxT("o"));
    duADDCHAR(0x1D13, wxT("o"));
    duADDCHAR(0x1D12, wxT("o"));
    duADDCHAR(0x0254, wxT("o"));
    duADDCHAR(0x1D10, wxT("o"));
    duADDCHAR(0x1D53, wxT("o"));
    duADDCHAR(0x1D97, wxT("o"));
    duADDCHAR(0x1D16, wxT("o"));
    duADDCHAR(0x1D54, wxT("o"));
    duADDCHAR(0x1D17, wxT("o"));
    duADDCHAR(0x1D55, wxT("o"));
    duADDCHAR(0x0277, wxT("o"));
    duADDCHAR(0x00F3, wxT("o"));
    duADDCHAR(0x00F2, wxT("o"));
    duADDCHAR(0x00F6, wxT("o"));
    duADDCHAR(0x00F5, wxT("o"));
    duADDCHAR(0x014D, wxT("o"));
    duADDCHAR(0x014F, wxT("o"));
    duADDCHAR(0x01D2, wxT("o"));
    duADDCHAR(0x0151, wxT("o"));
    duADDCHAR(0x020D, wxT("o"));
    duADDCHAR(0x020F, wxT("o"));
    duADDCHAR(0x022F, wxT("o"));
    duADDCHAR(0x1ECF, wxT("o"));
    duADDCHAR(0x01A1, wxT("o"));
    duADDCHAR(0xA74D, wxT("o"));
    duADDCHAR(0x00F8, wxT("o"));
    duADDCHAR(0x01FF, wxT("o"));
    duADDCHAR(0x0275, wxT("o"));
    duADDCHAR(0x1DB1, wxT("o"));
    duADDCHAR(0xA74B, wxT("o"));
    duADDCHAR(0x2C7A, wxT("o"));
    duADDCHAR(0x01EB, wxT("o"));
    duADDCHAR(0x01ED, wxT("o"));
    duADDCHAR(0x1ECD, wxT("o"));
    duADDCHAR(0x1ED1, wxT("o"));
    duADDCHAR(0x1ED3, wxT("o"));
    duADDCHAR(0x1ED5, wxT("o"));
    duADDCHAR(0x1ED7, wxT("o"));
    duADDCHAR(0x1ED9, wxT("o"));
    duADDCHAR(0x1EDB, wxT("o"));
    duADDCHAR(0x1EDD, wxT("o"));
    duADDCHAR(0x1EDF, wxT("o"));
    duADDCHAR(0x1EE1, wxT("o"));
    duADDCHAR(0x1EE3, wxT("o"));
    duADDCHAR(0x1E53, wxT("o"));
    duADDCHAR(0x1E51, wxT("o"));
    duADDCHAR(0x022B, wxT("o"));
    duADDCHAR(0x0231, wxT("o"));
    duADDCHAR(0x1E4D, wxT("o"));
    duADDCHAR(0x1E4F, wxT("o"));
    duADDCHAR(0x022D, wxT("o"));

    // upper case O
    duADDCHAR(0x1D3C, wxT("O"));
    duADDCHAR(0x0186, wxT("O"));
    duADDCHAR(0x00D3, wxT("O"));
    duADDCHAR(0x00D2, wxT("O"));
    duADDCHAR(0x00D4, wxT("O"));
    duADDCHAR(0x00D6, wxT("O"));
    duADDCHAR(0x00D5, wxT("O"));
    duADDCHAR(0x014C, wxT("O"));
    duADDCHAR(0x014E, wxT("O"));
    duADDCHAR(0x01D1, wxT("O"));
    duADDCHAR(0x0150, wxT("O"));
    duADDCHAR(0x020C, wxT("O"));
    duADDCHAR(0x020E, wxT("O"));
    duADDCHAR(0x022E, wxT("O"));
    duADDCHAR(0x1ECE, wxT("O"));
    duADDCHAR(0x01A0, wxT("O"));
    duADDCHAR(0xA74C, wxT("O"));
    duADDCHAR(0x00D8, wxT("O"));
    duADDCHAR(0x01FE, wxT("O"));
    duADDCHAR(0x019F, wxT("O"));
    duADDCHAR(0xA74A, wxT("O"));
    duADDCHAR(0x01EA, wxT("O"));
    duADDCHAR(0x01EC, wxT("O"));
    duADDCHAR(0x1ECC, wxT("O"));
    duADDCHAR(0x1ED0, wxT("O"));
    duADDCHAR(0x1ED2, wxT("O"));
    duADDCHAR(0x1ED4, wxT("O"));
    duADDCHAR(0x1ED6, wxT("O"));
    duADDCHAR(0x1ED8, wxT("O"));
    duADDCHAR(0x1EDA, wxT("O"));
    duADDCHAR(0x1EDC, wxT("O"));
    duADDCHAR(0x1EDE, wxT("O"));
    duADDCHAR(0x1EE0, wxT("O"));
    duADDCHAR(0x1EE2, wxT("O"));
    duADDCHAR(0x1E52, wxT("O"));
    duADDCHAR(0x1E50, wxT("O"));
    duADDCHAR(0x022A, wxT("O"));
    duADDCHAR(0x0230, wxT("O"));
    duADDCHAR(0x1E4C, wxT("O"));
    duADDCHAR(0x1E4E, wxT("O"));
    duADDCHAR(0x022C, wxT("O"));

    // oe
    duADDCHAR(0x0153, wxT("oe"));
    duADDCHAR(0x0152, wxT("OE"));

    // lower case p
    duADDCHAR(0x1D18, wxT("p"));
    duADDCHAR(0x1D56, wxT("p"));
    duADDCHAR(0x1E55, wxT("p"));
    duADDCHAR(0x1E57, wxT("p"));
    duADDCHAR(0x01A5, wxT("p"));
    duADDCHAR(0x1D7D, wxT("p"));
    duADDCHAR(0xA751, wxT("p"));
    duADDCHAR(0x1D71, wxT("p"));
    duADDCHAR(0x1D88, wxT("p"));
    duADDCHAR(0xA753, wxT("p"));
    duADDCHAR(0xA755, wxT("p"));

    // upper case P
    duADDCHAR(0xA7FC, wxT("P"));
    duADDCHAR(0x1D3E, wxT("P"));
    duADDCHAR(0x1E54, wxT("P"));
    duADDCHAR(0x1E56, wxT("P"));
    duADDCHAR(0x01A4, wxT("P"));
    duADDCHAR(0x2C63, wxT("P"));
    duADDCHAR(0xA750, wxT("P"));
    duADDCHAR(0xA752, wxT("P"));
    duADDCHAR(0xA754, wxT("P"));

    // lower case q
    duADDCHAR(0x02A0, wxT("q"));
    duADDCHAR(0x024B, wxT("q"));
    duADDCHAR(0xA757, wxT("q"));
    duADDCHAR(0x0239, wxT("q"));
    
    // upper case Q
    duADDCHAR(0x024A, wxT("Q"));
    duADDCHAR(0xA756, wxT("Q"));
    duADDCHAR(0xA758, wxT("Q"));

    // lower case r
    duADDCHAR(0x0280, wxT("r"));
    duADDCHAR(0x02B3, wxT("r"));
    duADDCHAR(0x0279, wxT("r"));
    duADDCHAR(0x02B4, wxT("r"));
    duADDCHAR(0x1D19, wxT("r"));
    duADDCHAR(0x1D1A, wxT("r"));
    duADDCHAR(0x0281, wxT("r"));
    duADDCHAR(0x02B6, wxT("r"));
    duADDCHAR(0x1D63, wxT("r"));
    duADDCHAR(0x027E, wxT("r"));
    duADDCHAR(0xA75B, wxT("r"));
    duADDCHAR(0xA75D, wxT("r"));
    duADDCHAR(0x0155, wxT("r"));
    duADDCHAR(0x0159, wxT("r"));
    duADDCHAR(0x0211, wxT("r"));
    duADDCHAR(0x0213, wxT("r"));
    duADDCHAR(0x1E59, wxT("r"));
    duADDCHAR(0x024D, wxT("r"));
    duADDCHAR(0x1D72, wxT("r"));
    duADDCHAR(0x1D73, wxT("r"));
    duADDCHAR(0xA775, wxT("r"));
    duADDCHAR(0xA776, wxT("r"));
    duADDCHAR(0x1E5B, wxT("r"));
    duADDCHAR(0x1E5F, wxT("r"));
    duADDCHAR(0x0157, wxT("r"));
    duADDCHAR(0x1D89, wxT("r"));
    duADDCHAR(0x027C, wxT("r"));
    duADDCHAR(0x027D, wxT("r"));
    duADDCHAR(0x027F, wxT("r"));
    duADDCHAR(0x027A, wxT("r"));
    duADDCHAR(0x2C79, wxT("r"));
    duADDCHAR(0x027B, wxT("r"));
    duADDCHAR(0x1E5D, wxT("r"));

    // upper case R
    duADDCHAR(0x01A6, wxT("R"));
    duADDCHAR(0x1D3F, wxT("R"));
    duADDCHAR(0xA75A, wxT("R"));
    duADDCHAR(0xA75C, wxT("R"));
    duADDCHAR(0x0154, wxT("R"));
    duADDCHAR(0x0158, wxT("R"));
    duADDCHAR(0x0210, wxT("R"));
    duADDCHAR(0x0212, wxT("R"));
    duADDCHAR(0x1E58, wxT("R"));
    duADDCHAR(0x024C, wxT("R"));
    duADDCHAR(0x1E5A, wxT("R"));
    duADDCHAR(0x1E5E, wxT("R"));
    duADDCHAR(0x0156, wxT("R"));
    duADDCHAR(0x2C64, wxT("R"));
    duADDCHAR(0x1E5C, wxT("R"));

    // lower case s
    duADDCHAR(0xA731, wxT("s"));
    duADDCHAR(0x02E2, wxT("s"));
    duADDCHAR(0x01A8, wxT("s"));
    duADDCHAR(0x017F, wxT("s"));
    duADDCHAR(0x1E9B, wxT("s"));
    duADDCHAR(0x1E9D, wxT("s"));
    duADDCHAR(0x1E9C, wxT("s"));
    duADDCHAR(0x015B, wxT("s"));
    duADDCHAR(0x015D, wxT("s"));
    duADDCHAR(0x0161, wxT("s"));
    duADDCHAR(0x1E61, wxT("s"));
    duADDCHAR(0x1D74, wxT("s"));
    duADDCHAR(0x1E63, wxT("s"));
    duADDCHAR(0x015F, wxT("s"));
    duADDCHAR(0x0219, wxT("s"));
    duADDCHAR(0x023F, wxT("s"));
    duADDCHAR(0x0282, wxT("s"));
    duADDCHAR(0x1DB3, wxT("s"));
    duADDCHAR(0x1D8A, wxT("s"));
    duADDCHAR(0x0283, wxT("s"));
    duADDCHAR(0x1DB4, wxT("s"));
    duADDCHAR(0x0284, wxT("s"));
    duADDCHAR(0x0286, wxT("s"));
    duADDCHAR(0x1D8B, wxT("s"));
    duADDCHAR(0x1D98, wxT("s"));
    duADDCHAR(0x0285, wxT("s"));
    duADDCHAR(0x01AA, wxT("s"));
    duADDCHAR(0x1E65, wxT("s"));
    duADDCHAR(0x1E67, wxT("s"));
    duADDCHAR(0x1E69, wxT("s"));

    // upper case S
    duADDCHAR(0x01A7, wxT("S"));
    duADDCHAR(0x015A, wxT("S"));
    duADDCHAR(0x015C, wxT("S"));
    duADDCHAR(0x0160, wxT("S"));
    duADDCHAR(0x1E60, wxT("S"));
    duADDCHAR(0x1E62, wxT("S"));
    duADDCHAR(0x015E, wxT("S"));
    duADDCHAR(0x0218, wxT("S"));
    duADDCHAR(0x2C7E, wxT("S"));
    duADDCHAR(0x01A9, wxT("S"));
    duADDCHAR(0x1E64, wxT("S"));
    duADDCHAR(0x1E66, wxT("S"));

    // ss
    duADDCHAR(0x00DF, wxT("ss"));
    duADDCHAR(0x1E68, wxT("SS"));

    // lower case t
    duADDCHAR(0x1D1B, wxT("t"));
    duADDCHAR(0x1D57, wxT("t"));
    duADDCHAR(0x0287, wxT("t"));
    duADDCHAR(0x1E97, wxT("t"));
    duADDCHAR(0x0165, wxT("t"));
    duADDCHAR(0x1E6B, wxT("t"));
    duADDCHAR(0x01AD, wxT("t"));
    duADDCHAR(0x0167, wxT("t"));
    duADDCHAR(0x1D75, wxT("t"));
    duADDCHAR(0x2C66, wxT("t"));
    duADDCHAR(0xA777, wxT("t"));
    duADDCHAR(0x0163, wxT("t"));
    duADDCHAR(0x1E6D, wxT("t"));
    duADDCHAR(0x1E6F, wxT("t"));
    duADDCHAR(0x021B, wxT("t"));
    duADDCHAR(0x1E71, wxT("t"));
    duADDCHAR(0x0236, wxT("t"));
    duADDCHAR(0x01AB, wxT("t"));
    duADDCHAR(0x1DB5, wxT("t"));
    duADDCHAR(0x0288, wxT("t"));

    // upper case T
    duADDCHAR(0x1D40, wxT("T"));
    duADDCHAR(0x0164, wxT("T"));
    duADDCHAR(0x1E6A, wxT("T"));
    duADDCHAR(0x01AC, wxT("T"));
    duADDCHAR(0x0166, wxT("T"));
    duADDCHAR(0x023E, wxT("T"));
    duADDCHAR(0x0162, wxT("T"));
    duADDCHAR(0x1E6C, wxT("T"));
    duADDCHAR(0x1E6E, wxT("T"));
    duADDCHAR(0x021A, wxT("T"));
    duADDCHAR(0x1E70, wxT("T"));
    duADDCHAR(0x01AE, wxT("T"));

    // ts
    duADDCHAR(0x02A6, wxT("ts"));

    // lower case u
    duADDCHAR(0x1D1C, wxT("u"));
    duADDCHAR(0x1DB8, wxT("u"));
    duADDCHAR(0x1D7E, wxT("u"));
    duADDCHAR(0x1D58, wxT("u"));
    duADDCHAR(0x1D64, wxT("u"));
    duADDCHAR(0x1D1D, wxT("u"));
    duADDCHAR(0x1D59, wxT("u"));
    duADDCHAR(0x028A, wxT("u"));
    duADDCHAR(0x1DB7, wxT("u"));
    duADDCHAR(0x1D7F, wxT("u"));
    duADDCHAR(0x00FA, wxT("u"));
    duADDCHAR(0x00F9, wxT("u"));
    duADDCHAR(0x00FB, wxT("u"));
    duADDCHAR(0x00FC, wxT("u"));
    duADDCHAR(0x1D1E, wxT("u"));
    duADDCHAR(0x0169, wxT("u"));
    duADDCHAR(0x016B, wxT("u"));
    duADDCHAR(0x016D, wxT("u"));
    duADDCHAR(0x01D4, wxT("u"));
    duADDCHAR(0x016F, wxT("u"));
    duADDCHAR(0x0171, wxT("u"));
    duADDCHAR(0x0215, wxT("u"));
    duADDCHAR(0x0217, wxT("u"));
    duADDCHAR(0x1EE7, wxT("u"));
    duADDCHAR(0x01B0, wxT("u"));
    duADDCHAR(0x0289, wxT("u"));
    duADDCHAR(0x1DB6, wxT("u"));
    duADDCHAR(0x0173, wxT("u"));
    duADDCHAR(0x1E73, wxT("u"));
    duADDCHAR(0x1E75, wxT("u"));
    duADDCHAR(0x1E77, wxT("u"));
    duADDCHAR(0x1EE5, wxT("u"));
    duADDCHAR(0x1D99, wxT("u"));
    duADDCHAR(0x01D6, wxT("u"));
    duADDCHAR(0x01D8, wxT("u"));
    duADDCHAR(0x01DA, wxT("u"));
    duADDCHAR(0x01DC, wxT("u"));
    duADDCHAR(0x1E79, wxT("u"));
    duADDCHAR(0x1E7B, wxT("u"));
    duADDCHAR(0x1EE9, wxT("u"));
    duADDCHAR(0x1EEB, wxT("u"));
    duADDCHAR(0x1EED, wxT("u"));
    duADDCHAR(0x1EEF, wxT("u"));
    duADDCHAR(0x1EF1, wxT("u"));

    // upper case U
    duADDCHAR(0x1D41, wxT("U"));
    duADDCHAR(0x01B1, wxT("U"));
    duADDCHAR(0x00DA, wxT("U"));
    duADDCHAR(0x00D9, wxT("U"));
    duADDCHAR(0x00DB, wxT("U"));
    duADDCHAR(0x00DC, wxT("U"));
    duADDCHAR(0x0168, wxT("U"));
    duADDCHAR(0x016A, wxT("U"));
    duADDCHAR(0x016C, wxT("U"));
    duADDCHAR(0x01D3, wxT("U"));
    duADDCHAR(0x016E, wxT("U"));
    duADDCHAR(0x0170, wxT("U"));
    duADDCHAR(0x0214, wxT("U"));
    duADDCHAR(0x0216, wxT("U"));
    duADDCHAR(0x1EE6, wxT("U"));
    duADDCHAR(0x01AF, wxT("U"));
    duADDCHAR(0x0244, wxT("U"));
    duADDCHAR(0x0172, wxT("U"));
    duADDCHAR(0x1E72, wxT("U"));
    duADDCHAR(0x1E74, wxT("U"));
    duADDCHAR(0x1E76, wxT("U"));
    duADDCHAR(0x1EE4, wxT("U"));
    duADDCHAR(0x01D5, wxT("U"));
    duADDCHAR(0x01D7, wxT("U"));
    duADDCHAR(0x01D9, wxT("U"));
    duADDCHAR(0x01DB, wxT("U"));
    duADDCHAR(0x1E78, wxT("U"));
    duADDCHAR(0x1EE8, wxT("U"));
    duADDCHAR(0x1EEA, wxT("U"));
    duADDCHAR(0x1EEC, wxT("U"));
    duADDCHAR(0x1EEE, wxT("U"));

    // ue
    duADDCHAR(0x1D6B, wxT("ue"));

    // lower case v
    duADDCHAR(0x1D20, wxT("v"));
    duADDCHAR(0x1D5B, wxT("v"));
    duADDCHAR(0x1D65, wxT("v"));
    duADDCHAR(0x028C, wxT("v"));
    duADDCHAR(0x1DBA, wxT("v"));
    duADDCHAR(0x028B, wxT("v"));
    duADDCHAR(0x1DB9, wxT("v"));
    duADDCHAR(0x1EFD, wxT("v"));
    duADDCHAR(0x2C71, wxT("v"));
    duADDCHAR(0x1E7D, wxT("v"));
    duADDCHAR(0xA75F, wxT("v"));
    duADDCHAR(0x1E7F, wxT("v"));
    duADDCHAR(0x2C74, wxT("v"));
    duADDCHAR(0x1D8C, wxT("v"));

    // upper case V
    duADDCHAR(0x2C7D, wxT("V"));
    duADDCHAR(0x0245, wxT("V"));
    duADDCHAR(0x01B2, wxT("V"));
    duADDCHAR(0x1EFC, wxT("V"));
    duADDCHAR(0x1E7C, wxT("V"));
    duADDCHAR(0xA75E, wxT("V"));
    duADDCHAR(0x1E7E, wxT("V"));

    // lower case w
    duADDCHAR(0x1D21, wxT("w"));
    duADDCHAR(0x02B7, wxT("w"));
    duADDCHAR(0x028D, wxT("w"));
    duADDCHAR(0x1E83, wxT("w"));
    duADDCHAR(0x1E81, wxT("w"));
    duADDCHAR(0x0175, wxT("w"));
    duADDCHAR(0x1E85, wxT("w"));
    duADDCHAR(0x1E98, wxT("w"));
    duADDCHAR(0x1E87, wxT("w"));
    duADDCHAR(0x2C73, wxT("w"));
    duADDCHAR(0x1E89, wxT("w"));
    duADDCHAR(0x02AC, wxT("w"));

    // upper case W
    duADDCHAR(0x1D42, wxT("W"));
    duADDCHAR(0x1E82, wxT("W"));
    duADDCHAR(0x1E80, wxT("W"));
    duADDCHAR(0x0174, wxT("W"));
    duADDCHAR(0x1E84, wxT("W"));
    duADDCHAR(0x1E86, wxT("W"));
    duADDCHAR(0x2C72, wxT("W"));
    duADDCHAR(0x1E88, wxT("W"));

    // lower case x
    duADDCHAR(0x02E3, wxT("x"));
    duADDCHAR(0x2093, wxT("x"));
    duADDCHAR(0x1E8D, wxT("x"));
    duADDCHAR(0x1E8B, wxT("x"));
    duADDCHAR(0x1D8D, wxT("x"));

    // upper case X
    duADDCHAR(0x1E8C, wxT("X"));
    duADDCHAR(0x1E8A, wxT("X"));

    // lower case y
    duADDCHAR(0x028F, wxT("y"));
    duADDCHAR(0x02B8, wxT("y"));
    duADDCHAR(0x028E, wxT("y"));
    duADDCHAR(0x00FD, wxT("y"));
    duADDCHAR(0x1EF3, wxT("y"));
    duADDCHAR(0x0177, wxT("y"));
    duADDCHAR(0x00FF, wxT("y"));
    duADDCHAR(0x1EF9, wxT("y"));
    duADDCHAR(0x0233, wxT("y"));
    duADDCHAR(0x1E99, wxT("y"));
    duADDCHAR(0x1E8F, wxT("y"));
    duADDCHAR(0x1EF7, wxT("y"));
    duADDCHAR(0x01B4, wxT("y"));
    duADDCHAR(0x024F, wxT("y"));
    duADDCHAR(0x1EF5, wxT("y"));
    duADDCHAR(0x1EFF, wxT("y"));

    // upper case Y

    duADDCHAR(0x00DD, wxT("Y"));
    duADDCHAR(0x1EF2, wxT("Y"));
    duADDCHAR(0x0176, wxT("Y"));
    duADDCHAR(0x0178, wxT("Y"));
    duADDCHAR(0x1EF8, wxT("Y"));
    duADDCHAR(0x0232, wxT("Y"));
    duADDCHAR(0x1E8E, wxT("Y"));
    duADDCHAR(0x1EF6, wxT("Y"));
    duADDCHAR(0x01B3, wxT("Y"));
    duADDCHAR(0x024E, wxT("Y"));
    duADDCHAR(0x1EF4, wxT("Y"));
    duADDCHAR(0x1EFE, wxT("Y"));

    // ij
    duADDCHAR(0x0133, wxT("ij"));
    duADDCHAR(0x0132, wxT("IJ"));

    // lower case z
    duADDCHAR(0x1D22, wxT("z"));
    duADDCHAR(0x1DBB, wxT("z"));
    duADDCHAR(0xA763, wxT("z"));
    duADDCHAR(0x017A, wxT("z"));
    duADDCHAR(0x1E91, wxT("z"));
    duADDCHAR(0x017E, wxT("z"));
    duADDCHAR(0x017C, wxT("z"));
    duADDCHAR(0x01B6, wxT("z"));
    duADDCHAR(0x1D76, wxT("z"));
    duADDCHAR(0x1E93, wxT("z"));
    duADDCHAR(0x1E95, wxT("z"));
    duADDCHAR(0x0225, wxT("z"));
    duADDCHAR(0x0240, wxT("z"));
    duADDCHAR(0x0291, wxT("z"));
    duADDCHAR(0x1DBD, wxT("z"));
    duADDCHAR(0x1D8E, wxT("z"));
    duADDCHAR(0x2C6C, wxT("z"));

    // upper case Z
    duADDCHAR(0xA762, wxT("Z"));
    duADDCHAR(0x0179, wxT("Z"));
    duADDCHAR(0x1E90, wxT("Z"));
    duADDCHAR(0x017D, wxT("Z"));
    duADDCHAR(0x017B, wxT("Z"));
    duADDCHAR(0x1E92, wxT("Z"));
    duADDCHAR(0x1E94, wxT("Z"));
    duADDCHAR(0x0224, wxT("Z"));
    duADDCHAR(0x2C7F, wxT("Z"));
    duADDCHAR(0x2C6B, wxT("Z"));
}

// Remove unwanted characters when sorting
wxString DataUtilities::RemoveUnwantedCharactersForSorting(const wxString& str)
{
    wxString str1(str);
    wxArrayString chars;
    chars.Add(wxT(","));
    chars.Add(wxT(";"));
    chars.Add(wxT("'"));
    chars.Add(wxT("\""));

    {
        wxString c;
        c << (wxChar) 187; // >>
        chars.Add(c);
    }

    {
        wxString c;
        c << (wxChar) 171; // <<
        chars.Add(c);
    }

    {
        wxString c;
        c << (wxChar) 8216; // opening single quote
        chars.Add(c);
    }

    {
        wxString c;
        c << (wxChar) 8217; // closing single quote
        chars.Add(c);
    }

    {
        wxString c;
        c << (wxChar) 8220; // opening double quote
        chars.Add(c);
    }

    {
        wxString c;
        c << (wxChar) 8221; // closing double quote
        chars.Add(c);
    }

    size_t i;
    for (i = 0; i < chars.GetCount(); i++)
    {
        str1.Replace(chars[i], wxEmptyString);
    }
    return str1;
}

// Set of functions similar to wxString functions but always returning
// the full string if the character is not found.
wxString DataUtilities::BeforeFirstIfPresent(const wxString& str, const wxChar& ch)
{
    if (str.Find(ch) == wxNOT_FOUND)
        return str;
    return str.BeforeFirst(ch);
}

wxString DataUtilities::BeforeLastIfPresent(const wxString& str, const wxChar& ch)
{
    if (str.Find(ch) == wxNOT_FOUND)
        return str;
    return str.BeforeLast(ch);
}

wxString DataUtilities::AfterFirstIfPresent(const wxString& str, const wxChar& ch)
{
    if (str.Find(ch) == wxNOT_FOUND)
        return str;
    return str.AfterFirst(ch);
}

wxString DataUtilities::AfterLastIfPresent(const wxString& str, const wxChar& ch)
{
    if (str.Find(ch) == wxNOT_FOUND)
        return str;
    return str.AfterLast(ch);
}

// Format standard date + time as ISO 8601
wxString DataUtilities::FormatISODateTime(const wxDateTime& dateTime)
{
    return dateTime.FormatISODate() + wxT(" ") + dateTime.FormatISOTime();
}

// Format standard date + time as ISO 8601 separated by T
wxString DataUtilities::FormatISODateTTime(const wxDateTime& dateTime)
{
    return dateTime.FormatISODate() + wxT("T") + dateTime.FormatISOTime();
}

wxString DataUtilities::TruncateString(const wxString& str1, int maxLen)
{
    wxString str(str1);
    if (maxLen != -1 && (int) str.Length() > maxLen)
        str = str.Left(maxLen) + wxT("...");
    return str;
}

// Calculate luminance
double DataUtilities::CalculateLuminance(const wxColour& color)
{
    // Convert color components to the sRGB colorspace
    double RsRGB = color.Red() / 255.0;
    double GsRGB = color.Green() / 255.0;
    double BsRGB = color.Blue() / 255.0;

    // Apply gamma correction
    double R = (RsRGB <= 0.04045) ? RsRGB / 12.92 : pow((RsRGB + 0.055) / 1.055, 2.4);
    double G = (GsRGB <= 0.04045) ? GsRGB / 12.92 : pow((GsRGB + 0.055) / 1.055, 2.4);
    double B = (BsRGB <= 0.04045) ? BsRGB / 12.92 : pow((BsRGB + 0.055) / 1.055, 2.4);

    // Calculate relative luminance using the sRGB coefficients
    return 0.2126 * R + 0.7152 * G + 0.0722 * B;
}

// Compute a contrast ratio. Accessibility needs at least 4.5:1.
double DataUtilities::ComputeContrastRatio(const wxColour& col1, const wxColour& col2)
{
    // https://www.c-sharpcorner.com/article/a-cpp-approach-to-optimizing-color-contrast/

    double luminance1 = CalculateLuminance(col1);
    double luminance2 = CalculateLuminance(col2);

    double contrast = (wxMax(luminance1, luminance2) + 0.05) / (wxMin(luminance1, luminance2) + 0.05);
    return contrast;
}

// Format relative to GMT with T separator and trailing Z to indicate standard date,
// suitable for storing in files
wxString DataUtilities::FormatISODateTimeUTC(const wxDateTime& dateTime)
{
    return dateTime.Format(wxT("%Y-%m-%dT%H:%M:%SZ"), wxDateTime::UTC);
}

bool wbCheckSystemFontName(const wxString& systemFont, int* fontIdentifier)
{
    int id = -1;
    if (systemFont == wxT("wxSYS_OEM_FIXED_FONT"))
    {
        id = wxSYS_OEM_FIXED_FONT;
    }
    else if (systemFont == wxT("wxSYS_ANSI_FIXED_FONT"))
    {
        id = wxSYS_ANSI_FIXED_FONT;
    }
    else if (systemFont == wxT("wxSYS_ANSI_FIXED_FONT"))
    {
        id = wxSYS_ANSI_FIXED_FONT;
    }
    else if (systemFont == wxT("wxSYS_SYSTEM_FONT"))
    {
        id = wxSYS_SYSTEM_FONT;
    }
    else if (systemFont == wxT("wxSYS_DEVICE_DEFAULT_FONT"))
    {
        id = wxSYS_DEVICE_DEFAULT_FONT;
    }
    else if (systemFont == wxT("wxSYS_DEFAULT_GUI_FONT"))
    {
        id = wxSYS_DEFAULT_GUI_FONT;
    }
    if (fontIdentifier)
        (*fontIdentifier) = id;

    return (id != -1);
}

wxFont wbSystemFontNameToFont(const wxString& systemFont)
{
    int id;
    if (wbCheckSystemFontName(systemFont, & id))
    {
        return wxSystemSettings::GetFont((wxSystemFont) id);
    }
    else
        return wxFont();
}

// Convert font to font spec:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontToFontSpec(const wxFont& font, wxString& fontSpec)
{
    fontSpec = wxEmptyString;
    if (!font.Ok())
        return FALSE;

    wxString strFamily = wbFontFamilyOldToNew(font.GetFamilyString());
    wxString strStyle = wbFontStyleOldToNew(font.GetStyleString());
    wxString strWeight = wbFontWeightOldToNew(font.GetWeightString());
    wxString strUnderline = font.GetUnderlined() ? wxT("true") : wxT("false") ;
    wxString strFacename = font.GetFaceName();

    fontSpec.Printf(wxT("%d, %s, %s, %s, %s, %s"),
                font.GetPointSize(), (const wxChar*) strFamily,
                (const wxChar*) strStyle, (const wxChar*) strWeight,
                (const wxChar*) strUnderline, (const wxChar*) strFacename);

    return TRUE;
}

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& fontSpec, wxFont& font)
{
    if (fontSpec.IsEmpty())
        return false;

    int pointSize = 10;
    int fontFamily = wxFONTFAMILY_SWISS;
    int fontStyle = wxFONTSTYLE_NORMAL;
    int fontWeight = wxFONTWEIGHT_NORMAL;
    bool fontUnderlined = FALSE;
    wxString fontFacename = wxT("");
    wxString systemFont;

    wbFontSpecToFont(fontSpec, pointSize, fontFamily, fontStyle, fontWeight,
                     fontUnderlined, fontFacename, systemFont);

    if (pointSize <= 0)
        pointSize = 10;

    font = * wxTheFontList->FindOrCreateFont(pointSize, (wxFontFamily) fontFamily, (wxFontStyle) fontStyle,
        (wxFontWeight) fontWeight, fontUnderlined, fontFacename);

    return font.Ok();
}

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& wholeFontSpec,
                     int& pointSize, int& fontFamily, int& fontStyle, int& fontWeight,
                     bool& fontUnderlined, wxString& fontFacename, wxString& systemFont)
{
    pointSize = 10;
    fontFamily = wxFONTFAMILY_SWISS;
    fontStyle = wxFONTSTYLE_NORMAL;
    fontWeight = wxFONTWEIGHT_NORMAL;
    fontUnderlined = FALSE;
    fontFacename = wxT("");

    if (wholeFontSpec.IsEmpty())
        return FALSE;

    wxFont* baselineFont = (wxFont*) wxNORMAL_FONT;
    wxFont baselineSystemFont;

    // See if there's a standard font name, e.g. wxSYS_DEFAULT_GUI_FONT
    // prefixing the font spec
    wxString fontSpec = wholeFontSpec;

    // No commas but non-empty string: must be a font spec.
    if (fontSpec.Length() > 0 && fontSpec.Find(wxT(",")) == wxNOT_FOUND && fontSpec.Find(wxT(":")) == wxNOT_FOUND)
    {
        if (wbCheckSystemFontName(fontSpec))
        {
            systemFont = fontSpec;
            baselineSystemFont = wbSystemFontNameToFont(systemFont);

            pointSize = baselineSystemFont.GetPointSize();
            fontFamily = baselineSystemFont.GetFamily();
            fontStyle = baselineSystemFont.GetStyle();
            fontWeight = baselineSystemFont.GetWeight();
            fontUnderlined = baselineSystemFont.GetUnderlined();
            fontFacename = baselineSystemFont.GetFaceName();

            return true;
        }
        else
        {
            // Maybe it's just a point size
            int ptSz = wxAtoi(fontSpec);
            if (ptSz == -1 || ptSz > 0)
            {
                pointSize = ptSz;
                return true;
            }
            else
                return false;
        }
    }

    if (fontSpec.Find(wxT(":")) != wxNOT_FOUND)
    {
        systemFont = fontSpec.BeforeFirst(wxT(':'));

        if (!wbCheckSystemFontName(systemFont))
        {
            baselineSystemFont = wbSystemFontNameToFont(systemFont);
            baselineFont = & baselineSystemFont;
            systemFont = wxEmptyString;
        }

        fontSpec = fontSpec.AfterFirst(wxT(':'));
    }

    wxStringTokenizer tkz(fontSpec, wxT(","));
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("default"))
            pointSize = baselineFont->GetPointSize();
        // Relative
        else if (!systemFont.IsEmpty() && !token.IsEmpty() && token[0] == wxT('*'))
        {
            token = token.Mid(1);

            // In case we have e.g. German locale
            double value = 1.0;
            if (!token.ToDouble(&value))
            {
                token.Replace(wxT("."), wxT(","));
                token.ToDouble(&value);
            }
            pointSize = int(baselineFont->GetPointSize() * value);
        }
        else
            pointSize = wxAtoi(token);
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("wxSWISS") || token == wxT("wxFONTFAMILY_SWISS"))
            fontFamily = wxFONTFAMILY_SWISS;
        else if (token == wxT("wxDECORATIVE") || token == wxT("wxFONTFAMILY_DECORATIVE"))
            fontFamily = wxFONTFAMILY_DECORATIVE;
        else if (token == wxT("wxROMAN") || token == wxT("wxFONTFAMILY_ROMAN"))
            fontFamily = wxFONTFAMILY_ROMAN;
        else if (token == wxT("wxSCRIPT") || token == wxT("wxFONTFAMILY_SCRIPT"))
            fontFamily = wxFONTFAMILY_SCRIPT;
        else if (token == wxT("wxMODERN") || token == wxT("wxFONTFAMILY_MODERN"))
            fontFamily = wxFONTFAMILY_MODERN;
        else if (token == wxT("default"))
            fontFamily = baselineFont->GetFamily();
        else
            fontFamily = wxFONTFAMILY_DEFAULT;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("wxSLANT") || token == wxT("wxFONTSTYLE_SLANT"))
            fontStyle = wxFONTSTYLE_SLANT;
        else if (token == wxT("wxITALIC")|| token == wxT("wxFONTSTYLE_ITALIC"))
            fontStyle = wxFONTSTYLE_ITALIC;
        else
            fontStyle = wxFONTSTYLE_NORMAL;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("wxLIGHT") || token == wxT("wxFONTWEIGHT_LIGHT"))
            fontWeight = wxFONTWEIGHT_LIGHT;
        else if (token == wxT("wxBOLD") || token == wxT("wxFONTWEIGHT_BOLD"))
            fontWeight = wxFONTWEIGHT_BOLD;
        else if (token == wxT("default"))
            fontWeight = baselineFont->GetWeight();
        else
            fontWeight = wxFONTWEIGHT_NORMAL;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        token.MakeLower();
        if (token == wxT("default"))
            fontUnderlined = baselineFont->GetUnderlined();
        else if (token == wxT("true") || token == wxT("yes"))
            fontUnderlined = TRUE;
        else
            fontUnderlined = FALSE;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token.IsEmpty())
            fontFacename = wxEmptyString;
        else if (token == wxT("default"))
            fontFacename = baselineFont->GetFaceName();
        else
            fontFacename = token;
    }
    return TRUE;
}

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& wholeFontSpec,
                     wxString& pointSizeStr, wxString& fontFamily, wxString& fontStyle, wxString& fontWeight,
                     wxString& fontUnderlinedStr, wxString& fontFacename, wxString& systemFont)
{
    bool fontUnderlined = false;
    fontFamily = wxT("wxFONTFAMILY_SWISS");
    fontStyle = wxT("wxFONTSTYLE_NORMAL");
    fontWeight = wxT("wxFONTWEIGHT_NORMAL");
    fontFacename = wxT("");

    // See if there's a standard font name, e.g. wxSYS_DEFAULT_GUI_FONT
    // prefixing the font spec
    wxString fontSpec = wholeFontSpec;

    // No commas but non-empty string: must be a font spec.
    if (fontSpec.Length() > 0 && fontSpec.Find(wxT(",")) == wxNOT_FOUND && fontSpec.Find(wxT(":")) == wxNOT_FOUND)
    {
        if (wbCheckSystemFontName(fontSpec))
        {
            systemFont = fontSpec;
            pointSizeStr = fontFamily = fontStyle = fontWeight = fontUnderlinedStr = fontFacename = wxT("default");
            return true;
        }
        else
        {
            // Maybe it's just a point size
            int ptSz = wxAtoi(fontSpec);
            if (ptSz == -1 || ptSz > 0)
            {
                pointSizeStr = fontSpec;
                return true;
            }
            else
                return false;
        }
    }

    if (fontSpec.IsEmpty())
        return false;

    if (fontSpec.Find(wxT(":")) != wxNOT_FOUND)
    {
        systemFont = fontSpec.BeforeFirst(wxT(':'));
        if (!wbCheckSystemFontName(systemFont))
            systemFont = wxEmptyString;
        fontSpec = fontSpec.AfterFirst(wxT(':'));
    }

    wxStringTokenizer tkz(fontSpec, wxT(","));
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        pointSizeStr = token;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontFamily = wbFontFamilyOldToNew(token);
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontStyle = wbFontStyleOldToNew(token);
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontWeight = wbFontWeightOldToNew(token);
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        token.MakeLower();
        fontUnderlinedStr = token;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontFacename = token;
    }
    return TRUE;
}


// Generate wxFont construction code for the given font spec
wxString wbFontSpecToCode(const wxString& fontStr)
{
    wxString str;

    if (!fontStr.IsEmpty())
    {
        wxString pointSizeStr;
        wxString underlinedStr;
        wxString fontFamily = wxT("wxFONTFAMILY_DEFAULT");
        wxString fontStyle = wxT("wxFONTSTYLE_NORMAL");
        wxString fontWeight = wxT("wxFONTWEIGHT_NORMAL");
        wxString fontFace ;
        wxString systemFont;

        wxString baselineFontName = wxT("wxNORMAL_FONT->");

        wbFontSpecToFont(fontStr, pointSizeStr, fontFamily, fontStyle, fontWeight, underlinedStr, fontFace, systemFont);

        if (!systemFont.IsEmpty())
            baselineFontName = wxString(wxT("wxSystemSettings::GetFont(")) + systemFont + wxT(").");

        if (fontFamily == wxT("default"))
            fontFamily = baselineFontName + wxT("GetFamily()");
        if (fontStyle == wxT("default"))
            fontStyle = baselineFontName + wxT("GetStyle()");
        if (fontWeight == wxT("default"))
            fontWeight = baselineFontName + wxT("GetWeight()");
        if (fontFace == wxT("default"))
            fontFace = baselineFontName + wxT("GetFaceName()");
        else
            fontFace = wxT("wxT(\"") + fontFace + wxT("\")");

        wxString pointSizeText;

        pointSizeStr.Trim(true);
        pointSizeStr.Trim(false);

        if (pointSizeStr == wxT("default") || pointSizeStr == wxT("0"))
            pointSizeText = baselineFontName + wxT("GetPointSize()");
        // Relative (if system font is not empty)
        else if (!systemFont.IsEmpty() && !pointSizeStr.IsEmpty() && pointSizeStr[0] == wxT('*'))
        {
            pointSizeStr = pointSizeStr.Mid(1);
            pointSizeText = wxString(wxT("int(")) + baselineFontName + wxT("GetPointSize()*") + pointSizeStr + wxT(")");
        }
        else
            pointSizeText = pointSizeStr;

        // Not sure why this should happen, but apparently it sometimes does
        if (pointSizeText.IsEmpty())
            pointSizeText = wxT("-1");

        str << wxT("wxFont(") ;
        str << pointSizeText << wxT(", ") << fontFamily << wxT(", ") << fontStyle << wxT(", ");
        str << fontWeight << wxT(", ");

        if (underlinedStr == wxT("default"))
            str << baselineFontName + wxT("GetUnderlined(), ");
        else if (underlinedStr.Lower() == wxT("yes") || underlinedStr.Lower() == wxT("true") || underlinedStr.Lower() == wxT("1"))
            str << wxT("true, ");
        else
            str << wxT("false, ");
        str << fontFace ;
        str << wxT(")");
    }
    else
        str = wxT("wxFont()");
    return str;
}

// Convert old-style font family to new
wxString wbFontFamilyOldToNew(const wxString& ff)
{
    wxString ff1(ff);
    if (ff1.Find(wxT("(")) == wxNOT_FOUND)
    {
        if ((ff1.Find(wxT("wx")) == 0) && (ff1.Find(wxT("wxFONTFAMILY")) == wxNOT_FOUND))
            ff1 = wxString(wxT("wxFONTFAMILY_")) + ff1.Mid(2);
    }
    return ff1;
}

// Convert old-style font style to new
wxString wbFontStyleOldToNew(const wxString& fs)
{
    wxString fs1(fs);
    if (fs1.Find(wxT("(")) == wxNOT_FOUND)
    {
        if ((fs1.Find(wxT("wx")) == 0) && (fs1.Find(wxT("wxFONTSTYLE")) == wxNOT_FOUND))
            fs1 = wxString(wxT("wxFONTSTYLE_")) + fs1.Mid(2);
    }
    return fs1;
}

// Convert old-style font weight to new
wxString wbFontWeightOldToNew(const wxString& fw)
{
    wxString fw1(fw);
    if (fw1.Find(wxT("(")) == wxNOT_FOUND)
    {
        if ((fw1.Find(wxT("wx")) == 0) && (fw1.Find(wxT("wxFONTWEIGHT")) == wxNOT_FOUND))
            fw1 = wxString(wxT("wxFONTWEIGHT_")) + fw1.Mid(2);
    }
    return fw1;
}


// wxStringMatch

wxStringMatch::wxStringMatch(const wxString& pattern, const wxString& sep, bool ignoreSpaces)
{
    Init();
    if (ignoreSpaces)
        m_options |= IgnoreSpaces;
    m_separator = sep;
    Compile(pattern, ignoreSpaces);
}

wxStringMatch::wxStringMatch(const wxString& pattern, long options, const wxString& sep)
{
    Init();
    m_separator = sep;
    m_options = options;
    Compile(pattern, ((m_options & IgnoreSpaces) == IgnoreSpaces) );
}

void wxStringMatch::Init()
{
    m_options = 0;
    m_not = false;
    m_separator = wxT("|");
}

void wxStringMatch::Copy(const wxStringMatch& match)
{
    m_not = match.m_not;
    m_options = match.m_options;
    m_patterns = match.m_patterns;
}

bool wxStringMatch::Compile(const wxString& pattern, bool ignoreSpaces)
{
    Clear();

    wxString pattern1(pattern);
    if (m_options & EnhancedSyntax)
    {
        if (pattern1.Length() > 0 && pattern1[0] == wxT('!'))
        {
            m_not = true;
            pattern1 = pattern1.Mid(1);
        }
    }

    wxStringTokenizer tokenizer(pattern1, m_separator);
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        if (ignoreSpaces)
        {
            token.Trim(true);
            token.Trim(false);
        }
        m_patterns.Add(token);
    }

    return true;
}

bool wxStringMatch::Matches(const wxString& target) const
{
    size_t i;
    for (i = 0; i < m_patterns.GetCount(); i++)
    {
        const wxString& pattern(m_patterns[i]);
        if (DataUtilities::MatchesWild(pattern, target))
            return !m_not; // true, if not using 'not'
    }
    return m_not; // false, if not using 'not'
}

bool wxStringMatch::Matches(const wxString& target, int& idx) const
{
    size_t i;
    for (i = 0; i < m_patterns.GetCount(); i++)
    {
        const wxString& pattern(m_patterns[i]);
        if (DataUtilities::MatchesWild(pattern, target))
        {
            idx = (int) i;
            return !m_not; // true, if not using 'not'
        }
    }
    idx = -1;
    return m_not; // false, if not using 'not'
}

// Clears the data.
void wxHelpTopicMapping::Clear()
{
    m_idHashMap.clear();
    m_topicHashMap.clear();
    m_topicToBookHashMap.clear();
}

// Create the mapping.
// Note that you can calls this multiple times with different help files, so long as they have different
// identifiers.
bool wxHelpTopicMapping::CreateMapping(const wxString& appDir, const wxString& englishArchiveLocation, const wxString& foreignArchiveLocation,
        const wxString& englishIds, const wxString& foreignIds, const wxString& bookName)
{
    wxAppResources englishResources, foreignResources;
    if (!englishResources.Init(appDir, englishArchiveLocation))
        return false;

    bool haveForeignForeignResources = !foreignArchiveLocation.IsEmpty();

    if (!foreignResources.Init(appDir, foreignArchiveLocation))
        haveForeignForeignResources = false;

    wxArrayString englishTopicNames, foreignTopicNames;
    wxArrayInt englishTopicIds, foreignTopicIds;

    wxArrayString englishLines, foreignLines;

    if (!englishResources.GetArray(englishIds, englishLines))
        return false;

    if ((haveForeignForeignResources && !foreignResources.GetArray(foreignIds, foreignLines)) || (foreignLines.GetCount() == 0))
        haveForeignForeignResources = false;

    size_t i;
    for (i = 0; i < englishLines.GetCount(); i++)
    {
        wxString topic;
        int id = 0;
        if (ReadTopic(englishLines[i], topic, id))
        {
            englishTopicNames.Add(topic);
            englishTopicIds.Add(id);

            // If we don't have the ids for the foreign equivalent of the help file,
            // use the English topic.
            if (!haveForeignForeignResources)
            {
                m_topicHashMap[topic] = id;
                if (!bookName.IsEmpty())
                    m_topicToBookHashMap[wxString::Format(wxT("%d"), id)] = bookName;
            }
        }
    }

    if (haveForeignForeignResources)
    {
        for (i = 0; i < foreignLines.GetCount(); i++)
        {
            wxString topic;
            int id = 0;
            if (ReadTopic(foreignLines[i], topic, id))
            {
                foreignTopicNames.Add(topic);
                foreignTopicIds.Add(id);

                m_topicHashMap[topic] = id;
                if (!bookName.IsEmpty())
                    m_topicToBookHashMap[wxString::Format(wxT("%d"), id)] = bookName;
            }
        }

        // Now make a mapping from English id to foreign id (may be the same, of course)
        for (i = 0; i < foreignTopicNames.GetCount(); i++)
        {
            wxString topicName = foreignTopicNames[i];
            int foreignId = foreignTopicIds[i];

            int idx = englishTopicNames.Index(topicName);
            if (idx != wxNOT_FOUND)
            {
                int englishId = englishTopicIds[idx];

                m_idHashMap[englishId] = foreignId;
            }
        }
    }

    return true;
}

// Get the mapping from English language topic id to foreign language topic id
long wxHelpTopicMapping::MapTopic(long englishTopicId) const
{
    if (!IsValid())
        return englishTopicId;

    wxLongToLongHashMap::const_iterator it = m_idHashMap.find(englishTopicId);
    if (it != m_idHashMap.end())
        return it->second;
    else
        return -1;
}

// Get the integer id for the string topic. Gets the 'foreign', i.e. final
// id that should not be mapped further.
long wxHelpTopicMapping::GetTopic(const wxString& topicId) const
{
    const wxHelpTopicMappingStringToLongHashMap::const_iterator& it = m_topicHashMap.find(topicId);
    if (it != m_topicHashMap.end())
        return it->second;
    else
        return -1;
}

// Gets the book for the topic
wxString wxHelpTopicMapping::GetBookForTopic(long topicId) const
{
    wxString key;
    key << topicId;
    const wxGeneralPurposeStringHashMap::const_iterator& it = m_topicToBookHashMap.find(key);
    if (it != m_topicToBookHashMap.end())
        return it->second;
    else
        return wxEmptyString;
}

// Read topic name and id from a line
bool wxHelpTopicMapping::ReadTopic(const wxString& line, wxString& topicName, int& id) const
{
    wxStringTokenizer tkz(line, wxT(" "));
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        
        if (tkz.HasMoreTokens())
        {
            token = tkz.GetNextToken();
            token.Trim(true);
            token.Trim(false);

            topicName = token;

            if (tkz.HasMoreTokens())
            {
                token = tkz.GetNextToken();
                token.Trim(true);
                token.Trim(false);

                wxSscanf(token, wxT("%d"), & id);

                return true;
            }
        }
    }

    return false;
}

bool wxStringParser::StartCharacterIs(const wxChar& ch) const
{
    if (!m_data.IsEmpty())
        return GetFirst() == ch;
    else
        return false;
}
    
wxChar wxStringParser::GetFirst() const
{
    if (!m_data.IsEmpty())
    {
        wxChar ch = m_data[0];
        return ch;
    }
    return (wxChar) 0;
}
    
wxChar wxStringParser::ConsumeFirst()
{
    if (!m_data.IsEmpty())
    {
        wxChar ch = m_data[0];
        m_data = m_data.Mid(1);
        return ch;
    }
    return (wxChar) 0;
}
    
bool wxStringParser::ConsumeString(wxString& str, const wxString& until)
{
    str = wxEmptyString;

    bool inQuotes = StartCharacterIs(wxT('"'));

    if (inQuotes)
        ConsumeFirst();

    while (!m_data.IsEmpty())
    {
        wxChar ch = m_data[0];
        if (!until.IsEmpty() && m_data.Length() >= until.Length() && m_data.Mid(0, until.Length()) == until)
        {
            break;
        }
        else if (ch == wxT('"'))
        {
            ConsumeFirst();
            break;
        }
        else if (!inQuotes && ch == wxT(' '))
        {
            break;
        }
        else if (ch == wxT('\\'))
        {
            if (m_data.Length() > 1 && m_data[1] == wxT('"'))
            {
                str += wxT("\"");
                ConsumeFirst();
                ConsumeFirst();
            }
            else
            {
                str += wxT("\\");
                ConsumeFirst();
            }
        }
        else
        {
            str += ch;
            ConsumeFirst();
        }
    }

    return true;
}
    
bool wxStringParser::ConsumeSymbol(wxString& symbol, const wxString& until)
{
    symbol = wxEmptyString;
    ConsumeSpace();

    while (!m_data.IsEmpty())
    {
        wxChar ch = m_data[0];
        // Eat symbol up until space or delimiter found
        if (!until.IsEmpty() && m_data.Length() >= until.Length() && m_data.Mid(0, until.Length()) == until)
        {
            break;
        }
        else if (ch == wxT(' '))
        {
            ConsumeFirst();
            break;
        }
        else if (ch == wxT('\\'))
        {
            if (m_data.Length() > 1 && m_data[1] == wxT('"'))
            {
                symbol += wxT("\"");
                ConsumeFirst();
                ConsumeFirst();
            }
            else
            {
                symbol += wxT("\\");
                ConsumeFirst();
            }
        }
        else
        {
            symbol += ch;
            ConsumeFirst();
        }
    }

    return true;
}
    
bool wxStringParser::ConsumeSpace()
{
    while (!m_data.IsEmpty() && m_data[0] == wxT(' '))
        m_data = m_data.Mid(1);
    return true;
}

// wxRGBToHSL

void wxRGBToHSL::SetHSL(unsigned int h, unsigned int s, unsigned int l)
{
    m_h = h; m_s = s; m_l = l;
    ConvertToRGB();
}

bool wxRGBToHSL::GetHSL(unsigned int& h, unsigned int& s, unsigned int& l)
{
    h = m_h;
    s = m_s;
    l = m_l;
    return true;
}

bool wxRGBToHSL::ConvertToHSL()
{
    if (m_colour.IsOk())
    {
        int rgb = GetRGB(m_colour.Red(), m_colour.Green(), m_colour.Blue());
        RGBToHSL(rgb, m_h, m_s, m_l);
        return true;
    }
    else
        return false;
}

bool wxRGBToHSL::ConvertToRGB()
{
    int rgb = HSLToRGB(m_h, m_s, m_l);
    m_colour = wxColour(GetRedValue(rgb), GetGreenValue(rgb), GetBlueValue(rgb));
    return true;
}

bool wxRGBToHSL::Brighten(int amount)
{
	m_l += amount;
	if ( m_l > 100 )
		m_l = 100;

    ConvertToRGB();
    return true;
}

bool wxRGBToHSL::Darken(int amount)
{
	if ( amount >= (int) m_l )
	{
		m_l = 0;
	}
	else
	{
		m_l -= amount;
	}
	ConvertToRGB();
    return true;
}

// This may be MS Office-specific.
// From http://msdn.microsoft.com/en-us/library/dd560821(v=office.12).aspx:
// Despite having different ways to display the tint and shade percentages, all of the programs use the same method
// to calculate the resulting color. Convert the original RGB value to HSL
// and then adjust the luminance (L) with one of the following equations before converting the HSL value
// back to RGB. (The % tint in the following equations refers to the tint, themetint, themeshade, or lumMod values, as applicable.)
// For a shade, the equation is luminance * %tint.
// For a tint, the equation is luminance * %tint + (1-%tint). (Note that 1-%tint is equal to the lumOff value in DrawingML.)
bool wxRGBToHSL::BrightenPercentage(float percent)
{
    m_l = (unsigned int) ((float(m_l) * (percent/100.0)) + (100.0 - percent));
    if (m_l > 100)
        m_l = 100;
    ConvertToRGB();
    return true;
}

bool wxRGBToHSL::DarkenPercentage(float percent)
{
    m_l = (unsigned int) (float(m_l) * (percent/100.0));
    if (m_l > 100)
        m_l = 100;
    ConvertToRGB();
    return true;
}

unsigned char wxRGBToHSL::GetRedValue(unsigned int color)
{
	return (unsigned char)((color>>16)&0xFF);
}

unsigned char wxRGBToHSL::GetGreenValue(unsigned int color)
{
	return (unsigned char)((color>>8)&0xFF);
}

unsigned char wxRGBToHSL::GetBlueValue(unsigned int color)
{
	return (unsigned char)(color&0xFF);
}

unsigned int wxRGBToHSL::GetRGB(unsigned char r,unsigned char g,unsigned char b)
{
	unsigned int color = ((unsigned int)r<<16) | ((unsigned int)g<<8) | b;
	return color;
}

// This is a subfunction of HSLtoRGB
void wxRGBToHSL::HSLToRGB_Subfunction(unsigned int& c, const float& temp1, const float& temp2, const float& temp3)
{
	if((temp3 * 6) < 1)
		c = (unsigned int)((temp2 + (temp1 - temp2)*6*temp3)*100);
	else
		if((temp3 * 2) < 1)
			c = (unsigned int)(temp1*100);
		else
			if((temp3 * 3) < 2)
				c = (unsigned int)((temp2 + (temp1 - temp2)*(.66666 - temp3)*6)*100);
			else
				c = (unsigned int)(temp2*100);
	return;
}


// This function extracts the hue, saturation, and luminance from "color" 
// and places these values in h, s, and l respectively.
void wxRGBToHSL::RGBToHSL(unsigned int color,unsigned int& h, unsigned int& s, unsigned int& l)
{
	unsigned int r = (unsigned int)GetRedValue(color);
	unsigned int g = (unsigned int)GetGreenValue(color);
	unsigned int b = (unsigned int)GetBlueValue(color);

	float r_percent = ((float)r)/255;
	float g_percent = ((float)g)/255;
	float b_percent = ((float)b)/255;

	float max_color = 0;
	if((r_percent >= g_percent) && (r_percent >= b_percent))
	{
		max_color = r_percent;
	}
	if((g_percent >= r_percent) && (g_percent >= b_percent))
		max_color = g_percent;
	if((b_percent >= r_percent) && (b_percent >= g_percent))
		max_color = b_percent;

	float min_color = 0;
	if((r_percent <= g_percent) && (r_percent <= b_percent))
		min_color = r_percent;
	if((g_percent <= r_percent) && (g_percent <= b_percent))
		min_color = g_percent;
	if((b_percent <= r_percent) && (b_percent <= g_percent))
		min_color = b_percent;

	float L = 0;
	float S = 0;
	float H = 0;

	L = (max_color + min_color)/2;

	if(max_color == min_color)
	{
		S = 0;
		H = 0;
	}
	else
	{
		if(L < .50)
		{
			S = (max_color - min_color)/(max_color + min_color);
		}
		else
		{
			S = (max_color - min_color)/(2 - max_color - min_color);
		}
		if(max_color == r_percent)
		{
			H = (g_percent - b_percent)/(max_color - min_color);
		}
		if(max_color == g_percent)
		{
			H = 2 + (b_percent - r_percent)/(max_color - min_color);
		}
		if(max_color == b_percent)
		{
			H = 4 + (r_percent - g_percent)/(max_color - min_color);
		}
	}
	s = (unsigned int)(S*100);
	l = (unsigned int)(L*100);
	H = H*60;
	if(H < 0)
		H += 360;
	h = (unsigned int)H;
}

// This function converts the "color" object to the equivalent RGB values of
// the hue, saturation, and luminance passed as h, s, and l respectively
unsigned int wxRGBToHSL::HSLToRGB(const unsigned int& h, const unsigned int& s, const unsigned int& l)
{
	unsigned int r = 0;
	unsigned int g = 0;
	unsigned int b = 0;

	float L = ((float)l)/100;
	float S = ((float)s)/100;
	float H = ((float)h)/360;

	if(s == 0)
	{
		r = l;
		g = l;
		b = l;
	}
	else
	{
		float temp1 = 0;
		if(L < .50)
		{
			temp1 = L*(1 + S);
		}
		else
		{
			temp1 = L + S - (L*S);
		}

		float temp2 = 2*L - temp1;

		float temp3 = 0;
		for(int i = 0 ; i < 3 ; i++)
		{
			switch(i)
			{
			case 0: // red
				{
					temp3 = H + .33333f;
					if(temp3 > 1)
						temp3 -= 1;
					HSLToRGB_Subfunction(r,temp1,temp2,temp3);
					break;
				}
			case 1: // green
				{
					temp3 = H;
					HSLToRGB_Subfunction(g,temp1,temp2,temp3);
					break;
				}
			case 2: // blue
				{
					temp3 = H - .33333f;
					if(temp3 < 0)
						temp3 += 1;
					HSLToRGB_Subfunction(b,temp1,temp2,temp3);
					break;
				}
			default:
				{

				}
			}
		}
	}
	r = (unsigned int)((((float)r)/100)*255);
	g = (unsigned int)((((float)g)/100)*255);
	b = (unsigned int)((((float)b)/100)*255);
	return GetRGB(r,g,b);
}

unsigned int wxRGBToHSL::BrightenColor(unsigned int color,unsigned int amount)
{
	unsigned int h,s,l;

	RGBToHSL(color,h,s,l);
	l+=amount;
	if ( l > 100 )
	{
		l = 100;
	}
	return HSLToRGB(h,s,l);
}


unsigned int wxRGBToHSL::DarkenColor(unsigned int color,unsigned int amount)
{
	unsigned int h,s,l;

	RGBToHSL(color,h,s,l);
	if ( amount >= l )
	{
		l = 0;
	}
	else
	{
		l-=amount;
	}
	return HSLToRGB(h,s,l);
}

// wxBigBufferedOutputStream

void wxBigStreamBuffer::SetNewStream(wxStreamBase& stream)
{
    m_stream = & stream;
#if wxCHECK_VERSION(2,9,0)
    m_buffer_end = m_buffer_start + GetBufferSize();
#else
    m_buffer_end = m_buffer_start + m_buffer_size;
#endif
    ResetBuffer();
}

wxStreamBufferPtrArray wxBigBufferedOutputStream::sm_buffers;
int wxBigBufferedOutputStream::sm_stackPtr = -1;
int wxBigBufferedOutputStream::sm_bufferSize = 10000000; // Default is 10MB

wxBigBufferedOutputStream::wxBigBufferedOutputStream(wxOutputStream& stream):
    wxBufferedOutputStream(stream, AllocateBuffer(*this, sm_stackPtr + 1))
{
    sm_stackPtr ++;

    Init();
}

wxBigBufferedOutputStream::~wxBigBufferedOutputStream()
{
    Sync();

    // Ensure we don't delete the buffer
    m_o_streambuf = NULL;

    sm_stackPtr --;
}

void wxBigBufferedOutputStream::Init()
{
}

void wxBigBufferedOutputStream::Sync()
{
    if (m_o_streambuf)
        wxBufferedOutputStream::Sync();
}

wxStreamBuffer* wxBigBufferedOutputStream::AllocateBuffer(wxStreamBase& stream, int stackPtr)
{
    if (stackPtr < (int) sm_buffers.GetCount())
    {
        wxBigStreamBuffer* buffer = sm_buffers[stackPtr];
        buffer->SetNewStream(stream);
        return buffer;
    }
    else
    {
        wxBigStreamBuffer* buffer = new wxBigStreamBuffer(stream, wxStreamBuffer::write);
        buffer->SetBufferIO(sm_bufferSize);
        wxASSERT(buffer->HasBuffer());
        sm_buffers.Add(buffer);
        return buffer;
    }
}

void wxBigBufferedOutputStream::ClearAllBuffers()
{
    wxASSERT(sm_stackPtr == -1);
    if (sm_stackPtr == -1)
    {
        size_t i;
        for (i = 0; i < sm_buffers.GetCount(); i++)
        {
            delete sm_buffers[i];
            sm_buffers[i] = NULL;
        }
        sm_buffers.Clear();
    }
}

int wxStringSorter::sm_ordering = wxStringSorter::None;
bool wxStringSorter::sm_fullPath = false;

void wxStringSorter::Sort(wxArrayString& arr)
{
    if (sm_ordering != None)
        arr.Sort(& wxStringSorter::Cmp);
}

int wxStringSorter::Cmp(const wxString& first, const wxString& second)
{
    if (sm_ordering == Alphabetical)
        return first.Cmp(second);
    else
    {
        // Try to find suffix and prefix
        wxString prefix1 = GetPrefix(first);
        wxString suffix1 = GetSuffix(first);
        wxString prefix2 = GetPrefix(second);
        wxString suffix2 = GetSuffix(second);

        int nPrefix1 = wxAtoi(prefix1);
        int nSuffix1 = wxAtoi(suffix1);
        int nPrefix2 = wxAtoi(prefix2);
        int nSuffix2 = wxAtoi(suffix2);

        if (sm_ordering == PrefixNumber)
            return (nPrefix1 == nPrefix2) ? 0 : ((nPrefix1 < nPrefix2) ? -1 : 1) ;
        else if (sm_ordering == SuffixNumber)
            return (nSuffix1 == nSuffix2) ? 0 : ((nSuffix1 < nSuffix2) ? -1 : 1) ;
        else
        {
            // Intelligent
            if (!prefix1.IsEmpty() && !prefix2.IsEmpty())
            {
                return (nPrefix1 == nPrefix2) ? 0 : ((nPrefix1 < nPrefix2) ? -1 : 1) ;
            }
            else if (!suffix1.IsEmpty() && !suffix2.IsEmpty())
            {
                return (nSuffix1 == nSuffix2) ? 0 : ((nSuffix1 < nSuffix2) ? -1 : 1) ;
            }
            else
                return first.Cmp(second);
        }
    }
}

wxString wxStringSorter::GetPrefix(const wxString& str)
{
    wxString str2(str);
    if (GetFullPath())
        str2 = wxFileNameFromPath(str);
    wxString s;
    int len = str2.Length();
    int i;
    for (i = 0; i < len; i++)
    {
        wxChar ch = str2[i];
        if (wxIsdigit(ch))
            s << ch;
        else
            break;
    }
    return s;
}

wxString wxStringSorter::GetSuffix(const wxString& str)
{
    // Strip off the file extension
    wxString str2(str);
    if (GetFullPath())
        str2 = wxFileNameFromPath(str2);
    if (str2.Find(wxT('.')) != wxNOT_FOUND)
        str2 = str2.BeforeLast(wxT('.'));

    wxString s;
    int len = str2.Length();
    int i;
    for (i = len-1; i >= 0; i--)
    {
        wxChar ch = str2[i];
        if (wxIsdigit(ch))
        {
            wxString tmp;
            tmp << ch;
            s = tmp + s;
        }
        else
            break;
    }
    return s;
}
