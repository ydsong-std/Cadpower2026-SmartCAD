#ifndef _CVAR_H
#define _CVAR_H

#define  UNKNOWN    -1
#define  ACADR12     0
#define  ACADR13     1
//begin-lado
#define  ACADR14	 2
#define  ACAD2000    3
#define  ACAD2002    4
//end-lado

short VarGetAcadVer(void);
//ads_setvar, ads_getvar 사용함수..
BOOL VarGetShort(const TCHAR *sym, int &s);
BOOL VarGetPoint(const TCHAR *sym, ads_point& pt);
BOOL VarGetReal(const TCHAR *sym, ads_real& r);
//BOOL VarGetString(char *sym, CString& str);
BOOL VarGetString(const TCHAR *sym, LPTSTR str);
BOOL VarGetLong(const TCHAR *sym, long& l);
BOOL VarGetName(const TCHAR *sym, ads_name& name);

BOOL VarSetReal(const TCHAR *sym, ads_real r);
BOOL VarSetPoint(const TCHAR *sym, ads_point pt);
BOOL VarSetShort(const TCHAR *sym, short s);
BOOL VarSetString(const TCHAR *sym, const TCHAR *str);
BOOL VarSetLong(const TCHAR *sym, long l);
BOOL VarSetName(const TCHAR *sym, ads_name name);

inline BOOL VarGetString(const TCHAR *sym, CString& strRet)
{
	strRet.Empty();
	BOOL ret = VarGetString(sym, strRet.GetBuffer(_MAX_PATH));
	strRet.ReleaseBuffer();
	return ret;
}

inline void get_var_int(const TCHAR *var, int& value)			{ VarGetShort(var, value); }
inline void get_var_real(const TCHAR *var, ads_real& value)		{ VarGetReal(var, value); }
inline void get_var_char(const TCHAR *var, TCHAR* value)			{ VarGetString(var, value); }
inline void set_var_int(const TCHAR *var, int value)				{ VarSetShort(var, value); }
inline void set_var_real(const TCHAR *var, ads_real value)		{ VarSetReal(var, value); }
inline void set_var_char(const TCHAR *var, const TCHAR *value)	{ VarSetString(var, value); }

inline void CmdEchoOnOff(int value)		{ VarSetShort(_T("cmdecho"), value); }
inline void BlipModeOnOff(int value)	{ VarSetShort(_T("blipmode"), value); }
inline void PickBoxSet(int value)		{ VarSetShort(_T("pickbox"), value); }
inline void OsModeSet(int value)		{ VarSetShort(_T("osmode"), value); }

#endif  
