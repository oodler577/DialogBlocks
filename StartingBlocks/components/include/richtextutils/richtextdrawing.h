/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdrawing.h
// Purpose:     Drawing object implementation for wxRTC.
//              An object that contain multiple kinds of image: bitmap, SVG
//              and optionally MathML.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTDRAWING_H_
#define _WX_RICHTEXTDRAWING_H_

/*!
 * Includes
 */

#include "wx/dynarray.h"
#include "wx/dataobj.h"
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextimagefield.h"

class wxRichTextDrawingInfo;
class wxRichTextObjectPropertiesData;
class wxRichTextFormattingDialog;

/*!
  @class wxRichTextDrawingObjectOptions

  Options for SVG to bitmap conversion and
  loading from file.
 */

class wxRichTextDrawingObjectOptions
{
public:
    wxRichTextDrawingObjectOptions() { Init(); }
    wxRichTextDrawingObjectOptions(const wxRichTextDrawingObjectOptions& options) { Copy(options); }
    void Init();
    void Copy(const wxRichTextDrawingObjectOptions& options);
    void CopyFromApplication(); // Use variables from the current project
    void operator=(const wxRichTextDrawingObjectOptions& options) { Copy(options); }
    bool operator==(const wxRichTextDrawingObjectOptions& options) const;
    bool HasOnLoadActions() const;
    bool HasOnSaveActions() const;

    wxString    m_externalImageFolder;
    int         m_bitmapType; // wxWidgets bitmap types
    int         m_bitmapQuality;
    bool        m_loadFromExternalSVG;
    bool        m_saveToExternalSVG;
    bool        m_loadFromExternalBitmap;
    bool        m_saveToExternalBitmap;
    bool        m_dynamicallyConvertSVGToBitmap;
    bool        m_removeBitmapFromDocument;
};

/*!
    @class wxRichTextDrawingObjectTemplate

  Provides information about a particular kind of
  special object. Derive from this for each object, and
  provide Clone and other virtual functions.
 */

class wxRichTextDrawingObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextDrawingObjectTemplate)
public:
    wxRichTextDrawingObjectTemplate() { Init(); }
    wxRichTextDrawingObjectTemplate(const wxRichTextDrawingObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextDrawingObjectTemplate(*this); }

    void operator =(const wxRichTextDrawingObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextDrawingObjectTemplate& obj);

    void Init();

// Override these

    /// Helper for creating a field/special object
    virtual wxRichTextObject* CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    // Helper function to show the formatting dialog with the drawing page.
    bool DoShowEditor(wxRichTextCtrl* ctrl, wxRichTextObject* richTextObj,
                    wxRichTextDrawingInfo& drawingInfoIn, wxRichTextObjectPropertiesData& advancedPropertiesIn,
                    wxRichTextProperties& extraPropertiesIn,
                    wxRichTextDrawingInfo& drawingInfoOut, wxRichTextObjectPropertiesData& advancedPropertiesOut,
                    wxRichTextProperties& extraPropertiesOut,
                    wxRichTextFormattingDialog& dialog);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Drawing")); }

    /// Should we be able to edit attributes affecting highlighting?
    virtual bool CanEditHighlighting() const { return false; }

