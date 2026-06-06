#ifndef _NODELIST_HPP
#define _NODELIST_HPP

#include <windows.h>
//#include <iostream.h>	//-- by iknow... 2006.5.15 --//
#include <stdlib.h>
#include "adslib.h"
#include "adsdlg.h"

#define ADD_BEFORE 0
#define ADD_AFTER  1

typedef int (*CompareFunc_t) (void *, void *);
typedef int (*FilterFunc_t) (void *);

/////////////////////////////////

template<class T> class tMEMNODE {

  private:
	T     *Ptr;
	int    No;
	int    Mark;

  public:
	tMEMNODE (T *pt);
	~tMEMNODE (void) { };
	void      FreePtr(void);
	T        *GetPtr(void);
	int       GetNo(void);
	void      PutNo(int no);
	int       GetMark(void);
	void      SetMark(int mark);
    tMEMNODE<T> *NextNode;
    tMEMNODE<T> *PrevNode;

};

//////////////////////////////////////////////////////////////////////////////
template<class T> class tNODELIST {

  private:

    tMEMNODE<T> *TopNode;
    tMEMNODE<T> *CurNode;

	int _add (T *pt, int op);
	int _countagain (void);

  public:

    tNODELIST (void) { TopNode = CurNode = NULL; }
	~tNODELIST (void) { }

	int  Add (T *pt);
	int  AddSort (T *pt, CompareFunc_t CmpFunc);
	int  AddFilter (T *pt, FilterFunc_t FilterFunc);

	int  Insert (T *pt, int InsertFlag);

	void SetMark (int mark);
	int  GetMark (void);
	int  DeleteMarkedAll (int mark);

	int  FreeCur (void);
	int  FreeAll (void);

	int  Count (void);
	int  CurNo (void);

	T   *CurPtr (void);
	T   *CurPrevPtr (void);
	T   *CurNextPtr (void);

	T   *Goto (int index);
	T   *MoveTo (int index);
	T   *Find (CompareFunc_t CmpFunc, void *FindPt);

	T   *Top (void);
	T   *Bottom (void);
	T   *Prev (void);
	T   *Next (void);

};

////////////////////////////////////////////
//***************************************************************************
template<class T>
tMEMNODE<T>::tMEMNODE (T *pt)
{
	Ptr = (T *)ads_malloc(sizeof(T));
	if (Ptr != NULL) memcpy(Ptr, pt, sizeof(T));
}
//***************************************************************************
template<class T>
void tMEMNODE<T>::FreePtr (void)
{
	ads_free(Ptr); 
	Ptr = NULL;
}
//***************************************************************************
template<class T>
T *tMEMNODE<T>::GetPtr (void)
{
	return(Ptr);
}
//***************************************************************************
template<class T>
int tMEMNODE<T>::GetNo (void)
{
	return(No);
}
//***************************************************************************
template<class T>
void tMEMNODE<T>::PutNo (int no)
{
	No = no;
}
//***************************************************************************
template<class T>
int tMEMNODE<T>::GetMark (void)
{
	return(Mark);
}
//***************************************************************************
template<class T>
void tMEMNODE<T>::SetMark (int mark)
{
	Mark = mark;
}

//***************************************************************************


