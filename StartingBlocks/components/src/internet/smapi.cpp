/////////////////////////////////////////////////////////////////////////////
// Name:        smapi.cpp
// Purpose:     wxMapi classes
// Author:      Julian Smart
// Modified by:
// Created:     28/6/2000
// RCS-ID:      $Id: smapi.cpp,v 1.2 2007/01/16 02:29:02 anthemion Exp $
// Copyright:   (c) Julian Smart and VisionX
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/string.h"
#include "wx/msw/private.h"

#include <mapi.h>

#include "internet/smapi.h"

class wxMapiData
{
public:
    wxMapiData()
    {
        m_hSession = 0;
        m_nLastError = 0;
        m_hMapi = NULL;
        m_lpfnMAPILogon = NULL;
        m_lpfnMAPILogoff = NULL;
        m_lpfnMAPISendMail = NULL;
        m_lpfnMAPIResolveName = NULL;
        m_lpfnMAPIFreeBuffer = NULL;
    }

    //Data
    LHANDLE             m_hSession; //Mapi Session handle
    long                m_nLastError; //Last Mapi error value
    HINSTANCE           m_hMapi; //Instance handle of the MAPI dll
    LPMAPILOGON         m_lpfnMAPILogon; //MAPILogon function pointer
    LPMAPILOGOFF        m_lpfnMAPILogoff; //MAPILogoff function pointer
    LPMAPISENDMAIL      m_lpfnMAPISendMail; //MAPISendMail function pointer
    LPMAPIRESOLVENAME   m_lpfnMAPIResolveName; //MAPIResolveName function pointer
    LPMAPIFREEBUFFER    m_lpfnMAPIFreeBuffer; //MAPIFreeBuffer function pointer
};


////////////////////////////////// Implementation /////////////////////////////

wxMapiSession::wxMapiSession()
{
    m_data = new wxMapiData;

    Initialise();
}

wxMapiSession::~wxMapiSession()
{
    //Logoff if logged on
    Logoff();

    //Unload the MAPI dll
    Deinitialise();

    delete m_data;
}

void wxMapiSession::Initialise()
{
    //First make sure the "WIN.INI" entry for MAPI is present aswell
    //as the MAPI32 dll being present on the system
    bool bMapiInstalled = /* (GetProfileInt(_T("MAIL"), _T("MAPI"), 0) != 0) && */
        (SearchPath(NULL, _T("MAPI32.DLL"), NULL, 0, NULL, NULL) != 0);

    if (bMapiInstalled)
    {
        //Load up the MAPI dll and get the function pointers we are interested in
        m_data->m_hMapi = ::LoadLibrary(_T("MAPI32.DLL"));
        if (m_data->m_hMapi)
        {
            m_data->m_lpfnMAPILogon = (LPMAPILOGON) GetProcAddress(m_data->m_hMapi, "MAPILogon");
            m_data->m_lpfnMAPILogoff = (LPMAPILOGOFF) GetProcAddress(m_data->m_hMapi, "MAPILogoff");
            m_data->m_lpfnMAPISendMail = (LPMAPISENDMAIL) GetProcAddress(m_data->m_hMapi, "MAPISendMail");
            m_data->m_lpfnMAPIResolveName = (LPMAPIRESOLVENAME) GetProcAddress(m_data->m_hMapi, "MAPIResolveName");
            m_data->m_lpfnMAPIFreeBuffer = (LPMAPIFREEBUFFER) GetProcAddress(m_data->m_hMapi, "MAPIFreeBuffer");

            //If any of the functions are not installed then fail the load
            if (m_data->m_lpfnMAPILogon == NULL ||
                m_data->m_lpfnMAPILogoff == NULL ||
                m_data->m_lpfnMAPISendMail == NULL ||
                m_data->m_lpfnMAPIResolveName == NULL ||
                m_data->m_lpfnMAPIFreeBuffer == NULL)
            {
                wxLogDebug(_T("Failed to get one of the functions pointer in MAPI32.DLL\n"));
                Deinitialise();
            }
        }
    }
    else
        wxLogDebug(_T("Mapi is not installed on this computer\n"));
}