// New functions

    /// Override to provide a choice of files for the properties dialog.
    virtual wxArrayString GetFiles() { return wxArrayString(); }

    /// Prompts for and inserts a new drawing object
    void PromptForNewDrawing(wxRichTextCtrl* ctrl, const wxArrayString& resourceNames);

    /// Previews SVG or XML code in a browser. Type is svg or mathml.
    static bool PreviewXML(const wxRichTextDrawingInfo& info, const wxString& type, wxWindow* parent);

    /// Shows an HTML file.
    static bool ShowHTMLFile(const wxString& htmlFile, wxWindow* parent);

    /// Edits a file, prompting the user to reload it
    static bool EditFile(const wxString& filename, const wxString& fileType, wxWindow* parent);

    /// Strips out lines that can't appear inline
    static wxString StripXMLDirectives(const wxString& xml);

    /// Finds the formats that this particular object should output
    wxArrayString GetFormatsForTag(const wxString& tag) const;

    /// Updates a buffer after loading according to the options specified.
    /// Returns the number of changes.
    static int ProcessDrawingObjectsAfterLoading(wxRichTextParagraphLayoutBox& box, const wxRichTextDrawingObjectOptions& options, bool forceUpdate = false);

    /// Updates a drawing object after loading according to the options specified.
    /// Returns the number of changes.
    static int ProcessDrawingObjectAfterLoading(wxRichTextImageField* field, const wxRichTextDrawingObjectOptions& options, bool forceUpdate = false);

    /// Updates a buffer before saving according to the options specified.
    /// Returns the number of changes.
    static int ProcessDrawingObjectsBeforeSaving(wxRichTextParagraphLayoutBox& box, const wxRichTextDrawingObjectOptions& options, bool forceUpdate = false);

    /// Updates a drawing object before saving according to the options specified.
    /// Returns the number of changes.
    static int ProcessDrawingObjectBeforeSaving(wxRichTextImageField* field, const wxRichTextDrawingObjectOptions& options, bool forceUpdate = false);

    /// Get the timestamp for now
    static wxString GetTimeStampNow();

    /// Get the timestamp for the given filename, or empty if file does not exist
    static wxString GetTimeStamp(const wxString& filename);

    /// Is time1 later than time2?
    static bool IsLaterThan(const wxString& time1, const wxString& time2);

    /// Get the full path of the external file for the given drawing object
    static wxString GetFullPath(const wxRichTextDrawingInfo& info, const wxRichTextDrawingObjectOptions& options, bool isBitmap);

    /// Get the actual bitmap type by looking at various sources
    static wxBitmapType GetBitmapType(const wxRichTextDrawingInfo& info, const wxRichTextDrawingObjectOptions& options);

    /// Convert SVG to bitmap
    static bool ConvertSVGToBitmap(wxRichTextDrawingInfo& info, const wxRichTextDrawingObjectOptions& options);

protected:
};

#if wxUSE_DATAOBJ && defined(wxHAVE_RICHTEXT2)

/**
    @class wxMathMLDataObject

    Implements a MathML data object for clipboard transfer.
*/

class wxMathMLDataObject: public wxDataObjectSimple
{
public:
    wxMathMLDataObject(const wxString& mathML = wxEmptyString);
    virtual ~wxMathMLDataObject();

    /**
        Returns the MathML text
    */
    const wxString& GetMathML() const { return m_mathML; }

    /**
        Returns the id for the new data format.
    */
    static const wxChar* GetMathMLFormatId() { return ms_mathMLFormatId; }

    // base class pure virtuals

    virtual wxDataFormat GetPreferredFormat(Direction dir) const;
    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *pBuf) const;
    virtual bool SetData(size_t len, const void *buf);

    // prevent warnings

    virtual size_t GetDataSize(const wxDataFormat&) const { return GetDataSize(); }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const { return GetDataHere(buf); }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf) { return SetData(len, buf); }

protected:
    wxDataFormat            m_formatMathML;     // our custom format
    wxString                m_mathML;           // our data
    static const wxChar*    ms_mathMLFormatId;  // our format id
};

/**
    @class wxSVGDataObject

    Implements an SVG data object for clipboard transfer, as implemented by Inkscape (image/svg+xml)
*/

class wxSVGDataObject: public wxDataObjectSimple
{
public:
    wxSVGDataObject(const wxString& svg = wxEmptyString);
    virtual ~wxSVGDataObject();

    /**
        Returns the SVG text
    */
    const wxString& GetSVG() const { return m_svg; }

    /**
        Returns the id for the new data format.
    */
    static const wxChar* GetSVGFormatId() { return ms_svgFormatId; }

    // base class pure virtuals

    virtual wxDataFormat GetPreferredFormat(Direction dir) const;
    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *pBuf) const;
    virtual bool SetData(size_t len, const void *buf);

    // prevent warnings

    virtual size_t GetDataSize(const wxDataFormat&) const { return GetDataSize(); }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const { return GetDataHere(buf); }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf) { return SetData(len, buf); }

protected:
    wxDataFormat            m_formatSVG;     // our custom format
    wxString                m_svg;           // our data
    static const wxChar*    ms_svgFormatId;  // our format id
};

