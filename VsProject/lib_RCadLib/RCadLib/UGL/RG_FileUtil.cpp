#include "stdafx.h"
//#include "RG_FileUtil.h"
#include <afxmt.h>

//--- 드라이브 리스트

void rg_GetDriveList(RgStringArray& slist)
{
	int nPos = 0;
    CString strDrive = _T("?:\\");

    DWORD dwDriveList = ::GetLogicalDrives ();
    while (dwDriveList) 
	{
        if (dwDriveList & 1) 
		{
            strDrive.SetAt (0, 0x41 + nPos);
			slist.Append(strDrive);
        }
        dwDriveList >>= 1;
        nPos++;
    }
}

//--- 디렉토리 검사

BOOL rg_isDirectory(LPCTSTR spath)
{
	int CNT = _tcslen(spath);
	if (CNT==0)
		return false;
	else if (CNT==3) // "C:\\" 드라이브
	{
		CString sdive(spath);	
		sdive.MakeUpper();

		RgStringArray slist;
		rg_GetDriveList(slist);
		if (slist.Contains(sdive))
			return true;
	}
	else if (!rg_ExistFile(spath))
		return false;

	WIN32_FIND_DATA fileinfo;
	HANDLE fFile = FindFirstFile(spath, &fileinfo);
	BOOL ret = false;
	if (fileinfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		ret = true;
	FindClose(fFile);
	return ret;
}


//--- Attribute 검사

BOOL rg_isFileReadOnly(LPCTSTR spath)
{
	WIN32_FIND_DATA fileinfo;
	HANDLE fFile = FindFirstFile(spath, &fileinfo);
	BOOL ret = false;
	if (fileinfo.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
		ret = true;
	FindClose(fFile);
	return ret;
}


//--- Attribute Readonly

BOOL rg_SetFileReadOnly(LPCTSTR spath, BOOL bReadOnly)
{
	WIN32_FIND_DATA fileinfo;
	HANDLE fFile = FindFirstFile(spath, &fileinfo);
	BOOL bAttrib = (fileinfo.dwFileAttributes & FILE_ATTRIBUTE_READONLY);

	BOOL ret = true;
	if (!bAttrib && bReadOnly)
		ret = SetFileAttributes(spath, fileinfo.dwFileAttributes&FILE_ATTRIBUTE_READONLY);
	else if (bAttrib && !bReadOnly)
		ret = SetFileAttributes(spath, fileinfo.dwFileAttributes&~FILE_ATTRIBUTE_READONLY);

	FindClose(fFile);
	return ret;
}

//---- 하위 디렉토리까지 자동생성

BOOL rg_MakeDirectory(CString dd)
{
	// 기존에 디렉토리가 있으면
	if (rg_isDirectory(dd))
		return false;

	RgStringArray slist;
	rg_strsplit(dd, slist, _T('\\'));
	if (slist.Length()==0)
		return false;

	CString spath = slist[0];
	for (int in=1; in<slist.Length(); in++)
	{
		spath += (_T("\\") + slist[in]);
		if (CreateDirectory(spath, NULL))
			SetFileAttributes(spath, FILE_ATTRIBUTE_NORMAL);
	}

	return rg_isDirectory(dd);
}


//--- 복사를 하기위해서 화일이나 폴더명을 유일하게 만든다.
//	  sHeader : 사본 - xxx

void rg_makeFileNameUnique(CString& spath, LPCTSTR sHeader)
{
	if (rg_isDirectory(spath)); // 존재하는 디렉토리
	else if (!rg_ExistFile(spath))
		return;

	CString sfName, sDir, sFilePath, sFilePath_new;
	sDir = rg_getFilePath(spath);
	sfName = rg_getFileName(spath);

	sFilePath.Format(_T("%s\\%s%s"), sDir,sHeader,sfName);
	if (!rg_isDirectory(sFilePath) && !rg_ExistFile(sFilePath))
	{
		spath = sFilePath;
		return;
	}

	for (int in=2; in<1000; in++)
	{
		sFilePath_new.Format(_T("%s (%d)"), sFilePath, in);
		if (!rg_isDirectory(sFilePath_new) && !rg_ExistFile(sFilePath_new))
		{
			spath = sFilePath_new;
			return;
		}
	}
}

//--- 파일패스를 width에 맞게 줄인다.
//    이때 파일명은 항상 보이게 한다.
//

CString rg_makeFilePathShortString(CDC* pDC, CString lpszLong, int width)
{
	RgStringArray slist;
	rg_strsplit(lpszLong, slist, _T('\\'));

	int CNT = slist.Length();
	if (CNT<3)
	{
		return rg_getShortString(pDC, lpszLong, width);
	}
	else
	{
		CString sHead = (slist[0] + _T("\\"));
		CString sTail = (CString(_T("\\")) + slist[CNT-1]);
		CString sMid, str;
		for (int in=1; in<CNT-1; in++)
			sMid += (_T("\\")+slist[in]);

		int head = pDC->GetTextExtent(sHead).cx;
		int tail = pDC->GetTextExtent(sTail).cx;
		str.Format(_T("%s%s%s"), sHead, rg_getShortString(pDC, sMid.Mid(1), width-head-tail), sTail);
		return str;
	}
}

//--- 하부 디렉토리까지 복사
//		rg_CopyDirectory("C:\\ddd", "c:\temp");

void rg_CopyDirectory(CString spath1, LPCTSTR spath2)
{
	CString sfile;
    CFileFind finder;
	BOOL bWorking = finder.FindFile(spath1+_T("\\*.*"));
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		sfile.Format(_T("%s\\%s"), spath2, finder.GetFileName());
		if (finder.IsDirectory())
		{
			if (finder.IsDots()) continue;
			if (rg_MakeDirectory(sfile))
				rg_CopyDirectory(finder.GetFilePath(), sfile);
		}
		else
		{
			::CopyFile(finder.GetFilePath(), sfile, false);
		}
	}
}

//--- 하부 디렉토리까지 삭제
//		rg_DeleteDirectory("C:\\ddd");

void rg_DeleteDirectory(CString spath, BOOL bAllowUndo)
{
    CFileFind finder;
	int idir=0;
	BOOL bWorking = finder.FindFile(spath+_T("\\*.*"));
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		if (finder.IsDirectory())
		{
			if (!finder.IsDots())
			{
				idir++;
				rg_DeleteDirectory(finder.GetFilePath());
			}
		}
		else
		{
			rg_DeleteFile(finder.GetFilePath(), bAllowUndo);
		}
	}
	finder.Close();

	rg_DeleteFile(spath, bAllowUndo);
}


