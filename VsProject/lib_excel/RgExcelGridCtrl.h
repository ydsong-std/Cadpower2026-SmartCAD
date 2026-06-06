#ifndef __EXCEL_GRIDCTRL_H__
#define __EXCEL_GRIDCTRL_H__

#include "NsGridCtrl.h"
#include "NsExcelLib.h"
/////////////////////////////////////////////////////////
/// CReportBarModule Class

class CExcelGridCtrl  :  public NsExcelLib
{
public:
	CExcelGridCtrl();
	~CExcelGridCtrl();

public:

public:
	void	GetRecordRect(CGridCtrl* pGrid, int row, UcStringArray& slist, UcIntArray& wlist);
	double	GetGridWidthTotal(UcIntArray& width);
	void	makeRecordGrid(NsXRange& range);
	void	makeReportHeader(CGridCtrl* pGrid, NsXRange& range, double scale=0.15);
	void	makeReportGrid(NsXRange& range, BOOL bTop, BOOL bBottom);
	void	makeRecordString(NsXRange& range, UcStringArray& slist);
	BOOL	makeReportRecord(CGridCtrl* pGrid, int row, NsXRange& range);

	virtual BOOL	makeReport();
	virtual	void	makeTopHeader(LPCSTR stitle, NsXRange& range);

};

#endif
