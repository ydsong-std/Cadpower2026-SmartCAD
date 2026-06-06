#include "stdafx.h"
#include "cmdreactor.h"
#include "appinfo.h" // added by lado
//#include "ProfileFunc.h"	//-- by iknow... 2004.12.10 --//	refactoring...
#include "acutads.h"
//#include "CpVersion.h" // added by lado		//-- by iknow... 2004.12.10 --//	refactoring...
#include "ImportFunc.h" // added by lado

#include "cpcmd.h" //캐드 파워 명령어들 수록



//-- by iknow... 2003.10.21 --//
//	"CPCMDCNT.LOG" 에 "CRASH COUNT" 추가.
//	ARX 명령 비정상 종료시에 카운팅 할수 있도록.
//	modeless 대화상자는 이걸로 카운팅 안됌...


#define LOGFILE _T("CPCMDCNT.LOG")  

bool TranslateCmd(TCHAR * cmd);  

void CCmdReactor::commandWillStart(const TCHAR *pCmdStr)  
{
	//CString inifile = _GetINICAFile();
	CString inifile = acpxDataLocation(8) + _T("\\") + LOGFILE; // modified by lado     
	TCHAR title[256];  
	for (int i=0; _CpArxCmd[i][0] != _T('*'); i++) {  
		if (!_tcsicmp(_CpArxCmd[i], pCmdStr)) {  

			int data;   
			_tcscpy(title, _CpArxCmd[i]);  
//-- by iknow... 2003.10.21 --//
//			캐드 파워 명령 시작시 ++
			_LoadPro(_T("CRASH COUNT"), title, data, 0, inifile);  
			_SavePro(_T("CRASH COUNT"), title, ++data, inifile);    
//

//-- by iknow... 2005.7.6 --//
			//if (stricmp(_CpArxCmd[i], "DDSTART") && //DDSTART 명령 제외
			//	stricmp(_CpArxCmd[i], "StartUp") && //StartUp 명령 제외
			//	!IsAuthorized()) //권한 정보가 없다면......
			//	MessageDisplay();

			_LoadPro(_T("ARX COMMAND COUNT"), title, data, 0, inifile);  
			_SavePro(_T("ARX COMMAND COUNT"), title, ++data, inifile);  
			break;
		}
	}
}

void CCmdReactor::lispWillStart(const TCHAR *pCmdStr)  
{
	int index;
	//CString inifile = _GetINICAFile();
	CString inifile = acpxDataLocation(8) + _T("\\") + LOGFILE; // modified by lado     
	TCHAR title[256];  
	CString cmdstr, tmp;

	cmdstr = pCmdStr;  	// x64...
	index = cmdstr.Find(_T(':'));  
	if (index != -1) tmp = cmdstr.Right(cmdstr.GetLength()-index-1);
	else tmp = cmdstr;
	index = tmp.ReverseFind(_T(')'));  
	if (index != -1) cmdstr = tmp.Left(index);
	else cmdstr = tmp;

	for (int i=0; _CpLispCmd[i][0] != _T('*'); i++) {  
		if (!_tcsicmp(_CpLispCmd[i], cmdstr))  
		{ 
			//-- by iknow... 2005.7.6 --//
			//if (!IsAuthorized()) //권한 정보가 없다면......
			//	MessageDisplay();

			int data;  
			_tcscpy(title, _CpLispCmd[i]);  
			_LoadPro(_T("LISP COMMAND COUNT"), title, data, 0, inifile);  
			_SavePro(_T("LISP COMMAND COUNT"), title, ++data, inifile);
			break;  
		}
	}
}

//-- by iknow... 2003.10.21 --//
void CCmdReactor::commandCancelled (const TCHAR * cmdStr)  
{
	CString inifile = acpxDataLocation(8) + _T("\\") + LOGFILE;
	TCHAR title[256];  
	for (int i=0; _CpArxCmd[i][0] != _T('*'); i++) {  
		if (!_tcsicmp(_CpArxCmd[i], cmdStr)) {  
			int data;  
			_tcscpy(title, _CpArxCmd[i]);  
			_LoadPro(_T("CRASH COUNT"), title, data, 0, inifile);  
			_SavePro(_T("CRASH COUNT"), title, --data, inifile);  
			break;
		}
	}
}