//---- 파일 휴지통으로 지우기

BOOL rg_DeleteFile(LPCTSTR lpsfile, BOOL bAllowUndo)
{
	if (!bAllowUndo)
	{
		if (rg_isDirectory(lpsfile))
			return ::RemoveDirectory(lpsfile);
		return ::DeleteFile(lpsfile);
	}
	
	SHFILEOPSTRUCT fos;
	TCHAR file[1024] = _T("");
	CString fileName = lpsfile;

	_tcsncpy(file, fileName, fileName.GetLength());
	file[fileName.GetLength()] = _T('\0');      // 파일의 끝
	file[fileName.GetLength() + 1] = _T('\0');  // 목록의 끝

	memset(&fos, 0, sizeof(fos));
	fos.wFunc = FO_DELETE;
	fos.pFrom = file;
	fos.fFlags = FOF_ALLOWUNDO; // 휴지통으로

	BOOL result = (SHFileOperation(&fos) == 0); // 성공하면 0을 리턴
	return result;
}

//--- 하부 디렉토리까지 Find
//		rg_FindFile("C:\\temp", "*.dwg");

void rg_FindFile(CString spath, CString swild, RgStringArray& slist, BOOL bSubDir)
{
    CFileFind finder;
	BOOL bWorking;
	
	bWorking = finder.FindFile(spath+_T("\\")+swild);
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		if (!finder.IsDirectory())
			slist.Append(finder.GetFilePath());
	}
	finder.Close();

	if (bSubDir)
	{
		bWorking = finder.FindFile(spath+_T("\\*.*"));
		while (bWorking)
		{
			bWorking = finder.FindNextFile();
			if (finder.IsDirectory() && !finder.IsDots())
				rg_FindFile(finder.GetFilePath(), swild, slist);
		}
		finder.Close();
	}
}

//---- CFileFind를 설정한다.

BOOL rg_GetFileFind(LPCTSTR sFilepath, CFileFind& finder)
{
	if (!finder.FindFile(sFilepath))
		return false;
	finder.FindNextFile();
	if (finder.GetFilePath().CompareNoCase(sFilepath)!=0)
		return false;
	return true;
}


//--- 화일의 날짜를 얻는다.
//    mode = w : write
//         = c : Creation
//         = a : Access 

