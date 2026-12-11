/////////////////////////////////////////////////////////////////////////////
// Name:        wbRCImporter.h
// Purpose:     Exports/imports XRC
// Author:      Stefan Csomor
// Modified by: Julian Smart
// Created:     2003-01-13
// RCS-ID:      $Id: wbrcimporter.h,v 1.3 2007/12/24 07:15:00 anthemion Exp $
// Copyright:   (c) Stefan Csomor, Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBRCIMPORTER_H_
#define _WB_WBRCIMPORTER_H_

class pmDocument ;
class wbDialogDocument ;
class wbDialogControlDocument ;
class WXDLLEXPORT wxTextFile;

WX_DECLARE_STRING_HASH_MAP( int, wbStringIntHashMap );

class wbRCNode: public wxObject
{
public:
    wbRCNode()
    {
        m_parent = NULL;
        m_id = 0;
    }
    ~wbRCNode() { Clear(); if (m_parent) m_parent->Remove(this); }

    // Get children
    wxList& GetChildren() { return m_children; }

    // Get parent
    wbRCNode* GetParent() const { return m_parent; }

    // Get type
    const wxString& GetType() const { return m_type; }

    // Get name
    const wxString& GetName() const { return m_name; }

    // Get image name
    const wxString& GetImageName() const { return m_imageName; }

    // Get caption
    const wxString& GetCaption() const { return m_caption; }

    // Get class name
    const wxString& GetClassName() const { return m_className; }

    // Get id
    int GetId() const { return m_id; }

    // Get style
    const wxString& GetStyle() const { return m_windowStyle; }

    // Does it have this style?
    bool HasStyle(const wxString& style) const
    {
        return GetStyle().Find(style) != wxNOT_FOUND ;
    }

    // Get extended style
    const wxString& GetExStyle() const { return m_exWindowStyle; }

    // Get font spec
    const wxString& GetFontSpec() const { return m_fontSpec; }

    // Get size
    const wxSize& GetSize() const { return m_size; }

    // Get position
    const wxPoint& GetPosition() const { return m_pos; }

    // Clear all children
    void Clear()
    {
        m_children.DeleteContents(TRUE);
        m_children.Clear();
        m_children.DeleteContents(FALSE);
    }

    // Remove child
    void Remove(wbRCNode* child) { m_children.DeleteObject(child); }

    // Add child
    void Add(wbRCNode* child) { m_children.Append(child); }

public:

    // Resource type
    wxString    m_type;

    // Resource name
    wxString    m_name;

    // Resource id
    int         m_id;

    // Resource caption
    wxString    m_caption;

    // Class name (e.g. "SysTabControl32")
    wxString    m_className;

    // Image name, if present
    wxString    m_imageName;

    // Window style
    wxString    m_windowStyle;

    // Extended window style
    wxString    m_exWindowStyle;

    // Font spec
    wxString    m_fontSpec;

    // Resource size
    wxSize      m_size;

    // Resource position
    wxPoint     m_pos;

    // Children
    wxList      m_children;

    // Parent
    wbRCNode*   m_parent;
};

// A class to import dialogs from an RC file
class wbRCImporter: public wxObject
{
    DECLARE_CLASS(wbRCImporter)
public:
    wbRCImporter(wxWindow* windowForDialogUnits, bool usingDialogUnits) ;
    ~wbRCImporter() ;

	bool Import( pmDocument* root , const wxString& filename, const wxString& encoding) ;
	bool ImportDialog( pmDocument* document, wbRCNode* parent, const wxString& dialogResource ) ;
    wbRCNode* FindResource( wbRCNode* parent, const wxString& name, const wxString& className);

    bool ImportDialogProperties(wbProxy* proxy, wbRCNode* node);
    bool ImportChildren(wbProxy* proxy, wbRCNode* node);

    // Reset window styles
    bool ResetStyle(wbProxy* proxy);

