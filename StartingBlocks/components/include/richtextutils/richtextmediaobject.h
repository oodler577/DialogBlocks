/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmediaobject.h
// Purpose:     Media properties implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-08-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTMEDIAOBJECT_H_
#define _WX_RICHTEXTMEDIAOBJECT_H_

class wxRichTextMediaInfo;
class wxRichTextObjectPropertiesData;
class wxRichTextFormattingDialog;

/*!
 * Includes
 */

#include "richtextutils/richtextimageobject.h"
#include "wx/dynarray.h"

/*!
    @class wxRichTextMediaObjectTemplate

  Provides information about a particular kind of
  special object. Derive from this for each object, and
  provide Clone and other virtual functions.
 */

class wxRichTextMediaObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextMediaObjectTemplate)
public:
    wxRichTextMediaObjectTemplate() { Init(); }
    wxRichTextMediaObjectTemplate(const wxRichTextMediaObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextMediaObjectTemplate(*this); }

    void operator =(const wxRichTextMediaObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextMediaObjectTemplate& obj);

    void Init();

// Override these

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    static bool DoShowEditor(wxRichTextCtrl* ctrl, wxRichTextObject* richTextObj,
                    wxRichTextMediaInfo& mediaInfoIn, wxRichTextObjectPropertiesData& advancedPropertiesIn, wxRichTextProperties& extraPropertiesIn,
                    wxRichTextMediaInfo& mediaInfoOut, wxRichTextObjectPropertiesData& advancedPropertiesOut, wxRichTextProperties& extraPropertiesOut,
                    wxRichTextFormattingDialog& dialog);

    /// Prompt for a new media object
    bool PromptForNewMediaObject(wxRichTextCtrl* ctrl);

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

    /// Whether to show the property editor on left-click, instead of a URL dialog.
    virtual bool ShowPropertyEditorOnLeftClick(wxRichTextSpecialObject& WXUNUSED(obj)) { return false; }

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Media Object")); }

    /// Override to provide a choice of files for the properties dialog.
    virtual wxArrayString GetFiles() { return wxArrayString(); }

    /// Override to get the media type for the given filename.
    virtual wxString GetMediaType(const wxString& filename) { return wxEmptyString; }

    /// Override to provide a choice of media types for the properties dialog.
    virtual wxArrayString GetMediaTypes() { return wxArrayString(); }

#if wxUSE_RICHTEXT_FIELDS
    /// Sets the properties FieldLabel (and optionally FieldObjectNameOverride)
    /// so that wxRichTextFieldTypeSpecialObject can render the labels inside the field.
    /// Call this when the user has made edits that might affect the field label(s).
    virtual void UpdateFieldLabels(wxRichTextSpecialObject& obj);

    /// Gets the default background colour for the field.
    /// CYAN
    virtual wxColour GetDefaultColour() const { return wxColour(225, 252, 255); }
#endif

    /// Enable or disable media object generation
    static void SetMediaObjectsEnabled(bool enable) { sm_enableMediaObjects = enable; }

    /// Enable or disable media object generation
    static bool GetMediaObjectsEnabled() { return sm_enableMediaObjects; }

protected:
    static bool sm_enableMediaObjects;
};

/*
    @class wxRichTextMediaInfo

    Stores image info for passing to image properties dialog.
  
*/

class wxRichTextMediaInfo: public wxRichTextImageInfo
{
DECLARE_CLASS(wxRichTextMediaInfo)

public: 
    wxRichTextMediaInfo() { Init(); }

    wxRichTextMediaInfo(const wxRichTextMediaInfo& info) { Copy(info); }
    wxRichTextMediaInfo(const wxRichTextSpecialObject& obj);

    void operator =(const wxRichTextMediaInfo& info) { Copy(info); }
    bool operator ==(const wxRichTextMediaInfo& info) const;

    void Copy(const wxRichTextMediaInfo& info);
    void CopyTo(wxRichTextSpecialObject& obj) const;
    void CopyFrom(const wxRichTextSpecialObject& obj);

