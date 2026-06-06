#ifndef __RG_PRINTER_H__
#define __RG_PRINTER_H__

#include "Winspool.h"
/////////////////////////////////////////////////////////////////////////
//
class  RgPrinter 
{
public:
	RgPrinter();
	~RgPrinter();

public:
	BOOL	AddPrinter(LPCTSTR sPrinterName, LPCTSTR sPortName, LPCTSTR sDriverName);
	BOOL	ExistPrinter(LPCTSTR sPrinterName);
	BOOL	GetPrinterInfo(LPCTSTR sPrinterName, HANDLE& hPrinter, LPBYTE& lpGetInfoBuf);
	BOOL	GetPrinterInfo(LPCTSTR sPrinterName, CString& sPortName, CString& sDriverName);
	BOOL	DeletePrinter(LPCTSTR sPrinterName);
	BOOL	SetPrinterPort(LPCTSTR sPrinter, LPCTSTR sPortName);

	CString GetEnvironment(int ver);
	BOOL	AddPrinterDriver(int ver, LPCTSTR sName, LPCTSTR sDriverPath, LPCTSTR sDataFile, LPCTSTR sConfigFile);
	BOOL	DeletePrinterDriver(int ver, LPCTSTR sDriverName);
	BOOL	ExistPrinterDriver(int ver, LPCTSTR sDriverName);

	BOOL	ExistPort(LPCTSTR sPortName);
	CString GetPortRegPath(LPCTSTR sMonitor, LPCTSTR sPortName);

	static BOOL	GetPrinterDevice(CString PrinterName, CString PrinterSpooler, CString PrinterPort, HANDLE* pDevMode, HANDLE* pDevNames);
};

#endif

