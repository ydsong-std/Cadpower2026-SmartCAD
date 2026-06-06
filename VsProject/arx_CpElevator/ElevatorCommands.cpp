//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
//#include "getAppPath.h" // blocked by lado
#include "eld.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "cvar.h"
//#include "isActiveCmd.h"
//#include "swLock.h"
//#include "CpVersion.h" // added by lado
//#include "adsdlg.h" // added by lado
//#include "common.h" // added by lado

#include "cadfunc.h"
#include "Migrtion.h"

#include "Resource.h" // added by lado
#include "EldDlg.h" // added by lado

//#define __ARX		"CpElevator.irx" // blocked by lado
#define	__ELDDLG	_T("ELDDLG.DLL")	

//DATA[0] : Type
//DATA[1] : Anchor
//DATA[2] : DrawType
//DATA[3] : DrawMode
//DATA[4] : Person
//DATA[5] : A
//DATA[6] : B
//DATA[7] : Ent
//DATA[8] : W
//DATA[9] : D
//extern "C" int CallEldDlg(UINT DATA[10], char *layer, int *color);
/*
int callEldDialog(UINT DATA[10], char layer[50], int& color)
{
	typedef int (*CallFunc)(UINT DATA[10], char *layer, int *color);
	HINSTANCE hDll;
	//hDll = LoadLibrary(getAppPath(__ARX)+__ELDDLG);
	hDll = LoadLibrary(acpxDataLocation(3)+"\\"+__ELDDLG); // modified by lado
	if (!hDll) return 0;
	CallFunc lpCallFunc=NULL;
	lpCallFunc = (CallFunc)GetProcAddress(hDll, "CallEldDlg");
	if (!lpCallFunc) {
		FreeLibrary(hDll);
		return 0;
	}
	int ret = lpCallFunc(DATA, layer, &color);
	FreeLibrary(hDll);

	return ret;
}
*/
int callEldDialog(UINT DATA[10], TCHAR layer[50], int& color)	
{
	CAcModuleResourceOverride lado;
	
	CEldDlg dlg;
	TCHAR temp[50]; Check_Layer(_T("C15"), temp); dlg.m_layer = temp; // added by lado	
	if (dlg.DoModal() != IDOK) return 0;

	DATA[0] = dlg.m_type;
	DATA[1] = dlg.m_anchor;
	DATA[2] = dlg.m_drawtype;
	DATA[3] = dlg.m_drawmode;

	for (int i=0; i<6; i++)
		DATA[i+4] = dlg.m_Data[i];

	_tcscpy(layer, dlg.m_layer.GetBuffer(0));	

	color = dlg.m_color;

	return 1;
} // modified by lado

void Eld()
{
	UINT Data[10];
	int color;
	TCHAR layer[50];	
	if (!callEldDialog(Data, layer, color)) return;

	int loop = 1;
	ads_point pnt1,pnt2;
	int ret;
	TCHAR option[3];	

	while(loop == 1)
	{
		VarSetShort(_T("OSMODE"),2);	

		ads_initget(RSG_OTHER, _T("D U"));	
		ret = GetPoint(NULL, _T("\n대화상자(D)/취소(U)/<삽입점>: "), pnt1);	
		switch(ret) {
		case RTNORM: break;
		case RTNONE:	case RTCAN:
				return;				
		case RTKWORD:
			if (ads_getinput(option) == RTNORM) {
				if (_tcscmp(_tcsupr(option), _T("D")) == 0) {	
					callEldDialog(Data, layer, color);
					continue;
				} else if (_tcscmp(_tcsupr(option), _T("U")) == 0) {	
					ads_command(RTSTR, _T("_u"), RTNONE);	
					continue;
				}
			}
			break;
		default: ads_printf(_T("\n<*ERROR*> 알 수 없는 에러 발생."));	
			return;
		}
		VarSetShort(_T("OSMODE"),128);	
		if(GetPoint(pnt1,_T("\n반대쪽 벽체: "), pnt2) != RTNORM)	
			continue;

		acDocManager->lockDocument(acDocManager->mdiActiveDocument());
		VarSetShort(_T("OSMODE"),0);	
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("group"), RTNONE);	
		if(Data[3] == 1) 
			loop = Elevator_Insert(pnt1,pnt2, Data, layer, color);
		else       
			loop = Elevator_Draw(pnt1,pnt2, Data, layer, color);
		ads_command(RTSTR, _T("_undo"), RTSTR, _T("end"), RTNONE);	
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
    }
}

// This is command 'CPELEVATORDRAW'
void ElevatorDraw()
{
	ads_printf(_T("\n>> Elevator Draw.."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	AcDbObjectId objId;
	int osmode, ortho;
	AcadCmdView(FALSE);
	VarGetShort(_T("OSMODE"), osmode);	
	VarGetShort(_T("ORTHOMODE"), ortho);	
	objId = acdbCurDwg()->clayer();
	
	Eld();
	
	VarSetShort(_T("OSMODE"), osmode);	
	VarSetShort(_T("ORTHOMODE"), ortho);	
	acdbCurDwg()->setClayer(objId);
	AcadCmdView(TRUE);
}

