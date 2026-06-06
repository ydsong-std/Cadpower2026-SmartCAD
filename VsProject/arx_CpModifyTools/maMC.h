// maMC.h: interface for the maMC class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAMC_H__A9AFADC1_1DD5_11D5_8421_00A024288064__INCLUDED_)
#define AFX_MAMC_H__A9AFADC1_1DD5_11D5_8421_00A024288064__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maMC  
{
public:
	void Run();
	void RunProcess();	//-- by iknow... 2003.12.01 --//
	maMC();
	virtual ~maMC();

};

//BOOL VarSetShort(char *sym,short s);
//BOOL VarGetShort(char *sym, int &s);



#endif // !defined(AFX_MAMC_H__A9AFADC1_1DD5_11D5_8421_00A024288064__INCLUDED_)
