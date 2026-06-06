// WizardSheet.cpp : implementation file
//

#include "stdafx.h"
#include "WizardSheet.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////////
int MessageLoop(HANDLE* lphObjects, int cObjects)
{
	while (TRUE) {
		DWORD result;
		MSG msg;
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)){
			if (msg.message == WM_QUIT) return 1;
			DispatchMessage(&msg);
		}
		result = MsgWaitForMultipleObjects(cObjects, lphObjects, FALSE, INFINITE, QS_ALLINPUT);
		if (result == (WAIT_OBJECT_0 + cObjects))
			continue;
		else
			break;
	}
	return 1;
}

BOOL ExecuteEXE(CString exe, CString parameters, WORD wShowWindow)
{
	STARTUPINFO stInfo;
	PROCESS_INFORMATION prInfo;
	BOOL bResult;

	::ZeroMemory(&stInfo, sizeof(STARTUPINFO));
	stInfo.cb = sizeof(STARTUPINFO);
	stInfo.dwFlags=STARTF_USESHOWWINDOW;
	stInfo.wShowWindow=SW_SHOWNORMAL;

	CString tmp;
	tmp.Format(_T("%s %s"), exe, parameters);

	bResult = ::CreateProcess(NULL, tmp.GetBuffer(1024), NULL, NULL, FALSE, 
		NORMAL_PRIORITY_CLASS, NULL, NULL, &stInfo, &prInfo);
	tmp.ReleaseBuffer();
	if (bResult) 
	{
		::CloseHandle (prInfo.hThread);
		MessageLoop(&prInfo.hProcess, 1);
		::CloseHandle (prInfo.hProcess);
	}

	return bResult;
}

BOOL ShellExec(CString exe, CString parameters, CString directory, WORD wShowWindow)
{
	SHELLEXECUTEINFO execInfo;
	BOOL bResult;

	::ZeroMemory(&execInfo, sizeof(SHELLEXECUTEINFO));
	execInfo.cbSize = sizeof(SHELLEXECUTEINFO);
	execInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
	execInfo.lpFile = exe;
	execInfo.lpParameters = parameters;
	execInfo.lpDirectory = directory;
	execInfo.nShow = (int)wShowWindow;
	bResult = ::ShellExecuteEx(&execInfo);

	if (bResult) 
	{
		MessageLoop(&execInfo.hProcess, 1);
		::CloseHandle (execInfo.hProcess);
	}
	return bResult;
}

/////////////////////////////////////////////////////////////////////////////
// CWizardSheet

IMPLEMENT_DYNAMIC(CWizardSheet, CPropertySheetEx)

CWizardSheet::CWizardSheet(CWnd* pWndParent)
{
	// Add all of the property pages here.  Note that
	// the order that they appear in here will be
	// the order they appear in on screen.  By default,
	// the first page of the set is the active one.
	// One way to make a different property page the 
	// active one is to call SetActivePage().

	m_strURL = _T("");
	m_strPatch = _T("");

	AddPage(&m_Page1);
	AddPage(&m_Page2);
	AddPage(&m_Page3);
//	AddPage(&m_Page4);

	m_psh.dwFlags |= PSH_WIZARD97|PSH_HEADER;
	m_psh.dwFlags &= ~PSH_HASHELP;

	m_psh.dwFlags |= PSH_WIZARD97|PSH_WATERMARK|PSH_HEADER;
	m_psh.pszbmWatermark = MAKEINTRESOURCE(IDB_BITMAP1);
	m_psh.pszbmHeader = MAKEINTRESOURCE(IDB_BITMAP2);
	// Step 2: Fix the problem to show images
	m_psh.hInstance = AfxGetInstanceHandle();

	//GetActiveIndex();
}



CWizardSheet::CWizardSheet(UINT nIDCaption, CWnd* pParentWnd,
							UINT iSelectPage, HBITMAP hbmWatermark,
							HPALETTE hpalWatermark, HBITMAP hbmHeader)
