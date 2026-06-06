#pragma once
class CAuthCheckBySvr
{
public:
	CAuthCheckBySvr();
	~CAuthCheckBySvr();

	BOOL CheckProcess();
	bool TransUserData();
private:
	bool IsWindowNT();
	BOOL IsEnableCadpower();
	
	CStringW getMACAddress();
	BOOL GetMacAddress(CString& strMacAddress);
	CStringA GetServerCheck();

	BOOL GetHardDiskID(CString& strDiskID);
	
	BOOL DeleteFolder(const CString &strFolder);
	CString CalcApplicationCode(LPCTSTR lpszHddId);
};

