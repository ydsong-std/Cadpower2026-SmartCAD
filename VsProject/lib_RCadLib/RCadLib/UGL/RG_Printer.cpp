#include "stdafx.h"
//#include "RG_Printer.h"

///////////////////////////////////////////////////////////////////////////
// RgPrinter Implementation

RgPrinter::RgPrinter()
{
}

RgPrinter::~RgPrinter()
{
}


BOOL RgPrinter::AddPrinter(LPCTSTR sName, LPCTSTR sPortName, LPCTSTR sDriverName)
{
	PRINTER_INFO_2 pi2;
	ZeroMemory(&pi2, sizeof(PRINTER_INFO_2));
	pi2.pPrinterName	= (LPTSTR)sName;
	pi2.pPortName		= (LPTSTR)sPortName;
	pi2.pDriverName		= (LPTSTR)sDriverName;
	pi2.pPrintProcessor	= _T("WinPrint");

	HANDLE hPrinter = ::AddPrinter(NULL, 2, (LPBYTE)&pi2);
	if (hPrinter != NULL) 
	{
		ClosePrinter(hPrinter);
		return true;
	}
	return false;
}

BOOL RgPrinter::ExistPrinter(LPCTSTR sPrinterName)
{
	HANDLE hPrinter;
	if (!::OpenPrinter((LPTSTR)sPrinterName, &hPrinter, NULL))
		return false;

	ClosePrinter(hPrinter);
	return true;
}

BOOL RgPrinter::GetPrinterInfo(LPCTSTR sPrinterName, HANDLE& hPrinter, LPBYTE& lpGetInfoBuf)
{
	if (!::OpenPrinter((LPTSTR)sPrinterName, &hPrinter, NULL))
		return false;

	DWORD dwBytesNeeded;
	DWORD dwBytesReturned;

	GetPrinter(hPrinter, 2, NULL, 0, &dwBytesNeeded);
	lpGetInfoBuf = (LPBYTE)GlobalAlloc(GPTR, dwBytesNeeded);

	BOOL bRet = ::GetPrinter(hPrinter, 2, lpGetInfoBuf, dwBytesNeeded, &dwBytesReturned);
	return bRet;
}

BOOL RgPrinter::GetPrinterInfo(LPCTSTR sPrinterName, CString& sPortName, CString& sDriverName)
{
	HANDLE hPrinter;
	LPBYTE lpGetInfoBuf;
	if (GetPrinterInfo(sPrinterName, hPrinter, lpGetInfoBuf))
	{
		LPPRINTER_INFO_2 pi2 = (LPPRINTER_INFO_2)lpGetInfoBuf;
		sPortName 	= pi2->pPortName;
		sDriverName	= pi2->pDriverName;
		::GlobalFree(lpGetInfoBuf);
		::ClosePrinter(hPrinter);
		return true;
	}
	return false;
}

BOOL RgPrinter::DeletePrinter(LPCTSTR sPrinterName)
{
	HANDLE hPrinter = NULL;
	PRINTER_DEFAULTS pd;
	BOOL bFlag;

	// make sure it has been reset
	ZeroMemory(&pd, sizeof(pd));
	pd.DesiredAccess = PRINTER_ALL_ACCESS;

	bFlag = ::OpenPrinter((TCHAR *)sPrinterName, &hPrinter, &pd);
	if (!bFlag || (hPrinter== NULL)) 
	{
		return false;
	}
	else 
	{
		if (::DeletePrinter(hPrinter) == FALSE)
		{
			return false;
		}
	}
	return true;
}


BOOL RgPrinter::SetPrinterPort(LPCTSTR sPrinterName, LPCTSTR sPortName)
{
	HANDLE hPrinter;
	LPBYTE lpGetInfoBuf;
	if (GetPrinterInfo(sPrinterName, hPrinter, lpGetInfoBuf))
	{
		LPPRINTER_INFO_2 pi2 = (LPPRINTER_INFO_2)lpGetInfoBuf;
//		pi2->pPortName = (LPSTR)sPortName;
		
		BOOL ret = ::SetPrinter(hPrinter, 2, lpGetInfoBuf, 0);
		::GlobalFree(lpGetInfoBuf);
		::ClosePrinter(hPrinter);
		return ret;
	}
	return false;
}





