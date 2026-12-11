/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxyapp.h
// Purpose:     App-related proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2004-09-06
// RCS-ID:      $Id: wbproxyapp.h,v 1.5 2007/07/18 19:07:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXYAPP_H_
#define _WB_WBPROXYAPP_H_

#include "wbproxy.h"

#include "symbols.h"

class wbDialogDocument;
class pmVariantArray;
class pmDocument;
class wbProxyEvtHandler;
class wbDialogModuleClientData;
class wbSourceFile;
class wbSizerProxy;
class wbEventHandlerInfos;

/*!
 * App proxy class (in-editor).
 * Should really derive from wbTopLevelWindowProxy but
 * for now we just share using this hierarchy.
 */

class wbAppProxy: public wbProxy
{
DECLARE_DYNAMIC_CLASS(wbAppProxy)

public:
 
    wbAppProxy() { SetTreeTitle(wxT("wxApp")); m_window = NULL; }
    wbAppProxy(const wbAppProxy& proxy): wbProxy(proxy)
    {
        m_window = NULL;
    }
    ~wbAppProxy();

    /// Creates the window.
    virtual void Initialize();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE);

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect() { return wxRect(); }

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAppProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() ;

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("app"); }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes);

    /// Returns all the cpp file includes needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes) ;

    /// Generate custom #defines such as SYMBOL_MYDIALOG_STYLE
    virtual wxString GenerateCustomDefines() ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Finds the top-level window proxy
    virtual wbProxy* FindTopLevelProxy() const { return (wbProxy*) this; }

    /// Generate the whole header fragment for this element
    virtual wxString GenerateH();

    /// Generate the whole C++ fragment for this element
    virtual wxString GenerateCPP();

    /// Generate the class declaration for the app
    wxString GenerateClassDeclaration();

    /// Generate the main C++ implementation parts for this dialog
    wxString GenerateCPPTemplate();

    /// Generate application initialisation
    wxString GenerateAppInit();

    /// Generate application cleanup
    wxString GenerateAppExit();

    /// Generate the whole XRC fragment for this element: i.e., nothing
    virtual wxString GenerateXRC(bool useMemoryFS);

    /// Preview this top-level proxy.
    virtual bool Preview(wxWindow* parent, bool prototypeMode = false);

    /// Generates help variables
    wxString GenerateOnlineHelpVariableDeclarations();

    /// Generates help variable initialisation
    wxString GenerateOnlineHelpVariableInit();

    /// Generates help variable initialisation
    wxString GenerateOnlineHelpVariableCleanUp();

    /// Generates help function declarations
    wxString GenerateOnlineHelpFunctionDeclarations();

    /// Generates/inserts help function definitions
    wxString GenerateOnlineHelpFunctionDefinitions();
    bool InsertOnlineHelpFunctionDefinitions(wbSourceFile& sourceFile);
    wxString GenerateOnlineHelpFunctionDefinitionCreateController(bool bodyOnly);
    wxString GenerateOnlineHelpFunctionDefinitionShowHelp(bool bodyOnly);
    wxString GenerateOnlineHelpFunctionDefinitionGetHelpFile(bool bodyOnly);

    /// Generates help controller initialisation code
    wxString GenerateOnlineHelpControllerInit();

    /// HTML Help for all platforms?
    bool UseHTMLHelpForAllPlatforms();

protected:
    wxWindow*   m_window;
};

#if 0
/*
 * wbAppWindow displays minimal text for the application
 */

class wbAppWindow : public wbDialogPanel
{
public:
    wbAppWindow() { Init(); }
    ~wbAppWindow() ;

    wbAppWindow(wxWindow* parent, wxWindowID id = -1,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    bool Create(wxWindow* parent, wxWindowID id = -1,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    void OnPaint(wxPaintEvent& event);
protected:
    void Init();
private:
    DECLARE_ABSTRACT_CLASS(wbAppWindow)
    DECLARE_EVENT_TABLE()
};
#endif

#endif
    // _WB_WBPROXYAPP_H_

