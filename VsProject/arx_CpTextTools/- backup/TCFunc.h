// TCFunc.h: interface for the TCFunc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TCFUNC_H__A907A00A_8FE6_4DBE_915B_DF4623315AD3__INCLUDED_)
#define AFX_TCFUNC_H__A907A00A_8FE6_4DBE_915B_DF4623315AD3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000



class TCDialog;

class TCFunc  
{
public:
	TCFunc();
	virtual ~TCFunc();

	BOOL Change(TCDialog& dlg, AcDbObjectId objId);
	void go();

};

#endif // !defined(AFX_TCFUNC_H__A907A00A_8FE6_4DBE_915B_DF4623315AD3__INCLUDED_)
