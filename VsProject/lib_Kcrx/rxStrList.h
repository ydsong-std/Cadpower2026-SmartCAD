//----------------------------------------------------------------
//
//  rxStrList.h
// 
//  Author		: Lim seok woo
//  Description : rxLib string list module header file
//
//----------------------------------------------------------------

#ifndef __RX_STRLIST_H_INCLUDED__
#define __RX_STRLIST_H_INCLUDED__

//================================================================
// Class : rxStrList
//----------------------------------------------------------------
//
//
//
//================================================================
class rxStrList : public CStringList {
public:
	rxStrList()			{};
	virtual ~rxStrList()	{};

	virtual POSITION			Insert(const CString& str)	= 0;
	virtual BOOL				GetAtIndex(int index, CString& str) const;
	virtual POSITION			FindNoCase(LPCTSTR searchValue, POSITION startAfter = NULL) const;
};


//================================================================
// Class : rxUnsortedStrList
//----------------------------------------------------------------
//
//
//
//================================================================
class rxUnsortedStrList : public rxStrList {
public:
	rxUnsortedStrList()			{};
	virtual ~rxUnsortedStrList()	{};

	virtual POSITION			Insert(const CString& str) 
	{ return(AddTail(str)); }
};


//================================================================
// Class : rxSortedStrList
//----------------------------------------------------------------
//
//
//
//================================================================
class rxSortedStrList : public rxStrList {
public:
	rxSortedStrList(BOOL caseSensitive = FALSE);
	virtual ~rxSortedStrList()	{};

	virtual POSITION			Insert(const CString& str);

private:
	BOOL						m_caseSensitive;
};


//================================================================
// Class : rxStrListIterator
//----------------------------------------------------------------
//
//
//
//================================================================
class rxStrListIterator {
public:
	rxStrListIterator(const CStringList& strList);
	virtual ~rxStrListIterator()	{};

	virtual void				toFirst()		
	{ m_pos = m_strList.GetHeadPosition(); }	
	virtual void				toLast()		
	{ m_pos = m_strList.GetTailPosition(); }
	
	virtual void				previous()		
	{ m_strList.GetPrev(m_pos); }
	virtual void				next()			
	{ m_strList.GetNext(m_pos); }
	virtual CString				item() const	
	{ return(m_strList.GetAt(m_pos)); }
	virtual BOOL				done() const	
	{ return(m_pos == NULL); }

private:
	POSITION					m_pos;
	const CStringList&			m_strList;

	rxStrListIterator(const rxStrListIterator&);
	rxStrListIterator& operator=(const rxStrListIterator&);
};

inline LPCTSTR
asConstChar(const CString& str)
{
	return(static_cast<LPCTSTR>(str));
}

#endif	// __RX_STRLIST_H_INCLUDED__
