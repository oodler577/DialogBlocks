/////////////////////////////////////////////////////////////////////////////
// Name:        smapi.h
// Purpose:     wxMapi classes
// Author:      Julian Smart
// Modified by:
// Created:     28/6/2000
// RCS-ID:      $Id: smapi.h,v 1.2 2007/02/02 15:56:35 anthemion Exp $
// Copyright:   (c) Julian Smart and VisionX
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_SMAPI_H_
#define _WX_SMAPI_H_

//Class which encapsulates a MAPI mail message
class wxMapiMessage
{
public:

    // A common usage
    wxMapiMessage(const wxString& subject, const wxString& to,
        const wxString& body, const wxString& attachment = wxEmptyString,
        const wxString& attachmentTitle = wxEmptyString)
    {
        m_To.Add(to);
        m_sSubject = subject;
        m_sBody = body;
        if (!attachment.IsEmpty())
        {
            m_Attachments.Add(attachment);
            m_AttachmentTitles.Add(attachmentTitle);
        }
    }

    wxMapiMessage() {};
    
    
    wxArrayString  m_To;               //The To: Recipients
    wxArrayString  m_CC;               //The CC: Recipients
    wxArrayString  m_BCC;              //The BCC Recipients
    wxString       m_sSubject;         //The Subject of the message
    wxString       m_sBody;            //The Body of the message
    wxArrayString  m_Attachments;      //Files to attach to the email
    wxArrayString  m_AttachmentTitles; //Titles to use for the email file attachments
};

class wxMapiData;


//The class which encapsulates the MAPI connection
class wxMapiSession
{
public:
    //Constructors / Destructors
    wxMapiSession();
    ~wxMapiSession();
    
    //Logon / Logoff Methods
    bool Logon(const wxString& sProfileName, const wxString& sPassword = wxEmptyString, wxWindow* pParentWnd = NULL);
    bool LoggedOn() const;
    bool Logoff();
    
    //Send a message
    bool Send(wxMapiMessage& mesage);
    
    //General MAPI support
    bool MapiInstalled() const;
    
    //Error Handling
    long GetLastError() const;
    
protected:
    //Methods
    void Initialise();
    void Deinitialise(); 
//    bool Resolve(const wxString& sName, lpMapiRecipDesc* lppRecip);
    bool Resolve(const wxString& sName, void* lppRecip1);

    wxMapiData* m_data;
    
};


#endif //_WX_SMAPI_H_