//***************************************************************************
template<class T>
int tNODELIST<T>::_add (T *pt, int op)
{
    int changetop = 0;
    int addtail = 0;

	tMEMNODE<T> *Node = new tMEMNODE<T>(pt);
    if (!Node) return(-1);
		
	Node->SetMark(0);

    if (!TopNode) {
        Node->PutNo(0);
        CurNode = TopNode->PrevNode = TopNode->NextNode = TopNode = Node;
        return(0);
    }

    switch(op) {
    case ADD_BEFORE:
        if (TopNode == CurNode) {
            changetop = 1;
            CurNode = TopNode->PrevNode;
        }
        else Prev();
        break;
    case ADD_AFTER:
        if (CurNode == TopNode->PrevNode) addtail = 1;
        break;
    }
    Node->PrevNode = CurNode;
    Node->NextNode = CurNode->NextNode;
    CurNode->NextNode->PrevNode = Node;
    CurNode->NextNode = Node;
    CurNode = Node;

    if (changetop) TopNode = CurNode;
    if (addtail) {
        CurNode->PutNo(CurNode->PrevNode->GetNo() + 1);
        return(CurNode->GetNo());
    }
    return(_countagain());
}
//***************************************************************************
template<class T>
int tNODELIST<T>::_countagain (void)
{
    int i = 0;
    tMEMNODE<T> *Node = TopNode;

    if (!Node) return(0);
    do {
		Node->PutNo(i);
		i++;
        Node = Node->NextNode;
    } while (Node != TopNode);
    return(i);
}
//***************************************************************************
template<class T>
int tNODELIST<T>::Count (void)
{
    if (!TopNode) return(0);
    return(TopNode->PrevNode->GetNo() + 1);
}
//***************************************************************************
template<class T>
int tNODELIST<T>::CurNo (void)
{ 
	return(CurNode->GetNo()); 
}
//***************************************************************************
template<class T>
int tNODELIST<T>::Add (T *pt)
{
	Bottom();
    return(_add(pt, ADD_AFTER));
}
//***************************************************************************
template<class T>
int tNODELIST<T>::AddSort (T *pt, CompareFunc_t CmpFunc)
{
    int rc;

    if (!TopNode) return(Add(pt));
    rc = (CmpFunc) ? CmpFunc(CurNode->GetPtr(), pt) :
        memcmp(CurNode->GetPtr(), pt, sizeof(T));

    if (rc > 0) {
        while (1) {
            if (Prev()) {
                rc = (CmpFunc) ? CmpFunc(CurNode->GetPtr(), pt) :
                    memcmp(CurNode->GetPtr(), pt, sizeof(T));
                if (rc <= 0) { Insert(pt, ADD_AFTER); break; }
            }
            else { Top(); _add(pt, ADD_BEFORE); break; }
        }
    }
    else {
        while (1) {
            if (Next()) {
                rc = (CmpFunc) ? CmpFunc(CurNode->GetPtr(), pt) :
                    memcmp(CurNode->GetPtr(), pt, sizeof(T));
                if (rc > 0) { Insert(pt, ADD_BEFORE); break; }
            }
            else { Add(pt); break; }
        }
    }

    return(Count());
}
//***************************************************************************
template<class T>
int tNODELIST<T>::AddFilter (T *pt, FilterFunc_t FilterFunc)
{
    if (!FilterFunc) return(0);
    if (FilterFunc(pt)) return(Add(pt));
    return(0);
}
//***************************************************************************
template<class T>
int tNODELIST<T>::Insert (T *pt, int InsertFlag) 
{ 
	return(_add(pt, InsertFlag)); 
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::CurPtr (void)
{
	if (!TopNode) return(NULL);
	if (!CurNode) return(NULL);
	return(CurNode->GetPtr()); 
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::CurPrevPtr (void)
{ 
	return(CurNode->PrevNode->GetPtr()); 
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::CurNextPtr (void)
{ 
	return(CurNode->NextNode->GetPtr()); 
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::Top (void)
{
    if (!TopNode) return(NULL);
    CurNode = TopNode;
    return(CurNode->GetPtr());
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::Bottom (void)
{
    if (!TopNode) return(NULL);
    CurNode = TopNode->PrevNode;
    return(CurNode->GetPtr());
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::Prev (void)
{
    tMEMNODE<T> *Node = CurNode->PrevNode;
    if (Node == TopNode->PrevNode) return(NULL);
    CurNode = Node;
    return(CurNode->GetPtr());
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::Next (void)
{
    tMEMNODE<T> *Node = CurNode->NextNode;
	if (Node == TopNode) return(NULL);
    CurNode = Node;
    return(CurNode->GetPtr());
}

//***************************************************************************
template<class T>
int tNODELIST<T>::FreeCur (void)
{
    int deltop;
    int delend;
    tMEMNODE<T> *del;

    if (!TopNode) return(0);
    del = CurNode;
    deltop = (del == TopNode) ? 1 : 0;
    delend = (del == TopNode->PrevNode) ? 1 : 0;

    if (deltop && delend) {
        if (del->GetPtr()) del->FreePtr();
        if (del) delete(del);
        CurNode = TopNode = NULL;
        return(0);
    }

    del->PrevNode->NextNode = del->NextNode;
    del->NextNode->PrevNode = del->PrevNode;

    if (deltop) CurNode = TopNode = del->NextNode;
	else if (delend) CurNode = del->PrevNode;
	else CurNode = del->NextNode;

    if (del->GetPtr()) del->FreePtr();
    if (del) delete(del);

    if (!delend) return(_countagain());

    return(Count());

}
//***************************************************************************
template<class T>
int tNODELIST<T>::FreeAll (void)
{
    Bottom();
    while (FreeCur());
    return(TopNode ? 0 : 1);
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::Goto (int index)
{
    tMEMNODE<T> *Node = CurNode;

	if (!TopNode) return(NULL);
    if (index >= Count()) return(NULL);
    if (index >= (Count() / 2)) {
        if (!Bottom()) return(NULL);
        do {
            if (CurNode->GetNo() == index) return(CurNode->GetPtr());
        } while (Prev());
    }
    else {
        if (!Top()) return(NULL);
        do {
            if (CurNode->GetNo() == index) return(CurNode->GetPtr());
        } while (Next());
    }
    CurNode = Node;
    return(NULL);
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::MoveTo (int index)
{
	T *pt = NULL;

	pt = (T *)ads_malloc(sizeof(T));
	if (pt != NULL) {
		memcpy(pt, CurNode->GetPtr(), sizeof(T));
		FreeCur();
		if (Goto(index)) _add(pt, ADD_BEFORE);
		else {
			if (index >= Count()) Add(pt);
			else { Top(); _add(pt, ADD_BEFORE); }
		}
		ads_free(pt);
		return(CurNode->GetPtr());
	}
	else return(NULL);
}
//***************************************************************************
template<class T>
T *tNODELIST<T>::Find (CompareFunc_t CmpFunc, void *FindPt)
{
    int rc;
    tMEMNODE<T> *Node = CurNode;

    if (!Top()) return(NULL);
    do {
        rc = CmpFunc(CurNode->GetPtr(), FindPt);
        if (rc == 0) return(CurNode->GetPtr());
    } while (Next());
    CurNode = Node;
    return(NULL);
}
//***************************************************************************
template<class T>
void tNODELIST<T>::SetMark (int mark)
{
	if (!CurNode) return;
	CurNode->SetMark(mark);
}
//***************************************************************************
template<class T>
int tNODELIST<T>::GetMark (void)
{
	if (!CurNode) return(0);
	return(CurNode->GetMark());
}
//***************************************************************************
template<class T>
int tNODELIST<T>::DeleteMarkedAll (int mark)
{
	int count = 0;
    CurNode = TopNode;

    if (!CurNode) return(0);
    do {
        if (CurNode->GetMark() == mark) FreeCur(); 
		count++;
//-- by iknow... 2003.05.31 --//
	} while (CurNode&&Next());
//	} while (Next());

	CurNode = TopNode;
    if (!CurNode) return(0);
    do {
        if (CurNode->GetMark() == mark) FreeCur(); 
		count++;
//-- by iknow... 2003.05.31 --//
	} while (CurNode&&Next());
//	} while (Next());
    return(count);
}
//***************************************************************************

#endif  // _NODELIST_HPP
