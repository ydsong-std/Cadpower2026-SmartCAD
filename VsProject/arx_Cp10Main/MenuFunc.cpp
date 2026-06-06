// made by lado

#include "stdafx.h"
#include "stdarx.h"
//#include "acad15.h"
//#include "acad15_i.c"
#include "resource.h"
#include "MenuFunc.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpCoVariable.h"
#include "CpCoMenuGroup.h"
//#include "CpTokenizer.h"	//-- by iknow... 2006.5.15 --//


bool GetMainMenuGroup(const TCHAR* pszExcept, TCHAR* pszMenuGroup, int &nCount);


//-- by iknow... 2005.7.7 --//
TCHAR g_szCpMenu1[32] = {0};
//TCHAR g_szCpMenu2[32] = {0};
TCHAR g_szAcMenu[32] = {0};

TCHAR *g_pszMenuArr[] = {g_szCpMenu1, /*g_szCpMenu2,*/ g_szAcMenu, NULL};

/////////////////////////////////////////////////////////////////////////////

void SetMenuChgState(int nVal)	// 현재메뉴 표시항목 비활성화 표시...
{
	if (nVal==-1)	return;

	for (int i=0;;i++) 
	{
		if (g_pszMenuArr[i]==NULL)	break;		// 메뉴 갯수 카운팅...
		TCHAR szBuf[_MAX_PATH] = {0};
		_stprintf(szBuf, _T("G%s.ID_CP_MenuChg%d="), g_szCpMenu1, i+1);
		if (nVal==i)
			_tcscat(szBuf, _T("~"));
		ads_menucmd(szBuf);
	}
}

void SetCurrentMenu(int nVal)
{
	CpCoVariable varMenuFile(_T("StartUp\\MenuFile"));

	for (int i=0;;i++) 
	{
		if (g_pszMenuArr[i]==NULL)	break;
		if (i==nVal)
			varMenuFile = g_pszMenuArr[nVal];
	}	
}

int GetCurrentMenu()
{
	CpCoVariable varMenuFile(_T("StartUp\\MenuFile"));
	if (varMenuFile.Type())
	{
		for (int i=0;;i++) 
		{
			if (g_pszMenuArr[i]==NULL)	break;
			if (_tcsicmp(g_pszMenuArr[i], (const TCHAR*)varMenuFile)==0)
				return i;
		}
	}
	return -1;
}

//////////////////////////////////////////////////////////////////////////

void LoadMenuFunc(int nVal)
{
	CString strCmd;
	int i;
	for (i=0;;i++) 
	{
		if (g_pszMenuArr[i]==NULL)	break;
		for (int j=1; j<=14; j++) 
		{
			strCmd.Format(_T("G%s.pop%d=-"), g_pszMenuArr[i], j); // script에 space가 있으면 안된다... 
			ads_menucmd(strCmd);
		}
	}

	for (i=1; i<=14; i++)
	{						
		strCmd.Format(_T("P%d=+%s.pop%d"), i, g_pszMenuArr[nVal], i);
		ads_menucmd(strCmd);
	}

	// 작업공간 전환시 항목 중복 방지... =+ -> +
	for (i=0;;i++) 
	{
		if (g_pszMenuArr[i]==NULL)	break;
		strCmd.Format(_T("G%s.pop16=-"), g_pszMenuArr[i]);
		ads_menucmd(strCmd);
	}
	strCmd.Format(_T("P24=+%s.pop16"), g_szCpMenu1);
	ads_menucmd(strCmd);

	// 현재메뉴 표시항목 비활성화 표시...
	SetMenuChgState(nVal);
}

//-- by iknow... 2006.7.4 --// AC2007  작업 공간 전환시 메뉴 모두 나왔을때 사용함수..
void UnLoadMenuFunc(int nVal)
{
	CString strCmd;
	int i;
	for (i=0;;i++) 
	{
		if (g_pszMenuArr[i]==NULL)	break;
		if (i==nVal)	continue;			// 현재 메뉴이면 내리지 않음...	
		for (int j=1; j<=14; j++) 
		{
			strCmd.Format(_T("G%s.pop%d=-"), g_pszMenuArr[i], j); // script에 space가 있으면 안된다... 
			ads_menucmd(strCmd);
		}
	}

	// 작업공간 전환시 항목 중복 방지... =+ -> +
	for (i=0;;i++) 
	{
		if (g_pszMenuArr[i]==NULL)	break;
		strCmd.Format(_T("G%s.pop16=-"), g_pszMenuArr[i]);
		ads_menucmd(strCmd);
	}

	strCmd.Format(_T("P24=+%s.pop16"), g_szCpMenu1);
	ads_menucmd(strCmd);
}


