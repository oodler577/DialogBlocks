/////////////////////////////////////////////////////////////////////////////
// Name:        dbInstallation.h
// Purpose:     dbInstallation utilities for Writer's Cafe
// Author:      Julian Smart
// Modified by: 
// Created:     28/10/2007 18:44:15
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _DB_INSTALLATION_H_
#define _DB_INSTALLATION_H_

#include "update/installation.h"

/*!
 * dbInstallation class declaration
 */

class dbInstallation: public wxInstallation
{    
    DECLARE_DYNAMIC_CLASS( dbInstallation )

public:
    /// Constructors
    dbInstallation();

    /// Initialises member variables
    void Init();

    /// Find all W.C. distributions in a folder.
    /// It returns an array of full archive names, and an array of temporary filenames
    /// containing the extracted version.inf files.
    static bool FindDistributionsInFolderDB(const wxString& folder, wxArrayString& archives, wxArrayString& infFilenames);

    /// Checks for updates and downloads one if necessary. Returns true if downloaded one.
    static bool CheckForUpdatesDB(wxDistribution& downloadedDist, wxWindow* parent);

    /// Install the found distribution.
    static bool InstallDistribution(wxDistribution& downloadedDist, wxWindow* parent);
};

#endif
    // _DB_INSTALLATION_H_
