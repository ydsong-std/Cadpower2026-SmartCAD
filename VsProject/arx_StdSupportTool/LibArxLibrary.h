#pragma once



#include "StdDefault.h"



//////////////////////////////////////////////////////////////////////////


#if	defined(_ACR14)
	#define _ARXLIBX "AcadStdafx14.h"
	#include _ARXLIBX
	#pragma comment(lib, "acad.lib")
	#pragma comment(lib, "acedapi.lib")
	#pragma comment(lib, "acgiapi.lib")
	#pragma comment(lib, "asertvc4.lib")
	#pragma comment(lib, "asiatvc4.lib")
	#pragma comment(lib, "ism.lib")
	#pragma comment(lib, "libacbr.lib")
	#pragma comment(lib, "libacge.lib")
	#pragma comment(lib, "libacgex.lib")
	#pragma comment(lib, "rxapi.lib")
	#pragma comment(lib, "rxheap.lib")
#elif defined(_ACR15)
	#define _ARXLIBX "AcadStdafx15.h"
	#include _ARXLIBX
	#pragma comment(lib, "acad.lib")
	#pragma comment(lib, "acdb15.lib")
	#pragma comment(lib, "acedapi.lib")
	#pragma comment(lib, "acge15.lib")
	#pragma comment(lib, "acgiapi.lib")
	#pragma comment(lib, "achapi15.lib")
	#pragma comment(lib, "acismobj15.lib")
	#pragma comment(lib, "acrx15.lib")
	#pragma comment(lib, "acsiobj.lib")
	#pragma comment(lib, "acui15.lib")
	#pragma comment(lib, "acutil15.lib")
	#pragma comment(lib, "adui15.lib")
	#pragma comment(lib, "aseapi15.lib")
	#pragma comment(lib, "asiapi15.lib")
	#pragma comment(lib, "axauto15.lib")
	#pragma comment(lib, "oleaprot.lib")
	#pragma comment(lib, "rxapi.lib")
	#pragma comment(lib, "rxheap.lib")
#elif defined(_ACR16)
	#define _ARXLIBX "AcadStdafx16.h"
	#include _ARXLIBX
	#pragma comment(lib, "acad.lib")
	#pragma comment(lib, "acdb16.lib")
	#pragma comment(lib, "AcDblClkEditPE.lib")
	#pragma comment(lib, "AcDbMPolygon16.lib")
	#pragma comment(lib, "acedapi.lib")
	#pragma comment(lib, "acge16.lib")
	#pragma comment(lib, "acgiapi.lib")
	#pragma comment(lib, "achapi16.lib")
	#pragma comment(lib, "acISMobj16.lib")
	#pragma comment(lib, "AcTc.lib")
	#pragma comment(lib, "AcTcUi.lib")
	#pragma comment(lib, "acui16.lib")
	#pragma comment(lib, "adui16.lib")
	#pragma comment(lib, "aNav.lib")
	#pragma comment(lib, "aseapi16.lib")
	#pragma comment(lib, "asiapi16.lib")
	#pragma comment(lib, "axdb16.lib")
	#pragma comment(lib, "oleaprot.lib")	
	#pragma comment(lib, "rxapi.lib")	
	#pragma comment(lib, "rxheap.lib")	
#elif defined(_ACR17)
	#define _ARXLIBX "AcadStdafx17.h"
	#include _ARXLIBX
	#pragma comment(lib, "acad.lib")
	#pragma comment(lib, "AcCamera.lib")
	#pragma comment(lib, "acdb17.lib")
	#pragma comment(lib, "AcDblClkEditPE.lib")
	#pragma comment(lib, "acdbmgd.lib")
	#pragma comment(lib, "AcDbMPolygon17.lib")
	#pragma comment(lib, "acedapi.lib")
	#pragma comment(lib, "AcFdEval.lib")
	#pragma comment(lib, "AcFdUi.lib")
	#pragma comment(lib, "acge17.lib")
	#pragma comment(lib, "acgiapi.lib")
	#pragma comment(lib, "achapi17.lib")
	#pragma comment(lib, "acismobj17.lib")
	#pragma comment(lib, "AcSceneOE.lib")
	#pragma comment(lib, "AcTc.lib")
	#pragma comment(lib, "AcTcUi.lib")
	#pragma comment(lib, "acui17.lib")
	#pragma comment(lib, "adui17.lib")
	#pragma comment(lib, "aNav.lib")
	#pragma comment(lib, "aseapi17.lib")
	#pragma comment(lib, "asiapi17.lib")
	#pragma comment(lib, "axdb.lib")
	#pragma comment(lib, "oleaprot.lib")
	#pragma comment(lib, "rxapi.lib")
	#pragma comment(lib, "rxheap.lib")
#endif

#pragma message("Automatically include All Arx library header & link with " _ARXLIBX)



