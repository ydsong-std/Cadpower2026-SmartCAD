#ifndef __OS_H_1999
#define __OS_H_1999

//UINT GetOsVer(void);

//BOOL IsWin95();
//BOOL IsWin98();
//BOOL IsWinNT();		//4.0
//BOOL IsWin2000();	//5.0

CString GetOsVersion(); // added by lado
/*
PROCESSOR_INTEL_386
PROCESSOR_INTEL_486
PROCESSOR_INTEL_PENTIUM 
*/

BOOL IsWin32NT();
BOOL IsVistaLater();

DWORD GetProcessorType();
long GetTotalMemory(); //Mb

#endif