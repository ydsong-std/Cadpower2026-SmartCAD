//----------------------------------------------------------------
//
//  rxStrObjId.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib string object id module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//================================================================
// Class : rxStrObjIdNode
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxStrObjIdNode::rxStrObjIdNode
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxStrObjIdNode::rxStrObjIdNode(LPCTSTR name, const AcDbObjectId& objId)
:	m_name(name),
	m_objid(objId)
{
}


//================================================================
// Class : rxStrObjIdList
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxStrObjIdList::rxStrObjIdList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxStrObjIdList::rxStrObjIdList(BOOL caseSensitive)
:	m_caseSensitive(caseSensitive)
{
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::~rxStrObjIdList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxStrObjIdList::~rxStrObjIdList()
{
	RemoveAll();
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::RemoveAll
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxStrObjIdList::RemoveAll()
{
	rxStrObjIdNode* nodePtr;

	POSITION pos = m_list.GetHeadPosition();
	while(pos != NULL){
		nodePtr = static_cast<rxStrObjIdNode*>(m_list.GetNext(pos));
		delete nodePtr;
	}
	m_list.RemoveAll();
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::AddAlpha
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
POSITION
rxStrObjIdList::AddAlpha(LPCTSTR name, const AcDbObjectId& objId)
{
	rxStrObjIdNode* newNode = new rxStrObjIdNode(name, objId);
	rxStrObjIdNode* tmpNode;

	POSITION pos = m_list.GetHeadPosition();

	if (!m_caseSensitive) {
		while (pos != NULL) {
			tmpNode = static_cast<rxStrObjIdNode*>(m_list.GetAt(pos));
			if (tmpNode && (tmpNode->m_name.CompareNoCase(name) > 0))
				return(m_list.InsertBefore(pos, static_cast<void*>(newNode)));
			m_list.GetNext(pos);
		}
	}
	else {
		while (pos != NULL) {
			tmpNode = static_cast<rxStrObjIdNode*>(m_list.GetAt(pos));
			if (tmpNode && (tmpNode->m_name.Compare(name) > 0))
				return(m_list.InsertBefore(pos, static_cast<void*>(newNode)));
			m_list.GetNext(pos);
		}
	}
	return(m_list.AddTail(static_cast<void*>(newNode)));
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::AddHead
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
POSITION
rxStrObjIdList::AddHead(LPCTSTR name, const AcDbObjectId& objId)
{
	rxStrObjIdNode* newNode = new rxStrObjIdNode(name, objId);
	return(m_list.AddHead(static_cast<void*>(newNode)));
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::AddTail
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
POSITION
rxStrObjIdList::AddTail(LPCTSTR name, const AcDbObjectId& objId)
{
	rxStrObjIdNode* newNode = new rxStrObjIdNode(name, objId);
	return(m_list.AddTail(static_cast<void*>(newNode)));
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::GetAtIndex
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxStrObjIdList::GetAtIndex(int index, CString& str, AcDbObjectId& objId) const
{
	POSITION pos = m_list.FindIndex(index);
	if (pos) {
		rxStrObjIdNode* node;
		//node = static_cast<rxStrObjIdNode*>(m_list.GetAt(pos));
		node = (rxStrObjIdNode*)(m_list.GetAt(pos));
		str = node->m_name;
		objId = node->m_objid;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::GetIndexFor
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxStrObjIdList::GetIndexFor(const CString& str, int& index) const
{
	CString tmpStr;
	AcDbObjectId tmpId;

	rxStrObjIdListIterator iter(*this);
	for (int i=0; !iter.done(); iter.next(), i++) {
		iter.item(tmpStr, tmpId);
		if (str.CompareNoCase(tmpStr) == 0) {
			index = i;
			return(TRUE);
		}
	}
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::GetIndexFor
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxStrObjIdList::GetIndexFor(const AcDbObjectId& objId, int& index) const
{
	CString tmpStr;
	AcDbObjectId tmpId;

	rxStrObjIdListIterator iter(*this);
	for (int i=0; !iter.done(); iter.next(), i++) {
		iter.item(tmpStr, tmpId);
		if (tmpId == objId) {
			index = i;
			return(TRUE);
		}
	}
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::GetMatchFor
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxStrObjIdList::GetMatchFor(const CString& str, AcDbObjectId& objId) const
{
	CString tmpStr;
	AcDbObjectId tmpId;

	rxStrObjIdListIterator iter(*this);
	for (int i=0; !iter.done(); iter.next(), i++) {
		iter.item(tmpStr, tmpId);
		if (str.CompareNoCase(tmpStr) == 0) {
			objId = tmpId;
			return(TRUE);
		}
	}
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::GetMatchFor
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxStrObjIdList::GetMatchFor(const AcDbObjectId& objId, CString& str) const
{
	CString tmpStr;
	AcDbObjectId tmpId;

	rxStrObjIdListIterator iter(*this);
	for (int i=0; !iter.done(); iter.next(), i++) {
		iter.item(tmpStr, tmpId);
		if (tmpId == objId) {
			str = tmpStr;
			return(TRUE);
		}
	}
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxStrObjIdList::Rename
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxStrObjIdList::Rename(const CString& oldName, const CString& newName)
{
	rxStrObjIdNode* nodePtr;

	POSITION pos = m_list.GetHeadPosition();
	while (pos != NULL) {
		nodePtr = static_cast<rxStrObjIdNode*>(m_list.GetNext(pos));
		if (nodePtr->m_name == oldName) {
			nodePtr->m_name = newName;
			return(TRUE);
		}
	}
	return(FALSE);
}


//================================================================
// Class : rxStrObjIdListIterator
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxStrObjIdListIterator::rxStrObjIdListIterator
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxStrObjIdListIterator::rxStrObjIdListIterator(const rxStrObjIdList& list)
:	m_list(list.m_list)
{
	m_pos = m_list.GetHeadPosition();
}

//----------------------------------------------------------------
// Function : rxStrObjIdListIterator::item
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxStrObjIdListIterator::item(CString& name, AcDbObjectId& objId) const
{
	rxStrObjIdNode* node;

	//node = static_cast<rxStrObjIdNode*>(m_list.GetAt(m_pos));
	node = (rxStrObjIdNode*)(m_list.GetAt(m_pos)); // for VC++ 7.0 - modified by lado
	name = node->m_name;
	objId = node->m_objid;
}