CString RgPrinter::GetEnvironment(int ver)
{
	CString sEnvironment;
	switch(ver)
	{
	case 0:	sEnvironment=_T("Windows 4.0");	break;
	case 1:	break;
	case 2:	
	case 3:	sEnvironment=_T("Windows NT x86"); break;
	}
	return sEnvironment;
}


//--- Add PrinterDriver
//    0 = Windows 95/98/Me. 
//	  1 = Windows NT 3.51. 
//    2 = Windows NT 4.0. 
//    3 = Windows 2000/XP. 
//
BOOL RgPrinter::AddPrinterDriver(int ver, LPCTSTR sName, LPCTSTR lpsDriverPath, LPCTSTR lpsDataFile, LPCTSTR lpsConfigFile)
{
	CString sEnvironment = GetEnvironment(ver);
	if (sEnvironment.IsEmpty())
		return false;

	if (!rg_ExistFile(lpsDriverPath) || !rg_ExistFile(lpsDataFile) || !rg_ExistFile(lpsConfigFile))
		return false;

	CString systemDir, sDrvPath, sDriverPath, sDataFile, sConfigFile;
	{
		TCHAR spath[256];
		::GetSystemDirectory(spath, 255);
		systemDir=spath;
	}
	sDrvPath.Format(_T("%s\\spool\\drivers\\w32x86"), systemDir);
	sDriverPath.Format(_T("%s\\%s"), sDrvPath, rg_getFileName(lpsDriverPath));
	sDataFile.Format(_T("%s\\%s"), sDrvPath, rg_getFileName(lpsDataFile));
	sConfigFile.Format(_T("%s\\%s"), sDrvPath, rg_getFileName(lpsConfigFile));

	if (!rg_ExistFile(sDriverPath))
		::CopyFile(lpsDriverPath, sDriverPath, true);
	if (!rg_ExistFile(sDataFile))
		::CopyFile(lpsDataFile, sDataFile, true);
	if (!rg_ExistFile(sConfigFile))
		::CopyFile(lpsConfigFile, sConfigFile, true);


	DRIVER_INFO_2 di2;
	ZeroMemory(&di2, sizeof(DRIVER_INFO_2));
	di2.cVersion        = ver;
	di2.pName			= (LPTSTR)(LPCTSTR)sName;
	di2.pEnvironment	= (LPTSTR)(LPCTSTR)sEnvironment;
	di2.pDriverPath		= (LPTSTR)(LPCTSTR)sDriverPath;
	di2.pDataFile		= (LPTSTR)(LPCTSTR)sDataFile;
	di2.pConfigFile		= (LPTSTR)(LPCTSTR)sConfigFile;

	return ::AddPrinterDriver(NULL,2,(LPBYTE)&di2);
}


BOOL RgPrinter::DeletePrinterDriver(int ver, LPCTSTR sDriverName)
{
	CString sEnvironment = GetEnvironment(ver);
	if (sEnvironment.IsEmpty())
		return false;

	return ::DeletePrinterDriver(NULL, (LPTSTR)(LPCTSTR)sEnvironment, (LPTSTR)(LPCTSTR)sDriverName);
}


