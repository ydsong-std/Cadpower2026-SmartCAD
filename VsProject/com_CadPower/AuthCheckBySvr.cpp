#include "stdafx.h"
#include "AuthCheckBySvr.h"
#include "MessageBox.h"

bool IsWindowNT();
CWnd* g_pWnd = NULL;

bool CAuthCheckBySvr::IsWindowNT()
{
	OSVERSIONINFO OSVersionInfo;

	OSVersionInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);

	GetVersionEx(&OSVersionInfo);

	return OSVersionInfo.dwPlatformId == VER_PLATFORM_WIN32_NT;
}

CAuthCheckBySvr::CAuthCheckBySvr()
{
}


CAuthCheckBySvr::~CAuthCheckBySvr()
{
}

CString CAuthCheckBySvr::CalcApplicationCode(LPCTSTR lpszHddId)
{
	//-- by iknow... 2007.4.30 --//  맥어드레스 병용을 위해 수정..
	CString strTmp(lpszHddId);
	strTmp.Replace(_T("-"), _T(""));
	strTmp.MakeReverse();
	while (strTmp.GetLength() < 9)
		strTmp += _T("0");
	strTmp = strTmp.Left(9) + AUTHO_POL_STR;
	return strTmp;
}

// 서버 권한 체크
BOOL CAuthCheckBySvr::IsEnableCadpower()
{
	if (acpxAuthoCode().CompareNoCase(L"") == 0)
	{
		// 권한코드 없으면 아직 등록 안된 상태
		return TRUE;
	}

	CString strDiskID;
	if (!GetMacAddress(strDiskID) || strDiskID.GetLength() < 9)
	{
		if (!GetHardDiskID(strDiskID)) return FALSE;
	}

	CString strAppCode1 = CalcApplicationCode(strDiskID);
	if (strAppCode1.CompareNoCase(acpxAppCode1()) != 0)
	{
		CMessageBox boxDlg;
		boxDlg.m_strMsg = L"현재 사용 PC는 인증 코드가 PC와 맞지 않는것으로 확인됩니다. \r\n계속 사용하시려면 고객센터(02-584-6480,02-577-1803) 연락부탁드립니다.";
		boxDlg.DoModal();
		return FALSE;
	}		

	CStringA strResult = GetServerCheck();					// 최근 버전이 나왔는지 체크...
	if (strResult.IsEmpty())
	{
		::OutputDebugString(L"서버와 통신 불가");
		return TRUE;	// 서버와 통신하여 아무 데이터를 못받아오면 그냥 실행토록 한다. 
	}


	if (strResult.Trim() == _T("1"))
	{
		::OutputDebugString(L"성공");
		return TRUE;
	}
	else if (strResult.Trim() == _T("9"))
	{
		CMessageBox boxDlg;
		boxDlg.m_strMsg = L"현재 사용 PC의 권한코드는 사용이 만료되었습니다. \r\n계속 사용하시려면 고객센터(02-584-6480,02-577-1803) 연락부탁드립니다.";
		boxDlg.DoModal();
	}
	else if (strResult.Trim() == _T("3"))
	{
		CMessageBox boxDlg;
		boxDlg.m_strMsg = L"PC 사용수가 이미 다 찼습니다. \r\n계속 사용하시려면 고객센터(02-584-6480,02-577-1803) 연락부탁드립니다.";
		boxDlg.DoModal();
		//L"PC 사용수가 이미 다 찼습니다. 계속 사용하려면 고객센터(02-577-1803) 연락부탁드립니다.";
									//L"현재 사용 PC의 권한코드는 사용이 만료되었습니다. 계속 사용하려면 고객센터(02-577-1803) 연락부탁드립니다.";
									//L"현재 사용 PC의 시리얼번호는 크랙으로 의심되어 사용이 제한됩니다. 계속 사용하려면 고객센터(02-577-1803) 연락부탁드립니다.";
	}
	else if (strResult.Trim() == _T("5"))
	{
		CMessageBox boxDlg;
		boxDlg.m_strMsg = L"현재 사용 PC의 시리얼번호는 크랙 및 불법복제로 의심되어 사용이 제한됩니다. \r\n계속 사용하시려면 고객센터(02-584-6480,02-577-1803) 연락부탁드립니다.";
		boxDlg.DoModal();
	}
	else if (strResult.Trim() == _T("2"))
	{
		CMessageBox boxDlg;
		boxDlg.m_strMsg = L"등록된 사용자가 없습니다. \r\n계속 사용하시려면 고객센터(02-584-6480,02-577-1803) 연락부탁드립니다.";
		boxDlg.DoModal();
	}
	else
	{
		::OutputDebugString(L"아예 안넘어옴?");
	}

	return FALSE;
}


BOOL CAuthCheckBySvr::CheckProcess()
{
	return IsEnableCadpower();
}

#include <Iphlpapi.h>
#pragma comment(lib, "iphlpapi.lib")

