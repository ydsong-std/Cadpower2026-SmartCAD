#include "stdafx.h"
#include "CusWall.h"
#include "CusWallJig.h"
//#include "cadMath.h"
#include "AcExtensionModule.h"
#include "WallDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "isActiveCmd.h"
//#include "swlock.h"


#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

//void callWall()
extern "C" void WallDraw2()
{
	ads_printf(_T("\n>> WallDraw2...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) 
	{
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}
	CAcModuleResourceOverride thisResource;

	CWallDlg WallDlg(CWnd::FromHandle(adsw_acadMainWnd()));
	if (WallDlg.DoModal() != IDOK) return;
	CWallTypeInfo *WTI = WallDlg.GetWallInfo();
	BOOL bFin = WallDlg.IsFin();
	double upfin = WallDlg.UpFin();
	double downfin = WallDlg.DownFin();
	double userpos = WallDlg.UserPos();
	int alignment = WallDlg.Alignment();
	if (!WTI)
	{
		ads_printf(_T("\n<*ERROR*> 벽체 유형 정보를 가져오지 못했습니다.")); 
		return;
	}

	AcGePoint3d tempPt;
	int status;
	ads_printf(_T(">> Wall Draw.. [유형-\"%s\"]"), WTI->Name()); 

	status = ads_getpoint(NULL, _T("\n시작점: "), asDblArray(tempPt)); 
	if (status != RTNORM) return;

	_uc2wc(asDblArray(tempPt), asDblArray(tempPt), Adesk::kFalse);

	AcGeVector3d norm(0.0, 0.0, 1.0);
	_uc2wc(asDblArray(norm), asDblArray(norm), Adesk::kTrue);

	CCusWall *pWall = new CCusWall;
	double base = 0.0;

	//위쪽 마감선 추가
	if (bFin && upfin > 0.0) 
	{
		base = upfin;
		pWall->appendWallInfo(0.0/*upfin*/, _T("FIN"), 256); 
	}
	//Wall Line 추가
	POSITION POS = WTI->GetHeadPosition();
	CWallInfo *WI=NULL;
	int count = 0;
	while (POS) 
	{
		WI = WTI->GetNext(POS);
		if (!count)
			pWall->appendWallInfo(WI->distance()+base, WI->layer(), WI->color());
		else 
			pWall->appendWallInfo(WI->distance(), WI->layer(), WI->color());
		count++;
	}
	//아래쪽 마감선 추가
	if (bFin && downfin > 0.0) 
		pWall->appendWallInfo(downfin, _T("FIN"), 256); 

	CCusWallJig *pJig = new CCusWallJig(pWall, tempPt, norm);
	pJig->setAlignment(alignment);
	pJig->setUserPos(userpos);
    pJig->doIt();
    delete pJig;

	delete pWall;
}
