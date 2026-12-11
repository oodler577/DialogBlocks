/////////////////////////////////////////////////////////////////////////////
// Name:        wbXRCExporter.cpp
// Purpose:     Exports XRC from a project.
// Author:      Stefan Csomor
// Modified by:
// Created:     2003-01-13
// RCS-ID:      $Id: wbxrcexporter.cpp,v 1.52 2008/01/11 15:08:32 anthemion Exp $
// Copyright:   (c) Stefan Csomor
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include <wx/file.h>
#include <wx/variant.h>
#include <wx/notebook.h>
#include <wx/xrc/xmlres.h>
#include <wx/xml/xml.h>
#include <wx/tokenzr.h>
#include <wx/fontmap.h>

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmroot.h"
#include "guide/pmimage.h"

#include "dialogblocks.h"

#include "wbdocview.h"
#include "wbxrcexporter.h"
#include "wbproxy.h"
#include "wbproxyapp.h"
#include "wbproxycontrols.h"
#include "wbproxycontrolsadv.h"
#if wbUSE_FRAME_EDITOR
#include "wbproxyframe.h"
#endif
#if wbUSE_TOOLBAR || wbUSE_STATUSBAR
#include "wbproxytoolbar.h"
#endif
#if wbUSE_CUSTOM_CONTROLS
#include "wbcustomcontrol.h"
#endif
#if wbUSE_AUI_SUPPORT
#include "wbproxywindowsaui.h"
#endif
#if wbUSE_AUI_TOOLBAR
#include "wbproxyauitoolbar.h"
#endif
#if wbUSE_IPHONE
#include "iphone_basiccontrols.h"
#include "iphone_containers.h"
#include "iphone_frame.h"
#endif

#include "wbproxybooks.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "wbproxypickers.h"

#include "uiutils/multiplechoicedlg.h"
#include "datautils/datautils.h"
#include "fileutils/fileutils.h"

//-----------------------------------------------------------------------------
//  xml support routines
//-----------------------------------------------------------------------------

// write string to output:
inline static void OutputString(wxOutputStream& stream, const wxString& str,
                                wxMBConv *convMem = NULL, wxMBConv *convFile = NULL)
{
    if (str.IsEmpty()) return;
#if wxUSE_UNICODE
    // The following lines give a pure virtual call error with VC++ 6
    // const wxWX2MBbuf buf(str.mb_str(convFile ? *convFile : wxConvUTF8));
    // stream.Write((const char*)buf, strlen((const char*)buf));

    if (convFile)
    {
        const wxWX2MBbuf buf(str.mb_str(*convFile));
        stream.Write((const char*)buf, strlen((const char*)buf));
    }
    else
    {
        const wxWX2MBbuf buf(str.mb_str(wxConvUTF8));
        stream.Write((const char*)buf, strlen((const char*)buf));
    }
#else
    if ( convFile == NULL )
        stream.Write(str.mb_str(), str.Len());
    else
    {
        // Convert from the in-memory encoding to wide character representation,
        // then from wide-character to the file encoding.
        wxString str2(str.wc_str(*convMem), *convFile);
        stream.Write(str2.mb_str(), str2.Len());
    }
#endif
}

// Not used
#if 0

// Same as above, but create entities first.
// Translates '<' to "&lt;", '>' to "&gt;" and '&' to "&amp;"
static void OutputStringEnt(wxOutputStream& stream, const wxString& str,
                            wxMBConv *convMem = NULL, wxMBConv *convFile = NULL)
{
    wxString buf;
    size_t i, last, len;
    wxChar c;
    
    len = str.Len();
    last = 0;
    for (i = 0; i < len; i++)
    {
        c = str.GetChar(i);
        if (c == wxT('<') || c == wxT('>') ||
            (c == wxT('&') && str.Mid(i+1, 4) != wxT("amp;")))
        {
            OutputString(stream, str.Mid(last, i - last), convMem, convFile);
            switch (c)
            {
            case wxT('<'):
                OutputString(stream, wxT("&lt;"), NULL, NULL);
                break;
            case wxT('>'):
                OutputString(stream, wxT("&gt;"), NULL, NULL);
                break;
            case wxT('&'):
                OutputString(stream, wxT("&amp;"), NULL, NULL);
                break;
            default: break;
            }
            last = i + 1;
        }
    }
    OutputString(stream, str.Mid(last, i - last), convMem, convFile);
}
#endif

inline static void OutputIndentation(wxOutputStream& stream, int indent)
{
    wxString str = wxT("\n");
    for (int i = 0; i < indent; i++)
        str << wxT(' ') << wxT(' ');
    OutputString(stream, str, NULL, NULL);
}

static wxString wbPlatformToXRC(const wxString& platform)
{
    wxString xrcPlatform;

    if (!platform.IsEmpty() && platform != wxT("<Any platform>"))
    {
        wxArrayString platformList;

        wxStringTokenizer strTok(platform, wxT("|,&"));
        while (strTok.HasMoreTokens())
        {
            wxString token = strTok.GetNextToken();
            bool ok = true;

            // Convert to XRC form
            if (token == wxT("__UNIX__") || token == wxT("__WXGTK__") || token == wxT("__WXGTK20__"))
                token = wxT("unix");
            else if (token == wxT("__WXMSW__") || token == wxT("__WINDOWS__"))
                token = wxT("win");
            else if (token == wxT("__WXMAC__") || token == wxT("__WXCOCOA__") || token == wxT("__WXMAC_CARBON__") || token == wxT("__WXMAC_CLASSIC__"))
                token = wxT("mac");
            // Now we'll just emit an unrecognised platform verbatim.
/*
            else
                ok = false;
*/
            if (ok)
            {
                if (platformList.Index(token) == wxNOT_FOUND)
                {
                    platformList.Add(token);
                    if (!xrcPlatform.IsEmpty())
                        xrcPlatform << wxT("|");
                    xrcPlatform << token ;
                }
            }
        }
    }
    return xrcPlatform;
}

//-----------------------------------------------------------------------------
//  wbXRCExporter
//-----------------------------------------------------------------------------


IMPLEMENT_CLASS(wbXRCExporter, wxObject)

wbXRCExporter::wbXRCExporter(bool isPreview, bool doConversion, bool exportAllResources)
{
    m_isPreview = isPreview;
    m_doConversion = doConversion;
    m_exportAllResources = exportAllResources;
}

wbXRCExporter::~wbXRCExporter()
{
}

void wbXRCExporter::ExportNode( pmDocument* document , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) 
{
    int needsClosingTag = 0;
    wbDialogControlDocument* dlgControlDocument = wxDynamicCast( document , wbDialogControlDocument ) ;
    if ( dlgControlDocument )
    {
        needsClosingTag = ExportDialogControlNode( dlgControlDocument , out , indent , memconv , fileconv );
    }
    else
    {
        wbDialogDocument* dlgDocument = wxDynamicCast( document , wbDialogDocument ) ;
        if( dlgDocument  && (!dlgDocument->GetProxy() || !dlgDocument->GetProxy()->IsKindOf(CLASSINFO(wbAppProxy))))
        {
            needsClosingTag = ExportDialogNode( dlgDocument , out , indent , memconv , fileconv );
        }
        else
        {
            if (m_exportAllResources)
            {
                pmImageNoteDocument* imageDocument = wxDynamicCast( document, pmImageNoteDocument);
                if (imageDocument)
                {
                    wxString imageFilename = imageDocument->GetFilename();
                    if (!imageFilename.IsEmpty())
                    {
                        wxString className;
                        wxString ext = AnthemionFileUtilities::GetExtension(imageFilename).Lower();
                        if (ext == wxT("ico"))
                            className = wxT("wxIcon");
                        else
                            className = wxT("wxBitmap");

                        wxString name = wxFileNameFromPath(imageFilename);

                        OutputIndentation(out, indent) ;
                        OutputString(out, wxString::Format(wxT("<object class=\"%s\" name=\"%s\">%s</object>"), className.c_str(), name.c_str(), imageFilename.c_str()), NULL, NULL);
                    }
                }
            }
        }
    }
    
    {
        wxObjectList::compatibility_iterator node = document->GetChildren().GetFirst();
        while (node)
        {
            pmDocument* childDoc = (pmDocument*) node->GetData();

            ExportNode( childDoc , out , indent , memconv , fileconv ) ;
            
            node = node->GetNext();
        }
    }

    int i;
    for (i = 0; i < needsClosingTag; i++)
    {
        indent-- ;
        indent-- ;
        
        OutputIndentation(out , indent) ;
        OutputString(out, wxT("</object>"), NULL, NULL);
    }    
}

int wbXRCExporter::ExportDialogNode( wbDialogDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) 
{
    wbDialogModuleClientData* clientData = node->GetProxy()->GetClientData();

    int needsClosingTag = 1;
    
    // wxString className = node->GetProxy()->GetPropertyString(wxT("Class"));
    // wxString baseClassName = node->GetProxy()->GetCPPBaseClassName();
    wxString baseClassName = node->GetProxy()->GetWindowKind();
    wxString idName = node->GetProxy()->GetPropertyString(wxT("Id name"));
    wxString subclassName = node->GetProxy()->GetPropertyString(wxT("Class"));
    wxString name = node->GetProxy()->GetPropertyString(wxT("Name"));
    wxString memberVariableName = node->GetProxy()->GetPropertyString(wxT("Member variable name"));

    if (clientData->m_xrcUseNameProperty)
    {
        if (!memberVariableName.IsEmpty())
            idName = memberVariableName;
        else if (!name.IsEmpty())
            idName = name;
    }

    if (!m_isPreview && !subclassName.IsEmpty() && subclassName != baseClassName &&
        subclassName != wxT("ImportedDialog") &&
        subclassName != wxT("ImportedWizard") &&
        subclassName != wxT("ImportedFrame") &&
        subclassName != wxT("ImportedToolBar") &&
        subclassName != wxT("ImportedMenu") &&
        subclassName != wxT("ImportedMenuBar")
        )

        subclassName = wxT(" subclass=\"") + subclassName + wxT("\"");
    else
        subclassName = wxEmptyString;

    // Don't use real identifiers because they can control
    // DialogBlocks accidentally!
    if (m_isPreview && !idName.IsEmpty() && node->IsKindOf(CLASSINFO(wbDialogControlDocument)))
        idName += wxT("DUMMY");

    wxString title = node->GetProxy()->GetPropertyString(wxT("Title"));
    wbConvertTextToHTML(title);
    wxString styleList = node->GetProxy()->GetProperties().CombineStylesString(wxT("window-style"), node->GetProxy()->GetTargetVersion());
    if (m_isPreview)
    {
        if (styleList.Find(wxT("wxCLOSE_BOX")) == wxNOT_FOUND)
            styleList << wxT("|wxCLOSE_BOX");
        if (styleList.Find(wxT("wxCAPTION")) == wxNOT_FOUND)
            styleList << wxT("|wxCAPTION");
        if (styleList.Find(wxT("wxSYSTEM_MENU")) == wxNOT_FOUND)
            styleList << wxT("|wxSYSTEM_MENU");
    }
    wxString exStyleList = node->GetProxy()->GetProperties().CombineStylesString(wxT("window-style-ex"), node->GetProxy()->GetTargetVersion());
    long width = node->GetProxy()->GetPropertyLong(wxT("Width"));
    long height = node->GetProxy()->GetPropertyLong(wxT("Height"));
    bool centred = FALSE;
    if (node->GetProxy()->GetClassInfo() == CLASSINFO(wbDialogProxy) || node->GetProxy()->GetClassInfo() == CLASSINFO(wbPropertySheetDialogProxy) ||
        node->GetProxy()->GetClassInfo() == CLASSINFO(wbFrameProxy))
        centred = node->GetProxy()->GetPropertyBool(wxT("Centre"));
    
    wxString platform = node->GetProxy()->GetPropertyString(wxT("Platform"));
    wxString xrcPlatform = wbPlatformToXRC(platform);
    if (!xrcPlatform.IsEmpty())
        xrcPlatform = wxT(" platform=\"") + xrcPlatform + wxT("\"");

    OutputIndentation(out , indent) ;
    OutputString(out,
        wxString::Format(wxT("<object class=\"%s\" name=\"%s\"%s%s>"),
        (const wxChar*) baseClassName, (const wxChar*) idName, (const wxChar*) subclassName, (const wxChar*) xrcPlatform));
    indent ++;
    indent ++;
    
    wxString s;
    if (!styleList.IsEmpty())
    {
        s.Printf(wxT("<style>%s</style>"),(const wxChar*) styleList) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s);
    }
    
    if (!exStyleList.IsEmpty())
    {
        s.Printf(wxT("<exstyle>%s</exstyle>"),(const wxChar*) exStyleList) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s);
    }

    if (clientData->m_xrcGenerateIdTags && node->GetProxy()->HasProperty(wxT("Id value")))
    {
        s.Printf(wxT("<id>%d</id>"), (int) node->GetProxy()->GetPropertyLong(wxT("Id value")));
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv);                
    }    

#if 0
    // No - the name is an attribute value, and in DB it's the Id name.
    // It then gets used as the window name by XRC, so it's a slight
    // anomaly. Maybe if Name is not empty, it can get used as the name instead.
    wxString windowName = node->GetProxy()->GetPropertyString(wxT("Name"));
    if (!windowName.IsEmpty())
    {
        s.Printf(wxT("<name>%s</name>"), windowName.c_str() ) ;
        OutputIndentation( out , indent ) ;
        OutputString( out , s ) ;
    }
