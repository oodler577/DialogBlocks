/////////////////////////////////////////////////////////////////////////////
// Name:        tipdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     30/08/2007 17:26:47
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/filesys.h"
#include "wx/fs_mem.h"
#include "wx/fs_zip.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/sstream.h"
#include "wx/zipstrm.h"

////@begin includes
////@end includes

#include "uiutils/htmltipdialog.h"
#include "uiutils/uiutils.h"
#include "fileutils/fileutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wxHtmlTipDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxHtmlTipDialog, wxDialog )

/*!
 * wxHtmlTipDialog event table definition
 */

BEGIN_EVENT_TABLE( wxHtmlTipDialog, wxDialog )

////@begin wxHtmlTipDialog event table entries
    EVT_BUTTON( ID_TIPDIALOG_PREVIOUS, wxHtmlTipDialog::OnTipdialogPreviousClick )
    EVT_UPDATE_UI( ID_TIPDIALOG_PREVIOUS, wxHtmlTipDialog::OnTipdialogPreviousUpdate )
    EVT_BUTTON( ID_TIPDIALOG_NEXT, wxHtmlTipDialog::OnTipdialogNextClick )
    EVT_BUTTON( wxID_CANCEL, wxHtmlTipDialog::OnCancelClick )
////@end wxHtmlTipDialog event table entries

END_EVENT_TABLE()

/*!
 * wxHtmlTipDialog constructors
 */

wxHtmlTipDialog::wxHtmlTipDialog()
{
    Init();
}

wxHtmlTipDialog::wxHtmlTipDialog( wxHtmlTipProvider* provider, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(provider, parent, id, caption, pos, size, style);
}

/*!
 * wxHtmlTipDialog creator
 */

bool wxHtmlTipDialog::Create( wxHtmlTipProvider* provider, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    UIUtilities::SetStandardWindowVariant(this);

    m_provider = provider;

    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);

    if (!wxDialog::Create( parent, id, caption, pos, size, style ))
        return false;

    CreateControls();
#if 1
    Layout();
#else
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
#endif
    Centre();

    return true;
}


/*!
 * wxHtmlTipDialog destructor
 */

wxHtmlTipDialog::~wxHtmlTipDialog()
{
////@begin wxHtmlTipDialog destruction
////@end wxHtmlTipDialog destruction
}


/*!
 * Member initialisation
 */

void wxHtmlTipDialog::Init()
{
    m_provider = NULL;
    m_currentTip = -1;
    
////@begin wxHtmlTipDialog member initialisation
    m_showOnStartup = false;
    m_htmlWindow = NULL;
    m_showOnStartupCtrl = NULL;
    m_optionSizer = NULL;
////@end wxHtmlTipDialog member initialisation
}

/*!
 * Control creation for wxHtmlTipDialog
 */