BOOL rg_GetFileTime(LPCTSTR sFilepath, CTime& time, TCHAR mode)
{
	CFileFind finder;
	if (!rg_GetFileFind(sFilepath, finder))
		return false;

	switch(mode)
	{
	case 'w': finder.GetLastWriteTime(time);	break;
	case 'c': finder.GetCreationTime(time);		break;
	case 'a': finder.GetLastAccessTime(time);	break;
	default : return false;
	}
	return true;
}

//--- 화일의 크기를 얻는다.

double rg_GetFileSize(LPCTSTR sFilepath)
{
	CFileFind finder;
	if (!rg_GetFileFind(sFilepath, finder))
		return 0;

	double size = finder.GetLength()/1024.0;
	return size;
}


//--- Clipboard로 부터 FileList 얻기

BOOL rg_GetClipboardDragFiles(CWnd* pWnd, RgStringArray& flist)
{
	UINT ct,nStrSize,nFiles;
	TCHAR* pst;
	HDROP hDrop;

	pWnd->OpenClipboard();
	if (NULL==(hDrop=(HDROP)GetClipboardData(CF_HDROP)))
	{
		CloseClipboard();
		return false;
	}

	nFiles=DragQueryFile(hDrop,0xFFFFFFFF,NULL,0);
	for (ct=0; ct<nFiles; ct++)
	{
		if((nStrSize=DragQueryFile(hDrop,ct,NULL,0))<=0) continue;
		if((pst = new TCHAR[++nStrSize])==NULL)
		{
			CloseClipboard();
			return false;
		}

		DragQueryFile(hDrop,ct,pst,nStrSize);
		flist.Append(pst);
		delete pst;
	}

	CloseClipboard();
	return true;
}

//--- FileList를 Clipboard로 Write한다.

BOOL rg_SetClipboardDragFiles(CWnd* pWnd, RgStringArray& flist)
{
	int CNT=0, in=0;
	for (in=0; in<flist.Length(); in++)
		CNT += (flist[in].GetLength()+1);

	DROPFILES dobj = { 20, { 0, 0 }, 0, 1 };
	int nLen = CNT; // sizeof(sFiles);
	int nGblLen = sizeof(dobj) + nLen*2 + 5;//lots of nulls and multibyte_char
	HGLOBAL hGbl = GlobalAlloc(GMEM_ZEROINIT|GMEM_MOVEABLE|GMEM_DDESHARE, nGblLen);

	LPDROPFILES pDropFiles = (LPDROPFILES)GlobalLock(hGbl);
	pDropFiles->pFiles = sizeof(DROPFILES);
	LPTSTR pszFile = ((LPTSTR)pDropFiles)+sizeof(DROPFILES);

	for (in=0; in<flist.Length(); in++)
	{
		_tcscpy(pszFile, flist[in].GetBuffer(0));
		pszFile += (flist[in].GetLength()+1);
	}
	::GlobalUnlock(hGbl);

	if ( pWnd->OpenClipboard() )
	{
	   EmptyClipboard();
	   SetClipboardData( CF_HDROP, hGbl );
	   CloseClipboard();
	   return true;
	}
	return false;
}

//--- ShortCutFile 만들기

BOOL rg_CreateShortCutFile(LPCTSTR strPathObj, LPCTSTR lpsArgu, LPCTSTR strPathLink, int nShow)
{
	IShellLink* psl;

	CoInitialize(NULL);

    HRESULT  hres = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
											IID_IShellLink, (LPVOID*) &psl);
    if (!SUCCEEDED(hres))
		return false;

    IPersistFile* ppf;

	CString sArgument;
	sArgument.Format(_T("%s"), lpsArgu);

	psl->SetPath(strPathObj);
	psl->SetArguments(sArgument);
	psl->SetWorkingDirectory(rg_getFilePath(strPathObj));
	psl->SetShowCmd(nShow);//	SW_SHOWNORMAL

    hres = psl->QueryInterface( IID_IPersistFile, (LPVOID *) &ppf);

    if (SUCCEEDED(hres))
    {
#ifndef UNICODE
		WCHAR wsz[MAX_PATH]={0};
        MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, strPathLink, -1, wsz, MAX_PATH);
        hres = ppf->Save((LPCOLESTR)wsz, TRUE);
#else
		hres = ppf->Save(strPathLink, TRUE);
#endif
        ppf->Release();
    }
    psl->Release();

	return (hres==S_OK);
}

