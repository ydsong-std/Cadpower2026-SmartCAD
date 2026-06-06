//----------------------------------------------------------------
//
//  rxStrList.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib string list module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//================================================================
// Class : rxStrList
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxStrList::GetAtIndex
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxStrList::GetAtIndex(int index, CString& str)const
{
	POSITION pos = FindIndex(index);
	if (pos) {
		str = GetAt(pos);
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxStrList::FindNoCase
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
POSITION
rxStrList::FindNoCase(LPCTSTR searchValue, POSITION startAfter) const
{
	ASSERT_VALID(this);

	CNode* pNode = (CNode*) startAfter;
	if (pNode == NULL) {
		pNode = m_pNodeHead;  // start at head
	}
	else {
		ASSERT(AfxIsValidAddress(pNode, sizeof(CNode)));
		pNode = pNode->pNext;  // start after the one specified
	}

	for (; pNode != NULL; pNode = pNode->pNext)
		if (pNode->data.CompareNoCase(searchValue) == 0)
			return (POSITION) pNode;
	return NULL;
}


//================================================================
// Class : rxSortedStrList
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxSortedStrList::rxSortedStrList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSortedStrList::rxSortedStrList(BOOL caseSensitive)
:	m_caseSensitive(caseSensitive)
{
}

//----------------------------------------------------------------
// Function : rxSortedStrList::Insert
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
POSITION
rxSortedStrList::Insert(const CString& str)
{
	CString tmpStr;
	POSITION pos = GetHeadPosition();

	if (!m_caseSensitive) {
		while (pos != NULL) {
			tmpStr = GetAt(pos);
			if (tmpStr.CompareNoCase(str) > 0)
				return(InsertBefore(pos, str));
			GetNext(pos);
		}
	}
	else {
		while (pos != NULL) {
			tmpStr = GetAt(pos);
			if (tmpStr.Compare(str) > 0)
				return(InsertBefore(pos, str));
			GetNext(pos);
		}
	}
	return(AddTail(str));
}


//================================================================
// Class : rxStrListIterator
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxStrListIterator::rxStrListIterator
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxStrListIterator::rxStrListIterator(const CStringList& strList)
:	m_strList(strList)
{
	m_pos = m_strList.GetHeadPosition();
}


