/////////////////////////////////////////////////////////////////////////////
// Name:        wbXRCExporter.h
// Purpose:     Exports XRC from a project.
// Author:      Stefan Csomor
// Modified by: Julian Smart
// Created:     2003-01-13
// RCS-ID:      $Id: wbxrcexporter.h,v 1.11 2007/09/25 17:52:30 anthemion Exp $
// Copyright:   (c) Stefan Csomor, Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBXRCEXPORTER_H_
#define _WB_WBXRCEXPORTER_H_

#include "wx/artprov.h"

class pmDocument ;
class wxOutputStream ;
class wxMBConv ;
class wbDialogDocument ;
class wbDialogControlDocument ;
class wxXmlNode;
class wbCustomControlDefinition;

// A class to export the dialog resources starting from a node
class wbXRCExporter: public wxObject
{
    DECLARE_CLASS(wbXRCExporter)
public:
    // If doConversion is false, won't try to convert to file encoding.
    // For example if we're writing to a wxString, pass false.
    wbXRCExporter(bool isPreview = false, bool doConversion = true, bool exportAllResources = false) ;
    ~wbXRCExporter() ;

	bool Export( pmDocument* root , wxOutputStream &out, const wxString& encoding = wxEmptyString) ;
	void ExportNode( pmDocument* node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) ;
	int ExportDialogNode( wbDialogDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) ;
	int ExportDialogControlNode( wbDialogControlDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) ;

    // Returns the number of extra object levels we need to close (normally zero)
	int ExportDialogControlNodeSpecifics( wbDialogControlDocument *node, wbProxy* proxy, wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) ;
	void ExportDialogSizerNodeSpecifics( wbDialogControlDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) ;
	void WriteFont( wbDialogDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv,
        const wxString& propName = wxT("Font"), const wxString& tagName = wxT("font") ) ;

    bool ExportBitmap(const wxString& bitmapFilename, const wxString& tagName, wbDialogModuleClientData* clientData, wxOutputStream &out, int indent, wxMBConv* memconv, wxMBConv* fileconv);
    bool ExportResource(const wxString& resourceFilename, const wxString& tagName, wbDialogModuleClientData* clientData, wxOutputStream &out, int indent, wxMBConv* memconv, wxMBConv* fileconv);

    bool WriteXRCEdEvents(wbWindowProxy* proxy, wxOutputStream &out, int& indent, wxMBConv* memconv, wxMBConv* fileconv);

    /// Write a string tag/value
    void WriteTag(const wxString& tag, const wxString& value, int indent);

    /// Write a tag converting the raw string to HTML
    void WriteTagConvertingToHTML(const wxString& tag, const wxString& value, int indent);

    /// Write a bool tag/value
    void WriteTag(const wxString& tag, bool value, int indent);

    /// Write an integer tag/value
    void WriteTag(const wxString& tag, int value, int indent);

    /// Write content/items
    void WriteListContent(wbProxy* proxy, const wxArrayString& itemsArray, int indent, const wxString& tag = wxT("content"));

protected:
    bool                m_isPreview;
    bool                m_doConversion;
    
    // Export all resources, not just those found in elements
    bool                m_exportAllResources;

    wxMBConv*           m_convFile;
    wxMBConv*           m_convMem;
    wxOutputStream*     m_outputStream;
};

// A class to import a selected dialog resource
class wbXRCImporter: public wxObject
{
    DECLARE_CLASS(wbXRCImporter)
public:
    wbXRCImporter(wxWindow* windowForDialogUnits, bool usingDialogUnits) ;
    ~wbXRCImporter() ;

	bool Import( pmDocument* root , const wxString& filename) ;
	bool ImportResource( pmDocument* document , wxXmlNode* parent, const wxString& dialogResource ) ;
    wxXmlNode* FindResource( wxXmlNode* parent, const wxString& name, const wxString& className);

    bool ImportDialogProperties(wbProxy* proxy, wxXmlNode* node);
    bool ImportPropertySheetDialogProperties(wbProxy* proxy, wxXmlNode* node);
    bool ImportFrameProperties(wbProxy* proxy, wxXmlNode* node);
    bool ImportMenuProperties(wbProxy* proxy, wxXmlNode* node);
    bool ImportMenuBarProperties(wbProxy* proxy, wxXmlNode* node);
    bool ImportWizard(wbProxy* proxy, wxXmlNode* node);