#endif
    
    if ( node->GetProxy()->GetProperties().FindProperty( wxT("Foreground colour") ) )
    {
        wxString color = node->GetProxy()->GetPropertyString( wxT("Foreground colour") ) ;
        if ( color.Length() > 0 )
        {
            wxString strHash;
            if (color.Left(2) != wxT("wx"))
                strHash = wxT("#");
            s.Printf(wxT("<fg>%s%s</fg>"), strHash.c_str(), color.c_str() ) ;
            OutputIndentation( out , indent ) ;
            OutputString( out , s ) ;
        }
    }
    
    if ( node->GetProxy()->GetProperties().FindProperty( wxT("Background colour") ) )
    {
        wxString color = node->GetProxy()->GetPropertyString( wxT("Background colour") ) ;
        if ( color.Length() > 0 )
        {
            wxString strHash;
            if (color.Left(2) != wxT("wx"))
                strHash = wxT("#");
            s.Printf(wxT("<bg>%s%s</bg>"), strHash.c_str(), color.c_str() ) ;
            OutputIndentation( out , indent ) ;
            OutputString( out , s ) ;
        }
    }

    if (node->GetProxy()->IsKindOf(CLASSINFO(wbWindowProxy)) &&
        !node->GetProxy()->IsKindOf(CLASSINFO(wbMenuBarProxy)) &&
        !node->GetProxy()->IsKindOf(CLASSINFO(wbMenuProxy)))
    {
        if (width > 0 || height > 0)
        {
            // User complains that initial size not being specified means it starts at a visible 10,10. So try
            // always giving the size.
#if 0
            if (node->GetProxy()->HasTopLevelSizer() && node->GetProxy()->GetPropertyBool(wxT("Fit to content")))
            {
                // No size if we're fit-to-content
            }
            else
#endif
            {
                if (node->GetDialogUnits())
                    s.Printf(wxT("<size>%ld,%ldd</size>"),width,height) ;
                else
                    s.Printf(wxT("<size>%ld,%ld</size>"),width,height) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s);
            }
        }


        if (node->GetProxy()->IsKindOf(CLASSINFO(wbDialogProxy)) || node->GetProxy()->IsKindOf(CLASSINFO(wbFrameProxy)))
        {
            long x = node->GetProxy()->GetPropertyLong(wxT("X"));
            long y = node->GetProxy()->GetPropertyLong(wxT("Y"));
            if (x != -1 || y != -1)
            {
                OutputIndentation(out , indent) ;
                OutputString(out, wxString::Format(wxT("<pos>%ld,%ld</pos>"), x, y));
            }

            if (!title.IsEmpty())
            {
                OutputIndentation(out , indent) ;
                OutputString(out, wxString::Format(wxT("<title>%s</title>"), (const wxChar*) title));
                if (centred)
                {
                    OutputIndentation(out , indent) ;
                    OutputString(out, wxString::Format(wxT("<centered>%d</centered>"), centred ? 1 : 0));
                }
            }
        }
    }
    
    WriteFont(node, out, indent, memconv, fileconv);

    wxString toolTip = node->GetProxy()->GetPropertyString(wxT("Tooltip text"));
    if (!toolTip.IsEmpty())
    {
        wbConvertTextToHTML(toolTip);
        s.Printf(wxT("<tooltip>%s</tooltip>"),(const wxChar*) toolTip) ;
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    
    wxString helpText = node->GetProxy()->GetPropertyString(wxT("Help text"));
    if (!helpText.IsEmpty())
    {
        wbConvertTextToHTML(helpText);
        s.Printf(wxT("<help>%s</help>"),(const wxChar*) helpText) ;
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    
    if (node->GetProxy()->GetClassInfo() == CLASSINFO(wbWizardProxy))
    {
        wbWizardProxy* proxy = (wbWizardProxy*) node->GetProxy();

        wxString bitmapFilename = proxy->GetPropertyString(wxT("Bitmap"));

        ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
    }
    if (node->GetProxy()->GetClassInfo() == CLASSINFO(wbPropertySheetDialogProxy))
    {
        wxArrayString buttons;
        buttons.Add(wxT("wxOK"));
        buttons.Add(wxT("wxCANCEL"));
        buttons.Add(wxT("wxHELP"));

        wxString str;
        size_t i;
        for (i = 0; i < buttons.GetCount(); i++)
        {
            if (node->GetProxy()->GetPropertyBool(buttons[i]))
            {
                if (!str.IsEmpty())
                    str += wxT("|");
                str += buttons[i];
            }
        }
        if (!str.IsEmpty())
        {
            s.Printf(wxT("<buttons>%s</buttons>"), str.c_str()) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
    if (!node->GetProxy()->GetPropertyString(wxT("Icon")).IsEmpty())
    {
        wxString bitmapFilename = node->GetProxy()->GetPropertyString(wxT("Icon"));
        
        ExportBitmap(bitmapFilename, wxT("icon"), clientData, out, indent, memconv, fileconv);
    }

    if (clientData->m_generateForXRCEd)
    {
        wbWindowProxy* windowProxy = wxDynamicCast(node->GetProxy(), wbWindowProxy);
        if (windowProxy)
        {
            WriteXRCEdEvents(windowProxy, out, indent, memconv, fileconv);
        }
    }
    
    return needsClosingTag;
}

int wbXRCExporter::ExportDialogControlNode( wbDialogControlDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) 
{
    int needsClosingTag = 0;
    wbProxy *proxy = node->GetProxy() ;
    wxASSERT( proxy != 0 );
    if (!proxy)
        return FALSE;
    
    wbSizerProxy *sizerproxy = wxDynamicCast( proxy , wbSizerProxy ) ;
    wbWindowProxy *windowproxy = wxDynamicCast( proxy , wbWindowProxy ) ;
    wbDialogModuleClientData* clientData = proxy->GetClientData();

    wxString targetVersion = clientData->GetTargetVersion();

#if wbUSE_FRAME_EDITOR
    wbMenuProxy *menuproxy = wxDynamicCast( proxy , wbMenuProxy ) ;
    wbMenuBarProxy *menubarproxy = wxDynamicCast( proxy , wbMenuBarProxy ) ;
    wbMenuItemProxy *menuitemproxy = wxDynamicCast( proxy , wbMenuItemProxy ) ;
#endif
    
    wxString str;
    wbSizerProxy* sizerParentProxy = wxDynamicCast(proxy->GetParent(), wbSizerProxy);
    wbBookCtrlProxy* notebookParentProxy = wxDynamicCast(proxy->GetParent(), wbBookCtrlProxy);
    wbPropertySheetDialogProxy* propertySheetParentProxy = wxDynamicCast(proxy->GetParent(), wbPropertySheetDialogProxy);
    wbProxy* topLevelProxy = proxy->FindTopLevelProxy();
    bool hasSizerParent = (sizerParentProxy != NULL);
    bool isSpacer = false;

    wxString platform = proxy->GetPropertyString(wxT("Platform"));
    wxString xrcPlatform = wbPlatformToXRC(platform);
    if (!xrcPlatform.IsEmpty())
        xrcPlatform = wxT(" platform=\"") + xrcPlatform + wxT("\"");

    if ( windowproxy && (windowproxy->GetClassInfo() == CLASSINFO(wbSpacerProxy)))
    {
        isSpacer = true;
    }
    
    if (sizerParentProxy)
    {
        needsClosingTag ++;
        
        int option = proxy->GetSizerOption();
        wxString flag = proxy->GetSizerStyleString();
        int border = proxy->GetSizerBorder();
        
        OutputIndentation(out , indent) ;
        if (isSpacer)
            OutputString(out, wxT("<object") + xrcPlatform + wxT(" class=\"spacer\">"), NULL, NULL);
        else if (sizerParentProxy->IsKindOf(CLASSINFO(wbStdDialogButtonSizerProxy)))
            OutputString(out, wxT("<object") + xrcPlatform + wxT(" class=\"button\">"), NULL, NULL);
        else
            OutputString(out, wxT("<object") + xrcPlatform + wxT(" class=\"sizeritem\">"), NULL, NULL);
        indent++ ;
        indent++ ;
        OutputIndentation(out , indent) ;
        OutputString(out, wxString::Format(wxT("<flag>%s</flag>"),(const wxChar*) flag), NULL, NULL);
        OutputIndentation(out , indent) ;
        OutputString(out, wxString::Format(wxT("<border>%d</border>"),border), NULL, NULL);
        if ( option > 0 )
        {
            OutputIndentation(out , indent) ;
            OutputString(out, wxString::Format(wxT("<option>%d</option>"),option), NULL, NULL);
        }

#if wbUSE_GRID_BAG_SIZER
        wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(sizerParentProxy, wbGridBagSizerProxy);
        if (gridBagSizerParentProxy)
        {
            if (proxy->HasProperty(wxT("Grid x")))
            {
                long cellX = proxy->GetPropertyLong(wxT("Grid x"));
                long cellY = proxy->GetPropertyLong(wxT("Grid y"));
                OutputIndentation(out , indent) ;
                OutputString(out, wxString::Format(wxT("<cellpos>%d,%d</cellpos>"), (int) cellY, (int) cellX), NULL, NULL);
            }
            if (proxy->HasProperty(wxT("Span x")))
            {
                long spanX = proxy->GetPropertyLong(wxT("Span x"));
                long spanY = proxy->GetPropertyLong(wxT("Span y"));
                OutputIndentation(out , indent) ;
                OutputString(out, wxString::Format(wxT("<cellspan>%d,%d</cellspan>"), (int) spanY, (int) spanX), NULL, NULL);
            }
        }
#endif
    }
    
    if (notebookParentProxy)
    {
        wxString notebookPageName(wxT("notebookpage"));
        wbListbookProxy* listbookProxy = wxDynamicCast(proxy->GetParent(), wbListbookProxy);
        wbChoicebookProxy* choicebookProxy = wxDynamicCast(proxy->GetParent(), wbChoicebookProxy);
#if wbUSE_TREEBOOK
        wbTreebookProxy* treebookProxy = wxDynamicCast(proxy->GetParent(), wbTreebookProxy);
#endif
#if wbUSE_TOOLBOOK
        wbToolbookProxy* toolbookProxy = wxDynamicCast(proxy->GetParent(), wbToolbookProxy);
#endif
        wbCustomBookProxy* customBookProxy = wxDynamicCast(proxy->GetParent(), wbCustomBookProxy);

        if (customBookProxy && customBookProxy->GetDefinition() && !customBookProxy->GetDefinition()->m_bookPageClassName.IsEmpty())
            notebookPageName = customBookProxy->GetDefinition()->m_bookPageClassName;
        else if (listbookProxy)
            notebookPageName = wxT("listbookpage");
		else if (choicebookProxy)
            notebookPageName = wxT("choicebookpage");
#if wbUSE_TREEBOOK
		else if (treebookProxy)
            notebookPageName = wxT("treebookpage");
#endif
#if wbUSE_TOOLBOOK
		else if (toolbookProxy)
            notebookPageName = wxT("toolbookpage");
#endif

        needsClosingTag ++;
        
        wxString tabLabel = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Tab label")));
        wbConvertTextToHTML(tabLabel);
        
        OutputIndentation(out , indent) ;
        OutputString(out, wxT("<object") + xrcPlatform + wxT(" class=\"") + notebookPageName + wxT("\">"), NULL, NULL);
        
        indent++ ;
        indent++ ;
        OutputIndentation(out , indent) ;
        OutputString(out, wxString::Format(wxT("<label>%s</label>"),(const wxChar*) tabLabel), NULL, NULL);

        wxString bitmapFilename = proxy->GetPropertyString(wxT("Tab icon"));
        if (!bitmapFilename.IsEmpty())
        {
            ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
        }

        if (treebookProxy)
        {
            OutputIndentation(out, indent) ;
            OutputString(out, wxString::Format(wxT("<depth>%d</depth>"), proxy->GetPropertyLong(wxT("Tab level"))), NULL, NULL);
        }
    }

    if (propertySheetParentProxy)
    {
        wxString notebookPageName = wxT("propertysheetpage");
        needsClosingTag ++;
        
        wxString tabLabel = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Tab label")));
        wbConvertTextToHTML(tabLabel);
        
        OutputIndentation(out , indent) ;
        OutputString(out, wxT("<object") + xrcPlatform + wxT(" class=\"") + notebookPageName + wxT("\">"), NULL, NULL);
        
        indent++ ;
        indent++ ;
        OutputIndentation(out , indent) ;
        OutputString(out, wxString::Format(wxT("<label>%s</label>"),(const wxChar*) tabLabel), NULL, NULL);

        wxString bitmapFilename = proxy->GetPropertyString(wxT("Tab icon"));
        if (!bitmapFilename.IsEmpty())
        {
            ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
        }
    }
    
    if ( windowproxy && !menuproxy )
    {
        wxString styleList = proxy->GetWindowStylesString(node->GetProxy()->GetTargetVersion(), wxT("window-style"));
        wxString exStyleList = proxy->GetWindowStylesString(node->GetProxy()->GetTargetVersion(), wxT("window-style-ex"));
        wxString customStyles = node->GetProxy()->GetPropertyString(wxT("Custom styles"));
#if 0
        if (!customStyles.IsEmpty())
        {
            if (!styleList.IsEmpty())
                styleList += wxT("|");
            styleList += customStyles;
        }
#endif
        long width = proxy->GetPropertyLong(wxT("Width"));
        long height = proxy->GetPropertyLong(wxT("Height"));
        long x = proxy->GetPropertyLong(wxT("X"));
        long y = proxy->GetPropertyLong(wxT("Y"));
        
        wxString idName = proxy->GetPropertyString(wxT("Id name"));
        wxString name = proxy->GetPropertyString(wxT("Name"));
        wxString memberVariableName = proxy->GetPropertyString(wxT("Member variable name"));
        
        if (clientData->m_xrcUseNameProperty)
        {
            if (!memberVariableName.IsEmpty())
                idName = memberVariableName;
            else if (!name.IsEmpty())
                idName = name;
        }
        
        // subclassName may be different from the base class
        wxString subclassName = proxy->GetPropertyString(wxT("Class"));
        // wxString baseClassName = proxy->GetCPPBaseClassName();
        wxString baseClassName = proxy->GetWindowKind();
        wxString s;
        
        bool isUnknown = FALSE;
        
        // Special case: context help button not recognised by
        // XRC.
        if (proxy->GetClassInfo() == CLASSINFO(wbContextHelpButtonProxy))
            baseClassName = wxT("wxBitmapButton");
        else if (proxy->GetClassInfo() == CLASSINFO(wbForeignCtrlProxy)
            // before a rudimentary wxGrid XRC handler was added to wxWidgets, wxGrid was in the same boat as other
            // 'foreign' controls and therefore the wxGrid class would not be recognised by wxXRC
            || (proxy->GetClassInfo() == CLASSINFO(wbGridProxy) && targetVersion != wxT("<Any>") && !wbVersionGe(targetVersion, wxT("2.7.0")))
            || proxy->GetClassInfo() == CLASSINFO(wbSashWindowProxy)
            || proxy->GetClassInfo() == CLASSINFO(wbSashLayoutWindowProxy)
            )
        {
            baseClassName = wxT("unknown");
            if (subclassName != wxT("wxWindow"))
                baseClassName = subclassName;
            isUnknown = TRUE;
        }
        else if (proxy->GetClassInfo() == CLASSINFO(wbWizardPageProxy))
        {
            if (m_isPreview)
                baseClassName = wxT("wxWizardPageSimple");
        }
        else if (proxy->GetClassInfo() == CLASSINFO(wbCustomCtrlProxy))
        {
            /* The user can have the option of code like this:
            <object class="wxListBox" name="ID_MYLISTBOX" subclass="MyListBox">
            </object>

            (Generate class from base class)

            or like this:
             <object class="MyListBox" name="ID_MYCTRL">
             </object> 

            */
            wbCustomCtrlProxy* p = wxDynamicCast(proxy, wbCustomCtrlProxy);
            if (p->GetDefinition() && !p->GetDefinition()->m_useBaseClassInXRC)
                baseClassName = proxy->GetCustomizedCPPBaseClassName();
        }

        if (!isSpacer)
        {
            // In XRC, wxCheckListBox is actually called wxCheckList.
            // Or used to be, anyway
            wxString xrcClassName = baseClassName;
            if (xrcClassName == wxT("wxCheckListBox"))
            {
#if !wxCHECK_VERSION(2,5,0)
                if (m_isPreview)
                    xrcClassName = wxT("wxCheckList");
                else
#endif
                {
                    wxString targetVersion = clientData->GetTargetVersion();

                    // We're not previewing, and we're not targetting 2.5 or above
                    if (targetVersion != wxT("<Any>") && !wbVersionGe(targetVersion, wxT("2.5.0")))
                        xrcClassName = wxT("wxCheckList");
                }
            }
            else if (xrcClassName == wxT("wxDirCtrl"))
                xrcClassName = wxT("wxGenericDirCtrl");
            
            if ( idName.Length() == 0 )
            {
                if (!m_isPreview && !subclassName.IsEmpty() && subclassName != baseClassName && xrcClassName != wxT("unknown"))
                    s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\" subclass=\"%s\">"),(const wxChar*) xrcClassName, (const wxChar*) subclassName) ;
                else
                    s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\">"),(const wxChar*) xrcClassName) ;
            }
            else
            {
                if (!m_isPreview && !subclassName.IsEmpty() && subclassName != baseClassName && xrcClassName != wxT("unknown"))
                    s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\" name=\"%s\" subclass=\"%s\">"),(const wxChar*) xrcClassName, (const wxChar*) idName, (const wxChar*) subclassName) ;
                else
                    s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\" name=\"%s\">"),(const wxChar*) xrcClassName, (const wxChar*) idName) ;
            }

            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
            indent += 2 ;
            
            needsClosingTag ++;

            if (clientData->m_xrcGenerateIdTags && proxy->HasProperty(wxT("Id value")))
            {
                s.Printf(wxT("<id>%d</id>"), (int) proxy->GetPropertyLong(wxT("Id value")));
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv);                
            }
            
        }
        
        if ((width > 0 || height > 0) && !menubarproxy && !menuproxy)
        {
#if 0
            if (proxy->HasTopLevelSizer() && proxy->GetPropertyBool(wxT("Fit to content")))
            {
                // No size if we're fit-to-content
            }
            else
#endif
            {
                if (topLevelProxy->GetDocument()->GetDialogUnits())
                    s.Printf(wxT("<size>%ld,%ldd</size>"),width,height) ;
                else
                    s.Printf(wxT("<size>%ld,%ld</size>"),width,height) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv);
            }
        }
        
        if (proxy->GetProperties().FindProperty(wxT("X")) && (x != -1 || y != -1))
        {
            if (topLevelProxy->GetDocument()->GetDialogUnits())
                s.Printf(wxT("<pos>%ld,%ldd</pos>"),x,y) ;
            else
                s.Printf(wxT("<pos>%ld,%ld</pos>"),x,y) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        wxString toolTip = proxy->GetPropertyString(wxT("Tooltip text"));
        if (!toolTip.IsEmpty())
        {
            wbConvertTextToHTML(toolTip);
            s.Printf(wxT("<tooltip>%s</tooltip>"),(const wxChar*) toolTip) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }

        // Context sensitive help not implemented for windows
        // in XRC, yet
#if 1
        wxString helpText = proxy->GetPropertyString(wxT("Help text"));
        if (!helpText.IsEmpty())
        {
            wbConvertTextToHTML(helpText);
            s.Printf(wxT("<help>%s</help>"),(const wxChar*) helpText) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
#endif

        WriteFont(node, out, indent, memconv, fileconv);

        if (!isSpacer)
        {
            if (!menubarproxy && !menuproxy && !styleList.IsEmpty())
            {
                s.Printf(wxT("<style>%s</style>"),(const wxChar*) styleList) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv);
            }
            if (!menubarproxy && !menuproxy && !exStyleList.IsEmpty())
            {
                s.Printf(wxT("<exstyle>%s</exstyle>"),(const wxChar*) exStyleList) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s);
            }
            
            if( proxy->GetPropertyBool( wxT("Hidden" ) ) == true )
            {
                OutputIndentation( out , indent ) ;
                OutputString( out , wxT("<hidden>1</hidden>") ) ;
            }
            if( proxy->HasProperty(wxT("Enabled")) && !proxy->GetPropertyBool( wxT("Enabled" ) ))
            {
                OutputIndentation( out , indent ) ;
                OutputString( out , wxT("<enabled>0</enabled>") ) ;
            }
            if ( proxy->GetProperties().FindProperty( wxT("Foreground colour") ) )
            {
                wxString color = proxy->GetPropertyString( wxT("Foreground colour") ) ;
                if ( color.Length() > 0 )
                {
                    wxString strHash;
                    if (color.Left(2) != wxT("wx"))
                        strHash = wxT("#");
                    s.Printf(wxT("<fg>%s%s</fg>"), strHash.c_str(), color.c_str() ) ;
                    OutputIndentation( out , indent ) ;
                    OutputString( out , s ) ;
                }
            }
            
            if ( proxy->GetProperties().FindProperty( wxT("Background colour") ) )
            {
                wxString color = proxy->GetPropertyString( wxT("Background colour") ) ;
                if ( color.Length() > 0 )
                {
                    wxString strHash;
                    if (color.Left(2) != wxT("wx"))
                        strHash = wxT("#");
                    s.Printf(wxT("<bg>%s%s</bg>"), strHash.c_str(), color.c_str() ) ;
                    OutputIndentation( out , indent ) ;
                    OutputString( out , s ) ;
                }
            }
            if (!isSpacer && !isUnknown)
                needsClosingTag += ExportDialogControlNodeSpecifics(node , NULL, out , indent , memconv , fileconv );
        }
        
    }
    if ( sizerproxy )
    {
        wxString idName = proxy->GetPropertyString(wxT("Id name"));
        if (idName.IsEmpty())
        {
            if (proxy->IsKindOf(CLASSINFO(wbStaticBoxSizerProxy)))
                idName = proxy->GetPropertyString(wxT("Sizer member variable name"));
            else
                idName = proxy->GetPropertyString(wxT("Member variable name"));
        }
        wxString s ;
        wxString baseClassName = proxy->GetCPPBaseClassName();
        if ( idName.Length() == 0 )
            s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\">"),(const wxChar*) baseClassName) ;
        else
            s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\" name=\"%s\">"),(const wxChar*) baseClassName, (const wxChar*) idName) ;
        
        needsClosingTag ++;
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        indent ++;
        indent ++;
        
        ExportDialogSizerNodeSpecifics(node , out , indent , memconv , fileconv );
    }

