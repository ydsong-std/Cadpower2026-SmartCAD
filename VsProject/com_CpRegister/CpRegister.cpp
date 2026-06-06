// CpRegister.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "CpRegister.h"
#include "RegistDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCpRegisterApp

BEGIN_MESSAGE_MAP(CCpRegisterApp, CWinApp)
	//{{AFX_MSG_MAP(CCpRegisterApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCpRegisterApp construction

CCpRegisterApp::CCpRegisterApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CCpRegisterApp object

CCpRegisterApp theApp;

HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// 공통헤더 링크에러 방지...



#define PALETTE_TOOL_ID_01	_T("850D6436-4BA6-46D6-BE25-0DDC7FE0685B")   
#define PALETTE_TOOL_ID_02	_T("731723E0-9F47-4991-8D1C-9E213F7AF387")   
#define PALETTE_TOOL_ID_HCH	_T("1BC3A14A-C800-4F14-B928-DE0E9E336726")	//-- by iknow... 2005.8.24 --// _HCHCAD   



//-- by iknow... 2005.7.12 --//
//		"LocalRootFolder" 
//			- C:\Documents and Settings\swk\Local Settings\Application Data\Autodesk\AutoCAD 2006\R16.2\enu\   
//		"RoamableRootFolder"
//			- C:\Documents and Settings\swk\Application Data\Autodesk\AutoCAD 2006\R16.2\enu\  
//

//////////////////////////////////////////////////////////////////////////


void InitAtcFiles(LPCTSTR lpszAtcFilePath)
{
	CPath path(lpszAtcFilePath);
	CString file(lpszAtcFilePath);
	CString strBuf;
	CTextFile tf;
	tf.ReadTextFile(file, strBuf);
	strBuf.Replace(_T("%CPLOCATION%"), path.GetLocation());  
	tf.WriteTextFile(file, strBuf);
}

void AppendToolPalette(LPCTSTR lpszPalletteId, LPCTSTR lpszAtcFilePath, LPCTSTR lpszPalletteTitle)
{
	CString strInsert;
	// 2006 ~7	<Palette>
	// 2008 용.. <Palette option="0">
	strInsert.Format(_T("<Palette option=\"0\"><ItemID idValue=\"{%s}\"/><Url href=\"%s\"/><Properties><ItemName>%s</ItemName><Images/>\
						</Properties><Source/></Palette>"), lpszPalletteId, lpszAtcFilePath, lpszPalletteTitle);
	//strInsert.Format(_T("<Palette><ItemID idValue=\"{%s}\"/><Url href=\"%s\"/><Properties><ItemName>%s</ItemName><Images/>\
	//				 </Properties><Source/></Palette>"), lpszPalletteId, lpszAtcFilePath, lpszPalletteTitle);
	
	CStringArray arrKey;
	if (!AcSupportProductList(arrKey))		return;		//-- by iknow... 2006.5.17 --//
	int nLen = arrKey.GetSize();
	for (int i=0;i<nLen;i++)
	{
		CpAcInfo ac(arrKey[i]);

		TCHAR szRoot[_MAX_PATH] = { 0 };
		TCHAR* pMgroup = NULL;			// ACLT
		TCHAR _szKey[_MAX_PATH];
		_tcscpy(_szKey, ac.Key());

		pMgroup = _tcsrchr(_szKey, _T('\\'));		// SOFTWARE\Autodesk\AutoCAD LT\R11\ 
		if (pMgroup)								// ACLT-4001:409 
		{
			_tcsncpy(szRoot, _szKey, pMgroup - _szKey);
		}

		CString strRoot = szRoot;

		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		CString strFullPath = strRoot + _T("\\Profiles");
		RegKey reg;

		reg.Open(strFullPath, HKEY_CURRENT_USER, TRUE);
		CString strPName = reg.GetString(_T(""));
		reg.Close();

		strFullPath = strFullPath + _T("\\") + strPName + _T("\\Config");
		reg.Open(strFullPath, HKEY_CURRENT_USER, TRUE);

		CString strAtcPath = reg.GetString(_T("ROAMABLEROOTPREFIX"));
		strAtcPath.TrimRight(_T("\\"));

//-- by iknow... 2005.10.5 --//  지정 경로 하위.. 4개의 파일명 지정.. 경로 얻은후..  찾은 파일에 대해..  대충 해두자...
//		strAtcPath += (_T("\\Support\\")); 
		CStringArray strCatArray;
		{
			strCatArray.Add(strAtcPath + _T("ictpdefaultcatalog.atc"));
		}
		int nLen = strCatArray.GetSize();
		for (int i=0;i<nLen;i++)
		{
			CString strFile = strCatArray.GetAt(i);
			CFileFind ff;
			if (!ff.FindFile(strFile))	continue;
			
			CString strCon;
			CTextFile filer;
			filer.ReadTextFile(strFile, strCon);

			int pos = strCon.Find(_T("<Palettes>")); 
			strCon.Insert(pos+10, strInsert);	// <Palettes> 다음.
			filer.WriteTextFile(strFile, strCon);
		}

		reg.Close();
	}
}