BOOL RgPrinter::ExistPrinterDriver(int ver, LPCTSTR sDriverName)
{
	CString sEnvironment = GetEnvironment(ver);
	if (sEnvironment.IsEmpty())
		return false;
	
	LPBYTE lpGetInfoBuf;
	DWORD needed, returned;
	LPTSTR lpsEnvName = (LPTSTR)(LPCTSTR)sEnvironment;

	::EnumPrinterDrivers(NULL, lpsEnvName, 2, NULL, 0, &needed, &returned);
	lpGetInfoBuf = (LPBYTE)GlobalAlloc(GPTR, needed);

	BOOL ret = ::EnumPrinterDrivers(NULL, lpsEnvName, 2, lpGetInfoBuf, needed, &needed, &returned);
	if (ret)
	{
		ret=false;
		DRIVER_INFO_2* di = (DRIVER_INFO_2 *)lpGetInfoBuf;
		for (DWORD i=0; i<returned; i++)
		{
			if (lstrcmp(di[i].pName, sDriverName) == 0)
			{
			   ret=true;
			   break;
			}
		}
	}
	::GlobalFree(lpGetInfoBuf);
	return ret;
}


BOOL RgPrinter::ExistPort(LPCTSTR sPortName)
{
	LPBYTE lpGetInfoBuf;
	DWORD dwBytesNeeded, dwBytesReturned;

	::EnumPorts(NULL, 1, NULL, 0, &dwBytesNeeded, &dwBytesReturned);
	lpGetInfoBuf = (LPBYTE)GlobalAlloc(GPTR, dwBytesNeeded);

	BOOL ret = ::EnumPorts(NULL, 1, lpGetInfoBuf, dwBytesNeeded, &dwBytesNeeded, &dwBytesReturned);
	if (ret)
	{
		ret=false;
		PORT_INFO_1* pi = (PORT_INFO_1 *)lpGetInfoBuf;
		for (DWORD i=0; i<dwBytesReturned; i++)
		{
			if (lstrcmp(pi[i].pName, sPortName) == 0)
			{
				ret=true;
				break;
			}
		}
	}
	::GlobalFree(lpGetInfoBuf);
	return ret;
}

CString RgPrinter::GetPortRegPath(LPCTSTR sMonitor, LPCTSTR sPortName)
{
	CString sPost;
	sPost.Format(_T("SYSTEM\\CurrentControlSet\\Control\\Print\\Monitors\\%s\\Ports\\%s"), sMonitor, sPortName);
	return sPost;
}

//--- 지정하는 프린터의 DevMode, DevName을 구한다.
//
BOOL RgPrinter::GetPrinterDevice(CString PrinterName, CString PrinterSpooler, CString PrinterPort, 
								 HANDLE* pDevMode, HANDLE* pDevNames)
