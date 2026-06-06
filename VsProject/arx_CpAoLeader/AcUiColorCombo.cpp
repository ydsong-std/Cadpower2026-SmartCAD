// AcUiColorCombo.cpp: implementation of the AcUiColorCombo class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "adui.h"
#include "acui.h"
#include "acuiComboBox.h"
#include "acuiDialog.h"
#include "AcUiColorCombo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(AcUiColorCombo, CAcUiColorComboBox)
	//{{AFX_MSG_MAP(AcUiColorCombo)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


AcUiColorCombo::AcUiColorCombo()
{
	SetUseByBlock(TRUE);
	SetUseByLayer(TRUE);
}

AcUiColorCombo::~AcUiColorCombo()
{

}

AcCmColor AcUiColorCombo::getCurAcCmColor()
{
	AcCmColor clr;
	clr.setColorIndex(m_nSelClr);
	return clr;
}

void AcUiColorCombo::setCurColor(Adesk::UInt16 Clr)
{
	int index;
	if (1 <= Clr && Clr <= 7) { // 선택하려는 색이 기본 색일때...
		index = FindItemByColorIndex(256);
		index = index + Clr + 1;
		SetCurSel(index);
	}
	else {						// 선택하려는 색이 기타..색일때...
		if (Clr != 256 && Clr != 0)
			AddColorToMRU(Clr);
		index = FindItemByColorIndex(Clr);
		SetCurSel(index);
	}
	m_nSelClr = Clr;
}

void AcUiColorCombo::OnSelchange() 
{
	// TODO: Add your control notification handler code here

	m_nSelClr = GetCurrentItemColorIndex();
	if(m_nSelClr==-1)		m_nSelClr = 7;

	GetParent()->SendMessage(WM_UICOLOR_COMBO_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)m_nSelClr);	
}


/*
// by색설정 아직 설정 아직 안함.
Adesk::UInt16 AcUiColorCombo::getCurColor(Adesk::UInt16 layClr, Adesk::UInt16 blkClr)
{
	layClr = GetCargoOption1();
	blkClr = GetCargoOption2();

	int Clr = GetCurrentItemColorIndex();
	if (Clr == -1)
		return 7;
	return GetCurrentItemColorIndex();
}

// by색설정 아직 설정 아직 안함.
void AcUiColorCombo::setCurColor(Adesk::UInt16 Clr, Adesk::UInt16 layClr, Adesk::UInt16 blkClr)
{
	SetCargoOption1(layClr);
	SetCargoOption2(blkClr);

	int index;
	if (1 <= Clr && Clr <= 7) { // 선택하려는 색이 기본 색일때...
		index = FindItemByColorIndex(256);
		index = index + Clr + 1;
		SetCurSel(index);
	}
	else {						// 선택하려는 색이 기타..색일때...
		if (Clr != 256 && Clr != 0)
			AddColorToMRU(Clr);
		index = FindItemByColorIndex(Clr);
		SetCurSel(index);
	}
}
*/