CStringW CAuthCheckBySvr::getMACAddress() {
	PIP_ADAPTER_INFO AdapterInfo;
	DWORD dwBufLen = sizeof(IP_ADAPTER_INFO);
	char *mac_addr = (char*)malloc(18);

	AdapterInfo = (IP_ADAPTER_INFO *)malloc(sizeof(IP_ADAPTER_INFO));
	if (AdapterInfo == NULL) {
		printf("Error allocating memory needed to call GetAdaptersinfo\n");
		free(mac_addr);
		return ""; // it is safe to call free(NULL)
	}

	// Make an initial call to GetAdaptersInfo to get the necessary size into the dwBufLen variable
	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == ERROR_BUFFER_OVERFLOW) {
		free(AdapterInfo);
		AdapterInfo = (IP_ADAPTER_INFO *)malloc(dwBufLen);
		if (AdapterInfo == NULL) {
			printf("Error allocating memory needed to call GetAdaptersinfo\n");
			free(mac_addr);
			return "";
		}
	}

	if (GetAdaptersInfo(AdapterInfo, &dwBufLen) == NO_ERROR) {
		// Contains pointer to current adapter info
		PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo;
		do {
			// technically should look at pAdapterInfo->AddressLength
			//   and not assume it is 6.
			sprintf(mac_addr, "%02X:%02X:%02X:%02X:%02X:%02X",
				pAdapterInfo->Address[0], pAdapterInfo->Address[1],
				pAdapterInfo->Address[2], pAdapterInfo->Address[3],
				pAdapterInfo->Address[4], pAdapterInfo->Address[5]);
			//printf("Address: %s, mac: %s\n", pAdapterInfo->IpAddressList.IpAddress.String, mac_addr);
			// print them all, return the last one.
			// return mac_addr;

			//printf("\n");
			pAdapterInfo = pAdapterInfo->Next;
		} while (pAdapterInfo);
	}
	free(AdapterInfo);

	CStringW strMacAddr(mac_addr);
	free(mac_addr);
	return strMacAddr;
}

BOOL CAuthCheckBySvr::GetMacAddress(CString& strMacAddress)
{
	DWORD MACaddress = 0;
	IP_ADAPTER_INFO AdapterInfo[16];       // Allocate information
	// for up to 16 NICs
	DWORD dwBufLen = sizeof(AdapterInfo);  // Save memory size of buffer

	DWORD dwStatus = GetAdaptersInfo(      // Call GetAdapterInfo
		AdapterInfo,                 // [out] buffer to receive data
		&dwBufLen);                  // [in] size of receive data buffer

	//assert(dwStatus == ERROR_SUCCESS);  // Verify return value is

	if (dwStatus != ERROR_SUCCESS)	return FALSE;
	// valid, no buffer overflow

	PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo; // Contains pointer to
	// current adapter info

	if (pAdapterInfo) //do 
	{
		if (MACaddress == 0)
			MACaddress = pAdapterInfo->Address[5] + pAdapterInfo->Address[4] * 256 +
			pAdapterInfo->Address[3] * 256 * 256 +
			pAdapterInfo->Address[2] * 256 * 256 * 256;
		char szBuf[256] = { 0 };
		sprintf(szBuf, "%02X-%02X-%02X-%02X-%02X-%02X", pAdapterInfo->Address[0], pAdapterInfo->Address[1],
			pAdapterInfo->Address[2], pAdapterInfo->Address[3], pAdapterInfo->Address[4], pAdapterInfo->Address[5]);

		strMacAddress = CA2T(szBuf);

		if (!strMacAddress.IsEmpty())	return TRUE;
		//pAdapterInfo = pAdapterInfo->Next;    // Progress through linked list
	}
	//while(pAdapterInfo);                    // Terminate if last adapter
	return FALSE;
}

BOOL CAuthCheckBySvr::GetHardDiskID(CString& strDiskID)
{
	//-- by iknow... 2007.1.9 --//
	strDiskID = acpxHddID();
	if (strDiskID.GetLength() < 10)
		strDiskID.Format(_T("5968742136"));	 //-- by iknow... 2007.4.30 --// 숫자로 갱신..
	else
		strDiskID = strDiskID.Right(10);
	//long result = acpxHddIdNum();	//	long result = getHardDriveComputerID();
	//if (result>0) strDiskID.Format(_T("%07x"), result); // 7자리를 지켜야 함...
	//else strDiskID.Format(_T("3a54de2")); // for SCSI Drive...
//
	return TRUE;
}