    // Import window style
    bool ImportStyle(wbProxy* proxy, const wxString& styleString);

    // Import sizer flags
    bool ImportSizerFlags(wbProxy* proxy, const wxString& styleString);

    // Import image, returning the relative filename to use in the DialogBlocks element.
    // Doesn't re-import if image is already in the project.
    wxString ImportImage(const wxString& imageName);

    /// High-level import methods

    void ImportButton(wbProxy* proxy, wbRCNode* node);
    void ImportBitmapButton(wbProxy* proxy, wbRCNode* node);
    void ImportCheckBox(wbProxy* proxy, wbRCNode* node);
    void ImportChoice(wbProxy* proxy, wbRCNode* node);
    void ImportComboBox(wbProxy* proxy, wbRCNode* node);
    void ImportRadioButton(wbProxy* proxy, wbRCNode* node);
    void ImportRadioBox(wbProxy* proxy, wbRCNode* node);
    void ImportTextCtrl(wbProxy* proxy, wbRCNode* node);
    void ImportListBox(wbProxy* proxy, wbRCNode* node);
    void ImportSpinButton(wbProxy* proxy, wbRCNode* node);
    void ImportSpinCtrl(wbProxy* proxy, wbRCNode* node);
    void ImportSlider(wbProxy* proxy, wbRCNode* node);
    void ImportGauge(wbProxy* proxy, wbRCNode* node);
    void ImportStaticText(wbProxy* proxy, wbRCNode* node);
    void ImportStaticBitmap(wbProxy* proxy, wbRCNode* node);
    void ImportStaticLine(wbProxy* proxy, wbRCNode* node);
    void ImportStaticBox(wbProxy* proxy, wbRCNode* node);
    void ImportPanel(wbProxy* proxy, wbRCNode* node);
    void ImportScrolledWindow(wbProxy* proxy, wbRCNode* node);
    void ImportSplitterWindow(wbProxy* proxy, wbRCNode* node);
    void ImportCheckListBox(wbProxy* proxy, wbRCNode* node);
    void ImportTreeCtrl(wbProxy* proxy, wbRCNode* node);
    void ImportListCtrl(wbProxy* proxy, wbRCNode* node);
    void ImportForeignCtrl(wbProxy* proxy, wbRCNode* node);
    void ImportNotebook(wbProxy* proxy, wbRCNode* node);
    void ImportScrollBar(wbProxy* proxy, wbRCNode* node);
    void ImportGrid(wbProxy* proxy, wbRCNode* node);
    void ImportHtmlWindow(wbProxy* proxy, wbRCNode* node);
    void ImportDirCtrl(wbProxy* proxy, wbRCNode* node);
    void ImportCalendarCtrl(wbProxy* proxy, wbRCNode* node);

    void ImportSizerItem(wbProxy* proxy, wbRCNode* node, wbRCNode* parentNode);
    void ImportName(wbProxy* proxy, wbRCNode* node);

    // Handy low-level methods

    // Gets colour in HTML syntax (#RRGGBB).
    wxColour GetColour(wbRCNode *node, const wxString& param);

    // Gets the size (may be in dialog units).
    wxSize GetSize(wbRCNode *node, const wxString& param = wxT("size"));

    // Gets the position (may be in dialog units).
    wxPoint GetPosition(wbRCNode *node, const wxString& param = wxT("pos"));

    // Gets a dimension (may be in dialog units).
    wxCoord GetDimension(wbRCNode *node, const wxString& param, wxCoord defaultv = 0);

    // Gets a bitmap.
    wxBitmap GetBitmap(wbRCNode *node, const wxString& param = wxT("bitmap"),
                       wxSize size = wxDefaultSize);

    // Gets an icon.
    wxIcon GetIcon(wbRCNode *node, const wxString& param = wxT("icon"),
                   wxSize size = wxDefaultSize);

    // Gets a font.
    wxFont GetFont(wbRCNode *node, const wxString& param = wxT("font"));