void CCmdReactor::commandEnded(const TCHAR * cmdStr)  
{
	if (_tcsicmp(cmdStr, _T("LIBMAN")) == 0 || !_tcsicmp(cmdStr, _T("FINTEXT"))) {  
		//라이브러리 매니져에서 변환과정을 거치든 안거치든..
		//다음의 변수값을 재 초기화한다.
		struct resbuf rbb;
		rbb.restype = RTSHORT;
		rbb.resval.rint=1;
		ads_setvar(_T("ACADLSPASDOC"), &rbb);  
	}

//-- by iknow... 2003.10.21 --//
	CString inifile = acpxDataLocation(8) + _T("\\") + LOGFILE;  
	TCHAR title[256];  
	for (int i=0; _CpArxCmd[i][0] != _T('*'); i++) {  
		if (!_tcsicmp(_CpArxCmd[i], cmdStr)) {  
			int data;  
			_tcscpy(title, _CpArxCmd[i]);  
			_LoadPro(_T("CRASH COUNT"), title, data, 0, inifile);  
			_SavePro(_T("CRASH COUNT"), title, --data, inifile);  
			break;
		}
	}
}

// begin-lado
AcadAppInfo::CmdStatus unknownCmdLoader(void *)
{
	return AcadAppInfo::kNoAction; // unknown command message를 방지하기 위해...
}

void CCmdReactor::unknownCommand(const TCHAR* cmdStr, AcDbVoidPtrArray *al)  
{
	if (cmdStr[_tcslen(cmdStr)-1] != _T('?')) return;  

	TCHAR* buf = NULL;  
	{
		TCHAR temp[133];  
		_tcscpy(temp, cmdStr);  
		temp[_tcslen(temp)-1] = _T('\0');  

		TranslateCmd(temp);
		buf = _tcsdup(temp);  
	}

	bool bIsCpCmd = false;
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; !bIsCpCmd && _CpArxCmd[i][0] != _T('*'); i++)  
		if (!_tcsicmp(_CpArxCmd[i], buf)) bIsCpCmd = true;  
	for (i=0; !bIsCpCmd && _CpLispCmd[i][0] != _T('*'); i++)  
		if (!_tcsicmp(_CpLispCmd[i], buf)) bIsCpCmd = true;  

	if (bIsCpCmd) {
		AcadAppInfo *pInfo = new AcadAppInfo();
		pInfo->setAppLoader(unknownCmdLoader);
		al->append(pInfo);

		CallCpHelp(buf);
	}

	if (buf) free(buf);
}
// end-lado

/*void CCmdReactor::unknownCommand(const char* pCmdStr, AcDbVoidPtrArray *pAppInfoArr)
{
    int nCount, i;
	char section[256], buffer[255], title[256];
	CString inifile;
	getBitmapGroupSection(section);
	getIniFile(inifile);
	::GetPrivateProfileString(section, "Count", NULL, buffer, 255, inifile);
	if (!buffer[0]) return;
	nCount = atoi(buffer);
	
	CString menu, command;
	menu.Empty();
	BOOL SELECT = TRUE;
	for (i=0; i<nCount; i++) {
		sprintf(title, "Command%d", i);
		::GetPrivateProfileString(section, title, NULL,
				buffer, 255, inifile);
		command.Format("%s", buffer);
		if (!command.CompareNoCase(pCmdStr)) {
			sprintf(title, "Group%d", i);
			::GetPrivateProfileString(section, title, NULL,
					buffer, 255, inifile);
			menu.Format("%s", buffer);
			break;
		}
	}
	if (i!=nCount) {
		AcDbDwgFiler::setFilerStatus(Acad::eOk);
		DMD(menu);
	}
}*/