    bool ImportChildren(wbProxy* proxy, wxXmlNode* node);
    bool ImportChild(const wxString& className, wbProxy* child, wxXmlNode* node);

    // Import window style
    bool ImportStyle(wbProxy* proxy, const wxString& styleString, bool extendedStyle = false);

    // Import sizer flags
    bool ImportSizerFlags(wbProxy* proxy, const wxString& styleString);

    /// High-level import methods

    void ImportBoxSizer(wbProxy* proxy, wxXmlNode* node);
    void ImportGridSizer(wbProxy* child, wxXmlNode* node, const wxString& className);
    void ImportStaticBoxSizer(wbProxy* child, wxXmlNode* node);
#if wbUSE_STDDIALOGBUTTONSIZER
    void ImportStdDialogButtonSizer(wbProxy* proxy, wxXmlNode* node);
#endif
    void ImportButton(wbProxy* proxy, wxXmlNode* node);
    void ImportBitmapButton(wbProxy* proxy, wxXmlNode* node);
    void ImportCheckBox(wbProxy* proxy, wxXmlNode* node);
    void ImportChoice(wbProxy* proxy, wxXmlNode* node);
    void ImportComboBox(wbProxy* proxy, wxXmlNode* node);
    void ImportRadioButton(wbProxy* proxy, wxXmlNode* node);
    void ImportRadioBox(wbProxy* proxy, wxXmlNode* node);
    void ImportTextCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportListBox(wbProxy* proxy, wxXmlNode* node);
    void ImportSpinButton(wbProxy* proxy, wxXmlNode* node);
    void ImportSpinCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportSlider(wbProxy* proxy, wxXmlNode* node);
    void ImportGauge(wbProxy* proxy, wxXmlNode* node);
    void ImportStaticText(wbProxy* proxy, wxXmlNode* node);
    void ImportStaticBitmap(wbProxy* proxy, wxXmlNode* node);
    void ImportStaticLine(wbProxy* proxy, wxXmlNode* node);
    void ImportStaticBox(wbProxy* proxy, wxXmlNode* node);
    void ImportPanel(wbProxy* proxy, wxXmlNode* node);
    void ImportScrolledWindow(wbProxy* proxy, wxXmlNode* node);
    void ImportSplitterWindow(wbProxy* proxy, wxXmlNode* node);
    void ImportCheckListBox(wbProxy* proxy, wxXmlNode* node);
    void ImportTreeCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportListCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportForeignCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportCustomCtrl(wbProxy* proxy, wxXmlNode* node, wbCustomControlDefinition* def);
    void ImportNotebook(wbProxy* proxy, wxXmlNode* node);
    void ImportScrollBar(wbProxy* proxy, wxXmlNode* node);
    void ImportGrid(wbProxy* proxy, wxXmlNode* node);
    void ImportHtmlWindow(wbProxy* proxy, wxXmlNode* node);
    void ImportDirCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportCalendarCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportDatePickerCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportWizardPage(wbProxy* proxy, wxXmlNode* node, const wxString& className);
    void ImportMenu(wbProxy* proxy, wxXmlNode* node);
    void ImportMenuItem(wbProxy* proxy, wxXmlNode* node);
    void ImportMenuBar(wbProxy* proxy, wxXmlNode* node);
    void ImportToolBar(wbProxy* proxy, wxXmlNode* node);
    void ImportToolBarButton(wbProxy* proxy, wxXmlNode* node);
    void ImportStatusBar(wbProxy* proxy, wxXmlNode* node);

    void ImportFilePickerCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportDirPickerCtrl(wbProxy* proxy, wxXmlNode* node);
    void ImportColourPickerCtrl(wbProxy* proxy, wxXmlNode* node);

    void ImportSizerItem(wbProxy* proxy, wxXmlNode* node, wxXmlNode* parentNode);
    void ImportName(wbProxy* proxy, wxXmlNode* node);
    void ImportIdValue(wbProxy* proxy, wxXmlNode* node);

    // Handy low-level methods

    // Returns true if the node has a property class equal to classname,
    // e.g. <object class="wxDialog">.
    bool IsOfClass(wxXmlNode *node, const wxString& classname);

    int GetID(wxXmlNode *node);

    // Gets node content from wxXML_ENTITY_NODE
    // The problem is, <tag>content<tag> is represented as
    // wxXML_ENTITY_NODE name="tag", content=""
    //    |-- wxXML_TEXT_NODE or
    //        wxXML_CDATA_SECTION_NODE name="" content="content"
    wxString GetNodeContent(wxXmlNode *node);

