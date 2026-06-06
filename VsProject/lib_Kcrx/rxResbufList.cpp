//----------------------------------------------------------------
//
//  rxResbufList.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib result buffer list module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//================================================================
// Class : rxResbufList
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxResbufList::addToEmptyList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxResbufList::addToEmptyList(resbuf* newNode)
{
	ASSERT(newNode != NULL);

	if (m_head == NULL) {
		m_head = newNode;
		m_tail = newNode;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxResbufList::rxResbufList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxResbufList::rxResbufList()
:	m_head(NULL), m_tail(NULL)
{
}

//----------------------------------------------------------------
// Function : rxResbufList::rxResbufList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxResbufList::rxResbufList(resbuf* adoptedList)
{
	m_head = adoptedList;
	m_tail = tailOfResbufChain(m_head);
}

//----------------------------------------------------------------
// Function : rxResbufList::rxResbufList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxResbufList::rxResbufList(const rxResbufList& copyFrom)
{
	m_head = duplicateResbufChain(copyFrom.m_head);
	m_tail = tailOfResbufChain(m_head);
}

//----------------------------------------------------------------
// Function : rxResbufList::~rxResbufList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxResbufList::~rxResbufList()
{
	if (m_head)
		ads_relrb(m_head);
}

//----------------------------------------------------------------
// Function : rxResbufList::operator=
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxResbufList&
rxResbufList::operator=(const rxResbufList& copyFrom)
{
	if (m_head == copyFrom.m_head)
		return(*this);

	removeAll();
	m_head = duplicateResbufChain(copyFrom.m_head);
	m_tail = tailOfResbufChain(m_head);
	return(*this);
}

//----------------------------------------------------------------
// Function : rxResbufList::addHead
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxResbufList::addHead(resbuf* newNode)
{
	ASSERT(newNode != NULL);

	if (addToEmptyList(newNode) == FALSE) {
		newNode->rbnext = m_head;
		m_head = newNode;
	}
}

//----------------------------------------------------------------
// Function : rxResbufList::addTail
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxResbufList::addTail(resbuf* newNode)
{
	ASSERT(newNode != NULL);

	if (addToEmptyList(newNode) == FALSE) {
		m_tail->rbnext = newNode;
		m_tail = newNode;
	}
}

//----------------------------------------------------------------
// Function : rxResbufList::append
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxResbufList::append(rxResbufList& appendList)
{
	if (appendList.m_head == NULL)
		return;

	if (m_head == NULL)
		m_head = appendList.m_head;
	else
		m_tail->rbnext = appendList.m_head;

	m_tail = appendList.m_tail;

	appendList.m_head = NULL;
	appendList.m_tail = NULL;
}

//----------------------------------------------------------------
// Function : rxResbufList::length
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
int
rxResbufList::length()
{
	int len = 0;
	resbuf* rb = m_head;
	while (rb) {
		len++;
		rb = rb->rbnext;
	}
	return(len);
}

//----------------------------------------------------------------
// Function : rxResbufList::adoptData
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxResbufList::adoptData(resbuf* adoptedList)
{
	removeAll();
	m_head = adoptedList;
	m_tail = tailOfResbufChain(m_head);
}

//----------------------------------------------------------------
// Function : rxResbufList::orphanData
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
rxResbufList::orphanData()
{
	resbuf* rb = m_head;
	m_head = NULL;
	m_tail = NULL;
	return(rb);
}

//----------------------------------------------------------------
// Function : rxResbufList::detach
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
rxResbufList::detach(resbuf* nodeToDel)
{
	ASSERT((m_head != NULL) && (nodeToDel != NULL));

	if ((m_head == NULL) || (nodeToDel == NULL))
		return(NULL);

	if (m_head == nodeToDel) {
		m_head = m_head->rbnext;
		nodeToDel->rbnext = NULL;
		if (m_head == NULL)
			m_tail = NULL;

		return(nodeToDel);
	}

	resbuf* rb = m_head;
	while (rb->rbnext) {
		if (rb->rbnext == nodeToDel) {
			if (m_tail == nodeToDel)
				m_tail = rb;

			rb->rbnext = nodeToDel->rbnext;
			nodeToDel->rbnext = NULL;
			return(nodeToDel);
		}
		rb = rb->rbnext;
	}
	ASSERT(rb != NULL);
	return(NULL);
}

//----------------------------------------------------------------
// Function : rxResbufList::detach
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
rxResbufList::detach(resbuf* startPtr, resbuf* endPtr)
{
	ASSERT(m_head != NULL);
	ASSERT(startPtr != NULL);
	ASSERT(endPtr != NULL);

	if ((m_head == NULL) || (startPtr == NULL) || (endPtr == NULL))
		return(NULL);

	if (m_head == startPtr) {
		m_head = endPtr->rbnext;
		endPtr->rbnext = NULL;
		if (m_head == NULL)
			m_tail = NULL;

		return(startPtr);
	}

	resbuf* rb = m_head;
	while (rb->rbnext) {
		if (rb->rbnext == startPtr) {
			if (m_tail == endPtr)	
				m_tail = rb;

			rb->rbnext = endPtr->rbnext;
			endPtr->rbnext = NULL;
			return(startPtr);
		}
		rb = rb->rbnext;
	}
	ASSERT(rb != NULL);
	return(NULL);
}

//----------------------------------------------------------------
// Function : rxResbufList::REMOVE
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxResbufList::remove(resbuf* nodeToDel)
{
	resbuf* rb = detach(nodeToDel);
	if (rb)
		ads_relrb(rb);
}

//----------------------------------------------------------------
// Function : rxResbufList::removeAll
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxResbufList::removeAll()
{
	if (m_head)
		ads_relrb(m_head);

	m_head = NULL;
	m_tail = NULL;
}

//----------------------------------------------------------------
// Function : dxfCodeToDataType
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
int
dxfCodeToDataType(int resType)
{
	if ((resType >= 0) && (resType <= 9))
		return(RTSTR);
	else if ((resType >= 10) && (resType <= 19))
		return(RT3DPOINT);
	else if ((resType >= 38) && (resType <= 59))
		return(RTREAL);
	else if ((resType >= 60) && (resType <= 79))
		return(RTSHORT);
	else if ((resType >= 90) && (resType <= 99))
		return(RTLONG);
	else if ((resType == 100) || (resType == 102) ||(resType == 105))
		return(RTSTR);
	else if ((resType >= 140) && (resType <= 147))
		return(RTREAL);
	else if ((resType >= 170) && (resType <= 179))
		return(RTSHORT);
	else if ((resType >= 210) && (resType <=239))
		return(RT3DPOINT);
	else if ((resType >= 270) && (resType <= 289))
		return(RTSHORT);
	else if ((resType >= 300) && (resType <= 309))
		return(RTSTR);
	else if ((resType >= 310) && (resType <= 369))
		return(RTENAME);
	else if (resType == 1004)
		return(resType);		// binary chunk
	else if ((resType >= 1000) && (resType <= 1009))
		return(RTSTR);
	else if ((resType >= 1010) && (resType <= 1013))
		return(RT3DPOINT);
	else if ((resType >= 1038) && (resType <= 1059))
		return(RTREAL);
	else if ((resType >= 1060) && (resType <= 1070))
		return(RTSHORT);
	else if ((resType == 1071))
		return(RTLONG);
	else if ((resType < 0) || (resType > 4999))
		return(resType);
	else
		return(RTNONE);
}

//----------------------------------------------------------------
// Function : bytesToHexStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
//-- by iknow... 2006.5.8 --//	unicode 예외..
LPCTSTR 
bytesToHexStr(char* buffer, int len, CString& hexStr)
{
	unsigned char k;
	int j;
	CString tmpStr;

	hexStr.Empty();	// make sure nothing in it yet since we are concatenating it

	for (j=0;j<len;j++) {
		k = static_cast<unsigned char>(buffer[j]);
		tmpStr.Format(_T("%02hX"), k);
		hexStr += tmpStr;
	}
	return(hexStr);
}


//----------------------------------------------------------------
// Function : dxfToStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
dxfToStr(resbuf* rb, CString& dxfCodeStr, CString& valueStr)
{
	int dataType = dxfCodeToDataType(rb->restype);
	dxfCodeStr.Format(_T("%d"), rb->restype);

	CString tmpStr;

	switch (dataType) {
		case RTSHORT:
			valueStr.Format(_T("%d"), rb->resval.rint);
			break;
		case RTLONG:
			valueStr.Format(_T("%ld"), rb->resval.rlong);
			break;
		case RTREAL:
			valueStr.Format(_T("%g"), rb->resval.rreal);
			break;
		case RTSTR:
			if (rb->resval.rstring == NULL)
				valueStr = _T("(NULL)");
			else
				valueStr.Format(_T("\"%s\""), rb->resval.rstring);
			break;
		case RT3DPOINT:
			valueStr.Format(_T("(%g, %g, %g)"), rb->resval.rpoint[X],
						rb->resval.rpoint[Y], rb->resval.rpoint[Z]);
			break;
		case RTPOINT:
			valueStr.Format(_T("(%g, %g)"), rb->resval.rpoint[X], rb->resval.rpoint[Y]);
			break;
		case 1004:
			valueStr.Format(_T("Binary Chunk: \"%s\""),
						bytesToHexStr(rb->resval.rbinary.buf,
								rb->resval.rbinary.clen, tmpStr));
			break;
		case -5:
			valueStr = _T("Persistent Reactors");
			break;
		case -4:
			valueStr.Format(_T("Conditional Operator: \"%s\""), rb->resval.rstring);
			break;
		case -3:
			valueStr = _T("Start of Xdata");
			break;
		case -2:
			valueStr.Format(_T("<Entity Name Reference: %8lx>"), rb->resval.rlname[0]);
			break;
		case -1:
		case RTENAME:
			if ((rb->restype >= 330 )&& (rb->restype < 340))
				valueStr.Format(_T("<Soft Pointer: %8lx>"), rb->resval.rlname[0]);
			else if((rb->restype >= 340) && (rb->restype < 350))
				valueStr.Format(_T("<Hard Pointer: %8lx>"), rb->resval.rlname[0]);
			else if((rb->restype >= 350) && (rb->restype < 360))
				valueStr.Format(_T("<Soft Ownership: %8lx>"), rb->resval.rlname[0]);
			else if((rb->restype >= 360) && (rb->restype < 370))
				valueStr.Format(_T("<Hard Ownership: %8lx>"), rb->resval.rlname[0]);
			else
				valueStr.Format(_T("<Entity Name: %8lx>"), rb->resval.rlname[0]);
			break;
		case RTPICKS:
			valueStr.Format(_T("<Selection Set: %8lx>"), rb->resval.rlname[0]);
			break;
		case RTLB:
			valueStr = _T("List Begin");
			break;
		case RTLE:
			valueStr = _T("List End");
			break;
		case RTNIL:
			valueStr = _T("NIL");
			break;
		case RTT:
			valueStr = _T("T");
			break;
		default:
			valueStr = _T("Unknown Type");
			break;
	}
}

//----------------------------------------------------------------
// Function : duplicateResbufNode
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
duplicateResbufNode(resbuf* rb)
{
	resbuf *newNode;
	int dataType;

	newNode = ads_newrb(rb->restype);	// standard out of mem handler??
	ASSERT(newNode != NULL);
	if (newNode == NULL)
		return(NULL);

	dataType = dxfCodeToDataType(rb->restype);

	if (dataType == RTSHORT)
		newNode->resval.rint = rb->resval.rint;
	else if (dataType == RTREAL)
		newNode->resval.rreal = rb->resval.rreal;
	else if (dataType == RTLONG)
		newNode->resval.rlong = rb->resval.rlong;
	else if ((dataType == RTSTR) || (dataType == -4))
		newNode->resval.rstring = _tcsdup(rb->resval.rstring);
	else if ((dataType == RT3DPOINT) || (dataType == RTPOINT)) {
		copyPoint(newNode->resval.rpoint, rb->resval.rpoint);
	}
	else if ((dataType == RTENAME) || (dataType == -1) || (dataType == -2) || (dataType == RTPICKS)){
		copyEname(newNode->resval.rlname, rb->resval.rlname);
	}
	else if (dataType == -3)
		;       // no value
	else if (dataType == 1004) {
		//-- by iknow... 2006.5.8 --//	unicode 예외
		newNode->resval.rbinary.buf = static_cast<char*>(malloc(rb->resval.rbinary.clen));
		memcpy(newNode->resval.rbinary.buf, rb->resval.rbinary.buf,
				rb->resval.rbinary.clen);
	}
	else {
		ASSERT(0);	// shouldn't happen
		return(NULL);
	}
	return(newNode);
}

//----------------------------------------------------------------
// Function : duplicateResbufChain
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
duplicateResbufChain(resbuf* rb)
{
#if 0
	return(acdbCopyResBufChain(rb));
#endif
	resbuf* newNode;			// tmp dup node
	resbuf* lastNode;			// speed ptr to end of list
	resbuf* duplicate = NULL;	// returned duplicate list

	resbuf* tmp = rb;
	while (tmp) {
		if ((newNode = duplicateResbufNode(tmp)) != NULL) {
			if (duplicate == NULL) {
				duplicate = newNode;
				lastNode = newNode;
			}
			else {
				lastNode->rbnext = newNode;
				lastNode = lastNode->rbnext;
			}
		}
		tmp = tmp->rbnext;
	}
	return(duplicate);
}

//----------------------------------------------------------------
// Function : duplicateResbufChain
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
duplicateResbufChain(resbuf* startPtr, resbuf* endPtr)
{
	ASSERT(startPtr != NULL);
	ASSERT(endPtr != NULL);

		// safety bail-out
	if ((startPtr == NULL) || (endPtr == NULL))
		return(NULL);

	resbuf* newNode;		// tmp dup node
	resbuf* lastNode;		// speed ptr to end of list
	resbuf* duplicate = NULL;	// returned duplicate list

	resbuf* tmp = startPtr;
	while (tmp && (tmp != endPtr->rbnext)) {
		if ((newNode = duplicateResbufNode(tmp)) != NULL) {
			if (duplicate == NULL) {
				duplicate = newNode;
				lastNode = newNode;
			}
			else {
				lastNode->rbnext = newNode;
				lastNode = lastNode->rbnext;
			}
		}
		tmp = tmp->rbnext;
	}
	return(duplicate);
}

//----------------------------------------------------------------
// Function : ptArrayToResbuf
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
ptArrayToResbuf(const AcGePoint3dArray& ptArray)
{
	resbuf* ptList = NULL;		// overall list
	resbuf* lastRb = NULL;		// place holder to end of list
	resbuf* rb;
	int len = ptArray.length();
	for (int i=0;i<len;i++) {
		if ((rb = ads_newrb(RT3DPOINT)) == NULL) {
			ads_relrb(ptList);
			return(NULL);
		}
		copyPoint(rb->resval.rpoint, asDblArray(ptArray.at(i)));
		if (ptList == NULL) {
			ptList = rb;
			lastRb = rb;
		}
		else {
			lastRb->rbnext = rb;
			lastRb = rb;
		}
	}
	return(ptList);
}

//----------------------------------------------------------------
// Function : tailOfResbufChain
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
tailOfResbufChain(resbuf* const rb)
{
	resbuf* tmp = rb;
	if (tmp != NULL) {
		while (tmp->rbnext != NULL)
			tmp = tmp->rbnext;
	}
	return(tmp);
}

//----------------------------------------------------------------
// Function : printResbufChain
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
printResbufChain(resbuf* const rb)
{
	CString dxfCodeStr, valueStr, tmpStr;
	resbuf* tmp = rb;
	while (tmp) {
		dxfToStr(tmp, dxfCodeStr, valueStr);
		tmpStr.Format(_T("\n(%s . %s)"), dxfCodeStr, valueStr);
		ads_printf(static_cast<LPCTSTR>(tmpStr));
		tmp = tmp->rbnext;
	}
}



