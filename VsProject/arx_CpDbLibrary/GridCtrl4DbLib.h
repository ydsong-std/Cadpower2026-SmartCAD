// GridCtrl4DbLib.h: interface for the GridCtrl4DbLib class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GRIDCTRL4DBLIB_H__1026A099_3129_4103_819D_5E95816A1C0F__INCLUDED_)
#define AFX_GRIDCTRL4DBLIB_H__1026A099_3129_4103_819D_5E95816A1C0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "GridCtrl.h"


class GridCtrl4DbLib : public CGridCtrl  
{
public:
	void SetSelectRow(int nRow);

	BOOL GetCurrentData(LibData &data);
	BOOL GetColumnData(int nRow, LibData& data);
	void SetColumnData(int nRow, const LibData &data);
	void SetComboData(const TCHAR* lpszCode);	
	GridCtrl4DbLib();
	virtual ~GridCtrl4DbLib();

protected:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
//	LRESULT SendMessageToParent(int nRow, int nCol, int nMessage);
};

#endif // !defined(AFX_GRIDCTRL4DBLIB_H__1026A099_3129_4103_819D_5E95816A1C0F__INCLUDED_)
