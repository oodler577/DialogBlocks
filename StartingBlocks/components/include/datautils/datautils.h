/////////////////////////////////////////////////////////////////////////////
// Name:        datautils.h
// Purpose:     Data utility functions and classes
// Author:      Julian Smart
// Modified by:
// Created:     30/1/2000
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _DATAUTILS_H_
#define _DATAUTILS_H_

#include "wx/hashmap.h"
#include "wx/dynarray.h"
#include "wx/stream.h"
#include "wx/datetime.h"

WX_DECLARE_STRING_HASH_MAP(wxString, wxGeneralPurposeStringHashMap);

class DataUtilities
{
public:
    // Returns TRUE if pt is wholly contained within rect
    static bool PtInRect(const wxRect& rect, const wxPoint& pt);

    // Returns TRUE if rect2 is wholly contained within rect1
    static bool WhollyContains(const wxRect& rect1, const wxRect& rect2);

    // Calculate the area that contains both rectangles
    static wxRect CombineRectangles(const wxRect& rect1, const wxRect& rect2);

    // Convert a colour to a 6-digit hex string
    static wxString ColourToHexString(const wxColour& col);

    // Convert 6-digit hex string to a colour
    static wxColour HexStringToColour(const wxString& hex);

    // Convert 2 or 4-digit hex number to decimal
    static int HexToDec(const wxString& hex);

    // Convert decimal integer to 2-character hex string
    static void DecToHex(int dec, char* buf);

    // Convert decimal integer to 4-character hex string
    static wxString DecToHex4(int dec);

    // Convert string to bool
    static bool StringToBool(const wxString& value);

    // Convert string to long
    static long StringToLong(const wxString& value);

    // Convert a wxFont to a string
    static wxString FontToString(const wxFont& font);

    // Convert a string to a wxFont
    static wxFont StringToFont(const wxString& str);

    // Convert a bold value to the value appropriate for the current
    // version of wxWidgets used to compile this file.
    static int ConvertBoldToCurrentValue(int iWeight);

    // Convert to old-style bold specification for maximum compatibility
    static int ConvertBoldToStandardValue(int iWeight);

    // Get HTML background colours for system colours
    static wxString GetHtmlSystemBackgroundColour();

    // Get HTML text colour for system colours
    static wxString GetHtmlSystemTextColour();

    // Get background and text body colours
    static wxString GetHtmlSystemBodyColours();

    // Strips invalid "--" sequences from an HTML comment
    static wxString MakeHtmlCommentValid(const wxString& comment);

    // Strips whitespace from beginning and/or end
    #define wxSTRIP_START 1
    #define wxSTRIP_END   2
    #define wxSTRIP_BOTH  3

    static wxString StripWhitespace(const wxString& str, int stripKind = wxSTRIP_BOTH, bool onlyNewlines = FALSE);

    // Gets the whitespace from the start or end, and returns the whitespace string.
    static wxString GetAndStripWhitespace(wxString& str, int stripKind);

    // Replaces non-space whitespace with spaces
    static wxString NormaliseWhitespace(const wxString& str);

    // Is this whitespace?
    static bool Iswhitespace(wxChar ch);

    // Capitalise the first letter
    static wxString CapitaliseFirst(const wxString& str);

    // Match 'matchText' against 'matchAgainst', optionally constraining to
    // whole-word only.
    static bool MatchString(const wxString& matchAgainst, const wxString& matchText, bool wholeWordOnly, int* position = NULL);

    // Match 'matchText' against 'matchAgainst', optionally constraining to
    // whole-word only.
    static bool MatchString(const wxString& matchAgainst, const wxString& matchText, bool wholeWordOnly, bool matchCase, int* position = NULL);

    // returns true if the string matches the pattern which may contain '*' and
    // '?' metacharacters (as usual, '?' matches any character and '*' any number
    // of them). You can escape wild characters with backslash.
    static bool MatchesWild(const wxString& mask, const wxString& toMatch);

