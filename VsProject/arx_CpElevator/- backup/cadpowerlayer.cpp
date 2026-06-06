#include "stdafx.h"
//#include "getAppPath.h" // blocked by lado
//#include "cpReg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // modified by lado  
//#include "CpCoVariable.h" // added by lado


/*
CString __getCpIniFile()
{
	CString ret;
	ret.Empty();
	char winfolder[_MAX_PATH];
	if (::GetWindowsDirectory(winfolder, _MAX_PATH))
		ret.Format("%s", winfolder);
	if (ret.Right(1) != "\\") ret += "\\";
	ret += "CADPOWER.INI";
	return ret;
}

CString __getCadPowerPath()
{
//	CString inifile = __getCpIniFile(), ret;
//	char buffer[256];
//	memset(buffer, '\0', sizeof(char));
//	::GetPrivateProfileString("INSTALL", "PATH", NULL, buffer, 255, inifile);
//	if (buffer[0]) ret.Format("%s", buffer);
//	else ret = getAppPath();
	
//	return ret;
	CPReg cpReg;
	return cpReg.Location();
}
*/ // blocked by lado
void _strEraseSpace(TCHAR s[])	// Unicode 2006.05
{
	while (*s == _T(' ')) s++;	// Unicode 2006.05
	int len = _tcslen(s) - 1;	// Unicode 2006.05
	while (*(s+len) == _T(' ')) len--;	// Unicode 2006.05
	*(s+len+1) = _T('\0');	// Unicode 2006.05
}

/////////////////////////_getLayerName//////////////////////////////////////////////
// input : code string
// return : 실제 도면에 사용되는 레이어 이름
CString _getLayerName(TCHAR *s_code)	// Unicode 2006.05
{
    TCHAR ErrMsg[100]=_T("\0"), BUF[80]=_T("\0");	// Unicode 2006.05
    TCHAR Code[4]=_T("\0"), Note[34]=_T("\0"), Name[16]=_T("\0"), Color[13]=_T("\0"), Line[11]=_T("\0");	// Unicode 2006.05
    FILE *fp;

	CString retstr;
	retstr.Empty();
	//CString _LAYER_FILE = __getCadPowerPath();
	CString _LAYER_FILE = acpxProductPath(8); // modified by lado
	if (_LAYER_FILE.Right(1) != _T("\\")) _LAYER_FILE += _T("\\");	// Unicode 2006.05
	//_LAYER_FILE += "Default.lah";
	// begin-lado
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));	// Unicode 2006.05
	if (!varLayerFile.Type()) {
		ads_printf(_T("\n<*ERROR*> 레이어 파일 이름이 유효하지 않습니다"));	// Unicode 2006.05
		return retstr;
	}
	_LAYER_FILE += (const TCHAR*)varLayerFile;	// Unicode 2006.05
	_LAYER_FILE += _T(".lah");	// Unicode 2006.05
	// end-lado

    if ((fp = _tfopen(_LAYER_FILE.GetBuffer(_LAYER_FILE.GetLength()), _T("rt"))) == NULL)	// Unicode 2006.05
        return retstr;
    while (TRUE) {
        if (feof(fp)) break;
        _fgetts(BUF, 80, fp);	// Unicode 2006.05
        _tcsncpy(Code, BUF, 3);     _tcsncpy(Note, BUF+3, 33);	// Unicode 2006.05
        _tcsncpy(Name, BUF+36, 15); _tcsncpy(Color, BUF+51, 12);	// Unicode 2006.05
        _tcsncpy(Line, BUF+63, 10);	// Unicode 2006.05
		_strEraseSpace(Code);
        if (_tcsicmp(Code, s_code) == 0) {	// Unicode 2006.05
            break;
        }
    }
    fclose(fp);
	_strEraseSpace(Name);
	
    retstr.Format(_T("%s"), Name);	// Unicode 2006.05
    return retstr;
}