/**
    @class wxPNGDataObject

    Implements a PNG data object for clipboard transfer, as implemented by Inkscape (PNG)
*/

class wxPNGDataObject: public wxDataObjectSimple
{
public:
    wxPNGDataObject();
    wxPNGDataObject(const wxRichTextImageBlock& imageBlock);
    virtual ~wxPNGDataObject();

    void Init();

    /**
        Returns the image block
    */
    const wxRichTextImageBlock& GetImageBlock() const { return m_imageBlock; }
    wxRichTextImageBlock& GetImageBlock() { return m_imageBlock; }

    /**
        Returns the id for the new data format.
    */
    static const wxChar* GetPNGFormatId() { return ms_pngFormatId; }

    // base class pure virtuals

    virtual wxDataFormat GetPreferredFormat(Direction dir) const;
    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *pBuf) const;
    virtual bool SetData(size_t len, const void *buf);

    // prevent warnings

    virtual size_t GetDataSize(const wxDataFormat&) const { return GetDataSize(); }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const { return GetDataHere(buf); }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf) { return SetData(len, buf); }

protected:
    wxDataFormat            m_formatPNG;     // our custom format
    wxRichTextImageBlock    m_imageBlock;    // our data
    static const wxChar*    ms_pngFormatId;  // our format id
};

/**
    @class wxEmbeddedODTData

    Represents embedded ODT data as raw binary data.
*/

class wxEmbeddedODTData: public wxObject
{
public:
    wxEmbeddedODTData() { Init(); }
    ~wxEmbeddedODTData() { Clear(); }
    wxEmbeddedODTData(const wxEmbeddedODTData& data) { Init(); Copy(data); }

    void operator=(const wxEmbeddedODTData& data) { Copy(data); }
    void Copy(const wxEmbeddedODTData& data);
    void Init() { m_size = 0; m_data = NULL; }
    void Clear();

    bool IsOk() const { return m_size > 0 && m_data != NULL; }

    void SetSize(int sz) { m_size = sz; }
    int GetSize() const { return m_size; }

    /// Sets the pointer
    void SetData(unsigned char* data);
    unsigned char* GetData() const { return m_data; }

    /// Makes a copy
    void CopyData(unsigned char* data, int size);

    /// Copies data to a file
    bool CopyToFile(const wxString& filename) const;

    /// Gets the text of the named entry in the ODT data
    wxString GetFileText(const wxString& entryName) const;

    /// Gets the text of the content.xml file in the ODT data
    wxString GetContentXML() const { return GetFileText(wxT("content.xml")); }

    /// Gets the mime type in the ODT data, if any
    wxString GetMimeType() const { return GetFileText(wxT("mimetype")); }

public:
    int m_size;
    unsigned char* m_data;
};

/**
    @class wxEmbeddedODTDataObject

    Implements embedded ODT data object for clipboard transfer.
*/

class wxEmbeddedODTDataObject: public wxDataObjectSimple
{
public:
    wxEmbeddedODTDataObject(const wxEmbeddedODTData& data);
    wxEmbeddedODTDataObject();
    virtual ~wxEmbeddedODTDataObject();

    void Init();

    /**
        Returns the data
    */
    const wxEmbeddedODTData& GetODTData() const { return m_odtData; }

    /**
        Returns the id for the new data format.
    */
    static const wxChar* GetODTDataFormatId() { return ms_odtDataFormatId; }

    // base class pure virtuals

    virtual wxDataFormat GetPreferredFormat(Direction dir) const;
    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *pBuf) const;
    virtual bool SetData(size_t len, const void *buf);

    // prevent warnings

    virtual size_t GetDataSize(const wxDataFormat&) const { return GetDataSize(); }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const { return GetDataHere(buf); }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf) { return SetData(len, buf); }

protected:
    wxDataFormat            m_formatODTData;     // our custom format
    wxEmbeddedODTData       m_odtData;           // our data
    static const wxChar*    ms_odtDataFormatId;  // our format id
};

#endif
    // wxUSE_DATAOBJ && defined(wxHAVE_RICHTEXT2)

#endif
    // _WX_RICHTEXTDRAWING_H_
