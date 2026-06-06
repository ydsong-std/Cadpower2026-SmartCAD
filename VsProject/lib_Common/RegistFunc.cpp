#include "stdafx.h"
#include "registfunc.h"
#include "RegistryEx.h"
#include "ProfileFunc.h"


// SHDeleteKey
#include "shlwapi.h"
#pragma comment(lib, "shlwapi.lib")

//////////////////////////////////////////////////////////////////////////
// 
//					ppntloader.irx ->	powerpaint.irx
// cadpower.irx ->	ppntloader.irx ->	powerpaint.irx
// ppntloader.irx -> dat 같은경로의 dat 로딩... 

// 버전별
// common 하부.. R15, R16, R17, R18
// 버전별 키 생성... r15, r16, r17, R18
// 폴더가 구분되어야 함... arx 중복됨.
// ltx = cadpower.irx
// loader = 
// main = 
// Cximage.dll 도 숨길것..


BOOL RegistAcad(LPCTSTR lpszKey, BOOL bInstall)
{
	//RegistPowerTools2ACAD(lpszKey);	// PowerTools.irx 무조건 등록....

	// SOFTWARE\Autodesk\AutoCAD\R16.2\ACAD-4004:409\Applications\CadPower
	CpAcInfo ac(lpszKey);

	CRegistryEx regAc, reg;
	CString path = GetArxModulePath(lpszKey) + _T("\\");
	CString strAcReg = CString(lpszKey) + _T("\\Applications\\") + STRING_PRODUCT;
	if ( !regAc.CreateKey(HKEY_LOCAL_MACHINE, strAcReg) )	return FALSE; 

	regAc.Write(_T("DESCRIPTION"), STRING_APP_REG_DESC);
	regAc.Write(_T("LOADCTRLS"), bInstall ? 0x02 : 0x10);
	regAc.Write(_T("LOADER"), path + STRING_MODULE_LOADER); // 무조건 덮어쓴다!!		

	regAc.Close();
	return TRUE;
}

//-- by iknow... 2006.2.21 --//  임시 함수...
CString GetArxModulePath(LPCTSTR lpszKey)
{
	CpAcInfo ac(lpszKey);
	CPX::AcRel rel = ac.AcRelease();
	if ( CPX::r15==rel )
		return (acpxDataLocation() + _T("\\R15"));
	else if ( CPX::r16==rel )
		return (acpxDataLocation() + _T("\\R16"));
	else if ( CPX::r17==rel )
		return (acpxDataLocation() + _T("\\R17"));
	else if ( CPX::r18==rel )
		return (acpxDataLocation() + _T("\\R18"));
	else if (CPX::r19 == rel)
		return (acpxDataLocation() + _T("\\R19"));
	else if (CPX::r20 == rel)
		return (acpxDataLocation() + _T("\\R20"));
	else if (CPX::r21 == rel)
		return (acpxDataLocation() + _T("\\R21"));
	else if (CPX::r22 == rel)
		return (acpxDataLocation() + _T("\\R22"));
	else if (CPX::r26 == rel)
		return (acpxDataLocation() + _T("\\2026"));
	else
		return (acpxDataLocation());

}

bool FindString(const CStringArray& arr, LPCTSTR pszString)
{
   bool bFound = false;
   const int nSize = arr.GetSize();
   for(int nIndex = 0; nIndex < nSize; nIndex++)
   {
      if(!arr[nIndex].Compare(pszString))
      {
         bFound = true;
         break;
      }
   }
   return bFound;
}

//////////////////////////////////////////////////////////////////////////

BOOL AcProductList(CStringArray& rKeyArr)
{
	// 2007.1 x64 Migration
	CStringArray arr1, arr2;
	RegKey reg1, reg2, reg3;
	CString keyroot, key1, key2, val;
	CFileFind ff;

	//CString s;
	//s.Format(_T("rKeyArr size=%d"), rKeyArr.GetSize());
	//AfxMessageBox(s);
	keyroot = REG_KEY_ACAD;	 // "Software\ITCKR"
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	reg1.Open(keyroot,HKEY_LOCAL_MACHINE, TRUE);
	if (HKEY(reg1))
	{
		CString ver1 = reg1.GetNextKey(TRUE);   // R14.0....
		while(!ver1.IsEmpty()) {	 
			key1 = keyroot + _T("\\") + ver1;   // "\Software\ITCKR\SmartCAD 13.0 Professional x64"
			//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
			reg2.Open(key1,HKEY_LOCAL_MACHINE, TRUE);
			if (HKEY(reg2)) 
			{
				CString ver2 = reg2.GetNextKey(TRUE);
				while (!ver2.IsEmpty()) 
				{
					key2 = key1+ _T("\\") + ver2;  // "\SOFTWARE\ITCKR\SmartCAD 13.0 Professional x64\13.0"
					//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
					reg3.Open(key2,HKEY_LOCAL_MACHINE, TRUE);
					if (HKEY(reg3)) {
						val.Empty();	
						val = reg3.GetString(_T("InstallDir"));
						if (val.IsEmpty()==false){
							if ( ff.FindFile(val + _T("SmartCAD.exe")) ){							
								if(FindString(rKeyArr, key2)==false) rKeyArr.Add(key2);		// 2015-01-18 같은 키가 중복되어 추가되는 경우 발생 - 일단 find로 해결 gslee
							}
						}
					}

					ver2 = reg2.GetNextKey(FALSE);
				}
			}

			ver1 = reg1.GetNextKey(FALSE);

		}
	}

	reg1.Close();
	reg2.Close();
	reg3.Close();

	if(rKeyArr.GetSize()==0)	return FALSE;
	return TRUE;
}

