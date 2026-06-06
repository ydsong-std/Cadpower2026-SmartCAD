//----------------------------------------------------------------
//
//  rxXData.h
// 
//  Author		: Lim seok woo
//  Description : rxLib xdata handling module header file
//
//----------------------------------------------------------------

#ifndef __RX_XDATA_H_INCLUDED__
#define __RX_XDATA_H_INCLUDED__

class rxXdataList;

//================================================================
// Class : rxAppXdata
//----------------------------------------------------------------
//
//
//
//================================================================
class rxAppXdata {
public:
	rxAppXdata(LPCTSTR appname);
	virtual	~rxAppXdata();

	BOOL					getInteger(int tag, int& value, BOOL speakIfMissing = TRUE);
	BOOL					getLong(int tag, long& value, BOOL speakIfMissing = TRUE);
	BOOL					getReal(int tag, double& value, BOOL speakIfMissing = TRUE);
	BOOL					getDistance(int tag, double& value, BOOL speakIfMissing = TRUE);
	BOOL					getScale(int tag, double& value, BOOL speakIfMissing = TRUE);
	BOOL					getString(int tag, CString& value, BOOL speakIfMissing = TRUE);
	BOOL					getLayer(int tag, CString& value, BOOL speakIfMissing = TRUE);
	BOOL					getHandle(int tag, AcDbHandle& value, BOOL speakIfMissing = TRUE);
	BOOL					getPoint(int tag, AcGePoint3d& value, BOOL speakIfMissing = TRUE);
	BOOL					getPosition(int tag, AcGePoint3d& value, BOOL speakIfMissing = TRUE);
	BOOL					getDisplacement(int tag, AcGePoint3d& value, BOOL speakIfMissing = TRUE);
	BOOL					getDirection(int tag, AcGeVector3d& value, BOOL speakIfMissing = TRUE);

	void					setInteger(int tag, int value);
	void					setLong(int tag, long value);
	void					setReal(int tag, double value);
	void					setDistance(int tag, double value);
	void					setScale(int tag, double value);
	void					setString(int tag, LPCTSTR value);
	void					setLayer(int tag, LPCTSTR value);
	void					setHandle(int tag, const AcDbHandle& value);
	void					setPoint(int tag, const AcGePoint3d& value);
	void					setPosition(int tag, const AcGePoint3d& value);
	void					setDisplacement(int tag, const AcGePoint3d& value);
	void					setDirection(int tag, const AcGeVector3d& value);

	BOOL					remove(int tag);

	BOOL					detachList(int tag, rxXdataList& xdataList);
	BOOL					getList(int tag, rxXdataList& xdataList);
	void					setList(int tag, rxXdataList& xdataList);

	void					adoptResbufChain(resbuf* xdata);

	void					getXdata(AcDbObject* obj);
	Acad::ErrorStatus		setXdata(AcDbObject* obj);

	resbuf*					allocResbufChain();
	LPCTSTR					getAppName() const;
	BOOL					isEmpty()	
	{ return(m_xdata.isEmpty()); }

private:
	rxResbufList			m_xdata;
	resbuf*					m_appNameNode;

	BOOL					getGenericReal(int tag, double& value, BOOL speakIfMissing, int dxfType);
	BOOL					getGenericString(int tag, CString&, BOOL speakIfMissing, int dxfType);
	BOOL					getGenericPoint(int tag, AcGePoint3d& pt, BOOL speakIfMissing, int dxfType);

	void					setGenericReal(int tag, double value, int dxfType);
	void					setGenericString(int tag, LPCTSTR value, int dxfType);
	void					setGenericPoint(int tag, const AcGePoint3d& value, int dxfType);

	resbuf*					findItemStart(int tag);			// find an existing tag
	resbuf*					findItemEnd(resbuf* startPtr);	// find an existing tag's last value node
	resbuf*					detach(int tag);				// remove from list, but don't delete
	void					addTagNode(int tag);			// add new tag specifier resbuf
	BOOL					isBeginList(resbuf* rb);		// is "{"
	BOOL					isEndList(resbuf* rb);			// is "}"

