//////////////////////////////////////////////////////////
// Register.h

#ifndef __REGISTER_H__
#define __REGISTER_H__

class CRegister
{
public:
	CRegister(CString csSection, HKEY hKey = HKEY_CURRENT_USER);
	~CRegister();

	void Init(CString csSection, HKEY hKey = HKEY_CURRENT_USER);

	BOOL SaveKeyInt(CString csSubKey, CString csValueName, int iValue);
	BOOL SaveKeyDouble(CString csSubKey, CString csValueName, double dValue);
	BOOL SaveKeyStr(CString csSubKey, CString csValueName, CString csValue);

	int     ReadKeyInt(CString csSubKey, CString csValueName, int iDefaultValue);
	double  ReadKeyDouble(CString csSubKey, CString csValueName, double dDefaultValue);
	CString ReadKeyStr(CString csSubKey, CString csValueName, CString csDefaultValue);

private:
	HKEY    m_hKey;
	CString m_csSection;

};

#endif  //__REGISTER_H__