// 캐드파워 메뉴1 표시...
void CpLoadMenu1()	
{
	SetCurrentMenu(0);
	LoadMenuFunc(0);	
	
	CString strCmd;
	strCmd.Format(_T("G%s.pop12=-"), g_szAcMenu);
	ads_menucmd(strCmd);
}


// 오토캐드 메뉴 표시...
void CpLoadMenu3()	
{	
	SetCurrentMenu(2);
	LoadMenuFunc(2);
}


bool IsLoadProuctMenu()
{
	for (int i=0;;i++) 
	{
		if (g_pszMenuArr[i]==NULL)	break;
		if (!acedIsMenuGroupLoaded(g_pszMenuArr[i]))	return false;
	}
	return true;
}

//////////////////////////////////////////////////////////////////////////


void MNUupdate()
{
	CString msg;	//-- by iknow... 2005.8.24 --// 명칭수정..
	msg.Format(_T("%s 기본메뉴를 초기화하여 적재 하시겠습니까?\
			   \n\n메뉴 및 도구막대 중 사용자가 임의로 수정한 내용은 모두 손실됩니다!     "), acpxProductName());
	if (AfxMessageBox(msg, MB_ICONQUESTION | MB_YESNO)!=IDYES)	return;

	// 없앨까?
	CpCoVariable varMnu(_T("StartUp\\MenuFile"));		// 1. 기본 MNU 변경. 
	varMnu = g_szCpMenu1;

	ReloadProductMenuSet();
}

