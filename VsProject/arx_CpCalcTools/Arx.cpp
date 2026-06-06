//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
//
// 
//	2002/02/08  by iknow
//
//
// Release 1 :
// Release 2 :
// ...

//////////////////////////////////////////////////////////////
//
// Includes
//
//////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Arx.h"
#include "aced.h"

#include <rxregsvc.h>
#include <rxmfcapi.h>

//#include "resourcehelper.h"
#include "AcExtensionModule.h"

#include "CPcalcDlg.h"
#include "adesk.h"
#include "CPcalcMain.h"
#include "OperationFunc.h"	//-- by iknow... 2003.11.05 --//

#include "SlopeText.h"
#include "ApyImp.h"

//#include "cpReg.h"	//modified by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "IsActiveCmd.h"
//#include "swLock.h"

extern void InitMFC();
extern void EndMFC();

extern "C" void TextCalc();
void TextOut(); // 명령종료 인식위해....
void TextSel();


extern "C" void AreaPy();
extern void CallAreaPy();

extern void SlopeText();

extern AcDbObjectId dataId;
static HWND hWndACAD = NULL;



AC_IMPLEMENT_EXTENSION_MODULE(theArxDLL);

//////////////////////////////////////////////////////////////
//
// MFC Initialization - DllMain will be called first once 
// the application loaded.
//
//////////////////////////////////////////////////////////////

HINSTANCE _hdllInstance =NULL ;	//-- by iknow... 2005.5.12 --//  refactoring

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		_hdllInstance = hInstance;	//-- by iknow... 2005.5.12 --//  refactoring
		theArxDLL.AttachInstance(hInstance);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
		theArxDLL.DetachInstance();  

	return 1;   // ok
}

//////////////////////////////////////////////////////////////
//
// Rx interface
//
//////////////////////////////////////////////////////////////

void initApp()
{
	// Init MFC
	InitMFC();
//-- by iknow... 2003.11.05 --//
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_CommaAddSub"), _T("CommaAddSub"),	
							ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, &CommaAddSub);
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_M2ConvPy"), _T("M2ConvPy"),	
							ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, &M2ConvPy);
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_PyConvM2"), _T("PyConvM2"),	
							ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, &PyConvM2);
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_OperationAdd"), _T("OperationAdd"),	
							ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, &OperationAdd);
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_OperationSub"), _T("OperationSub"),	
							ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, &OperationSub);
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_OperationMul"), _T("OperationMul"),	
							ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, &OperationMul);
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_OperationDiv"), _T("OperationDiv"),	
							ACRX_CMD_MODAL | ACRX_CMD_USEPICKSET, &OperationDiv);	
//
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_TextCalc"), _T("TextCalc"), ACRX_CMD_MODAL, &TextCalc);	
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_TextOut"), _T("TextOut"), ACRX_CMD_MODAL, &TextOut);	
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_TextSel"), _T("TextSel"), ACRX_CMD_MODAL, &TextSel);	

	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_AreaPy"), _T("AreaPy"), ACRX_CMD_MODAL, &AreaPy);	

	//ryu code (2009.04.01) : 경사도 계산 추가
	acedRegCmds->addCommand ( _T("CP96_CALC_COMMANDS"), _T("_SlopeText"), _T("SlopeText"), ACRX_CMD_MODAL, &SlopeText);	
}

void unloadApp()
{
  // Remove the command group because we are unloading
	acedRegCmds->removeGroup ( _T("CP96_CALC_COMMANDS") );	
	EndMFC();
  // End MFC
}

void TextCalc()
{
	if (CheckFunction() != RTNORM)	return;

	if(_dlg != NULL) 
	{
		endDlg();
		return;
	} else {
		dataId = NULL;
		startDlg();
	}
}

void TextOut()
{
	if (CheckFunction() != RTNORM)	return;

	if(_dlg != NULL) {
		CCpCalcMain::startTextOut();
	}
}

void TextSel()
{
	if (CheckFunction() != RTNORM)	return;

	if(_dlg != NULL) CCpCalcMain::startTextSelect();	
	if(_dlg != NULL) _dlg->UpdateData(FALSE);
	if(_dlg != NULL) {
		_dlg->GetDlgItem(IDC_SELECT)->SetFocus();	// 캐럿 오류 숨기는 트릭
		_dlg->caretMove2End();
	}

	return;
}

int CheckFunction()	//-- by iknow... 2003.11.05 --//
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return RTERROR;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return RTERROR;
	}

	return RTNORM;
}

Adesk::Boolean startDlg()
{
	Adesk::Boolean succeeded = TRUE;
	if(!_dlg)
	{
		CAcModuleResourceOverride resOverride;
		_dlg = new CCpCalcDlg(acedGetAcadFrame());
		succeeded = _dlg->Create(IDD_CALC_MAINDLG);
	}   	
	_dlg->ShowWindow(SW_SHOW);		
	return succeeded ? Adesk::kTrue : Adesk::kFalse;
}

Adesk::Boolean endDlg()
{
	if ( !_dlg )
		return Adesk::kTrue;

	Adesk::Boolean ok = _dlg->DestroyWindow();
	if ( ok )
		_dlg = NULL;
	return ok;
}

//////////////////////////////////////////////////////////////
//
// Entry point
//
//////////////////////////////////////////////////////////////


extern "C" AcRx::AppRetCode 
acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
	switch (msg) {
	case AcRx::kInitAppMsg:
		// Comment out the following line if your
		// application should be locked into memory
		acrxDynamicLinker->unlockApplication(pkt);	// 잠궈야 될이유가 있던가?
		acrxDynamicLinker->registerAppMDIAware(pkt);
		initApp();
		break;
	case AcRx::kUnloadAppMsg:
		unloadApp();
		break;
	}
	return AcRx::kRetOK;
}


//////////////////////////////////////////////////////////////
//
// MFC Initialization - DllMain will be called first once 
// the application loaded.
//
//////////////////////////////////////////////////////////////

void InitMFC()
{
//	InitModule(_hdllInstance, DLL_PROCESS_ATTACH, NULL);
}

void EndMFC()
{
//	InitModule(_hdllInstance, DLL_PROCESS_DETACH, NULL);
}


extern "C"
void AreaPy()
{
	ads_printf(_T("\n>> Area Py..."));	

	if (CheckFunction() != RTNORM)	return;

	//CallAreaPy();

	cputVarRecover uz;	

	ApyImp Imp;
	Imp.Run(); 
}

void SlopeText()
{
	ads_printf(_T("\n>> 경사도 계산..."));

	if (CheckFunction() != RTNORM)	return;

	// 설정.
	VarSetShort(_T("CMDECHO"), 0);

	CSlopeText func;
	func.Run();

	// 복원..
	VarSetShort(_T("CMDECHO"), 1);
}