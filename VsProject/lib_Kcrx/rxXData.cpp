//----------------------------------------------------------------
//
//  rxXData.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib xdata handling module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//================================================================
// Class : rxAppXdata
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxAppXdata::rxAppXdata
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxAppXdata::rxAppXdata(LPCTSTR appName)
:	m_xdata(NULL)
{
	if (rxUtils::symbolExists(AcDbRegAppTableRecord::desc(), appName) == FALSE) {
		int ret = ads_regapp(appName);
		ASSERT(ret == RTNORM);
	}

	m_appNameNode = ads_newrb(1001);
	m_appNameNode->resval.rstring = _tcsdup(appName);
}

//----------------------------------------------------------------
// Function : rxAppXdata::~rxAppXdata
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxAppXdata::~rxAppXdata()
{
	if (m_appNameNode)
		ads_relrb(m_appNameNode);
}

//----------------------------------------------------------------
// Function : rxAppXdata::findItemStart
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
rxAppXdata::findItemStart(int tag)
{
	int nestedLists = 0;
	resbuf* tmp = m_xdata.data();
	while (tmp) {
		if (tmp->restype == 1002) {
			if (!_tcscmp(tmp->resval.rstring, rxAcadString::openBrace))
				nestedLists++;
			else if(!_tcscmp(tmp->resval.rstring, rxAcadString::endBrace))
				nestedLists--;
			tmp = tmp->rbnext;
		}
		else if ((tmp->restype == 1070) && (nestedLists == 0)) {
			if (tmp->resval.rint == tag)
				return(tmp);

			if (tmp->rbnext) {
				tmp = tmp->rbnext;
				if (tmp->restype == 1002)
					;	
				else {		
					if (tmp->rbnext == NULL)
						return(NULL);
					tmp = tmp->rbnext;
				}
			}
			else
				return(NULL);
		}
		else
			tmp = tmp->rbnext;
	}
	return(NULL);
}

//----------------------------------------------------------------
// Function : rxAppXdata::findItemEnd
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
rxAppXdata::findItemEnd(resbuf* startPtr)
{
	int nestedLists = 0;
	resbuf* tmp = startPtr;

	if (tmp->rbnext)
		tmp = tmp->rbnext;

	while (tmp) {
		if (tmp->restype == 1002) {
			if (!_tcscmp(tmp->resval.rstring, rxAcadString::openBrace))
				nestedLists++;
			else if (!_tcscmp(tmp->resval.rstring, rxAcadString::endBrace))
				nestedLists--;
		}
		if (nestedLists == 0) 
			return(tmp);

		tmp = tmp->rbnext;
	}
	return(NULL);
}

//----------------------------------------------------------------
// Function : rxAppXdata::addTagNode
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::addTagNode(int tag)
{
	resbuf* tagNode = ads_newrb(1070);
	tagNode->resval.rint = tag;
	m_xdata.addTail(tagNode);
}