void ReloadProductMenuSet()
{
	// 2002에서 생성된 MNC... 등의 파일은 2006 에서 로딩시 에러를 유발.
	// 마이너 상위버전에서 생성된 파일이 하위버전에서 문제를 발생시키는 경우 있음...
	// mnu 의 위치를 acpxDataLocation() -> acpxDataLocation(3) 이동..

	CString strCpPath = acpxDataLocation(3) + _T("\\");
	CString strAcPath;
	VarGetString(_T("MENUNAME"), strAcPath);
	int nPos = strAcPath.ReverseFind(_T('\\'));
	if (nPos > 0)
		strAcPath = strAcPath.Left(nPos + 1);

	// 입력에서 생략되므로 \ 를 / 로 수정한다.  
	CString strAcPathCm = strAcPath;
	strAcPathCm.Replace(_T('\\'), _T('/'));
	CString strCpPathCm = strCpPath;
	strCpPathCm.Replace(_T('\\'), _T('/'));



	//{		
	if (acedIsMenuGroupLoaded(g_szCpMenu1))
		ads_command(RTSTR, _T("CuiUnload"), RTSTR, g_szCpMenu1, 0);
	//if (cp_acedIsMenuGroupLoaded(g_szCpMenu2))
	//	ads_command(RTSTR, _T("CuiUnload"), RTSTR, g_szCpMenu2, 0);


	::DeleteFile(strCpPath + g_szCpMenu1 + _T(".MNR"));
	//::DeleteFile(strCpPath + g_szCpMenu2 + _T(".MNR"));
#ifdef _HCHCAD	//-- by iknow... 2005.11.18 --//	
	::DeleteFile(acpxDataLocation() + _T("\\HchElec\\HCHELEC.CUIX"));
	::DeleteFile(acpxDataLocation() + _T("\\HchElec\\HCHELEC.MNR"));
	::DeleteFile(acpxDataLocation() + _T("\\HchMech\\HCHMECH.CUIX"));
	::DeleteFile(acpxDataLocation() + _T("\\HchMech\\HCHMECH.MNR"));
#endif

	//AfxMessageBox(strCpPathCm);
	ads_command(RTSTR, _T("CuiLoad"), RTSTR, CString(g_szAcMenu) + _T(".cui"), 0); 	
	ads_command(RTSTR, _T("CuiLoad"), RTSTR, strCpPathCm + g_szCpMenu1 + _T(".CUIX"), 0);
	//ads_command(RTSTR, _T("CuiLoad"), RTSTR, strCpPathCm + g_szCpMenu2 + _T(".CUIX"), 0);


	::CopyFile(strCpPath + g_szCpMenu1 + _T(".CUIX"), strAcPath + g_szCpMenu1 + _T(".CUIX"), FALSE);
	::CopyFile(strCpPath + g_szCpMenu1 + _T(".MNR"), strAcPath + g_szCpMenu1 + _T(".MNR"), FALSE);
	::CopyFile(strCpPath + g_szCpMenu1 + _T(".DLL"), strAcPath + g_szCpMenu1 + _T(".DLL"), FALSE);
	//::CopyFile(strCpPath + g_szCpMenu2 + _T(".CUIX"), strAcPath + g_szCpMenu2 + _T(".CUIX"), FALSE);
	//::CopyFile(strCpPath + g_szCpMenu2 + _T(".MNR"), strAcPath + g_szCpMenu2 + _T(".MNR"), FALSE);
	//::CopyFile(strCpPath + g_szCpMenu2 + _T(".DLL"), strAcPath + g_szCpMenu2 + _T(".DLL"), FALSE);
//	}
//	else if (CPX::v2008<=AcInfoVersion() && AcInfoVersion() <= CPX::v2009) // 이전버전과는 달리 MENU 명령으로 전체 초기화 안됌..
//	{		
//		if (acedIsMenuGroupLoaded(g_szCpMenu1))
//			ads_command(RTSTR, _T("CuiUnload"), RTSTR, g_szCpMenu1, 0);
//		//if (cp_acedIsMenuGroupLoaded(g_szCpMenu2))
//		//	ads_command(RTSTR, _T("CuiUnload"), RTSTR, g_szCpMenu2, 0);
//
//		// 재로딩 전 이전 파일 삭제...
//		::DeleteFile(strCpPath + g_szCpMenu1 + _T(".MNR"));
//		//::DeleteFile(strCpPath + g_szCpMenu2 + _T(".MNR"));
//#ifdef _HCHCAD	//-- by iknow... 2005.11.18 --//	HCH 추가 메뉴 초기화 위해..
//		::DeleteFile(acpxDataLocation() + _T("\\HchElec\\HCHELEC.CUI"));
//		::DeleteFile(acpxDataLocation() + _T("\\HchElec\\HCHELEC.MNR"));
//		::DeleteFile(acpxDataLocation() + _T("\\HchMech\\HCHMECH.CUI"));
//		::DeleteFile(acpxDataLocation() + _T("\\HchMech\\HCHMECH.MNR"));
//#endif
//		// ac 및 cp 메뉴 로딩... ac는 경로 미지정.
//		ads_command(RTSTR, _T("CuiLoad"), RTSTR, g_szAcMenu, 0); // Menu -> CuiLoad 로 수정..(acad2007문제발생)			
//		ads_command(RTSTR, _T("CuiLoad"), RTSTR, strCpPathCm + g_szCpMenu1 + _T(".CUI"), 0);
//		//ads_command(RTSTR, _T("CuiLoad"), RTSTR, strCpPathCm + g_szCpMenu2 + _T(".MNU"), 0);
//
//		// 생성된 메뉴 파일을 오토캐드 설치 경로로 복사시킴..... 
//		// 16.2 에서 나중에 오토캐드만 실핸된 경우...메뉴 사라지는 현상 방지..
//		::CopyFile(strCpPath + g_szCpMenu1 + _T(".CUI"), strAcPath + g_szCpMenu1 + _T(".CUI"), FALSE);
//		::CopyFile(strCpPath + g_szCpMenu1 + _T(".MNR"), strAcPath + g_szCpMenu1 + _T(".MNR"), FALSE);
//		::CopyFile(strCpPath + g_szCpMenu1 + _T(".DLL"), strAcPath + g_szCpMenu1 + _T(".DLL"), FALSE);
//		//::CopyFile(strCpPath + g_szCpMenu2 + _T(".CUI"), strAcPath + g_szCpMenu2 + _T(".CUI"), FALSE);
//		//::CopyFile(strCpPath + g_szCpMenu2 + _T(".MNR"), strAcPath + g_szCpMenu2 + _T(".MNR"), FALSE);
//		//::CopyFile(strCpPath + g_szCpMenu2 + _T(".DLL"), strAcPath + g_szCpMenu2 + _T(".DLL"), FALSE);
//	}
//	else	// 2005 이하버전 의 경우.. MENU 명령으로 초기화
//	{
//		// 컴파일된 메뉴 항목을 제거해야 수정시 업데이트가 되며, 사전 오류방지..
//		::DeleteFile(strAcPath + g_szAcMenu + _T(".MNC"));	// ac메뉴 복사된 경우 처리해중.
//		::DeleteFile(strAcPath + g_szAcMenu + _T(".MNR"));
//		::DeleteFile(strAcPath + g_szAcMenu + _T(".MNS"));
//		::DeleteFile(strCpPath + g_szCpMenu1 + _T(".MNC"));  // cp메뉴1
//		::DeleteFile(strCpPath + g_szCpMenu1 + _T(".MNR"));
//		::DeleteFile(strCpPath + g_szCpMenu1 + _T(".MNS"));
//		//::DeleteFile(strCpPath + g_szCpMenu2 + _T(".MNC"));  // cp메뉴2
//		//::DeleteFile(strCpPath + g_szCpMenu2 + _T(".MNR"));
//		//::DeleteFile(strCpPath + g_szCpMenu2 + _T(".MNS"));
//
//		// ac 및 cp 메뉴 로딩... ac는 경로 미지정.
//		ads_command(RTSTR, _T("Menu"), RTSTR, CString(g_szAcMenu) + _T(".MNU"), 0);			
//		ads_command(RTSTR, _T("MenuLoad"), RTSTR, strCpPathCm + g_szCpMenu1 + _T(".MNU"), 0);
//		//ads_command(RTSTR, _T("MenuLoad"), RTSTR, strCpPathCm + g_szCpMenu2 + _T(".MNU"), 0);
//	}

	int nMenuNum = GetCurrentMenu();
	//if (2==nMenuNum)
	//	CpLoadMenu3();
	//else if (1==nMenuNum)
	//	CpLoadMenu2();
	//else
	//	CpLoadMenu1();		// 없거나 다른 모든 경우.. 캐드파워 1째 메뉴..

	if (1 == nMenuNum)
		CpLoadMenu3();
	else
		CpLoadMenu1();		// 없거나 다른 모든 경우.. 캐드파워 1째 메뉴..
}


