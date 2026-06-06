// GridCtrlSurvey.h: interface for the CGridCtrlSurvey class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GRIDCTRLSURVEY_H__E4BD1223_5BA3_11D4_9995_0050BF0C4100__INCLUDED_)
#define AFX_GRIDCTRLSURVEY_H__E4BD1223_5BA3_11D4_9995_0050BF0C4100__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "GridCtrl.h"

class CGridCtrlSurvey : public CGridCtrl  
{
public:
	int GetFilledRowCount();
	void ClearAllRows();
	void InsertCurRows();
	BOOL GetText(int row,LPCTSTR field,CString& str);
	void SetType(LPCTSTR field,int nType=GVET_NOEDIT);
	void SetText(int row,LPCTSTR field,LPCTSTR str,int nAlign=DT_RIGHT,int row_h=20);
	void SetField(LPCTSTR str);
	CGridCtrlSurvey();
	virtual ~CGridCtrlSurvey();
	CMap<CString,LPCTSTR,int,int> m_Field;
	BOOL m_bIncreaseMode;
protected:
	void DeleteCurRows();
	int m_iRowHeight;
  //{{AFX_MSG(CGridCtrl)
	public:
	afx_msg BOOL PreTranslateMessage(LPMSG lpmsg);
    //}}AFX_MSG
};

#endif // !defined(AFX_GRIDCTRLSURVEY_H__E4BD1223_5BA3_11D4_9995_0050BF0C4100__INCLUDED_)
