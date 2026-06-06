// HttpFormSender.h: interface for the HttpFormSender class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_HTTPFORMSENDER_H__A35035D9_04BD_4E2B_A509_82ABDD814DD1__INCLUDED_)
#define AFX_HTTPFORMSENDER_H__A35035D9_04BD_4E2B_A509_82ABDD814DD1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class HttpFormSender  
{
public:	
	HttpFormSender(const TCHAR* pstrURL);	//-- by iknow... 2007.2.12 --// 함수 추가...
	HttpFormSender(const TCHAR* pstrServer, const TCHAR* pstrObj);
	DWORD sendForm(const TCHAR* pszData, CStringA& rStr);
	DWORD sendFormHttps(const TCHAR* pszData, CString& rStr);
	virtual ~HttpFormSender();

private:
	HttpFormSender();

	CString m_strServer;
	CString m_strObj;
};

#endif // !defined(AFX_HTTPFORMSENDER_H__A35035D9_04BD_4E2B_A509_82ABDD814DD1__INCLUDED_)
