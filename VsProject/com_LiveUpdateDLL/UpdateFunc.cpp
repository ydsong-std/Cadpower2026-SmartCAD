// UpdateFunc.cpp : 해당 DLL의 초기화 루틴을 정의합니다.
//

#include "stdafx.h"
#include "UpdateFunc.h"
#include "UpdateFuncDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


//-- by iknow... 2007.4.16 --// 패치 형태 통합으로 수정...
//#include "./DynaZipDll/Dunzdll.h"
//#pragma comment(lib, "../DynaZipDll/dunzip32.lib")	//#pragma comment(lib, "./DynaZipDll/dunzip32.lib")


//#include "XUnzip.h"


//-- by iknow... 2004.07.02 --//
// 복사된 파일을 Additional DLL 에 추가하여 디버깅 
BOOL bZipInitialized;
BOOL bUnZipInitialized;
bool IsWindowNT();


//long getHardDriveComputerID();

CWnd* g_pWnd = NULL;

//
//	참고:
//
//		이 DLL이 MFC DLL에 대해 동적으로 링크되어 있는 경우
//		해당 DLL에서 내보내고 MFC로 호출하는 모든 함수의
//		시작 부분에
//		AFX_MANAGE_STATE 매크로가 들어 있어야 합니다.
//
//		예:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// 함수의 나머지 본문은 여기에 옵니다.
//		}
//
//		이 매크로는 MFC로 호출하기 전에
//		각 함수에 반드시 들어 있어야 합니다.
//		즉, 매크로는 함수의 첫 번째 문이어야 하며 
//		개체 변수의 생성자가 MFC DLL로
//		호출할 수 있으므로 개체 변수가 선언되기 전에
//		나와야 합니다.
//
//		자세한 내용은
//		MFC Technical Note 33 및 58을 참조하십시오.
//

// CUpdateFuncApp

bool IsWindowNT()
{
	OSVERSIONINFO OSVersionInfo;

	OSVersionInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

	GetVersionEx(&OSVersionInfo);

	return OSVersionInfo.dwPlatformId == VER_PLATFORM_WIN32_NT;
}

BEGIN_MESSAGE_MAP(CUpdateFuncApp, CWinApp)
END_MESSAGE_MAP()


// CUpdateFuncApp 생성

CUpdateFuncApp::CUpdateFuncApp()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
}


// 유일한 CUpdateFuncApp 개체입니다.

CUpdateFuncApp theApp;


// CUpdateFuncApp 초기화


HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// dll의 경로확인 위해 arx 처럼 사용.

BOOL CUpdateFuncApp::InitInstance()
{
	CWinApp::InitInstance();

	_hdllInstance = m_hInstance;	//-- by iknow... 2006.6.27 --//

	return TRUE;
}


//-- by iknow... 2006.6.29 --// AfxMessageBox 캡션이 오류로 표시되는 현상???
// 리소스에 AFX_IDS_APP_TITLE 로 추가시 원하는 이름으로 표시 가능...

//////////////////////////////////////////////////////////////////////////


