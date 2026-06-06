//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include <math.h>
//#include "XDataFunc.h"	//-- by iknow... 2004.08.18 --//
#include "Resource.h"
#include "RegBlockDlg.h"
#include "UtilFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "swLock.h"
//#include "IsActiveCmd.h"
//#include "CpVersion.h"
//#include "CpCoVariable.h"


#define REGNAME _T("CP_BLOCK_XRECORD")	

CRegBlockDlg *pDlg = NULL;
/*
// This is command 'CPADDXDATA'
void CpAddXData()
{
	// TODO: Implement the command
	ads_printf("\nAdd XData...");

	AcDbObjectId idObj;
	AcDbBlockTable *pTable;
	acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	pTable->getAt(ACDB_MODEL_SPACE, idObj);
	pTable->close();

	int i = 0;
	char szData[128];
	while (1) {
		ads_printf("\nData %d : ", i++);
		int ret = ads_getstring(NULL, NULL, szData);
		if (ret != RTNORM) break;
		if (!AppendXData(REGNAME, idObj, szData)) {
			ads_printf("\nError in writing XData");
			break;
		}
	}
}

// This is command 'CPADDXREC'
void CPADDXREC()
{
	// TODO: Implement the command
	ads_printf("\nAdd XRecord...");

	if (!CreateXRec(REGNAME)) {
		ads_printf("\nError in Create XRecord");
		return;
	}

	int i = 0;
	char szData[128];
	while (1) {
		ads_printf("\nData %d : ", i++);
		int ret = ads_getstring(NULL, NULL, szData);
		if (ret != RTNORM) break;
		if (!AppendXRec(REGNAME, szData)) {
			ads_printf("\nError in writing XRecord");
			break;
		}
	}
}

// This is command 'CPREADXDATA'
void CpReadXData()
{
	// TODO: Implement the command
	ads_printf(_T("\nRead XData...")); 

	AcDbBlockTable *pTable;
	acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	AcDbBlockTableRecord *pRecord;
	pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForRead);
	pTable->close();

	struct resbuf *pRb, *pTemp;
	pRb = pRecord->xData(REGNAME);
	if (!pRb) {
		ads_printf(_T("\nThere is No Xdata...")); 
		return;
	}

	pTemp = pRb;
	while (pTemp) {
		if (pTemp->restype == AcDb::kDxfRegAppName)
			ads_printf(_T("\n RegApp Name : %s"), pTemp->resval.rstring); 
		else if (pTemp->restype == AcDb::kDxfXdAsciiString)
			ads_printf(_T("\n>> %s"), pTemp->resval.rstring); 
		else ads_printf(_T("\n>> Unexpected Data..")); 

		pTemp = pTemp->rbnext;
	}

	pRecord->close();
	ads_relrb(pRb);
}

// This is command 'CPREADXREC'
void CPREADXREC()
{
	// TODO: Implement the command
	ads_printf(_T("\nRead XRecord...")); 

	struct resbuf *pRb, *pTemp;
	if (!GetXRec(REGNAME, &pRb)) return;

	pTemp = pRb;
	while (pTemp) {
		if (pTemp->restype == AcDb::kDxfText) 
			ads_printf(_T("\n>> %s"), pTemp->resval.rstring); 
		else ads_printf(_T("\n>> Unexpected Data..")); 

		pTemp = pTemp->rbnext;
	}

	ads_relrb(pRb);
}

// This is command 'CPDELXREC'
void CPDELXREC()
{
	// TODO: Implement the command
	ads_printf(_T("\nDelete XRecord...")); 

	DelXRec(REGNAME);
}
*/
bool StartDlg();
bool EndDlg();

// This is command 'CPREGBLOCK'
void RegBlock()
{
	ads_printf(_T("\nRegister Block...")); 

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

	if (pDlg) EndDlg();
	else StartDlg();
}

bool StartDlg()
{
	CAcModuleResourceOverride temp;

	if (pDlg) return false;

	CWnd *pWnd = CWnd::FromHandle(adsw_acadMainWnd());
	pDlg = new CRegBlockDlg(pWnd);

	//char buf[_MAX_PATH];
	//GetMyPath(buf);
	//strcat(buf, "test.info");
	//pDlg->m_strINIPath = buf;
	pDlg->m_strINIPath = acpxDataLocation(8) + _T("\\CpBlockData.info"); 

	//::GetPrivateProfileString("temp", "BasePath", "C:\\Temp", buf, _MAX_PATH, buf);
	//pDlg->m_strBasePath = buf;
	//pDlg->m_strBasePath = acpxDataLocation(9);
	CpCoVariable varLibPath(_T("Block&Library\\LibPath")); 
	pDlg->m_strBasePath = (const TCHAR*)varLibPath; 

	pDlg->Create(IDD_DIALOG_REGBLOCK, pWnd);
	pDlg->ShowWindow(SW_SHOW);

	return true;
}

bool EndDlg()
{
	if (pDlg) {
		pDlg->DestroyWindow();
		delete pDlg;
		pDlg = NULL;
	} else return false;

	return true;
}

bool PickSize();
bool PickBasePt();
bool PickAttPos(AcGePoint3d& ptResult);

