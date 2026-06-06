/////////////////////////////////////////////////////////////////////////////
//
//	CpCoVariable.h - interface for the 'CpCoVariable' class.
//		- made by lado - 2002/08/02
//		- ASCII version
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPCOVARIABLE_H__32EF5C6E_87D5_4065_8A86_776CB6DA350B__INCLUDED_)
#define AFX_CPCOVARIABLE_H__32EF5C6E_87D5_4065_8A86_776CB6DA350B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CpCoVariable  
{
public:
	enum VarType { VTNONE = 0, VTINT = 1, VTDOUBLE = 2, VTSTRING = 4 };

	CpCoVariable(const TCHAR* pszName, bool bInProfile = true);
	CpCoVariable(const TCHAR* pszName, const TCHAR* pszProfile);
	CpCoVariable(const CpCoVariable& var);
	virtual ~CpCoVariable();
	CpCoVariable& operator=(const CpCoVariable& var);

	operator int () { return *(int*)(m_pValue); }
	operator double () { return *(double*)(m_pValue); }
	operator const TCHAR* () const { return (TCHAR*)(m_pValue); }

	CpCoVariable& operator=(const int& var);
	CpCoVariable& operator=(const double& var);
	CpCoVariable& operator=(const TCHAR* var);

	enum VarType Type() { return m_eType; }

	bool Read();
	bool Write();

	// Generate Registry Path for profile 'pszProfile'
	// if pszProfile is "", generates it for the current profile
	// else generates it for the specified profile and set it into current profile
//	static bool GenRegPath(const char* pszProfile = "");
	bool GenRegPath(bool bInProfile, const TCHAR* pszProfile = _T(""));

	static bool IsIntoFile() { return m_bIntoFile; }
	static void SetIntoFile(bool bIntoFile) { m_bIntoFile = bIntoFile; }
	static const TCHAR* GetINIFile() { return m_szINIFile; } // const로 하면 컴파일이 아예 안된다.
	static void SetINIFile(const TCHAR* file) { _tcscpy(m_szINIFile, file); }
//	static const char* GetRegPath() { return m_szRegPath; }
//	static void SetRegPath(const char* path) { strcpy(m_szRegPath, path); }
//	const char* GetRegPath() { return m_szRegPath; }
//	void SetRegPath(const char* path) { strcpy(m_szRegPath, path); }

private:
	CpCoVariable();

	static bool m_bIntoFile;
	static TCHAR m_szINIFile[_MAX_PATH];
//	static char m_szRegPath[_MAX_PATH]; // default registry path for 'Current Profile'..
//	char m_szTempRegPath[_MAX_PATH]; // temporary registry path...
//	char m_szRegPath[_MAX_PATH];
	TCHAR m_szSubPath[_MAX_PATH];

//-- by iknow... 2005.7.6 --// 프로파일 개념 제거...
//	char m_szProfile[64];

	TCHAR *m_pszName;
	enum VarType m_eType;
	void *m_pValue;
};


#endif // !defined(AFX_CPCOVARIABLE_H__32EF5C6E_87D5_4065_8A86_776CB6DA350B__INCLUDED_)
