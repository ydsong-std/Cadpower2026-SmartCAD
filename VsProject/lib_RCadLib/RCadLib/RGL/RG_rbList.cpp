#include "stdafx.h"
//#include "..\\RG_Header.h"
//#include "RG_RbList.h"

RgRbList::RgRbList()
:   m_head(NULL),
m_tail(NULL)
{
}


RgRbList::RgRbList(resbuf* adoptedList)
{
	m_head = adoptedList;
	m_tail = tailOfResbufChain(m_head);
}

RgRbList::RgRbList(const RgRbList& copyFrom)
{
	m_head = duplicateResbufChain(copyFrom.m_head);
	m_tail = tailOfResbufChain(m_head);
}

RgRbList::~RgRbList()
{
	if (m_head)
		acutRelRb(m_head);
}


bool RgRbList::addToEmptyList(resbuf* newNode)
{
	ASSERT(newNode != NULL);

	if (m_head == NULL) {
		m_head = newNode;
		m_tail = newNode;
		return true;
	}
	else
		return false;
}


RgRbList& RgRbList::operator=(const RgRbList& copyFrom)
{
	// check for self-assignment
	if (m_head == copyFrom.m_head)
		return *this;

	removeAll();
	m_head = duplicateResbufChain(copyFrom.m_head);
	m_tail = tailOfResbufChain(m_head);
	return *this;
}


void RgRbList::addHead(resbuf* newNode)
{
	ASSERT(newNode != NULL);

	if (addToEmptyList(newNode) == false) {
		newNode->rbnext = m_head;
		m_head = newNode;
	}
}


void RgRbList::addTail(resbuf* newNode)
{
	ASSERT(newNode != NULL);

	if (addToEmptyList(newNode) == false) {
		m_tail->rbnext = newNode;
		m_tail = newNode;
	}
}


void RgRbList::append(RgRbList& appendList)
{
	// NULL-OP if second list is NULL
	if (appendList.m_head == NULL)
		return;

	// EASY-OP if first list is NULL, switch head ptr
	if (m_head == NULL)
		m_head = appendList.m_head;
	else
		m_tail->rbnext = appendList.m_head;

	m_tail = appendList.m_tail;

	// The list has been handed over to list 1, so
	// reset member vars in list 2 to reflect the change.
	appendList.m_head = NULL;
	appendList.m_tail = NULL;
}


int RgRbList::length()
{
	int len = 0;
	resbuf* rb = m_head;
	while (rb) {
		len++;
		rb = rb->rbnext;
	}
	return len;
}


void RgRbList::adoptData(resbuf* adoptedList)
{
	removeAll();    // remove any existing list
	m_head = adoptedList;
	m_tail = tailOfResbufChain(m_head);
}


resbuf* RgRbList::orphanData()
{
	resbuf* rb = m_head;
	m_head = NULL;
	m_tail = NULL;
	return rb;
}


resbuf* RgRbList::detach(resbuf* nodeToDel)
{
	ASSERT((m_head != NULL) && (nodeToDel != NULL));

	// trap for safety
	if ((m_head == NULL) || (nodeToDel == NULL))
		return NULL;

	// see if it is first on the list
	if (m_head == nodeToDel) {
		m_head = m_head->rbnext;
		nodeToDel->rbnext = NULL;
		if (m_head == NULL)
			m_tail = NULL;    // removed only element

		return nodeToDel;
	}
	// node is somewhere in the middle or end of the list
	resbuf* rb = m_head;
	while (rb->rbnext) {
		if (rb->rbnext == nodeToDel) {
			if (m_tail == nodeToDel)    // don't lose tail ptr
				m_tail = rb;

			rb->rbnext = nodeToDel->rbnext;
			nodeToDel->rbnext = NULL;
			return(nodeToDel);
		}
		rb = rb->rbnext;
	}
	ASSERT(rb != NULL);
	return NULL;
}