// hDeMode - Handle to the current DEVMODE structure
// hDevNames - Handle to the current DEVNAMES structure
// PrinterName - E.g. HP LaserJet 4L
// PrinterSpooler - e.g. "winspool"
// PrinterPort - e.g. "LPT1:"
{
	// we only update the existing hDevMode and hDevNames objects if we can successfgully setup the
	// new hDevMode and hDevNames objects
	HANDLE	local_hDevMode = INVALID_HANDLE_VALUE ;
	HANDLE	local_hDevNames = INVALID_HANDLE_VALUE ;

	// To setup the new local_hDevMode object we need to open the printer name to get the information
	HANDLE	hPrinter;
	TCHAR	*pPrinter = new TCHAR[PrinterName.GetLength() + 1] ;
	ASSERT(pPrinter) ;
	_tcscpy(pPrinter, PrinterName) ;
	if (!OpenPrinter(pPrinter, &hPrinter, NULL))
		{
		delete []pPrinter ;
		return false ;
		}

	// A zero for last param returns the size of buffer needed for the information to be returned
	int nSize = DocumentProperties(NULL, hPrinter, pPrinter, NULL, NULL, 0);
	ASSERT(nSize >= 0);
	local_hDevMode = ::GlobalAlloc(GHND, nSize) ;							// allocate on heap
	LPDEVMODE lpDevMode = (LPDEVMODE)::GlobalLock(local_hDevMode);		// lock it

	// Fill in the rest of the structure.
	if (DocumentProperties(NULL, hPrinter, pPrinter, lpDevMode, NULL, DM_OUT_BUFFER) != IDOK)
		{
		// failed to read printer properties, abort
		ASSERT(::GlobalFlags(local_hDevMode) != GMEM_INVALID_HANDLE);
		UINT nCount = ::GlobalFlags(local_hDevMode) & GMEM_LOCKCOUNT;
		while (nCount--)
			::GlobalUnlock(local_hDevMode);

		// finally, really free the handle
		::GlobalFree(local_hDevMode);
		local_hDevMode = NULL;
		ClosePrinter(hPrinter);
		delete []pPrinter ;
		return false ;
		}
	// finsihed interrogating for DEVMODE structure
	::GlobalUnlock(local_hDevMode) ;
	ClosePrinter(hPrinter);
	delete []pPrinter ;

	// we need to allocate a new DEVNAMES object on the global heap
	// we also need the size to include the strings PrinterName, PrinterSpooler and PrinterPort
	// Layout is:
	// DEVNAMES structure
	// PrinterSpooler\0
	// PrinterName\0
	// PrinterPort\0
	int	size = sizeof(DEVNAMES) + PrinterName.GetLength() + 1 + PrinterSpooler.GetLength() + 1 + PrinterPort.GetLength() + 1 ;
	local_hDevNames = ::GlobalAlloc(GHND, size) ;								// allocate on heap
	LPDEVNAMES	pNewDevNames = (LPDEVNAMES)::GlobalLock(local_hDevNames) ;	// lock it
	memset(pNewDevNames, 0, size) ;											// init to 0
	
	// add the 3 strings to the end of the structure
	_tcscpy((TCHAR*)((TCHAR*)pNewDevNames + sizeof(DEVNAMES)), PrinterSpooler) ;
	pNewDevNames->wDriverOffset = sizeof(DEVNAMES) ;
	_tcscpy((TCHAR*)((TCHAR*)pNewDevNames + sizeof(DEVNAMES)) + PrinterSpooler.GetLength() + 1, PrinterName) ;
	pNewDevNames->wDeviceOffset = sizeof(DEVNAMES) + PrinterSpooler.GetLength() + 1 ;
	_tcscpy((TCHAR*)((TCHAR*)pNewDevNames + sizeof(DEVNAMES)) + PrinterSpooler.GetLength() + 1 + PrinterName.GetLength() + 1, PrinterPort) ;
	pNewDevNames->wOutputOffset = sizeof(DEVNAMES) + PrinterSpooler.GetLength() + 1 + PrinterName.GetLength() + 1 ;
	//pNewDevNames->wDefault = lpDevNames->wDefault ;
	::GlobalUnlock(local_hDevNames) ;											// free it
	// now update the handles that were passed in
	// free the existing handles if they exist first
/*
	if (hDevMode != NULL && hDevMode != INVALID_HANDLE_VALUE)
		{
		ASSERT(::GlobalFlags(hDevMode) != GMEM_INVALID_HANDLE);
		UINT nCount = ::GlobalFlags(hDevMode) & GMEM_LOCKCOUNT;
		while (nCount--)
			::GlobalUnlock(hDevMode);

		// finally, really free the handle
		::GlobalFree(hDevMode);
		hDevMode = INVALID_HANDLE_VALUE ;
		}
	if (hDevNames != NULL && hDevNames != INVALID_HANDLE_VALUE)
		{
		ASSERT(::GlobalFlags(hDevNames) != GMEM_INVALID_HANDLE);
		UINT nCount = ::GlobalFlags(hDevNames) & GMEM_LOCKCOUNT;
		while (nCount--)
			::GlobalUnlock(hDevNames);

		// finally, really free the handle
		::GlobalFree(hDevNames);
		hDevNames = INVALID_HANDLE_VALUE ;
		}
*/
	*pDevMode = local_hDevMode ;
	*pDevNames = local_hDevNames ;

	return true ;			// success!
}