    /// Like wxString::Find, but from a specific position in the string.
    static int FindFrom(const wxString& s, int pos, const wxString& toFind);

    /// Make a string out of a list
    static wxString ArrayToString(const wxArrayString& arr, const wxString& sep = wxT("|"));

    /// Make a list out of a string
    static wxArrayString StringToArray(const wxString& str, const wxString& sep = wxT("|"));

    /// Split a string without losing whitespace
    static wxArrayString SplitString(const wxString& value, const wxString& sep);

    /// Are any elements of this array in the string? Returns an index into the array if
    /// found, or wxNOT_FOUND if not found.
    static int ArrayElementsInString(const wxString& str, const wxArrayString& arr, bool caseInsensitive = false);

    /// Merge an array into another array
    static void MergeArrays(wxArrayString& dest, const wxArrayString& other);

    /// Append array
    static void AppendArray(wxArrayString& dest, const wxArrayString& other);

    /// Remove duplicates
    static void RemoveDuplicates(wxArrayString& dest);

    /// Reverse array
    static wxArrayString ReverseArray(const wxArrayString& arr);

    /// Find string in array, case insensitively
    static int FindCaseInsensitive(const wxArrayString& arr, const wxString& str);

    /// Convert HTML characters
    static void ConvertTextToHTML(wxString& str);

    /// Convert HTML characters
    static wxString TextToHTML(const wxString& str) { wxString s(str); ConvertTextToHTML(s); return s; }

    /// Escape text for URL
    static wxString EscapeText(const wxString& str);

    /// Different implementation, that only escapes specific characters.
    /// EscapeText() may generate garbage for code > 255
    static wxString EscapeText2(const wxString& str);

    /// Count frequency of character
    static int Freq(const wxString& str, wxChar ch);

    /// Convert number (1 to 26) to letter
    static wxString ConvertNumberToLetter(int n);

    /// Convert number (1 to 26) to letter, but use a, aa, aaa, then A, AA, AAA, AAAA etc.
	/// If upperCase is true, will start with upper case, but otherwise will only use
	/// upper case if running out of 3-digit lower case letters.
    static wxString ConvertNumberToLetterAdvanced(int n, bool upperCase = false);

    /// Convert number to Roman numeral
    static wxString ConvertNumberToRomanNumeral(int n);

    /// Is this string all digits?
    static bool IsAllDigits(const wxString& str);
    
    /// Is this string all digits or a decimal point?
    static bool IsAllDigitsOrDecimalPoint(const wxString& str);
    
    /// Is this string all alphanumeric?
    static bool IsAllAlpha(const wxString& str);
    
    /// Trim leading zeroes
    static void TrimLeadingZeroes(wxString& str);

    /// Convert to title case
    static wxString MakeTitleCase(const wxString& text);

    /// Convert a string to an array of lines
    static wxArrayString StringToLines(const wxString& text);

    /// Remove bad characters, such as field separators, that will cause problems when loading.
    static void RemoveBadCharacters(wxString& str);

    /// Check the heap status (Windows only)
    static bool HeapCheck();

    /// Convert a string containing a simple decimal to a double in a locale-independent manner
    static double LocaleIndependentStringToDouble(const wxString& str);

    /// Make sure any commas in  number are converted to points
    static wxString NormalizeDecimal(const wxString& str);

    /// Round to the specified number of decimal places
    static double Round(double number, int place);

    /// Round to an integer
    static int RoundToInt(float number);
    static int RoundToInt(double number);

    /// Approximately equal
    static bool ApproxEq(int n1, int n2, int tolerance = 1);

    /// Are these 2 integer arrays equal?
    static bool Eq(const wxArrayInt& arr1, const wxArrayInt& arr2);

    /// Make a string array out of an integer array
    static wxArrayString IntegerArrayToStringArray(const wxArrayInt& arr);
    
    /// Make an integer array out of a string array
    static wxArrayInt StringArrayToIntegerArray(const wxArrayString& arr);
    
    /// Generates a UUID
    /// from: http://stackoverflow.com/questions/2174768/clinuxgenerating-uuids-in-linux
    static wxString GenerateUUID();
    
