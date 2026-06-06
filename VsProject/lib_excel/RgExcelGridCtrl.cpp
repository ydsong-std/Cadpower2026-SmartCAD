// ExcelGridCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "ExcelGridCtrl.h"

/////////////////////////////////////////////////////////////////////////////
// CExcelGridCtrl

CExcelGridCtrl::CExcelGridCtrl()
{
}

CExcelGridCtrl::~CExcelGridCtrl()
{
}

//--- Gird의 String과 폭을 계산한다.
void CExcelGridCtrl::GetRecordRect(CGridCtrl* pGrid, int row, UcStringArray& slist, UcIntArray& wlist)
{
	slist.RemoveAll();
	wlist.RemoveAll();
	for (int col=0; col<pGrid->GetColumnCount()-1; col++)
	{
		wlist.Append(pGrid->GetColumnWidth(col));
		slist.Append(pGrid->GetItemText(row, col));
	}
}

//--- Grid의 총폭을 계산한다.
double CExcelGridCtrl::GetGridWidthTotal(UcIntArray& width)
{
	double total=0;
	for (int in=0; in<width.Length(); in++)
		total += width[in];
	return total;
}


//--- Header : 
void CExcelGridCtrl::makeReportHeader(CGridCtrl* pGrid, NsXRange& range, double scale)
{
	UcStringArray slist;
	UcIntArray wlist;
	GetRecordRect(pGrid, 0, slist, wlist);

//	double totWidth = GetGridWidthTotal(wlist);
//	double scale=0.15;

	for (int col=range.col1; col<=range.col2; col++)
	{
		int index = col-range.col1;
		int width = wlist.Length()>index ? wlist[index] : 100;
		AddSize(TYP_COL, col, col, width*scale);
	}
	makeRecordString(range, slist);
	AddBorder(range, BD_LEFT|BD_RIGHT|BD_TOP|BD_BOTTOM|BD_INSVERT);
	AddInColor(range, RGB(214,211,206));
}

//--- Record Grid
void CExcelGridCtrl::makeReportGrid(NsXRange& range, BOOL bTop, BOOL bBottom)
{
	UINT nType = BD_LEFT|BD_RIGHT|BD_INSVERT;
	if (bTop) nType |= BD_TOP;
	if (bBottom) nType |= BD_BOTTOM;

	NsXlsCell* pCell= NewXlsCell(range);
	pCell->SetBorder(nType);
}

//--- Record String
void CExcelGridCtrl::makeRecordString(NsXRange& range, UcStringArray& slist)
{
	for (int col=range.col1; col<=range.col2; col++)
	{
		NsXlsCell* pCell= NewXlsCell(col, range.row1);
		int index = col-range.col1;
		CString str = slist.Length()>index ? slist[index] : "";
		pCell->SetData(str);
	}
}

//--- 한줄 Record
BOOL CExcelGridCtrl::makeReportRecord(CGridCtrl* pGrid, int row, NsXRange& range)
{
	UcStringArray slist;
	UcIntArray wlist;
	GetRecordRect(pGrid, row, slist, wlist);
	makeRecordString(range, slist);
	return true;
}

//--- 맨처음 나오는 Header
void CExcelGridCtrl::makeTopHeader(LPCSTR stitle, NsXRange& range)
{
	return;
}


BOOL CExcelGridCtrl::makeReport()
{
	return true;
}
