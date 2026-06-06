// made by lado

#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"


#define MODULENAME _T("Cp90Wall.irx") 

extern int WID_WOT_Flag, ang_chk;
extern double bkin_ang;
extern ads_point bkin_pt, lm_base_pt;

// wall modify module은 그 내부 구현 방식상 다음의 두 함수가 연달아서 이루어져야 한다.
// 즉, 'CallWallOpenDlg()'에서 하나의 구조체를 초기화하고, 'Wot4Export()'에서 그 구조체를
// 사용하고 있는 것이다. 그 때문에, 해당 module을 올려서 아래 두 함수를 사용할 경우
// 해당 module이 정상적으로 올라와 있는 상태를 유지시켜 주어야만 한다.
//
// 이에 대한 방법은 몇가지가 있는데, 한가지 전제는 CADPOWER loader가 일괄적으로 모든
// CADPOWER 하부 module들을 올려준다는 점이 있다. 이를 고려하여 생각할 때,
// 함수별로 각각 GetModuleHandle()로 hModule을 받아와 사용하는 방법을 생각할 수 있다.
// 이 방식으로 구현해보면 위에서 언급한 구조체의 초기화가 제대로 안되서 에러가 난다.
// 허나, 이 상태에서 wall modify module을 직접(command를 써서) 올리면 에러가 안난다!!
// CADPOWER에서 load하는 방식과 command로 load하는 방식에 차이가 있는 듯 하다.
//
// 또 다른 방식은, 위의 전제를 무시하고 함수별로 각각 올리고 내리는 방식이 있다.
// 언뜻 보기에 이 방식도 문제가 있어야 할 것 같지만, 실제로 해보면 에러가 안난다.
// 물론, 이 방식은 CADPOWER loader가 일괄적으로 알려준다는 전제하에서 가능한 방법이다.
//
// 아래에서 사용한 방법은 'CallWallOpenDlg()'에서 올린 후 'Wot()'에서 내리는 방식이다.
// 이 방식은 본 module이 자체적으로 wall modify module을 관리한다는 면에서 위의 두가지 
// 방식보다는 다소 상황 독립성을 보장받을 수 있다. 허나, 이 방법의 경우 아래의 두 함수가
// 항상 쌍으로 실행되어야 한다는, 사용상의 매우 심각하고 위험한 가정을 지니고 있다.

static HMODULE hModule = NULL;

int CallWallOpenDlg(int nWidth, bool bPlan)
{
	CString strPath = acpxDataLocation(3) + _T("\\") + MODULENAME; 

	typedef int (*CallFunc) (int, bool);

	//HMODULE hModule = ::LoadLibrary(strPath);
	hModule = ::LoadLibrary(strPath);
	if (!hModule) return -1;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "CallWallOpenDlg");
	if (!pFunc) { ::FreeLibrary(hModule); hModule = NULL; return -1; }

	int ret = pFunc(nWidth, bPlan);

	//::FreeLibrary(hModule);
	if (ret < 1) { ::FreeLibrary(hModule); hModule = NULL; }

	return ret;
}

int WOT()
{
//	CString strPath = acpxDataLocation(3) + "\\" + MODULENAME;

	typedef int (*CallFunc) (int, int*, double*, double*, int*, double*, double*, double*);

//	HMODULE hModule = ::LoadLibrary(strPath);
	if (!hModule) return -1;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "Wot4Export"); 
	if (!pFunc) { ::FreeLibrary(hModule); hModule = NULL; return -1; }

	int nDrawSill; // 일단은 이것들을 안쓰지만...
	double wall_width, wall_thick; // 일단은 이것들을 안쓰지만...
	int ret = pFunc(WID_WOT_Flag, &ang_chk, &wall_width, &wall_thick, &nDrawSill,
					&bkin_ang, (double*)bkin_pt, (double*)lm_base_pt);

	::FreeLibrary(hModule);
	hModule = NULL;

	return ret;
}

#undef MODULENAME