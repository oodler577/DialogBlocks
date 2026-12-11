/////////////////////////////////////////////////////////////////////////////
// Name:        imageshapepropertiesdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     31/05/2008 19:00:40
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _IMAGESHAPEPROPERTIESDIALOG_H_
#define _IMAGESHAPEPROPERTIESDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/spinctrl.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/scrollingdialog.h"

class wxImageBrowserSettings;

class wxImagePinboardShape;

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_TITLE _("Picture Properties")
#define SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_IDNAME ID_PINBOARDIMAGESHAPEPROPERTIESDIALOG
#define SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxPinboardImageShapePropertiesDialog class declaration
 */

class wxPinboardImageShapePropertiesDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxPinboardImageShapePropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxPinboardImageShapePropertiesDialog();
    wxPinboardImageShapePropertiesDialog( wxImagePinboardShape* imageShape, wxWindow* parent, wxWindowID id = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxImagePinboardShape* imageShape, wxWindow* parent, wxWindowID id = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXPINBOARDIMAGESHAPEPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxPinboardImageShapePropertiesDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    const wxString& GetReplacementImageFilename() const { return m_replacementImageFilename; }

    /// Get browser settings
    static wxImageBrowserSettings* GetImageBrowserSettings() { return sm_imageBrowserSettings; }
    static void SetImageBrowserSettings(wxImageBrowserSettings* settings) { sm_imageBrowserSettings = settings; }

////@begin wxPinboardImageShapePropertiesDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_WIDTH
    void OnPictureshapepropertiesWidthUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_HEIGHT
    void OnPictureshapepropertiesHeightUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PICTURESHAPEPROPERTIES_SAVE
    void OnPictureshapepropertiesSaveClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_SAVE
    void OnPictureshapepropertiesSaveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_REPLACE_FILENAME
    void OnPictureshapepropertiesReplaceFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PICTURESHAPEPROPERTIES_REPLACE
    void OnPictureshapepropertiesReplaceClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_REPLACE
    void OnPictureshapepropertiesReplaceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_FOLDER
    void OnPictureshapepropertiesFolderUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER
    void OnPictureshapepropertiesBrowseFolderClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER
    void OnPictureshapepropertiesBrowseFolderUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_INTERVAL
    void OnPictureshapepropertiesIntervalUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_RANDOM
    void OnPictureshapepropertiesRandomUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_ALPHA
    void OnPictureshapepropertiesAlphaUpdate( wxUpdateUIEvent& event );

////@end wxPinboardImageShapePropertiesDialog event handler declarations

////@begin wxPinboardImageShapePropertiesDialog member function declarations

    bool GetShowAlphabetically() const { return m_showAlphabetically ; }
    void SetShowAlphabetically(bool value) { m_showAlphabetically = value ; }

    bool GetShowRandomOrder() const { return m_showRandomOrder ; }
    void SetShowRandomOrder(bool value) { m_showRandomOrder = value ; }

    bool GetSlideshow() const { return m_slideshow ; }
    void SetSlideshow(bool value) { m_slideshow = value ; }

    bool GetStaticPicture() const { return m_staticPicture ; }
    void SetStaticPicture(bool value) { m_staticPicture = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxPinboardImageShapePropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxPinboardImageShapePropertiesDialog member variables
    wxRadioButton* m_staticPictureCtrl;
    wxTextCtrl* m_replacementFilenameCtrl;
    wxRadioButton* m_slideshowCtrl;
    wxTextCtrl* m_folderCtrl;
    bool m_showAlphabetically;
    bool m_showRandomOrder;
    bool m_slideshow;
    bool m_staticPicture;
    /// Control identifiers
    enum {
        ID_PINBOARDIMAGESHAPEPROPERTIESDIALOG = 25500,
        ID_PICTURESHAPEPROPERTIES_STATICPICTURE = 25501,
        ID_PICTURESHAPEPROPERTIES_WIDTH = 25502,
        ID_PICTURESHAPEPROPERTIES_HEIGHT = 25503,
        ID_PICTURESHAPEPROPERTIES_SAVE = 25504,
        ID_PICTURESHAPEPROPERTIES_REPLACE_FILENAME = 25509,
        ID_PICTURESHAPEPROPERTIES_REPLACE = 25505,
        ID_PICTURESHAPEPROPERTIES_SLIDESHOW = 25506,
        ID_PICTURESHAPEPROPERTIES_FOLDER = 25507,
        ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER = 25508,
        ID_PICTURESHAPEPROPERTIES_INTERVAL = 25510,
        ID_PICTURESHAPEPROPERTIES_RANDOM = 25511,
        ID_PICTURESHAPEPROPERTIES_ALPHA = 25512
    };
////@end wxPinboardImageShapePropertiesDialog member variables

    wxImagePinboardShape*   m_imageShape;
    wxString                m_replacementImageFilename;
    static wxImageBrowserSettings*          sm_imageBrowserSettings;
};

#endif
    // _IMAGESHAPEPROPERTIESDIALOG_H_
