//----------------------------------------------------------------
//
//  rxSelSet.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib selection-set module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//================================================================
// Class : rxSelSet
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxSelSet::rxSelSet
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::rxSelSet()
{
	m_ss[0] = 0L;
	m_ss[1] = 0L;

	m_lastStatus = kCanceled;
}

//----------------------------------------------------------------
// Function : rxSelSet::~rxSelSet
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::~rxSelSet()
{
	clear();
}

//----------------------------------------------------------------
// Function : rxSelSet::isInitialized
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxSelSet::isInitialized() const
{
	if ((m_ss[0] == 0L) && (m_ss[1] == 0L))
		return(FALSE);
	else
		return(TRUE);
}

//----------------------------------------------------------------
// Function : rxSelSet::clear
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSet::clear()
{
	if (isInitialized()) {
		ads_ssfree(m_ss);
		m_ss[0] = m_ss[1] = 0L;
	}
}

//----------------------------------------------------------------
// Function : rxSelSet::createEmptySet
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::createEmptySet()
{
	clear();

	short result = ads_ssadd(NULL, NULL, m_ss);
	ASSERT(result == RTNORM);

	if (result == RTNORM)
		m_lastStatus = rxSelSet::kSelected;
	else
		m_lastStatus = rxSelSet::kCanceled;

	return(m_lastStatus);
}

//----------------------------------------------------------------
// Function : rxSelSet::handleResult
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::handleResult(short result)
{
	if (result == RTNORM)
		m_lastStatus = rxSelSet::kSelected;
	else if (result == RTCAN)
		m_lastStatus = rxSelSet::kCanceled;
	else {		// doesn't return RTNONE
		createEmptySet();
		m_lastStatus = rxSelSet::kNone;
	}
	return(m_lastStatus);
}

