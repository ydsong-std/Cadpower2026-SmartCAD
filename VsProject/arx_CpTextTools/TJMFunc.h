// TJMFunc.h: interface for the TJMFunc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TJMFUNC_H__029A84BD_5561_40FA_8BE8_0131AABC9B9D__INCLUDED_)
#define AFX_TJMFUNC_H__029A84BD_5561_40FA_8BE8_0131AABC9B9D__INCLUDED_

#include "TJMDialog.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class TJMFunc
{
public:
	TJMFunc();
	virtual ~TJMFunc();

	void go();
	BOOL FuncTextAli();
	BOOL FuncTextPos();
	BOOL FuncTextRect();
	void UpdateProfile(BOOL bGet);

	static int GetInuputCallBack(TCHAR* kword); 
	static struct resbuf* SSGetKwordCallBack(const TCHAR *kword); 

	int m_nAlign;
	int m_nFunc;

	static TCHAR m_szInput[10]; 
};



#endif // !defined(AFX_TJMFUNC_H__029A84BD_5561_40FA_8BE8_0131AABC9B9D__INCLUDED_)