    /// Is this a valid UUID?
    static bool IsValidUUID(const wxString& uuid);

    /// Generates a random number with the given number of 4-hex groups
    static wxString GenerateRandomHexNumber(int noGroups);
    
    /// Returns the initials for the given name
    static wxString GetInitialsForName(const wxString& name);

    /// Normalize accented characters to Ascii characters
    static wxString RemoveAccents(const wxString& str, bool preserveLength = false);

    /// Initialize hashmap for removing accents
    static void InitializeRemoveAccents();

    static wxGeneralPurposeStringHashMap sm_accentNormalizerHashMap;

    /// Remove unwanted characters when sorting
    static wxString RemoveUnwantedCharactersForSorting(const wxString& str);

    /// Scale size to fit while retaining aspect ratio
    static wxSize ScaleSizeToFit(const wxSize& originalSize, const wxSize& targetSize);

    /// Get more helpful string for operating system
    static wxString GetMoreHelpfulOSVersion(const wxString& os);

    /// Get operating system description
    static wxString GetOsDescription();

    /// Set of functions similar to wxString functions but always returning
    /// the full string if the character is not found.
    static wxString BeforeFirstIfPresent(const wxString& str, const wxChar& ch);
    static wxString BeforeLastIfPresent(const wxString& str, const wxChar& ch);
    static wxString AfterFirstIfPresent(const wxString& str, const wxChar& ch);
    static wxString AfterLastIfPresent(const wxString& str, const wxChar& ch);

    /// Format standard date + time as ISO 8601
    static wxString FormatISODateTime(const wxDateTime& dateTime);

    /// Format standard date + time as ISO 8601 separated by T
    static wxString FormatISODateTTime(const wxDateTime& dateTime);

    /// Format relative to GMT with T separator and trailing Z to indicate standard date,
    /// suitable for storing in files
    static wxString FormatISODateTimeUTC(const wxDateTime& dateTime);

    /// Calculate luminance
    static double CalculateLuminance(const wxColour& color);

    /// Compute a contrast ratio
    static double ComputeContrastRatio(const wxColour& col1, const wxColour& col2);

    /// Truncate string
    static wxString TruncateString(const wxString& str, int maxLen = 100);

    /// Set verbose logging. Doesn't do anything by itself.
    static bool GetVerboseLogging() { return sm_verboseLogging; }
    static void SetVerboseLogging(bool b) { sm_verboseLogging = b; }
    static bool sm_verboseLogging;
};

// Check system font name is valid/return font identifier
bool wbCheckSystemFontName(const wxString& systemFont, int* fontIdentifier = NULL);

// Return the font for the named system font
wxFont wbSystemFontNameToFont(const wxString& systemFont);

// Generate wxFont construction code for the given font spec
wxString wbFontSpecToCode(const wxString& fontStr);

// Convert font to font spec:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontToFontSpec(const wxFont& font, wxString& fontSpec);

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& fontSpec, wxFont& font);

// Helper: convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& fontSpec,
                     int& pointSize, int& fontFamily, int& fontStyle, int& fontWeight,
                     bool& fontUnderlined, wxString& fontFacename, wxString& systemFont);

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& fontSpec,
                     wxString& pointSize, wxString& fontFamily, wxString& fontStyle, wxString& fontWeight,
                     wxString& fontUnderlined, wxString& fontFacename, wxString& systemFont);

// Convert old-style font family to new
wxString wbFontFamilyOldToNew(const wxString& ff);

// Convert old-style font style to new
wxString wbFontStyleOldToNew(const wxString& fs);

// Convert old-style font weight to new
wxString wbFontWeightOldToNew(const wxString& fw);

/*!
  @class wxStringMatch

  A simple match class without the complications of wxRegEx.
  Separate multiple patterns with the pipe character (|).
  If using enhanced syntax, accept a ! at the start to mean 'not'.

  */
