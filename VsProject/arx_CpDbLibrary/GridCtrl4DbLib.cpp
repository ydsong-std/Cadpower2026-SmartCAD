// GridCtrl4DbLib.cpp: implementation of the GridCtrl4DbLib class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "GridCtrl4DbLib.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//"코드","메이커","용량","크기","모델명","형태", "파일명"

typedef enum _COLUMN_TAG
{
	TAG_CODE = 0,
	TAG_MAKER,
	TAG_CAPACITY,
	TAG_SIZE,
	TAG_MODEL,
	TAG_TYPE,
	TAG_FILE
} COLUMN_TAG;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(GridCtrl4DbLib, CGridCtrl)	
    ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()    	

//IMPLEMENT_DYNAMIC(GridCtrl4DbLib, CGridCtrl)


GridCtrl4DbLib::GridCtrl4DbLib()
{
	SetEditable(TRUE);
	EnableDragAndDrop(FALSE);
	SetTextBkColor(RGB(255, 255, 255));
	SetBkColor(RGB(255, 255, 255)); // 셀 우측여백을 하얗게..
	SetRowResize(FALSE);
	SetColumnResize(TRUE);
	SetListMode(TRUE);				// 리스트 모드. 한줄 전체 선택.

	SetSingleRowSelection(FALSE);	// 한번에 한줄만 선택.
	SetHeaderSort(FALSE);

	int maxCol = 7;
	SetRowCount(5);				// 줄 수.. 생각해 둘것..

//	for (int i=0;i<maxCol;i++)
//		for (int j=0;i<50;i++)
//		SetItemFormat(i, j, DT_VCENTER|DT_SINGLELINE);

	SetColumnCount(maxCol);
	SetFixedRowCount(1);
//	SetFixedColumnCount(1);


	TCHAR *pCols[] = {_T("코드"),_T("메이커"),_T("용량"),_T("크기"),_T("모델명"),_T("형태"), _T("파일명")};	
	for (int col = 0; col < GetColumnCount(); col++) { 
		SetItemFormat(0, col, DT_VCENTER|DT_SINGLELINE);
		SetItemText(0, col, pCols[col]);
	}
}

GridCtrl4DbLib::~GridCtrl4DbLib()
{

}

void GridCtrl4DbLib::SetComboData(const TCHAR* lpszCode)	
{
	POSITION pos = m_ColInfoList.GetHeadPosition();
	while (pos)
	{
		CColInfoObject *pCombo = (CColInfoObject *)m_ColInfoList.GetNext(pos);
		pCombo->nArray = 0;
		pCombo->sArray.RemoveAll();
	}

	TCHAR *pCodeArray[] = {_T("냉장고"), _T("세탁기"), _T("에어컨")};	
	SetColumnComboBox(TAG_CODE, pCodeArray, 3);

	if (!_tcscmp(lpszCode, _T("냉장고"))) {	
		TCHAR *pMaker[] = {_T("LG"), _T("삼성"), _T("대우")};	
		SetColumnComboBox(TAG_MAKER, pMaker, 3);
		TCHAR *pType[] = { _T("단문형"), _T("양문형"), _T("업소용")};	
		SetColumnComboBox(TAG_TYPE, pType, 3);
	} else if(!_tcscmp(lpszCode, _T("세탁기"))) {	
		TCHAR *pMaker[] = {_T("LG"), _T("삼성"), _T("대우")};	
		SetColumnComboBox(TAG_MAKER, pMaker, 3);
		TCHAR *pType[] = { _T("일반"), _T("드럼")};	
		SetColumnComboBox(TAG_TYPE, pType, 2);
	} else if(!_tcscmp(lpszCode, _T("에어컨"))) {	
		TCHAR *pMaker[] = {_T("LG"), _T("삼성"), _T("대우"), _T("만도")};	
		SetColumnComboBox(TAG_MAKER, pMaker, 4);
		TCHAR *pType[] = { _T("슬림형"), _T("벽걸이형"), _T("액자형"), _T("중대형"), _T("냉난방겸용")};	
		SetColumnComboBox(TAG_TYPE, pType, 5);
	}
}

void GridCtrl4DbLib::SetColumnData(int nRow, const LibData &data)
{
	SetItemFormat(nRow, TAG_CODE, DT_VCENTER|DT_SINGLELINE);
	SetItemText(nRow, TAG_CODE, data.m_strCode);
	SetItemFormat(nRow, TAG_MAKER, DT_VCENTER|DT_SINGLELINE);
	SetItemText(nRow, TAG_MAKER, data.m_strMaker);
	SetItemFormat(nRow, TAG_CAPACITY, DT_VCENTER|DT_SINGLELINE);
	SetItemText(nRow, TAG_CAPACITY, data.m_strCapa);
	SetItemFormat(nRow, TAG_SIZE, DT_VCENTER|DT_SINGLELINE);
	SetItemText(nRow, TAG_SIZE, data.m_strSize);
	SetItemFormat(nRow, TAG_MODEL, DT_VCENTER|DT_SINGLELINE);
	SetItemText(nRow, TAG_MODEL, data.m_strModel);
	SetItemFormat(nRow, TAG_TYPE, DT_VCENTER|DT_SINGLELINE);
	SetItemText(nRow, TAG_TYPE, data.m_strType);
	SetItemFormat(nRow, TAG_FILE, DT_VCENTER|DT_SINGLELINE);
	SetItemText(nRow, TAG_FILE, data.m_strFile);
}

void GridCtrl4DbLib::OnLButtonDown(UINT nFlags, CPoint point)
{
	CGridCtrl::OnLButtonDown(nFlags, point);
}
//
//LRESULT GridCtrl4DbLib::SendMessageToParent(int nRow, int nCol, int nMessage)
//{
//	return CGridCtrl::SendMessageToParent(nRow, nCol, nMessage);
//}
BOOL GridCtrl4DbLib::GetCurrentData(LibData &data)
{
	CCellID idCell = GetFocusCell();
	if (!idCell.IsValid())	return FALSE;
	if (IsCellFixed(idCell.row, idCell.col))	return FALSE;
	
	GetColumnData(idCell.row, data);
	return TRUE;
}

BOOL GridCtrl4DbLib::GetColumnData(int nRow, LibData &data)
{
	data.m_strCode = GetItemText(nRow, TAG_CODE);
	data.m_strMaker = GetItemText(nRow, TAG_MAKER);
	data.m_strCapa = GetItemText(nRow, TAG_CAPACITY);
	data.m_strSize = GetItemText(nRow, TAG_SIZE);
	data.m_strModel = GetItemText(nRow, TAG_MODEL);
	data.m_strType = GetItemText(nRow, TAG_TYPE);
	data.m_strFile = GetItemText(nRow, TAG_FILE);
	return TRUE;
}

void GridCtrl4DbLib::SetSelectRow(int nRow)
{
	CCellID idCell(nRow, 0);

	SelectRows(idCell);
	SetFocusCell(idCell);
	EnsureVisible(idCell);
}
