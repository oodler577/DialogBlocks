/////////////////////////////////////////////////////////////////////////////
// Name:        imagxbm.h
// Purpose:     wxImage XBM handler
// Author:      Julian Smart
// RCS-ID:      $Id: imagxbm.h,v 1.1 2007/07/18 19:08:00 anthemion Exp $
// Copyright:
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_IMAGXBM_H_
#define _WX_IMAGXBM_H_

#include "wx/defs.h"

//-----------------------------------------------------------------------------
// wxXBMHandler
//-----------------------------------------------------------------------------

#include "wx/image.h"

class WXDLLEXPORT wxXBMHandler: public wxImageHandler
{
public:
    wxXBMHandler()
    {
        m_type = wxBITMAP_TYPE_XBM;
    }

#if wxUSE_STREAMS
    virtual bool LoadFile( wxImage *image, wxInputStream& stream, bool verbose=true, int index=-1 );
protected:
    virtual bool DoCanRead( wxInputStream& stream );
#endif

private:
    DECLARE_DYNAMIC_CLASS(wxXBMHandler)
};

#endif
  // _WX_IMAGXBM_H_

