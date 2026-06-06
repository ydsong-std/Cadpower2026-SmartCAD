// fnDsp.h: interface for the fnDsp class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FNDSP_H__4591560A_92C8_48D1_A03F_72DCDF5095F9__INCLUDED_)
#define AFX_FNDSP_H__4591560A_92C8_48D1_A03F_72DCDF5095F9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class fnDsp  
{
public:
	void Finish();
	void Init();
	void Run();

	fnDsp();
	virtual ~fnDsp();

};

#endif // !defined(AFX_FNDSP_H__4591560A_92C8_48D1_A03F_72DCDF5095F9__INCLUDED_)
