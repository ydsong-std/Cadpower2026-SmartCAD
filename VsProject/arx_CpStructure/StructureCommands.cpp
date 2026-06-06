//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "StructList.h"
#include "FootingList.h"
#include "PileFootList.h"
#include "ColumnList.h"
#include "GirderList.h"
#include "SlabList.h"
#include "WallList.h"
#include "StairSymList.h"
#include "StructListDlg.h"
#include "StairSymDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "swLock.h"
//#include "IsActiveCmd.h"


#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif
bool StructMain(int nSelect);

BOOL Check()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return FALSE;
	}	

	CString DwgName;
	if(isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return FALSE;
	}

	return TRUE;
}

// This is command 'CPFOOTLISTDRAW'
void FootListDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	StructMain(0);
}

// This is command 'CPPILEFOOTLISTDRAW'
void PileFootListDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	StructMain(1);
}

// This is command 'CPCOLUMNLISTDRAW'
void ColumnListDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	StructMain(2);
}

// This is command 'CPBEAMGIRDERLISTDRAW'
void BeamGirderListDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	StructMain(3);
}

// This is command 'CPSLABLISTDRAW'
void SlabListDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	StructMain(4);
}

// This is command 'CPWALLLISTDRAW'
void WallListDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	StructMain(5);
}

// This is command 'CPSTAIRSYMBOLDRAW'
void StairSymbolDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	CAcModuleResourceOverride temporaryResourceOverride;

	CStairSymDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	if (dlg.DoModal() == IDOK) {
		ads_point pt1, pt2;
		CStairSymList stair(dlg.m_strSymName, dlg.m_dFontSize, dlg.m_strShape);
		stair.SetLayer(_T("")); 

		struct resbuf rb;
		rb.restype = RTSHORT;
		rb.resval.rint = 0;
		ads_setvar(_T("CMDECHO"), &rb); 

		while(1) {
			if (GetPoint(NULL, _T("\n첫번째 점 : "), pt1) != RTNORM) break; 
			if (GetCorner(pt1, _T("\n두번째 점 : "), pt2) != RTNORM) break; 
			stair.Draw(pt1, pt2); 
		}
	}
}

void DrawList(int nSelectedTab, int nCount, int nRow, int nColumn,
			  const TCHAR* pszFontStyle, const TCHAR* pszDimStyle, const TCHAR* pszLayer); 

bool StructMain(int nSelect)
{
	if (nSelect < 0 || nSelect > 5 ) return false;

	CAcModuleResourceOverride temporaryResourceOverride;

	CStructListDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	dlg.m_nTab = nSelect;
	int ret = dlg.DoModal()-IDOK;
	if (ret >= 10) {
		TCHAR buf1[32], buf2[32], buf3[32]; 
		_tcscpy(buf1, dlg.m_cbTextStyle.GetStyleName()); 
		_tcscpy(buf2, dlg.m_cbDimStyle.GetStyleName()); 
		_tcscpy(buf3, dlg.m_cbLayer.GetName()); 

		struct resbuf rb;
		rb.restype = RTSHORT;
		rb.resval.rint = 0;
		ads_setvar(_T("CMDECHO"), &rb); 

		DrawList(dlg.m_nTab, ret/10, dlg.m_nRow, dlg.m_nColumn,
				buf1, buf2, buf3);
	}

	return true;
}

void DrawList(int nSelectedTab, int nCount, int nRow, int nColumn,
			  const TCHAR* pszFontStyle, const TCHAR* pszDimStyle, const TCHAR* pszLayer)  
{
	CStructList *pStruct = NULL;

	switch(nSelectedTab) {
	case 0:
		pStruct = new CFootingList;
		break;
	case 1:
		pStruct = new CPileFootList;
		break;
	case 2:
		pStruct = new CColumnList;
		break;
	case 3:
		pStruct = new CGirderList;
		break;
	case 4:
		pStruct = new CSlabList;
		break;
	case 5:
		pStruct = new CWallList;
		break;
	default:
		break;
	}

	if (!pStruct) return;

	pStruct->SetCount(nCount);
	pStruct->SetRow(nRow);
	pStruct->SetColumn(nColumn);
	pStruct->SetFontStyle(pszFontStyle);
	pStruct->SetDimStyle(pszDimStyle);
	pStruct->SetLayer(pszLayer);

	pStruct->Run();

	delete pStruct;
}
/*
void draw()
{
	ads_printf("\ndraw test...");

	int nSel;
	int nCount;
	if (ads_getint("\nSelect Number : ", &nSel) != RTNORM) return;
	if (ads_getint("\nThat's Count : ", &nCount) != RTNORM) return;

	DrawList(nSel, nCount, 4, 5, "standard", "haha", "0");
}
*/
/////////////////////////////////////////////////////////////////////////////

void src_draw(int option);
void b_level(void);
void h_edit(void);
void slab_level(void);
void flat_slab(void);
void symbol_init(void);

// This is command 'CPLEVELDRAW'
void LevelDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	b_level();
}

// This is command 'CPFLATSLABDRAW'
void FlatSlabDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	flat_slab();
}

// This is command 'CPHALLDRAW'
void HallDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	h_edit();
}

// This is command 'CPRCSTRUCT'
void RCStruct()
{
	// TODO: Implement the command
	if (!Check()) return;

	src_draw(0);
}

// This is command 'CPRCSTRUCT2'
void RCStruct2()
{
	// TODO: Implement the command
	if (!Check()) return;

	src_draw(1);
}

// This is command 'CPSLABLEVELDRAW'
void SlabLevelDraw()
{
	// TODO: Implement the command
	if (!Check()) return;

	slab_level();
}

// This is command 'CPSYMBOLSELECT'
void SymbolSelect()
{
	// TODO: Implement the command
	if (!Check()) return;

	symbol_init();
}

