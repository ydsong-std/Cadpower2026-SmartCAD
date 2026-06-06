// maCSF.h: interface for the maCSF class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MACSF_H__2083308A_16C3_11D5_ADBA_00A024288064__INCLUDED_)
#define AFX_MACSF_H__2083308A_16C3_11D5_ADBA_00A024288064__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maCSF  
{
public:
	void InitCurDwgColorList();
	int	m_nColArr[256];
	int m_nColNum;

	void PrintColor();
	bool IsContainColor(int nColor);

	void Run();

	maCSF();
	virtual ~maCSF();

};

#endif // !defined(AFX_MACSF_H__2083308A_16C3_11D5_ADBA_00A024288064__INCLUDED_)
