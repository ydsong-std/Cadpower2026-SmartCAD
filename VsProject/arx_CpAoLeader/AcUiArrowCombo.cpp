// AcUiArrowCombo.cpp: implementation of the AcUiArrowCombo class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "adui.h"
#include "acui.h"
#include "acuiComboBox.h"
#include "acuiDialog.h"
#include "AcUiArrowCombo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


CString	m_strBlock = _T("");	// cpp

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(AcUiArrowCombo, CAcUiArrowHeadComboBox)
	//{{AFX_MSG_MAP(AcUiArrowCombo)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



AcUiArrowCombo::AcUiArrowCombo()
{
	m_strBlock = _T("");
	SetUseOrigin2(TRUE);
//	m_nPreUse = 0;
}

AcUiArrowCombo::~AcUiArrowCombo()
{

}

bool AcUiArrowCombo::setCurSelArrow(LPCTSTR lpName)
{
	int cargo;
	if		(_tcsicmp(lpName, _T(""))==0)				cargo = 0; // 기본 블럭 일때.   
	else if (_tcsicmp(lpName, _T("_ClosedBlank"))==0)	cargo = 1; 
	else if (_tcsicmp(lpName, _T("_Closed"))==0)			cargo = 2; 
	else if (_tcsicmp(lpName, _T("_Dot"))==0)			cargo = 3; 
	else if (_tcsicmp(lpName, _T("_ArchTick"))==0)		cargo = 4; 
	else if (_tcsicmp(lpName, _T("_Oblique"))==0)		cargo = 5; 
	else if (_tcsicmp(lpName, _T("_Open"))==0)			cargo = 6; 
	else if (_tcsicmp(lpName, _T("_Origin"))==0)			cargo = 7; 
	else if (_tcsicmp(lpName, _T("_Origin2"))==0)		cargo = 8; 
	else if (_tcsicmp(lpName, _T("_Open90"))==0)			cargo = 9; 
	else if (_tcsicmp(lpName, _T("_Open30"))==0)			cargo = 10; 
	else if (_tcsicmp(lpName, _T("_DotSmall"))==0)		cargo = 11; 
	else if (_tcsicmp(lpName, _T("_DotBlank"))==0)		cargo = 12; 
	else if (_tcsicmp(lpName, _T("_Small"))==0)			cargo = 13; 
	else if (_tcsicmp(lpName, _T("_BoxBlank"))==0)		cargo = 14; 
	else if (_tcsicmp(lpName, _T("_BoxFilled"))==0)		cargo = 15; 
	else if (_tcsicmp(lpName, _T("_DatumBlank"))==0)		cargo = 16; 
	else if (_tcsicmp(lpName, _T("_DatumFilled"))==0)	cargo = 17; 
	else if (_tcsicmp(lpName, _T("_Integral"))==0)		cargo = 18; 
	else if (_tcsicmp(lpName, _T("_None"))==0)			cargo = 19; 

	else	// 기타 사용자 지정 블럭일경우..
	{
		int nIndex = FindString(-1, lpName);
		if (nIndex==-1)
			if(symbolExists(AcDbBlockTableRecord::desc(), lpName))
				cargo = AddArrowHeadToMRU(lpName);
		else
			cargo = GetItemCargo(nIndex);

	}
	SetCurSel(FindItemByCargo(cargo));

	m_strBlock = lpName;
	m_nPreUse = cargo;
	return true;
}

void AcUiArrowCombo::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	int cargo = GetCurrentItemCargo();
	switch (cargo)	{
	case 0  : m_strBlock = _T("");					break; 
	case 1  : m_strBlock = _T("_ClosedBlank");		break; 
	case 2  : m_strBlock = _T("_Closed");			break; 
	case 3  : m_strBlock = _T("_Dot");				break; 
	case 4  : m_strBlock = _T("_ArchTick");			break; 
	case 5  : m_strBlock = _T("_Oblique");			break; 
	case 6  : m_strBlock = _T("_Open");				break; 
	case 7  : m_strBlock = _T("_Origin");			break; 
	case 8  : m_strBlock = _T("_Origin2");			break; 
	case 9  : m_strBlock = _T("_Open90");			break; 
	case 10 : m_strBlock = _T("_Open30");			break; 
	case 11 : m_strBlock = _T("_DotSmall");			break; 
	case 12 : m_strBlock = _T("_DotBlank");			break; 
	case 13 : m_strBlock = _T("_Small");			break; 
	case 14 : m_strBlock = _T("_BoxBlank");			break; 
	case 15 : m_strBlock = _T("_BoxFilled");		break; 
	case 16 : m_strBlock = _T("_DatumBlank");		break; 
	case 17 : m_strBlock = _T("_DatumFilled");		break; 
	case 18 : m_strBlock = _T("_Integral");			break; 
	case 19 : m_strBlock = _T("_None");				break; 
	case 20 : addUserBlock(m_strBlock, cargo);  break;
	default : GetLBText(GetCurSel(), m_strBlock);		break;
	}

	m_nPreUse = cargo;	// 직전값 저장.
	GetParent()->SendMessage(WM_UIARROW_COMBO_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)cargo);	
}


bool AcUiArrowCombo::addUserBlock(CString& strBlk, int& cargo)
{
	// TODO: Add your control notification handler code here
	Dlg_SelectItem dlg; 
	dlg.setTitle(_T("사용자 화살표 블럭 선택")); 
	dlg.setStatic(_T("도면블럭으로 부터 선택 : ")); 
	dlg.m_ItemCombo.setTable(AcDbBlockTableRecord::desc());
	dlg.m_ItemCombo.setMask(_T("*_")); 
	CAcModuleResourceOverride thisResource;
	if (dlg.DoModal()==IDOK)
	{
		CString blk = dlg.getName();
		if(!blk.IsEmpty())
		{
			strBlk = blk;
			int nIndex = FindString(-1, blk);
			if (nIndex==-1)
			{
				AddArrowHeadToMRU(blk);
				nIndex = FindString(-1, blk);
			}
			SetCurSel(nIndex);
			return true;
		}		
	}
	SetCurSel(FindItemByCargo(m_nPreUse));
	return false;
}