void RemoveToolPalette(LPCTSTR lpszPalletteId)	// eg..."850D6436-4BA6-46D6-BE25-0DDC7FE0685B"
{
	CStringArray arrKey;
	if (!AcSupportProductList(arrKey))		return;	//-- by iknow... 2006.5.17 --//
	int nLen = arrKey.GetSize();
	for (int i=0;i<nLen;i++)
	{
		CpAcInfo ac(arrKey[i]);
		RegKey reg;
		//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
		reg.Open(ac.Key(), HKEY_CURRENT_USER, TRUE);
		if (!(HKEY)reg)		continue;

		CString strAtcPath = reg.GetString(_T("RoamableRootFolder"));
		strAtcPath.TrimRight(_T("\\"));

		//-- by iknow... 2005.10.5 --//  지정 경로 하위.. 4개의 파일명 지정.. 경로 얻은후..  찾은 파일에 대해..  대충 해두자...
		//strAtcPath += (_T("\\Support\\")); 
		CStringArray strCatArray;
		strCatArray.Add(strAtcPath + _T("ictpdefaultcatalog.atc"));
		int nLen = strCatArray.GetSize();
		for (int i=0;i<nLen;i++)
		{
			CString strFile = strCatArray.GetAt(i);
			CFileFind ff;
			if (!ff.FindFile(strFile))	continue;

			CString strCon;
			CTextFile filer;
			filer.ReadTextFile(strFile, strCon);

			int nStart, nEnd;		
			for (nStart=0,nEnd=0;;)
			{
				nStart=strCon.Find(_T("<Palette>"), nStart+1); 
				if (0>nStart)	break;

				int nTmp = strCon.Find(lpszPalletteId, nStart);
				if (0<nTmp)
				{
					nEnd=strCon.Find(_T("</Palette>"), nTmp); 
					if (0<nEnd)
					{
						strCon.Delete(nStart, nEnd-nStart+10);		// 10 ->	"</Palette>"
					}
				}
			}
			filer.WriteTextFile(strFile, strCon);
		}


		reg.Close();
	}
}


BOOL GetLinkProgramCommandValue()
{
	CString sValue = "";
	HKEY hkey = HKEY_CLASSES_ROOT;
	CString strClasses(_T("Applications\\"));
	CString strMainExe = FILE_PRODUCT_EXE;
	CString strKey = strClasses + strMainExe +_T("\\shell\\open\\command");

	RegKey rKey(strKey, hkey, TRUE);
	sValue = rKey.GetString(_T(""));

	if(sValue.IsEmpty())
		return FALSE;
	
	return TRUE;
}

BOOL SetLinkProgramCommandValue()
{
	HKEY hkey = HKEY_CLASSES_ROOT;
	CString strClasses(_T("Applications\\"));
	CString strMainExe = FILE_PRODUCT_EXE;
	CString strKey = strClasses + strMainExe +_T("\\shell\\open\\command\\");

	RegKey rKey(strKey, hkey, FALSE);
	
	CString strCommand;
	strCommand.Format(_T("\"%s\\%s\" \"%%1\""), acpxLocation(), strMainExe);  

	if(!rKey.SetValue(_T(""), strCommand))
		return FALSE;
	
	return TRUE;
}

