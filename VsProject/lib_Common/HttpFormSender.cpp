// HttpFormSender.cpp: implementation of the HttpFormSender class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include <afxinet.h>
#include "HttpFormSender.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

HttpFormSender::HttpFormSender()
{

}

//-- by iknow... 2007.2.12 --// 함수 추가...
HttpFormSender::HttpFormSender(const TCHAR* pstrURL)
{
	DWORD dwServiceType;
	INTERNET_PORT nPort;
	AfxParseURL(pstrURL, dwServiceType, m_strServer, m_strObj, nPort);
}

HttpFormSender::HttpFormSender(const TCHAR* pstrServer, const TCHAR* pstrObj)
{
	m_strServer = pstrServer;
	m_strObj = pstrObj;
}

HttpFormSender::~HttpFormSender()
{

}

DWORD HttpFormSender::sendForm(const TCHAR* pszData, CStringA& rStr)
{
	return 200;

	CInternetSession	session;
	CHttpFile			*pHttpFile = NULL;
	CHttpConnection		*pConnection = NULL;

	CString strBuf(pszData);
	try
	{
		session.SetOption(INTERNET_OPTION_SEND_TIMEOUT, 3000);
		pConnection = session.GetHttpConnection(m_strServer);
		//pConnection = session.GetHttpConnection(m_strServer, (INTERNET_PORT)8080U);

		pHttpFile = pConnection->OpenRequest(CHttpConnection::HTTP_VERB_POST, m_strObj, NULL, 1, NULL, _T("1.0"));

		int nPos;
		while ((nPos = strBuf.Find(_T(' '))) != -1)	strBuf.SetAt(nPos, _T('+'));// 공백은 생략 되어 전송돼므로 '+' 로 대체한다.

		CString tmpStr;
		tmpStr.Format(_T("Content-length: %d\r\n"), strBuf.GetLength());
		CString strHeaders = _T("Accept: text/*\r\n");
		strHeaders += "User-Agent: TestAgent\r\n";
		strHeaders += "Accept-Language: euc-kr\r\n";
		strHeaders += "Content-type: application/x-www-form-urlencoded\r\n";
		strHeaders += tmpStr;
		//-- by iknow... 2006.5.2 --//
				//pHttpFile->AddRequestHeaders((LPCTSTR)strHeaders);
				//pHttpFile->AddRequestHeaders((LPCSTR)strHeaders);
		//
		const int dwLength = (int)_tcslen(strBuf) + 1;
		char * lpFormData = new char[dwLength];
		//::OutputDebugString(L"Send");
		//::OutputDebugString(strBuf);
		VERIFY(0 != ::WideCharToMultiByte(CP_ACP, 0, strBuf, -1, lpFormData, dwLength, 0, 0));
		VERIFY(pHttpFile->SendRequest(strHeaders, lpFormData, dwLength));
		//DWORD dwRet;
		//pHttpFile->QueryInfoStatusCode(dwRet);
		//if (dwRet != HTTP_STATUS_OK) {
		//	delete[] lpFormData;
		//	if (pHttpFile)		delete pHttpFile;
		//	if (pConnection)	delete pConnection;
		//	session.Close();
		//	return 500;
		//}
		delete[] lpFormData;
	}
	catch (CInternetException *e)
	{
		//::OutputDebugString(L"Exception");
		TCHAR szError[MAX_PATH];
		e->GetErrorMessage(szError, MAX_PATH);
		//::OutputDebugString(szError);
		e->Delete();
		if (pHttpFile)		delete pHttpFile;
		if (pConnection)	delete pConnection;
		session.Close();
		return 500;
	}

	DWORD dwRet;
	pHttpFile->QueryInfoStatusCode(dwRet);

	CString strRetBufLen;
	pHttpFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, strRetBufLen);
	long max = _ttol((LPCTSTR)strRetBufLen);
	if (max <= 0)
		max = (long)pHttpFile->GetLength();

	int lread = 1000;
	char c[1000] = { 0 };

	rStr.Empty();	//-- by iknow... 2007.2.12 --//  rStr = "";
	CString strFormat;

	while (lread > 0)
	{
		lread = pHttpFile->Read(c, 1000);
		//strFormat.Format(L"Read Size %d", lread);
		//::OutputDebugString(strFormat);
		//::OutputDebugStringA(c);
		c[lread] = 0;
		if (lread > 0)
		{
			rStr += c;
		}
	}

	//::OutputDebugString(L"Read");

	if (pHttpFile)		delete pHttpFile;
	if (pConnection)	delete pConnection;
	session.Close();

	return dwRet;
}


DWORD HttpFormSender::sendFormHttps(const TCHAR* pszData, CString& rStr)
{
	CInternetSession	session;
	CHttpFile			*pHttpFile = NULL;
	CHttpConnection		*pConnection = NULL;
	
	CString strBuf(pszData);
	try
	{
		session.SetOption(INTERNET_OPTION_SEND_TIMEOUT, 3000);
		pConnection = session.GetHttpConnection(m_strServer, (INTERNET_PORT)INTERNET_DEFAULT_HTTPS_PORT);	// HTTPS
		pHttpFile = pConnection->OpenRequest(CHttpConnection::HTTP_VERB_POST, m_strObj,NULL,1,NULL,_T("1.0"),INTERNET_FLAG_SECURE);  // HTTPS

		int nPos;
		while((nPos=strBuf.Find(_T(' ')))!=-1)	strBuf.SetAt(nPos, _T('+'));// 공백은 생략 되어 전송돼므로 '+' 로 대체한다.

		CString tmpStr;
		tmpStr.Format(_T("Content-length: %d\r\n"), strBuf.GetLength());		
		CString strHeaders = _T("Accept: text/*\r\n");
		strHeaders += "User-Agent: TestAgent\r\n";
		strHeaders += "Accept-Language: euc-kr\r\n";
		strHeaders += "Content-type: application/x-www-form-urlencoded\r\n";
		strHeaders += tmpStr;
//-- by iknow... 2006.5.2 --//
		pHttpFile->AddRequestHeaders((LPCTSTR)strHeaders);
		//pHttpFile->AddRequestHeaders((LPCSTR)strHeaders);
//
		pHttpFile->SendRequestEx(strBuf.GetLength(),HSR_INITIATE,1);
		pHttpFile->WriteString((LPCTSTR) strBuf);
		pHttpFile->EndRequest();
	}
	catch(CException *e)
	{
		TCHAR   szCause[255];
		e->GetErrorMessage(szCause, 255);
		AfxMessageBox(szCause);
		e->Delete();
		if (pHttpFile)		delete pHttpFile;
		if (pConnection)	delete pConnection;
		session.Close();
		return 500;
	}

	DWORD dwRet;
	pHttpFile->QueryInfoStatusCode(dwRet);

	CString strRetBufLen;
	pHttpFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, strRetBufLen);
	long max = _ttol((LPCTSTR)strRetBufLen);
	if(max<=0)
	    max = pHttpFile->GetLength();

	int lread=1000;
	char c[1000] = {0};

	rStr.Empty();	//-- by iknow... 2007.2.12 --//  rStr = "";
	while(lread>0)
	{
		lread = pHttpFile->Read(c,1000);
		c[lread] = 0;
		if(lread>0)
		{
			rStr += c;			
		}
	}

	if (pHttpFile)		delete pHttpFile;
	if (pConnection)	delete pConnection;
	session.Close();

	return dwRet;
}