    void Init();

#ifdef wxHAVE_RICHTEXT2
    /// Convert info to properties
    static bool InfoToProperties(const wxRichTextMediaInfo& info, wxRichTextProperties& properties, wxRichTextObject* obj);

    /// Convert properties to info.
    static bool PropertiesToInfo(const wxRichTextProperties& properties, wxRichTextMediaInfo& info, wxRichTextObject* obj);
#endif

    const wxString& GetFilename() const { return m_filename; }
    void SetFilename(const wxString& filename) { m_filename = filename; }

    const wxString& GetPosterFilename() const { return m_posterFilename; }
    void SetPosterFilename(const wxString& filename) { m_posterFilename = filename; }

    bool GetShowControls() const { return m_showControls; }
    void SetShowControls(bool controls) { m_showControls = controls; }

    const wxString& GetTitle() const { return m_title; }
    void SetTitle(const wxString& title) { m_title = title; }

    const wxString& GetMediaKind() const { return m_mediaKind; }
    void SetMediaKind(const wxString& kind) { m_mediaKind = kind; }

    const wxString& GetMediaType() const { return m_mediaType; }
    void SetMediaType(const wxString& t) { m_mediaType = t; }

    const wxString& GetTracks() const { return m_tracks; }
    void SetTracks(const wxString& t) { m_tracks = t; }

#ifdef wxHAVE_RICHTEXT2
    const wxRichTextAttr& GetAttributes() const { return m_attr; }
    void SetAttributes(const wxRichTextAttr& attr) { m_attr = attr; }
#endif

    wxString        m_filename;
    wxString        m_posterFilename;
    bool            m_showControls;

    wxString        m_title;
    wxString        m_mediaKind;
    wxString        m_mediaType; // MIME type or (auto) or blank
    wxString        m_tracks; // track1;kind1;language1|track2;kind2;language2
#ifdef wxHAVE_RICHTEXT2
    wxRichTextAttr  m_attr;
#endif
};

// A class for manipulating track information
class wxRichTextMediaTrackInfo
{
public:
    wxRichTextMediaTrackInfo() { Init(); }
    wxRichTextMediaTrackInfo(const wxRichTextMediaTrackInfo& info) { Copy(info); }

    void Init() { m_kind = wxT("subtitles"); m_language = wxT("en"); m_default = false; }

    void operator=(const wxRichTextMediaTrackInfo& info) { Copy(info); }
    void Copy(const wxRichTextMediaTrackInfo& info)
    {
        m_resource = info.m_resource;
        m_kind = info.m_kind;
        m_language = info.m_language;
        m_label = info.m_label;
        m_default = info.m_default;
    }

    wxString    m_resource;
    wxString    m_kind;
    wxString    m_language;
    wxString    m_label;
    bool        m_default;
};

WX_DECLARE_OBJARRAY(wxRichTextMediaTrackInfo, wxRichTextMediaTrackInfoArray);

class wxRichTextMediaTracksInfo
{
public:
    wxRichTextMediaTracksInfo() { Init(); }
    wxRichTextMediaTracksInfo(const wxRichTextMediaTracksInfo& info) { Copy(info); }

    void Init() { }

    void operator=(const wxRichTextMediaTracksInfo& info) { Copy(info); }
    void Copy(const wxRichTextMediaTracksInfo& info)
    {
        m_tracks = info.m_tracks;
    }

    void Clear() { m_tracks.Clear(); }
    size_t GetCount() const { return m_tracks.GetCount(); }

    void FromString(const wxString& str);
    wxString ToString() const;

    wxRichTextMediaTrackInfoArray& GetTracks() { return m_tracks; }
    const wxRichTextMediaTrackInfoArray& GetTracks() const { return m_tracks; }

    wxRichTextMediaTrackInfoArray   m_tracks;
};

#endif
    // _WX_RICHTEXTMEDIAOBJECT_H_