// Connect Server
CStringA CAuthCheckBySvr::GetServerCheck()
{
	// 1. 정식 사용자 체크 진행 하여. 서버주소 전송.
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
	strBuf = _T("SOFTWARE\\ITCKR");

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rAC1(strBuf, HKEY_LOCAL_MACHINE, TRUE);
	if (HKEY(rAC1)) {
		_tcscat(szData, _T("&a_cver="));
		_tcscat(szData, rAC1.GetString(_T("CurVer")));

		_tcscat(szData, _T("&a_ver="));
		strBuf0 = rAC1.GetNextKey(TRUE);
		while (!strBuf0.IsEmpty()) {	 // 14.0....
			strBuf1 = strBuf + _T("\\") + strBuf0;
			//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
			RegKey rAC2(strBuf1, HKEY_LOCAL_MACHINE, TRUE);
			if (HKEY(rAC2)) {
				strBuf2 = rAC2.GetNextKey(TRUE);
				while (!strBuf2.IsEmpty()) {	 // ACAD-12:409...				
					_tcscat(szData, strBuf2);
					_tcscat(szData, _T("|"));
					strBuf2 = rAC2.GetNextKey(FALSE);
				}
			}
			strBuf0 = rAC1.GetNextKey(FALSE);
		}
	}
	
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

	TCHAR szName[100] = { 0 };
	unsigned long dwLength = 100;
	GetComputerName(szName, &dwLength);
	_tcscat(szData, _T("&pc_nm="));
	_tcscat(szData, szName);

	ZeroMemory(szName, 100);
	GetUserName(szName, &dwLength);
	_tcscat(szData, _T("&user_nm="));
	_tcscat(szData, szName);

	//	설치 일자 정보
	TCHAR buf[32];
	::GetProfileString(_T("NCP Global"), strPname, _T("none"), buf, sizeof(buf));
	_tcscat(szData, _T("&p_setupdate="));
	_tcscat(szData, buf);

	//	HDDID 정보
	//_stprintf(buf, _T("%d"), acpxHddIdNum());
	_tcscat(szData, _T("&com_hardid="));
	_tcscat(szData, acpxHddID());		// 2007.1 x64 Migration buf->acpxHddID

										//	MACADDRESS 정보
	_tcscat(szData, _T("&com_macaddr="));
	_tcscat(szData, getMACAddress());		// 2018.10 Unicode Mac by ydsong

											// INI 파일에서 URL 및 객체명 얻기..
	CString strURL(_T("")), strChkObj(_T(""));
	CString strIni = acpxDataLocation() + _T("\\") + _T("LiveChk.info");
	_LoadPro(_T("SERVER"), _T("URL"), strURL, strURL, strIni);
	_LoadPro(_T("SERVER"), _T("CheckASP"), strChkObj, strChkObj, strIni);

	HttpFormSender sender(strURL, strChkObj);
	CStringA strReceive = "";
	DWORD ret = sender.sendForm(szData, strReceive);

	::OutputDebugStringA(strReceive);

	CString temoo = szData;

	if (ret<200 || ret>299)
		strReceive.Empty();
	return strReceive;
}

bool CAuthCheckBySvr::TransUserData()		// CString 사용시 이상 현상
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
	strBuf = _T("SOFTWARE\\ITCKR");

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey rAC1(strBuf, HKEY_LOCAL_MACHINE, TRUE);
	if (HKEY(rAC1)) {
		_tcscat(szData, _T("&a_cver="));
		_tcscat(szData, rAC1.GetString(_T("CurVer")));

		_tcscat(szData, _T("&a_ver="));
		strBuf0 = rAC1.GetNextKey(TRUE);
		while (!strBuf0.IsEmpty()) {	 // 14.0....
			strBuf1 = strBuf + _T("\\") + strBuf0;
			//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
			RegKey rAC2(strBuf1, HKEY_LOCAL_MACHINE, TRUE);
			if (HKEY(rAC2)) {
				strBuf2 = rAC2.GetNextKey(TRUE);
				while (!strBuf2.IsEmpty()) {	 // ACAD-12:409...				
					_tcscat(szData, strBuf2);
					_tcscat(szData, _T("|"));
					strBuf2 = rAC2.GetNextKey(FALSE);
				}
			}
			strBuf0 = rAC1.GetNextKey(FALSE);
		}
	}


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

										//	MACADDRESS 정보
	_tcscat(szData, _T("&com_macaddr="));
	_tcscat(szData, getMACAddress());		// 2018.10 Unicode Mac by ydsong

											//	SEND
	CString strURL(_T("")), strUpdObj(_T(""));
	CString strIni = acpxDataLocation() + _T("\\") + _T("LiveChk.info");
	_LoadPro(_T("SERVER"), _T("URL"), strURL, strURL, strIni);
	_LoadPro(_T("SERVER"), _T("UpdateASP"), strUpdObj, strUpdObj, strIni);
	HttpFormSender sender(strURL, strUpdObj);
	CStringA strReceive = "";
	DWORD ret = sender.sendForm(szData, strReceive);

	if (ret<200 || ret>299)
		return false;
	return true;
}

BOOL CAuthCheckBySvr::DeleteFolder(const CString &strFolder)
{
	SHFILEOPSTRUCT FileOp = { 0 };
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