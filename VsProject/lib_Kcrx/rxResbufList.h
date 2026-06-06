//----------------------------------------------------------------
//
//  rxResbufList.h
// 
//  Author		: Lim seok woo
//  Description : rxLib result buffer list module header file
//
//----------------------------------------------------------------

#ifndef __RX_RESBUFLIST_H_INCLUDED__
#define __RX_RESBUFLIST_H_INCLUDED__

//================================================================
// Class : rxResbufList
//----------------------------------------------------------------
//
//
//
//================================================================
class rxResbufList {
public:
	rxResbufList();						
	rxResbufList(resbuf* adoptedList);	
	rxResbufList(const rxResbufList&);	
	virtual ~rxResbufList();

	rxResbufList&	operator=(const rxResbufList& list);

	int							length();
	BOOL						isEmpty()	
	{ return(m_head == NULL); }

	void						addHead(resbuf* newNode);
	void						addTail(resbuf* newNode);
	void						append(rxResbufList& appendList);	

	resbuf*						detach(resbuf* nodeToDel);	
	resbuf*						detach(resbuf* startNode, resbuf* endNode);
	resbuf*						detachHead()	
	{ return(detach(m_head)); }
	resbuf*						detachTail()	
	{ return(detach(m_tail)); }

	void						remove(resbuf* nodeToDel);	
	void						removeHead()	
	{ remove(m_head); }
	void						removeTail()	
	{ remove(m_tail); }
	void						removeAll();

	void						adoptData(resbuf* adoptedList);	
	resbuf*						orphanData();					
	resbuf*						data() 
	{ return(m_head); }

private:
	resbuf*						m_head;		
	resbuf*						m_tail;		

	BOOL						addToEmptyList(resbuf* newElement);	
};


//////////////////////////////////////////////////////////////////////////

int								dxfCodeToDataType(int resType);
void							dxfToStr(resbuf* rb, CString& dxfCodeStr, CString& valueStr);
//-- by iknow... 2006.5.8 --//	유니코드 예외..
LPCTSTR							bytesToHexStr(char* buffer, int len, CString& hexStr);

resbuf*							duplicateResbufNode(resbuf* rb);
resbuf*							duplicateResbufChain(resbuf* rb);
resbuf*							duplicateResbufChain(resbuf* startPtr, resbuf* endPtr);
resbuf*							ptArrayToResbuf(const AcGePoint3dArray& ptArray);
resbuf*							tailOfResbufChain(resbuf* const rb);
void							printResbufChain(resbuf* const rb);

#endif	// __RX_RESBUFLIST_H_INCLUDED__