//----------------------------------------------------------------
// Function : rxAppXdata::getGenericReal
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getGenericReal(int tag, double& value, BOOL speakIfMissing, int dxfType)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		if (speakIfMissing)
			missingXdataTagWarning(tag);
		return(FALSE);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != dxfType)) {
			malformedXdataTagError(tag);
			return(FALSE);
		}
		else {
			value = itemPtr->rbnext->resval.rreal;
			return(TRUE);
		}
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::getGenericString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getGenericString(int tag, CString& value, BOOL speakIfMissing, int dxfType)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		if (speakIfMissing)
			missingXdataTagWarning(tag);
		return(FALSE);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != dxfType)) {
			malformedXdataTagError(tag);
			return(FALSE);
		}
		else {
			value = itemPtr->rbnext->resval.rstring;
			return(TRUE);
		}
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::getHandle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getHandle(int tag, AcDbHandle& value, BOOL speakIfMissing)
{
	CString handleStr;
	if (getGenericString(tag, handleStr, speakIfMissing, 1005) == TRUE) {
		value = handleStr;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxAppXdata::getInteger
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getInteger(int tag, int& value, BOOL speakIfMissing)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		if (speakIfMissing)
			missingXdataTagWarning(tag);
		return(FALSE);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != 1070)) {
			malformedXdataTagError(tag);
			return(FALSE);
		}
		else {
			value = itemPtr->rbnext->resval.rint;
			return(TRUE);
		}
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::getLong
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getLong(int tag, long& value, BOOL speakIfMissing)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		if (speakIfMissing)
			missingXdataTagWarning(tag);
		return(FALSE);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != 1071)) {
			malformedXdataTagError(tag);
			return(FALSE);
		}
		else {
			value = itemPtr->rbnext->resval.rlong;
			return(TRUE);
		}
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::getGenericPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getGenericPoint(int tag, AcGePoint3d& value, BOOL speakIfMissing, int dxfType)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		if (speakIfMissing)
			missingXdataTagWarning(tag);
		return(FALSE);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != dxfType)) {
			malformedXdataTagError(tag);
			return(FALSE);
		}
		else {
			value = asPnt3d(itemPtr->rbnext->resval.rpoint);
			return(TRUE);
		}
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::getDirection
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getDirection(int tag, AcGeVector3d& value, BOOL speakIfMissing)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		if (speakIfMissing)
			missingXdataTagWarning(tag);
		return(FALSE);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != 1013)) {
			malformedXdataTagError(tag);
			return(FALSE);
		}
		else {
			value = asVec3d(itemPtr->rbnext->resval.rpoint);
			return(TRUE);
		}
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::setInteger
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setInteger(int tag, int value)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		addTagNode(tag);

		itemPtr = ads_newrb(1070);
		itemPtr->resval.rint = value;
		m_xdata.addTail(itemPtr);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != 1070)) {
			malformedXdataTagError(tag);
			return;
		}
		itemPtr->rbnext->resval.rint = value;
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::setgenericReal
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setGenericReal(int tag, double value, int dxfType)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		addTagNode(tag);

		itemPtr = ads_newrb(dxfType);
		itemPtr->resval.rreal = value;
		m_xdata.addTail(itemPtr);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != dxfType)) {
			malformedXdataTagError(tag);
			return;
		}
		itemPtr->rbnext->resval.rreal = value;
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::setLong
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setLong(int tag, long value)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		addTagNode(tag);

		itemPtr = ads_newrb(1071);
		itemPtr->resval.rlong = value;
		m_xdata.addTail(itemPtr);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != 1071)) {
			malformedXdataTagError(tag);
			return;
		}
		itemPtr->rbnext->resval.rlong = value;
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::getGenericString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setGenericString(int tag, const TCHAR* value, int dxfType)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		addTagNode(tag);

		itemPtr = ads_newrb(dxfType);
		itemPtr->resval.rstring = _tcsdup(value);
		m_xdata.addTail(itemPtr);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != dxfType)) {
			malformedXdataTagError(tag);
			return;
		}

		if (itemPtr->rbnext->resval.rstring)
			free(itemPtr->rbnext->resval.rstring);
		itemPtr->rbnext->resval.rstring = _tcsdup(value);
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::setLayer
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setLayer(int tag, const TCHAR* value)
{
	BOOL isValid = rxUtils::symbolExists(AcDbLayerTableRecord::desc(), value);
	ASSERT(isValid == TRUE);

	if (isValid)
		setGenericString(tag, value, 1003);
	else
		ads_printf(_T("\nERROR: Setting Xdata, layer \"%s\" does not exist."), value);
}

//----------------------------------------------------------------
// Function : rxAppXdata::setHandle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setHandle(int tag, const AcDbHandle& value)
{
	TCHAR handleStr[256];

	value.getIntoAsciiBuffer(handleStr);
	setGenericString(tag, handleStr, 1005);
}

//----------------------------------------------------------------
// Function : rxAppXdata::getGenericPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setGenericPoint(int tag, const AcGePoint3d& value, int dxfType)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		addTagNode(tag);

		itemPtr = ads_newrb(dxfType);
		copyPoint(itemPtr->resval.rpoint, asDblArray(value));
		m_xdata.addTail(itemPtr);
	}
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != dxfType)) {
			malformedXdataTagError(tag);
			return;
		}

		copyPoint(itemPtr->rbnext->resval.rpoint, asDblArray(value));
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::setDirection
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setDirection(int tag, const AcGeVector3d& value)
{
	resbuf* itemPtr;

	if ((itemPtr = findItemStart(tag)) == NULL) {
		addTagNode(tag);

		itemPtr = ads_newrb(1013);
		copyPoint(itemPtr->resval.rpoint, asDblArray(value));
		m_xdata.addTail(itemPtr);
	}		
	else {
		if ((itemPtr->rbnext == NULL) || (itemPtr->rbnext->restype != 1013)) {
			malformedXdataTagError(tag);
			return;
		}

		copyPoint(itemPtr->rbnext->resval.rpoint, asDblArray(value));
	}
}