//----------------------------------------------------------------
// Function : rxSelSet::userSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::userSelect(const resbuf* filter)
{
	clear();

	short result = ads_ssget(NULL, NULL, NULL, filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::impliedSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::impliedSelect(const resbuf* filter)
{
	clear();

	short result = ads_ssget(_T("_I"), NULL, NULL, filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::crossingSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::crossingSelect(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const resbuf* filter)
{
	clear();

	short result = ads_ssget(_T("_C"), asDblArray(pt1), asDblArray(pt2), filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::crossingPolygonSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::crossingPolygonSelect(const AcGePoint3dArray& ptArray, const resbuf* filter)
{
	clear();

	resbuf* ptList = ptArrayToResbuf(ptArray);
	if (ptList == NULL) {
		m_lastStatus = rxSelSet::kCanceled;
		return(m_lastStatus);
	}

	short result = ads_ssget(_T("_CP"), ptList, NULL, filter, m_ss);
	ads_relrb(ptList);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::fenceSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::fenceSelect(const AcGePoint3dArray& ptArray, const resbuf* filter)
{
	clear();

	resbuf* ptList = ptArrayToResbuf(ptArray);
	if (ptList == NULL) {
		m_lastStatus = rxSelSet::kCanceled;
		return(m_lastStatus);
	}

	short result = ads_ssget(_T("_F"), ptList, NULL, filter, m_ss);
	ads_relrb(ptList);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::lastSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::lastSelect(const resbuf* filter)
{
	clear();

	short result = ads_ssget(_T("_L"), NULL, NULL, filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::pointSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::pointSelect(const AcGePoint3d& pt1, const resbuf* filter)
{
	clear();

	short result = ads_ssget(NULL, asDblArray(pt1), NULL, filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::previousSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::previousSelect(const resbuf* filter)
{
	clear();

	short result = ads_ssget(_T("_P"), NULL, NULL, filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::windowSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::windowSelect(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const resbuf* filter)
{
	clear();

	short result = ads_ssget(_T("_W"), asDblArray(pt1), asDblArray(pt2), filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::windowPolygonSelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::windowPolygonSelect(const AcGePoint3dArray& ptArray, const resbuf* filter)
{
	clear();

	resbuf* ptList = ptArrayToResbuf(ptArray);
	if (ptList == NULL) {
		m_lastStatus = rxSelSet::kCanceled;
		return(m_lastStatus);
	}

	short result = ads_ssget(_T("_WP"), ptList, NULL, filter, m_ss);
	ads_relrb(ptList);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::filterOnlySelect
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSet::SelSetStatus
rxSelSet::filterOnlySelect(const resbuf* filter)
{
	clear();

	short result = ads_ssget(_T("_X"), NULL, NULL, filter, m_ss);
	return(handleResult(result));
}

//----------------------------------------------------------------
// Function : rxSelSet::length
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
long
rxSelSet::length()
{
	ASSERT(isInitialized());

	Adesk::Int32 sslen;
	if (ads_sslength(m_ss, &sslen) != RTNORM) {
		ads_printf(_T("\nERROR: Invalid selection set!"));
		return(0L);
	}
	else
		return(sslen);
}

//----------------------------------------------------------------
// Function : rxSelSet::add
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSet::add(ads_name ent)
{
	ASSERT(isInitialized());
	ads_ssadd(ent, m_ss, m_ss);
}

//----------------------------------------------------------------
// Function : rxSelSet::add
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSet::add(const AcDbObjectId& objId)
{
	ads_name ent;
	if (rxUtils::objIdToEname(objId, ent) == Acad::eOk)
		add(ent);
}

//----------------------------------------------------------------
// Function : rxSelSet::remove
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSet::remove(ads_name ent)
{
	ASSERT(isInitialized());
	ads_ssdel(ent, m_ss);
}

//----------------------------------------------------------------
// Function : rxSelSet::remove
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSet::remove(const AcDbObjectId& objId)
{
	ads_name ent;
	if (rxUtils::objIdToEname(objId, ent) == Acad::eOk)
		remove(ent);
}

//----------------------------------------------------------------
// Function : rxSelSet::member
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxSelSet::member(ads_name ent)
{
	ASSERT(isInitialized());

	if (ads_ssmemb(ent, m_ss) == RTNORM)
		return(TRUE);
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxSelSet::member
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxSelSet::member(const AcDbObjectId& objId)
{
	ads_name ent;
	if (rxUtils::objIdToEname(objId, ent) == Acad::eOk)
		return(member(ent));
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxSelSet::getAt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxSelSet::getAt(long index, ads_name ent)
{
	ASSERT(isInitialized());
	int ret = ads_ssname(m_ss, index, ent);
	ASSERT(ret == RTNORM);

	if (ret == RTNORM)
		return(Acad::eOk);
	else
		return(Acad::eInvalidInput);
}

//----------------------------------------------------------------
// Function : rxSelSet::getAt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxSelSet::getAt(long index, AcDbObjectId& objId)
{
	ads_name ent;

	if (getAt(index, ent) != Acad::eOk)
		return(Acad::eInvalidInput);

	return(rxUtils::enameToObjId(ent, objId));
}

//----------------------------------------------------------------
// Function : rxSelSet::openAt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbEntity*
rxSelSet::openAt(long index, AcDb::OpenMode mode)
{
	ads_name ent;

	if (getAt(index, ent) != Acad::eOk)
		return(NULL);

	return(rxUtils::openAcDbEntity(ent, mode));
}

//----------------------------------------------------------------
// Function : rxSelSet::subEntMarkerAt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxSelSet::subEntMarkerAt(long index, AcDbObjectId& objId, int& gsMarker)
{
	resbuf* rb;

	if (ads_ssnamex(&rb, m_ss, index) != RTNORM)
		return(Acad::eInvalidInput);

	int i = 1;
	resbuf* tmp = rb;
	while (tmp &&(i < 3)) {
		i++;
		tmp = tmp->rbnext;
	}

	ASSERT((tmp != NULL) && (i == 3));
	if (tmp == NULL)
		return(Acad::eInvalidInput);

	if (rxUtils::enameToObjId(tmp->resval.rlname, objId) != Acad::eOk) {
		ads_relrb(rb);
		return(Acad::eInvalidInput);
	}

	tmp = tmp->rbnext;
	ASSERT(tmp != NULL);
	if (tmp == NULL) {
		ads_relrb(rb);
		return(Acad::eInvalidInput);
	}

	gsMarker = tmp->resval.rint;
	ads_relrb(rb);
	return(Acad::eOk);
}

//----------------------------------------------------------------
// Function : rxSelSet::asArray
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSet::asArray(AcDbObjectIdArray& objIds)
{
	ASSERT(isInitialized());
	long len = length();
	int ret;
	AcDbObjectId objId;
	ads_name ent;

	for (long i=0L; i<len; i++) {
		ret = ads_ssname(m_ss, i, ent);
		ASSERT(ret == RTNORM);
		if (rxUtils::enameToObjId(ent, objId) == Acad::eOk)
			objIds.append(objId);
	}
}


//================================================================
// Class : rxSelSetIterator
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxSelSetIterator::rxSelSetIterator
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSetIterator::rxSelSetIterator(rxSelSet& ss)
:	m_ss(ss)
{
	reset();
}

//----------------------------------------------------------------
// Function : rxSelSetIterator::~rxSelSetIterator
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxSelSetIterator::~rxSelSetIterator()
{
}

//----------------------------------------------------------------
// Function : rxSelSetIterator::done
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxSelSetIterator::done() const
{
	if (m_length == 0L)
		return(TRUE);

	if ((m_index < 0L) ||(m_index > m_endIndex))
		return(TRUE);
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxSelSetIterator::reset
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSetIterator::reset()
{
	m_index = 0L;
	m_length = m_ss.length();
	if (m_length == 0L)
		m_endIndex = 0;
	else
		m_endIndex = m_length - 1L;
}

//----------------------------------------------------------------
// Function : rxSelSetIterator::objId
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSetIterator::objId(AcDbObjectId& objId) const
{
	ASSERT((m_index >= 0) && (m_index <= m_endIndex));
	m_ss.getAt(m_index, objId);
}

//----------------------------------------------------------------
// Function : rxSelSetIterator::ename
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxSelSetIterator::ename(ads_name ent) const
{
	ASSERT((m_index >= 0) && (m_index <= m_endIndex));
	m_ss.getAt(m_index, ent);
}

//----------------------------------------------------------------
// Function : rxSelSetIterator::openEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbEntity*
rxSelSetIterator::openEntity(AcDb::OpenMode mode) const
{
	ASSERT((m_index >= 0) && (m_index <= m_endIndex));
	return(m_ss.openAt(m_index, mode));
}

//----------------------------------------------------------------
// Function : rxSelSetIterator::subEntMarker
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxSelSetIterator::subEntMarker(AcDbObjectId& objId, int& gsMarker) const
{
	ASSERT((m_index >= 0) && (m_index <= m_endIndex));
	return(m_ss.subEntMarkerAt(m_index, objId, gsMarker));
}