bool GetMainMenuGroup(const TCHAR* pszExcept, TCHAR* pszMenuGroup, int &nCount)  
{
	LPCTSTR pRegKey = NULL;
#if (defined(_ACR19) || defined(_ACR23))
	pRegKey = acdbHostApplicationServices()->getMachineRegistryProductRootKey();
#else
	pRegKey = acrxProductKey();
#endif

	TCHAR regpath[128];  
	_stprintf(regpath, _T("%s\\Profiles"), pRegKey);  
	HKEY rProfile = NULL;
	TCHAR pszProfile[32] = {0};	// 2007.1 x64 Migration  
	DWORD dwCount = 32l * sizeof(TCHAR);	//-- by iknow... 2006.6.13 --// unicode 지원	* sizeof(TCHAR)
	if (::RegOpenKeyEx(HKEY_CURRENT_USER, regpath, 0, KEY_READ, &rProfile) == ERROR_SUCCESS) 
	{
		::RegQueryValueEx(rProfile, _T(""), 0, NULL, (BYTE*)pszProfile, &dwCount);  
		::RegCloseKey(rProfile);
	} 
	else
		return false;

	_stprintf(regpath, _T("%s\\Profiles\\%s\\General Configuration"), pRegKey, pszProfile);  
	HKEY rMenu = NULL;
	TCHAR pszMenu[_MAX_PATH] = {0};	// 2007.1 x64 Migration  
	dwCount = _MAX_PATH * sizeof(TCHAR);	//-- by iknow... 2006.6.13 --// unicode 지원	* sizeof(TCHAR)	
	if (::RegOpenKeyEx(HKEY_CURRENT_USER, regpath, 0, KEY_READ, &rMenu) == ERROR_SUCCESS) 
	{
		::RegQueryValueEx(rMenu, _T("MenuFile"), 0, NULL, (BYTE*)pszMenu, &dwCount);  
		::RegCloseKey(rMenu);
	} 
	else
		return false;

	bool bRet = false;
	if (_tcslen(pszMenu)>0)
	{  
		_tcscat(pszMenu, _T(".mnu"));  
		FILE *fp = _tfopen(pszMenu, _T("r"));  
		if (fp == NULL) return false;
		
		//-- by iknow... 2006.6.13 --// mnu 파일은 아스키 유지됨...
		char buf[256] = {0};	
		int nPopCnt = 0;
		while (!feof(fp)) 
		{
			fgets(buf, 256, fp);
			if (strstr(buf, "***MENUGROUP=")==buf) 
			{  
				char temp[32] = {0};  
				strcpy(temp, buf+13);  
				strtok(temp, " \t\n\r");	// spaces are not allowed in MenuGroup name.       
				if (stricmp(CT2A(pszExcept), temp)==0) 
					break;
				_tcscpy(pszMenuGroup, CA2T(temp));  
				bRet = true;
			}

			if (bRet && strstr(buf, "***POP")==buf) 
			{  
				//if (strstr(buf, "***POP17")==buf) break; // for R14...
				if (strstr(buf, "***POP500")==buf) break; //  for R15...  

				char temp[32] = {0};  
				strcpy(temp, buf+6);  
				strtok(temp, " \t\n\r");  
				nPopCnt = atoi(temp);
			}
		}
		if (bRet && nPopCnt>0) nCount = nPopCnt;
		fclose(fp);
	}
	return bRet;
}
