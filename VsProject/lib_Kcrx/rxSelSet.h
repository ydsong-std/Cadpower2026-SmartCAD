//----------------------------------------------------------------
//
//  rxSelSet.h
// 
//  Author		: Lim seok woo
//  Description : rxLib selection-set module header file
//
//----------------------------------------------------------------

#ifndef __RX_SELSET_H_INCLUDED__
#define __RX_SELSET_H_INCLUDED__

//================================================================
// Class : rxSelSet
//----------------------------------------------------------------
//
//
//
//================================================================
class rxSelSet {
public:
	enum SelSetStatus {
		kSelected = 0,
		kNone,
		kCanceled
	};

	rxSelSet();
	virtual ~rxSelSet();

	SelSetStatus				createEmptySet();
	SelSetStatus				userSelect(const resbuf* filter = NULL);
	SelSetStatus				impliedSelect(const resbuf* filter = NULL);
	SelSetStatus				crossingSelect(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const resbuf* filter = NULL);
	SelSetStatus				crossingPolygonSelect(const AcGePoint3dArray& ptArray, const resbuf* filter = NULL);
	SelSetStatus				fenceSelect(const AcGePoint3dArray& ptArray, const resbuf* filter = NULL);
	SelSetStatus				lastSelect(const resbuf* filter = NULL);
	SelSetStatus				pointSelect(const AcGePoint3d& pt1, const resbuf* filter = NULL);
	SelSetStatus				previousSelect(const resbuf* filter = NULL);
	SelSetStatus				windowSelect(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const resbuf* filter = NULL);
	SelSetStatus				windowPolygonSelect(const AcGePoint3dArray& ptArray, const resbuf* filter = NULL);
	SelSetStatus				filterOnlySelect(const resbuf* filter = NULL);

	SelSetStatus				lastStatus() const 
	{ return(m_lastStatus); }

	long						length();
	void						add(ads_name ent);
	void						add(const AcDbObjectId& objId);
	void						remove(ads_name ent);
	void						remove(const AcDbObjectId& objId);
	BOOL						member(ads_name ent);
	BOOL						member(const AcDbObjectId& objId);

	Acad::ErrorStatus			getAt(long index, ads_name ent);
	Acad::ErrorStatus			getAt(long index, AcDbObjectId& objId);
	AcDbEntity*					openAt(long index, AcDb::OpenMode mode = AcDb::kForRead);
	Acad::ErrorStatus			subEntMarkerAt(long index, AcDbObjectId& objId, int& gsMarker);

	void						asArray(AcDbObjectIdArray& objIds);
	void						asAdsName(ads_name ss)	
	{ copyEname(ss, m_ss); }

private:
	ads_name					m_ss;
	SelSetStatus				m_lastStatus;

	BOOL						isInitialized() const;
	void						clear();			
	SelSetStatus				handleResult(short result);	

	//-- by iknow... 2006.5.8 --//
	rxSelSet(const rxSelSet& );
	rxSelSet& operator=(const rxSelSet& );
	//rxSelSet(const& rxSelSet);
	//rxSelSet& operator=(const& rxSelSet);
};


//================================================================
// Class : rxSelSetIterator
//----------------------------------------------------------------
//
//
//
//================================================================
class rxSelSetIterator {
public:
	rxSelSetIterator(rxSelSet& ss);
	virtual ~rxSelSetIterator();

	BOOL						atFirst() const	
	{ return(m_index == 0L); }
	BOOL						atLast() const	
	{ return(m_index == m_endIndex); }
	void						toFirst()		
	{ m_index = 0L; }
	void						toLast()		
	{ m_index = m_endIndex; }
	void						previous()		
	{ m_index--; }
	void						next()			
	{ m_index++; }
	BOOL						done() const;
	void						reset();

	void						objId(AcDbObjectId& objId) const;
	void						ename(ads_name ent) const;
	AcDbEntity*					openEntity(AcDb::OpenMode = AcDb::kForRead) const;
	Acad::ErrorStatus			subEntMarker(AcDbObjectId& objId, int& gsMarker) const;

private:
	rxSelSet&					m_ss;
	long						m_length;
	long						m_index;
	long						m_endIndex;

	//-- by iknow... 2006.5.8 --//
	rxSelSetIterator(const rxSelSetIterator& );
	rxSelSetIterator& operator=(const rxSelSetIterator& );
	//rxSelSetIterator(const& rxSelSetIterator);
	//rxSelSetIterator& operator=(const& rxSelSetIterator);
};

#endif	// __RX_SELSET_H_INCLUDED__
