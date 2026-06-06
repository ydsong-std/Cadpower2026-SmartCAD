// ExcelGridCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "RgExcelListCtrl.h"

/////////////////////////////////////////////////////////////////////////////
// CExcelListCtrl

RgExcelListCtrl::RgExcelListCtrl()
{
}

RgExcelListCtrl::~RgExcelListCtrl()
{
}


//--- List의 String과 폭을 계산한다.
void RgExcelListCtrl::GetRecordRect(CListCtrl* pList, int row, RgStringArray& slist, RgIntArray& wlist)
{
	slist.RemoveAll();
	wlist.RemoveAll();
	
	int col = 0;
	int ncol = pList->GetHeaderCtrl()->GetItemCount();
	
	for (col=0; col<ncol; col++)
	{
		wlist.Append(pList->GetColumnWidth(col));
	}

	if(row == -1)
	{
		for (col=0; col<ncol; col++)
		{
			LVCOLUMN LvCol;
			LvCol.mask = LVCF_TEXT;
			LvCol.cchTextMax = 256;
			LvCol.pszText = new TCHAR[256];
			pList->GetColumn(col, &LvCol);
			slist.Append(LvCol.pszText);
			
			if(LvCol.pszText != NULL)
				delete [] LvCol.pszText;
		}
	}
	else
	{
		for (col=0; col<ncol; col++)
		{
			slist.Append(pList->GetItemText(row, col));
		}
	}
}

//--- List의 총폭을 계산한다.
double RgExcelListCtrl::GetGridWidthTotal(RgIntArray& width)
{
	double total=0;
	for (int in=0; in<width.Length(); in++)
		total += width[in];
	return total;
}


//--- Header : 
void RgExcelListCtrl::makeReportHeader(CListCtrl* pList, RgXRange& range, double scale)
{
	RgStringArray slist;
	RgIntArray wlist;
	GetRecordRect(pList, -1, slist, wlist);

	for (int col=range.col1; col<=range.col2; col++)
	{
		int index = col-range.col1;
		int width = wlist.Length()>index ? wlist[index] : 100;
		AddSize(TYP_COL, col, col, width*scale);
	}
	makeRecordString(range, slist);
	AddBorder(range, BT_LEFT|BT_RIGHT|BT_TOP|BT_BOTTOM|BT_INSVERT);
	AddInColor(range, RGB(214,211,206));
}

//--- Record Grid
void RgExcelListCtrl::makeReportGrid(RgXRange& range, BOOL bTop, BOOL bBottom)
{
	UINT nType = BT_LEFT|BT_RIGHT|BT_INSVERT;
	if (bTop) nType |= BT_TOP;
	if (bBottom) nType |= BT_BOTTOM;

	RgXlsCell* pCell= NewXlsCell(range);
	pCell->SetBorder(nType);
}

//--- Record String
void RgExcelListCtrl::makeRecordString(RgXRange& range, RgStringArray& slist)
{
	for (int col=range.col1; col<=range.col2; col++)
	{
		RgXlsCell* pCell= NewXlsCell(col, range.row1);
		int index = col-range.col1;
		CString str = slist.Length()>index ? slist[index] : _T("");
		pCell->SetData(str);
	}
}

//--- 한줄 Record
BOOL RgExcelListCtrl::makeReportRecord(CListCtrl* pList, int row, RgXRange& range)
{
	RgStringArray slist;
	RgIntArray wlist;
	GetRecordRect(pList, row, slist, wlist);
	makeRecordString(range, slist);
	return true;
}

//--- 맨처음 나오는 Header
void RgExcelListCtrl::makeTopHeader(LPCTSTR stitle, RgXRange& range)
{
	return;
}


BOOL RgExcelListCtrl::makeReport()
{
	return true;
}
