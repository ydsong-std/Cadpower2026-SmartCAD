// ArcDimensionReactor.h: interface for the ArcDimensionReactor class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ARCDIMENSIONREACTOR_H__6E23D8D3_494C_48C9_ACC6_F1CC617D985D__INCLUDED_)
#define AFX_ARCDIMENSIONREACTOR_H__6E23D8D3_494C_48C9_ACC6_F1CC617D985D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class ArcDimensionReactor : public AcDbObjectReactor  
{
public:
	ACRX_DECLARE_MEMBERS(ArcDimensionReactor);
	ArcDimensionReactor(const bool storeInDocVars = true, AcApDocument* pDoc = curDoc());
    ~ArcDimensionReactor();

    bool	addToObject(AcDbObject* obj);
    bool	delFromObject(AcDbObject* obj);
    void	delFromAll();

	virtual void objectClosed(const AcDbObjectId objId);
	virtual void modified(const AcDbObject* dbObj);
	virtual void copied(const AcDbObject* dbObj, const AcDbObject* newObj);
	virtual void goodbye(const AcDbObject* dbObj);
	virtual void erased(const AcDbObject* dbObj,
	                    Adesk::Boolean pErasing = true);

private:
	AcApDocument*		m_pDoc;
    AcDbObjectIdArray	m_objList;    // 리액터가 부착된 아뒤 리스트.
public:
	AcDbObjectIdArray	m_updateList; // 업데이트 할것.
};

#endif // !defined(AFX_ARCDIMENSIONREACTOR_H__6E23D8D3_494C_48C9_ACC6_F1CC617D985D__INCLUDED_)