//--- ShortCut 파일로 실행하기

BOOL rg_ExcuteByShortCut(LPCTSTR sExcutePath, LPCTSTR sArgument, LPCTSTR sLinkFile, int nShow)
{
	BOOL bTempFile = false;
	CString sLnkFile = sLinkFile;
	if (!sLinkFile)
	{
		TCHAR TempPath[1024]={0};
		::GetTempPath(1024, TempPath);
		TCHAR*	tmpFile = ::_ttempnam(TempPath, _T("temp"));
		sLnkFile.Format(_T("%s.lnk"), tmpFile);
		bTempFile = true;
	}
 	if (!rg_CreateShortCutFile(sExcutePath, sArgument, sLnkFile, nShow))
		return false;

	CString scmd;
	scmd.Format(_T("%s %s"), _T("rundll32.exe url.dll,FileProtocolHandler"), sLnkFile);
	//BOOL bRet = !(::WinExec(scmd, SW_SHOWNORMAL) < 32);
	BOOL bRet = rg_ExcuteProcessWait(scmd);

	if (bTempFile)
		::DeleteFile(sLnkFile);

	return bRet;
}

//--- Process 실행이 끝남을 기다림
	typedef struct
	{
		CString strPathName;
		CEvent* pTermThreadEvent;
		WORD wShowWindow;
	} THREADINFO, *FAR LPTHREADINFO;

	UINT LaunchAndWait(LPVOID pParam)
	{
		LPTHREADINFO pThreadInfo = (LPTHREADINFO) pParam;
		PROCESS_INFORMATION stProcessInfo;
		if(rg_ExcuteProcess(pThreadInfo->strPathName, NORMAL_PRIORITY_CLASS, pThreadInfo->wShowWindow, NULL, &stProcessInfo))
		{
			HANDLE hThreads[2];
			hThreads[0] = pThreadInfo->pTermThreadEvent->m_hObject;
			hThreads[1] = stProcessInfo.hProcess;
			DWORD dwIndex = WaitForMultipleObjects(2, hThreads, FALSE, INFINITE);
			CloseHandle(stProcessInfo.hThread);
			CloseHandle(stProcessInfo.hProcess);
			pThreadInfo->pTermThreadEvent->SetEvent();
			if(pThreadInfo)
				delete pThreadInfo;
		}
		else
			pThreadInfo->pTermThreadEvent->SetEvent();
		return 0;
	}
//
// wShowWindow = SW_SHOWDEFAULT or SW_HIDE
//

BOOL rg_ExcuteProcessWait(CString szCmdLine, WORD wShowWindow)
{
	LPTHREADINFO pThreadInfo = new THREADINFO;
	CEvent *pThreadEvent = new CEvent(FALSE, TRUE); 
	ASSERT_VALID(pThreadEvent);
	if (pThreadInfo)
	{
		pThreadInfo->pTermThreadEvent = pThreadEvent;
		pThreadInfo->strPathName = szCmdLine;
		pThreadInfo->wShowWindow = wShowWindow;
		AfxBeginThread(LaunchAndWait, pThreadInfo);
		WaitForSingleObject(pThreadEvent->m_hObject, INFINITE);
		return TRUE;
	}
	return FALSE;
}


BOOL rg_ExcuteProcess(LPCTSTR pCmdLine, DWORD dwCreationFlags, WORD wShowWindow, STARTUPINFO* si, PROCESS_INFORMATION* pi)
{
	STARTUPINFO _si;
	PROCESS_INFORMATION _pi;
	if (!si)
	{
		memset(&_si, 0, sizeof(STARTUPINFO));
		_si.cb = sizeof(STARTUPINFO);
		_si.dwFlags = STARTF_USESHOWWINDOW;
		_si.wShowWindow = wShowWindow; //SW_SHOWDEFAULT;
		si = &_si;
	}
	if (!pi)
	{
		pi = &_pi;
	}

	return CreateProcess(NULL, (LPTSTR)pCmdLine, NULL, NULL, FALSE,
							dwCreationFlags, NULL, NULL, si, pi);
}


BOOL rg_ExcuteProcess(LPCTSTR pCmdLine)
{
	return rg_ExcuteProcess(pCmdLine, CREATE_DEFAULT_ERROR_MODE, SW_SHOWDEFAULT, NULL, NULL);
}

//--- 외부DLL 올리기

