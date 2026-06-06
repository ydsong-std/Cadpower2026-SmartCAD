// GridCtrlBSurvey.h: interface for the CGridCtrlBSurvey class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GRIDCTRLBSURVEY_H__60F6FF5C_21D7_43B9_9D31_AF5BBF3EBE11__INCLUDED_)
#define AFX_GRIDCTRLBSURVEY_H__60F6FF5C_21D7_43B9_9D31_AF5BBF3EBE11__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "GridCtrl.h"

class CGridCtrlBSurvey : public CGridCtrl  
{
public:
	CGridCtrlBSurvey();
	virtual ~CGridCtrlBSurvey();

public:
	CUIntArray m_RowLst;
	CUIntArray m_ColumnLst;

public:
	void SetDrawColumns(int col);
	void SetDrawRows(int row);
	virtual void OnDraw(CDC* pDC);

};

#endif // !defined(AFX_GRIDCTRLBSURVEY_H__60F6FF5C_21D7_43B9_9D31_AF5BBF3EBE11__INCLUDED_)