BOOL AcSupportProductList(CStringArray& rKeyArr)
{
	
	int nMgr, nPrd, nVer, nRel;
	bool bOk = acpxProductFilterVal(nMgr, nPrd, nVer, nRel);
	if (!bOk)
	{
		AfxMessageBox(_T("Filter check error !!!"));
		return FALSE;
	}
	return AcSupportProductList(rKeyArr, nMgr, nPrd, nVer, nRel);
}

BOOL AcSupportProductList(CStringArray& rKeyArr, UINT unFilterAcMgr, UINT unFilterAcPrd, UINT unFilterAcVer, UINT unFilterAcRel)
{

	if (!AcProductList(rKeyArr))		
		return FALSE;


	for (int i=0;i<rKeyArr.GetSize();i++)
	{
		CpAcInfo ac(rKeyArr[i]);
		
		if (   (unFilterAcMgr & ac.AcMgroup())
			|| (unFilterAcPrd & ac.AcProduct())
			|| (unFilterAcVer & ac.AcVersion())
			|| (unFilterAcRel & ac.AcRelease()) )
		{
			rKeyArr.RemoveAt(i);
			--i;
			continue;
		}
	}
	if (rKeyArr.GetSize()==0)	
		return FALSE;

	SortAutoCADInfo(rKeyArr);
	return TRUE;
}

void SortAutoCADInfo(CStringArray& array)
{
	int nCount = array.GetSize();
	if (nCount<2)	return;

	for (int i=0;i<nCount-1;i++)
	{
		for (int j=i+1;j<nCount;j++)
		{
			CpAcInfo ac1(array[i]);
			CpAcInfo ac2(array[j]);

			if ( (ac1.AcMgroup()==ac2.AcMgroup()) &&
				((int)ac1.AcVersion() < (int)ac2.AcVersion()) ) {
				CString tmp = array[i];
				array[i] = array[j];
				array[j] = tmp;
			}
		}		
	}
}

BOOL IsExcept(CStringArray& arrExcept, LPCTSTR lpszAppkey)
{
	int nLen = arrExcept.GetSize();
	for (int i=0;i<nLen;i++)
	{
		if (arrExcept[i].CompareNoCase(lpszAppkey)==0)
			return TRUE;
	}
	return FALSE;
}

void SetExcept(CStringArray& arrExcept, LPCTSTR lpszAppkey, BOOL bExcept)
{
	int nLen = arrExcept.GetSize();
	BOOL bFound = FALSE;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0;i<nLen;i++)
	{
		if (arrExcept[i].CompareNoCase(lpszAppkey)==0)
		{
			bFound = TRUE;
			break;
		}
	}

	if (bExcept) // 제외 목록에 추가..
	{
		if(!bFound)
			arrExcept.Add(lpszAppkey);
	}
	else		// 제외 목록에서 제거
	{
		if(bFound)
			arrExcept.RemoveAt(i);
	}
}

void UpdateExceptList(CStringArray& arrExcept, BOOL bGet)
{
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey reg(acpxProductKey(), HKEY_CURRENT_USER, FALSE);
	if (!reg)	return;	

	CString strExceptTag = _T("ExceptAc");
	CString strKey;
	int nLen, i;
	if (bGet)
	{
		arrExcept.RemoveAll();

		nLen = (int)reg.GetDword(strExceptTag);
		for (i=0;i<nLen;i++)
		{
			strKey.Format(_T("%s%02d"), strExceptTag, i);
			CString strTmp = reg.GetString(strKey);
			if (!strTmp.IsEmpty())
				arrExcept.Add(strTmp);
		}
	}
	else
	{	
		nLen = (int)reg.GetDword(strExceptTag);
		reg.RemoveValue(strExceptTag);
		for (i=0;i<nLen;i++)
		{
			strKey.Format(_T("%s%02d"), strExceptTag, i);
			reg.RemoveValue(strKey);
		}

		nLen = arrExcept.GetSize();
		if(1 > nLen)	return;
		reg.SetValue(strExceptTag, (DWORD)nLen);
		for (i=0;i<nLen;i++)
		{			
			strKey.Format(_T("%s%02d"), strExceptTag, i);
			reg.SetValue(strKey, arrExcept[i]);
		}
	}
}