BOOL IsExecuteTime()
{
	//	업데이트 체크 및 실행...
	bool	bActive;
	int		nFreq;
	CString strDate;
	CString strIni = acpxDataLocation() + _T("\\") + UPDATE_CFG_FILE;
	_LoadPro(_T("CONFIG"), _T("Activation"), (bool&)bActive, TRUE, strIni);
	_LoadPro(_T("CONFIG"), _T("Freqency"), (int&)nFreq, 7, strIni);
	_LoadPro(_T("CONFIG"), _T("LastCheck"), strDate, _T("2004.07.01"), strIni);

	CTime tCur = CTime::GetCurrentTime();
	CTime tBase(tCur.GetYear(), tCur.GetMonth(), tCur.GetDay(), 0 , 0, 0);
	
	CTime tLast(_ttoi(strDate.Left(4)), _ttoi(strDate.Mid(5,2)), _ttoi(strDate.Right(2)), 0 , 0, 0);
	CTimeSpan ts = tBase - tLast;
	CString strUrl;
	if (ts.GetDays() > 15)		// 락 업데이트...정보취득을 위해.	15일 이상시 강제 접속.
	{
		strUrl = GetServerUrl();
		strUrl += UPDATE_BONUS_FUNC;
		strUrl += _T("/");
		strUrl += UPDATE_BONUS_MODULE;

		CString strPath = acpxDataLocation() + _T("\\") + UPDATE_BONUS_MODULE;	
		//AfxMessageBox(strPath);
		HRESULT hr = URLDownloadToFile (NULL, strUrl, strPath, 0, NULL);			// 작게 만들것.
		if(hr==S_OK) 
		{
			typedef BOOL (*CallFunc) ();
			HINSTANCE hDll = NULL;
			hDll = ::LoadLibrary(strPath);
			if (hDll) 
			{				
				CallFunc lpCallFunc;
				lpCallFunc = (CallFunc)::GetProcAddress(hDll, UPDATE_BONUS_FUNC);			// 기능수행.
				if (lpCallFunc) 
				{
					BOOL ret = lpCallFunc();
				}
				::FreeLibrary(hDll);
			}
		}
	}

	if (!bActive)	return FALSE;				// 비활성화 경우 종료지점... 정보취득위해.

	if (nFreq >= 1 && ts.GetDays() < nFreq)		// 빈도가 1 이상일때.
		return FALSE;

	strDate.Format(_T("%4d.%2d.%2d"), tCur.GetYear(), tCur.GetMonth(), tCur.GetDay());
	_SavePro(_T("CONFIG"), _T("LastCheck"), strDate, strIni);

	return TRUE;
}

BOOL IsEnableUpdate(CString& rStrUrl, CString& rStrVer)
{
	//-- by iknow... 2005.7.5 --// test
	//	rStrUrl = ("http://patch.cadpoint.co.kr/CadPower/R12/Other/");
	//	rStrUrl = ("http://patch.cadpoint.co.kr/CadPowerLT/test/");

	rStrUrl = GetServerUrl();					// 최근 버전이 나왔는지 체크...
	if (!rStrUrl.IsEmpty())
	{
		rStrVer = GetLastPatch(rStrUrl);
		if (rStrVer == _T(""))	rStrVer  = _T("0");
		CString strVer = acpxPatch();
		if (strVer == _T(""))		strVer = _T("0");
		if (_tstof(strVer) < _tstof(rStrVer))
			return TRUE;
	}
	return FALSE;
}

BOOL UpdateProcess(BOOL bNoneMsg)
{
	CString strUrl, sVer;
	if (IsEnableUpdate(strUrl, sVer))
	{
		if (AfxMessageBox(_T("최신 업데이트가 발견되었습니다. 업데이트를 진행 하시겠습니까?"), MB_OKCANCEL|MB_ICONQUESTION)==IDOK)
		{
			AfxMessageBox(_T("반드시 CAD를 모두 종료하신후 진행하시기 바랍니다!!!"), MB_ICONEXCLAMATION);
			CWizardSheet dlg;
			dlg.SetDialog(strUrl, sVer);
			g_pWnd = &dlg;
			if (dlg.DoModal()==IDOK)
				return TRUE;
		}
	}
	else
	{
		if (bNoneMsg)
			AfxMessageBox(_T("사용 가능한 업데이트가 없습니다."));
	}
	return FALSE;
}


//////////////////////////////////////////////////////////////////////////


extern "C" __declspec(dllexport) BOOL AutoRunUpdate()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState( ));

	//AfxMessageBox("AutoRunUpdate Called...");
	//AfxMessageBox(acpxLocation());

	AfxEnableControlContainer();

	CString strUrl, sVer;
	if (IsExecuteTime())
		return UpdateProcess(FALSE);

	return FALSE;
}


