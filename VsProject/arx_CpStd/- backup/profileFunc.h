#ifndef _PROFILE_FUNC_H_
#define _PROFILE_FUNC_H_



void _SavePro(LPCTSTR section, LPCTSTR title, int data, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, double data, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, float data, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, LPCTSTR buffer, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, bool data, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, ULONG data, LPCTSTR inifile);

void _LoadPro(LPCTSTR section, LPCTSTR title, int& data, int init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, double& data, double init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, float& data, float init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, LPTSTR ret, LPCTSTR init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, bool& ret, bool init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, ULONG& ret, ULONG init, LPCTSTR inifile);



inline void _LoadPro(LPCTSTR section, LPCTSTR title, CString& strRet, LPCTSTR init, LPCTSTR inifile)
{
	strRet.Empty();
	_LoadPro(section, title, strRet.GetBuffer(64), init, inifile);
	strRet.ReleaseBuffer();
}


#endif // _PROFILE_FUNC_H_