//----------------------------------------------------------------
// Function : rxAppXdata::detach
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
rxAppXdata::detach(int tag)
{
	resbuf* startPtr = findItemStart(tag);
	if (startPtr == NULL)
		return(NULL);	

	ASSERT(startPtr->rbnext != NULL);
	if (startPtr->rbnext == NULL) {
		malformedXdataTagError(tag);
		return(NULL);
	}

	resbuf* endPtr = findItemEnd(startPtr);
	ASSERT(endPtr != NULL);
	if (endPtr == NULL) {
		malformedXdataTagError(tag);
		return(NULL);
	}

	return(m_xdata.detach(startPtr, endPtr));
}

//----------------------------------------------------------------
// Function : rxAppXdata::remove
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::remove(int tag)
{
	resbuf* rb = detach(tag);
	if (rb != NULL) {
		ads_relrb(rb);
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxAppXdata::isBeginList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::isBeginList(resbuf* rb)
{
	return((rb->restype == 1002) && (!_tcscmp(rb->resval.rstring, rxAcadString::openBrace)));
}

//----------------------------------------------------------------
// Function : rxAppXdata::isEndList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::isEndList(resbuf* rb)
{
	return((rb->restype == 1002) && (!_tcscmp(rb->resval.rstring, rxAcadString::endBrace)));
}

//----------------------------------------------------------------
// Function : rxAppXdata::getList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::getList(int tag, rxXdataList& xdataList)
{
	xdataList.removeAll();

	resbuf* startPtr = findItemStart(tag);
	resbuf* tagPtr = startPtr;	
	if (startPtr == NULL)
		return(FALSE);

	ASSERT(startPtr->rbnext != NULL);
	if (startPtr->rbnext == NULL) {
		malformedXdataTagError(tag);
		return(FALSE);
	}

	startPtr = startPtr->rbnext;
	ASSERT(isBeginList(startPtr));
	if (isBeginList(startPtr) == FALSE) {
		malformedXdataTagError(tag);
		return(FALSE);
	}

	resbuf* endPtr = findItemEnd(tagPtr);
	ASSERT(endPtr != NULL);
	if (endPtr == NULL){
		malformedXdataTagError(tag);
		return(FALSE);
	}
	ASSERT(isEndList(endPtr));
	if (isEndList(endPtr)== FALSE) {
		malformedXdataTagError(tag);
		return(FALSE);
	}

	rxResbufList xdata(duplicateResbufChain(startPtr, endPtr));
	xdata.removeHead();
	xdata.removeTail();
	xdataList.adoptResbufChain(xdata.orphanData());

	return(TRUE);
}

//----------------------------------------------------------------
// Function : rxAppXdata::detachList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdata::detachList(int tag, rxXdataList& xdataList)
{
	resbuf* startPtr = detach(tag);
	if(startPtr == NULL)
		return(FALSE);

	ASSERT(startPtr->rbnext != NULL);
	ASSERT(isBeginList(startPtr->rbnext));
	if ((startPtr->rbnext == NULL) || (isBeginList(startPtr->rbnext) == FALSE)) {
		malformedXdataTagError(tag);
		return(FALSE);
	}
	resbuf* endPtr = tailOfResbufChain(startPtr);

	ASSERT(endPtr != NULL);
	ASSERT(isEndList(endPtr));
	if ((endPtr == NULL) || (isEndList(endPtr) == FALSE)) {
		malformedXdataTagError(tag);
		return(FALSE);
	}

	rxResbufList xdata(startPtr);	
	xdata.removeHead();			
	xdata.removeHead();			
	xdata.removeTail();			
	xdataList.adoptResbufChain(xdata.orphanData());
	return(TRUE);
}

//----------------------------------------------------------------
// Function : rxAppXdata::setList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::setList(int tag, rxXdataList& xdataList)
{
	remove(tag);

	rxResbufList appendList(duplicateResbufChain(xdataList.m_xdata.data()));
	resbuf* newNode;

	newNode = ads_newrb(1002);
	newNode->resval.rstring = _tcsdup(rxAcadString::openBrace);
	appendList.addHead(newNode);

	newNode = ads_newrb(1002);
	newNode->resval.rstring = _tcsdup(rxAcadString::endBrace);
	appendList.addTail(newNode);

	newNode = ads_newrb(1070);
	newNode->resval.rint = tag;
	appendList.addHead(newNode);

	m_xdata.append(appendList);
}

//----------------------------------------------------------------
// Function : rxAppXdata::adoptResbufChain
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::adoptResbufChain(resbuf* xdata)
{
	resbuf* tmp;

	m_xdata.removeAll();

	if (xdata && (xdata->restype == -3)) {
		tmp = xdata;
		xdata = xdata->rbnext;
		tmp->rbnext = NULL;
		ads_relrb(tmp);
	}

	if (xdata && (xdata->restype == 1001)) {
		tmp = xdata;
		xdata = xdata->rbnext;
		tmp->rbnext = NULL;
		ads_relrb(tmp);
	}

	m_xdata.adoptData(xdata);
}

//----------------------------------------------------------------
// Function : rxAppXdata::getXdata
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdata::getXdata(AcDbObject* obj)
{
	ASSERT(obj != NULL);

	m_xdata.removeAll();
	resbuf* xdata = obj->xData(getAppName());
	if (xdata != NULL)
		m_xdata.adoptData(xdata);
}

//----------------------------------------------------------------
// Function : rxAppXdata::setXdata
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxAppXdata::setXdata(AcDbObject* obj)
{
	ASSERT(obj != NULL);
	ASSERT(obj->isWriteEnabled());

	m_appNameNode->rbnext = m_xdata.data();

	Acad::ErrorStatus es = obj->setXData(m_appNameNode);

	m_appNameNode->rbnext = NULL;

	if (es != Acad::eOk) {
		ads_printf(_T("\nERROR: Could not set Xdata on object."));
		rxUtils::errorMsg(es);
	}
	return(es);
}

//----------------------------------------------------------------
// Function : rxAppXdata::allocResbufChain
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf*
rxAppXdata::allocResbufChain()
{
	resbuf* xdata = duplicateResbufChain(m_appNameNode);
	resbuf* xdataContent = duplicateResbufChain(m_xdata.data());

	xdata->rbnext = xdataContent;
	return(xdata);
}

//----------------------------------------------------------------
// Function : rxAppXdata::getAppName
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
const TCHAR*
rxAppXdata::getAppName()const
{
	ASSERT(m_appNameNode != NULL);
	return(m_appNameNode->resval.rstring);
}


//================================================================
// Class : rxXdataList
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxXdataList::rxXdataList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxXdataList::rxXdataList()
{
}

//----------------------------------------------------------------
// Function : rxXdataList::~rxXdataList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxXdataList::~rxXdataList()
{
}

//----------------------------------------------------------------
// Function : rxXdataList::appendInteger
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendInteger(int value)
{
	resbuf* newNode = ads_newrb(1070);
	newNode->resval.rint = value;
	m_xdata.addTail(newNode);
}

//----------------------------------------------------------------
// Function : rxXdataList::appendLong
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendLong(long value)
{
	resbuf* newNode = ads_newrb(1071);
	newNode->resval.rlong = value;
	m_xdata.addTail(newNode);
}

//----------------------------------------------------------------
// Function : rxXdataList::appendGenericReal
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendGenericReal(double value, int dxfType)
{
	resbuf* newNode = ads_newrb(dxfType);
	newNode->resval.rreal = value;
	m_xdata.addTail(newNode);
}

//----------------------------------------------------------------
// Function : rxXdataList::appendString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendString(const TCHAR* value)
{
	resbuf* newNode = ads_newrb(1000);
	newNode->resval.rstring = _tcsdup(value);
	m_xdata.addTail(newNode);
}

//----------------------------------------------------------------
// Function : rxXdataList::appendLayer
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendLayer(const TCHAR* value)
{
	BOOL isValid = rxUtils::symbolExists(AcDbLayerTableRecord::desc(), value);
	ASSERT(isValid == TRUE);

	if (isValid) {
		resbuf* newNode = ads_newrb(1003);
		newNode->resval.rstring = _tcsdup(value);
		m_xdata.addTail(newNode);
	}
	else
		ads_printf(_T("\nERROR: Setting Xdata, layer \"%s\" does not exist."), value);
}

//----------------------------------------------------------------
// Function : rxXdataList::appendHandle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendHandle(const AcDbHandle& value)
{
	TCHAR handleStr[256];

	resbuf* newNode = ads_newrb(1005);
	value.getIntoAsciiBuffer(handleStr);
	newNode->resval.rstring = _tcsdup(handleStr);
	m_xdata.addTail(newNode);
}

//----------------------------------------------------------------
// Function : rxXdataList::appendGenericPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendGenericPoint(const AcGePoint3d& value, int dxfType)
{
	resbuf* newNode = ads_newrb(dxfType);
	copyPoint(newNode->resval.rpoint, asDblArray(value));
	m_xdata.addTail(newNode);
}

//----------------------------------------------------------------
// Function : rxXdataList::appendDirection
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxXdataList::appendDirection(const AcGeVector3d& value)
{
	resbuf* newNode = ads_newrb(1013);
	copyPoint(newNode->resval.rpoint, asDblArray(value));
	m_xdata.addTail(newNode);
}


//================================================================
// Class : rxXdataListIterator
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxXdataListIterator::rxXdataListIterator
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxXdataListIterator::rxXdataListIterator(rxXdataList& xdata)
{
	m_xdata = xdata.m_xdata.data();
	m_curPtr = m_xdata;
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::~rxXdataListIterator
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxXdataListIterator::~rxXdataListIterator()
{
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::getInteger
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::getInteger(int& value)
{
	if (m_curPtr && (m_curPtr->restype == 1070)) {
		value = m_curPtr->resval.rint;
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::getLong
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::getLong(long& value)
{
	if (m_curPtr &&(m_curPtr->restype == 1071)) {
		value = m_curPtr->resval.rlong;
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::getGenericReal
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::getGenericReal(double& value, int dxfType)
{
	if (m_curPtr && (m_curPtr->restype == dxfType)) {
		value = m_curPtr->resval.rreal;
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::getGenericString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::getGenericString(CString& value, int dxfType)
{
	if (m_curPtr && (m_curPtr->restype == dxfType)) {
		value = m_curPtr->resval.rstring;
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::getHandle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::getHandle(AcDbHandle& value)
{
	CString handleStr;
	if (getGenericString(handleStr, 1005)) {
		value = handleStr;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::getGenericPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::getGenericPoint(AcGePoint3d& value, int dxfType)
{
	if (m_curPtr && (m_curPtr->restype == dxfType)) {
		value = asPnt3d(m_curPtr->resval.rpoint);
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::getDirection
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::getDirection(AcGeVector3d& value)
{
	if (m_curPtr && (m_curPtr->restype == 1013)) {
		value = asVec3d(m_curPtr->resval.rpoint);
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setInteger
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setInteger(int value)
{
	if (m_curPtr && (m_curPtr->restype == 1070)) {
		m_curPtr->resval.rint = value;
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setLong
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setLong(long value)
{
	if (m_curPtr && (m_curPtr->restype == 1071)) {
		m_curPtr->resval.rlong = value;
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setGenericReal
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setGenericReal(double value, int dxfType)
{
	if (m_curPtr && (m_curPtr->restype == dxfType)) {
		m_curPtr->resval.rreal = value;
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setGenericString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setGenericString(const TCHAR* value, int dxfType)
{
	if (m_curPtr && (m_curPtr->restype == dxfType)) {
		if (m_curPtr->resval.rstring)
			free(m_curPtr->resval.rstring);
		m_curPtr->resval.rstring = _tcsdup(value);
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setLayer
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setLayer(const TCHAR* value)
{
	BOOL isValid = rxUtils::symbolExists(AcDbLayerTableRecord::desc(), value);
	ASSERT(isValid == TRUE);

	if (isValid)
		return(setGenericString(value, 1003));

	else {
		ads_printf(_T("\nERROR: Setting Xdata, layer \"%s\" does not exist."), value);
		return(FALSE);
	}
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setHandle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setHandle(const AcDbHandle& value)
{
	TCHAR handleStr[256];
	value.getIntoAsciiBuffer(handleStr);
	return(setGenericString(handleStr, 1005));
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setGenericPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setGenericPoint(const AcGePoint3d& value, int dxfType)
{
	if (m_curPtr && (m_curPtr->restype == dxfType)) {
		copyPoint(m_curPtr->resval.rpoint, asDblArray(value));
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxXdataListIterator::setDirection
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxXdataListIterator::setDirection(const AcGeVector3d& value)
{
	if (m_curPtr && (m_curPtr->restype == 1013)) {
		copyPoint(m_curPtr->resval.rpoint, asDblArray(value));
		m_curPtr = m_curPtr->rbnext;
		return(TRUE);
	}
	else
		return(FALSE);
}


//================================================================
// Class : rxAppXdataList
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxAppXdataList::rxAppXdataList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxAppXdataList::rxAppXdataList(AcDbObject* const obj)
:	m_obj(obj), m_xdataStart(NULL)
{
	ASSERT(obj != NULL);

	divideApps(obj->xData());
}

//----------------------------------------------------------------
// Function : rxAppXdataList::~rxAppXdataList
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxAppXdataList::~rxAppXdataList()
{
	if (m_xdataStart != NULL)
		ads_relrb(m_xdataStart);

	removeAndDestroy();
}

//----------------------------------------------------------------
// Function : rxAppXdataList::contains
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxAppXdataList::contains(LPCTSTR appName) const
{
	if (find(appName) == NULL)
		return(FALSE);
	else
		return(TRUE);
}

//----------------------------------------------------------------
// Function : rxAppXdataList::find
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
POSITION
rxAppXdataList::find(LPCTSTR appName) const
{
	rxAppXdata* app;
	POSITION pos = m_list.GetHeadPosition();
	while (pos != NULL) {
		//app = static_cast<rxAppXdata*>(m_list.GetAt(pos));
		app = (rxAppXdata*)(m_list.GetAt(pos)); // for VC++ 7.0 - modified by lado
		if (!_tcsicmp(appName, app->getAppName()))
			return(pos);
		m_list.GetNext(pos);
	}
	return(NULL);
}

//----------------------------------------------------------------
// Function : rxAppXdataList::removeAndDestroy
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdataList::removeAndDestroy(LPCTSTR appName)
{
	POSITION pos = find(appName);
	if (pos != NULL) {
		rxAppXdata* target = static_cast<rxAppXdata*>(m_list.GetAt(pos));
		delete target;
		m_list.RemoveAt(pos);
	}
}

//----------------------------------------------------------------
// Function : rxAppXdataList::removeAndDestroy
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdataList::removeAndDestroy()
{
	POSITION pos = m_list.GetHeadPosition();
	while (pos != NULL) {
		rxAppXdata* target = static_cast<rxAppXdata*>(m_list.GetNext(pos));
		delete target;
	}
	m_list.RemoveAll();
}

//----------------------------------------------------------------
// Function : rxAppXdataList::divideApps
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxAppXdataList::divideApps(resbuf* xdata)
{
	rxAppXdata* newApp;

	resbuf* lagPtr = NULL;
	resbuf* appPtr = NULL;
	resbuf* tmp = xdata;
	while (tmp) {
		if (tmp->restype == -3) {
			m_xdataStart = tmp;
			tmp = tmp->rbnext;
			lagPtr = tmp;
			m_xdataStart->rbnext = NULL;
		}
		else if (tmp->restype == 1001) {
			if (appPtr != NULL) {		
				lagPtr->rbnext = NULL;	
				newApp = new rxAppXdata(appPtr->resval.rstring);
				newApp->adoptResbufChain(appPtr);
				append(newApp);
			}
			appPtr = tmp;
			lagPtr = tmp;
			tmp = tmp->rbnext;
		}
		else if (tmp->rbnext == NULL) {
			if (appPtr != NULL) {	
				newApp = new rxAppXdata(appPtr->resval.rstring);
				newApp->adoptResbufChain(appPtr);
				append(newApp);
			}
			tmp = NULL;
		}
		else {
			lagPtr = tmp;
			tmp = tmp->rbnext;
		}
	}
}

#if 0
//----------------------------------------------------------------
// Function : rxAppXdataList::glueApps
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
resbuf* xdata
rxAppXdataList::glueApps()
{
	resbuf* xdata = NULL;
	resbuf* appXdata = NULL;
	resbuf* tmpXdata = NULL;
	resbuf* endOfXdata;

	rxAppXdataListIterator iter(m_xdata);
	for (; !iter.done(); iter.next()) {
		appXdata = iter.item()->data();
		endOfXdata = tailOfResbufChain(appXdata);
		if (tmpXdata != NULL)
			tmpXdata->rbnext = appXdata;
		tmpXdata = endOfXdata;
	}
	return(xdata);
}
#endif


//================================================================
// Class : rxAppXdataListIterator
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxAppXdataListIterator::rxAppXdataListIterator
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxAppXdataListIterator::rxAppXdataListIterator(const rxAppXdataList& list)
:	m_xdataList(list)
{
	m_pos = m_xdataList.m_list.GetHeadPosition();
}


//----------------------------------------------------------------
// Function : malformedXdataTagError
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
malformedXdataTagError(int tag)
{
	CString str;
	str.Format(_T("ERROR: Xdata tag %d value is missing or has incorrect type."), tag);
	rxUtils::stopAlertBox(str);
}

//----------------------------------------------------------------
// Function : missingXdataTagWarning
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
missingXdataTagWarning(int tag)
{
	ads_printf(_T("\nWARNING: Xdata tag %d is missing."), tag);
}