void wxMapiSession::Deinitialise()
{
    if (m_data->m_hMapi)
    {
        //Unload the MAPI dll and reset the function pointers to NULL
        FreeLibrary(m_data->m_hMapi);
        m_data->m_hMapi = NULL;
        m_data->m_lpfnMAPILogon = NULL;
        m_data->m_lpfnMAPILogoff = NULL;
        m_data->m_lpfnMAPISendMail = NULL;
        m_data->m_lpfnMAPIResolveName = NULL;
        m_data->m_lpfnMAPIFreeBuffer = NULL;
    }
}

bool wxMapiSession::Logon(const wxString& sProfileName, const wxString& sPassword, wxWindow* pParentWnd)
{
    wxASSERT(MapiInstalled()); //MAPI must be installed
    wxASSERT(m_data->m_lpfnMAPILogon); //Function pointer must be valid

    //Initialise the function return value
    bool bSuccess = FALSE;

    //Just in case we are already logged in
    Logoff();

    //Setup the ascii versions of the profile name and password
    int nProfileLength = sProfileName.Length();
    //int nPasswordLength = sPassword.Length();

    wxCharBuffer cbProfile(1),cbPassword(1);

    LPSTR pszProfileName = NULL;
    LPSTR pszPassword = NULL;
    if (nProfileLength)
    {
#ifndef UNICODE
        pszProfileName = (LPSTR) sProfileName.c_str();
        pszPassword = (LPSTR) sPassword.c_str();
#else
        cbProfile = sProfileName.mb_str();
        cbPassword = sPassword.mb_str();
        pszProfileName = cbProfile.data();
        pszPassword = cbPassword.data();
#endif
    }

    //Setup the flags & UIParam parameters used in the MapiLogon call
    FLAGS flags = 0;
    ULONG nUIParam = 0;
    if (nProfileLength == 0)
    {
        //No profile name given, then we must interactively request a profile name
        if (pParentWnd)
        {
            nUIParam = (ULONG) (HWND) pParentWnd->GetHWND();
            flags |= MAPI_LOGON_UI;
        }
        else
        {
            //No window given, just use the main window of the app as the parent window
            if (wxTheApp->GetTopWindow())
            {
                nUIParam = (ULONG) (HWND) wxTheApp->GetTopWindow()->GetHWND();
                flags |= MAPI_LOGON_UI;
            }
        }
    }

    //First try to acquire a new MAPI session using the supplied settings using the MAPILogon functio
    ULONG nError = m_data->m_lpfnMAPILogon(nUIParam, pszProfileName, pszPassword, flags | MAPI_NEW_SESSION, 0, &m_data->m_hSession);
    if (nError != SUCCESS_SUCCESS && nError != MAPI_E_USER_ABORT)
    {
        //Failed to create a create mapi session, try to acquire a shared mapi session
        wxLogDebug(_T("Failed to logon to MAPI using a new session, trying to acquire a shared one\n"));
        nError = m_data->m_lpfnMAPILogon(nUIParam, NULL, NULL, 0, 0, &m_data->m_hSession);
        if (nError == SUCCESS_SUCCESS)
        {
            m_data->m_nLastError = SUCCESS_SUCCESS;
            bSuccess = TRUE;
        }
        else
        {
            wxLogDebug(_T("Failed to logon to MAPI using a shared session, Error:%d\n"), nError);
            m_data->m_nLastError = nError;
        }
    }
    else if (nError == SUCCESS_SUCCESS)
    {
        m_data->m_nLastError = SUCCESS_SUCCESS;
        bSuccess = TRUE;
    }

    return bSuccess;
}

bool wxMapiSession::LoggedOn() const
{
    return (m_data->m_hSession != 0);
}

