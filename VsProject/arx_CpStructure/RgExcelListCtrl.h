#ifndef __EXCEL_LISTCTRL_H__
#define __EXCEL_LISTCTRL_H__

#include "RG_ArrayTamplate.h"
#include "RgExcelLib.h"
/////////////////////////////////////////////////////////
/// CReportBarModule Class

class RgExcelListCtrl  :  public RgExcelLib
{
public:
	RgExcelListCtrl();
	~RgExcelListCtrl();

public:
	void	GetRecordRect(CListCtrl* pList, int row, RgStringArray& slist, RgIntArray& wlist);
	double	GetGridWidthTotal(RgIntArray& width);
	void	makeRecordGrid(RgXRange& range);
	void	makeReportHeader(CListCtrl* pList, RgXRange& range, double scale=0.15);
	void	makeReportGrid(RgXRange& range, BOOL bTop, BOOL bBottom);
	void	makeRecordString(RgXRange& range, RgStringArray& slist);
	BOOL	makeReportRecord(CListCtrl* pList, int row, RgXRange& range);

	virtual BOOL	makeReport();
	virtual	void	makeTopHeader(LPCTSTR stitle, RgXRange& range);

};

#endif