    // Gets an array of strings from e.g. <content><item>...</item></content>
    bool GetStrings(wbRCNode* node, wxArrayString& strings, const wxString& contentName = wxT("content"),
        const wxString& itemName = wxT("item"));

    // Gets an array of strings from e.g. <content><item>...</item></content>
    // and puts them into a string, e.g. "Thing|One|Two".
    bool GetStrings(wbRCNode* node, wxString& strings, const wxString& contentName = wxT("content"),
        const wxString& itemName = wxT("item"));

/// Find a mutually exclusive property that is on and should
/// be switched off, when the given property is switched on.
    wbProperty* FindMutuallyExclusiveProperty(wbProxy* proxy, wbProperty* prop);

    /// Are we using dialog units for dialogs?
    bool UsingDialogUnits() const { return m_usingDialogUnits; }

    /// The window to use for dialog unit conversion
    wxWindow* GetWindowForDialogUnits() const { return m_windowForDialogUnits; }

    /// Get the image filenames
    wxArrayString& GetImageFilenames() { return m_imageFilenames; }
    void SetImageFilenames(const wxArrayString& filenames) { m_imageFilenames = filenames; }

    /// Get the image names
    wxArrayString& GetImageNames() { return m_imageNames; }
    void SetImageNames(const wxArrayString& names) { m_imageNames = names; }

protected:

    /// Window to use for converting units, given
    /// then a panel or dialog hasn't been created yet.
    wxWindow* m_windowForDialogUnits;

    /// Will we create a dialog using dialog units?
    bool m_usingDialogUnits;

    /// String -> int identifier hashmap
    wbStringIntHashMap m_identifiers;

    /// Image names and filenames
    wxArrayString    m_imageFilenames;
    wxArrayString    m_imageNames;

    // The RC filename
    wxString        m_rcFilename;

};

// A class to parse a .RC file, returning
// a wbRCNode containing further nodes (one per dialog resource).
class wbRCParser: public wxObject
{
    DECLARE_CLASS(wbRCParser)
public:
    wbRCParser() { m_topLevelNode = NULL; }
    ~wbRCParser() { }

    /// Parse the RC file.
    wbRCNode* Parse(wbStringIntHashMap& identifierMap, const wxString& filename, const wxString& encoding);

    /// Try to find and parse a dialog at this line.
    bool ParseDialog(wxTextFile& textFile, int& i, wbRCNode* parent);

    /// Try to find and parse an image at this line
    bool ParseImage(wxTextFile& textFile, int& i);

    /// Is there a dialog at this line?
    bool IsDialog(wxTextFile& textFile, int& i);

    /// Is there an image at this line?
    bool IsImage(wxTextFile& textFile, int& i);

    /// Try to find and parse a control at this line.
    bool ParseControl(wbRCNode* parent, wxTextFile& textFile, int& i);

    /// Concatenate lines that belong to the same definition
    void EatLinesUntilKeyword(wxTextFile& textFile, wxString& line, int& i);

    /// Parse and return double-quoted string.
    wxString ParseString(wxString& line, bool* foundString = NULL);

    /// Split string into tokens separated by spaces or strings
    bool SplitString(const wxString& line, wxArrayString& tokens);

    /// Is this a keyword?
    bool IsKeyword(const wxString& word);

    /// Get size and position.
    void GetSizeAndPosition(wbRCNode* node, wxString& line);

    /// Get the line without the first token.
    wxString Rest(const wxString& str);

    /// Get the image filenames
    wxArrayString& GetImageFilenames() { return m_imageFilenames; }

    /// Get the image names
    wxArrayString& GetImageNames() { return m_imageNames; }

protected:
    wbRCNode* m_topLevelNode;

    wxArrayString    m_imageFilenames;
    wxArrayString    m_imageNames;
};

#endif
// _WB_WBRCIMPORTER_H_