HINSTANCE rg_LoadLibrary(LPCTSTR sDllFile)
{
	TCHAR sCurDir[256];
	::GetCurrentDirectory(255,sCurDir);
	::SetCurrentDirectory(rg_getFilePath(sDllFile));

	HINSTANCE hDll = ::AfxLoadLibrary(sDllFile);

	::SetCurrentDirectory(sCurDir);
	return hDll;
}

//////////////////////////////////////////////////////////////////////////////////
/////
///// Find Window
/////
//////////////////////////////////////////////////////////////////////////////////


void rg_SetWindowTop(HWND hWnd)
{
	::SetWindowPos(hWnd, HWND_TOP,0,0,0,0,SWP_NOSIZE|SWP_NOMOVE);
}


BOOL rg_BringWindowToTop(HWND hWnd)
{
	if (!hWnd || !::IsWindow(hWnd))
		return false;

	CWnd *pWnd = CWnd::FromHandle(hWnd);
	if (pWnd)
	{
		pWnd->BringWindowToTop();
		CWnd *pChildWnd = pWnd->GetLastActivePopup();
		if (pChildWnd->IsIconic()==TRUE)
		{
			pChildWnd->ShowWindow(SW_RESTORE);
//			pChildWnd->ShowWindow(SW_SHOWNORMAL);
		}
		if (pChildWnd != NULL && pChildWnd != pWnd)
		{
			pWnd->BringWindowToTop();
			pWnd->SetForegroundWindow();
		} 
		else pWnd->SetForegroundWindow();
	}
	return true;
}


void rg_SendMessageCopyData(HWND hWnd, CString str)
{
	COPYDATASTRUCT cmdMsg;
	cmdMsg.dwData = (DWORD)1;
	cmdMsg.cbData = (DWORD)_tcslen(str) + 1;
	cmdMsg.lpData = str.GetBuffer(str.GetLength()+1) ;
	SendMessage(hWnd, WM_COPYDATA, NULL, (LPARAM)&cmdMsg);
}


BOOL rg_GetFileOpenDailog(LPCTSTR sDefExt, LPCTSTR sDefFile, LPCTSTR sftype, CString& sGetPath, CWnd* pParentWnd)
{

	CFileDialog fDlg(TRUE, sDefExt, sDefFile, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, sftype, pParentWnd);
	if (fDlg.DoModal() == IDOK)
	{
		sGetPath  = fDlg.GetPathName();
		return true;
	}
	return false;
}


BOOL rg_GetFileSaveDailog(LPCTSTR sDefExt, LPCTSTR sDefFile, LPCTSTR sftype, CString& sGetPath, CWnd* pParentWnd)
{
	CFileDialog fDlg(FALSE, sDefExt, sDefFile, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, sftype, pParentWnd);
	if (fDlg.DoModal() == IDOK)
	{
		sGetPath  = fDlg.GetPathName();
		return true;
	}
	return false;
}

/*
//--- 탐색기를 open한다.

BOOL rg_OpenExplorer(LPCTSTR spath)
{
	TCHAR sWindir[100];
	::GetWindowsDirectory(sWindir, 100);

	CString sexe;
	sexe.Format(_T"%s\\EXPLORER.EXE /n,/e,\"%s\""), sWindir, spath);

	if (::WinExec(sexe, SW_SHOWNORMAL)<32)
		return false;
	return true;
}
*/

//--- 등록된 프로그램 실행
//    spath가 디렉토리 이면 탐색기 open됨

void rg_ShellOpen(LPCTSTR spath)
{
	ShellExecute(NULL, _T("open"), spath, NULL, NULL, SW_SHOWNORMAL);
}

//--- File의 등록정보를 실행한다.

BOOL rg_OpenFileProperty(LPCTSTR sfilePath)
{
	SHELLEXECUTEINFO sei;

	ZeroMemory(&sei, sizeof(sei));
	sei.cbSize = sizeof(sei);
	sei.lpFile = sfilePath;		 // 파일 이름
	sei.lpVerb = _T("properties");
	sei.fMask  = SEE_MASK_INVOKEIDLIST;

	return ShellExecuteEx(&sei);
}

//--- 디폴트 부라우저의 패스

CString rg_getDefaultBrowser()
{
	CString spath;
	if (!rg_GetRegValue(HKEY_CLASSES_ROOT, _T("http\\shell\\open\\command"), _T(""), spath))
		return spath;

	int post = spath.ReverseFind(_T(' '));
	if (post!=-1)
		spath = spath.Mid(0, post);
	return spath;
}
