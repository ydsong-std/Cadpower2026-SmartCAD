/////////////////////////////////////////////////////////////////////////////
//
//	AuthorizationCode.h - interface of class 'CAuthorizationCode'
//		- made by lado - 2003/06/16
//
/////////////////////////////////////////////////////////////////////////////

#ifndef AUTHORIZATIONCODE_H_20030616
#define AUTHORIZATIONCODE_H_20030616


class CAuthorizationCode
{
public:
	CAuthorizationCode();
	~CAuthorizationCode() {};

	BOOL SetDiskIDNumber(CString DN);

	BOOL SetCadpowerSerialNumber(CString CSN);
	BOOL SetAutoCADSerialNumber(CString SN);

	CString GetApplicationCode();
	BOOL	SetApplicationCode(CString AC);

	CString GetAuthorizationCode();
	void SetAuthorize();
	void MakeRandomNumber();

	void SaveInfo();
	BOOL LoadInfo();

	long GetPassDay();
	long GetINIPassDay();
//-- by iknow... 2005.8.8 --//
	void EncodeStringX(void* pData, long lDataSize, int nKey);
	void DecodeStringX(void* pData, long lDataSize, int nKey);
//	void EncodeString(LPTSTR pszVal, TCHAR chKey);
//	void EncodeString(LPTSTR pszVal, int nLen, TCHAR chKey);

	bool UpdateDllInfo(bool bGet, LPCTSTR pszProduct, LPTSTR pszDate); 
	long GetOtherPassDay();
////

	int IsExistInfo();
	BOOL IsAuthorize();
	void Initialize();

	CString GetOnlyNumber(CString str);

	void SetCPPath(CString path)
	{ m_strCPPath = path; if (m_strCPPath.Right(1) != _T("\\")) m_strCPPath += _T("\\"); }
	CString GetCPPath() { return m_strCPPath; }

private:

	CString m_csn; //cadpower serial number
	CString m_sn; //autocad serial number
	CString m_ac; //application code
	CString m_dn; //DiskID number(hexa)
	CString random1, random2, random3, random4;

	CString m_headerAll;

	CTime m_mtime, m_ctime, m_FirstTime, m_LastTime;

	CString m_strCPPath; // have trailing back slash...
	
	CString Filtering(CString str, CString filter);
	TCHAR GetSumChar(int exclude, CString str, int div);  
	BOOL IsNumber(CString str);
	CString Encode(CString data);
	CString Decode(CString data);
};

//extern CAuthorizationCode g_AC;

#endif