// This is command 'CPPICKSIZE'
void CpPickSize()
{
	// TODO: Implement the command
	if (!pDlg) return;

	pDlg->UpdateData(TRUE);
	pDlg->ShowWindow(SW_HIDE);

	PickSize();

	pDlg->ShowWindow(SW_SHOW);
	pDlg->UpdateData(FALSE);
}

// This is command 'CPPICKBASEPT'
void CpPickBasePt()
{
	// TODO: Implement the command
	if (!pDlg) return;

	pDlg->UpdateData(TRUE);
	pDlg->ShowWindow(SW_HIDE);

	PickBasePt();

	pDlg->ShowWindow(SW_SHOW);
	pDlg->UpdateData(FALSE);
}

// This is command 'CPINSERTATT'
void CpInsertAtt()
{
	// TODO: Implement the command
	if (!pDlg) return;
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->SendMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();

	TCHAR kwd[8]; 
	ads_initget(0, _T("S A")); 
	int ret = ads_getkword(_T("\n<선택한 항목(S)>/모두(A): "), kwd); 
	switch (ret) {
	case RTNORM: break;
	case RTNONE: _tcscpy(kwd, _T("S")); break;  
	default:
		pDlg->SendMessage(WM_SETFOCUS, 0L, 0L);
		return;
	}

	AcGePoint3d pt;
	if (_tcsicmp(kwd, _T("S")) == 0) { 
		int nPos = pDlg->m_lcAttribute.GetNextItem(-1, LVNI_SELECTED);
		if (!PickAttPos(pt)) { pDlg->SendMessage(WM_SETFOCUS, 0L, 0L); return; }
		if (!pDlg->HandleAttribute(nPos, pt)) { pDlg->SendMessage(WM_SETFOCUS, 0L, 0L); return; }
		pDlg->m_lcAttribute.SetItemText(nPos, 2, _T("Y")); 
	}
	else {
		int nCount = pDlg->m_lcAttribute.GetItemCount();
		for (int i=0; i<nCount; i++) {
			ads_printf(_T("\n>> %s"), pDlg->m_lcAttribute.GetItemText(i, 0)); 
			if (!PickAttPos(pt)) break;
			if (!pDlg->HandleAttribute(i, pt)) break;
			pDlg->m_lcAttribute.SetItemText(i, 2, _T("Y")); 
		} 
	}

//	acedPostCommandPrompt();
	pDlg->SendMessage(WM_SETFOCUS, 0L, 0L);
}

bool PickSize()
{
	long width;
	ads_point pt1, pt2;
	if (pDlg->m_bSelHeight) {
		if (GetPoint(NULL, _T("\n좌측 하단 : "), pt1) != RTNORM) return false; 
		if (GetCorner(pt1, _T("\n우측 상단 : "), pt2) != RTNORM) return false; 

		width = long(fabs(pt2[0]-pt1[0])+0.5);
		long height = long(fabs(pt2[1]-pt1[1])+0.5);
		pDlg->m_dHeight = height;
	}
	else {
		if (GetPoint(NULL, _T("\n시작점 : "), pt1) != RTNORM) return false; 
		if (GetPoint(pt1, _T("\n끝점 : "), pt2) != RTNORM) return false; 

		width = (long)ads_distance(pt1, pt2);
	}

//	long temp = long(fabs(pt2[0]-pt1[0])+0.5);
	if (pDlg->m_nSelWD == 0) pDlg->m_dWidth = width;
	else if (pDlg->m_nSelWD == 1) pDlg->m_dDiameter = width;

	return true;
}

bool PickBasePt()
{
	ads_point pt;
	if (GetPoint(NULL, _T("\n기준점 : "), pt) != RTNORM) return false; 

	pDlg->m_strBasePt.Format(_T("%.2f, %.2f, %.2f"), pt[0], pt[1], pt[2]); 
	pDlg->m_ptBase = asPnt3d(pt);

	return true;
}

bool PickAttPos(AcGePoint3d& ptResult)
{
	TCHAR kwd[8]; 
	ads_initget(0, _T("1 2")); 
	int ret = ads_getkword(_T("\n  입력점 찍기 - <한점(1)>/사각 영역(2): "), kwd); 
	switch (ret) {
	case RTNORM: break;
	case RTNONE: _tcscpy(kwd, _T("1")); break; 
	default: return false;
	}

	ads_point pt1, pt2;
	if (_tcsicmp(kwd, _T("1"))==0) { 
		if (GetPoint(NULL, _T("\n  입력점 : "), pt1) != RTNORM) return false; 
		ptResult = asPnt3d(pt1);
	}
	else if (_tcsicmp(kwd, _T("2"))==0) { 
		if (GetPoint(NULL, _T("\n  좌측 하단점 : "), pt1) != RTNORM) return false; 
		if (GetCorner(pt1, _T("\n  우측 상단점 : "), pt2) != RTNORM) return false; 
		ptResult.x = (pt1[0]+pt2[0])*0.5;
		ptResult.y = (pt1[1]+pt2[1])*0.5;
		ptResult.z = (pt1[2]+pt2[2])*0.5;
	}

	return true;
}
