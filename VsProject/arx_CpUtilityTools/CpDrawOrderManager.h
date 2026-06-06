// CpDrawOrderManager.h: interface for the CpDrawOrderManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDRAWORDERMANAGER_H__F2BF1C0A_CE06_4E83_8574_4B1ADFA893A8__INCLUDED_)
#define AFX_CPDRAWORDERMANAGER_H__F2BF1C0A_CE06_4E83_8574_4B1ADFA893A8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#if (defined(_ACR17)||defined(_ACR18)||defined(_ACR19)||defined(_ACR23))	// 2007.1 x64 Migration
#include "sorttab.h"
class AcDbSortType
{
public:
	enum{
		kMoveToBottom = 0,
		kMoveToTop = 1,
		kMoveBelow = 2,
		kMoveAbove = 3
	};
};
#else
#include "AcDbSortentsTable.h"

#endif //_ACR15



class CpDrawOrderManager  
{
public:
	CpDrawOrderManager();
	virtual ~CpDrawOrderManager();

	BOOL	Init();
	void	SetDrawOrder(AcDbObjectId eid,AcDbSortType type);

	void	MoveToBottom(AcDbObjectIdArray idArr);
	void	MoveToTop(AcDbObjectIdArray idArr);
	void	MoveBelow(AcDbObjectIdArray idArr,AcDbObjectId target);
	void	MoveAbove(AcDbObjectIdArray idArr,AcDbObjectId target);

	void	MoveToBottom(AcDbObjectId eid);
	void	MoveToTop(AcDbObjectId eid);
	void	MoveBelow(AcDbObjectId eid,AcDbObjectId target);
	void	MoveAbove(AcDbObjectId eid,AcDbObjectId target);	

private:
	AcDbSortentsTable*	m_pSortentsTable;

	void				ConfigureSortents();
	void				SetSortentsBits(int bits);
	AcDbSortentsTable*	GetSortentsTable();
};

#endif // !defined(AFX_CPDRAWORDERMANAGER_H__F2BF1C0A_CE06_4E83_8574_4B1ADFA893A8__INCLUDED_)