extern "C" __declspec(dllexport) BOOL ExecuteUpdate()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState( ));

	//AfxMessageBox("ExecuteUpdate Called...");
	//AfxMessageBox(acpxLocation());

	AfxEnableControlContainer();

	return UpdateProcess(TRUE);
}


extern "C" __declspec(dllexport) BOOL ConfigUpdate()
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState( ));

	//AfxMessageBox("ConfigUpdate Called...");
	//AfxMessageBox(acpxLocation());

	AfxEnableControlContainer();

	CUpdateFuncDlg dlg;
	if (dlg.DoModal()==IDOK)
		return TRUE;
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////


CString GetLastPatch(const CString& strUrl)
{
	CString strFile = strUrl + UPDATE_LAST_VER;

	TCHAR szBuf[64] = {0};
	memset(szBuf, 0, sizeof(szBuf));	//-- by iknow... 2006.5.11 --// memset(szBuf, 0, 64);
	try
	{
		CInternetSession Is;
		Is.SetOption(INTERNET_OPTION_SEND_TIMEOUT, 3000);

		CStdioFile *pIf = NULL;
		pIf = Is.OpenURL(strFile);

		if(pIf)
		{			
			pIf->Read(szBuf, 64);
			pIf->Close();
			delete pIf;
		}
		Is.Close();
	}
	catch(CException *e)
	{
		e->Delete();
	}
	return szBuf;
}


// Connect Server
CStringA GetServerUrl()
{
	//	return _T("http://patch.cadpoint.co.kr/.../R11/Other/"); // test

	// 1. 정식 사용자 체크 진행 하여. 서버주소 전송.
	// 2. 간단한 사용자 현황 파악
	TCHAR szData[512] = {0};
	_tcscpy(szData, _T("p_ver="));
	_tcscat(szData, acpxProductName());		//-- by iknow... 2007.3.13 --//
	_tcscat(szData, _T("&p_ucode1="));
	_tcscat(szData, acpxAppCode1());
	_tcscat(szData, _T("&p_ucode2="));
	_tcscat(szData, acpxAppCode2());
	_tcscat(szData, _T("&p_authocd="));
	_tcscat(szData, acpxAuthoCode());
	_tcscat(szData, _T("&p_sn="));
	_tcscat(szData, acpxSerialNumber()); //-- by iknow... 2003.12.23 --// 새 인증에서 입력값저장 하는걸로 수정
//	_stprintf(buf, _T("%d"), acpxHddIdNum());	// 2007.1 x64 Migration
	_tcscat(szData, _T("&com_hardid="));
	_tcscat(szData, acpxHddID());	// 2007.1 x64 Migration buf->acpxHddID()


	// INI 파일에서 URL 및 객체명 얻기..
	CString strURL(_T("")), strChkObj(_T(""));
	CString strIni = acpxDataLocation() + _T("\\") + UPDATE_CFG_FILE;
	_LoadPro(_T("SERVER"), _T("URL"), strURL, strURL, strIni);
	_LoadPro(_T("SERVER"), _T("CheckASP"), strChkObj, strChkObj, strIni);

	CStringA strBuf;
	HttpFormSender sender(strURL, strChkObj);
	DWORD ret = sender.sendForm(szData, strBuf);

	CString temoo = szData;

	if(ret<200 || ret>299)
		strBuf.Empty();
	return strBuf;
}