#if wbUSE_FRAME_EDITOR
    if ( menuproxy )
    {
        wxString idName = proxy->GetPropertyString(wxT("Id name"));
        wxString s ;
        wxString baseClassName = proxy->GetCPPBaseClassName();
        if ( idName.Length() == 0 )
            s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\">"),(const wxChar*) baseClassName) ;
        else
            s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\" name=\"%s\">"),(const wxChar*) baseClassName, (const wxChar*) idName) ;
        
        needsClosingTag ++;
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        indent ++;
        indent ++;
        
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));

        wbConvertTextToHTML(label);
        s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        wxString helpText = proxy->GetPropertyString(wxT("Help text"));
        if (!helpText.IsEmpty())
        {
            OutputIndentation(out , indent) ;
            OutputString(out, helpText, memconv, fileconv) ;
        }
        if (proxy->HasProperty(wxT("Enabled")) && !proxy->GetPropertyBool(wxT("Enabled")))
        {
            OutputIndentation(out , indent) ;
            OutputString(out, wxT("<enabled>0</enabled>"), memconv, fileconv) ;
        }

        // TODO: "break"
    }

    if ( menuitemproxy )
    {
        wxString idName = proxy->GetPropertyString(wxT("Id name"));

        // Don't use real identifiers because they can control
        // DialogBlocks accidentally!
        if (m_isPreview && !idName.IsEmpty())
            idName += wxT("DUMMY");

        wxString s ;
        wxString baseClassName = proxy->GetCPPBaseClassName();
        if ( idName.Length() == 0 )
            s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\">"),(const wxChar*) baseClassName) ;
        else
            s.Printf(wxT("<object") + xrcPlatform + wxT(" class=\"%s\" name=\"%s\">"),(const wxChar*) baseClassName, (const wxChar*) idName) ;
        
        needsClosingTag ++;
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        indent ++;
        indent ++;
        
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        if (!label.IsEmpty())
        {
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        wxString kind = proxy->GetPropertyString(wxT("Kind"));
        if (kind == wxT("Check"))
        {
            s.Printf(wxT("<checkable>1</checkable>"));
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        else if (kind == wxT("Radio"))
        {
            s.Printf(wxT("<radio>1</radio>"));
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }

        if (kind == wxT("Check") || kind == wxT("Radio"))
        {
            if (proxy->GetPropertyBool(wxT("Checked")))
            {
                s.Printf(wxT("<checked>1</checked>"));
                
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv) ;
            }
        }

        wxString helpText = proxy->GetPropertyString(wxT("Help text"));
        if (!helpText.IsEmpty())
        {
            wbConvertTextToHTML(helpText);
            s.Printf(wxT("<help>%s</help>"),(const wxChar*) helpText) ;

            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        wxString bitmapFilename = proxy->GetPropertyString(wxT("Bitmap"));
        wxString bitmapFilename2 = proxy->GetPropertyString(wxT("Bitmap unchecked"));

        if (!bitmapFilename.IsEmpty() && !bitmapFilename2.IsEmpty())
        {
            ExportBitmap(bitmapFilename2, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
            ExportBitmap(bitmapFilename, wxT("bitmap2"), clientData, out, indent, memconv, fileconv);
        }
        else
        {
            if (!bitmapFilename.IsEmpty())
            {
                ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
            }
        }
        
        if (proxy->HasProperty(wxT("Enabled")) && !proxy->GetPropertyBool(wxT("Enabled")))
        {
            OutputIndentation(out , indent) ;
            OutputString(out, wxT("<enabled>0</enabled>"), memconv, fileconv) ;
        }
    }
#endif
    
    if (clientData->m_generateForXRCEd && windowproxy)
    {
        WriteXRCEdEvents(windowproxy, out, indent, memconv, fileconv);
    }
    
    if ( hasSizerParent )
    {
        //        indent-- ;
        //        indent-- ;
    }
    return needsClosingTag;
}

void wbXRCExporter::WriteFont( wbDialogDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv, const wxString& propertyName, const wxString& tagName )
{
    wbProxy *proxy = node->GetProxy() ;
    wxString fontSpec = proxy->GetPropertyString(propertyName);
    wxString s;
    if (!fontSpec.IsEmpty())
    {
        int pointSize = 10;
        int fontFamily = wxSWISS;
        int fontStyle = wxNORMAL;
        int fontWeight = wxNORMAL;
        bool fontUnderlined = FALSE;
        wxString fontFacename = wxT("");
        wxString systemFont;
        
        wbFontSpecToFont(fontSpec, pointSize, fontFamily, fontStyle, fontWeight,
            fontUnderlined, fontFacename, systemFont);

        wxString strPointSize, strFontFamily, strFontStyle, strFontWeight, strFontUnderlined, strFontFacename;
        wbFontSpecToFont(fontSpec, strPointSize, strFontFamily, strFontStyle, strFontWeight, strFontUnderlined, strFontFacename, systemFont);

/*
        indent ++;
        indent ++;
*/

        s.Printf(wxString(wxT("<")) + tagName + wxT(">"));
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv);

        indent ++;
        indent ++;

        wxString strStyle, strWeight, strFamily;

        if (fontStyle == wxITALIC)
            strStyle = wxT("italic");
        else if (fontStyle == wxSLANT)
            strStyle = wxT("slant");
        else
            strStyle = wxT("normal");

        if (fontWeight == wxBOLD)
            strWeight = wxT("bold");
        else if (fontWeight == wxLIGHT)
            strWeight = wxT("light");
        else
            strWeight = wxT("normal");

        if (fontFamily == wxDECORATIVE)
            strFamily = wxT("decorative");
        else if (fontFamily == wxROMAN)
            strFamily = wxT("roman");
        else if (fontFamily == wxSCRIPT)
            strFamily = wxT("script");
        else if (fontFamily == wxSWISS)
            strFamily = wxT("swiss");
        else if (fontFamily == wxMODERN)
            strFamily = wxT("modern");
        else
            strFamily = wxT("default");

        if (!systemFont.IsEmpty())
        {
            s.Printf(wxT("<sysfont>%s</sysfont>"), (const wxChar*) systemFont);
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        // Relative or absolute font size
        bool isRelative = false;
        float relativePointSize = 0.0;

        if (strPointSize == wxT("default"))
            pointSize = -1;
        // Relative (if system font is not empty)
        else if (!systemFont.IsEmpty() && !strPointSize.IsEmpty() && strPointSize[0] == wxT('*'))
        {
            strPointSize = strPointSize.Mid(1);
            relativePointSize = DataUtilities::LocaleIndependentStringToDouble(strPointSize);
            isRelative = true;
        }
        else
        {
            pointSize = wxAtoi(strPointSize);

            // -1 indicates a default point size
            if (pointSize == 0)
                pointSize = -1;
        }

        if (isRelative)
        {
            s.Printf(wxT("<relativesize>%f</relativesize>"), relativePointSize);
            // Write in C locale
            s.Replace(wxT(","), wxT("."));
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }
        else
        {
            if (pointSize == 0)
                pointSize = -1;
            s.Printf(wxT("<size>%d</size>"), pointSize);
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        if (strFamily != wxT("default"))
        {
            s.Printf(wxT("<family>%s</family>"), (const wxChar*) strFamily);
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        if (strStyle != wxT("normal"))
        {
            s.Printf(wxT("<style>%s</style>"), (const wxChar*) strStyle);
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        if (strWeight != wxT("normal"))
        {
            s.Printf(wxT("<weight>%s</weight>"), (const wxChar*) strWeight);
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        if (fontUnderlined)
        {
            s.Printf(wxT("<underlined>%d</underlined>"), (int) fontUnderlined);
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        if (!fontFacename.IsEmpty() && strFontFacename != wxT("default"))
        {
            s.Printf(wxT("<face>%s</face>"), (const wxChar*) fontFacename);
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv);
        }

        indent --;
        indent --;

        s.Printf(wxString(wxT("</")) + tagName + wxT(">"));
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv);
/*
        indent --;
        indent --;
*/
    }        
}

int wbXRCExporter::ExportDialogControlNodeSpecifics( wbDialogControlDocument *node, wbProxy* proxy, wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) 
{
    int extraLevelsToClose = 0;
    wxString s ;
    if (!proxy)
        proxy = node->GetProxy() ;
    
    if (proxy->GetClassInfo() == CLASSINFO(wbButtonProxy)
#if wbUSE_IPHONE
        || proxy->GetClassInfo() == CLASSINFO(wbIPButtonProxy)
#endif
        )
    {
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        if (!label.IsEmpty())
        {
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        
        if ( proxy->GetPropertyBool(wxT("Default")) )
        {
            OutputIndentation(out , indent) ;
            OutputString(out, wxT("<default>1</default>"), memconv, fileconv) ;
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbBitmapButtonProxy)
#if wbUSE_IPHONE
        || proxy->GetClassInfo() == CLASSINFO(wbIPBitmapButtonProxy)
#endif
        )
    {
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString bitmapFilename = proxy->GetPropertyString(wxT("Bitmap"));
        wxString bitmapFilenameSel = proxy->GetPropertyString(wxT("Bitmap (selected)"));
        wxString bitmapFilenameFocused = proxy->GetPropertyString(wxT("Bitmap (focused)"));
        wxString bitmapFilenameDisabled = proxy->GetPropertyString(wxT("Bitmap (disabled)"));
        wxString bitmapFilenameHover = proxy->GetPropertyString(wxT("Bitmap (hover)"));

        if (!bitmapFilename.IsEmpty())
        {
            ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
        }
        if (!bitmapFilenameSel.IsEmpty())
        {
            ExportBitmap(bitmapFilenameSel, wxT("selected"), clientData, out, indent, memconv, fileconv);
        }
        if (!bitmapFilenameFocused.IsEmpty())
        {
            ExportBitmap(bitmapFilenameFocused, wxT("focus"), clientData, out, indent, memconv, fileconv);
        }
        if (!bitmapFilenameDisabled.IsEmpty())
        {
            ExportBitmap(bitmapFilenameDisabled, wxT("disabled"), clientData, out, indent, memconv, fileconv);
        }
        if (!bitmapFilenameHover.IsEmpty())
        {
            ExportBitmap(bitmapFilenameHover, wxT("hover"), clientData, out, indent, memconv, fileconv);
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbContextHelpButtonProxy))
    {
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString bitmapFilename = wxT("csquery.xpm");
        ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbCheckBoxProxy) || proxy->GetClassInfo() == CLASSINFO(wbToggleButtonProxy))
    {
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        if (!label.IsEmpty())
        {
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        
        bool initialValue = proxy->GetPropertyBool(wxT("Initial value"));
        s.Printf(wxT("<checked>%d</checked>"), initialValue ? 1 : 0) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbChoiceProxy))
    {
        wxString items = proxy->GetPropertyString(wxT("Strings"));
        wxString initialValue = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Initial value")));
        wxArrayString itemsArray;
        proxy->SplitStrings(items, itemsArray);
        size_t len = itemsArray.GetCount();

        if (len > 0)
        {
            WriteListContent(proxy, itemsArray, indent);
        }
        
        if (!initialValue.IsEmpty() && itemsArray.Index(initialValue) >= 0)
        {
            int pos = itemsArray.Index(initialValue);
            WriteTag(wxT("selection"), pos, indent);
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbComboBoxProxy))
    {
        wxString items = proxy->GetPropertyString(wxT("Strings"));
        wxString initialValue = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Initial value")));
        wxArrayString itemsArray;
        proxy->SplitStrings(items, itemsArray);
        size_t len = itemsArray.GetCount();
        if (len > 0)
        {
            WriteListContent(proxy, itemsArray, indent);
        }
        
        if (!initialValue.IsEmpty() && itemsArray.Index(initialValue) >= 0)
        {
            int pos = itemsArray.Index(initialValue);
            WriteTag(wxT("selection"), pos, indent);
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbRadioBoxProxy))
    {
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        wbConvertTextToHTML(label);
        s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        int dimCount = (int) proxy->GetPropertyLong(wxT("Major dimension count"));
        s.Printf(wxT("<dimension>%d</dimension>"), dimCount) ;        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        int sel = (int) proxy->GetPropertyLong(wxT("Initial value"));
        if (sel > -1)
        {
            WriteTag(wxT("selection"), sel, indent);
        }
        
        wxString items = proxy->GetPropertyString(wxT("Items"));
        wxArrayString itemsArray;
        proxy->SplitStrings(items, itemsArray);
        size_t len = itemsArray.GetCount();
        if (len == 0)
        {
            itemsArray.Add(wxT("Dummy"));
            len ++;
        }
        if (len > 0)
        {
            WriteListContent(proxy, itemsArray, indent);
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbRadioButtonProxy))
    {
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        if (!label.IsEmpty())
        {
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        
        bool initialValue = proxy->GetPropertyBool(wxT("Initial value"));
        s.Printf(wxT("<value>%d</value>"), initialValue ? 1 : 0) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbListBoxProxy))
    {
        wxString items = proxy->GetPropertyString(wxT("Strings"));
        wxString initialValue = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Initial value")));
        wxArrayString itemsArray;
        proxy->SplitStrings(items, itemsArray);
        size_t len = itemsArray.GetCount();
        if (len > 0)
        {
            WriteListContent(proxy, itemsArray, indent);
        }
        
        if (!initialValue.IsEmpty() && itemsArray.Index(initialValue) >= 0)
        {
            int pos = itemsArray.Index(initialValue);
            WriteTag(wxT("selection"), pos, indent);
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbCheckListBoxProxy))
    {
        wxString items = proxy->GetPropertyString(wxT("Strings"));
        wxArrayString itemsArray;
        proxy->SplitStrings(items, itemsArray);
        size_t len = itemsArray.GetCount();
        if (len > 0)
        {
            WriteListContent(proxy, itemsArray, indent);
        }        
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbTextCtrlProxy) || proxy->GetClassInfo() == CLASSINFO(wbSearchCtrlProxy))
    {
        wxString defaultText = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Initial value")));
        int maxLen = proxy->GetPropertyLong(wxT("Max length"));
        if (!defaultText.IsEmpty())
        {
            wbConvertTextToHTML(defaultText);
            s.Printf(wxT("<value>%s</value>"),(const wxChar*) defaultText) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        if (maxLen > 0)
        {
            s.Printf(wxT("<maxlength>%d</maxlength>"), maxLen) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbSliderProxy))
    {
        long defaultPos = proxy->GetPropertyLong(wxT("Initial value"));
        long minValue = proxy->GetPropertyLong(wxT("Minimum value"));
        long maxValue = proxy->GetPropertyLong(wxT("Maximum value"));
        
        s.Printf(wxT("<value>%d</value>"),(int) defaultPos) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<min>%d</min>"),(int) minValue) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<max>%d</max>"),(int) maxValue) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbGaugeProxy))
    {
        long defaultPos = proxy->GetPropertyLong(wxT("Initial value"));
        long range = proxy->GetPropertyLong(wxT("Range"));
        
        s.Printf(wxT("<value>%d</value>"),(int) defaultPos) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<range>%d</range>"),(int) range) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbScrollBarProxy))
    {
        long defaultPos = proxy->GetPropertyLong(wxT("Initial value"));
        long range = proxy->GetPropertyLong(wxT("Range"));
        long thumbSize = proxy->GetPropertyLong(wxT("Thumb size"));
        long pageSize = proxy->GetPropertyLong(wxT("Page size"));
        
        s.Printf(wxT("<value>%d</value>"),(int) defaultPos) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<range>%d</range>"),(int) range) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<thumbsize>%d</thumbsize>"),(int) thumbSize) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<pagesize>%d</pagesize>"),(int) pageSize) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbSpinCtrlProxy))
    {
        long defaultPos = proxy->GetPropertyLong(wxT("Initial value"));
        long minValue = proxy->GetPropertyLong(wxT("Minimum value"));
        long maxValue = proxy->GetPropertyLong(wxT("Maximum value"));
        
        s.Printf(wxT("<value>%d</value>"),(int) defaultPos) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<min>%d</min>"),(int) minValue) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<max>%d</max>"),(int) maxValue) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbSpinButtonProxy))
    {
        long defaultPos = proxy->GetPropertyLong(wxT("Initial value"));
        long minValue = proxy->GetPropertyLong(wxT("Minimum value"));
        long maxValue = proxy->GetPropertyLong(wxT("Maximum value"));
        
        s.Printf(wxT("<value>%d</value>"),(int) defaultPos) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<min>%d</min>"),(int) minValue) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<max>%d</max>"),(int) maxValue) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbStaticTextProxy))
    {
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        // if (!label.IsEmpty())
        {
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;

            int wrappingWidth = (int) proxy->GetPropertyLong(wxT("Wrapping width"));
            if (wrappingWidth != -1)
            {
                s.Printf(wxT("<wrap>%d</wrap>"), wrappingWidth);
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv) ;
            }
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbStaticBitmapProxy))
    {
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString bitmapFilename = proxy->GetPropertyString(wxT("Bitmap"));
        if (!bitmapFilename.IsEmpty())
        {
            ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbStaticLineProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbStaticBoxProxy))
    {
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        if (!label.IsEmpty())
        {
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbNotebookProxy))
    {
        wxString targetVersion = proxy->GetTargetVersion();
        if (!targetVersion.IsEmpty() && targetVersion != wxT("<Any>") && wbVersionGe(wxT("2.5.1"), targetVersion))
        {
            bool useSizer = proxy->GetPropertyBool(wxT("Notebook sizer"));
            s.Printf(wxT("<usenotebooksizer>%d</usenotebooksizer>"), useSizer ? 1 : 0) ;
        
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
#if wbUSE_AUI_SUPPORT
    else if (proxy->GetClassInfo() == CLASSINFO(wbAuiNotebookProxy))
    {
    }
#endif
    else if (proxy->GetClassInfo() == CLASSINFO(wbListbookProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbChoicebookProxy))
    {
    }
#if wbUSE_TREEBOOK
    else if (proxy->GetClassInfo() == CLASSINFO(wbTreebookProxy))
    {
    }
#endif
#if wbUSE_TOOLBOOK
    else if (proxy->GetClassInfo() == CLASSINFO(wbToolbookProxy))
    {
    }
#endif
#if wbUSE_RICHTEXTCTRL
    else if (proxy->GetClassInfo() == CLASSINFO(wbRichTextCtrlProxy))
    {
        wxString defaultText = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Initial value")));
        if (!defaultText.IsEmpty())
        {
            wbConvertTextToHTML(defaultText);
            s.Printf(wxT("<value>%s</value>"),(const wxChar*) defaultText) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
#endif
#if wbUSE_ANIMATIONCTRL
    else if (proxy->GetClassInfo() == CLASSINFO(wbAnimationCtrlProxy))
    {
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString animationFilename = proxy->GetPropertyString(wxT("Animation"));
        wxString inactiveBitmapFilename = proxy->GetPropertyString(wxT("Inactive bitmap"));
        if (!animationFilename.IsEmpty())
        {
            ExportResource(animationFilename, wxT("animation"), clientData, out, indent, memconv, fileconv);
        }
        if (!inactiveBitmapFilename.IsEmpty())
        {
            ExportBitmap(inactiveBitmapFilename, wxT("inactive-bitmap"), clientData, out, indent, memconv, fileconv);
        }
    }
#endif
#if wbUSE_MEDIACTRL
    else if (proxy->GetClassInfo() == CLASSINFO(wbMediaCtrlProxy))
    {
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString mediaFilename = proxy->GetPropertyString(wxT("Animation"));
        if (!mediaFilename.IsEmpty())
        {
            ExportResource(mediaFilename, wxT("filename"), clientData, out, indent, memconv, fileconv);
        }
    }
#endif
#if wbUSE_SIMPLEHTMLLISTBOX
    else if (proxy->IsKindOf(CLASSINFO(wbHtmlListBoxProxy)))
    {
        wxString initialValue = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Initial value")));
        wxString items = proxy->GetPropertyString(wxT("Strings"));
        wxArrayString itemsArray;
        proxy->SplitStrings(items, itemsArray);
        size_t len = itemsArray.GetCount();

        if (len > 0)
        {
            WriteListContent(proxy, itemsArray, indent);
        }

        if (!initialValue.IsEmpty() && itemsArray.Index(initialValue) >= 0)
        {
            int pos = itemsArray.Index(initialValue);
            WriteTag(wxT("selection"), pos, indent);
        }
    }
#endif
#if wbUSE_COMBOCTRL
    else if (proxy->IsKindOf(CLASSINFO(wbComboCtrlProxy)))
    {
        wxString initialValue = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Initial value")));
        wxString items = proxy->GetPropertyString(wxT("Strings"));
        wxArrayString itemsArray;
        proxy->SplitStrings(items, itemsArray);
        size_t len = itemsArray.GetCount();

        if (len > 0)
        {
            WriteListContent(proxy, itemsArray, indent);
        }

        if (!initialValue.IsEmpty() && itemsArray.Index(initialValue) >= 0)
        {
            int pos = itemsArray.Index(initialValue);
            WriteTag(wxT("selection"), pos, indent);
        }
    }
#endif
#if wbUSE_HYPERLINKCTRL
    else if (proxy->GetClassInfo() == CLASSINFO(wbHyperlinkCtrlProxy))
    {
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        wxString url = proxy->GetPropertyString(wxT("URL"));

        if (!label.IsEmpty())
            WriteTagConvertingToHTML(wxT("label"), label, indent);
        if (!url.IsEmpty())
            WriteTag(wxT("url"), url, indent);
    }
#endif
    else if (proxy->GetClassInfo() == CLASSINFO(wbTreeCtrlProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbListCtrlProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbDirCtrlProxy))
    {
        wxString defaultFolder = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Default folder")));
        wxString filter = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Filter")));
        long defaultFilter = proxy->GetPropertyLong(wxT("Default filter"));

        if (!defaultFolder.IsEmpty())
        {        
            s.Printf(wxT("<defaultfolder>%s</defaultfolder>"),(const wxChar*) defaultFolder) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }

        if (!filter.IsEmpty())
        {
            s.Printf(wxT("<filter>%s</filter>"),(const wxChar*) filter) ;        
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        
        s.Printf(wxT("<defaultfilter>%d</defaultfilter>"), (int) defaultFilter);
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbForeignCtrlProxy))
    {
    }
#if wbUSE_CUSTOM_CONTROLS
    else if (proxy->GetClassInfo() == CLASSINFO(wbCustomCtrlProxy) || proxy->GetClassInfo() == CLASSINFO(wbCustomBookProxy))
    {
        wbCustomCtrlProxy* customProxy = wxDynamicCast(proxy, wbCustomCtrlProxy);
        wbCustomBookProxy* customBookProxy = wxDynamicCast(proxy, wbCustomBookProxy);
        wbCustomControlDefinition* def = NULL;
        if (customProxy)
            def = customProxy->GetDefinition();
        else if (customBookProxy)
            def = customBookProxy->GetDefinition();

        if (customProxy && customProxy->GetImplementingProxy() != customProxy)
        {
            // First output the base attributes
            int extraLevels = ExportDialogControlNodeSpecifics(node, customProxy->GetImplementingProxy(), out, indent, memconv, fileconv);
            extraLevelsToClose += extraLevels;
        }

        if (def)
        {
            size_t i;
            for (i = 0; i < def->GetProperties().GetCount(); i++)
            {
                wbCustomControlProperty* propDefinition = def->GetProperties().GetProperty(i);

                // Only do 'normal' properties. Style properties will be handled automatically
                // by virtue of their group name.
                if (propDefinition->m_kind == wbCustomControlPropertyNormal && !propDefinition->m_xrcTag.IsEmpty())
                {
                    wbProperty* prop = proxy->GetProperties().FindProperty(propDefinition->m_name);
                    if (prop)
                    {
                        wxString str = prop->GetVariant().GetString();
                        if (!str.IsEmpty())
                        {
                            s.Printf(wxT("<%s>%s</%s>"), (const wxChar*) propDefinition->m_xrcTag,
                                (const wxChar*) str, (const wxChar*) propDefinition->m_xrcTag) ;
                            OutputIndentation(out , indent) ;
                            OutputString(out, s, memconv, fileconv) ;
                        }
                    }
                }
            }
        }
    }
#endif
    else if (proxy->GetClassInfo() == CLASSINFO(wbSpacerProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbGridProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbCalendarCtrlProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbDatePickerCtrlProxy))
    {
    }
#if wbUSE_COLOURPICKER
    else if (proxy->GetClassInfo() == CLASSINFO(wbColourPickerCtrlProxy))
    {
        wxString color = proxy->GetPropertyString( wxT("Default colour") ) ;
        if ( color.Length() > 0 )
        {
            s.Printf(wxT("<value>#%s</value>"),(const wxChar*) color.c_str() ) ;
            OutputIndentation( out , indent ) ;
            OutputString( out , s ) ;
        }
    }
#endif
#if wbUSE_FONTPICKER
    else if (proxy->GetClassInfo() == CLASSINFO(wbFontPickerCtrlProxy))
    {
        if (!proxy->GetPropertyString( wxT("Default font") ).IsEmpty())
        {
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;

            WriteFont(node, out, indent, memconv, fileconv, wxT("Default font"), wxT("value"));
        }
    }
#endif
#if wbUSE_FILEPICKER
    else if (proxy->GetClassInfo() == CLASSINFO(wbFilePickerCtrlProxy))
    {
        wxString defaultFilename = proxy->GetPropertyString(wxT("Default filename"));
        wxString message = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Message")));
        wxString wildcard = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Wildcard")));

        if (!defaultFilename.IsEmpty())
        {        
            s.Printf(wxT("<value>%s</value>"),(const wxChar*) defaultFilename) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }

        WriteTagConvertingToHTML(wxT("message"), message, indent);

        if (!wildcard.IsEmpty())
        {        
            s.Printf(wxT("<wildcard>%s</wildcard>"),(const wxChar*) wildcard) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
#endif
#if wbUSE_DIRPICKER
    else if (proxy->GetClassInfo() == CLASSINFO(wbDirPickerCtrlProxy))
    {
        wxString defaultFilename = proxy->GetPropertyString(wxT("Default filename"));
        wxString message = proxy->GetPropertyString(wxT("Message"));

        if (!defaultFilename.IsEmpty())
        {        
            s.Printf(wxT("<value>%s</value>"),(const wxChar*) defaultFilename) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        WriteTagConvertingToHTML(wxT("message"), message, indent);
    }
#endif
#if wbUSE_COLLAPSIBLEPANE
    else if (proxy->GetClassInfo() == CLASSINFO(wbCollapsiblePaneProxy))
    {
        // TODO
        /* Looks something like:

        <object class="wxCollapsiblePane">
            <label>Further Settings</label>
            <collapsed>1</collapsed>
            <object class="panewindow">
                <object class="wxBoxSizer">
                ...
                </object>
            </object>
        </object>

        */

        WriteTag(wxT("collapsed"), proxy->GetPropertyBool(wxT("Collapsed")), indent);
        WriteTagConvertingToHTML(wxT("label"), proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label"))), indent);

        // Enclose content in another object level
        OutputIndentation(out, indent) ;
        OutputString(out, wxT("<object class=\"panewindow\">"));

        indent ++;
        indent ++;

        extraLevelsToClose ++;
    }
#endif
    else if (proxy->GetClassInfo() == CLASSINFO(wbSashWindowProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbHtmlWindowProxy))
    {
        wxString url = proxy->GetPropertyString(wxT("URL"));
        wxString code = proxy->GetPropertyString(wxT("HTML code"));
        if (!url.IsEmpty())
        {
            s.Printf(wxT("<url>%s</url>"), (const wxChar*) url) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        if (!code.IsEmpty())
        {
            wbConvertTextToHTML(code);
            s = wxT("<htmlcode>");
            s += code;
            s += wxT("</htmlcode>");
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbSplitterWindowProxy))
    {
        wxString orientation = proxy->GetPropertyString(wxT("Orientation"));
        orientation.MakeLower();
        // XRC orientation is the opposite of SplitVertically/Horizontally
        wxString xrcOrientation ;
        if (orientation == wxT("horizontal"))
            xrcOrientation = wxT("horizontal");
        else
            xrcOrientation = wxT("vertical");
        s.Printf(wxT("<orientation>%s</orientation>"), (const wxChar*) xrcOrientation) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        long sashPos = proxy->GetPropertyLong(wxT("Sash position"));
        s.Printf(wxT("<sashpos>%d</sashpos>"), (int) sashPos) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        long minSize = proxy->GetPropertyLong(wxT("Minimum pane size"));
        s.Printf(wxT("<minsize>%d</minsize>"), (int) minSize) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        double gravity = proxy->GetPropertyDouble(wxT("Gravity"));
        if (gravity != 0.0)
        {
            s.Printf(wxT("<gravity>%.2f</gravity>"), (float) gravity) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbScrolledWindowProxy))
    {
        // wxScrolledWindow XRC handler doesn't yet handle units;
        // but output them anyway in case custom handler is implemented
        long ppuX = proxy->GetPropertyLong(wxT("PPU X"));
        long ppuY = proxy->GetPropertyLong(wxT("PPU Y"));
        long unitsX = proxy->GetPropertyLong(wxT("Units X"));
        long unitsY = proxy->GetPropertyLong(wxT("Units Y"));

        s.Printf(wxT("<scrollrate>%d,%d</scrollrate>"), (int) ppuX, (int) ppuY) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        s.Printf(wxT("<unitsx>%d</unitsx>"), (int) unitsX) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        s.Printf(wxT("<unitsy>%d</unitsy>"), (int) unitsY) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbPanelProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbGLCanvasProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbWizardPageProxy))
    {
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString bitmapFilename = proxy->GetPropertyString(wxT("Bitmap"));
        if (!bitmapFilename.IsEmpty())
        {
            ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbWizardProxy))
    {
/*
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString bitmapFilename = proxy->GetPropertyString(wxT("Bitmap"));
        bitmapFilename = wxFileNameFromPath(bitmapFilename);
        if (!bitmapFilename.IsEmpty())
        {
            if (clientData->m_convertImagesToXPM)
            {
                wxStripExtension(bitmapFilename);
                bitmapFilename += wxT(".xpm");
            }
            if (m_isPreview)
                s.Printf(wxT("<bitmap>memory:%s</bitmap>"),(const wxChar*) bitmapFilename) ;
            else
                s.Printf(wxT("<bitmap>%s%s</bitmap>"), (const wxChar*) clientData->m_resourcePrefix, (const wxChar*) bitmapFilename) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
*/
    }
#if wbUSE_TOOLBAR
    else if (proxy->GetClassInfo() == CLASSINFO(wbToolBarProxy))
    {
        wxString s;
        long toolSeparation = proxy->GetPropertyLong(wxT("Tool separation"));
        long toolPacking = proxy->GetPropertyLong(wxT("Tool packing"));
        long marginX = proxy->GetPropertyLong(wxT("Margin width"));
        long marginY = proxy->GetPropertyLong(wxT("Margin height"));
        long bitmapX = proxy->GetPropertyLong(wxT("Bitmap width"));
        long bitmapY = proxy->GetPropertyLong(wxT("Bitmap height"));
        
        if (toolSeparation != wbDEFAULT_TOOL_SEPARATION)
        {
            s.Printf(wxT("<separation>%d</separation>"), (int) toolSeparation) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        if (toolPacking != wbDEFAULT_TOOL_PACKING)
        {
            s.Printf(wxT("<packing>%d</packing>"), (int) toolPacking) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        if (marginX != wbDEFAULT_TOOL_MARGIN_X || marginY != wbDEFAULT_TOOL_MARGIN_Y)
        {
            s.Printf(wxT("<margins>%d,%d</margins>"), (int) marginX, (int) marginY) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        if (bitmapX != wbDEFAULT_TOOL_BITMAP_WIDTH || bitmapY != wbDEFAULT_TOOL_BITMAP_HEIGHT)
        {
            s.Printf(wxT("<bitmapsize>%d,%d</bitmapsize>"), (int) bitmapX, (int) bitmapY) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        // If the immediate parent isn't a frame, then we don't want
        // to attach it to the frame. For example it might be a toolbar
        // with a sizer parent, which is an indication that it isn't
        // the frame-managed toolbar.
        wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
        if (!proxy->GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)) || (windowProxy && windowProxy->IsAuiChild()))
        {
            s.Printf(wxT("<dontattachtoframe>1</dontattachtoframe>"));
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbToolBarButtonProxy))
    {
        wbDialogModuleClientData* clientData = proxy->GetClientData();
        wxString bitmapFilename = proxy->GetPropertyString(wxT("Bitmap"));
        wxString bitmapDisabledFilename = proxy->GetPropertyString(wxT("Bitmap (disabled)"));

        if (bitmapFilename.IsEmpty())
            bitmapFilename = wxT("blanktool.xpm");
        if (!bitmapFilename.IsEmpty())
        {
            ExportBitmap(bitmapFilename, wxT("bitmap"), clientData, out, indent, memconv, fileconv);
        }

        if (!bitmapDisabledFilename.IsEmpty())
        {
            ExportBitmap(bitmapDisabledFilename, wxT("bitmap2"), clientData, out, indent, memconv, fileconv);
        }

        wxString s;
        wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
        if (!label.IsEmpty())
        {
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        wxString toolTip = proxy->GetPropertyString(wxT("Tooltip"));
        if (!toolTip.IsEmpty())
        {
            wbConvertTextToHTML(toolTip);
            s.Printf(wxT("<tooltip>%s</tooltip>"),(const wxChar*) toolTip) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        wxString helpText = proxy->GetPropertyString(wxT("Help text"));
        if (!helpText.IsEmpty())
        {
            wbConvertTextToHTML(helpText);
            s.Printf(wxT("<longhelp>%s</longhelp>"),(const wxChar*) helpText) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        wxString kindStr = proxy->GetPropertyString(wxT("Kind"));
        if (kindStr == wxT("Check"))
        {
            s.Printf(wxT("<toggle>1</toggle>")) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;            
        }
        else if (kindStr == wxT("Radio"))
        {
            s.Printf(wxT("<radio>1</radio>")) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;            
        }
        if (proxy->HasProperty(wxT("Enabled")) && !proxy->GetPropertyBool(wxT("Enabled")))
        {
            OutputIndentation(out , indent) ;
            OutputString(out, wxT("<enabled>0</enabled>"), memconv, fileconv) ;
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbToolBarSeparatorProxy))
    {
    }
#endif
#if wbUSE_AUI_TOOLBAR
    else if (proxy->GetClassInfo() == CLASSINFO(wbAuiToolBarProxy) ||
             proxy->GetClassInfo() == CLASSINFO(wbAuiToolBarButtonProxy) ||
             proxy->GetClassInfo() == CLASSINFO(wbAuiToolBarSeparatorProxy) ||
             proxy->GetClassInfo() == CLASSINFO(wbAuiToolBarLabelProxy) ||
             proxy->GetClassInfo() == CLASSINFO(wbAuiToolBarSpacerProxy))
    {
        // Not implemented
    }
#endif
#if wbUSE_STATUSBAR
    else if (proxy->GetClassInfo() == CLASSINFO(wbStatusBarProxy))
    {
        wxString s;
        long fieldCount = proxy->GetPropertyLong(wxT("Field count"));
        wxString fieldWidths = proxy->GetPropertyString(wxT("Field widths"));
        fieldWidths.Replace(wxT("|"), wxT(","));
        
        s.Printf(wxT("<fields>%d</fields>"), (int) fieldCount) ;
            
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        s.Printf(wxT("<widths>%s</widths>"), (const wxChar*) fieldWidths) ;
            
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
#endif
#if wbUSE_FRAME_EDITOR
    else if (proxy->GetClassInfo() == CLASSINFO(wbMenuBarProxy))
    {
        // TODO: style, e.g. wxMB_DOCKABLE
    }
#if 0
    else if (proxy->GetClassInfo() == CLASSINFO(wbMenuProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbMenuSeparatorProxy))
    {
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbMenuItemProxy))
    {
    }
#endif
#endif
    else
    {
        wxString msg;
        msg.Printf(wxT("Unrecognised control class %s"), proxy->GetClassInfo()->GetClassName());
        wxMessageBox(msg, wxT("XRC Output"), wxOK|wxICON_EXCLAMATION);
    }

    return extraLevelsToClose;
}

void wbXRCExporter::ExportDialogSizerNodeSpecifics( wbDialogControlDocument *node , wxOutputStream &out , int& indent , wxMBConv* memconv , wxMBConv* fileconv ) 
{
    wxString s ;
    wbProxy *proxy = node->GetProxy() ;
    
    if (proxy->GetClassInfo() == CLASSINFO(wbBoxSizerProxy) ||
        proxy->GetClassInfo() == CLASSINFO(wbStaticBoxSizerProxy))
    {
        wxString orientation = wxT("wxVERTICAL");
        wxString strOrient = proxy->GetPropertyString(wxT("Orientation"));
        if (strOrient == wxT("Vertical"))
            orientation = wxT("wxVERTICAL");
        else
            orientation = wxT("wxHORIZONTAL");
        s.Printf(wxT("<orient>%s</orient>"),(const wxChar*) orientation) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        if (proxy->GetClassInfo() == CLASSINFO(wbStaticBoxSizerProxy))
        {
            wxString label = proxy->ExtractLabel(proxy->GetPropertyString(wxT("Label")));
            wbConvertTextToHTML(label);
            s.Printf(wxT("<label>%s</label>"),(const wxChar*) label) ;
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;

            WriteFont(node, out, indent, memconv, fileconv);
            
            if( proxy->GetPropertyBool( wxT("Hidden" ) ) == true )
            {
                OutputIndentation( out , indent ) ;
                OutputString( out , wxT("<hidden>1</hidden>") ) ;
            }
            if( proxy->HasProperty(wxT("Enabled")) && !proxy->GetPropertyBool( wxT("Enabled" ) ))
            {
                OutputIndentation( out , indent ) ;
                OutputString( out , wxT("<enabled>0</enabled>") ) ;
            }
            if ( proxy->GetProperties().FindProperty( wxT("Foreground colour") ) )
            {
                wxString color = proxy->GetPropertyString( wxT("Foreground colour") ) ;
                if ( color.Length() > 0 )
                {
                    s.Printf(wxT("<fg>#%s</fg>"),(const wxChar*) color.c_str() ) ;
                    OutputIndentation( out , indent ) ;
                    OutputString( out , s ) ;
                }
            }
            
            if ( proxy->GetProperties().FindProperty( wxT("Background colour") ) )
            {
                wxString color = proxy->GetPropertyString( wxT("Background colour") ) ;
                if ( color.Length() > 0 )
                {
                    s.Printf(wxT("<bg>#%s</bg>"),(const wxChar*) color.c_str() ) ;
                    OutputIndentation( out , indent ) ;
                    OutputString( out , s ) ;
                }
            }
        }
    }
    else if (proxy->GetClassInfo() == CLASSINFO(wbGridSizerProxy) ||
        proxy->GetClassInfo() == CLASSINFO(wbFlexGridSizerProxy))
    {
        int nCols = (int) proxy->GetPropertyLong(_T("Columns"));
        int nRows = (int) proxy->GetPropertyLong(_T("Rows"));
        int colSpace = (int) proxy->GetPropertyLong(_T("ColumnSpacing"));
        int rowSpace = (int) proxy->GetPropertyLong(_T("RowSpacing"));
        
        s.Printf(wxT("<cols>%d</cols>"), nCols) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<rows>%d</rows>"), nRows) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<vgap>%d</vgap>"), rowSpace) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        s.Printf(wxT("<hgap>%d</hgap>"), colSpace) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
        
        if (proxy->GetClassInfo() == CLASSINFO(wbFlexGridSizerProxy))
        {
            wxString growableCols = proxy->GetPropertyString(_T("GrowableColumns"));
            wxString growableRows = proxy->GetPropertyString(_T("GrowableRows"));
            
            if ( ! growableCols.IsEmpty() )
            {
                s.Printf(wxT("<growablecols>%s</growablecols>"), (const wxChar*) growableCols) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv) ;
            }
            
            if ( ! growableRows.IsEmpty() )
            {
                s.Printf(wxT("<growablerows>%s</growablerows>"), (const wxChar*) growableRows) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv) ;
            }
        }
    }
#if wbUSE_GRID_BAG_SIZER
    else if (proxy->GetClassInfo() == CLASSINFO(wbGridBagSizerProxy))
    {
        wxString growableCols = proxy->GetPropertyString(_T("GrowableColumns"));
        wxString growableRows = proxy->GetPropertyString(_T("GrowableRows"));
        int emptyCellWidth = proxy->GetPropertyLong(_T("Empty cell width"));
        int emptyCellHeight = proxy->GetPropertyLong(_T("Empty cell height"));
        
        if ( ! growableCols.IsEmpty() )
        {
            s.Printf(wxT("<growablecols>%s</growablecols>"), (const wxChar*) growableCols) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
        
        if ( ! growableRows.IsEmpty() )
        {
            s.Printf(wxT("<growablerows>%s</growablerows>"), (const wxChar*) growableRows) ;
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }

        int colSpace = (int) proxy->GetPropertyLong(_T("ColumnSpacing"));
        int rowSpace = (int) proxy->GetPropertyLong(_T("RowSpacing"));

        s.Printf(wxT("<vgap>%d</vgap>"), rowSpace) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        s.Printf(wxT("<hgap>%d</hgap>"), colSpace) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;

        /* Not currently supported by wxWidgets! */
        s.Printf(wxT("<emptycellsize>%d,%d</emptycellsize>"), emptyCellWidth, emptyCellHeight) ;
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
#endif
#if wbUSE_STDDIALOGBUTTONSIZER
    else if (proxy->GetClassInfo() == CLASSINFO(wbStdDialogButtonSizerProxy))
    {
#if 0
        wxString s;

        wxArrayString arrNames;
        wxArrayInt arrIds;
        arrNames.Add(wxT("wxID_OK")); arrIds.Add(wxID_OK);
        arrNames.Add(wxT("wxID_CANCEL")); arrIds.Add(wxID_CANCEL);
        arrNames.Add(wxT("wxID_YES")); arrIds.Add(wxID_YES);
        arrNames.Add(wxT("wxID_NO")); arrIds.Add(wxID_NO);
        arrNames.Add(wxT("wxID_APPLY")); arrIds.Add(wxID_APPLY);
        arrNames.Add(wxT("wxID_SAVE")); arrIds.Add(wxID_SAVE);
        arrNames.Add(wxT("wxID_HELP")); arrIds.Add(wxID_HELP);
        arrNames.Add(wxT("wxID_CONTEXT_HELP")); arrIds.Add(wxID_CONTEXT_HELP);

        size_t i;
        for (i = 0; i < arrNames.GetCount(); i++)
        {
            wxString buttonName = arrNames[i];
            if (proxy->GetPropertyBool(buttonName))
            {
                OutputIndentation(out , indent) ;
                OutputString(out, wxT("<object class=\"sizeritem\">"), memconv, fileconv);

                indent ++;
                indent ++;

                s.Printf(wxT("<object class=\"wxButton\" name=\"%s\">"), (const wxChar*) buttonName) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv) ;

                indent ++;
                indent ++;

                wxString buttonLabel = wxGetStockLabel(arrIds[i], true);
                wbConvertTextToHTML(buttonLabel);
 
                s.Printf(wxT("<label>%s</label>"),(const wxChar*) buttonLabel) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s);
                
                indent --;
                indent --;

                s.Printf(wxT("</object>")) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv) ;

                indent --;
                indent --;

                // sizeritem
                s.Printf(wxT("</object>")) ;
                OutputIndentation(out , indent) ;
                OutputString(out, s, memconv, fileconv) ;

            }
        }
#endif
    }
#endif
}

bool wbXRCExporter::ExportBitmap(const wxString& bitmapFilename, const wxString& tagName, wbDialogModuleClientData* clientData, wxOutputStream &out, int indent, wxMBConv* memconv, wxMBConv* fileconv)
{
    wxString s;
    wxString artId, artClient;
    if (wbParseArtIds(bitmapFilename, artId, artClient))
    {
        s.Printf(wxT("<%s stock_id=\"%s\" stock_client=\"%s\"></%s>"), (const wxChar*) tagName, (const wxChar*) artId, (const wxChar*) artClient, (const wxChar*) tagName);
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    else
    {
        wxString bitmapFilename2 = bitmapFilename;
        bitmapFilename2.Replace(wxT("\\"), wxT("/"));

        if (!clientData->m_xrcRetainRelativePaths)
            bitmapFilename2 = wxFileNameFromPath(bitmapFilename2);

        if (!bitmapFilename2.IsEmpty())
        {
            if (clientData->m_imageMode == wbIMAGE_MODE_CONVERT_TO_XPM)
            {
                FileUtilities::StripExtension(bitmapFilename2);
                bitmapFilename2 += wxT(".xpm");
            }
            if (m_isPreview)
                s.Printf(wxT("<%s>memory:%s</%s>"), (const wxChar*) tagName, (const wxChar*) bitmapFilename2, (const wxChar*) tagName);
            else
                s.Printf(wxT("<%s>%s%s</%s>"), (const wxChar*) tagName, (const wxChar*) clientData->m_resourcePrefix, (const wxChar*) bitmapFilename2, (const wxChar*) tagName);
            
            OutputIndentation(out , indent) ;
            OutputString(out, s, memconv, fileconv) ;
        }
    }
    return true;
}

bool wbXRCExporter::ExportResource(const wxString& resourceFilename, const wxString& tagName, wbDialogModuleClientData* clientData, wxOutputStream &out, int indent, wxMBConv* memconv, wxMBConv* fileconv)
{
    wxString bitmapFilename2 = resourceFilename;
    bitmapFilename2.Replace(wxT("\\"), wxT("/"));
    
    if (!clientData->m_xrcRetainRelativePaths)
        bitmapFilename2 = wxFileNameFromPath(bitmapFilename2);
    
    if (!bitmapFilename2.IsEmpty())
    {
        wxString s;
        if (m_isPreview)
            s.Printf(wxT("<%s>memory:%s</%s>"), (const wxChar*) tagName, (const wxChar*) bitmapFilename2, (const wxChar*) tagName);
        else
            s.Printf(wxT("<%s>%s%s</%s>"), (const wxChar*) tagName, (const wxChar*) clientData->m_resourcePrefix, (const wxChar*) bitmapFilename2, (const wxChar*) tagName);
        
        OutputIndentation(out , indent) ;
        OutputString(out, s, memconv, fileconv) ;
    }
    return true;
}

bool wbXRCExporter::Export( pmDocument* document , wxOutputStream &out, const wxString& encoding)
{
    wxBusyCursor c;
    
    wxString s ;    
    wxString version(wxT("1.0") ) ;

    bool deleteConvFile = false;
    wxString fileEncoding;
    wxMBConv* convFile = NULL;

#if wxUSE_UNICODE
    fileEncoding = wxT("UTF-8");
    convFile = & wxConvUTF8;
#else
    fileEncoding = wxT("ISO-8859-1");
    convFile = & wxConvISO8859_1;
#endif

    if (!encoding.IsEmpty() && encoding.Lower() != fileEncoding.Lower())
    {
        if (encoding == wxT("<System>"))
        {
            fileEncoding = wxLocale::GetSystemEncodingName();
            // GetSystemEncodingName may not have returned a name
            if (fileEncoding.IsEmpty())
#if wxUSE_UNICODE
                fileEncoding = wxT("UTF-8");
#else
                fileEncoding = wxT("ISO-8859-1");
#endif
        }
        else
        {
            fileEncoding = encoding;
        }
        if (m_doConversion)
        {
            convFile = new wxCSConv(fileEncoding);
            deleteConvFile = true;
        }
    }

#if !wxUSE_UNICODE
    wxMBConv* convMem = wxConvCurrent;
#else
    wxMBConv* convMem = NULL;
#endif

    if (!m_doConversion)
    {
        convFile = NULL;
        convMem = NULL;
    }

    m_convFile = convFile;
    m_convMem = convMem;
    m_outputStream = & out;

    s.Printf(wxT("<?xml version=\"%s\" encoding=\"%s\"?>\n"),
        (const wxChar*) version, (const wxChar*) fileEncoding );
    OutputString(out, s, NULL, NULL);
    OutputString(out, wxT("<resource version=\"2.3.0.1\" xmlns=\"http://www.wxwidgets.org/wxxrc\">") , NULL, NULL);
    
    int indent = 2;
    ExportNode( document , out , indent , convMem , convFile ) ;
    
    OutputString(out, wxT("\n</resource>") , NULL, NULL);
    OutputString(out, wxT("\n"), NULL, NULL);
    
    if (deleteConvFile)
        delete convFile;

    m_convFile = NULL;
    m_convMem = NULL;
    m_outputStream = NULL;

    return TRUE;
}

bool wbXRCExporter::WriteXRCEdEvents(wbWindowProxy* proxy, wxOutputStream &out, int& indent, wxMBConv* memconv, wxMBConv* fileconv)
{
    wbDialogModuleClientData* clientData = proxy->GetClientData();
    wxString eventString;

    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(proxy);
    size_t eventHandlerCount = proxy->GetPertinentProxy()->GetDocument()->GetEventHandlers().GetCount();
    size_t i;
    for (i = 0; i < eventHandlerCount; i++)
    {
        wxString eventHandlerSpec = proxy->GetPertinentProxy()->GetDocument()->GetEventHandlers()[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

        wbEventHandlerInfo* info = infos->FindInfo(eventName);
        if (!eventString.IsEmpty())
            eventString << wxT("|");
        eventString << info->GetEventTableEntry().BeforeFirst(wxT('('));
    }

    wxString name = proxy->GetPropertyString(wxT("Name"));
    wxString memberVariableName = proxy->GetPropertyString(wxT("Member variable name"));
    bool needAssignVar = (clientData->m_xrcUseNameProperty && (!name.IsEmpty() || !memberVariableName.IsEmpty()));

    bool needXRCEdSection = !eventString.IsEmpty() || needAssignVar;

    if (needXRCEdSection)
    {
        OutputIndentation(out, indent) ;
        OutputString(out, wxT("<XRCED>"), NULL, NULL);

        if (needAssignVar)
        {
            indent += 2;
            OutputIndentation(out, indent) ;
            OutputString(out, wxT("<assign_var>1</assign_var>"), NULL, NULL);
            indent -= 2;
        }

        if (!eventString.IsEmpty())
        {
            wxString s;
            s.Printf(wxT("<events>%s</events>"), eventString.c_str());
            
            indent += 2;
            OutputIndentation(out , indent) ;
            OutputString(out, s, NULL, NULL);
            indent -= 2;
        }

        OutputIndentation(out , indent) ;
        OutputString(out, wxT("</XRCED>"), NULL, NULL);
    }

    return true;
}

//-----------------------------------------------------------------------------
//  wbXRCImporter
//-----------------------------------------------------------------------------


IMPLEMENT_CLASS(wbXRCImporter, wxObject)

wbXRCImporter::wbXRCImporter(wxWindow* windowForDialogUnits, bool usingDialogUnits) 
{
    m_windowForDialogUnits = windowForDialogUnits;
    m_usingDialogUnits = usingDialogUnits;
}

wbXRCImporter::~wbXRCImporter()
{
}

static bool wbIsFrameClass(const wxString& className)
{
    return (
    className == wxT("wxFrame") || className == wxT("wxMDIParentFrame") || className == wxT("wxMDIChildFrame") ||
    className == wxT("wxDocParentFrame") || className == wxT("wxDocChildFrame") ||
    className == wxT("wxDocMDIParentFrame") || className == wxT("wxDocMDIChildFrame") ||
    className == wxT("wxAuiMDIParentFrame") || className == wxT("wxAuiMDIChildFrame")
    );
}

bool wbXRCImporter::Import( pmDocument* document , const wxString& filename)
{
    wxBusyCursor busy;

    m_XRCPath = wxPathOnly(filename);
    m_rootDoc = document;

#if 0
    wxXmlResource* resource = new wxXmlResource;
    resource->InitAllHandlers();
    wxLogNull logNull;
    if (!resource->Load(filename))
    {
        wxMessageBox(_("Sorry, could not load this XRC file."), _("XRC Import"), wxOK|wxICON_EXCLAMATION);
        delete resource;
        return FALSE;
    }
    
    // Build up a list of dialog or panel names
    wxXmlNode* root = resource->GetDocument()->GetRoot();
    
    
    delete resource;
#endif
    
    wxXmlDocument* xmlDocument = NULL;
    
    // This is taken from wxXmlResource::UpdateResources()
    
#if wxUSE_FILESYSTEM
    wxFSFile *file = NULL;
    wxFileSystem fsys;
#endif
    
    wxString encoding(wxT("UTF-8"));
#if !wxUSE_UNICODE && wxUSE_INTL
    if (1) // ( (GetFlags() & wxXRC_USE_LOCALE) == 0 )
    {
        // In case we are not using wxLocale to translate strings, convert the strings
        // GUI's charset. This must not be done when wxXRC_USE_LOCALE is on, because
        // it could break wxGetTranslation lookup.
        encoding = wxLocale::GetSystemEncodingName();
    }
#endif
    
    wxInputStream *stream = NULL;
    
#if wxUSE_FILESYSTEM
    file = fsys.OpenFile(filename);
    if (file)
        stream = file->GetStream();
#else
    stream = new wxFileInputStream(filename);
#endif
    
    if (stream)
    {
        xmlDocument = new wxXmlDocument;
    }
    if (!stream || !xmlDocument->Load(*stream, encoding))
    {
        wxLogError(_("Cannot load resources from file '%s'."),
            filename.c_str());
        wxDELETE(xmlDocument);
    }
    else if (xmlDocument->GetRoot()->GetName() != wxT("resource"))
    {
        wxLogError(_("Invalid XRC resource '%s': doesn't have root node 'resource'."), filename.c_str());
        wxDELETE(xmlDocument);
    }

    if (!xmlDocument)
        return FALSE;
    
    m_fileEncoding = xmlDocument->GetFileEncoding();
    
#if wxUSE_FILESYSTEM
    wxDELETE(file);
#else
    wxDELETE(stream);
#endif
    
    wxArrayString resources;
    
    wxXmlNode* parent = xmlDocument->GetRoot();
    wxXmlNode* node;
    wxString dummy;
    for (node = parent->GetChildren(); node; node = node->GetNext())
    {
        if ( node->GetType() == wxXML_ELEMENT_NODE &&
            (node->GetName() == wxT("object") ) &&
            node->GetAttribute(wxT("class"), &dummy) &&
            (dummy == wxT("wxDialog") || dummy == wxT("wxPanel") ||
             wbIsFrameClass(dummy) ||             
             dummy == wxT("wxWizard") ||
             dummy == wxT("wxMenu") || dummy == wxT("wxMenuBar") || dummy == wxT("wxPropertySheetDialog")))
        {
            wxString name(node->GetAttribute(wxT("name"), wxEmptyString));
            resources.Add(name);
        }
    }
    
    resources.Sort();
    
    wxArrayInt selections ;
    size_t noSelections = 0;
    
    if (resources.GetCount() == 0)
    {
        wxMessageBox(_("There were no resources in this file."), _("XRC Import"), wxOK|wxICON_INFORMATION);
    }
    else if (resources.GetCount() == 1)
    {
        noSelections = 1 ;
        selections.Add(0);
    }
    else
    {
#if 1
        wxMultipleChoiceDialog dialog(wxTheApp->GetTopWindow(), _("Please select dialog resources to import."), _("XRC Import"), resources);
        dialog.SetSelections(selections);

        if (dialog.ShowModal() == wxID_OK)
        {
            selections = dialog.GetSelections();
            noSelections = selections.GetCount();
        }
        else
        {
            delete xmlDocument;
            return false;
        }
#else
        noSelections = wxGetMultipleChoices( selections , _("Please select resources to import."), _("XRC Import"),
            resources, wxTheApp->GetTopWindow());
#endif
    }
    
    for( size_t i = 0 ; i < noSelections ; ++i )
    {
        wxString resourceName = resources[selections[i]];
        
        // Interpret resource
        if (!ImportResource(document, parent, resourceName))
        {
            delete xmlDocument;
            return FALSE;
        }
    }
    
    delete xmlDocument;
    return TRUE;
}

bool wbXRCImporter::ImportResource( pmDocument* document, wxXmlNode* parent, const wxString& dialogResource)
{
    wxXmlNode* node = FindResource(parent, dialogResource, wxEmptyString);
    wxASSERT (node != NULL);
    
    if (!node)
        return FALSE;
    
    pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
    {
        wxString className(node->GetAttribute(wxT("class"), wxEmptyString));
        wbDialogDocument* doc = new wbDialogDocument(wxT("Untitled"));
        wbProxy* proxy = NULL;

        if (className == wxT("wxDialog") || className == wxT("wxPanel"))
        {
            proxy = new wbDialogProxy;
#if wbUSE_ABSOLUTE
            doc->SetDialogUnits(UsingDialogUnits());
#endif
        }
        else if (className == wxT("wxPropertySheetDialog"))
        {
            proxy = new wbPropertySheetDialogProxy;
#if wbUSE_ABSOLUTE
            doc->SetDialogUnits(UsingDialogUnits());
#endif
        }
        else if (wbIsFrameClass(className))
        {
            proxy = new wbFrameProxy;
#if wbUSE_ABSOLUTE
            doc->SetDialogUnits(UsingDialogUnits());
#endif
        }
        else if (className == wxT("wxWizard"))
        {
            proxy = new wbWizardProxy;
#if wbUSE_ABSOLUTE
            doc->SetDialogUnits(UsingDialogUnits());
#endif
        }
        else if (className == wxT("wxMenu"))
        {
            proxy = new wbStandaloneMenuProxy;
        }
        else if (className == wxT("wxMenuBar"))
        {
            proxy = new wbStandaloneMenuBarProxy;
        }
        else
        {
            wxString msg;
            msg.Printf(_("Sorry, DialogBlocks does not know how to import resource %s, class %s."), (const wxChar*) dialogResource, (const wxChar*) className);
            wxMessageBox(msg, _("Resource import"), wxICON_INFORMATION|wxOK);
            return false;
        }

        document->AddChild(doc);
        doc->SetProject(document->GetProject());
        doc->SetModified(TRUE);
        doc->SetProxy(proxy);
        
        proxy->Create(NULL);
        proxy->SetDocument(doc);
        proxy->Initialize();
        doc->SetIconName(proxy->GetIconName());

        doc->InitTopLevelDialogDocument();
        
        if (!doc)
        {
            return FALSE;
        }
        
        if (className == wxT("wxDialog") || className == wxT("wxPanel"))
        {
            if (!ImportDialogProperties(doc->GetProxy(), node))
            {
                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                return FALSE;
            }
        }
        else if (className == wxT("wxPropertySheetDialog"))
        {
            if (!ImportPropertySheetDialogProperties(doc->GetProxy(), node))
            {
                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                return FALSE;
            }
        }
        else if (wbIsFrameClass(className))
        {
            if (!ImportFrameProperties(doc->GetProxy(), node))
            {
                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                return FALSE;
            }
        }
        else if (className == wxT("wxWizard"))
        {
            if (!ImportWizard(doc->GetProxy(), node))
            {
                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                return FALSE;
            }
        }
        else if (className == wxT("wxMenu"))
        {
            if (!ImportMenuProperties(doc->GetProxy(), node))
            {
                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                return FALSE;
            }
        }
        else if (className == wxT("wxMenuBar"))
        {
            if (!ImportMenuBarProperties(doc->GetProxy(), node))
            {
                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                return FALSE;
            }
        }
        
        if (!ImportChildren(doc->GetProxy(), node))
        {
            doc->DeleteDocument(pmDELETE_DOC_FORCE);
            return FALSE;
        }

        if (className == wxT("wxDialog") || className == wxT("wxPanel") || wbIsFrameClass(className))
        {
            if (proxy->HasProperty(wxT("Fit to content")))
            {
                wxSize sz(proxy->GetPropertyLong(wxT("Width")), proxy->GetPropertyLong(wxT("Height")));
                bool fitToContent = proxy->HasTopLevelSizer() && sz == wxDefaultSize;
                proxy->SetPropertyBool(wxT("Fit to content"), fitToContent, false);
            }
        }
#if 0
        // Check if we have a well-formed, sizer-based resource
        if (doc->GetProxy()->GetChildren().GetCount() != 1)
        {
            wxMessageBox(_("There needs to be a single sizer child of the dialog."), _("XRC Import"), wxOK|wxICON_INFORMATION);
            doc->DeleteDocument(pmDELETE_DOC_FORCE);
            return FALSE;            
        }
        else
        {
            wbSizerProxy* sizerProxy = wxDynamicCast(doc->GetProxy()->GetChildren().GetFirst()->GetData(), wbSizerProxy);
            if (!sizerProxy)
            {
                wxMessageBox(_("There needs to be a single sizer child of the dialog."), _("XRC Import"), wxOK|wxICON_INFORMATION);
                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                return FALSE;            
            }
        }
#endif
        
        doc->CreateChildDocuments();
        document->GetProject()->SetModified(TRUE);
        
        pmDocument* childDocToShow = NULL;
        if (doc->GetTopLevelSizerProxy())
            childDocToShow = doc->GetTopLevelSizerProxy()->GetDocument();
        pmGetProjectManager().AssociateDocument(doc, doc->GetParent());
        pmGetProjectManager().ShowDocument(doc, TRUE, childDocToShow);
        
        return TRUE;
    }
    
    return FALSE;
}

wxXmlNode* wbXRCImporter::FindResource( wxXmlNode* parent, const wxString& name, const wxString& className)
{
    wxString dummy;
    wxXmlNode* node;
    for (node = parent->GetChildren(); node; node = node->GetNext())
    {
        if ( node->GetType() == wxXML_ELEMENT_NODE &&
            (node->GetName() == wxT("object") ||
            node->GetName() == wxT("object_ref")) &&
            node->GetAttribute(wxT("name"), &dummy) && dummy == name )
        {
            wxString cls(node->GetAttribute(wxT("class"), wxEmptyString));
            if (!className || cls == className)
                return node;
            
            // Not using object_ref at present. Is it needed?
#if 0
            // object_ref may not have 'class' property:
            if (cls.empty() && node->GetName() == wxT("object_ref"))
            {
                wxString refName = node->GetAttribute(wxT("ref"), wxEmptyString);
                if (refName.empty())
                    continue;
                wxXmlNode* refNode = FindResource(refName, wxEmptyString, TRUE);
                if (refNode &&
                    refNode->GetAttribute(wxT("class"), wxEmptyString) == className)
                {
                    return node;
                }
            }
#endif
        }
    }
    return NULL;
}

bool wbXRCImporter::ImportDialogProperties(wbProxy* proxy, wxXmlNode* node)
{
    wxString baseClass = node->GetAttribute(wxT("class"), wxT("wxDialog"));
    proxy->SetPropertyString(wxT("Base class"), baseClass);    
    proxy->SetPropertyString(wxT("Class"), wxT("ImportedDialog"));
    if (baseClass == wxT("wxPanel"))
        proxy->SetPropertyString(wxT("Window kind"), wxT("wxPanel"));
    else
        proxy->SetPropertyString(wxT("Window kind"), wxT("wxDialog"));

    // ImportName might set the correct Class name from the node 
    ImportName( proxy , node ) ;
    wxString title, name, windowName ;
    if (HasParam(node, wxT("title")))
    {
        title = GetText(node, wxT("title"));
    }

#if 0
    // No: XRC name is the DB "Id name"
    if (HasParam(node, wxT("name")))
    {
        windowName = GetText(node, wxT("name"));
        proxy->SetPropertyString(wxT("Name"), windowName, false);
    }
#endif

    if (!title.IsEmpty())
        name = title;
    else
    {
        wxString baseClassName(proxy->GetPropertyString(wxT("Base class")));
        wxString idName(proxy->GetPropertyString(wxT("Id name")));
        name.Printf(wxT("%s %s"), (const wxChar*) baseClassName, (const wxChar*) idName);
    }
    
    if (proxy->GetProperties().FindProperty(wxT("Title")))
        proxy->SetPropertyString(wxT("Title"), title);
    
    proxy->GetDocument()->SetName(name);
    
    if (HasParam(node, wxT("centered")))
    {
        bool centered = GetBool(node, wxT("centered"), FALSE);
        proxy->SetPropertyBool(wxT("Centre"), (bool) centered);
    }
    else
        proxy->SetPropertyBool(wxT("Centre"), (bool) false);

    //if (HasParam(node, wxT("style")))
    {
        wxString styleString = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, styleString);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    ImportSizerItem(proxy, node, NULL);
    
    return TRUE;
}

bool wbXRCImporter::ImportPropertySheetDialogProperties(wbProxy* proxy, wxXmlNode* node)
{
    ImportDialogProperties(proxy, node);

    if (HasParam(node, wxT("buttons")))
    {
        proxy->SetPropertyBool(wxT("wxOK"), false, false);
        proxy->SetPropertyBool(wxT("wxCANCEL"), false, false);
        proxy->SetPropertyBool(wxT("wxHELP"), false, false);

        wxString buttons = GetText(node, wxT("buttons"));
        wxStringTokenizer tk(buttons, wxT("|"));
        while (tk.HasMoreTokens())
        {
            wxString token = tk.GetNextToken();
            if (proxy->HasProperty(token))
                proxy->SetPropertyBool(token, true, false);
        }
    }
    return true;
}

bool wbXRCImporter::ImportFrameProperties(wbProxy* proxy, wxXmlNode* node)
{
    wxString baseClass = node->GetAttribute(wxT("class"), wxT("wxFrame"));
    proxy->SetPropertyString(wxT("Base class"), baseClass);
    
    proxy->SetPropertyString(wxT("Class"), wxT("ImportedFrame"));

    // ImportName might set the correct Class name from the node 
    ImportName( proxy , node ) ;
    wxString title ;
    if (HasParam(node, wxT("title")))
    {
        title = GetText(node, wxT("title"));
    }
    else
    {
        wxString baseClassName(proxy->GetPropertyString(wxT("Base class")));
        wxString idName(proxy->GetPropertyString(wxT("Id name")));
        title.Printf(wxT("%s %s"), (const wxChar*) baseClassName, (const wxChar*) idName);
    }
    
    if (proxy->GetProperties().FindProperty(wxT("Title")))
        proxy->SetPropertyString(wxT("Title"), title);
    if (!title.IsEmpty())
        proxy->GetDocument()->SetName(title);
    
    if (HasParam(node, wxT("centered")))
    {
        bool centered = GetBool(node, wxT("centered"), FALSE);
        proxy->SetPropertyBool(wxT("Centre"), (bool) centered);
    }
    else
        proxy->SetPropertyBool(wxT("Centre"), (bool) false);

    //if (HasParam(node, wxT("style")))
    {
        wxString styleString = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, styleString);

        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    ImportSizerItem(proxy, node, NULL);
    
    return TRUE;
}

bool wbXRCImporter::ImportMenuProperties(wbProxy* proxy, wxXmlNode* node)
{
    ImportMenu(proxy, node);

    return true;
}

bool wbXRCImporter::ImportMenuBarProperties(wbProxy* proxy, wxXmlNode* node)
{
    ImportMenuBar(proxy, node);

    return true;
}

bool wbXRCImporter::ImportChildren(wbProxy* proxy, wxXmlNode* parent)
{
    wxXmlNode* node;
    for (node = parent->GetChildren(); node; node = node->GetNext())
    {
        wbProxy* child = NULL;
        bool recurse = true;
        bool checkFitToContent = false;
        
        if ( node->GetType() == wxXML_ELEMENT_NODE &&
            node->GetName() == wxT("object"))
        {
            wxString className(node->GetAttribute(wxT("class"), wxEmptyString));
            wxString subClassName(node->GetAttribute(wxT("subclass"), wxEmptyString));

            // First check if the subclass is a custom definition
            wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(subClassName);
            if (def && def->m_useExistingBaseClass)
            {
                wbCustomCtrlProxy* c = new wbCustomCtrlProxy;
                child = c;
                c->InitializeFromDefinition(subClassName);
            }
            else if (className == wxT("wxBoxSizer"))
            {
                child = new wbBoxSizerProxy;
            }
#if wbUSE_STDDIALOGBUTTONSIZER
            else if (className == wxT("wxStdDialogButtonSizer"))
            {
                child = new wbStdDialogButtonSizerProxy;
                recurse = false;
            }
#endif
            else if (className == wxT("wxGridSizer"))
            {
                child = new wbGridSizerProxy;
            }
            else if (className == wxT("wxGridBagSizer"))
            {
                child = new wbGridBagSizerProxy;
            }
            else if (className == wxT("wxFlexGridSizer"))
            {
                child = new wbFlexGridSizerProxy;
            }
            else if (className == wxT("wxStaticBoxSizer"))
            {
                child = new wbStaticBoxSizerProxy;
            }
            else if (className == wxT("wxButton"))
            {
                child = new wbButtonProxy;
            }
            else if (className == wxT("wxBitmapButton"))
            {
                child = new wbBitmapButtonProxy;
            }
            else if (className == wxT("wxCheckBox"))
            {
                child = new wbCheckBoxProxy;
            }
            else if (className == wxT("wxToggleButton"))
            {
                child = new wbToggleButtonProxy;
            }
            else if (className == wxT("wxChoice"))
            {
                child = new wbChoiceProxy;
            }
            else if (className == wxT("wxComboBox"))
            {
                child = new wbComboBoxProxy;
            }
            else if (className == wxT("wxRadioButton"))
            {
                child = new wbRadioButtonProxy;
            }
            else if (className == wxT("wxRadioBox"))
            {
                child = new wbRadioBoxProxy;
            }
            else if (className == wxT("wxTextCtrl"))
            {
                child = new wbTextCtrlProxy;
            }
            else if (className == wxT("wxSearchCtrl"))
            {
                child = new wbSearchCtrlProxy;
            }
            else if (className == wxT("wxListBox"))
            {
                child = new wbListBoxProxy;
            }
            else if (className == wxT("wxHtmlListBox"))
            {
                child = new wbHtmlListBoxProxy;
            }
            else if (className == wxT("wxSimpleHtmlListBox"))
            {
                child = new wbSimpleHtmlListBoxProxy;
            }
            else if (className == wxT("wxSpinButton"))
            {
                child = new wbSpinButtonProxy;
            }
            else if (className == wxT("wxSpinCtrl"))
            {
                child = new wbSpinCtrlProxy;
            }
            else if (className == wxT("wxSlider"))
            {
                child = new wbSliderProxy;
            }
            else if (className == wxT("wxGauge"))
            {
                child = new wbGaugeProxy;
            }
            else if (className == wxT("wxScrollBar"))
            {
                child = new wbScrollBarProxy;
            }
            else if (className == wxT("wxStaticText"))
            {
                child = new wbStaticTextProxy;
            }
            else if (className == wxT("wxStaticBitmap"))
            {
                child = new wbStaticBitmapProxy;
            }
            else if (className == wxT("wxStaticLine"))
            {
                child = new wbStaticLineProxy;
            }
            else if (className == wxT("wxStaticBox"))
            {
                child = new wbStaticBoxProxy;
            }
            else if (className == wxT("wxPanel"))
            {
                child = new wbPanelProxy;
                checkFitToContent = true;
            }
            else if (className == wxT("wxWizardPage") || className == wxT("wxWizardPageSimple"))
            {
                child = new wbWizardPageProxy;
            }
            else if (className == wxT("wxScrolledWindow"))
            {
                child = new wbScrolledWindowProxy;
                checkFitToContent = true;
            }
            else if (className == wxT("wxSplitterWindow"))
            {
                child = new wbSplitterWindowProxy;
            }
            else if (className == wxT("wxNotebook"))
            {
                child = new wbNotebookProxy;
            }
#if wbUSE_AUI_SUPPORT
            else if (className == wxT("wxAuiNotebook"))
            {
                child = new wbAuiNotebookProxy;
            }
#endif
            else if (className == wxT("wxListbook"))
            {
                child = new wbListbookProxy;
            }
            else if (className == wxT("wxTreebook"))
            {
                child = new wbTreebookProxy;
            }
            // wxCheckListBox is called wxCheckList in XRC
            else if (className == wxT("wxCheckListBox") || className == wxT("wxCheckList"))
            {
                child = new wbCheckListBoxProxy;
            }
            else if (className == wxT("wxTreeCtrl"))
            {
                child = new wbTreeCtrlProxy;
            }
            else if (className == wxT("wxListCtrl"))
            {
                child = new wbListCtrlProxy;
            }
            else if (className == wxT("wxDirCtrl") || className == wxT("wxGenericDirCtrl"))
            {
                child = new wbDirCtrlProxy;
            }
            else if (className == wxT("wxCalendarCtrl"))
            {
                child = new wbCalendarCtrlProxy;
            }
            else if (className == wxT("wxDatePickerCtrl"))
            {
                child = new wbDatePickerCtrlProxy;
            }
            else if (className == wxT("wxFilePickerCtrl"))
            {
                child = new wbFilePickerCtrlProxy;
            }
            else if (className == wxT("wxDirPickerCtrl"))
            {
                child = new wbDirPickerCtrlProxy;
            }
            else if (className == wxT("wxColourPickerCtrl"))
            {
                child = new wbColourPickerCtrlProxy;
            }
            else if (className == wxT("wxHtmlWindow"))
            {
                child = new wbHtmlWindowProxy;
            }
            else if (className == wxT("wxMenuBar"))
            {
                child = new wbMenuBarProxy;
            }
            else if (className == wxT("wxMenu"))
            {
                if (proxy->GetClassInfo() == CLASSINFO(wbMenuProxy))
                    child = new wbSubmenuProxy;
                else
                    child = new wbMenuProxy;
            }
            else if (className == wxT("wxMenuItem"))
            {
                child = new wbMenuItemProxy;
            }
            else if (className == wxT("separator"))
            {
                if (proxy->IsKindOf(CLASSINFO(wbMenuProxy)))
                    child = new wbMenuSeparatorProxy;
                else if (proxy->IsKindOf(CLASSINFO(wbToolBarProxy)))
                    child = new wbToolBarSeparatorProxy;
            }
            else if (className == wxT("wxToolBar"))
            {
                child = new wbToolBarProxy;
            }
            else if (className == wxT("tool"))
            {
                child = new wbToolBarButtonProxy;
            }
            else if (className == wxT("wxStatusBar"))
            {
                child = new wbStatusBarProxy;
            }
            else if (className == wxT("unknown"))
            {
                child = new wbForeignCtrlProxy;
                checkFitToContent = true;
            }
            else if (className == wxT("spacer"))
            {
                child = new wbSpacerProxy;
            }
            else if (className == wxT("sizeritem"))
            {
                if (!node->GetChildren())
                {
                    // Is a spacer if there are no children.
                    child = new wbSpacerProxy;
                }
            }
            else if (className.Find(wxT("page")) != wxNOT_FOUND)
            {
                // Just import the children, below
            }
#if wbUSE_IPHONE
            else if (className == wxT("wxIPButton"))
            {
                child = new wbIPButtonProxy;
            }
            else if (className == wxT("wxIPBitmapButton"))
            {
                child = new wbIPBitmapButtonProxy;
            }
#endif
            else
            {
                wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(className);
                if (def)
                {
                    wbCustomCtrlProxy* c= new wbCustomCtrlProxy;
                    child = c;
                    c->InitializeFromDefinition(className);
                }
                else
                {
                    child = new wbForeignCtrlProxy;
                }
            }

            if (child)
            {
                proxy->AddChild(child);
                child->Create(proxy);

                if (!ImportChild(className, child, node))
                    recurse = false;
            }
            
            if (recurse)
            {
                if (child)
                    ImportChildren(child, node);
                else
                    ImportChildren(proxy, node);
            }

            if (checkFitToContent && child->HasProperty(wxT("Fit to content")))
            {
                wxSize sz(child->GetPropertyLong(wxT("Width")), child->GetPropertyLong(wxT("Height")));
                bool fitToContent = child->HasTopLevelSizer() && sz == wxDefaultSize;
                proxy->SetPropertyBool(wxT("Fit to content"), fitToContent, false);
            }
        }
    }
    
    return TRUE;
}

bool wbXRCImporter::ImportChild(const wxString& className, wbProxy* child, wxXmlNode* node)
{
    if (className == wxT("wxBoxSizer"))
    {
        ImportBoxSizer(child, node);
    }
#if wbUSE_STDDIALOGBUTTONSIZER
    else if (className == wxT("wxStdDialogButtonSizer"))
    {
        ImportStdDialogButtonSizer(child, node);
    }
#endif
    else if (className == wxT("wxGridSizer"))
    {
        ImportGridSizer(child, node, className);
    }
    else if (className == wxT("wxGridBagSizer"))
    {
        ImportGridSizer(child, node, className);
    }
    else if (className == wxT("wxFlexGridSizer"))
    {
        ImportGridSizer(child, node, className);
    }
    else if (className == wxT("wxStaticBoxSizer"))
    {
        ImportStaticBoxSizer(child, node);
    }
    else if (className == wxT("wxButton"))
    {
        ImportButton(child, node);
    }
    else if (className == wxT("wxBitmapButton"))
    {
        ImportBitmapButton(child, node);
    }
    else if (className == wxT("wxCheckBox"))
    {
        ImportCheckBox(child, node);
    }
    else if (className == wxT("wxToggleButton"))
    {
        // Same as for wxCheckBox
        ImportCheckBox(child, node);
    }
    else if (className == wxT("wxChoice"))
    {
        ImportChoice(child, node);
    }
    else if (className == wxT("wxComboBox"))
    {
        ImportComboBox(child, node);
    }
    else if (className == wxT("wxRadioButton"))
    {
        ImportRadioButton(child, node);
    }
    else if (className == wxT("wxRadioBox"))
    {
        ImportRadioBox(child, node);
    }
    else if (className == wxT("wxTextCtrl") || className == wxT("wxSearchCtrl"))
    {
        ImportTextCtrl(child, node);
    }
    else if (className == wxT("wxListBox"))
    {
        ImportListBox(child, node);
    }
    else if (className == wxT("wxHtmlListBox"))
    {
        ImportListBox(child, node);
    }
    else if (className == wxT("wxSimpleHtmlListBox"))
    {
        ImportListBox(child, node);
    }
    else if (className == wxT("wxSpinButton"))
    {
        ImportSpinButton(child, node);
    }
    else if (className == wxT("wxSpinCtrl"))
    {
        ImportSpinCtrl(child, node);
    }
    else if (className == wxT("wxSlider"))
    {
        ImportSlider(child, node);
    }
    else if (className == wxT("wxGauge"))
    {
        ImportGauge(child, node);
    }
    else if (className == wxT("wxScrollBar"))
    {
        ImportScrollBar(child, node);
    }
    else if (className == wxT("wxStaticText"))
    {
        ImportStaticText(child, node);
    }
    else if (className == wxT("wxStaticBitmap"))
    {
        ImportStaticBitmap(child, node);
    }
    else if (className == wxT("wxStaticLine"))
    {
        ImportStaticLine(child, node);
    }
    else if (className == wxT("wxStaticBox"))
    {
        ImportStaticBox(child, node);
    }
    else if (className == wxT("wxPanel"))
    {
        ImportPanel(child, node);
    }
    else if (className == wxT("wxWizardPage") || className == wxT("wxWizardPageSimple"))
    {
        ImportWizardPage(child, node, className);
    }
    else if (className == wxT("wxScrolledWindow"))
    {
        ImportScrolledWindow(child, node);
    }
    else if (className == wxT("wxSplitterWindow"))
    {
        ImportSplitterWindow(child, node);
    }
    else if (className == wxT("wxNotebook"))
    {
        ImportNotebook(child, node);
    }
#if wbUSE_AUI_SUPPORT
    else if (className == wxT("wxAuiNotebook"))
    {
        ImportNotebook(child, node);
    }
#endif
    else if (className == wxT("wxListbook"))
    {
        ImportNotebook(child, node); // no major differences from wxNotebook
    }
    else if (className == wxT("wxTreebook"))
    {
        ImportNotebook(child, node); // no major differences from wxNotebook
    }
    // wxCheckListBox is called wxCheckList in XRC
    else if (className == wxT("wxCheckListBox") || className == wxT("wxCheckList"))
    {
        ImportCheckListBox(child, node);
    }
    else if (className == wxT("wxTreeCtrl"))
    {
        ImportTreeCtrl(child, node);
    }
    else if (className == wxT("wxListCtrl"))
    {
        ImportListCtrl(child, node);
    }
    else if (className == wxT("wxDirCtrl") || className == wxT("wxGenericDirCtrl"))
    {
        ImportDirCtrl(child, node);
    }
    else if (className == wxT("wxCalendarCtrl"))
    {
        ImportCalendarCtrl(child, node);
    }
    else if (className == wxT("wxDatePickerCtrl"))
    {
        ImportDatePickerCtrl(child, node);
    }
    else if (className == wxT("wxFilePickerCtrl"))
    {
        ImportFilePickerCtrl(child, node);
    }
    else if (className == wxT("wxDirPickerCtrl"))
    {
        ImportDirPickerCtrl(child, node);
    }
    else if (className == wxT("wxColourPickerCtrl"))
    {
        ImportColourPickerCtrl(child, node);
    }
    else if (className == wxT("wxHtmlWindow"))
    {
        ImportHtmlWindow(child, node);
    }
    else if (className == wxT("wxMenuBar"))
    {
        ImportMenuBar(child, node);
    }
    else if (className == wxT("wxMenu"))
    {
        ImportMenu(child, node);
    }
    else if (className == wxT("wxMenuItem"))
    {
        ImportMenuItem(child, node);
    }
    else if (className == wxT("separator"))
    {
        // ImportMenuItem(child, node);
    }
    else if (className == wxT("wxToolBar"))
    {
        ImportToolBar(child, node);
    }
    else if (className == wxT("tool"))
    {
        ImportToolBarButton(child, node);
    }
    else if (className == wxT("wxStatusBar"))
    {
        ImportStatusBar(child, node);
    }
    else if (className == wxT("unknown"))
    {
        ImportForeignCtrl(child, node);
    }
    else if (className == wxT("spacer"))
    {
        ImportSizerItem(child, node, node);
    }
    else if (className == wxT("sizeritem"))
    {
        if (!node->GetChildren())
        {
            ImportSizerItem(child, node, node);
        }
    }
    else if (className.Find(wxT("page")) != wxNOT_FOUND)
    {
        // Just import the children, below
    }
    else if (child->IsKindOf(CLASSINFO(wbCustomCtrlProxy)))
    {
        wbCustomCtrlProxy* p = wxDynamicCast(child, wbCustomCtrlProxy);
        ImportCustomCtrl(child, node, p->GetDefinition());
    }
    else if (child->IsKindOf(CLASSINFO(wbForeignCtrlProxy)))
    {
        ImportForeignCtrl(child, node);
    }
    
    return true;
}

void wbXRCImporter::ImportBoxSizer(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    if (HasParam(node, wxT("orient")))
    {
        wxString str = GetParamValue(node, wxT("orient"));
        if (str == wxT("wxVERTICAL"))
            proxy->SetPropertyString(wxT("Orientation"), wxT("Vertical"));
        else
            proxy->SetPropertyString(wxT("Orientation"), wxT("Horizontal"));
    }
}

#if wbUSE_STDDIALOGBUTTONSIZER
void wbXRCImporter::ImportStdDialogButtonSizer(wbProxy* proxy, wxXmlNode* node)
{
    wbStdDialogButtonSizerProxy* stdDialogProxy = (wbStdDialogButtonSizerProxy*) proxy;

    ImportSizerItem(proxy, node, node->GetParent());

    wxArrayString standardIds;
    wxArrayInt standardIdValues;
    standardIds.Add(wxT("wxID_OK"));
    standardIdValues.Add(wxID_OK);

    standardIds.Add(wxT("wxID_CANCEL"));
    standardIdValues.Add(wxID_CANCEL);

    standardIds.Add(wxT("wxID_YES"));
    standardIdValues.Add(wxID_YES);

    standardIds.Add(wxT("wxID_NO"));
    standardIdValues.Add(wxID_NO);

    standardIds.Add(wxT("wxID_HELP"));
    standardIdValues.Add(wxID_HELP);

    standardIds.Add(wxT("wxID_APPLY"));
    standardIdValues.Add(wxID_APPLY);

    standardIds.Add(wxT("wxID_SAVE"));
    standardIdValues.Add(wxID_SAVE);

    standardIds.Add(wxT("wxID_CONTEXT_HELP"));
    standardIdValues.Add(wxID_CONTEXT_HELP);

    wxArrayString buttonsFound;
    wxList nodes;

    // Find buttons and check options

    wxXmlNode* node1;
    for (node1 = node->GetChildren(); node1; node1 = node1->GetNext())
    {
        wbProxy* child = NULL;
        bool recurse = TRUE;
        
        if ( node1->GetType() == wxXML_ELEMENT_NODE &&
            node1->GetName() == wxT("object"))
        {
            wxString className(node1->GetAttribute(wxT("class"), wxEmptyString));

            if (className == wxT("button"))
            {
                wxXmlNode* node2 = GetParamNode(node1, wxT("object"));
                if (node2)
                {
                    wxString id = node2->GetAttribute(wxT("name"), wxEmptyString);

                    buttonsFound.Add(id);
                    nodes.Append((wxObject*) node2);
                }
            }
        }
    }

    // TODO: it's a problem importing labels, help etc. because
    // the button hasn't been created yet (not until CreateElement).
    // However, we may be able to create the button proxies now,
    // and create the document objects later.

    // Clear standard buttons
    size_t i;
    for (i = 0; i < standardIds.GetCount(); i++)
    {
        proxy->SetPropertyBool(standardIds[i], false, false);
        stdDialogProxy->DeleteButton(standardIds[i]);

    }

    // Set the buttons we found
    for (i = 0; i < buttonsFound.GetCount(); i++)
    {
        if (standardIds.Index(buttonsFound[i]) != wxNOT_FOUND)
        {
            proxy->SetPropertyBool(buttonsFound[i], true, false);
            wxXmlNode* buttonNode = (wxXmlNode*) nodes[i];
            int idx = standardIds.Index(buttonsFound[i]);
            int id = standardIdValues[idx];

            wbButtonProxy* buttonProxy = stdDialogProxy->CreateButton(buttonsFound[i], id, false /* don't create button */);

            if (buttonProxy && buttonNode)
                ImportButton(buttonProxy, buttonNode);
        }
    }
}

#endif

void wbXRCImporter::ImportGridSizer(wbProxy* proxy, wxXmlNode* node, const wxString& className)
{
    ImportSizerItem(proxy, node, node->GetParent());
    if (HasParam(node, wxT("cols")))
    {
        long value = GetLong(node, wxT("cols"), 0);
        proxy->SetPropertyLong(wxT("Columns"), value);
    }
    if (HasParam(node, wxT("rows")))
    {
        long value = GetLong(node, wxT("rows"), 0);
        proxy->SetPropertyLong(wxT("Rows"), value);
    }
    if (HasParam(node, wxT("vgap")))
    {
        long value = GetLong(node, wxT("vgap"), 0);
        proxy->SetPropertyLong(wxT("RowSpacing"), value);
    }
    if (HasParam(node, wxT("hgap")))
    {
        long value = GetLong(node, wxT("hgap"), 0);
        proxy->SetPropertyLong(wxT("ColumnSpacing"), value);
    }
    if (className == wxT("wxFlexGridSizer") || className == wxT("wxGridBagSizer"))
    {
        if (HasParam(node, wxT("growablecols")))
        {
            wxString str = GetParamValue(node, wxT("growablecols"));
            proxy->SetPropertyString(wxT("GrowableColumns"), str);
        }
        if (HasParam(node, wxT("growablerows")))
        {
            wxString str = GetParamValue(node, wxT("growablerows"));
            proxy->SetPropertyString(wxT("GrowableRows"), str);
        }
        if (HasParam(node, wxT("emptycellsize")))
        {
            wxSize sz = GetSize(node, wxT("emptycellsize"));
            proxy->SetPropertyLong(wxT("Empty cell width"), sz.x);
            proxy->SetPropertyLong(wxT("Empty cell height"), sz.y);
        }
    }
}

void wbXRCImporter::ImportStaticBoxSizer(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    if (HasParam(node, wxT("orient")))
    {
        wxString str = GetParamValue(node, wxT("orient"));
        if (str == wxT("wxVERTICAL"))
            proxy->SetPropertyString(wxT("Orientation"), wxT("Vertical"));
        else
            proxy->SetPropertyString(wxT("Orientation"), wxT("Horizontal"));
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
}

void wbXRCImporter::ImportButton(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);

    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
    if (HasParam(node, wxT("default")))
    {
        bool def = GetBool(node, wxT("default") ) ;
        proxy->SetPropertyBool(wxT("Default"),def ) ;
    }
}

void wbXRCImporter::ImportBitmapButton(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    ImportBitmap(proxy, node, wxT("bitmap"), wxT("Bitmap"));
    ImportBitmap(proxy, node, wxT("selected"), wxT("Bitmap (selected)"));
    ImportBitmap(proxy, node, wxT("focus"), wxT("Bitmap (focused)"));
    ImportBitmap(proxy, node, wxT("disabled"), wxT("Bitmap (disabled)"));
    ImportBitmap(proxy, node, wxT("hover"), wxT("Bitmap (hover)"));
}

void wbXRCImporter::ImportCheckBox(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
    if (HasParam(node, wxT("checked")))
    {
        bool checked = GetBool(node, wxT("checked"));
        proxy->SetPropertyBool(wxT("Initial value"), (bool) checked);
    }
}

void wbXRCImporter::ImportChoice(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (!strings.IsEmpty())
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        int selection = (int) GetLong(node, wxT("selection"));
        wxArrayString strings;
        GetStrings(node, strings);
        if (selection >= 0 && selection < (int) strings.GetCount())
        {
            wxString sel = strings[(size_t) selection];
            if (!sel.IsEmpty())
                proxy->SetPropertyString(wxT("Initial value"), sel);
        }
    }
}

void wbXRCImporter::ImportComboBox(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (!strings.IsEmpty())
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        int selection = (int) GetLong(node, wxT("selection"));
        wxArrayString strings;
        GetStrings(node, strings);
        if (selection >= 0 && selection < (int) strings.GetCount())
        {
            wxString sel = strings[(size_t) selection];
            if (!sel.IsEmpty())
                proxy->SetPropertyString(wxT("Initial value"), sel);
        }
    }
}

void wbXRCImporter::ImportRadioButton(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
    if (HasParam(node, wxT("value")))
    {
        bool checked = GetBool(node, wxT("value"));
        proxy->SetPropertyBool(wxT("Initial value"), (bool) checked);
    }
}

void wbXRCImporter::ImportRadioBox(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);

    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (!strings.IsEmpty())
            proxy->SetPropertyString(wxT("Items"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        long sel = GetLong(node, wxT("selection"));
        proxy->SetPropertyLong(wxT("Initial value"), sel, false);
    }
}

void wbXRCImporter::ImportTextCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    else
    {
        // No style, so default to single-line.
        proxy->SetPropertyBool(wxT("wxTE_MULTILINE"), FALSE);
    }
    if (HasParam(node, wxT("value")))
    {
        wxString str = GetText(node, wxT("value"));
        if (!str.IsEmpty())
            proxy->SetPropertyString(wxT("Initial value"), str);
    }
    if (HasParam(node, wxT("maxlength")))
    {
        long maxLen = GetLong(node, wxT("maxlength"));
        proxy->SetPropertyLong(wxT("Max length"), maxLen);
    }
}

void wbXRCImporter::ImportListBox(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (!strings.IsEmpty())
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        int selection = (int) GetLong(node, wxT("selection"));
        wxArrayString strings;
        GetStrings(node, strings);
        if (selection >= 0 && selection < (int) strings.GetCount())
        {
            wxString sel = strings[(size_t) selection];
            if (!sel.IsEmpty())
                proxy->SetPropertyString(wxT("Initial value"), sel);
        }
    }
}

void wbXRCImporter::ImportSpinButton(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("min")))
    {
        long value = GetLong(node, wxT("min"));
        proxy->SetPropertyLong(wxT("Minimum value"), value);
    }
    if (HasParam(node, wxT("max")))
    {
        long value = GetLong(node, wxT("max"));
        proxy->SetPropertyLong(wxT("Maximum value"), value);
    }
}

void wbXRCImporter::ImportSpinCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("min")))
    {
        long value = GetLong(node, wxT("min"));
        proxy->SetPropertyLong(wxT("Minimum value"), value);
    }
    if (HasParam(node, wxT("max")))
    {
        long value = GetLong(node, wxT("max"));
        proxy->SetPropertyLong(wxT("Maximum value"), value);
    }
}