    // Check to see if a parameter exists.
    bool HasParam(wxXmlNode *node, const wxString& param);

    // Finds the node or returns NULL.
    wxXmlNode *GetParamNode(wxXmlNode *node, const wxString& param);

    // Finds the parameter value or returns the empty string.
    wxString GetParamValue(wxXmlNode *node, const wxString& param);

    // Gets text from param and does some conversions:
    // - replaces \n, \r, \t by respective chars (according to C syntax)
    // - replaces _ by & and __ by _ (needed for _File => &File because of XML)
    // - calls wxGetTranslations (unless disabled in wxXmlResource)
    wxString GetText(wxXmlNode *node, const wxString& param, bool translate = FALSE);

    // Returns the resource name.
    wxString GetName(wxXmlNode *node);

    // Gets a bool flag (1, t, yes, on, true are TRUE, everything else is FALSE).
    bool GetBool(wxXmlNode *node, const wxString& param, bool defaultv = FALSE);

    // Gets the integer value from the parameter.
    long GetLong(wxXmlNode *node,  const wxString& param, long defaultv = 0 );

    /// Gets a double
    float GetFloat(wxXmlNode *node, const wxString& param, float defaultv = 0.0);

    // Gets colour in HTML syntax (#RRGGBB).
    wxColour GetColour(wxXmlNode *node, const wxString& param);

    // Gets the size (may be in dialog units).
    wxSize GetSize(wxXmlNode *node, const wxString& param = wxT("size"));

    // Gets the position (may be in dialog units).
    wxPoint GetPosition(wxXmlNode *node, const wxString& param = wxT("pos"));

    // Gets a dimension (may be in dialog units).
    wxCoord GetDimension(wxXmlNode *node, const wxString& param, wxCoord defaultv = 0);

    // Imports a bitmap
    bool ImportBitmap(wbProxy* proxy, wxXmlNode *node, const wxString& param, const wxString& property) ;

    // Gets a bitmap.
    wxBitmap GetBitmap(wxXmlNode *node, const wxString& param = wxT("bitmap"),
                       const wxArtClient& defaultArtClient = wxART_OTHER,
                       wxSize size = wxDefaultSize);

    // Gets an icon.
    wxIcon GetIcon(wxXmlNode *node, const wxString& param = wxT("icon"),
                   const wxArtClient& defaultArtClient = wxART_OTHER,
                   wxSize size = wxDefaultSize);

    // Gets a font.
    wxFont GetFont(wxXmlNode *node, const wxString& param = wxT("font"));

    // Gets a font and translates to DialogBlocks comma-delimited string format.
    wxString GetFontDB(wxXmlNode *node, const wxString& param = wxT("font"));

    // Gets an array of strings from e.g. <content><item>...</item></content>
    bool GetStrings(wxXmlNode* node, wxArrayString& strings, const wxString& contentName = wxT("content"),
        const wxString& itemName = wxT("item"));

    // Gets an array of strings from e.g. <content><item>...</item></content>
    // and puts them into a string, e.g. "Thing|One|Two".
    bool GetStrings(wxXmlNode* node, wxString& strings, const wxString& contentName = wxT("content"),
        const wxString& itemName = wxT("item"));

/// Find a mutually exclusive property that is on and should
/// be switched off, when the given property is switched on.
    wbProperty* FindMutuallyExclusiveProperty(wbProxy* proxy, wbProperty* prop);

    /// Are we using dialog units for dialogs?
    bool UsingDialogUnits() const { return m_usingDialogUnits; }

    /// The window to use for dialog unit conversion
    wxWindow* GetWindowForDialogUnits() const { return m_windowForDialogUnits; }

    /// The path containing the imported XRC
    const wxString& GetXRCPath() const { return m_XRCPath; }

    /// The root document
    pmDocument* GetRootDoc() const { return m_rootDoc; }

    /// The originally XRC file encoding
    const wxString& GetFileEncoding() const { return m_fileEncoding; }

protected:

    // Window to use for converting units, given
    // then a panel or dialog hasn't been created yet.
    wxWindow* m_windowForDialogUnits;

    // Will we create a dialog using dialog units?
    bool m_usingDialogUnits;

    // The path containing the imported XRC
    wxString    m_XRCPath;

    // The root document
    pmDocument* m_rootDoc;

    // The encoding the XRC file was encoded in
    wxString    m_fileEncoding;
};

#endif
