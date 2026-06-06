#ifndef _MENU_FUNC_H_
#define _MENU_FUNC_H_

//void createMenuMgr(CString strMenuGroup);
//void cleanupMenuMgr(CString strMenuGroup);


//////////////////////////////////////////////////////////////////////////

void SetMenuChgState(int nVal);
void SetCurrentMenu(int nVal);
int GetCurrentMenu();


void LoadMenuFunc(int nVal);
void UnLoadMenuFunc(int nVal);

extern "C" void CpLoadMenu1();
//extern "C" void CpLoadMenu2();
extern "C" void CpLoadMenu3();

extern "C" void MNUupdate();
//extern "C" void MNUcheck();

extern bool IsLoadProuctMenu();
extern void ReloadProductMenuSet();


//-- by iknow... 2005.8.24 --//  확장 메뉴 올리기...
extern void InitExtMenu(LPCTSTR lpszMenuGroupName, LPCTSTR lpszMenuFileName);


//-- by iknow... 2005.8.24 --//	_HCHCAD 전용
#ifdef _HCHCAD
	extern "C" void ElecMenu();
	extern "C" void MechMenu();
#endif


#endif // _MENU_FUNC_H_