void wbXRCImporter::ImportSlider(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("min")))
    {
        long value = GetLong(node, wxT("min"));
        proxy->SetPropertyLong(wxT("Minimum value"), value);
    }
    if (HasParam(node, wxT("max")))
    {
        long value = GetLong(node, wxT("max"));
        proxy->SetPropertyLong(wxT("Maximum value"), value);
    }
    // TODO: tickfreq, pagesize, linesize, thumb, tick, selmin, selmax
}

void wbXRCImporter::ImportGauge(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("range")))
    {
        long value = GetLong(node, wxT("range"));
        proxy->SetPropertyLong(wxT("Range"), value);
    }
}

void wbXRCImporter::ImportScrollBar(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("range")))
    {
        long value = GetLong(node, wxT("range"));
        proxy->SetPropertyLong(wxT("Range"), value);
    }
    if (HasParam(node, wxT("thumbsize")))
    {
        long value = GetLong(node, wxT("thumbsize"));
        proxy->SetPropertyLong(wxT("Thumb size"), value);
    }
    if (HasParam(node, wxT("pagesize")))
    {
        long value = GetLong(node, wxT("pagesize"));
        proxy->SetPropertyLong(wxT("Page size"), value);
    }
}

void wbXRCImporter::ImportGrid(wbProxy* proxy, wxXmlNode* node)
{
    // Not yet supported by XRC
}

