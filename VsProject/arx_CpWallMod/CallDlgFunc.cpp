// made by lado - instead of the file 'wmodDlg.cpp'

#include "StdAfx.h"
#include "Resource.h"
#include "WallModDlg.h"
#include "WotDlg.h"
#include "CallDlgFunc.h"
#include "AcExtensionModule.h"

int callModDlg()
{
	CAcModuleResourceOverride lado;

	CWallModDlg dlg(1, _T("벽체 끝 부분 정리")); 
	if (dlg.DoModal() == IDOK) {
		return dlg.GetType();
	}
	return -1;
}

/************
bTHRESHOLD : 문턱 그리기 여부
bWALL     : 벽 끝과의 거리 설정 여부
DIST      : 벽 끝과의 거리
WIDTH     : 개구부 너비
*************/
int callWotDlg(BOOL& bTHRESHOLD, BOOL& bWALL, double& DIST, double& WIDTH)
{
	CAcModuleResourceOverride lado;

	CWotDlg dlg;
	if (dlg.DoModal() != IDOK) return IDCANCEL;

	bTHRESHOLD = dlg.m_chkThreshold;
	bWALL = dlg.m_chkWallDist;
	DIST = dlg.m_walldist;
	WIDTH = dlg.m_width;
	return IDOK;
}
