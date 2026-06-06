// made by lado

#include "StdAfx.h"
//#include "StdArx.h"
#include "VersionFunc.h"
//#include "CpReg.h"
#include "Resource.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.10 --//	refactoring...

extern HINSTANCE _hdllInstance;

//-- by iknow... 2004.12.10 --//	refactoring...		get_var_char -> get_var_char_
int get_var_char_(const TCHAR *var, TCHAR *value);  
bool GetMyPath(TCHAR * strPath);  
bool TranslateCmd(TCHAR * cmd);  
bool GetVersionInfo(TCHAR * filename, TCHAR * strVer);  
bool IterateARXFile(const TCHAR * cmdname, AcRxFunctionPtr pFunc, TCHAR * strVer);  

// This is command 'CpVer'
void CpVer() // lock check하지 않는 것으로 한다.
{
	ads_printf(_T("\nCADPOWER Version Information.."));  

	//-- by iknow... 2005.7.10 --//
	//if (!IsCpRegOpen()) {
	//	ads_printf("\nVersion 정보를 가져오는 데 실패하였습니다.");
	//	return;
	//}

	ads_printf(_T("\n>> %s Version : %s"), acpxProductName(), acpxProductVersion());  
	ads_printf(_T("\n>> Patch Version : %s"), acpxPatch());  
}

// This is command 'CpCmdVer'
void CmdVer() // lock check하지 않는 것으로 한다.
{
	// 투명 명령으로 실행되었을 경우, 현재 실행중인 명령 이름을 가져온다.
	TCHAR buf[133], curcmd[133], strVer[20];  

	if (get_var_char_(_T("CMDNAMES"), buf) != RTNORM) return;    
	size_t pos = _tcscspn(buf, _T("'"));  
	if (pos > 0 && pos < _tcslen(buf)) {  
		_tcsncpy(curcmd, buf, pos);  

		AcEdCommand *pCmd = acedRegCmds->lookupGlobalCmd(curcmd);
		if (pCmd == NULL) pCmd = acedRegCmds->lookupLocalCmd(curcmd);
		if (pCmd == NULL) {
			ads_printf(_T("\n명령어를 잘못 입력하였습니다!!"));  
			return;
		}

		AcRxFunctionPtr pFunc = pCmd->functionAddr();
		if (!IterateARXFile(pCmd->localName(), pFunc, strVer)) {
			ads_printf(_T("\n%s 명령이 아닙니다!!"), acpxProductName());
			return;
		}

		ads_printf(_T("\n>> 버전 : %s"), strVer);  
	}
	else { // 사용자 입력 받기
	//	while (1) { // 한번 수행 후 빠져나오는 것으로 한다.
		if (ads_getstring(0, _T("\n명령어 : "), curcmd) != RTNORM) return;    
			if (_tcslen(curcmd) < 1) return; // space나 enter를 쳤을 때..   

			// alias를 원래 명령으로 바꿔준다.
			TranslateCmd(curcmd); // PGP 파일이 없어도 명령이 계속 진행되도록 하자.

			AcEdCommand *pCmd = acedRegCmds->lookupGlobalCmd(curcmd);
			if (pCmd == NULL) pCmd = acedRegCmds->lookupLocalCmd(curcmd);
			if (pCmd == NULL) {
				ads_printf(_T("\n명령어를 잘못 입력하였습니다!!"));   
				//continue;
				return;
			}

			AcRxFunctionPtr pFunc = pCmd->functionAddr();
			if (!IterateARXFile(pCmd->localName(), pFunc, strVer)) {
				ads_printf(_T("\n%s 명령이 아닙니다!!"), acpxProductName());
				//continue;
				return;
			}

			ads_printf(_T("\n>> 버전 : %s"), strVer);  
	//	}
	}
}

int get_var_char_(const TCHAR *var, TCHAR *value)  
{
	struct resbuf rb;

	int rc = ads_getvar(var, &rb);
	if (rc == RTNORM) _tcscpy(value, rb.resval.rstring);  
	return rc;
}

// trailing back slash...
bool GetMyPath(TCHAR * strPath)
{
	TCHAR strFileName[_MAX_PATH];
	if (::GetModuleFileName((HMODULE)_hdllInstance, strFileName, _MAX_PATH) < 1 )
		return false;
	// DLL에서 INSTANCE Handle과 MODULE Handle은 동일하다.

	TCHAR Drive[_MAX_DRIVE];
	TCHAR Path[_MAX_PATH];
	TCHAR Filename[_MAX_FNAME];
	TCHAR Ext[_MAX_EXT];
	_tsplitpath(strFileName, Drive, Path, Filename, Ext);

	_tcscpy(strPath, Drive);
	_tcscat(strPath, Path);
	return true;
}