void wbXRCImporter::ImportHtmlWindow(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("url")))
    {
        wxString str = GetParamValue(node, wxT("url"));
        proxy->SetPropertyString(wxT("URL"), str);
    }
    if (HasParam(node, wxT("htmlcode")))
    {
        wxString str = GetParamValue(node, wxT("htmlcode"));
        proxy->SetPropertyString(wxT("HTML code"), str);
    }
}

void wbXRCImporter::ImportCalendarCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
}

void wbXRCImporter::ImportDatePickerCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
}

void wbXRCImporter::ImportFilePickerCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    
    proxy->SetPropertyString(wxT("Default filename"), GetParamValue(node, wxT("value")));
    proxy->SetPropertyString(wxT("Wildcard"), GetParamValue(node, wxT("wildcard")));
    proxy->SetPropertyString(wxT("Message"), GetParamValue(node, wxT("message")));
}

void wbXRCImporter::ImportDirPickerCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    proxy->SetPropertyString(wxT("Default path"), GetParamValue(node, wxT("value")));
    proxy->SetPropertyString(wxT("Message"), GetParamValue(node, wxT("message")));
}

void wbXRCImporter::ImportColourPickerCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }

    wxString colourStr = GetParamValue(node, wxT("value"));
    if (!colourStr.IsEmpty())
    {
        if (colourStr[0] == wxT('#'))
            colourStr = colourStr.Mid(1);
        proxy->SetPropertyString(wxT("Default colour"), colourStr);
    }
}

