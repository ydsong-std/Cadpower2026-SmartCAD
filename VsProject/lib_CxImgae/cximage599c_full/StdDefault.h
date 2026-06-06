#pragma once


//-- 최소한의 컴파일을 위한 기본 포함 헤더... 

//-- by iknow... 2006.5.15 --//	버전별 컴파일용 정의. ARX 에 링크되는 MFC버전을 사용해 자동 정의...
// ARX 버전별 LIB 자동 링크및. 공통 전처리를 위해..

#ifdef	_ACR14
#undef	_ACR14
#endif
#ifdef	_ACR15
#undef	_ACR15
#endif
#ifdef	_ACR16
#undef	_ACR16
#endif
#ifdef	_ACR17
#undef	_ACR17
#endif

#if	( (_MFC_VER >= 0x0400) && (_MFC_VER < 0x0430) )
#define _ACR14
#pragma message("_ACR14 defined...")
#elif	( (_MFC_VER >= 0x0430) && (_MFC_VER < 0x0700) )
#define _ACR15
#pragma message("_ACR15 defined...")
#elif	( (_MFC_VER >= 0x0700) && (_MFC_VER < 0x0800) )
#define _ACR16
#pragma message("_ACR16 defined...")
#else
#define _ACR17
#pragma message("_ACR17 defined...")
#endif

#ifdef _WIN64
#else
	#define IntDbId          Int32
	#define UIntPtr          uint
#endif

#if defined(_ACR15)	// mbcs ....  
	//-- by iknow... 2006.5.15 --// VC6 에서 컴파일시 _tstof 미정의로 인해 필요...
	#define	_tstof	atof	

//-- by iknow... 2006.5.15 --// VC6, 7 에서 컴파일시 CT2A, CA2T 미정의로 인해 필요...
	#define CT2A(x)	(x)
	#define CA2T(x)	(x)

// 2007.1 x64 Migration
	#define INT_PTR          int 
	#define UINT_PTR         UINT 
	#define LONG_PTR         long 
	#define ULONG_PTR        unsigned long
	#define GetClassLongPtr  GetClassLong
	#define SetClassLongPtr  SetClassLong
	#define GetWindowLongPtr GetWindowLong
	#define SetWindowLongPtr SetWindowLong
	#define GCLP_HICONSM     GCL_HICONSM
	#define GWLP_WNDPROC     GWL_WNDPROC
	#define DWORD_PTR        unsigned long
	#define GCLP_HCURSOR     GCL_HCURSOR
	#define IOCTL_STORAGE_GET_MEDIA_SERIAL_NUMBER CTL_CODE(IOCTL_STORAGE_BASE, 0x0304, METHOD_BUFFERED, FILE_ANY_ACCESS)
#endif

#if defined(_ACR16)
	#define CA2A(x)	(x)
	// 2007.1 x64 Migration
#endif

#if defined(_ACR17)	//  Temporary suppress warning C4996 for _wfopen ....
	#pragma warning(disable:4996)
	// 2007.1 x64 Migration

#endif

//-- by iknow... 2006.5.15 --// VC7 or later, building with pre-VC7 runtime libraries

#if (_MSC_VER >= 1300) && (WINVER < 0x0500)
extern "C" long _ftol( double ); //defined by VC6 C libs
	#if (_MSC_VER < 1400)	//-- by iknow... 2006.5.9 --//
		extern "C" long _ftol2( double dblSource ) { return _ftol( dblSource ); }
	#endif
#endif