bool wxMapiSession::MapiInstalled() const
{
    return (m_data->m_hMapi != NULL);
}

bool wxMapiSession::Logoff()
{
    wxASSERT(MapiInstalled()); //MAPI must be installed
    wxASSERT(m_data->m_lpfnMAPILogoff); //Function pointer must be valid

    //Initialise the function return value
    bool bSuccess = FALSE;

    if (m_data->m_hSession)
    {
        //Call the MAPILogoff function
        ULONG nError = m_data->m_lpfnMAPILogoff(m_data->m_hSession, 0, 0, 0);
        if (nError != SUCCESS_SUCCESS)
        {
            wxLogDebug(_T("Failed in call to MapiLogoff, Error:%d"), nError);
            m_data->m_nLastError = nError;
            bSuccess = TRUE;
        }
        else
        {
            m_data->m_nLastError = SUCCESS_SUCCESS;
            bSuccess = TRUE;
        }
        m_data->m_hSession = 0;
    }

    return bSuccess;
}

bool wxMapiSession::Resolve(const wxString& sName, void* lppRecip1)
{
    lpMapiRecipDesc* lppRecip = (lpMapiRecipDesc*) lppRecip1;

    wxASSERT(MapiInstalled()); //MAPI must be installed
    wxASSERT(m_data->m_lpfnMAPIResolveName); //Function pointer must be valid
    wxASSERT(LoggedOn()); //Must be logged on to MAPI
    wxASSERT(m_data->m_hSession); //MAPI session handle must be valid

    //Call the MAPIResolveName function
#ifndef UNICODE
    LPSTR lpszAsciiName = (LPSTR) sName.c_str();
#else
    wxCharBuffer cbName(1);
    cbName = sName.mb_str();
    LPSTR lpszAsciiName = cbName.data();
#endif
    ULONG nError = m_data->m_lpfnMAPIResolveName(m_data->m_hSession, 0, lpszAsciiName, 0, 0, lppRecip);
    if (nError != SUCCESS_SUCCESS)
    {
        wxLogDebug(_T("Failed to resolve the name: %s, Error:%d\n"), sName, nError);
        m_data->m_nLastError = nError;
    }

    return (nError == SUCCESS_SUCCESS);
}

static char* wxCopyANSIString(const char* s)
{
    char* s2 = new char[strlen(s) + 1];
    strcpy(s2, s);
    return s2;
}

#if 0
static char** wxCopyANSIStringArray(wxArrayString& arr)
{
    if (arr.GetCount() == 0)
        return NULL;
    else
    {
        char** arrAnsi = new char*[arr.GetCount()];
        size_t i;
        for (i = 0; i < arr.GetCount(); i++)
        {
            arrAnsi[i] = wxCopyANSIString((const char*) arr[i].mb_str());
        }
        return arrAnsi;
    }
}
#endif

static char** wxAllocANSIStringArray(size_t count)
{
    if (count == 0)
        return NULL;
    else
    {
        char** arrAnsi = new char*[count];
        size_t i;
        for (i = 0; i < count; i++)
        {
            arrAnsi[i] = NULL;
        }
        return arrAnsi;
    }
}