: CPropertySheetEx(nIDCaption, pParentWnd, iSelectPage,
					hbmWatermark, hpalWatermark, hbmHeader)
{
	m_strURL = _T("");
	m_strPatch = _T("");

	SetWizardMode();

	AddPage(&m_Page1);
	AddPage(&m_Page2);
	AddPage(&m_Page3);
//	AddPage(&m_Page4);

	m_psh.dwFlags |= PSH_WIZARD97|PSH_WATERMARK|PSH_HEADER;
	m_psh.dwFlags &= ~PSH_HASHELP;

	m_psh.hInstance = AfxGetInstanceHandle();
}

CWizardSheet::CWizardSheet(LPCTSTR pszCaption, CWnd* pParentWnd,
							UINT iSelectPage, HBITMAP hbmWatermark,
							HPALETTE hpalWatermark, HBITMAP hbmHeader)
: CPropertySheetEx(pszCaption, pParentWnd, iSelectPage,
					hbmWatermark, hpalWatermark, hbmHeader)
{
	m_strURL = _T("");
	m_strPatch = _T("");

	SetWizardMode();

	AddPage(&m_Page1);
	AddPage(&m_Page2);
	AddPage(&m_Page3);
//	AddPage(&m_Page4);

	m_psh.dwFlags |= PSH_WIZARD97|PSH_WATERMARK|PSH_HEADER;
	m_psh.dwFlags &= ~PSH_HASHELP;

	m_psh.hInstance = AfxGetInstanceHandle();
}

CWizardSheet::~CWizardSheet()
{
}


BEGIN_MESSAGE_MAP(CWizardSheet, CPropertySheetEx)
	//{{AFX_MSG_MAP(CWizardSheet)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWizardSheet message handlers

void CWizardSheet::SetDialog(LPCTSTR lpszURL, LPCTSTR lpszPatch)
{
	m_strURL = lpszURL;
	m_strPatch = lpszPatch;
}