void wxHtmlTipDialog::CreateControls()
{    
////@begin wxHtmlTipDialog content construction
    wxHtmlTipDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_htmlWindow = new wxEnhancedHtmlWindow( itemDialog1, ID_TIPDIALOG_HTMLWINDOW, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(50, 50)), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL|UIUtilities::GetControlBorderStyle() );
    itemBoxSizer3->Add(m_htmlWindow, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_showOnStartupCtrl = new wxCheckBox( itemDialog1, ID_TIPDIALOG_SHOWONSTARTUP, _("&Show on startup"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showOnStartupCtrl->SetValue(false);
    m_showOnStartupCtrl->SetHelpText(_("Click to show this window each time the program starts."));
    if (wxHtmlTipDialog::ShowToolTips())
        m_showOnStartupCtrl->SetToolTip(_("Click to show this window each time the program starts."));
    itemBoxSizer5->Add(m_showOnStartupCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_optionSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(m_optionSizer, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer5->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_TIPDIALOG_PREVIOUS, _("<< &Previous"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Click to show the previous tip."));
    if (wxHtmlTipDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Click to show the previous tip."));
    itemBoxSizer5->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_TIPDIALOG_NEXT, _("&Next >>"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to show the next tip."));
    if (wxHtmlTipDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Click to show the next tip."));
    itemBoxSizer5->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetDefault();
    itemButton11->SetHelpText(_("Close this window."));
    if (wxHtmlTipDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Close this window."));
    itemBoxSizer5->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    // Set validators
    m_showOnStartupCtrl->SetValidator( wxGenericValidator(& m_showOnStartup) );
////@end wxHtmlTipDialog content construction

    // No, we may show a number of tips, so make it a fixed size
#if 0
    wxSize actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());

    // Why necessary?
    actualSize.x += 10;
    actualSize.y += 25;
    
    if (actualSize.y > 500)
        actualSize.y = 500;

    m_htmlWindow->SetSize(actualSize);
    m_htmlWindow->SetBestFittingSize(actualSize);
#endif

    // Add tip options
    if (m_provider->GetCount() > 1)
    {
        size_t i;
        for (i = 0; i < m_provider->GetCount(); i++)
        {
            wxString label = m_provider->GetTipFiles()[i].GetLabel();
            if (!label.IsEmpty())
            {
                wxCheckBox* checkBox = new wxCheckBox(this, wxID_ANY, label);
                m_optionSizer->Add(checkBox, 0, wxALL, HiDPI::Scale(5, this));
                checkBox->SetValidator(wxGenericValidator(& m_provider->GetTipFiles()[i].m_enabled));
            }
        }
    }

    ShowTip();
}

/// Show a random tip
void wxHtmlTipDialog::ShowTip()
{
    if (m_currentTip == -1 || (m_currentTip == (int) (m_tipIds.GetCount()-1)))
    {
        wxString tipId;
        wxString htmlText = m_provider->GetTip(-1, & tipId);
        if (!htmlText.IsEmpty())
        {
            m_htmlWindow->SetPage(htmlText);
            m_tipIds.Add(tipId);
            m_currentTip = m_tipIds.GetCount()-1;
        }
    }
    else if (m_currentTip >= 0 && m_currentTip < (int) (m_tipIds.GetCount()-1))
    {
        m_currentTip ++;
        wxString htmlText = m_provider->GetSpecifiedTip(m_tipIds[m_currentTip]);
        if (!htmlText.IsEmpty())
        {
            m_htmlWindow->SetPage(htmlText);
        }
    }
}

/*!
 * Should we show tooltips?
 */

bool wxHtmlTipDialog::ShowToolTips()
{
    return true;
    //return wxGetApp().GetSettings().m_useToolTips;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxHtmlTipDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxHtmlTipDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxHtmlTipDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxHtmlTipDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxHtmlTipDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxHtmlTipDialog icon retrieval
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wxHtmlTipDialog::OnCancelClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    EndModal(wxID_OK);

}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TIPDIALOG_NEXT
 */

void wxHtmlTipDialog::OnTipdialogNextClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    ShowTip();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TIPDIALOG_PREVIOUS
 */

void wxHtmlTipDialog::OnTipdialogPreviousClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentTip > 0)
    {
        m_currentTip --;
        wxString htmlText = m_provider->GetSpecifiedTip(m_tipIds[m_currentTip]);
        if (!htmlText.IsEmpty())
        {
            m_htmlWindow->SetPage(htmlText);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PREVIOUS_TIP
 */

void wxHtmlTipDialog::OnTipdialogPreviousUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentTip > 0);
}

/*!
 * wxHtmlTipFile
 * Representation of a file from which to extract tips, and properties of the file
 */

IMPLEMENT_CLASS(wxHtmlTipFile, wxObject)

void wxHtmlTipFile::Init()
{
    m_id = 0;
    m_tipCount = 0;
    m_digitCount = 3;
    m_startFromZero = false;
    m_enabled = true;
    m_lastShown = -1;
    m_useIndex = false;
}

void wxHtmlTipFile::Copy(const wxHtmlTipFile& file)
{
    m_filename = file.m_filename;
    m_prefix = file.m_prefix;
    m_id = file.m_id;
    m_tipCount = file.m_tipCount;
    m_digitCount = file.m_digitCount;
    m_startFromZero = file.m_startFromZero;
    m_enabled = file.m_enabled;
    m_lastShown = file.m_lastShown;
    m_cutSectionStart = file.m_cutSectionStart;
    m_cutSectionEnd = file.m_cutSectionEnd;
    m_useIndex = file.m_useIndex;
    m_htmlFiles = file.m_htmlFiles;
    m_excludeFiles = file.m_excludeFiles;
    m_replaceText = file.m_replaceText;
    m_replaceWithText = file.m_replaceWithText;
    m_label = file.m_label;
}

bool wxHtmlTipFile::operator== (const wxHtmlTipFile& file) const
{
    return (
    m_filename == file.m_filename &&
    m_prefix == file.m_prefix &&
    m_id == file.m_id &&
    m_tipCount == file.m_tipCount &&
    m_digitCount == file.m_digitCount &&
    m_startFromZero == file.m_startFromZero &&
    m_enabled == file.m_enabled &&
    m_cutSectionStart == file.m_cutSectionStart &&
    m_cutSectionEnd == file.m_cutSectionEnd &&
    m_useIndex == file.m_useIndex &&
    m_label == file.m_label
        );
}

/// Get the HTML files in the .htb file and set the tip count
bool wxHtmlTipFile::ReadIndex()
{
    m_htmlFiles.Clear();

    wxFFileInputStream inputStr(m_filename);
    if (inputStr.Ok())
    {
        wxZipInputStream zipStr(inputStr);
        
        wxZipEntry* zipEntry = NULL;
        while (true)
        {
            zipEntry = zipStr.GetNextEntry();
            if (!zipEntry)
                break;
            else
            {
                wxString zipFile = zipEntry->GetInternalName();
                wxString ext = FileUtilities::GetExtension(zipFile).Lower();

                if ((ext == wxT("htm") || ext == wxT("html")) &&
                    zipFile != (wxString(wxT("contents.")) + ext) &&
                    zipFile.Find(wxT("TableOfContents")) == wxNOT_FOUND &&
                    zipFile.Lower().Find(wxT("cover")) == wxNOT_FOUND &&
                    GetExcludeFiles().Index(zipFile) == wxNOT_FOUND
                    )
                    m_htmlFiles.Add(zipFile);
            }
        }
        m_tipCount = m_htmlFiles.GetCount();
        m_useIndex = true;
        return true;
    }
    else
        return false;
}

/// Load a page from the zip/htb file
wxString wxHtmlTipFile::LoadPage(const wxString& archive, const wxString& filename)
{
    wxFileSystem fileSystem;

    wxString archiveURL(wxFileSystem::FileNameToURL(archive));

    wxString text;

    wxFSFile* file = fileSystem.OpenFile(archiveURL + wxString(wxT("#zip:")) + filename);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        wxTextInputStream textInputStream(* stream, wxT("\t"), wxConvUTF8);
        while (stream->CanRead())
        {
            wxString line = textInputStream.ReadLine();
            text += line;
            text += wxT("\n");
        }

        delete file;
    }

    return text;
}

/// Cut a section from the page
void wxHtmlTipFile::CutSection(wxString& page, const wxString& startSection, const wxString& endSection)
{
    wxString newPage;

    bool keepLines = true;

    wxStringInputStream stream(page);

    wxTextInputStream textStream(stream, wxT("\t"), wxConvUTF8);
    while (stream.CanRead())
    {
        wxString line = textStream.ReadLine();

        if (line.Find(startSection) != wxNOT_FOUND)
        {
            keepLines = false;
        }
        else if (line.Find(endSection) != wxNOT_FOUND)
        {
            keepLines = true;
        }
        else
        {
            if (keepLines)
            {
                newPage += line;
                newPage += wxT("\n");
            }
        }
    }

    page = newPage;
}

/// Get a random tip
wxString wxHtmlTipFile::GetRandomTip(int* retIdx)
{
    wxString pageText;

    int i;
    // Try it several times in case the tip count was an overestimate
    for (i = 0; i < 10; i++)
    {
        int tipIdx;
        
        int j = 0;
        do
        {                
            tipIdx = rand() % GetTipCount();
            
            if (!GetUseIndex() && !GetStartFromZero())
                tipIdx ++;
            
            j ++;
            
            // Stop infinite recursion if something goes wrong
            if (j > 100)
                break;
        }
        while (tipIdx == GetLastTipIndex());
        
        SetLastTipIndex(tipIdx);

        if (retIdx)
            *retIdx = tipIdx;

        return GetTip(tipIdx);
    }
    return wxEmptyString;
}    

/// Get the specified tip
wxString wxHtmlTipFile::GetTip(int tipIdx)
{
    wxString pageText;

    if (GetUseIndex())
    {
        if (GetTipCount() == 0 || (tipIdx >= GetTipCount()))
            return wxEmptyString;
        
        wxString archive(GetFilename());
        if (!wxFileExists(archive))
            return wxEmptyString;
        pageText = LoadPage(archive, m_htmlFiles[tipIdx]);
    }
    else
    {        
        wxString prefix = GetPrefix();
        wxString fileName = GetFilename();
        
        wxString strDigitCount(wxString::Format(wxT("%d"), GetDigitCount()));
        
        // Format string does padding with zeros, e.g. %04 pads to 4 digits
        wxString formatStr = wxString(wxT("%s%0")) + strDigitCount + wxT("d.htm");
        
        wxString pageName;
        pageName.Printf(formatStr.c_str(), prefix.c_str(), tipIdx);
        
        wxString archive(GetFilename());
        if (!wxFileExists(archive))
            return wxEmptyString;
        
        pageText = LoadPage(archive, pageName);
    }
    
    if (!pageText.IsEmpty())
    {
        // Replace text as instructed
        if (m_replaceText.GetCount() == m_replaceWithText.GetCount())
        {
            size_t i;
            for (i = 0; i < m_replaceText.GetCount(); i++)
            {
                // Don't replace all replacement might contain match text.
                // Could add a flag for this when adding replacement text.
                pageText.Replace(m_replaceText[i], m_replaceWithText[i], false);
            }
        }

        // Make images absolute URLs since we lack the intelligence for loading images
        // that wxHTML Help has
        wxString archiveURL(wxFileSystem::FileNameToURL(GetFilename()));
        pageText.Replace(wxT("<img src=\""), wxT("<img src=\"") + archiveURL + wxString(wxT("#zip:")));
        pageText.Replace(wxT("<img alt=\"\" src=\""), wxT("<img src=\"") + archiveURL + wxString(wxT("#zip:")));
        pageText.Replace(wxT("<IMG SRC=\""), wxT("<IMG SRC=\"") + archiveURL + wxString(wxT("#zip:")));
        
        if (!GetCutSectionStart().IsEmpty() && !GetCutSectionEnd().IsEmpty())
            CutSection(pageText, GetCutSectionStart(), GetCutSectionEnd());
        
        return pageText;
    }

    return wxEmptyString;
}


#include "wx/arrimpl.cpp"
WX_DEFINE_OBJARRAY(wxHtmlTipFileArray);

/*!
 * wxHtmlTipProvider
 * Provider of tips
 */


IMPLEMENT_CLASS(wxHtmlTipProvider, wxObject)

void wxHtmlTipProvider::Init()
{
    srand((unsigned)time(0));
}

void wxHtmlTipProvider::Copy(const wxHtmlTipProvider& tips)
{
    m_tipFiles.Clear();
    size_t i;
    for (i = 0; i < m_tipFiles.GetCount(); i++)
    {
        m_tipFiles[i] = tips.m_tipFiles[i];
    }
}

bool wxHtmlTipProvider::operator ==(const wxHtmlTipProvider& tips) const
{
    if (GetCount() != tips.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_tipFiles.GetCount(); i++)
    {
        if (!(m_tipFiles[i] == tips.m_tipFiles[i]))
            return false;
    }

    return true;
}

void wxHtmlTipProvider::AddTipFile(const wxHtmlTipFile& file)
{
    m_tipFiles.Add(file);
}

wxHtmlTipFile* wxHtmlTipProvider::FindTipFile(int id) const 
{
    size_t i;
    for (i = 0; i < m_tipFiles.GetCount(); i++)
    {
        if (m_tipFiles[i].GetId() == id)
            return & m_tipFiles[i];
    }
    return NULL;
}

/// Gets the number of enabled tip files
int wxHtmlTipProvider::GetEnabledTipFileCount() const
{
    int count = 0;
    size_t i;
    for (i = 0; i < m_tipFiles.GetCount(); i++)
    {
        if (m_tipFiles[i].GetEnabled())
            count ++;
    }
    return count;
}

/// Extracts a random tip from any enabled tip file
wxString wxHtmlTipProvider::GetTip(int tipFileType, wxString* tipId)
{
    int tipFileIdx = 0;
    size_t i;

    wxArrayInt enabledTipFileIndexes;
    if (tipFileType == -1)
    {
        /// So we can choose a random one, first note all those
        // files that are enabled.
        for (i = 0; i < m_tipFiles.GetCount(); i++)
        {
            if (m_tipFiles[i].GetEnabled())
                enabledTipFileIndexes.Add(i);
        }
        
        if (enabledTipFileIndexes.GetCount() == 0)
            return wxEmptyString;
        
        // Find a (random) tip file
        if (enabledTipFileIndexes.GetCount() == 1)
            tipFileIdx = 0;
        else
        {
            tipFileIdx = rand() % enabledTipFileIndexes.GetCount();
        }
    }
    else
    {
        for (i = 0; i < m_tipFiles.GetCount(); i++)
        {
            if (tipFileType == m_tipFiles[i].GetId())
            {
                enabledTipFileIndexes.Add(i);
                tipFileIdx = 0;
                break;
            }
        }
    }
    
    if (enabledTipFileIndexes.GetCount() == 0)
        return wxEmptyString;

    wxASSERT(tipFileIdx >= 0 && tipFileIdx < (int) enabledTipFileIndexes.GetCount());
    if (tipFileIdx >= 0 && tipFileIdx < (int) enabledTipFileIndexes.GetCount())
    {
        wxHtmlTipFile& file = m_tipFiles[enabledTipFileIndexes[tipFileIdx]];

        int tipIdx = 0;
        wxString pageText = file.GetRandomTip(& tipIdx);

        // Return an identifer of the form <tip file idx>:<tip idx> if requested
        if (tipId)
        {
            tipId->Printf(wxT("%d:%d"), (int) enabledTipFileIndexes[tipFileIdx], tipIdx);
        }

        if (!pageText.IsEmpty())
            return pageText;

        wxLogDebug(wxT("Warning: could not find a tip after 10 tries."));
    }

    return wxEmptyString;
}

/// Gets the specified tip, where tipId is <tip file idx>:<tip idx>
wxString wxHtmlTipProvider::GetSpecifiedTip(const wxString& tipId)
{
    int tipFileIdx = wxAtoi(tipId.BeforeFirst(wxT(':')));
    int tipIdx = wxAtoi(tipId.AfterFirst(wxT(':')));

    if (tipFileIdx >= 0 && tipFileIdx < (int) m_tipFiles.GetCount())
    {
        wxHtmlTipFile& file = m_tipFiles[tipFileIdx];

        return file.GetTip(tipIdx);
    }

    return wxEmptyString;
}