resbuf* RgRbList::detach(resbuf* startPtr, resbuf* endPtr)
{
	ASSERT(m_head != NULL);
	ASSERT(startPtr != NULL);
	ASSERT(endPtr != NULL);

	// trap safety case
	if ((m_head == NULL) || (startPtr == NULL) || (endPtr == NULL))
		return NULL;

	// see if it is first on the list
	if (m_head == startPtr) {
		m_head = endPtr->rbnext;
		endPtr->rbnext = NULL;
		if (m_head == NULL)
			m_tail = NULL;    // removed only element

		return startPtr;
	}
	// node is somewhere in the middle or end of the list
	resbuf* rb = m_head;
	while (rb->rbnext) {
		if (rb->rbnext == startPtr) {
			if (m_tail == endPtr)    // don't lose tail ptr
				m_tail = rb;

			rb->rbnext = endPtr->rbnext;
			endPtr->rbnext = NULL;
			return startPtr;
		}
		rb = rb->rbnext;
	}
	ASSERT(rb != NULL);
	return NULL;
}


void RgRbList::remove(resbuf* nodeToDel)
{
	resbuf* rb = detach(nodeToDel);
	if (rb)
		acutRelRb(rb);
}


void RgRbList::removeAll()
{
	if (m_head)
		acutRelRb(m_head);

	m_head = NULL;
	m_tail = NULL;
}



/////////////////////////////////////////////////////////////////////////
///////////////////  GENERIC FUNCTIONS ON RAW RESBUFS  //////////////////
/////////////////////////////////////////////////////////////////////////

int RgRbList::dxfCodeToDataType(int resType)
{
	// which data type is this value
	if ((resType >= 0) && (resType <= 9))
		return RTSTR;
	else if ((resType >= 10) && (resType <= 17))
		return RT3DPOINT;
	else if ((resType >= 38) && (resType <= 59))
		return RTREAL;
	else if ((resType >= 60) && (resType <= 79))
		return RTSHORT;
	else if ((resType >= 90) && (resType <= 99))
		return RTLONG;
	else if ((resType == 100) || (resType == 101) || (resType == 102) ||(resType == 105))
		return RTSTR;
	else if ((resType >= 110) && (resType <= 112))
		return RTSTR;
	else if ((resType >= 140) && (resType <= 149))
		return RTREAL;
	else if ((resType >= 170) && (resType <= 179))
		return RTSHORT;
	else if ((resType >= 210) && (resType <= 219))
		return RT3DPOINT;
	else if ((resType >= 270) && (resType <= 299))
		return RTSHORT;
	else if ((resType >= 300) && (resType <= 309))
		return RTSTR;
	else if ((resType >= 310) && (resType <= 369))
		return RTENAME;
	else if ((resType >= 370) && (resType <= 379))
		return RTSHORT;
	else if ((resType >= 380) && (resType <= 389))
		return RTSHORT;
	else if ((resType >= 390) && (resType <= 399))
		return RTENAME;
	else if ((resType >= 400) && (resType <= 409))
		return RTSHORT;
	else if ((resType >= 410) && (resType <= 419))
		return RTSTR;
	else if (resType == 1004)
		return resType;        // binary chunk
	else if ((resType >= 999) && (resType <= 1009))
		return RTSTR;
	else if ((resType >= 1010) && (resType <= 1013))
		return RT3DPOINT;
	else if ((resType >= 1038) && (resType <= 1059))
		return RTREAL;
	else if ((resType >= 1060) && (resType <= 1070))
		return RTSHORT;
	else if ((resType == 1071))
		return RTLONG;
	else if ((resType < 0) || (resType > 4999))
		return resType;
	else
		return RTNONE;
}


LPCTSTR RgRbList::bytesToHexStr(char* buffer, int len, CString& hexStr)
{
	unsigned char k;
	int j;
	CString tmpStr;

	hexStr.Empty();    // make sure nothing in it yet since we are concatenating it

	for (j=0;j<len;j++) {
		k = static_cast<unsigned char>(buffer[j]);
		tmpStr.Format(_T("%02hX"), k);
		hexStr += tmpStr;
	}
	return hexStr;
}


