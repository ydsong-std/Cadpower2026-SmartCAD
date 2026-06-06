#ifndef __DOUBLELINKLIST_HPP__
#define __DOUBLELINKLIST_HPP__

#include "stdafx.h"

#define ADD_BEFORE 0
#define ADD_AFTER  1


typedef int (*CompareFunc_t) (void *, void *);
typedef int (*FilterFunc_t) (void *);

/////////////////////////////////

template<class T> class tNODE 
{
private:
	T     *Ptr;
	int    No;
	int    Mark;
public:
	tNODE (T *pt)				{ Ptr = pt; };
	void      FreePtr()			{ delete Ptr; Ptr = NULL; };
	T        *GetPtr()			{ return Ptr; }; const
	int       GetNo()			{ return No; }; const
	void      SetNo(int no)		{ No = no; };
	int       GetMark()			{ return Mark; }; const
	void      SetMark(int mark)	{ Mark = mark; };
    tNODE<T> *NextNode;
    tNODE<T> *PrevNode;
};

//////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
template<class T> class tDoubleLinkList 
{

private:

    tNODE<T> *TopNode;
    tNODE<T> *CurNode;
	int _add (T *pt, int op);
	int _countagain (void);

public:

    tDoubleLinkList (void) { TopNode = CurNode = NULL; }
	~tDoubleLinkList (void) { }

	int  Add (T *pt);
	int  AddSort (T *pt, CompareFunc_t CmpFunc);
	int  AddFilter (T *pt, FilterFunc_t FilterFunc);

	int  Insert (T *pt, int InsertFlag);

	void SetDeleteMark (void);
	int  GetDeleteMark (void);
	int  DeleteAllMarked (void);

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
int tDoubleLinkList<T>::_add (T *pt, int op)
{
    int changetop = 0;
    int addtail = 0;

	tNODE<T> *Node = new tNODE<T>(pt);
    if (!Node) return(-1);
		
	Node->SetMark(0);

    if (!TopNode) {
        Node->SetNo(0);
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
        CurNode->SetNo(CurNode->PrevNode->GetNo() + 1);
        return(CurNode->GetNo());
    }
    return(_countagain());

}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::_countagain (void)
{
    int i = 0;
    tNODE<T> *Node = TopNode;

    if (!Node) return(0);
    do {
        Node->SetNo(i);
		i++;
        Node = Node->NextNode;
    } while (Node != TopNode);
    return(i);
}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::Count (void)
{
    if (!TopNode) return(0);
    return(TopNode->PrevNode->GetNo() + 1);
}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::CurNo (void)
{ 
	return(CurNode->GetNo()); 
}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::Add (T *pt)
{
	Bottom();
    return(_add(pt, ADD_AFTER));
}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::AddSort (T *pt, CompareFunc_t CmpFunc)
{
    int rc;

    if (!TopNode) return(Add(pt));
	if (!CmpFunc) return(Add(pt));

    rc = CmpFunc(CurNode->GetPtr(), pt);
    if (rc > 0) {
        while (1) {
            if (Prev()) {
                rc = CmpFunc(CurNode->GetPtr(), pt);
                if (rc <= 0) { Insert(pt, ADD_AFTER); break; }
            }
            else { Top(); _add(pt, ADD_BEFORE); break; }
        }
    }
    else {
        while (1) {
            if (Next()) {
                rc = CmpFunc(CurNode->GetPtr(), pt);
                if (rc > 0) { Insert(pt, ADD_BEFORE); break; }
            }
            else { Add(pt); break; }
        }
    }
    return(Count());

}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::AddFilter (T *pt, FilterFunc_t FilterFunc)
{
    if (!FilterFunc) return(0);
    if (FilterFunc(pt)) return(Add(pt));
    return(0);
}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::Insert (T *pt, int InsertFlag) 
{ 
	return(_add(pt, InsertFlag)); 
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::CurPtr (void)
{ 
	return(CurNode->GetPtr()); 
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::CurPrevPtr (void)
{
	tNODE<T> *Node = CurNode->PrevNode;
	return(Node->GetPtr()); 
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::CurNextPtr (void)
{ 
	tNODE<T> *Node = CurNode->NextNode;
	return(Node->GetPtr()); 
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::Top (void)
{
    if (!TopNode) return(NULL);
    CurNode = TopNode;
    return(CurNode->GetPtr());
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::Bottom (void)
{
    if (!TopNode) return(NULL);
    CurNode = TopNode->PrevNode;
    return(CurNode->GetPtr());
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::Prev (void)
{
    tNODE<T> *Node = CurNode->PrevNode;
    if (Node == TopNode->PrevNode) return(NULL);
    CurNode = Node;
    return(CurNode->GetPtr());
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::Next (void)
{
    tNODE<T> *Node = CurNode->NextNode;
    if (Node == TopNode) return(NULL);
    CurNode = Node;
    return(CurNode->GetPtr());
}

//***************************************************************************
template<class T>
int tDoubleLinkList<T>::FreeCur (void)
{
    int deltop;
    int delend;
    tNODE<T> *del;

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
    else CurNode = del->PrevNode;

    if (del->GetPtr()) del->FreePtr();
    if (del) delete(del);

    if (!delend) return(_countagain());

    return(Count());

}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::FreeAll (void)
{
    Bottom();
    while (FreeCur());
    return(TopNode ? 0 : 1);
}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::Goto (int index)
{
    tNODE<T> *Node = CurNode;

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
T *tDoubleLinkList<T>::MoveTo (int index)
{
	T *pt = NULL;

	pt = (T *) new T;
	if (pt == NULL) return(NULL);

	int rc;
	memcpy(pt, CurNode->GetPtr(), sizeof(T));
	FreeCur();

	if (Goto(index)) {
		rc = _add(pt, ADD_BEFORE);
		if (rc == -1) {
			// MoveTo Fail
			delete pt;
			return(NULL);
		}
	}
	else {
		if (index < 0) { 
			Top(); 
			rc = _add(pt, ADD_BEFORE); 
			if (rc == -1) {
				// MoveTo Fail
				delete pt;
				return(NULL);
			}
		}
		else { 
			Bottom(); 
			rc = _add(pt, ADD_AFTER); 
			if (rc == -1) {
				// MoveTo Fail
				delete pt;
				return(NULL);
			}
		}
	}

	return(CurNode->GetPtr());

}
//***************************************************************************
template<class T>
T *tDoubleLinkList<T>::Find (CompareFunc_t CmpFunc, void *FindPt)
{
    int rc;
    tNODE<T> *Node = CurNode;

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
void tDoubleLinkList<T>::SetDeleteMark (void)
{
	if (!CurNode) return;
	CurNode->SetMark(1);
}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::GetDeleteMark (void)
{
	if (!CurNode) return(0);
	return(CurNode->GetMark());
}
//***************************************************************************
template<class T>
int tDoubleLinkList<T>::DeleteAllMarked (void)
{
	int count = 0;
    CurNode = TopNode;

    if (!CurNode) return(0);
    do {
        if (CurNode->GetMark() == 1) {
			FreeCur();
			count++;
			if (TopNode == NULL) return(count);
		}
		else Next();
    } while (CurNode != TopNode->PrevNode);
	if (CurNode->GetMark() == 1) FreeCur();

    return(count);
}

//***************************************************************************

#endif  // _DOUBLELINKLIST_HPP__