class wxStringMatch: public wxObject
{
public:
    enum { IgnoreSpaces = 0x01, EnhancedSyntax = 0x02 };
    wxStringMatch(long options = 0) { Init(); m_options = options; }
    wxStringMatch(const wxString& pattern, const wxString& sep, bool ignoreSpaces = false); // deprecated
    wxStringMatch(const wxString& pattern, long options = 0, const wxString& sep = wxT("|"));
    wxStringMatch(const wxStringMatch& match) { Init(); Copy(match); }

    void Init();
    void Copy(const wxStringMatch& match);
    void Clear() { m_patterns.Clear(); m_not = false; }

    void operator=(const wxStringMatch& match) { Init(); Copy(match); }

    bool Compile(const wxString& pattern, bool ignoreSpaces = false);
    bool Matches(const wxString& target) const;
    // Also returns the index of the matching pattern
    bool Matches(const wxString& target, int& idx) const;

    void SetNot(bool b = true) { m_not = b; }
    bool GetNot() const { return m_not; }

    long GetOptions() const { return m_options; }
    void SetOptions(long options) { m_options = options; }

    const wxArrayString& GetPatterns() const { return m_patterns; }

protected:
    wxArrayString   m_patterns;
    wxString        m_separator;
    long            m_options;
    bool            m_not;
};

WX_DECLARE_STRING_HASH_MAP(long, wxHelpTopicMappingStringToLongHashMap);

/*!
  @class wxHelpTopicMapping

  Takes id and topic files from the English and other language manuals,
  and creates a mapping that ensures we'll show the correct page even if there's
  a mismatch between identifier numbers between English and other manual.

  Also allows us to find the manual for a topic.

  */

class wxHelpTopicMapping
{
public:
    wxHelpTopicMapping() { Init(); }

    void Init() {}

    /// Clears the data.
    void Clear();

    /// Create the mapping. E.g.
    /// CreateMapping(appDir, wxT("en_GB/jutoh.bin"), wxT("fr_FR/jutoh.bin"), wxT("Resources/jutoh_ids.h"), wxT("Resources/jutoh_ids.h"));
    /// Note that you can calls this multiple times with different help files, so long as they have different
    /// identifiers.
    bool CreateMapping(const wxString& appDir, const wxString& englishArchiveLocation, const wxString& foreignArchiveLocation,
        const wxString& englishIds, const wxString& foreignIds, const wxString& bookName = wxEmptyString);

    /// Get the mapping from English language topic id to foreign language topic id
    long MapTopic(long englishTopicId) const;

    /// Get the integer id for the string topic. Gets the 'foreign', i.e. final
    /// id that should not be mapped further.
    long GetTopic(const wxString& topicId) const;

    /// Gets the book for the topic
    wxString GetBookForTopic(long topicId) const;

    /// Is the mapping valid?
    bool IsValid() const { return m_idHashMap.size() > 0; }

    /// Read topic name and id from a line
    bool ReadTopic(const wxString& line, wxString& topicName, int& id) const;

    wxLongToLongHashMap                     m_idHashMap;
    wxHelpTopicMappingStringToLongHashMap   m_topicHashMap;
    wxGeneralPurposeStringHashMap           m_topicToBookHashMap;
};

/*!
  @class wxStringParser

  A simple helper for parsing tokens in a string.
  */

class wxStringParser
{
public:
    wxStringParser(const wxString& data = wxEmptyString) { Init(); m_data = data; }

    void Init() {}

    const wxString& GetData() const { return m_data; }
    wxString& GetData() { return m_data; }
    void SetData(const wxString& data) { m_data = data; }

    bool StartCharacterIs(const wxChar& ch) const;
    
    wxChar GetFirst() const;
    
    wxChar ConsumeFirst();
    
    bool ConsumeString(wxString& str, const wxString& until = wxEmptyString);
    
    bool ConsumeSymbol(wxString& symbol, const wxString& until = wxEmptyString);
    
    bool ConsumeSpace();
    
    bool IsEmpty() const { return m_data.IsEmpty(); }

    wxString    m_data;
};