bool TransUserData()		// CString 사용시 이상 현상
{
	TCHAR szData[5096];
	CString strBuf, strPname;

	_tcscpy(szData, _T("p_ver="));
	strPname = acpxProductName();				//-- by iknow... 2007.3.13 --//
	_tcscat(szData, strPname);
	_tcscat(szData, _T("&p_patchver="));
	_tcscat(szData, acpxPatch());
	_tcscat(szData, _T("&p_ucode1="));
	_tcscat(szData, acpxAppCode1());
	_tcscat(szData, _T("&p_ucode2="));
	_tcscat(szData, acpxAppCode2());
	_tcscat(szData, _T("&p_authocd="));
	_tcscat(szData, acpxAuthoCode());
	_tcscat(szData, _T("&p_sn="));
	_tcscat(szData, acpxSerialNumber()); //-- by iknow... 2003.12.23 --// 새 인증에서 입력값저장 하는걸로 수정

	//	HKEY_LOCAL_MACHINE AutoCAD 및 설치 정보.
	CString strBuf0, strBuf1, strBuf2;
	strBuf = _T("SOFTWARE\\Autodesk\\AutoCAD");

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rAC1(strBuf, HKEY_LOCAL_MACHINE, TRUE);
	if (HKEY(rAC1)) {
		_tcscat(szData, _T("&a_cver="));
		_tcscat(szData, rAC1.GetString(_T("CurVer")));

		_tcscat(szData, _T("&a_ver="));
		strBuf0 = rAC1.GetNextKey(TRUE);
		while(!strBuf0.IsEmpty()) {	 // 14.0....
			strBuf1 = strBuf + _T("\\") + strBuf0;
			//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
			RegKey rAC2(strBuf1, HKEY_LOCAL_MACHINE, TRUE);
			if (HKEY(rAC2)) {
				strBuf2 = rAC2.GetNextKey(TRUE);
				while(!strBuf2.IsEmpty()) {	 // ACAD-12:409...				
					_tcscat(szData, strBuf2);
					_tcscat(szData, _T("|"));
					strBuf2 = rAC2.GetNextKey(FALSE);	
				}
			}				
			strBuf0 = rAC1.GetNextKey(FALSE);
		}
	}

	strBuf = _T("SOFTWARE\\Autodesk\\AutoCAD LT");

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rLT1(strBuf, HKEY_LOCAL_MACHINE, TRUE);
	if (HKEY(rLT1)) {
		_tcscat(szData, _T("&lt_cver="));
		_tcscat(szData, rLT1.GetString(_T("CurVer")));

		_tcscat(szData, _T("&lt_ver="));
		strBuf0 = rLT1.GetNextKey(TRUE);
		while(!strBuf0.IsEmpty()) {	 // 14.0....
			strBuf1 = strBuf + _T("\\") + strBuf0;
			//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
			RegKey rLT2(strBuf1, HKEY_LOCAL_MACHINE, TRUE);
			if (HKEY(rLT2)) {
				strBuf2 = rLT2.GetNextKey(TRUE);
				while(!strBuf2.IsEmpty()) {	 // ACAD-12:409...				
					_tcscat(szData, strBuf2);
					_tcscat(szData, _T("|"));
					strBuf2 = rLT2.GetNextKey(FALSE);		
				}
			}				
			strBuf0 = rLT1.GetNextKey(FALSE);
		}
	}
	//	AfxMessageBox(szData);

	//	HKEY_CURRENT_USER 정보 
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey2(_T("SOFTWARE\\NCP Global\\UserInfo"), HKEY_CURRENT_USER, TRUE);
	if (HKEY(rKey2)) {
		_tcscat(szData, _T("&u_nm="));
		_tcscat(szData, rKey2.GetString(_T("Company User")));
		_tcscat(szData, _T("&c_nm="));
		_tcscat(szData, rKey2.GetString(_T("Company")));
		_tcscat(szData, _T("&u_tel="));
		_tcscat(szData, rKey2.GetString(_T("Company Phone")));
		rKey2.Close();
	}

	//	HKEY_LOCAL_MACHINE 윈도우 설치 정보 
	if (IsWindowNT())
		strBuf = _T("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion");
	else
		strBuf = _T("SOFTWARE\\Microsoft\\Windows\\CurrentVersion");

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rKey3(strBuf, HKEY_LOCAL_MACHINE, TRUE);
	if (HKEY(rKey3)) {
		_tcscat(szData, _T("&com_nm="));
		_tcscat(szData, rKey3.GetString(_T("RegisteredOwner")));
		_tcscat(szData, _T("&com_group="));
		_tcscat(szData, rKey3.GetString(_T("RegisteredOrganization")));
		_tcscat(szData, _T("&com_ver="));
		_tcscat(szData, rKey3.GetString(_T("ProductName")));
		rKey3.Close();
	}

	//	설치 일자 정보
	TCHAR buf[32];
	::GetProfileString(_T("NCP Global"), strPname, _T("none"), buf, sizeof(buf));
	_tcscat(szData, _T("&p_setupdate="));
	_tcscat(szData, buf);

	//	HDDID 정보
	//_stprintf(buf, _T("%d"), acpxHddIdNum());
	_tcscat(szData, _T("&com_hardid="));
	_tcscat(szData, acpxHddID());		// 2007.1 x64 Migration buf->acpxHddID

	//	SEND
	CString strURL(_T("")), strUpdObj(_T(""));
	CString strIni = acpxDataLocation() + _T("\\") + UPDATE_CFG_FILE;
	_LoadPro(_T("SERVER"), _T("URL"), strURL, strURL, strIni);
	_LoadPro(_T("SERVER"), _T("UpdateASP"), strUpdObj, strUpdObj, strIni);
	HttpFormSender sender(strURL, strUpdObj);
	CStringA strReceive;
	DWORD ret = sender.sendForm(szData, strReceive);

	if(ret<200 || ret>299)
		return false;
	return true;
}

