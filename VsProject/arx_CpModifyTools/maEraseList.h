// maEraseList.h: interface for the maEraseList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAERASELIST_H__4C4FBEF2_4675_4F43_9B1F_17297E3C6D46__INCLUDED_)
#define AFX_MAERASELIST_H__4C4FBEF2_4675_4F43_9B1F_17297E3C6D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maEraseList : public CObList  
{
public:

	// added by iknow 
	void InitObjectList(AcDb::Visibility eVisible);
	bool getObjectIdArr(int nCol, AcDbObjectIdArray &objIdArr);
	bool AddObjectId2Item(int nCol, AcDbObjectId& objId);

	void RemoveAt(const POSITION &pos);
	POSITION AddTail(int nCol, const AcDbObjectIdArray &objIdArr);
	maEraseList();
	virtual ~maEraseList();

};

#endif // !defined(AFX_MAERASELIST_H__4C4FBEF2_4675_4F43_9B1F_17297E3C6D46__INCLUDED_)