void RgRbList::dxfToStr(const resbuf* rb, CString& dxfCodeStr, CString& valueStr)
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
		case -6:
			valueStr = _T("Extension Dictionary");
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
			else if((rb->restype >= 390) && (rb->restype < 399))
				valueStr.Format(_T("<Hard Pointer: %8lx>"), rb->resval.rlname[0]);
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
			valueStr = _T("*Unknown*");
			break;
	}
}


resbuf* RgRbList::duplicateResbufNode(resbuf* rb)
{
	resbuf *newNode;
	int dataType;

	newNode = acutNewRb(rb->restype);    // standard out of mem handler??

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
		copyAdsPt(newNode->resval.rpoint, rb->resval.rpoint);
	}
	else if ((dataType == RTENAME) || (dataType == -1) || (dataType == -2) || (dataType == RTPICKS)){
		copyEname(newNode->resval.rlname, rb->resval.rlname);
	}
	else if (dataType == -3)
		;       // no value
	else if (dataType == 1004) {
		newNode->resval.rbinary.buf = static_cast<char*>(malloc(rb->resval.rbinary.clen));
		memcpy(newNode->resval.rbinary.buf, rb->resval.rbinary.buf,
			rb->resval.rbinary.clen);
	}
	else {
		ASSERT(0);    // shouldn't happen
		return NULL;
	}
	return newNode;
}

/******************************************************************
**
**  duplicateResbufChain
**      duplicate the entire chain.
**
**  **jma
**
****************************/

resbuf* RgRbList::duplicateResbufChain(resbuf* rb)
{
	resbuf* newNode;             // tmp dup node
	resbuf* lastNode;            // speed ptr to end of list
	resbuf* duplicate = NULL;    // returned duplicate list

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
	return duplicate;
}

/******************************************************************
**
**  duplicateResbufChain
**      duplicate an range in the chain.
**
**  **jma
**
****************************/

resbuf* RgRbList::duplicateResbufChain(resbuf* startPtr, resbuf* endPtr)
{
	ASSERT(startPtr != NULL);
	ASSERT(endPtr != NULL);

	// safety bail-out
	if ((startPtr == NULL) || (endPtr == NULL))
		return NULL;

	resbuf* newNode;        // tmp dup node
	resbuf* lastNode;        // speed ptr to end of list
	resbuf* duplicate = NULL;    // returned duplicate list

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
	return duplicate;
}

/*********************************************************************
**
**  ptArrayToResbuf:
**      convert an array of 3d points to a resbuf chain
**  of 3d points.  Used to pass to selection set functions.
**
**  **jma
**
******************************************/

resbuf* RgRbList::ptArrayToResbuf(AcGePoint3dArray& apt)
{
	resbuf* ptList = NULL;        // overall list
	resbuf* lastRb = NULL;        // place holder to end of list
	resbuf* rb;

	int len = apt.length();
	for (int i=0;i<len;i++) {
		if ((rb = acutNewRb(RT3DPOINT)) == NULL) {
			acutRelRb(ptList);
			return NULL;
		}
		copyToAdsPt(rb->resval.rpoint, apt[i]);
		if (ptList == NULL) {
			ptList = rb;
			lastRb = rb;
		}
		else {
			lastRb->rbnext = rb;
			lastRb = rb;
		}
	}

	return ptList;
}

/*********************************************************************
**
**  tailOfResbufChain:
**      find the end of the resbuf chain.
**
**  **jma
**
******************************************/

resbuf* RgRbList::tailOfResbufChain(resbuf* const rb)
{
	resbuf* tmp = rb;
	if (tmp != NULL) {
		while (tmp->rbnext != NULL)
			tmp = tmp->rbnext;
	}
	return tmp;
}

/*********************************************************************
**
**  printResbufChain:
**
**  **jma
**
******************************************/

void RgRbList::printResbufChain(resbuf* const rb)
{
	CString dxfCodeStr, valueStr, tmpStr;
	resbuf* tmp = rb;
	while (tmp) {
		dxfToStr(tmp, dxfCodeStr, valueStr);
		tmpStr.Format(_T("\n(%s . %s)"), dxfCodeStr, valueStr);
		acutPrintf(static_cast<LPCTSTR>(tmpStr));
		tmp = tmp->rbnext;
	}
}