void DownloadFiles(HWND hWnd, LPCTSTR lpszURL, LPCTSTR lpszPath)
{
	// 다운로드. 전체 목록 및 용량을 넘겨 받음.. 프로그래스 바에 현재 진행 상황 넘김..
	CBSCallbackImpl bsc(hWnd, NULL);
	const HRESULT hr = ::URLDownloadToFile(NULL, lpszURL, lpszPath, 0, &bsc);
}


// File process
void CalcFileSize(CString dir, ULONGLONG &size)
{
	struct _tfinddata_t c_file;
	long hFile;
	CString file, findfile;
	if (dir.Right(1) != _T("\\")) file.Format(_T("%s\\*.*"), dir);
	else file.Format(_T("%s*.*"), dir);

	hFile = _tfindfirst(file.GetBuffer(file.GetLength()), &c_file);
	if (hFile == -1L) return;
	do {
		findfile =  c_file.name;	// x64...
		if (c_file.attrib & _A_SUBDIR) {
			if (!findfile.CompareNoCase(_T(".")) || !findfile.CompareNoCase(_T("..")))
				continue;
			if (dir.Right(1) != _T("\\"))
				file.Format(_T("%s\\%s"), dir, findfile);
			else file.Format(_T("%s%s"), dir, findfile);
			CalcFileSize(file, size);
		} else {
			size += c_file.size/1024; //Kbytes 단위로...
		}
	} while (_tfindnext(hFile, &c_file) == 0);
	_findclose(hFile);
}

void MakeDir(CString Path)
{
	TCHAR drive[_MAX_DRIVE]={0};
	TCHAR dir[_MAX_DIR]={0};
	TCHAR fname[_MAX_FNAME]={0};
	TCHAR ext[_MAX_EXT]={0};

	if (Path.Right(1)==_T("\\")) Path = Path.Left(Path.GetLength()-1);
	_tsplitpath(Path, drive, dir, fname, ext);
	if (dir[0]) {
		CString mPath;
		mPath.Format(_T("%s%s"), drive, dir);
		MakeDir(mPath);
		_tmkdir(Path);
	}
}

