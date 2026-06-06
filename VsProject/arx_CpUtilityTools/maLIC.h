// maLIC.h: interface for the maLIC class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MALIC1_H__27629F8F_2D61_4859_BEF1_601C6DAC9D29__INCLUDED_)
#define AFX_MALIC1_H__27629F8F_2D61_4859_BEF1_601C6DAC9D29__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maLIC  
{
public:
	bool GetLayerRefColor(int &nCol);
	bool GetBlockRefColor(int &nCol);
	AcDbObjectId m_objId;
	bool InitGetObjectId();
	void Run();
	maLIC();
	virtual ~maLIC();

};

#endif // !defined(AFX_MALIC_H__27629F8F_2D61_4859_BEF1_601C6DAC9D29__INCLUDED_)
