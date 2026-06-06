// WorkPanelAgg.h: interface for the WorkPanelAgg class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WORKPANELAGG_H__81E7DFA7_24BF_473A_8A0C_0366AFC5F029__INCLUDED_)
#define AFX_WORKPANELAGG_H__81E7DFA7_24BF_473A_8A0C_0366AFC5F029__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class WorkPanelAgg  
{
public:
	static bool OpenDoc(LPCTSTR lpctDPNE);
	static bool ListDocs(CStringArray &stDocNameArr);
	static bool IsOpened(LPCTSTR lpctDPNE);
	static bool Open(LPCTSTR lpctDPNE);
	static bool WorkPanelAgg::ActivateDoc();
	WorkPanelAgg();
	virtual ~WorkPanelAgg();

};

#endif // !defined(AFX_WORKPANELAGG_H__81E7DFA7_24BF_473A_8A0C_0366AFC5F029__INCLUDED_)