//-- by iknow... 2007.4.18 --//
// .dwg 확장자를 연결하는 기능....
// UAC 지원을 위한.. HKEY_CLASSES_ROOT 대체키... HKEY_CURRENT_USER 사용..
BOOL IsEnableDwgDDE()
{
	DWORD dVal = GetRegDword(acpxProductKey(), _T("EnableDwgDDE"), HKEY_CURRENT_USER, TRUE);
	return (dVal==1);
}

void SetEnableDwgDDE(BOOL bEnable)
{
	SetRegDword(acpxProductKey(), _T("EnableDwgDDE"), (DWORD)bEnable, HKEY_CURRENT_USER, FALSE);
}

BOOL SetDwgDDE(BOOL bSet)
{
	//nt가 아닐경우 clsass root 로 연결할 필요가 있는지 테스트 해봐야....
	CString strClasses(_T("Software\\Classes\\"));
	HKEY hkey = HKEY_CURRENT_USER;
	CString strMainExe = FILE_PRODUCT_EXE;
	RegKey reg;
	if (bSet)	// 본 프로그램으로 연결.
	{
		CString strTag(FILE_DDE_NAME);
		strTag = strClasses + strTag;

		// ex, CADPOWER.DWG 키 생성
		reg.Open(strTag, hkey, FALSE);
		reg.SetValue(_T(""), CString(FILE_DDE_NAME) + _T(" 파일"));
		BYTE arrVal[4];
		memset(arrVal, 0, sizeof(arrVal));
		reg.SetBinary(_T("EditFlags"), arrVal, sizeof(arrVal));
		reg.Close();

		reg.Open(strTag + _T("\\DefaultIcon"), hkey, FALSE);
		reg.SetValue(_T(""), acpxLocation(2) + _T("\\DWG_DDE_ICON.ICO"));  
		reg.Close();

		reg.Open(strTag + _T("\\shell"), hkey, FALSE);
		reg.Close();

		reg.Open(strTag + _T("\\shell\\open"), hkey, FALSE);
		reg.SetValue(_T(""), acpxProductName() + _T(" 으로 열기(&O)"));  
		reg.Close();

		reg.Open(strTag + _T("\\shell\\open\\command"), hkey, FALSE);
		CString strCommand;
		strCommand.Format(_T("\"%s\\%s\" \"%%1\""), acpxLocation(), strMainExe);  
		reg.SetValue(_T(""), strCommand);  
		reg.Close();

		//reg.Open(strTag + _T("\\shell\\open\\ddeexec"), hkey, FALSE);  
		//reg.SetValue(_T(""), _T("[open(%1)]"));  
		//reg.Close();

		// .dwg 와 연결...
		reg.Open(strClasses + _T(".DWG"), hkey, FALSE);
		reg.SetValue(_T(""), FILE_DDE_NAME);  
		reg.Close();

		return TRUE;
	}
	else	// AutoCAD 로 복원...
	{
		CStringArray strArrKey;
		if (!AcProductList(strArrKey))	return FALSE;

		int nCount = strArrKey.GetSize();
		if (nCount==0)	return FALSE;
		CpAcInfo ac(strArrKey.GetAt(nCount-1));

		CString str1, str2, strVal;
		str1 = _T("SmartCAD");
		if (ac.AcRelease()==CPX::r15)
			str2 = _T("15");
		else if (ac.AcRelease()==CPX::r16)
			str2 = _T("16");
		else if (ac.AcRelease()==CPX::r17)	//-- by iknow... 2006.7.6 --// ac2007 추가 지원..
			str2 = _T("17");
		else if (ac.AcRelease()==CPX::r18)	//-- by iknow... 2006.7.6 --// ac2007 추가 지원..
			str2 = _T("18");
		else if (ac.AcRelease() == CPX::r19)	//-- by iknow... 2006.7.6 --// ac2007 추가 지원..
			str2 = _T("19");
		else if (ac.AcRelease() == CPX::r20)	//-- by iknow... 2006.7.6 --// ac2007 추가 지원..
			str2 = _T("20");
		else if (ac.AcRelease() == CPX::r21)	//-- by iknow... 2006.7.6 --// ac2007 추가 지원..
			str2 = _T("21");
		else if (ac.AcRelease() == CPX::r22)	//-- by iknow... 2006.7.6 --// ac2007 추가 지원..
			str2 = _T("22");
		else if (ac.AcRelease() == CPX::r26)	//-- by iknow... 2006.7.6 --// ac2007 추가 지원..
			str2 = _T("2026");
		else
		{
			AfxMessageBox(_T("지원되지 않는 버전 입니다.")); 
			return FALSE;
		}
		strVal.Format(_T("%s.Drawing.%s"), str1, str2);

		reg.Open(strClasses + _T(".DWG"), hkey, FALSE);
		reg.SetValue(_T(""), strVal); 
		reg.Close();
	}
	return TRUE;
}




