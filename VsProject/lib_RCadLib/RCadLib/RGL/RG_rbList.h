#ifndef __UCRBLIST_H__
#define __UCRBLIST_H__


#include <aced.h>
#include <adslib.h>
#include <dbents.h>
#include <dbsymtb.h>
#include <rxmfcapi.h>
#include "dbpl.h"
#include "dbspline.h"

#include "acutmem.h"

////////////////////////////////////////////////////////////////////////
/// CLASS UcRbList

class RgRbList {

public:
	RgRbList();
	RgRbList(resbuf* adoptedList);		// adopts resbuf chain
	RgRbList(const RgRbList&);			// copy constructor (does deep clone)
	virtual		~RgRbList();

	// assignment
	RgRbList&        operator=(const RgRbList& list);    // assign a copy

	// operations on an UcRbList
	int			length();
	bool        isEmpty()    { return m_head == NULL; }

	void        addHead(resbuf* newNode);
	void        addTail(resbuf* newNode);
	void        append(RgRbList& appendList);    // destructive to appended list

	resbuf*		detach(resbuf* nodeToDel);    // detach but don't delete
	resbuf*     detach(resbuf* startNode, resbuf* endNode);
	resbuf*     detachHead()    { return detach(m_head); }
	resbuf*     detachTail()    { return detach(m_tail); }

	void        remove(resbuf* nodeToDel);    // detach and delete
	void        removeHead()    { remove(m_head); }
	void        removeTail()    { remove(m_tail); }
	void        removeAll();

	// direct operations on resbuf chain, use only if absolutely necessary
	// these are considered "semi-private"
	void        adoptData(resbuf* adoptedList);	// object takes resposiblity for resbuf*
	resbuf*     orphanData();                   // object gives up responsibility for resbuf*
	resbuf*     data() { return m_head; }       // return pointer to data to pass to ADS

private:
	resbuf*		m_head;        // head of resbuf chain
	resbuf*     m_tail;        // tail of resbuf chain

	bool        addToEmptyList(resbuf* newElement);    // helper function

public:
	static resbuf*	 ptArrayToResbuf(AcGePoint3dArray& apt);
	static int		 dxfCodeToDataType(int resType);
	static void		 dxfToStr(const resbuf* rb, CString& dxfCodeStr, CString& valueStr);
	static LPCTSTR   bytesToHexStr(char* buffer, int len, CString& hexStr);
	static resbuf*   duplicateResbufNode(resbuf* rb);
	static resbuf*   duplicateResbufChain(resbuf* rb);
	static resbuf*   duplicateResbufChain(resbuf* startPtr, resbuf* endPtr);
	static resbuf*   tailOfResbufChain(resbuf* const rb);
	static void      printResbufChain(resbuf* const rb);
};


//////////////////////////////////////////////////////////////////////////
inline void copyToAdsPt(ads_point pt1, AcGePoint3d pt2)
{
	pt1[0] = pt2.x;
	pt1[1] = pt2.y;
	pt1[2] = pt2.z;
}

inline void copyAdsPt(ads_point pt1, ads_point pt2)
{
	pt1[0] = pt2[0];
	pt1[1] = pt2[1];
	pt1[2] = pt2[2];
}

inline void copyEname(ads_name ename1, ads_name ename2)
{
	ename1[0] = ename2[0];
	ename1[1] = ename2[1];
}


#endif    // __UCRBLIST_H__
