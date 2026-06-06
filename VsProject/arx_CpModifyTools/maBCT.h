// maBCT.h: interface for the maBCT class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MABCT_H__547971A1_1890_11D5_ADBA_00A024288064__INCLUDED_)
#define AFX_MABCT_H__547971A1_1890_11D5_ADBA_00A024288064__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maBCT  
{
public:
	void PrintBlockName();
	CStringArray m_stArr;
	int m_nArr[256];

	void Increment(const CString &st);
	bool IsContaining(const CString &st);
	void Run();
	maBCT();
	virtual ~maBCT();

};

#endif // !defined(AFX_MABCT_H__547971A1_1890_11D5_ADBA_00A024288064__INCLUDED_)