void CopyFiles(CString dir, CString target, CProgressCtrl* prog)
{
	struct _tfinddata_t c_file;
	long hFile;
	CString file, findfile;
	if (dir.Right(1) != _T("\\")) file.Format(_T("%s\\*.*"), dir);
	else file.Format(_T("%s*.*"), dir);

	hFile = _tfindfirst(file.GetBuffer(file.GetLength()), &c_file);
	if (hFile == -1L) return;
	do {
		findfile =  c_file.name;	// x64...
		if (c_file.attrib & _A_SUBDIR) {
			if (!findfile.CompareNoCase(_T(".")) || !findfile.CompareNoCase(_T("..")))
				continue;
			if (dir.Right(1) != _T("\\")) 
				file.Format(_T("%s\\%s"), dir, findfile);
			else file.Format(_T("%s%s"), dir, findfile);
			//폴더 생성/////////////////////////////////////////
			CString makedir;
			if (target.Right(1) != _T("\\"))
				makedir.Format(_T("%s\\%s"), target, findfile);
			else makedir.Format(_T("%s%s"), target, findfile);
			_tmkdir(makedir);
			//////////////////////////////////////////////////////
			CopyFiles(file, makedir, prog);
		} else {
			CFileStatus rStatus; 
			if (dir.Right(1) != _T("\\")) 
				file.Format(_T("%s\\%s"), dir, findfile);
			else file.Format(_T("%s%s"), dir, findfile);
			CString newname;
			if (target.Right(1) != _T("\\"))
				newname.Format(_T("%s\\%s"), target, findfile);
			else newname.Format(_T("%s%s"), target, findfile);
			//기존에 존재하고 있으며 readOnly 모드일 경우...속성 해제.
			CFileFind ff;
			if (ff.FindFile(newname) && CFile::GetStatus(newname, rStatus)) {
				if (rStatus.m_attribute & 0x01) {
					rStatus.m_attribute &= 0xFE; //Off readOnly
					rStatus.m_attribute |= 0x20; //On write
					CFile::SetStatus(newname, rStatus);
				}
			}
			if (CopyFile(file.GetBuffer(file.GetLength()),
				newname.GetBuffer(newname.GetLength()), FALSE)) { //OverWrite
					if (CFile::GetStatus(newname, rStatus)) {
						if (rStatus.m_attribute & 0x01) {
							rStatus.m_attribute &= 0xFE; //Off readOnly
							rStatus.m_attribute |= 0x20; //On write
							CFile::SetStatus(newname, rStatus);
						}
					}
				}

				prog->OffsetPos(c_file.size/1024); //Kbytes 단위로...

		}
	} while (_tfindnext(hFile, &c_file) == 0);
	_findclose(hFile);
}

BOOL DeleteFolder(const CString &strFolder)
{
	SHFILEOPSTRUCT FileOp = {0};
	TCHAR szTemp[MAX_PATH];
	_tcscpy(szTemp, strFolder);
	szTemp[strFolder.GetLength() + 1] = NULL; // NULL문자가 두개 들어가야 한다.

	FileOp.hwnd = NULL;
	FileOp.wFunc = FO_DELETE;
	FileOp.pFrom = NULL;
	FileOp.pTo = NULL;
	FileOp.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI; // 확인메시지가 안뜨도록 설정
	FileOp.fAnyOperationsAborted = false;
	FileOp.hNameMappings = NULL;
	FileOp.lpszProgressTitle = NULL;

	FileOp.pFrom = szTemp;
	SHFileOperation(&FileOp);
	return true;
}


//-- by iknow... 2005.6.28 --//
//
//bool XUnzip(LPCTSTR lpctZipDPNE, LPCTSTR lpctExtractDPNE)
//{
//	SetCurrentDirectory(lpctExtractDPNE);
//	if (ZR_OK == UnzipItem(NULL, 0, (void*)lpctZipDPNE,0,ZIP_FILENAME))
//		return true;
//	return false;
//}




//-- by iknow... 2007.4.16 --// 패치 형태 통합으로 수정...