/*!
  @class wxRGBToHSL

  A helper for converting between RGB and HSL

  Original code by John Ratcliff:
  http://codesuppository.blogspot.co.uk/2012/06/hsl2rgb-convert-rgb-colors-to-hsl-or.html

  */

class wxRGBToHSL
{
public:
    wxRGBToHSL() { Init(); }
    wxRGBToHSL(const wxColour& col) { Init(); SetColour(col); }
    wxRGBToHSL(unsigned int h, unsigned int s, unsigned int l) { Init(); SetHSL(h, s, l); }

    void Init() { m_h = 0; m_s = 0; m_l = 0; }

    void SetColour(const wxColour& colour) { m_colour = colour; ConvertToHSL(); }
    const wxColour& GetColour() const { return m_colour; }

    void SetHSL(unsigned int h, unsigned int s, unsigned int l);
    bool GetHSL(unsigned int& h, unsigned int& s, unsigned int& l);

    bool Brighten(int amount);
    bool Darken(int amount);

    bool BrightenPercentage(float percent);
    bool DarkenPercentage(float percent);

// Implementation

    bool ConvertToHSL();
    bool ConvertToRGB();    

    void RGBToHSL(unsigned int color,unsigned int& h, unsigned int& s, unsigned int& l);
    unsigned int HSLToRGB(const unsigned int& h, const unsigned int& s, const unsigned int& l);
    unsigned int BrightenColor(unsigned int color,unsigned int amount);
    unsigned int DarkenColor(unsigned int color,unsigned int amount);

    static unsigned char GetRedValue(unsigned int color);
    static unsigned char GetGreenValue(unsigned int color);
    static unsigned char GetBlueValue(unsigned int color);
    static unsigned int GetRGB(unsigned char r,unsigned char g,unsigned char b);
    static void HSLToRGB_Subfunction(unsigned int& c, const float& temp1, const float& temp2, const float& temp3);

    wxColour        m_colour;
    unsigned int    m_h, m_s, m_l;
};

/**
    @class wxBigBufferedOutputStream

    A class that cuts down on unnecessary reallocation by having pointers to large
    buffers that are not deleted until the application exits.

  */

class wxBigStreamBuffer: public wxStreamBuffer
{
public:
    wxBigStreamBuffer(wxStreamBase& stream, BufMode mode):
      wxStreamBuffer(stream, mode)
      {
      }

    void SetNewStream(wxStreamBase& stream);
};

WX_DEFINE_ARRAY_PTR(wxBigStreamBuffer*, wxStreamBufferPtrArray);

class wxBigBufferedOutputStream: public wxBufferedOutputStream 
{
public:
    wxBigBufferedOutputStream(wxOutputStream& stream);
    ~wxBigBufferedOutputStream();

    void Init();

    // Override to check whether the stream buffer is valid at this point
    virtual void Sync();

    static void SetBufferSize(int sz) { sm_bufferSize = sz; }
    static void ClearAllBuffers();

    static wxStreamBuffer* AllocateBuffer(wxStreamBase& stream, int stackPtr);

    static wxStreamBufferPtrArray sm_buffers;
    // Keeps track of which buffer to use
    static int sm_stackPtr;
    static int sm_bufferSize;
};

/**
    @class wxStringSorter

    Sorts strings using various methods.

  */

class wxStringSorter
{
public:
    enum { None, Alphabetical, PrefixNumber, SuffixNumber, Intelligent };

    wxStringSorter() {}

    static void Sort(wxArrayString& arr);

    static void SetOrdering(int method) { sm_ordering = method; }
    static int GetOrdering() { return sm_ordering; }

    static void SetFullPath(bool b) { sm_fullPath = b; }
    static bool GetFullPath() { return sm_fullPath; }

    static int Cmp(const wxString& first, const wxString& second);

    static wxString GetPrefix(const wxString& str);
    static wxString GetSuffix(const wxString& str);

    static int sm_ordering;
    static bool sm_fullPath;
};

#endif
    // _DATAUTILS_H_
