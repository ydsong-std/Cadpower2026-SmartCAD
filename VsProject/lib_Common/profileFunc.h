#ifndef _PROFILE_FUNC_H_
#define _PROFILE_FUNC_H_


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2007.1.17 --// 공용 함수 추가..
BOOL LoadSection(LPCTSTR lpszFile, LPCTSTR lpszSection, CStringArray& rArr);
BOOL SaveSection(LPCTSTR lpszFile, LPCTSTR lpszSection, const CStringArray& rArr);
BOOL SplitSectionLine(LPCTSTR lpszLine, CStringArray& rArr);
BOOL CombineSectionLine(CString& rString, int nColNum, LPCTSTR lpszLine, ...);

//////////////////////////////////////////////////////////////////////////


//#ifdef _WIN64
//void _SavePro(LPCTSTR section, LPCTSTR title, INT_PTR data, LPCTSTR inifile);  // 2007.1 x64 Migration
//void _SavePro(LPCTSTR section, LPCTSTR title, BOOL data, LPCTSTR inifile);
//#else   // _WIN64
void _SavePro(LPCTSTR section, LPCTSTR title, int data, LPCTSTR inifile); 
void _SavePro(LPCTSTR section, LPCTSTR title, bool data, LPCTSTR inifile);
//#endif  // _WIN64

void _SavePro(LPCTSTR section, LPCTSTR title, double data, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, float data, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, LPCTSTR buffer, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, ULONG data, LPCTSTR inifile);

//-- by iknow... 2007.11.30 --//
void _SavePro(LPCTSTR section, LPCTSTR title, const CPoint& data, LPCTSTR inifile);
void _SavePro(LPCTSTR section, LPCTSTR title, const CRect& data, LPCTSTR inifile);

//#ifdef _WIN64
//void _LoadPro(LPCTSTR section, LPCTSTR title, INT_PTR& data, INT_PTR init, LPCTSTR inifile); // 2007.1 x64 Migration
//void _LoadPro(LPCTSTR section, LPCTSTR title, BOOL& ret, BOOL init, LPCTSTR inifile);  // 2007.1 x64 Migration
//#else   // _WIN64
void _LoadPro(LPCTSTR section, LPCTSTR title, int& data, int init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, bool& ret, bool init, LPCTSTR inifile);  // 2007.1 x64 Migration
//#endif  // _WIN64

void _LoadPro(LPCTSTR section, LPCTSTR title, double& data, double init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, float& data, float init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, LPTSTR ret, LPCTSTR init, LPCTSTR inifile);
void _LoadPro(LPCTSTR section, LPCTSTR title, ULONG& ret, ULONG init, LPCTSTR inifile);

//-- by iknow... 2007.11.30 --//
// init 형태 _T("(%d,%d)")
void _LoadPro(LPCTSTR section, LPCTSTR title, CPoint& ret, LPCTSTR init, LPCTSTR inifile);
// init 형태 _T("(%d,%d,%d,%d)")
void _LoadPro(LPCTSTR section, LPCTSTR title, CRect& ret, LPCTSTR init, LPCTSTR inifile);

inline void _LoadPro(LPCTSTR section, LPCTSTR title, CString& strRet, LPCTSTR init, LPCTSTR inifile)
{
	strRet.Empty();
	_LoadPro(section, title, strRet.GetBuffer(_MAX_PATH), init, inifile);
	strRet.ReleaseBuffer();
}


#endif // _PROFILE_FUNC_H_