/////////////////////////////////////////////////////////////////////////////////////////////////
//	압축 라이브러리. - DYNAZIP
//BOOL PASCAL ZipMinorStatusCallback(LPTSTR szItem, long percent, void *lpMajorStatusData)
//{
//	// Place your Zip Minor Status Handling Code here
//	// Return TRUE if you want to cancel
//	if(percent == 0){
//		// AfxMessageBox(NULL, szItem, "Zipping", MB_OK);
//	}
//	return(FALSE);
//}
//BOOL PASCAL UnZipMajorStatusCallback(LPTSTR szItem, long percent, void *lpMajorStatusData)
//{
//	// Place your UnZip Major Status Handling Code here
//	// Return TRUE if you want to cancel
//
//	CWizardSheet *pDlg = (CWizardSheet *) g_pWnd;
//	if(pDlg == NULL) return FALSE;
//
//	pDlg->m_Page3.m_prog.SetPos((int) (pDlg->m_nCurrent * 0.01 * percent) + pDlg->m_nAccum); // pDlg->m_nUnzip 누적된 퍼센트.
//	pDlg->UpdateData(false);
//
//	return(FALSE);
//}
//BOOL PASCAL UnZipMinorStatusCallback(LPTSTR szItem, long percent, void *lpMajorStatusData)
//{
//	// Place your UnZip Minor Status Handling Code here
//	// Return TRUE if you want to cancel
//
//	return(FALSE);
//}


//
//bool ProcessUnzip(LPCTSTR lpctZipDPNE, LPCTSTR lpctExtractDPNE)
//{
//	int iResult;
//	UNZIPCMDSTRUCT ucs;
//	CString strZipFile;
//	CString strFileSpec;
//	CString strDestination;
//
//	//-- by iknow... 2005.6.28 --//
//	if(1){
//		//	if(DunzipThreadInit()){
//		//m_bCancel = FALSE;
//		// Set UCS to defaluts
//		ZeroMemory(&ucs, sizeof(UNZIPCMDSTRUCT));
//		ucs.unzipStructSize = sizeof(UNZIPCMDSTRUCT);
//		// Default index for named extraction is -1
//		ucs.index = -1;
//		// Set Zip File Name
//		strZipFile = lpctZipDPNE;
//		ucs.lpszZIPFile = (LPTSTR)(LPCTSTR)strZipFile;
//		// Set File Spec
//		strFileSpec = _T("*.*");
//		ucs.lpszFilespec = (LPTSTR)(LPCTSTR)strFileSpec;
//		// Set Destination
//		strDestination = lpctExtractDPNE;
//		ucs.lpszDestination = (LPTSTR)(LPCTSTR)strDestination;
//
//		// Set other options
//		ucs.recurseFlag = true;//m_RecurseUnZip.GetCheck();
//		ucs.overWriteFlag = true;//m_Overwrite.GetCheck();
//		//if(m_OverwriteRO.GetCheck()){
//		ucs.wUnzipSubOptions |= USO_OVERWRITE_RO;
//		//}
//		// Set the UnZip function to perform as UNZIP_EXTRACT 
//		ucs.function = UNZIP_EXTRACT;
//
//		// we don't want to extract any items that are just paths
//		ucs.noDirectoryItemsFlag = TRUE;
//		// setup to handle status callbacks
//		ucs.lpMajorStatus = (FARPROC)UnZipMajorStatusCallback;
//		ucs.lpMajorUserData = NULL;
//		ucs.lpMinorStatus = (FARPROC)UnZipMinorStatusCallback;
//		ucs.lpMinorUserData = NULL;
//		// Allows cancel during Minor Status callback
//		ucs.wUnzipSubOptions = USO_MINORCANCEL;
//
//		// Do Unzip
//		iResult = dunzip(&ucs);
//		// Handle Result
//		if(iResult != UE_OK){
//			AfxMessageBox(_T("Handle Error"));
//		}
//
//		//-- by iknow... 2005.6.28 --//
//		//		DunzipThreadDeInit();
//
//		return true;
//	}
//	else{
//		AfxMessageBox(_T("Zip Thread Error"));
//	}
//	return false;
//}