// PGP file Parcing...
bool TranslateCmd(TCHAR * cmd)
{
	TCHAR path[_MAX_PATH]={0};
	//Make pgp path
	if (!GetMyPath(path))	return false;

	_tcscat(path, _T("SmartCAD.PGP"));


	FILE *fp = _tfopen(path, _T("r"));
	if (fp == NULL)
	{
		CString msg;
		msg.Format(_T("PGP 파일을 열지 못했습니다.\n%s"), path);
		AfxMessageBox(msg, MB_ICONSTOP);
		return false;
	}

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	char buffer[2000]={0}, word[2000]={0}, func[2000]={0}, type[2000]={0};
	int len, i, j;
	bool bIsCPCmd = false;
	sprintf(type, "NONE");
	while (!feof(fp))
	{
		fgets(buffer, 2000, fp);
		len = strlen(buffer);

		//Key Kind 
		if (buffer[0] == ';') 
		{
			if (buffer[1] == '[') 
			{
				for (j=0, i=2; i<len && buffer[i] != ']'; i++, j++) 
					type[j] = buffer[i];
				type[j] = '\0';
				if (i != len) 
				{
					if (stricmp(type, "CADPOWER") == 0)
						bIsCPCmd = true;
					else
						bIsCPCmd = false;
				}
			}
		}
		
		if (bIsCPCmd && buffer[0] != ';') 
		{
			char *token=NULL;
			token = strtok(buffer, ", \t\n\r");
			i = 0;
			while (token) 
			{
				switch (i) 
				{
				case 0 : 
					strcpy(word, token); 
					break;
				case 1 : 
					if (*token == '*') 
						strcpy(func, token+1); 
					break;
				default : 
					break;
				}
				i++;
				token = strtok(NULL, ", \t\n\r");
			}

			if (stricmp(word, CT2A(cmd)) == 0) 
			{
				_tcscpy(cmd, CA2T(func));
				break;
			}
		}
	}
    fclose(fp);

	return true;
}

bool GetVersionInfo(TCHAR * filename, TCHAR * strVer)  
{
	CString strVersion = _T("");  
	TCHAR buf[_MAX_PATH];  
	_stprintf(buf, _T("%s\\%s"), acpxDataLocation(3), filename);  

	LPVOID pvResourceData = NULL; // Allocate language structure
	DWORD dwHandle = 0;
	DWORD dwResourceSize = ::GetFileVersionInfoSize(buf, &dwHandle);
	VS_FIXEDFILEINFO *pFileinfo = NULL;
	DWORD dwResult = 0;
	if (dwResourceSize) {
		pvResourceData = malloc(dwResourceSize);
		if (pvResourceData)
			if (::GetFileVersionInfo(buf, 0, dwResourceSize, pvResourceData) != FALSE) {
				UINT uiSize = 0;
				//pFileinfo = new VS_FIXEDFILEINFO;
				VS_FIXEDFILEINFO temp; pFileinfo = &temp;
				if(::VerQueryValue(pvResourceData, _T("\\"), (LPVOID *)(&pFileinfo), &uiSize) != FALSE) {  
					dwResult = pFileinfo->dwFileVersionMS;
					strVersion.Format(_T("%d.%d"), HIWORD(dwResult), LOWORD(dwResult));  
				}
				//delete pFileinfo; // 이렇게 하면 에러 난다.
			}
		free(pvResourceData);
	}

	if (strVersion != _T("")) {  
		_tcscpy(strVer, strVersion);  
		return true;
	}
	else return false;
}

// 문제점 또는 가정...
// 1. 각 명령어에 해당하는 주 함수들은 모두 export되어 있어야 한다.
// 2. cmdname이 그 해당 주 함수 이름과 일치해야 한다.(대소문자까지..)
// 3. 비교할 때 cmdname이 대소문자까지 정확히 맞아야 한다. <= 이건 해결했음
bool IterateARXFile(const TCHAR * cmdname, AcRxFunctionPtr pFunc, TCHAR * strVer)  
{
	TCHAR buf[_MAX_PATH];  
	CString filepath = acpxDataLocation(3)+_T("\\*.irx");  

	USES_CONVERSION;	//-- by iknow... 2006.5.22 --//
	CFileFind finder;
	BOOL bWorking = finder.FindFile(filepath);
    while (bWorking)
    {
        bWorking = finder.FindNextFile();
		_tcscpy(buf, finder.GetFileName());  

        HMODULE hModule = ::GetModuleHandle(buf);
		AcRxFunctionPtr pTempFunc 
			= (AcRxFunctionPtr)::GetProcAddress(hModule, CT2A(cmdname));	//-- by iknow... 2006.5.22 --//

		if (pTempFunc != NULL && pTempFunc == pFunc) 
			if (GetVersionInfo(buf, strVer)) return true;
    }

	return false;
}