UINT CWizardSheet::ThreadFunc(LPVOID pParam)
{
	m_Page3.m_bProc1 = m_Page3.m_bProc2 = m_Page3.m_bProc3 = m_Page3.m_bProc4 = 0;
	m_Page3.UpdateData(false);

	m_Page3.m_prog.SetPos(0);
	CStringArray Arr;
	CString strRead;
	try
	{
		CInternetSession Is;
		Is.SetOption(INTERNET_OPTION_SEND_TIMEOUT, 3000);

		CStdioFile *pFile = NULL;
		pFile = Is.OpenURL(m_strURL + UPDATE_LIST);
		if(pFile)
		{	
//-- by iknow... 2007.4.9 --// 용량 체크시간 때문에 용량별도 기입으로 재수정...
			while(pFile->ReadString(strRead) == TRUE)	
				Arr.Add(strRead);
			pFile->Close();
			delete pFile;
			//m_ulDownMax = 0;
			//while(pFile->ReadString(strRead) == TRUE)
			//{		
			//	CFileStatus stat;
			//	CStdioFile *pFitem = NULL;
			//	pFitem = Is.OpenURL(m_strURL + strRead);
			//	if (pFile && pFitem->GetStatus(stat))
			//	{
			//		m_ulDownMax += stat.m_size;
			//		Arr.Add(strRead);
			//	}
			//	if (pFitem)
			//		pFitem->Close();
			//}
			//pFile->Close();
			//delete pFile;
		}		
		Is.Close();
	}
	catch(CException *e)
	{
		e->Delete();
		return 0;
	}
	m_Page3.m_bProc1 = 1;
	m_Page3.UpdateData(false);	// 목록 얻기 완료...

	// 정보 보내기.
	m_Page3.m_prog.SetRange(0, 100);
	m_Page3.m_prog.SetPos(100);
	TransUserData();
	m_Page3.m_bProc2 = 1;
	m_Page3.UpdateData(false);	// 정보 전송 완료...


	m_Page3.m_prog.SetRange(0, 100);
	m_Page3.m_prog.SetPos(0);
	m_nAccum = m_nCurrent = 0;

//-- by iknow... 2007.4.9 --// 용량 체크시간 때문에 용량별도 기입으로 재수정...
	m_ulDownMax = _ttol(Arr.GetAt(0));  
	TCHAR szTempPath[_MAX_PATH] = {0};
	DWORD dwRet = GetTempPath(_MAX_PATH, szTempPath);
	if (dwRet==0)
	{
		AfxMessageBox(_T("다운로드 경로를 얻을수 없습니다."));
		return 0;
	}
	CString strDown(szTempPath);

	int i, count = Arr.GetSize();
//-- by iknow... 2007.4.9 --// 용량 체크시간 때문에 용량별도 기입으로 재수정...
	for(i=1;i<count;i++) {		// 	for(i=0;i<count;i++) {
		CString url = m_strURL + Arr.GetAt(i);
		CString dest = strDown + Arr.GetAt(i);

		DownloadFiles(this->GetSafeHwnd(), url, dest);

		CFile file;
		file.Open(dest, CFile::modeRead);
		ULONG ulLen = file.GetLength();
		m_nCurrent = (int) ((double)ulLen * 100 / m_ulDownMax);
		file.Close();
		m_nAccum += m_nCurrent;
	}
	m_Page3.m_bProc3 = 1;
	m_Page3.UpdateData(false);	// 다운로드 완료....

//-- by iknow... 2007.4.9 --// 패치 파일 직접 실행으로 수정...
	CString strExePath = _T("\"") + strDown + Arr.GetAt(1) + _T("\"");
	CString strParam = _T("/S");
	BOOL bRet = ExecuteEXE(strExePath, strParam, SW_SHOWNORMAL);	
	if (!bRet)
	{
		AfxMessageBox(_T("다시 한번 패치를 시도합니다."));
		bRet = ShellExec(Arr.GetAt(1), strParam, strDown, SW_SHOWNORMAL);
	}
	if (!bRet)
	{
		m_Page3.m_bViewInfo = FALSE;
		m_Page3.UpdateData(false);
		AfxMessageBox(_T("더 이상 업데이트를 진행할 수 없습니다."));
		return 0;
	}
	m_Page3.m_bProc4 = 1;
	m_Page3.UpdateData(false);
	SetWizardButtons(PSWIZB_FINISH);



	//// Unzip...	
	//m_Page3.m_prog.SetRange(0, 100);
	//m_Page3.m_prog.SetPos(0);
	//m_nAccum = m_nCurrent = 0;
	//ULONGLONG zipsize = 0;
	//CalcFileSize(strDown, zipsize);
	//CString strUnzip = acpxLocation() + _T("\\TemporaryFiles\\Unzip\\");
	////-- by iknow... 2007.4.9 --// 용량 체크시간 때문에 용량별도 기입으로 재수정...
	//for(i=1;i<count;i++) {		//	for(i=0;i<count;i++) {
	//	CString strFile = strDown + Arr.GetAt(i);
	//	CFile file;
	//	file.Open(strFile, CFile::modeRead);
	//	ULONG ulLen = file.GetLength()/1024;
	//	//-- by iknow... 2005.7.5 --//	zipsize 가 작을경우 에러 수정..
	//	if (zipsize!=0)
	//		m_nCurrent = (int) (ulLen*100)/zipsize;
	//	else
	//		m_nCurrent = 0;
	//	file.Close();
	//	if (!ProcessUnzip(strFile, strUnzip))		//if (!XUnzip(strFile, strUnzip))
	//		return 0;	// 실패시 종료.
	//	m_nAccum += m_nCurrent;
	//}
	//// Copy...
	//ULONGLONG totalsize = 0;
	//CalcFileSize(strUnzip, totalsize);
	//m_Page3.m_prog.SetRange32(0, (int)totalsize);
	//m_Page3.m_prog.SetPos(0);
	//CopyFiles(strUnzip, acpxLocation(), &m_Page3.m_prog);
	//m_Page3.m_bProc4 = 1;
	//m_Page3.UpdateData(false);		// 파일 복사 완료..
	//strTemp.TrimRight(_T('\\'));	//
	//DeleteFolder(strTemp);			// Temp폴더 삭제..
	//acpxSetPatch(m_strPatch);	// 업데이트 레지스트리 입력.
	//SetWizardButtons(PSWIZB_FINISH);
	return 1;
}
