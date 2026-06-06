// CpDbObject.h: interface for the CpDbObject class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBOBJECT_H__51B1D898_F990_495D_8AEE_F5DF62F7589C__INCLUDED_)
#define AFX_CPDBOBJECT_H__51B1D898_F990_495D_8AEE_F5DF62F7589C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

enum CheckFlag {
	UNCHECKED,
	MATCHED,
	NONMATCHED
};

enum NonMatchFlag {
	NM_NONE = 0,
	NM_PROPERTY = 1,
	NM_LAYER = 2,
	NM_COLOR = 4,
	NM_LINETYPE = 8,
//	NM_SCALE = 16, // only used by CpDbMatchViewport
//	B_FLAYER = 32 // only used by CpDbMatchViewport
};

class CpDbObject : public CObject
{
	DECLARE_DYNCREATE(CpDbObject)

public:
	virtual bool IsVirtual() { return false; }
	int GetID() { return m_nID; }
	void SetID(int nID) { m_nID = nID; }
	bool GetNMConnect() { return m_bNMConnect; }
	void SetNMConnect(bool bNMConnect) { m_bNMConnect = bNMConnect; }
	bool IsExpDim() { return m_bIsExpDim; }
	void SetExpDim(bool bIsExpDim) { m_bIsExpDim = bIsExpDim; }
	bool GetNMDim() { return m_bNMDim; }
	void SetNMDim(bool bNMDim) { m_bNMDim = bNMDim; }
	bool GetVPScale() { return m_bVPScale; }
	void SetVPScale(bool bScale) { m_bVPScale = bScale; }
	void RestoreFlag() { m_eCheck = m_eCheckOld; m_nMatch = m_nMatchOld; }
	UINT GetMatchFlag() { return m_nMatch; }
	void SetMatchFlag(UINT nMatch) { m_nMatchOld = m_nMatch; m_nMatch = nMatch; }
	CheckFlag GetCheckFlag() { return m_eCheck; }
	void SetCheckFlag(CheckFlag eCheck) { m_eCheckOld = m_eCheck; m_eCheck = eCheck; }
	AcDbObjectId GetObjectId() { return m_ObjectId; }
	void SetObjectId(AcDbObjectId objectId) { m_ObjectId = objectId; }
	Acad::ErrorStatus GetEntityPtr(AcDbEntity *&pEnt, AcDb::OpenMode mode = AcDb::kForRead);
	AcDbEntity *EntityPtr();
	CpDbObject& operator=(const CpDbObject& obj); // CObject의 특성상, 대입 연산자의 정의가 필요하다.

#ifdef _DEBUG
	virtual void AssertValid() const;
    virtual void Dump(CDumpContext &dc) const;
#endif

	CpDbObject();
	CpDbObject(const AcDbObjectId objectId);
	virtual ~CpDbObject();

protected:
	CheckFlag m_eCheck;
	CheckFlag m_eCheckOld;
	UINT m_nMatch;
	UINT m_nMatchOld;
	AcDbObjectId m_ObjectId;
	bool m_bVPScale; // Viewport 객체의 scale이 틀린 경우 false가 됨.
	bool m_bNMDim; // Dim 객체의 치수가 틀린 경우 true가 됨.
	bool m_bIsExpDim; // Explode된 dimension일 경우 true가 됨.
	bool m_bNMConnect; // 선 연결 불량일 경우 true가 됨.

	int m_nID; // for Debug...
};

class CpDbVirtualObject : public CpDbObject
{
public:
	virtual bool IsVirtual() { return true; }
	void SetFirstObj(CpDbObject *pObject) { m_pFirstObj = pObject; }
	CpDbObject * GetFirstObj() { return m_pFirstObj; }

	CpDbVirtualObject(CpDbObject *pObject = NULL, const AcDbObjectId objectId = AcDbObjectId::kNull) 
		: CpDbObject(objectId) { m_pFirstObj = pObject; }
	virtual ~CpDbVirtualObject() {}

protected:
	CpDbObject *m_pFirstObj;
};

//typedef CList<CpDbObject, CpDbObject&> CpDbObjList;

#endif // !defined(AFX_CPDBOBJECT_H__51B1D898_F990_495D_8AEE_F5DF62F7589C__INCLUDED_)