void wbXRCImporter::ImportDirCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("filter")))
    {
        wxString str = GetParamValue(node, wxT("filter"));
        proxy->SetPropertyString(wxT("Filter"), str);
    }
    if (HasParam(node, wxT("defaultfolder")))
    {
        wxString str = GetParamValue(node, wxT("defaultfolder"));
        proxy->SetPropertyString(wxT("Default folder"), str);
    }
    if (HasParam(node, wxT("defaultfilter")))
    {
        long defaultFilter = GetLong(node, wxT("defaultfilter"));
        proxy->SetPropertyLong(wxT("Default filter"), defaultFilter);
    }
}

void wbXRCImporter::ImportStaticText(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
}

void wbXRCImporter::ImportStaticBitmap(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    ImportBitmap(proxy, node, wxT("bitmap"), wxT("Bitmap"));
}

void wbXRCImporter::ImportStaticLine(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
}

void wbXRCImporter::ImportStaticBox(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
}

void wbXRCImporter::ImportPanel(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    else
    {
        // If no style, the default is to have no sunken border.
        proxy->SetPropertyBool(wxT("wxSUNKEN_BORDER"), FALSE);
    }
}

void wbXRCImporter::ImportScrolledWindow(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);

        wxSize sz = GetSize(node, wxT("scrollrate"));
        if (sz != wxDefaultSize)
        {
            proxy->SetPropertyLong(wxT("PPU X"), sz.x);
            proxy->SetPropertyLong(wxT("PPU Y"), sz.y);
        }
    }
}

