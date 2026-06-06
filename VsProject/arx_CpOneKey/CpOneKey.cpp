// CpOneKey.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <adslib.h>
#include "onekeydlg.h"

#include "AcExtensionModule.h"
#include <adeskabb.h>
#include <rxmfcapi.h>

#define PGP_CP_FILE			_T("CADPOWER.PGP")
#define PGP_BAKUP_FILE		_T("BACKUP.PGP")




BOOL AcSupportPath(CString& rStrPath, BOOL bGet)
{
	CpAcInfo* pAcInfo = GetAcInformation();
	if(!pAcInfo) FALSE;

	TCHAR szRoot[_MAX_PATH] = { 0 };
	TCHAR* pMgroup = NULL;			// ACLT
	TCHAR _szKey[_MAX_PATH];
	_tcscpy(_szKey, pAcInfo->Key());

	pMgroup = _tcsrchr(_szKey, _T('\\'));		// SOFTWARE\Autodesk\AutoCAD LT\R11\ 
	if (pMgroup)								// ACLT-4001:409 
	{
		_tcsncpy(szRoot, _szKey, pMgroup - _szKey);
	}

	CString strRoot = szRoot;

	CString strFullPath = strRoot + _T("\\Profiles");
	RegKey reg;
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	reg.Open(strFullPath, HKEY_CURRENT_USER, TRUE);
	CString strPName = reg.GetString(_T(""));
	reg.Close();

	strFullPath = strFullPath + _T("\\") + strPName + _T("\\Config");
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	reg.Open(strFullPath, HKEY_CURRENT_USER, bGet);		//-- by iknow... 2007.4.4 --//

	CString name = _T("SupportFilePath");
	if (bGet)
		rStrPath = reg.GetString(name);
	else
		reg.SetValue(name, rStrPath);
	reg.Close();
	return TRUE;
}

//////////////////////////////////////////////////////////////////
//void CpOneKeyMainFunc()
extern "C" void OneKey()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CAcModuleResourceOverride useThisDllResource;

	COneKeyDlg dlg;
	int rc = dlg.DoModal();
	
	if (dlg.m_KeyEdited)	
		PGPupdate();

	if (rc == IDOK) {
		ads_printf(_T(" %s : %s\n"), dlg.m_Key, dlg.m_Command);	
		CString commands;
		commands.Format(_T("%s "), dlg.m_Command);	
		icedPostCommand(commands);
	}
}

/////////////////////////////////////////////////////////////////////////
extern "C" void PGPupdate()	//-- by iknow... 2003.12.31 --//
{
	CString strAcadprefix;
	if(!AcSupportPath(strAcadprefix, TRUE)){
		return;
	}

	::OutputDebugString(L"pgpupdate");
	::OutputDebugString(strAcadprefix);

	int nPos = strAcadprefix.Find(_T(";"));

	CString strTargetPath = strAcadprefix.Left(nPos);
	while(!strTargetPath.IsEmpty() && strTargetPath.Right(1)==_T("\\"))
		strTargetPath = strTargetPath.Left(strTargetPath.GetLength()-1);

	::OutputDebugString(strTargetPath);

	CString strAppFile = acpxDataLocation(3) + _T("\\") + _T("SmartCAD.PGP");

	::OutputDebugString(L"pgp path");
	::OutputDebugString(strAppFile);

	if (strTargetPath.CollateNoCase(acpxDataLocation(3))!=0)	
	{
		CTime curTime = CTime::GetCurrentTime();
		CString strBakFile = strTargetPath + _T("\\") + curTime.Format(_T("%Y%m%d%H%M%S")) + _T("SmartCAD.PGP");

		::OutputDebugString(L"pgp strBakFile");
		::OutputDebugString(strBakFile);

		CString strOriFile = strTargetPath + _T("\\") + _T("SmartCAD.PGP");

		::OutputDebugString(L"pgp strOriFile");
		::OutputDebugString(strTargetPath);

		::CopyFile(strOriFile, strBakFile, FALSE);

		::CopyFile(strAppFile, strOriFile, FALSE);

		ads_command(RTSTR, _T("MenuLoad"), RTSTR, strAppFile, 0);

		::CopyFile(strBakFile, strOriFile, FALSE);

		::DeleteFile(strBakFile);
	}
	else
	{
		ads_command(RTSTR, _T("MenuLoad"), RTSTR, strAppFile, 0);
	}
}
