//----------------------------------------------------------------
//
//  rxStrObjId.h
// 
//  Author		: Lim seok woo
//  Description : rxLib string object id module header file
//
//----------------------------------------------------------------

#ifndef __RX_STROBJID_H_INCLUDED__
#define __RX_STROBJID_H_INCLUDED__

//================================================================
// Class : rxStrObjIdNode
//----------------------------------------------------------------
//
//
//
//================================================================
class rxStrObjIdNode {

	friend class rxStrObjIdList;
	friend class rxStrObjIdListIterator;

private:
	rxStrObjIdNode(LPCTSTR name, const AcDbObjectId& objId);

	CString						m_name;
	AcDbObjectId				m_objid;

	//-- by iknow... 2006.5.8 --//
	rxStrObjIdNode(const rxStrObjIdNode& );
	rxStrObjIdNode& operator=(const rxStrObjIdNode& );
	//rxStrObjIdNode(const& rxStrObjIdNode);
	//rxStrObjIdNode& operator=(const& rxStrObjIdNode);
};


//================================================================
// Class : rxStrObjIdList
//----------------------------------------------------------------
//
//
//
//================================================================
class rxStrObjIdList {

	friend class rxStrObjIdListIterator;	// allow direct access to underlying list

public:
	rxStrObjIdList(BOOL caseSensitive = TRUE);
	virtual	~rxStrObjIdList();

	INT_PTR						Count() const // 2007.1 x64 Migration
	{ return m_list.GetCount(); }
	virtual POSITION			AddHead(LPCTSTR str, const AcDbObjectId& objId);
	virtual POSITION			AddTail(LPCTSTR str, const AcDbObjectId& objId);
	virtual POSITION			AddAlpha(LPCTSTR str, const AcDbObjectId& objId);
	virtual BOOL				GetAtIndex(int index, CString& str, AcDbObjectId& objId) const;
	virtual BOOL				GetIndexFor(const CString& str, int& index) const;
	virtual BOOL				GetIndexFor(const AcDbObjectId& objId, int& index) const;
	virtual BOOL				GetMatchFor(const AcDbObjectId& objId, CString& str) const;
	virtual BOOL				GetMatchFor(const CString& str, AcDbObjectId& objId) const;
	virtual BOOL				Rename(const CString& oldName, const CString& newName);
	virtual void				RemoveAll();

private:
	CPtrList					m_list;
	BOOL						m_caseSensitive;

	rxStrObjIdList(const rxStrObjIdList&);
	rxStrObjIdList& operator=(const rxStrObjIdList&);
};


//================================================================
// Class : rxStrObjIdListIterator
//----------------------------------------------------------------
//
//
//
//================================================================
class rxStrObjIdListIterator {
public:
	rxStrObjIdListIterator(const rxStrObjIdList& list);
	virtual ~rxStrObjIdListIterator()		{};

	virtual void				toFirst()		
	{ m_pos = m_list.GetHeadPosition(); }
	virtual void				toLast()		
	{ m_pos = m_list.GetTailPosition(); }
	virtual void				previous()		
	{ m_list.GetPrev(m_pos); }
	virtual void				next()			
	{ m_list.GetNext(m_pos); }
	virtual void				item(CString& name, AcDbObjectId& objId) const;
	virtual BOOL				done() const	
	{ return(m_pos == NULL); }

private:
	POSITION					m_pos;
	const CPtrList&				m_list;

	rxStrObjIdListIterator(const rxStrObjIdListIterator&);
	rxStrObjIdListIterator& operator=(const rxStrObjIdListIterator&);
};

#endif	// __RX_STROBJID_H_INCLUDED__