void SetDDE()
{
	CString strClasses(_T("Software\\Classes\\"));
	CString strFileExt(_T("Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\"));
	HKEY hkey = HKEY_CURRENT_USER;
	CString strMainExe = FILE_PRODUCT_EXE;
	RegKey reg;
	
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

	///////////////////////////////////////////////
	
	//reg.Open(strFileExt + _T("\\dwg"), hkey, TRUE);
	//reg.SetValue(_T("Progid"), FILE_DDE_NAME); 
	//reg.Close();

}

BOOL ExistFile(LPCTSTR sFilePath)
{
	WIN32_FIND_DATA fd;
	HANDLE hFind = FindFirstFile( sFilePath, &fd );
	if ( hFind != INVALID_HANDLE_VALUE )
		FindClose( hFind );
	return hFind != INVALID_HANDLE_VALUE;
}

bool DeleteFontFile(CString sDir)
{
	try
	{
		CString findfile;

		CFileFind FF;
		int status = FF.FindFile(sDir+_T("\\*.*"));
		while(status)
		{
			status = FF.FindNextFile();
			findfile = FF.GetFilePath();
			if(FF.IsDirectory())
			{
				if(FF.IsDots()) continue;
				DeleteFontFile(findfile);
			}
			else
			{
				CString sExt;
				int index = findfile.ReverseFind(_T('.'));
				if (ExistFile(findfile) && index!=-1){
					sExt = findfile.Mid(index);
					if(sExt.CompareNoCase(_T(".SHX"))==0)
					{
						//AfxMessageBox(findfile);
						::DeleteFile(findfile);
					}
				}
			}
		}
	}
	catch (CException* e) 
	{
		e->ReportError();
		e->Delete();

		return false;
	}

	return true;
}
/////////////////////////////////////////////////////////////////////////////
// CCpRegisterApp initialization

BOOL CCpRegisterApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	CString strCmd(m_lpCmdLine);
	if (strCmd.IsEmpty())
	{
		CRegistDlg dlg;
		m_pMainWnd = &dlg;
		int nResponse = dlg.DoModal();
		if (nResponse == IDOK)
		{
			// TODO: Place code here to handle when the dialog is
			//  dismissed with OK
		}
		else if (nResponse == IDCANCEL)
		{
			// TODO: Place code here to handle when the dialog is
			//  dismissed with Cancel
		}	
		return FALSE;
	}


	if (strCmd.Find(_T("/loc"))!=-1)	// DataLocation 키 삽입...
	{
		// NT 이상이고, LOCAL_APPDATA 폴더 구해추가.. 못찾으면..   프로그램과 동일경로에...
		// 없을경우 폴더 생성..
		CString strPath(_T(""));
		if (IsWin32NT())
		{
			// CSIDL_COMMON_APPDATA - 수정 권한이 없는 관계로...CSIDL_APPDATA 사용...
			BOOL bOk = SHGetSpecialFolderPath(NULL, strPath.GetBuffer(_MAX_PATH), CSIDL_APPDATA, TRUE);			
			strPath.ReleaseBuffer();

			if (bOk && strPath.CompareNoCase(acpxLocation())!=0)
				strPath += APPDATA_POSTFIX;
		}
		if (strPath.IsEmpty())
			strPath = acpxLocation();


		acpxSetDataLocation(strPath);
	}
	else if (strCmd.Find(_T("/dde"))!=-1)
	{
		// 연결 프로그램 초기화 설정

		SetDDE();
		
		if(GetLinkProgramCommandValue())
			SetLinkProgramCommandValue();

	}
	else if (strCmd.Find(_T("/init"))!=-1)	// 최초 설치일자 기록..
	{
		CString filename = acpxDataLocation(2) + _T("\\") + LOCK_FILE_NAME;
		typedef int (*CallFunc)();
		
		HINSTANCE hDll= ::LoadLibrary(filename);
		if (hDll)	
		{
			CallFunc lpCallFunc;
			lpCallFunc = (CallFunc)::GetProcAddress(hDll, "CpInitialize");
			if (lpCallFunc) 
				lpCallFunc();
			::FreeLibrary(hDll);
		}
	}
	else if (strCmd.Find(_T("/palette"))!=-1)	// 툴팔레트 등록
	{
		//WriteToolPalette();
		//RemoveToolPalette();
		//AppendToolPalette();
		
		CString strPath;
		strPath = acpxDataLocation() + _T("\\DynBlock\\Cadpower-Arch.atc");
		InitAtcFiles(strPath);
		RemoveToolPalette(PALETTE_TOOL_ID_01);
		AppendToolPalette(PALETTE_TOOL_ID_01, strPath, _T("Cadpower-Arch")); 

		strPath = acpxDataLocation() + _T("\\DynBlock\\Cadpower-Land.atc");
		InitAtcFiles(strPath);
		RemoveToolPalette(PALETTE_TOOL_ID_02);
		AppendToolPalette(PALETTE_TOOL_ID_02, strPath, _T("Cadpower-Land")); 

#ifdef _HCHCAD
		strPath = acpxLocation() + _T("\\HchSymbol\\HCH-Symbol.atc");
		InitAtcFiles(strPath);
		RemoveToolPalette(PALETTE_TOOL_ID_HCH);
		AppendToolPalette(PALETTE_TOOL_ID_HCH, strPath, _T("HCH-Symbol")); 
#endif//_HCHCAD		

	}
	else if (strCmd.Find(_T("/clean"))!=-1)	// 툴팔레트 제거.
	{
		//RemoveToolPalette();

		RemoveToolPalette(PALETTE_TOOL_ID_01);
		RemoveToolPalette(PALETTE_TOOL_ID_02);

#ifdef _HCHCAD
		RemoveToolPalette(PALETTE_TOOL_ID_HCH);
#endif//_HCHCAD		

	}
	else if (strCmd.Find(_T("/fontdelete"))!=-1)
	{
		DeleteFontFile(acpxLocation());
		DeleteFontFile(acpxDataLocation());
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