void wbXRCImporter::ImportSplitterWindow(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("orientation")))
    {
        wxString str = GetParamValue(node, wxT("orientation"));
        if (str == wxT("horizontal"))
            proxy->SetPropertyString(wxT("Orientation"), wxT("Horizontal"));
        else
            proxy->SetPropertyString(wxT("Orientation"), wxT("Vertical"));
    }
    if (HasParam(node, wxT("sashpos")))
    {
        long sashPos = GetLong(node, wxT("sashpos"));
        proxy->SetPropertyLong(wxT("Sash position"), sashPos);
    }
    if (HasParam(node, wxT("minsize")))
    {
        long minSize = GetLong(node, wxT("minsize"));
        proxy->SetPropertyLong(wxT("Minimum pane size"), minSize);
    }
    if (HasParam(node, wxT("gravity")))
    {
        float gravity = GetFloat(node, wxT("gravity"));
        proxy->SetPropertyDouble(wxT("Gravity"), gravity);
    }
}

void wbXRCImporter::ImportNotebook(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("usenotebooksizer")))
    {
        bool useSizer = GetBool(node, wxT("usenotebooksizer"));
        proxy->SetPropertyBool(wxT("Notebook sizer"), (bool) useSizer);
    }
}

void wbXRCImporter::ImportCheckListBox(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
    if (HasParam(node, wxT("content")))
    {
        // TODO: also get "checked" bool property
        wxString strings;
        GetStrings(node, strings);
        if (!strings.IsEmpty())
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
}

void wbXRCImporter::ImportTreeCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
}

void wbXRCImporter::ImportListCtrl(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
}

void wbXRCImporter::ImportForeignCtrl(wbProxy* proxy, wxXmlNode* node)
{
    wxString className(node->GetAttribute(wxT("class"), wxEmptyString));

    // wxLogError(wxT("%s not supported."), className.c_str());

    proxy->SetPropertyString(wxT("Class"), className, false);
    proxy->SetPropertyBool(wxT("Create in situ"), (bool) false, false);

    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }
}

void wbXRCImporter::ImportCustomCtrl(wbProxy* proxy, wxXmlNode* node, wbCustomControlDefinition* def)
{
    wxString className(node->GetAttribute(wxT("class"), wxEmptyString));

    wbCustomCtrlProxy* p = wxDynamicCast(proxy, wbCustomCtrlProxy);
    if (p && (p->GetImplementingProxy() != p))
    {
        ImportChild(className, p->GetImplementingProxy(), node);
    }

    proxy->SetPropertyString(wxT("Class"), className, false);
    proxy->SetPropertyBool(wxT("Create in situ"), (bool) false, false);

    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    //if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
        
        wxString styleExString = GetParamValue(node, wxT("exstyle"));
        ImportStyle(proxy, styleExString, true);
    }

    int propCount = def->GetProperties().GetCount();
    int i;
    for (i = 0; i < propCount; i++)
    {
        wbCustomControlProperty* prop = def->GetProperties().GetProperty(i);
        wxString xrcTag = prop->m_xrcTag;
        wxString propName = prop->m_name;
        if (xrcTag.IsEmpty())
        {
            xrcTag = prop->m_name;
            xrcTag.MakeLower();
        }
        if (HasParam(node, xrcTag))
        {
            if (prop->m_type == wxT("wxString"))
            {
                proxy->SetPropertyString(propName, GetParamValue(node, xrcTag), false);
            }
            else if (prop->m_type == wxT("bool"))
            {
                proxy->SetPropertyBool(propName, GetBool(node, xrcTag), false);
            }
            else if (prop->m_type == wxT("int") || prop->m_type == wxT("long"))
            {
                proxy->SetPropertyLong(propName, GetLong(node, xrcTag), false);
            }
            else if (prop->m_type == wxT("float") || prop->m_type == wxT("double"))
            {
                double value = 0.0;
                wxString v = GetParamValue(node, xrcTag);
                value = DataUtilities::LocaleIndependentStringToDouble(v);
                proxy->SetPropertyDouble(propName, value, false);
            }
        }
    }
}

bool wbXRCImporter::ImportWizard(wbProxy* proxy, wxXmlNode* node)
{
    if (!ImportDialogProperties(proxy, node))
        return false;

    ImportBitmap(proxy, node, wxT("bitmap"), wxT("Bitmap"));
    return true;
}

void wbXRCImporter::ImportWizardPage(wbProxy* proxy, wxXmlNode* node, const wxString& className)
{
    ImportPanel(proxy, node);

#if 0
    if (className == wxT("wxWizardPageSimple"))
    {
        proxy->SetPropertyString(wxT("Class"), className);
        proxy->SetPropertyString(wxT("Window kind"), className);
    }
    else if (className == wxT("wxWizardPage"))
    {
    }
#endif

    ImportBitmap(proxy, node, wxT("bitmap"), wxT("Bitmap"));
}

void wbXRCImporter::ImportMenu(wbProxy* proxy, wxXmlNode* node)
{
    wxString name = node->GetAttribute(wxT("name"), wxT(""));
    proxy->SetPropertyString(wxT("Id name"), name);
    ImportIdValue(proxy, node);

    if (HasParam(node, wxT("label")))
    {
        proxy->SetPropertyString(wxT("Label"), GetParamValue(node, wxT("label")));
    }
}

void wbXRCImporter::ImportMenuBar(wbProxy* proxy, wxXmlNode* node)
{
    wxString name = node->GetAttribute(wxT("name"), wxT(""));
    proxy->SetPropertyString(wxT("Id name"), name);
    ImportIdValue(proxy, node);
}

void wbXRCImporter::ImportMenuItem(wbProxy* proxy, wxXmlNode* node)
{
    wxString name = node->GetAttribute(wxT("name"), wxT(""));
    proxy->SetPropertyString(wxT("Id name"), name);
    ImportIdValue(proxy, node);

    if (HasParam(node, wxT("label")))
    {
        proxy->SetPropertyString(wxT("Label"), GetParamValue(node, wxT("label")));
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
    if (HasParam(node, wxT("help")))
    {
        proxy->SetPropertyString(wxT("Help"), GetParamValue(node, wxT("help")));
    }
    if (HasParam(node, wxT("checkable")) && GetBool(node, wxT("checkable")))
    {
        proxy->SetPropertyString(wxT("Kind"), wxT("Check"));
    }
    if (HasParam(node, wxT("radio")) && GetBool(node, wxT("radio")))
    {
        proxy->SetPropertyString(wxT("Kind"), wxT("Radio"));
    }
    if (HasParam(node, wxT("checked")) && GetBool(node, wxT("checked")))
    {
        proxy->SetPropertyBool(wxT("Checked"), true);
    }
    if (HasParam(node, wxT("enabled")) && !GetBool(node, wxT("enabled")))
    {
        proxy->SetPropertyBool(wxT("Enabled"), false);
    }
    // TODO: bitmap, bitmap2
}

void wbXRCImporter::ImportToolBar(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);

    if (HasParam(node, wxT("separation")))
    {
        long separation = GetLong(node, wxT("separation"));
        proxy->SetPropertyLong(wxT("Tool separation"), separation);
    }

    if (HasParam(node, wxT("packing")))
    {
        long toolPacking = GetLong(node, wxT("packing"));
        proxy->SetPropertyLong(wxT("packing"), toolPacking);
    }

    if (HasParam(node, wxT("margins")))
    {
        wxSize margins = GetSize(node, wxT("margins"));
        proxy->SetPropertyLong(wxT("Margin width"), (long) margins.x);
        proxy->SetPropertyLong(wxT("Margin height"), (long) margins.y);
    }

    if (HasParam(node, wxT("bitmapsize")))
    {
        wxSize bitmapSize = GetSize(node, wxT("bitmapsize"));
        proxy->SetPropertyLong(wxT("Bitmap width"), (long) bitmapSize.x);
        proxy->SetPropertyLong(wxT("Bitmap height"), (long) bitmapSize.y);
    }
#if 0
    // TODO
    if (HasParam(node, wxT("dontattachtoframe")))
    {
        bool dontAttach = GetBool(node, wxT("dontattachtoframe"));
    }
#endif
}

void wbXRCImporter::ImportToolBarButton(wbProxy* proxy, wxXmlNode* node)
{
    ImportName(proxy, node);
    ImportBitmap(proxy, node, wxT("bitmap"), wxT("Bitmap"));
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    else
        proxy->SetPropertyString(wxT("Label"), wxEmptyString);
    if (HasParam(node, wxT("tooltip")))
    {
        wxString str = GetText(node, wxT("tooltip"));
        proxy->SetPropertyString(wxT("Tooltip"), str);
    }
    if (HasParam(node, wxT("longhelp")))
    {
        wxString str = GetText(node, wxT("longhelp"));
        proxy->SetPropertyString(wxT("Help text"), str);
    }
    if (HasParam(node, wxT("toggle")))
    {
        bool boolVal = GetBool(node, wxT("toggle"));
        if (boolVal)
            proxy->SetPropertyString(wxT("Kind"), wxT("Check"));
    }
    if (HasParam(node, wxT("radio")))
    {
        bool boolVal = GetBool(node, wxT("radio"));
        if (boolVal)
            proxy->SetPropertyString(wxT("Kind"), wxT("Radio"));
    }
    if (HasParam(node, wxT("enabled")))
    {
        bool boolVal = GetBool(node, wxT("enabled"));
        proxy->SetPropertyBool(wxT("Enabled"), boolVal);
    }
}

void wbXRCImporter::ImportStatusBar(wbProxy* proxy, wxXmlNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);

    int count = 1;
    if (HasParam(node, wxT("fields")))
    {
        count = GetLong(node, wxT("fields"));
    }
    proxy->SetPropertyLong(wxT("Field count"), count, false);
    
    if (HasParam(node, wxT("widths")))
    {
        wxString widths = GetText(node, wxT("widths"));
        if (!widths.IsEmpty())
            proxy->SetPropertyString(wxT("Field widths"), widths, false);
    }

    // TODO: styles for individual panes (not yet supported in DB)

}

void wbXRCImporter::ImportSizerItem(wbProxy* proxy, wxXmlNode* node, wxXmlNode* parentNode)
{
    // Look for size/position properties in this node
    if (node)
    {
        // TODO: dialog units conversion for size and position
        
        if (HasParam(node, wxT("size")))
        {
            wxSize size = GetSize(node, wxT("size"));
            proxy->SetPropertyLong(wxT("Width"), size.x, false);
            proxy->SetPropertyLong(wxT("Height"), size.y, false);
        }
        else
        {
            proxy->SetPropertyLong(wxT("Width"), -1);
            proxy->SetPropertyLong(wxT("Height"), -1);
        }
        if (HasParam(node, wxT("pos")))
        {
            wxPoint pos = GetPosition(node, wxT("pos"));
            proxy->SetPropertyLong(wxT("X"), pos.x);
            proxy->SetPropertyLong(wxT("Y"), pos.y);
#if 0
            // We don't normally have x, y properties so
            // we'll need to add the full information
            proxy->GetProperties().AddProperty(
                new wbProperty(
                wxT("The X position."),
                wxVariant((long) pos.x, wxT("X")),
                wxT("") // editor
                ), wxT("Height")); // add after Height
            proxy->GetProperties().AddProperty(
                new wbProperty(
                wxT("The Y position."),
                wxVariant((long) pos.y, wxT("Y")),
                wxT("") // editor
                ), wxT("X")); // add after X
#endif
        }
    }
    
    // Look for sizer item properties in the parent node
    if (parentNode)
    {
        wxString dummy;
        if (parentNode->GetType() == wxXML_ELEMENT_NODE &&
            parentNode->GetName() == wxT("object") &&
            parentNode->GetAttribute(wxT("class"), &dummy) &&
                (dummy == wxT("sizeritem") || dummy == wxT("spacer")))
        {
            // Even if flags are empty, call ImportSizerFlags to reset
            // the values to the proper defaults (as opposed to DB defaults)
            // if (HasParam(parentNode, wxT("flag")))
            {
                wxString flags = GetParamValue(parentNode, wxT("flag"));
                ImportSizerFlags(proxy, flags);
            }
            if (HasParam(parentNode, wxT("border")))
            {
                long border = GetLong(parentNode, wxT("border"), 0);
                proxy->SetPropertyLong(wxT("Border"), border);
            }
            else
                proxy->SetPropertyLong(wxT("Border"), 0);

            if (HasParam(parentNode, wxT("option")))
            {
                long option = GetLong(parentNode, wxT("option"));
                proxy->SetPropertyLong(wxT("Stretch factor"), option);
            }

            {
                stPropertyCategory category(wxT("Size"));
                if (HasParam(parentNode, wxT("cellpos")))
                {
                    wxPoint pos = GetPosition(parentNode, wxT("cellpos"));
                    proxy->SetPropertyLong(wxT("Grid x"), pos.y);
                    proxy->SetPropertyLong(wxT("Grid y"), pos.x);
                }
                if (HasParam(parentNode, wxT("cellspan")))
                {
                    wxSize sz = GetSize(parentNode, wxT("cellspan"));
                    proxy->SetPropertyLong(wxT("Span x"), sz.y);
                    proxy->SetPropertyLong(wxT("Span y"), sz.x);
                }
            }
        }
        
        // See if the parent parentNode is a notebookpage, and
        // find the tab label if so.
        
        if (parentNode->GetType() == wxXML_ELEMENT_NODE &&
            parentNode->GetName() == wxT("object") &&
            parentNode->GetAttribute(wxT("class"), &dummy) && dummy.Find(wxT("page")) != wxNOT_FOUND)
        {
            if (HasParam(parentNode, wxT("label")))
            {
                wbBookCtrlProxy* notebookProxy = wxDynamicCast(proxy->GetParent(), wbBookCtrlProxy);
                if (notebookProxy)
                {
                    notebookProxy->AddTabLabelProperty(proxy);
                    wxString label = GetParamValue(parentNode, wxT("label"));
                    proxy->SetPropertyString(wxT("Tab label"), label);
                }
                wbPropertySheetDialogProxy* propertySheetDialogProxy = wxDynamicCast(proxy->GetParent(), wbPropertySheetDialogProxy);
                if (propertySheetDialogProxy)
                {
                    propertySheetDialogProxy->AddTabLabelProperty(proxy);
                    wxString label = GetParamValue(parentNode, wxT("label"));
                    proxy->SetPropertyString(wxT("Tab label"), label);
                }
                wbTreebookProxy* treebookProxy = wxDynamicCast(proxy->GetParent(), wbTreebookProxy);
                if (treebookProxy)
                {
                    proxy->SetPropertyLong(wxT("Tab level"), GetLong(parentNode, wxT("depth"), 0));
                }
            }
        }
    }
}

void wbXRCImporter::ImportIdValue(wbProxy* proxy, wxXmlNode* node)
{
    if (proxy->HasProperty(wxT("Id value")))
    {
        if ( HasParam( node , wxT("id") ) )
        {
            proxy->SetPropertyLong(wxT("Id value"), GetLong(node, wxT("id")), false);
            wbDialogModuleClientData* clientData = proxy->GetClientData();
            if (clientData)
                clientData->m_xrcGenerateIdTags = true;
        }
        else if ( HasParam( node , wxT("ID") ) )
        {
            proxy->SetPropertyLong(wxT("Id value"), GetLong(node, wxT("ID")), false);
            wbDialogModuleClientData* clientData = proxy->GetClientData();
            if (clientData)
                clientData->m_xrcGenerateIdTags = true;
        }
        else if (proxy->HasProperty(wxT("Id value")))
            proxy->SetPropertyLong(wxT("Id value"), 0, false);
        
        if (proxy->GetPropertyLong(wxT("Id value")) == 0)
            proxy->AllocateNewWindowId();
    }
}    

void wbXRCImporter::ImportName(wbProxy* proxy, wxXmlNode* node)
{
    wxString name = node->GetAttribute(wxT("name"), wxT(""));
    wxString subclass = node->GetAttribute(wxT("subclass"), wxT(""));
    if (!name.IsEmpty())
        proxy->SetPropertyString(wxT("Id name"), name);
    if (!subclass.IsEmpty())
        proxy->SetPropertyString(wxT("Class"), subclass);

    ImportIdValue(proxy, node);

    if ( HasParam( node , wxT("hidden") ) )
        proxy->SetPropertyBool(wxT("Hidden") , GetBool(node, wxT("hidden") ) );
    if ( HasParam( node , wxT("enabled") ) )
        proxy->SetPropertyBool(wxT("Enabled") , GetBool(node, wxT("enabled") ) );
    if ( HasParam( node , wxT("fg") ) )
    {
        wxString color = GetParamValue(node, wxT("fg") ) ;
        if (color[0] == wxT('#'))
            color = color.Mid(1);
        proxy->SetPropertyString(wxT("Foreground colour") , color) ;
    }
    if ( HasParam( node , wxT("bg") ) )
    {
        wxString color = GetParamValue(node, wxT("bg") ) ;
        if (color[0] == wxT('#'))
            color = color.Mid(1);
        proxy->SetPropertyString(wxT("Background colour") , color) ;
    }

    if (HasParam(node, wxT("font")))
    {
        wxString fontSpec = GetFontDB(node, wxT("font"));
        if (!fontSpec.IsEmpty())
        {
            proxy->SetPropertyString(wxT("Font"), fontSpec, false);
        }
    }

    if (HasParam(node, wxT("help")))
    {
        //wxString helpText = GetParamValue(node, wxT("help") ) ;
        wxString helpText = GetText(node, wxT("help")) ;
        if (!helpText.IsEmpty())
            proxy->SetPropertyString(wxT("Help text"), helpText);
    }
    if (HasParam(node, wxT("tooltip")))
    {
        // Must use GetText because we do underscore conversions
        //wxString helpText = GetParamValue(node, wxT("tooltip") ) ;
        wxString helpText = GetText(node, wxT("tooltip")) ;
        if (!helpText.IsEmpty())
            proxy->SetPropertyString(wxT("Tooltip text"), helpText);
    }
}

/// UTILITIES

bool wbXRCImporter::HasParam(wxXmlNode *node, const wxString& param)
{
    return (GetParamNode(node, param) != NULL);
}


wxString wbXRCImporter::GetText(wxXmlNode *node, const wxString& param, bool translate)
{
    wxString str1(GetParamValue(node, param));
    wxString str2;
    const wxChar *dt;
    wxChar amp_char;
    
    amp_char = wxT('_');
    
    for (dt = str1.c_str(); *dt; dt++)
    {
        // Remap amp_char to &, map double amp_char to amp_char (for things
        // like "&File..." -- this is illegal in XML, so we use "_File..."):
        if (*dt == amp_char)
        {
            if ( *(++dt) == amp_char )
                str2 << amp_char;
            else
                str2 << wxT('&') << *dt;
        }
        // Remap \n to CR, \r to LF, \t to TAB:
        else if (*dt == wxT('\\'))
            switch (*(++dt))
        {
                case wxT('n') : str2 << wxT('\n'); break;
                case wxT('t') : str2 << wxT('\t'); break;
                case wxT('r') : str2 << wxT('\r'); break;
                default       : str2 << wxT('\\') << *dt; break;
        }
        else str2 << *dt;
    }
    
    return str2;
}

long wbXRCImporter::GetLong(wxXmlNode *node, const wxString& param, long defaultv)
{
    long value;
    wxString str1 = GetParamValue(node, param);
    
    if (!str1.ToLong(&value))
        value = defaultv;
    
    return value;
}

float wbXRCImporter::GetFloat(wxXmlNode *node, const wxString& param, float defaultv)
{
    double value;
    wxString str1 = GetParamValue(node, param);
    if (str1.IsEmpty())
        return defaultv;

    // strings in XRC always use C locale but wxString::ToDouble() uses the
    // current one, so transform the string to it supposing that the only
    // difference between them is the decimal separator
    str1.Replace(wxT("."), wxLocale::GetInfo(wxLOCALE_DECIMAL_POINT,
                                            wxLOCALE_CAT_NUMBER));

    if (!str1.ToDouble(&value))
        value = defaultv;
    
    return (float) value;
}


int wbXRCImporter::GetID(wxXmlNode *node)
{
    return wxXmlResource::GetXRCID(GetName(node));
}

wxString wbXRCImporter::GetName(wxXmlNode *node)
{
    return node->GetAttribute(wxT("name"), wxT("-1"));
}

bool wbXRCImporter::GetBool(wxXmlNode *node, const wxString& param, bool defaultv)
{
    wxString v = GetParamValue(node, param);
    v.MakeLower();
    if (!v) return defaultv;
    else return (v == wxT("1"));
}

wxColour wbXRCImporter::GetColour(wxXmlNode *node, const wxString& param)
{
    wxString v = GetParamValue(node, param);
    unsigned long tmp = 0;
    
    if (v.Length() != 7 || v[0u] != wxT('#') ||
        wxSscanf(v.c_str(), wxT("#%lX"), &tmp) != 1)
    {
        wxLogError(_("XRC resource: Incorrect colour specification '%s' for property '%s'."),
            v.c_str(), param.c_str());
        return wxNullColour;
    }
    
    return wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
        (unsigned char) ((tmp & 0x00FF00) >> 8),
        (unsigned char) ((tmp & 0x0000FF)));
}

