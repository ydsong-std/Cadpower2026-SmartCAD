#ifndef __RG_FILE_UTIL_
#define __RG_FILE_UTIL_

 void	    rg_GetDriveList(RgStringArray& slist);
 BOOL	    rg_isDirectory(LPCTSTR spath);
 BOOL      rg_isFileReadOnly(LPCTSTR spath);
 BOOL      rg_SetFileReadOnly(LPCTSTR spath, BOOL bReadOnly=false);
 BOOL	    rg_MakeDirectory(CString dd);
 void	    rg_makeFileNameUnique(CString& spath, LPCTSTR sHeader);
 CString   rg_makeFilePathShortString(CDC* pDC, CString string, int width);
 void	    rg_CopyDirectory(CString spath1, LPCTSTR spath2);
 void	    rg_DeleteDirectory(CString spath, BOOL bAllowUndo=false);
 BOOL	    rg_DeleteFile(LPCTSTR lpsfile, BOOL bAllowUndo=true);
 void	    rg_FindFile(CString spath, CString swild, RgStringArray& slist, BOOL bSubDir=true);
 BOOL	    rg_GetFileTime(LPCTSTR sFilepath, CTime& time, TCHAR mode=_T('w'));
 double    rg_GetFileSize(LPCTSTR sFilepath);
 BOOL	    rg_GetClipboardDragFiles(CWnd* pWnd, RgStringArray& flist);
 BOOL	    rg_SetClipboardDragFiles(CWnd* pWnd, RgStringArray& flist);
 BOOL	    rg_CreateShortCutFile(LPCTSTR strPathObj, LPCTSTR sArgument, LPCSTR strPathLink, int nShow=SW_SHOWNORMAL);
 BOOL	    rg_ExcuteByShortCut(LPCTSTR sExcutePath, LPCTSTR sArgument, LPCTSTR sLinkFile=NULL, int nShow=SW_SHOWNORMAL);
 BOOL	    rg_ExcuteProcessWait(CString szCmdLine, WORD wShowWindow=SW_SHOWDEFAULT);
 BOOL	    rg_ExcuteProcess(LPCTSTR pCmdLine, DWORD dwCreationFlags, WORD wShowWindow=SW_SHOWDEFAULT, STARTUPINFO* si=NULL, PROCESS_INFORMATION* pi=NULL);
 BOOL      rg_ExcuteProcess(LPCTSTR pCmdLine);

 void	    rg_SetWindowTop(HWND hWnd);
 BOOL	    rg_BringWindowToTop(HWND hWnd);
 void	    rg_SendMessageCopyData(HWND hWnd, CString str);
 BOOL	    rg_GetFileOpenDailog(LPCTSTR sDefExt, LPCTSTR sDefFile, LPCTSTR sftype, CString& sGetPath, CWnd* pParentWnd=NULL);
 BOOL	    rg_GetFileSaveDailog(LPCTSTR sDefExt, LPCTSTR sDefFile, LPCTSTR sftype, CString& sGetPath, CWnd* pParentWnd=NULL);
 BOOL	    rg_OpenExplorer(LPCTSTR spath);
 void	    rg_ShellOpen(LPCTSTR spath);
 BOOL	    rg_OpenFileProperty(LPCTSTR sfilePath);
 CString   rg_getDefaultBrowser();

 HINSTANCE rg_LoadLibrary(LPCTSTR sDllFile);

#endif