static void wxClearANSIStringArray(size_t sz, char** arr)
{
    if (sz == 0)
        return;
    else
    {
        size_t i;
        for (i = 0; i < sz; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;
    }
}

bool wxMapiSession::Send(wxMapiMessage& message)
{
    wxASSERT(MapiInstalled()); //MAPI must be installed
    wxASSERT(m_data->m_lpfnMAPISendMail); //Function pointer must be valid
    wxASSERT(m_data->m_lpfnMAPIFreeBuffer); //Function pointer must be valid
    wxASSERT(LoggedOn()); //Must be logged on to MAPI
    wxASSERT(m_data->m_hSession); //MAPI session handle must be valid

    //Initialise the function return value
    bool bSuccess = FALSE;

    //Create the MapiMessage structure to match the message parameter send into us
    MapiMessage mapiMessage;
    ZeroMemory(&mapiMessage, sizeof(mapiMessage));

    // Some buffers for storing the strings temporarily
    char* bufSubject = wxCopyANSIString((const char*) message.m_sSubject.mb_str());
    char* bufNoteText = wxCopyANSIString((const char*) message.m_sBody.mb_str());
    char** bufTo = wxAllocANSIStringArray(message.m_To.GetCount());
    char** bufCC = wxAllocANSIStringArray(message.m_CC.GetCount());
    char** bufArrBCC = wxAllocANSIStringArray(message.m_BCC.GetCount());
    char** bufArrAttachments = wxAllocANSIStringArray(message.m_Attachments.GetCount());
    char** bufArrAttachmentTitles = wxAllocANSIStringArray(message.m_AttachmentTitles.GetCount());

    mapiMessage.lpszSubject = (LPSTR) bufSubject;
    mapiMessage.lpszNoteText = (LPSTR) bufNoteText;

//    mapiMessage.lpszSubject = T2A((LPTSTR) (LPCTSTR) message.m_sSubject);
//    mapiMessage.lpszNoteText = T2A((LPTSTR) (LPCTSTR) message.m_sBody);
    mapiMessage.nRecipCount = message.m_To.GetCount() + message.m_CC.GetCount() + message.m_BCC.GetCount();
    wxASSERT(mapiMessage.nRecipCount); //Must have at least 1 recipient!

    //Allocate the recipients array
    mapiMessage.lpRecips = new MapiRecipDesc[mapiMessage.nRecipCount];


    //Setup the "To" recipients
    int nRecipIndex = 0;
    int nToSize = message.m_To.GetCount();
    int i;
    for (i=0; i<nToSize; i++)
    {
        MapiRecipDesc& recip = mapiMessage.lpRecips[nRecipIndex];
        ZeroMemory(&recip, sizeof(MapiRecipDesc));
        recip.ulRecipClass = MAPI_TO;
        wxString& sName = message.m_To[i];

        //Try to resolve the name
        lpMapiRecipDesc lpTempRecip;
        if (Resolve(sName, (void*) &lpTempRecip))
        {
            //Resolve worked, put the resolved name back into the sName
            sName = wxString::FromAscii(lpTempRecip->lpszName);

            //Don't forget to free up the memory MAPI allocated for us
            m_data->m_lpfnMAPIFreeBuffer(lpTempRecip);
        }

        bufTo[i] = wxCopyANSIString((const char*) sName.mb_str());
        recip.lpszName = (LPSTR) bufTo[i];

        ++nRecipIndex;
    }

    //Setup the "CC" recipients
    int nCCSize = message.m_CC.GetCount();
    for (i=0; i<nCCSize; i++)
    {
        MapiRecipDesc& recip = mapiMessage.lpRecips[nRecipIndex];
        ZeroMemory(&recip, sizeof(MapiRecipDesc));
        recip.ulRecipClass = MAPI_CC;
        wxString& sName = message.m_CC[i];

        //Try to resolve the name
        lpMapiRecipDesc lpTempRecip;
        if (Resolve(sName, (void*) &lpTempRecip))
        {
            //Resolve worked, put the resolved name back into the sName
            //sName = wxString::FromAscii(lpTempRecip->lpszName);
            sName = wxString::FromAscii(lpTempRecip->lpszName);

            //Don't forget to free up the memory MAPI allocated for us
            m_data->m_lpfnMAPIFreeBuffer(lpTempRecip);
        }
        bufCC[i] = wxCopyANSIString((const char*) sName.mb_str());
        recip.lpszName = (LPSTR) bufCC[i];

        ++nRecipIndex;
    }

    //Setup the "BCC" recipients
    int nBCCSize = message.m_BCC.GetCount();
    for (i=0; i<nBCCSize; i++)
    {
        MapiRecipDesc& recip = mapiMessage.lpRecips[nRecipIndex];
        ZeroMemory(&recip, sizeof(MapiRecipDesc));
        recip.ulRecipClass = MAPI_BCC;
        wxString& sName = message.m_BCC[i];

        //Try to resolve the name
        lpMapiRecipDesc lpTempRecip;
        if (Resolve(sName, (void*) &lpTempRecip))
        {
            //Resolve worked, put the resolved name back into the sName
            sName = wxString::FromAscii(lpTempRecip->lpszName);

            //Don't forget to free up the memory MAPI allocated for us
            m_data->m_lpfnMAPIFreeBuffer(lpTempRecip);
        }
        bufArrBCC[i] = wxCopyANSIString((const char*) sName.mb_str());
        recip.lpszName = (LPSTR) bufArrBCC[i];

        ++nRecipIndex;
    }

    //Setup the attachments
    int nAttachmentSize = message.m_Attachments.GetCount();
    int nTitleSize = message.m_AttachmentTitles.GetCount();
    if (nTitleSize)
    {
        wxASSERT(nTitleSize == nAttachmentSize); //If you are going to set the attachment titles then you must set
        //the attachment title for each attachment
    }
    if (nAttachmentSize)
    {
        mapiMessage.nFileCount = nAttachmentSize;
        mapiMessage.lpFiles = new MapiFileDesc[nAttachmentSize];
        for (i=0; i<nAttachmentSize; i++)
        {
            MapiFileDesc& file = mapiMessage.lpFiles[i];
            ZeroMemory(&file, sizeof(MapiFileDesc));
            file.nPosition = 0xFFFFFFFF;
            wxString& sFilename = message.m_Attachments[i];
            //file.lpszPathName = T2A((LPTSTR) (LPCTSTR) sFilename);

            bufArrAttachments[i] = wxCopyANSIString((const char*) sFilename.mb_str());
            file.lpszPathName = (LPSTR) bufArrAttachments[i];
            file.lpszFileName = NULL;

            if (nTitleSize && !message.m_AttachmentTitles[i].IsEmpty())
            {
                wxString& sTitle = message.m_AttachmentTitles[i];
                //file.lpszFileName = T2A((LPTSTR) (LPCTSTR) sTitle);
                bufArrAttachmentTitles[i] = wxCopyANSIString((const char*) sTitle.mb_str());
                file.lpszFileName = (LPSTR) bufArrAttachmentTitles[i];
            }
        }
    }

    //Do the actual send using MAPISendMail
    ULONG nError = m_data->m_lpfnMAPISendMail(m_data->m_hSession, 0, &mapiMessage, MAPI_DIALOG, 0);
    if (nError == SUCCESS_SUCCESS)
    {
        bSuccess = TRUE;
        m_data->m_nLastError = SUCCESS_SUCCESS;
    }
    else
    {
        wxLogDebug(_T("Failed to send mail message, Error:%d\n"), nError);
        m_data->m_nLastError = nError;
    }

    // Tidy up the Attachements
    if (nAttachmentSize)
        delete [] mapiMessage.lpFiles;

    // Free up the Recipients memory
    delete [] mapiMessage.lpRecips;

    // Free up the character buffers

    delete[] bufSubject ;
    delete[] bufNoteText ;

    wxClearANSIStringArray(message.m_To.GetCount(), bufTo);
    wxClearANSIStringArray(message.m_CC.GetCount(), bufCC);
    wxClearANSIStringArray(message.m_BCC.GetCount(), bufArrBCC);
    wxClearANSIStringArray(message.m_Attachments.GetCount(), bufArrAttachments);
    wxClearANSIStringArray(message.m_AttachmentTitles.GetCount(), bufArrAttachmentTitles);

    return bSuccess;
}

long wxMapiSession::GetLastError() const
{
    return m_data->m_nLastError;
}