	//-- by iknow... 2006.5.8 --//
	rxAppXdata(const rxAppXdata& );
	rxAppXdata& operator=(const rxAppXdata& );
	//rxAppXdata(const& rxAppXdata);
	//rxAppXdata& operator=(const& rxAppXdata);
};

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getReal(int tag, double& value, BOOL speakIfMissing)
{
	return(getGenericReal(tag, value, speakIfMissing, 1040));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getDistance(int tag, double& value, BOOL speakIfMissing)
{
	return(getGenericReal(tag, value, speakIfMissing, 1041));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getScale(int tag, double& value, BOOL speakIfMissing)
{
	return(getGenericReal(tag, value, speakIfMissing, 1042));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getString(int tag, CString& value, BOOL speakIfMissing)
{
	return(getGenericString(tag, value, speakIfMissing, 1000));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getLayer(int tag, CString& value, BOOL speakIfMissing)
{
	return(getGenericString(tag, value, speakIfMissing, 1003));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getPoint(int tag, AcGePoint3d& value, BOOL speakIfMissing)
{
	return(getGenericPoint(tag, value, speakIfMissing, 1010));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getPosition(int tag, AcGePoint3d& value, BOOL speakIfMissing)
{
	return(getGenericPoint(tag, value, speakIfMissing, 1011));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdata::getDisplacement(int tag, AcGePoint3d& value, BOOL speakIfMissing)
{
	return(getGenericPoint(tag, value, speakIfMissing, 1012));
}

////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdata::setReal(int tag, double value)
{
	setGenericReal(tag, value, 1040);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdata::setDistance(int tag, double value)
{
	setGenericReal(tag, value, 1041);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdata::setScale(int tag, double value)
{
	setGenericReal(tag, value, 1042);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdata::setString(int tag, LPCTSTR value)
{
	setGenericString(tag, value, 1000);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdata::setPoint(int tag, const AcGePoint3d& value)
{
	setGenericPoint(tag, value, 1010);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdata::setPosition(int tag, const AcGePoint3d& value)
{
	setGenericPoint(tag, value, 1011);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdata::setDisplacement(int tag, const AcGePoint3d& value)
{
	setGenericPoint(tag, value, 1012);
}



////////////////////////////////////////////////////////////////////////////

//================================================================
// Class : rxXdataList
//----------------------------------------------------------------
//
//
//
//================================================================
class rxXdataList {
	friend class rxAppXdata;
	friend class rxXdataListIterator;

public:
	rxXdataList();
	virtual ~rxXdataList();

	void					appendInteger(int value);
	void					appendLong(long value);
	void					appendReal(double value);
	void					appendDistance(double value);
	void					appendScale(double value);
	void					appendString(LPCTSTR value);
	void					appendLayer(LPCTSTR value);
	void					appendHandle(const AcDbHandle& value);
	void					appendPoint(const AcGePoint3d& value);
	void					appendPosition(const AcGePoint3d& value);
	void					appendDisplacement(const AcGePoint3d& value);
	void					appendDirection(const AcGeVector3d& value);

	void					removeAll()	
	{ m_xdata.removeAll(); }

	void					adoptResbufChain(resbuf* xdata)	
	{ m_xdata.adoptData(xdata); }
	resbuf*					orphanResbufChain()				
	{ return(m_xdata.orphanData()); }

private:
	rxResbufList			m_xdata;

	void					appendGenericReal(double value, int dxfType);
	void					appendGenericString(LPCTSTR value, int dxfType);
	void					appendGenericPoint(const AcGePoint3d& value, int dxfType);

	//-- by iknow... 2006.5.8 --//
	rxXdataList(const rxXdataList& );
	rxXdataList& operator=(const rxXdataList& );
	//rxXdataList(const& rxXdataList);
	//rxXdataList& operator=(const& rxXdataList);
};

////////////////////////////////////////////////////////////////////////////
inline void
rxXdataList::appendReal(double value)
{
	appendGenericReal(value, 1040);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxXdataList::appendDistance(double value)
{
	appendGenericReal(value, 1041);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxXdataList::appendScale(double value)
{
	appendGenericReal(value, 1042);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxXdataList::appendPoint(const AcGePoint3d& value)
{
	appendGenericPoint(value, 1010);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxXdataList::appendPosition(const AcGePoint3d& value)
{
	appendGenericPoint(value, 1011);
}

////////////////////////////////////////////////////////////////////////////
inline void
rxXdataList::appendDisplacement(const AcGePoint3d& value)
{
	appendGenericPoint(value, 1012);
}


////////////////////////////////////////////////////////////////////////////

//================================================================
// Class : rxXdataListIterator
//----------------------------------------------------------------
//
//
//
//================================================================
class rxXdataListIterator {
public:
	rxXdataListIterator(rxXdataList& xdata);
	virtual ~rxXdataListIterator();

	void					start()	
	{ m_curPtr = m_xdata; }
		
	BOOL					getInteger(int& value);
	BOOL					getLong(long& value);
	BOOL					getReal(double& value);
	BOOL					getDistance(double& value);
	BOOL					getScale(double& value);
	BOOL					getString(CString& value);
	BOOL					getLayer(CString& value);
	BOOL					getHandle(AcDbHandle& value);
	BOOL					getPoint(AcGePoint3d& value);
	BOOL					getPosition(AcGePoint3d& value);
	BOOL					getDisplacement(AcGePoint3d& value);
	BOOL					getDirection(AcGeVector3d& value);

	BOOL					setInteger(int value);
	BOOL					setLong(long value);
	BOOL					setReal(double value);
	BOOL					setDistance(double value);
	BOOL					setScale(double value);
	BOOL					setString(LPCTSTR value);
	BOOL					setLayer(LPCTSTR value);
	BOOL					setHandle(const AcDbHandle& value);
	BOOL					setPoint(const AcGePoint3d& value);
	BOOL					setPosition(const AcGePoint3d& value);
	BOOL					setDisplacement(const AcGePoint3d& value);
	BOOL					setDirection(const AcGeVector3d& value);

private:
	resbuf*					m_xdata;
	resbuf*					m_curPtr;

	BOOL					getGenericReal(double& value, int dxfType);
	BOOL					getGenericString(CString&, int dxfType);
	BOOL					getGenericPoint(AcGePoint3d& value, int dxfType);

	BOOL					setGenericReal(double value, int dxfType);
	BOOL					setGenericString(LPCTSTR value, int dxfType);
	BOOL					setGenericPoint(const AcGePoint3d& value, int dxfType);

	//-- by iknow... 2006.5.8 --//
	rxXdataListIterator(const rxXdataListIterator& );
	rxXdataListIterator& operator=(const rxXdataListIterator& );
	//rxXdataListIterator(const& rxXdataListIterator);
	//rxXdataListIterator& operator=(const& rxXdataListIterator);
};

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getReal(double& value)
{
	return(getGenericReal(value, 1040));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getDistance(double& value)
{
	return(getGenericReal(value, 1041));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getScale(double& value)
{
	return(getGenericReal(value, 1042));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getString(CString& value)
{
	return(getGenericString(value, 1000));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getLayer(CString& value)
{
	return(getGenericString(value, 1003));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getPoint(AcGePoint3d& value)
{
	return(getGenericPoint(value, 1010));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getPosition(AcGePoint3d& value)
{
	return(getGenericPoint(value, 1011));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::getDisplacement(AcGePoint3d& value)
{
	return(getGenericPoint(value, 1012));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::setReal(double value)
{
	return(setGenericReal(value, 1040));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::setDistance(double value)
{
	return(setGenericReal(value, 1041));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::setScale(double value)
{
	return(setGenericReal(value, 1042));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::setString(const TCHAR* value)
{
	return(setGenericString(value, 1000));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::setPoint(const AcGePoint3d& value)
{
	return(setGenericPoint(value, 1010));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::setPosition(const AcGePoint3d& value)
{
	return(setGenericPoint(value, 1011));
}

////////////////////////////////////////////////////////////////////////////
inline BOOL
rxXdataListIterator::setDisplacement(const AcGePoint3d& value)
{
	return(setGenericPoint(value, 1012));
}


////////////////////////////////////////////////////////////////////////////

//================================================================
// Class : rxAppXdataList
//----------------------------------------------------------------
//
//
//
//================================================================
class rxAppXdataList {

	friend class rxAppXdataListIterator;

public:
	rxAppXdataList(AcDbObject* const obj);
	virtual ~rxAppXdataList();

	void					append(rxAppXdata* newApp);
	void					prepend(rxAppXdata* newApp);
	BOOL					contains(LPCTSTR appName) const;
	int						entries() const;
	BOOL					isEmpty() const;
	rxAppXdata*			at(int index);
	void					removeAndDestroy();
	void					removeAndDestroy(LPCTSTR appName);
	CPtrList&				getMfcList()				
	{ return(m_list); }

private:
	CPtrList				m_list;
	AcDbObject*				m_obj;
	resbuf*					m_xdataStart;	
		
	void					divideApps(resbuf* xdata);
	POSITION				find(LPCTSTR appName) const;

};

////////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdataList::append(rxAppXdata* newApp)
{
	m_list.AddTail(newApp);
}

////////////////////////////////////////////////////////////////////////////////
inline void
rxAppXdataList::prepend(rxAppXdata* newApp)
{
	m_list.AddHead(newApp);
}

////////////////////////////////////////////////////////////////////////////////
inline int
rxAppXdataList::entries() const
{
	return(m_list.GetCount());
}

////////////////////////////////////////////////////////////////////////////////
inline BOOL
rxAppXdataList::isEmpty() const
{
	return(m_list.IsEmpty());
}

////////////////////////////////////////////////////////////////////////////////
inline rxAppXdata*
rxAppXdataList::at(int index)
{
	POSITION pos = m_list.FindIndex(index);
	return(static_cast<rxAppXdata*>(m_list.GetAt(pos)));
}


////////////////////////////////////////////////////////////////////////////////

//================================================================
// Class : rxAppXdataListIterator
//----------------------------------------------------------------
//
//
//
//================================================================
class rxAppXdataListIterator {
public:
	rxAppXdataListIterator(const rxAppXdataList& list);
	virtual ~rxAppXdataListIterator() {};

	virtual void			toFirst()	
	{ m_pos = m_xdataList.m_list.GetHeadPosition(); }
	virtual void			toLast()	
	{ m_pos = m_xdataList.m_list.GetTailPosition(); }
	virtual void			previous()	
	{ m_xdataList.m_list.GetPrev(m_pos); }
	virtual void			next()		
	{ m_xdataList.m_list.GetNext(m_pos); }
	virtual rxAppXdata*	item() const	
	//{ return(static_cast<rxAppXdata*>(m_xdataList.m_list.GetAt(m_pos))); }
	{ return((rxAppXdata*)(m_xdataList.m_list.GetAt(m_pos))); } // for VC++ 7.0 - modified by lado
	virtual BOOL			done() const	
	{ return(m_pos == NULL); }

private:
	POSITION				m_pos;
	const rxAppXdataList&	m_xdataList;

	//-- by iknow... 2006.5.8 --//
	rxAppXdataListIterator(const rxAppXdataListIterator& );
	rxAppXdataListIterator& operator=(const rxAppXdataListIterator& );
	//rxAppXdataListIterator(const& rxAppXdataListIterator);
	//rxAppXdataListIterator& operator=(const& rxAppXdataListIterator);
};

void	malformedXdataTagError(int tag);
void	missingXdataTagWarning(int tag);

#endif	// __RX_XDATA_H_INCLUDED__
