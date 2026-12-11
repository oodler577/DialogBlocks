/////////////////////////////////////////////////////////////////////////////
// Name:        registerdbpe.cpp
// Purpose:     Program to register DialogBlocks for personal use
// Author:      Julian Smart
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

#include "wx/defs.h"

#include <stdio.h>

#include "wx/string.h"
#include "wx/file.h"
#include "wx/app.h"
#include "wx/log.h"
#include "wx/config.h"

#ifdef __VISUALC__
    #pragma hdrstop
#endif

#define wbUSER_NAME "DialogBlocks Personal Edition User"
#define wbKEY "36E78D19-8BEFCF00-6C4CDB0C"

int main(int argc, char **argv)
{
    wxApp::CheckBuildOptions(WX_BUILD_OPTIONS_SIGNATURE, "program");

    wxInitializer initializer;
    if ( !initializer )
    {
        fprintf(stderr, "Failed to initialize the wxWidgets library, aborting.");

        return -1;
    }
    
    {
        wxConfig config(_T("DialogBlocks"), _T("Anthemion Software"));
        config.Write(_T("General/UserName"), wbUSER_NAME);
        config.Write(_T("General/RegistrationKey"), wbKEY);
    }
    
    printf("Thank you, DialogBlocks Personal Edition has been registered on your system.\n");

    return 0;
}

