// maBCH.h: interface for the maBCH class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MABCH_H__D1FDC1C1_18A0_11D5_ADBA_00A024288064__INCLUDED_)
#define AFX_MABCH_H__D1FDC1C1_18A0_11D5_ADBA_00A024288064__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maBCH  
{
public:
	void RemoveAllBlockList();
	void UpdateBlockList();
	CStringArray m_saBlock;
	void Run();
	maBCH();
	virtual ~maBCH();

};

#endif // !defined(AFX_MABCH_H__D1FDC1C1_18A0_11D5_ADBA_00A024288064__INCLUDED_)