bool wbXRCImporter::ImportBitmap(wbProxy* proxy, wxXmlNode *node, const wxString& param, const wxString& property)
{
    if (HasParam(node, param))
    {
        wbDialogModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        if (!module)
            return FALSE;

        wxString str = GetParamValue(node, param);
        if (!str.IsEmpty())
        {
            wxString filename = GetXRCPath() + wxFILE_SEP_PATH + str;
            if (wxFileExists(filename))
            {
                pmImageNoteDocument* imageDoc = module->ImportImage(filename, GetRootDoc()->GetProject());
                if (imageDoc)
                    str = imageDoc->GetFilename();

                proxy->SetPropertyString(property, str);
                return TRUE;
            }
            else
            {
                proxy->SetPropertyString(property, str);
            }
        }
        // Try art
        wxXmlNode *bmpNode = GetParamNode(node, param);
        if ( bmpNode )
        {
            const wxArtClient artClient = wxART_OTHER;
            wxSize size = wxDefaultSize;

            wxString sid = bmpNode->GetAttribute(wxT("stock_id"), wxEmptyString);
            if ( !sid.empty() )
            {
                wxString scl = bmpNode->GetAttribute(wxT("stock_client"), artClient);
                wxBitmap stockArt =
                    wxArtProvider::GetBitmap(wxART_MAKE_ART_ID_FROM_STR(sid),
                    wxART_MAKE_CLIENT_ID_FROM_STR(scl),
                    size);
                if ( stockArt.Ok() )
                {
                    // Save as a PNG
                    if (!str.IsEmpty())
                    {
                        FileUtilities::StripExtension(str);
                    }
                    else
                    {
                        str = wxT("stockbitmap");
                    }
                    str += wxT(".png");

                    wxString filename = wbCreateTempFileName(wxT("png"));
                    if (wxFileExists(filename))
                        wxRemoveFile(filename);

                    filename = wxPathOnly(filename);
                    filename = filename + wxFILE_SEP_PATH + str;
                    if (stockArt.SaveFile(filename, wxBITMAP_TYPE_PNG) &&
                        wxFileExists(filename))
                    {
                        pmImageNoteDocument* imageDoc = module->ImportImage(filename, GetRootDoc()->GetProject());
                        if (imageDoc)
                            str = imageDoc->GetFilename();
                        
                        proxy->SetPropertyString(property, str);
                        wxRemoveFile(filename);
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

wxBitmap wbXRCImporter::GetBitmap(wxXmlNode *node, const wxString& param,
                                  const wxArtClient& defaultArtClient,
                                  wxSize size)
{
    /* If the bitmap is specified as stock item, query wxArtProvider for it: */
    wxXmlNode *bmpNode = GetParamNode(node, param);
    if ( bmpNode )
    {
        wxString sid = bmpNode->GetAttribute(wxT("stock_id"), wxEmptyString);
        if ( !sid.empty() )
        {
            wxString scl = bmpNode->GetAttribute(wxT("stock_client"), defaultArtClient);
            wxBitmap stockArt =
                wxArtProvider::GetBitmap(wxART_MAKE_ART_ID_FROM_STR(sid),
                wxART_MAKE_CLIENT_ID_FROM_STR(scl),
                size);
            if ( stockArt.Ok() )
                return stockArt;
        }
    }
    
    /* ...or load the bitmap from file: */
    wxString name = GetParamValue(node, param);
    if (name.IsEmpty()) return wxNullBitmap;

#if 0 // wxUSE_FILESYSTEM
    wxFSFile *fsfile = GetCurFileSystem().OpenFile(name);
    if (fsfile == NULL)
    {
        wxLogError(_("XRC resource: Cannot create bitmap from '%s'."),
            name.c_str());
        return wxNullBitmap;
    }
    wxImage img(*(fsfile->GetStream()));
    delete fsfile;
#else

    wxString bitmapFilename = GetXRCPath() + wxFILE_SEP_PATH + name;
    wxImage img;
    img.LoadFile(bitmapFilename);

#endif
    
    if (!img.Ok())
    {
        wxLogError(_("XRC resource: Cannot create bitmap from '%s'."), param.c_str());
        return wxNullBitmap;
    }
    if (!(size == wxDefaultSize)) img.Rescale(size.x, size.y);
    return wxBitmap(img);
    
}

wxIcon wbXRCImporter::GetIcon(wxXmlNode *node, const wxString& param,
                              const wxArtClient& defaultArtClient,
                              wxSize size)
{
    wxIcon icon;
    icon.CopyFromBitmap(GetBitmap(node, param, defaultArtClient, size));
    return icon;
}



wxXmlNode *wbXRCImporter::GetParamNode(wxXmlNode *node, const wxString& param)
{
    wxXmlNode *n = node->GetChildren();
    
    while (n)
    {
        if (n->GetType() == wxXML_ELEMENT_NODE && n->GetName() == param)
            return n;
        n = n->GetNext();
    }
    return NULL;
}


wxString wbXRCImporter::GetNodeContent(wxXmlNode *node)
{
    wxXmlNode *n = node;
    if (n == NULL) return wxEmptyString;
    n = n->GetChildren();
    
    while (n)
    {
        if (n->GetType() == wxXML_TEXT_NODE ||
            n->GetType() == wxXML_CDATA_SECTION_NODE)
            return n->GetContent();
        n = n->GetNext();
    }
    return wxEmptyString;
}

wxString wbXRCImporter::GetParamValue(wxXmlNode *node, const wxString& param)
{
    if (param.IsEmpty())
        return GetNodeContent(node);
    else
        return GetNodeContent(GetParamNode(node, param));
}

wxSize wbXRCImporter::GetSize(wxXmlNode *node, const wxString& param)
{
    wxString s = GetParamValue(node, param);
    if (s.IsEmpty()) s = wxT("-1,-1");
    bool isDlg;
    long sx, sy;
    
    isDlg = s[s.Length()-1] == wxT('d');
    if (isDlg) s.RemoveLast();
    
    if (!s.BeforeFirst(wxT(',')).ToLong(&sx) ||
        !s.AfterLast(wxT(',')).ToLong(&sy))
    {
        wxLogError(_("Cannot parse coordinates from '%s'."), s.c_str());
        return wxDefaultSize;
    }
    
    // Only do conversion to pixels if we're
    // not using dialog units throughout.
    if (isDlg && !UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return wxDLG_UNIT(GetWindowForDialogUnits(), wxSize(sx, sy));
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return wxSize(sx, sy);
        }
    }
    else if (!isDlg && UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return GetWindowForDialogUnits()->ConvertPixelsToDialog(wxSize(sx, sy));
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return wxSize(sx, sy);
        }
    }
    else
        return wxSize(sx, sy);
}

wxPoint wbXRCImporter::GetPosition(wxXmlNode *node, const wxString& param)
{
    wxSize sz = GetSize(node, param);
    return wxPoint(sz.x, sz.y);
}



wxCoord wbXRCImporter::GetDimension(wxXmlNode *node, const wxString& param, wxCoord defaultv)
{
    wxString s = GetParamValue(node, param);
    if (s.IsEmpty()) return defaultv;
    bool is_dlg;
    long sx;
    
    is_dlg = s[s.Length()-1] == wxT('d');
    if (is_dlg) s.RemoveLast();
    
    if (!s.ToLong(&sx))
    {
        wxLogError(_("Cannot parse dimension from '%s'."), s.c_str());
        return defaultv;
    }
    
    // Only do conversion to pixels if we're
    // not using dialog units throughout.
    if (is_dlg && !UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return wxDLG_UNIT(GetWindowForDialogUnits(), wxSize(sx, 0)).x;
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return defaultv;
        }
    }
    else if (!is_dlg && UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return GetWindowForDialogUnits()->ConvertPixelsToDialog(wxSize(sx, 0)).x;
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return defaultv;
        }
    }
    else
        return sx;
}

wxFont wbXRCImporter::GetFont(wxXmlNode *node, const wxString& param)
{
    wxXmlNode *font_node = GetParamNode(node, param);
    if (font_node == NULL)
    {
        wxLogError(_("Cannot find font node '%s'."), param.c_str());
        return wxNullFont;
    }
    
    long size = GetLong(font_node, wxT("size"), 12);
    
    wxString style = GetParamValue(font_node, wxT("style"));
    wxString weight = GetParamValue(font_node, wxT("weight"));
    int istyle = wxFONTSTYLE_NORMAL, iweight = wxFONTWEIGHT_NORMAL;
    if (style == wxT("italic")) istyle = wxFONTSTYLE_ITALIC;
    else if (style == wxT("slant")) istyle = wxFONTSTYLE_SLANT;
    if (weight == wxT("bold")) iweight = wxFONTWEIGHT_BOLD;
    else if (weight == wxT("light")) iweight = wxFONTWEIGHT_LIGHT;
    
    wxString family = GetParamValue(font_node, wxT("family"));
    int ifamily = wxFONTFAMILY_DEFAULT;
    if (family == wxT("decorative")) ifamily = wxFONTFAMILY_DECORATIVE;
    else if (family == wxT("roman")) ifamily = wxFONTFAMILY_ROMAN;
    else if (family == wxT("script")) ifamily = wxFONTFAMILY_SCRIPT;
    else if (family == wxT("swiss")) ifamily = wxFONTFAMILY_SWISS;
    else if (family == wxT("modern")) ifamily = wxFONTFAMILY_MODERN;
    
    bool underlined = GetBool(font_node, wxT("underlined"), FALSE);
    
    wxString encoding = GetParamValue(font_node, wxT("encoding"));
    wxFontMapper mapper;
    wxFontEncoding enc = wxFONTENCODING_DEFAULT;
    if (!encoding.IsEmpty())
        enc = mapper.CharsetToEncoding(encoding);
    if (enc == wxFONTENCODING_SYSTEM)
        enc = wxFONTENCODING_DEFAULT;
    
    wxString faces = GetParamValue(font_node, wxT("face"));
    wxString facename = wxEmptyString;
    wxFontEnumerator enu;
    enu.EnumerateFacenames();
    wxStringTokenizer tk(faces, wxT(","));
    while (tk.HasMoreTokens())
    {
#if wxCHECK_VERSION(2,7,0)
        int index = enu.GetFacenames().Index(tk.GetNextToken(), FALSE);
        if (index != wxNOT_FOUND)
        {
            facename = enu.GetFacenames()[index];
            break;
        }
#else
        int index = enu.GetFacenames()->Index(tk.GetNextToken(), FALSE);
        if (index != wxNOT_FOUND)
        {
            facename = (*enu.GetFacenames())[index];
            break;
        }
#endif
    }
    
    wxFont font(size, (wxFontFamily) ifamily, (wxFontStyle) istyle, (wxFontWeight) iweight, underlined, facename, enc);
    return font;
}

// Gets a font and translates to DialogBlocks comma-delimited string format.
wxString wbXRCImporter::GetFontDB(wxXmlNode *node, const wxString& param)
{
    wxXmlNode *font_node = GetParamNode(node, param);
    if (font_node == NULL)
    {
        wxLogError(_("Cannot find font node '%s'."), param.c_str());
        return wxEmptyString;
    }

    long size = GetLong(font_node, wxT("size"), -1);
    
    wxString style = GetParamValue(font_node, wxT("style"));
    wxString weight = GetParamValue(font_node, wxT("weight"));
    wxString istyle = wxT("wxNORMAL"), iweight = wxT("wxNORMAL");
    if (style == wxT("italic")) istyle = wxT("wxITALIC");
    else if (style == wxT("slant")) istyle = wxT("wxSLANT");
    if (weight == wxT("bold")) iweight = wxT("wxBOLD");
    else if (weight == wxT("light")) iweight = wxT("wxLIGHT");
    
    wxString family = GetParamValue(font_node, wxT("family"));
    wxString ifamily = wxT("wxDEFAULT");
    if (family == wxT("decorative")) ifamily = wxT("wxDECORATIVE");
    else if (family == wxT("roman")) ifamily = wxT("wxROMAN");
    else if (family == wxT("script")) ifamily = wxT("wxSCRIPT");
    else if (family == wxT("swiss")) ifamily = wxT("wxSWISS");
    else if (family == wxT("modern")) ifamily = wxT("wxMODERN");
    
    bool underlined = GetBool(font_node, wxT("underlined"), FALSE);
/*    
    wxString encoding = GetParamValue(font_node, wxT("encoding"));
    wxFontMapper mapper;
    wxFontEncoding enc = wxFONTENCODING_DEFAULT;
    if (!encoding.IsEmpty())
        enc = mapper.CharsetToEncoding(encoding);
    if (enc == wxFONTENCODING_SYSTEM)
        enc = wxFONTENCODING_DEFAULT;
*/
    
    // Only one facename allowed in DB
    wxString faces = GetParamValue(font_node, wxT("face"));
    wxString facename = wxEmptyString;
    wxFontEnumerator enu;
    enu.EnumerateFacenames();
    wxStringTokenizer tk(faces, wxT(","));
    while (tk.HasMoreTokens())
    {
#if wxCHECK_VERSION(2,7,0)
        int index = enu.GetFacenames().Index(tk.GetNextToken(), FALSE);
        if (index != wxNOT_FOUND)
        {
            facename = enu.GetFacenames()[index];
            break;
        }
#else
        int index = enu.GetFacenames()->Index(tk.GetNextToken(), FALSE);
        if (index != wxNOT_FOUND)
        {
            facename = (*enu.GetFacenames())[index];
            break;
        }
#endif
    }

    float relativeSize = GetFloat(font_node, wxT("relativesize"), 0.0);
    wxString fontSpec;
    if (relativeSize != 0.0)
    {
        wxString relativeSizeStr(wxString::Format(wxT("%.2f"), relativeSize));
        relativeSizeStr.Replace(wxT(","), wxT(".")); // in case we're in German locale
        fontSpec.Printf(wxT("*%s, %s, %s, %s, %s"), relativeSizeStr.c_str(), (const wxChar*) ifamily,
        (const wxChar*) istyle, (const wxChar*) iweight, underlined ? wxT("true") : wxT("false"));
    }
    else
    {
        fontSpec.Printf(wxT("%d, %s, %s, %s, %s"), size, (const wxChar*) ifamily,
        (const wxChar*) istyle, (const wxChar*) iweight, underlined ? wxT("true") : wxT("false"));
    }

    if (!facename.IsEmpty())
        fontSpec << wxT(", ") << facename;

    wxString sysFont = GetParamValue(font_node, wxT("sysfont"));
    if (!sysFont.IsEmpty())
        fontSpec = sysFont + wxT(":") + fontSpec;
    
    return fontSpec;
}


// Gets an array of strings from e.g. <content><item>...</item></content>
bool wbXRCImporter::GetStrings(wxXmlNode* node, wxArrayString& strings, const wxString& contentName,
                               const wxString& itemName)
{
    wxXmlNode* contentNode = GetParamNode(node, contentName);
    if (contentNode)
    {
        wxXmlNode *n = contentNode->GetChildren();
        
        while (n)
        {
            if (n->GetType() == wxXML_ELEMENT_NODE && n->GetName() == itemName)
            {
                wxString str = GetNodeContent(n);
                if (!str.IsEmpty())
                    strings.Add(str);
            }
            n = n->GetNext();
        }
        return TRUE;
    }
    else
        return FALSE;
}

// Gets an array of strings from e.g. <content><item>...</item></content>
// and puts them into a string, e.g. "Thing|One|Two".
bool wbXRCImporter::GetStrings(wxXmlNode* node, wxString& strings, const wxString& contentName,
                               const wxString& itemName)
{
    wxArrayString arr;
    if (GetStrings(node, arr, contentName, itemName))
    {
        strings = wxT("");
        size_t i;
        for (i = 0; i < arr.GetCount(); i++)
        {
            strings += arr[i];
            if (i < arr.GetCount() - 1)
                strings += wxT("|");
        }
        return TRUE;
    }
    else
        return FALSE;
}

// Returns true if the node has a property class equal to classname,
// e.g. <object class="wxDialog">.
bool wbXRCImporter::IsOfClass(wxXmlNode *node, const wxString& classname)
{
    return node->GetAttribute(wxT("class"), wxEmptyString) == classname;
}

bool wbXRCImporter::ImportStyle(wbProxy* proxy, const wxString& styleString, bool extendedStyle)
{
    // First reset existing properties
    wxObjectList::compatibility_iterator node = proxy->GetProperties().GetList().GetFirst();
    wxString groupName;
    if (extendedStyle)
        groupName = wxT("window-style-ex");
    else
        groupName = wxT("window-style");
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();
        if (prop->GetGroupName() == groupName)
            prop->GetVariant() = (bool) FALSE;
        
        node = node->GetNext();
    }
    
    wxArrayString unrecognisedStyles;

    wxStringTokenizer tk(styleString, wxT("|"));
    while (tk.HasMoreTokens())
    {
        wxString s = tk.GetNextToken();
        wbProperty* p = proxy->GetProperties().FindProperty(s);
        if (p)
        {
            p->GetVariant() = (bool) TRUE;
            
            // Find a property that needs to be disabled because it is
            // mutually exclusive with this one.
            wbProperty* exclusiveProperty = FindMutuallyExclusiveProperty(proxy, p);
            if (exclusiveProperty)
            {
                exclusiveProperty->GetVariant() = (bool) FALSE;
            }
        }
        else
            unrecognisedStyles.Add(s);
    }

    // Now find all the unrecognised styles, and put them in the custom style
    // property.
    wxString unknownStyles;
    size_t i;
    for (i = 0; i < unrecognisedStyles.GetCount(); i++)
    {
        if (i != 0)
            unknownStyles += wxT("|");
        unknownStyles += unrecognisedStyles[i];
    }

    if (!unknownStyles.IsEmpty())
        proxy->SetPropertyString(wxT("Custom styles"), unknownStyles);


    return TRUE;
}

bool wbXRCImporter::ImportSizerFlags(wbProxy* proxy, const wxString& styleString)
{
    if (!proxy->GetParent())
        return FALSE;
    
    // First reset all relevant properties
    proxy->SetPropertyBool(wxT("wxLEFT"), (bool) FALSE);
    proxy->SetPropertyBool(wxT("wxTOP"), (bool) FALSE);
    proxy->SetPropertyBool(wxT("wxRIGHT"), (bool) FALSE);
    proxy->SetPropertyBool(wxT("wxBOTTOM"), (bool) FALSE);
    proxy->SetPropertyLong(wxT("wxBORDER"), 0);
    proxy->SetPropertyString(wxT("AlignH"), wxT("Left"));
    proxy->SetPropertyString(wxT("AlignV"), wxT("Top"));
    
    wxStringTokenizer tk(styleString, wxT("|"));
    while (tk.HasMoreTokens())
    {
        wxString s = tk.GetNextToken();
        if (s == wxT("wxALL"))
        {
            proxy->SetPropertyBool(wxT("wxTOP"), (bool) TRUE);
            proxy->SetPropertyBool(wxT("wxBOTTOM"), (bool) TRUE);
            proxy->SetPropertyBool(wxT("wxRIGHT"), (bool) TRUE);
            proxy->SetPropertyBool(wxT("wxLEFT"), (bool) TRUE);
        }
        else if (s == wxT("wxGROW") || s == wxT("wxEXPAND"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Expand"));
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Expand"));
        }
        else if (s == wxT("wxALIGN_LEFT"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Left"));
        }
        else if (s == wxT("wxALIGN_RIGHT"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Right"));
        }
        else if (s == wxT("wxALIGN_TOP"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Top"));
        }
        else if (s == wxT("wxALIGN_BOTTOM"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Bottom"));
        }
        else if (s == wxT("wxALIGN_CENTER_HORIZONTAL") || s == wxT("wxALIGN_CENTRE_HORIZONTAL"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Centre"));
        }
        else if (s == wxT("wxALIGN_CENTER_VERTICAL") || s == wxT("wxALIGN_CENTRE_VERTICAL"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Centre"));
        }
        else if (s == wxT("wxALIGN_CENTER") || s == wxT("wxALIGN_CENTRE"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Centre"));
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Centre"));
        }
        else
        {
            wbProperty* p = proxy->GetProperties().FindProperty(s);
            if (p)
                p->GetVariant() = (bool) TRUE;
        }
    }
    return TRUE;
}

/// Find a mutually exclusive property that is on and should
/// be switched off, when the given property is switched on.
wbProperty* wbXRCImporter::FindMutuallyExclusiveProperty(wbProxy* proxy, wbProperty* prop)
{
    if (!proxy)
        return NULL;
    
    wxString exclGroupName = prop->GetExclusivityGroupName();
    if (exclGroupName.IsEmpty())
        return NULL;
    
    wxObjectList::compatibility_iterator node = proxy->GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* prop1 = (wbProperty*) node->GetData();
        if (prop1 != prop)
        {
            if (prop1->GetExclusivityGroupName() == exclGroupName)
            {
                if (prop1->GetVariant().GetType() == _T("bool") &&
                    prop1->GetVariant().GetBool())
                    return prop1;
            }
            
        }
        node = node->GetNext();
    }
    return NULL;
}

/// Write a string tag/value
void wbXRCExporter::WriteTag(const wxString& tag, const wxString& value, int indent)
{
    wxString s;
    s.Printf(wxT("<%s>%s</%s>"), tag.c_str(), value.c_str(), tag.c_str()) ;
    
    OutputIndentation(* m_outputStream, indent) ;
    OutputString(* m_outputStream, s, m_convMem, m_convFile) ;
}

/// Write a tag converting the raw string to HTML
void wbXRCExporter::WriteTagConvertingToHTML(const wxString& tag, const wxString& value, int indent)
{
    wxString value2 = value;
    wbConvertTextToHTML(value2);

    wxString s;
    s.Printf(wxT("<%s>%s</%s>"), tag.c_str(), value2.c_str(), tag.c_str()) ;
    
    OutputIndentation(* m_outputStream, indent) ;
    OutputString(* m_outputStream, s, m_convMem, m_convFile) ;
}

/// Write a bool tag/value
void wbXRCExporter::WriteTag(const wxString& tag, bool value, int indent)
{
    wxString s;
    s.Printf(wxT("<%s>%d</%s>"), tag.c_str(), value ? 1 : 0, tag.c_str()) ;
    
    OutputIndentation(* m_outputStream, indent) ;
    OutputString(* m_outputStream, s, m_convMem, m_convFile) ;
}

void wbXRCExporter::WriteTag(const wxString& tag, int value, int indent)
{
    wxString s;
    s.Printf(wxT("<%s>%d</%s>"), tag.c_str(), value, tag.c_str()) ;
    
    OutputIndentation(* m_outputStream, indent) ;
    OutputString(* m_outputStream, s, m_convMem, m_convFile) ;
}

/// Write content/items
void wbXRCExporter::WriteListContent(wbProxy* proxy, const wxArrayString& itemsArray, int indent, const wxString& tag)
{
    if (itemsArray.GetCount() == 0)
        return;

    wxString s;
    OutputIndentation(* m_outputStream , indent) ;
    OutputString(* m_outputStream, wxString::Format(wxT("<%s>"), tag.c_str()), m_convMem, m_convFile) ;
    indent ++; indent ++;
    
    size_t i;
    for (i = 0 ; i < itemsArray.GetCount(); i++)
    {
        wxString item(proxy->ExtractLabel(itemsArray[i]));
        wbConvertTextToHTML(item, false /* no underscore conversion for list items */);
        s.Printf(wxT("<item>%s</item>"), (const wxChar*) item);
        OutputIndentation(* m_outputStream , indent) ;
        OutputString(* m_outputStream, s, m_convMem, m_convFile) ;
    }
    
    indent --; indent --;
    OutputIndentation(* m_outputStream, indent) ;
    OutputString(* m_outputStream, wxString::Format(wxT("</%s>"), tag.c_str()), m_convMem, m_convFile) ;    
}

