#ifndef _FILELIST_HPP
#define _FILELIST_HPP

#include <windows.h>
//#include <iostream.h>		//-- by iknow... 2006.5.15 --//
#include <stdlib.h>

#define ADD_BEFORE 0
#define ADD_AFTER  1

#define UNLOCK  0
#define LOCK    1

typedef int  (*CompareFunc_t) (void *, void *);
typedef int  (*FilterFunc_t) (void *);


/////////////////////////////////

template<class T> class tFILENODE {
  public:

	T         *Ptr;
	int        No;
	int        Mark;

	tFILENODE (T *pt);
	~tFILENODE (void) { };

	void       InitPtr(T *pt);
	void       FreePtr(void);
	int        GetMark(void);
	void       SetMark(int mark);

    tFILENODE<T> *NextNode;
    tFILENODE<T> *PrevNode;

};
//***************************************************************************
template<class T>
tFILENODE<T>::tFILENODE (T *pt)
{
	HGLOBAL hMem = ::GlobalAlloc(GHND, sizeof(T));
	if (hMem && (Ptr = (T *)::GlobalLock(hMem)) != NULL) {
		memcpy(Ptr, pt, sizeof(T));
	}
	else acrx_abort(_T("메모리 확보하기 실패.!"));	
}
//***************************************************************************
template<class T>
void tFILENODE<T>::InitPtr (T *pt)
{
	if (Ptr != NULL) memcpy(Ptr, pt, sizeof(T));
}
//***************************************************************************
template<class T>
void tFILENODE<T>::FreePtr (void)
{
	HGLOBAL hMem = ::GlobalHandle(Ptr);
	::GlobalUnlock(hMem);
	::GlobalFree(hMem);
	Ptr = NULL;
}
//***************************************************************************
template<class T>
int tFILENODE<T>::GetMark (void)
{
	return(Mark);
}
//***************************************************************************
template<class T>
void tFILENODE<T>::SetMark (int mark)
{
	Mark = mark;
}
//***************************************************************************

//////////////////////////////////////////////////////////////////////////////
template<class T> class tFILELIST {

  private:

	HANDLE     FileHandle;  //파일핸들 
    tFILENODE<T> *TopNode;
    tFILENODE<T> *CurNode;
	int        RemoteDrive;
	int        MaxRetry;
	int        TopCode;
	DWORD      HeadLen;

	T   *_add (T *pt, int op);      //인덱스에 Node추가.
	T   *_AddNode (T *pt, int op);  //파일과 인덱스에 Node추가.
	void _SwapNode (int no1, int no2);
	T   *_DeleteNode (void);        //파일과 인덱스에서 CurNode삭제.
	int  _CountAgain (void);        //인덱스의 갯수를 계산.
		
  public:

    tFILELIST (void) { 
		TopNode = CurNode = NULL; 
		FileHandle = INVALID_HANDLE_VALUE; 
		MaxRetry = 20;
		TopCode = -1;
	}

	~tFILELIST (void) { }

	BOOL Open (TCHAR *Path, DWORD dwCreate, DWORD dwHeadLen);	
	void Close (void);
	BOOL IsOpen (void);
	int  GetTopCode (void);
	BOOL IndexMake (int topcode);
	BOOL IndexMakeFilter (FilterFunc_t FilterFunc);
	int  GetLastRecordNo (void);   //파일에 추가할 코드번호를 return.
	
	BOOL ReadHead (void *Head);
	BOOL SaveHead (void *Head);
	BOOL LockHead (void);
	void UnLockHead (void);

	BOOL Read (int code, T *pt);
	BOOL ReadLock (int code, T *pt);
	BOOL Save (T *pt);
	BOOL SaveUnLock (T *pt);
	BOOL Lock (int code);
	void UnLock (int code);

	T   *Add (T *pt); //Bottom에 파일과 인덱스에 Node추가.
	T   *AddSort (T *pt, CompareFunc_t CmpFunc); //파일과 인덱스에 Node추가.
	T   *AddFilter (T *pt, FilterFunc_t FilterFunc); //파일과 인덱스에 Node추가.
	T   *Insert (T *pt, int InsertFlag); //CurNode위치에 파일과 인덱스에 Node추가.
	T   *Delete (void); //CurNode를 파일과 인덱스에서 삭제.

	void SetMark (int mark);
	int  GetMark (void);
	T   *DeleteMarkedAll (int mark);

	T   *FreeCur (void); //인덱스의 현제 Node해제함.
	int  FreeAll (void); //인덱스의 모든 Node해제함.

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
//*********************************************************************
// 인덱스에 노드 추가.
template<class T>
T *tFILELIST<T>::_add (T *pt, int op)
{
    int changetop = 0;
    int addtail = 0;

	tFILENODE<T> *Node = new tFILENODE<T>(pt);
    if (!Node) return NULL;
		
	Node->SetMark(0);

    if (!TopNode) {
        Node->No = 0;
        CurNode = TopNode->PrevNode = TopNode->NextNode = TopNode = Node;
        return(CurNode->Ptr);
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
    if (addtail) CurNode->No = CurNode->PrevNode->No + 1;
    else _CountAgain();

	return(CurNode->Ptr);

}
//*********************************************************************
// 파일과 인덱스에 새NODE추가
template<class T>
T *tFILELIST<T>::_AddNode (T *pt, int op)
{
    int changetop = 0;
    int addtail = 0;
	BOOL lock, lockprev, locknext;
	T *prevpt, *nextpt;
	int rc;

	pt->code = GetLastRecordNo();
	if (pt->code < 0) return NULL;

	tFILENODE<T> *Node = new tFILENODE<T>(pt);
    if (!Node) return NULL;
	Node->SetMark(0);

	lock = Lock(pt->code);

    if (!TopNode) {
        pt->prev = pt->code;
		pt->next = pt->code;
		if (Save(pt)) {
			Node->InitPtr(pt);
			Node->No = 0;
			CurNode = TopNode->PrevNode = TopNode->NextNode = TopNode = Node;
			if (TopCode == -1) TopCode = pt->code;
			if (lock) UnLock(pt->code);
			return(CurNode->Ptr);
		}
		if (lock) UnLock(pt->code);
		Node->FreePtr();
        delete(Node);
        return NULL;
    }

    switch(op) {
        case ADD_BEFORE:
            if (TopNode == CurNode) {
                changetop = 1;
                CurNode = TopNode->PrevNode;
            }
            else CurNode = CurNode->PrevNode;
            break;
        case ADD_AFTER:
            if (CurNode == TopNode->PrevNode) addtail = 1;
            break;
    }

	prevpt = CurNode->Ptr;
	nextpt = CurNode->NextNode->Ptr;

	lockprev = Lock(prevpt->code);
	Read(prevpt->code, prevpt);

	if (prevpt != nextpt) locknext = Lock(nextpt->code);
	Read(nextpt->code, nextpt);
		
	pt->prev = prevpt->code;
	pt->next = nextpt->code;
	rc = Save(pt);

	if (rc) {
		Node->InitPtr(pt);
		if (prevpt == nextpt) {
			prevpt->prev = pt->code;
			prevpt->next = pt->code;
			Save(prevpt);
			CurNode->InitPtr(prevpt);
		}
		else {
			prevpt->next = pt->code;
			nextpt->prev = pt->code;
			Save(prevpt);
			Save(nextpt);
			CurNode->InitPtr(prevpt);
			CurNode->NextNode->InitPtr(nextpt);
		}

	}
	if (lockprev) UnLock(prevpt->code);
	if (locknext) UnLock(nextpt->code);
	if (lock) UnLock(pt->code);

	if (!rc) {
		Node->FreePtr();
        delete(Node);
		return NULL;
	}

    Node->PrevNode = CurNode;
    Node->NextNode = CurNode->NextNode;
	CurNode->NextNode->PrevNode = Node;
    CurNode->NextNode = Node;
    CurNode = Node;

    if (changetop) {
		TopNode = CurNode;
		TopCode = pt->code;
	}

    if (addtail) {
        CurNode->No = CurNode->PrevNode->No + 1;
        return(CurNode->Ptr);
    }

    _CountAgain();
	return(CurNode->Ptr);

}
//************************************************************************
template<class T>
void tFILELIST<T>::_SwapNode (int no1, int no2)
{
	T *pts, *ptd, *tmp;
	int id1, id2, prev, next;
	int scode, dcode;
	int lock1, lock2;
	int id1prev, id1next, id2prev, id2next;
	int id1prev_lock, id1next_lock, id2prev_lock, id2next_lock;
	int changetop = 0;

	id1prev_lock = id1next_lock = id2prev_lock = id2next_lock = FALSE;

	if (no1 < no2) { id1 = no1; id2 = no2; }
	else { id1 = no2; id2 = no1; }

	if (id1 == 0 || id2 == 0) changetop = 1;

	Goto(id1);
	pts = CurNode->Ptr;
	lock1 = Lock(pts->code);
	Read(pts->code, pts);  //SourceNode.
	scode = pts->code;
	//
	tmp = CurNode->PrevNode->Ptr;
	id1prev = tmp->code;
	tmp = CurNode->NextNode->Ptr;
	id1next = tmp->code;
	id1prev_lock = Lock(id1prev);
	if ((id2-id1) > 1) id1next_lock = Lock(id1next);
	//
	Goto(id2);
	ptd = CurNode->Ptr;
	lock2 = Lock(ptd->code);
	Read(ptd->code, ptd);  //DestinationNode.
	dcode = ptd->code;
	prev = ptd->prev;
	next = ptd->next;
	//
	tmp = CurNode->NextNode->Ptr;
	id2next = tmp->code;
	tmp = CurNode->PrevNode->Ptr;
	id2prev = tmp->code;
	if ((id2-id1) == 2) {
		id2next_lock = Lock(id2next);
	}
	else if ((id2-id1) > 2) {
		id2prev_lock = Lock(id2prev);
		id2next_lock = Lock(id2next);
	}
	//
	HGLOBAL hMem = ::GlobalAlloc(GHND, sizeof(T));
	if (hMem && (tmp = (T *)::GlobalLock(hMem)) == NULL) {
		acrx_abort(_T("메모리 확보하기 실패.!"));	
	}
	memcpy(tmp, pts, sizeof(T));
	memcpy(pts, ptd, sizeof(T));
	pts->prev = tmp->prev;
	if ((id2-id1) == 1) pts->next = scode;
	else pts->next = tmp->next;
	Save(pts);
	if (lock1) UnLock(pts->code);

	memcpy(ptd, tmp, sizeof(T));
	if ((id2-id1) == 1) ptd->prev = dcode; 
	else ptd->prev = prev;
	ptd->next = next;
	Save(ptd);
	if (lock2) UnLock(ptd->code);
	
	hMem = ::GlobalHandle(tmp);
	::GlobalUnlock(hMem);
	::GlobalFree(hMem);

	Goto(id1);
	tmp = CurNode->PrevNode->Ptr;
	Read(tmp->code, tmp);
	tmp->next = pts->code;
	Save(tmp);
	if ((id2-id1) == 2) {
		tmp = CurNode->NextNode->Ptr;
		Read(tmp->code, tmp);
		tmp->prev = pts->code;
		tmp->next = ptd->code;
		Save(tmp);
	}
	else if ((id2-id1) > 2) {
		tmp = CurNode->NextNode->Ptr;
		Read(tmp->code, tmp);
		tmp->prev = pts->code;
		Save(tmp);
	}

	Goto(id2);
	tmp = CurNode->NextNode->Ptr;
	Read(tmp->code, tmp);
	tmp->prev = ptd->code;
	Save(tmp);
	if ((id2-id1) > 2) {
		tmp = CurNode->PrevNode->Ptr;
		Read(tmp->code, tmp);
		tmp->next = ptd->code;
		Save(tmp);
	}

	if (lock1) UnLock(scode);
	if (lock2) UnLock(dcode);

	if (id1prev_lock) UnLock(id1prev);
	if (id1next_lock) UnLock(id1next);
	if (id2prev_lock) UnLock(id2prev);
	if (id2next_lock) UnLock(id2next);

	if (changetop) {
		Top();
		tmp = CurNode->Ptr;
		TopCode = tmp->code;
	}

}
//**********************************************************************
// 파일과 인덱스에서 CURNODE를 삭제.
template<class T>
T *tFILELIST<T>::_DeleteNode (void)
{
    int deltop;
    int delend;
    tFILENODE<T> *del;
	T *delpt, *prevpt, *nextpt;
	int lockdel, lockprev, locknext;

    if (!TopNode) return NULL;
    del = CurNode;
    deltop = (del == TopNode) ? 1 : 0;
    delend = (del == TopNode->PrevNode) ? 1 : 0;

	delpt = CurNode->Ptr;
	lockdel = Lock(delpt->code);
	Read(delpt->code, delpt);
	delpt->deleted = 1;

    if (deltop && delend) {
		if (Save(delpt)) {	
			if (del->Ptr) del->FreePtr();
			if (del) delete(del);
			CurNode = TopNode = NULL;
			TopCode = -1;
			if (lockdel) UnLock(delpt->code);
			return NULL;
		}
		if (lockdel) UnLock(delpt->code);
		return NULL;
    }

	prevpt = del->PrevNode->Ptr;
	lockprev = Lock(prevpt->code);
	Read(prevpt->code, prevpt);

	nextpt = del->NextNode->Ptr;
	if (prevpt->code != nextpt->code)
		locknext = Lock(nextpt->code);
	Read(nextpt->code, nextpt);

	if (prevpt->code == nextpt->code) {
		prevpt->prev = delpt->prev;
		prevpt->next = delpt->next;
		Save(prevpt);
		del->PrevNode->InitPtr(prevpt);
		if (lockprev) UnLock(prevpt->code);
	}
	else {
		prevpt->next = delpt->next;
		nextpt->prev = delpt->prev;
		Save(prevpt);
		Save(nextpt);
		del->PrevNode->InitPtr(prevpt);
		del->NextNode->InitPtr(nextpt);
		if (lockprev) UnLock(prevpt->code);
		if (locknext) UnLock(nextpt->code);
	}
	Save(delpt);
	if (lockdel) UnLock(delpt->code);

    del->PrevNode->NextNode = del->NextNode;
    del->NextNode->PrevNode = del->PrevNode;

    if (deltop) {
		CurNode = TopNode = del->NextNode;
		nextpt = TopNode->Ptr;
		TopCode = nextpt->code;
	}
	else if (delend) CurNode = del->PrevNode;
	else CurNode = del->NextNode;

    if (del->Ptr) del->FreePtr();
    if (del) delete(del);

    if (!delend) {
		_CountAgain();
		return(CurNode->Ptr);
	}

	return(CurNode->Ptr);

}
//**********************************************************************
template<class T>
int tFILELIST<T>::_CountAgain (void)
{
    int i = 0;
    tFILENODE<T> *Node = TopNode;

    if (!Node) return(0);
    do {
        Node->No = i;
		i++;
        Node = Node->NextNode;
    } while (Node != TopNode);
    return(i);
}
//*********************************************************************
template<class T>
int tFILELIST<T>::GetLastRecordNo (void)
{
	int code;
	if (FileHandle == INVALID_HANDLE_VALUE) return(-1);
	DWORD filelen = GetFileSize(FileHandle, NULL);
    if (filelen == 0L) return(0);
	if (filelen == HeadLen) return(0);
	code = (int)((filelen - HeadLen)/sizeof(T));
    return(code);
}

//********************************************************************



//********************************************************************
// dwCreate: 
// OPEN_ALWAYS : 파일이 존재하면 파일을 연다. 파일이 존재하지 않으면 새로 만든다.
// OPEN_EXISTING : 파일을 연다. 파일이 없으면 실패한다.
template<class T>
int tFILELIST<T>::Open (TCHAR *Path, DWORD dwCreate, DWORD dwHeadLen)	
{
	TCHAR drive[20];	

	FileHandle = CreateFile(Path, 
		GENERIC_READ | GENERIC_WRITE, 
		FILE_SHARE_READ | FILE_SHARE_WRITE, 
		NULL, 
		dwCreate,
		FILE_ATTRIBUTE_ARCHIVE | FILE_FLAG_WRITE_THROUGH, 
		NULL);

	if (FileHandle == INVALID_HANDLE_VALUE) {
		acrx_abort(_T("%s 파일 OPEN 에러 발생.!"), Path);	
		return FALSE;
	}

	RemoteDrive = 0;
	_stprintf(drive, _T("%c:\\"), Path[0]);	
	if (GetDriveType(drive) == DRIVE_REMOTE) RemoteDrive = 1;
	HeadLen = dwHeadLen;

    return TRUE;

}
//**********************************************************************
template<class T>
void tFILELIST<T>::Close (void)
{
	if (Count() > 0) FreeAll();
	if (FileHandle == INVALID_HANDLE_VALUE) return;
	CloseHandle(FileHandle);
	FileHandle = INVALID_HANDLE_VALUE;
	TopCode = -1;
	TopNode = CurNode = NULL; 
}
//**********************************************************************
template<class T>
BOOL tFILELIST<T>::IsOpen (void)
{
	if (Count() > 0) return TRUE;
	if (FileHandle != INVALID_HANDLE_VALUE) return TRUE;
	return FALSE;
}
//**********************************************************************
template<class T>
int tFILELIST<T>::GetTopCode (void)
{
	return(TopCode);
}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::IndexMake (int topcode)
{
	int code;
	T *pt;

	if (Count() > 0) FreeAll();

	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	if (GetLastRecordNo() == 0) return FALSE;
	if (topcode < 0) return FALSE;

	HGLOBAL hMem = ::GlobalAlloc(GHND, sizeof(T));
	if (hMem && (pt = (T *)::GlobalLock(hMem)) == NULL) {
		acrx_abort(_T("메모리 확보하기 실패.!"));	
	}

	TopCode = topcode;
    code = TopCode;
    do {
        if (Read(code, pt)) {
			if (!pt->deleted) { Bottom(); _add(pt, ADD_AFTER); }
			code = pt->next;
        }
        else break;
    } while (code != TopCode);

	hMem = ::GlobalHandle(pt);
	::GlobalUnlock(hMem);
	::GlobalFree(hMem);
	
	return TRUE;

}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::IndexMakeFilter (FilterFunc_t FilterFunc)
{
	int code, maxn;
	T *pt;

	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	maxn = GetLastRecordNo();
	if (maxn == 0) return FALSE;

	FreeAll();
	HGLOBAL hMem = ::GlobalAlloc(GHND, sizeof(T));
	if (hMem && (pt = (T *)::GlobalLock(hMem)) == NULL) {
		acrx_abort(_T("메모리 확보하기 실패.!"));	
	}
	for (code = 0; code < maxn; code++) {
		if (Read(code, pt)) {
			if (!pt->deleted) {
				if (!FilterFunc) { Bottom(); _add(pt, ADD_AFTER); }
				else {
					if (FilterFunc(pt)) 
					{ Bottom(); _add(pt, ADD_AFTER); }
				}
			}
		}
        else break;
	}
	hMem = ::GlobalHandle(pt);
	::GlobalUnlock(hMem);
	::GlobalFree(hMem);
	return TRUE;

}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::ReadHead (void *Head)
{
    DWORD dwread;
	int retry = 0;
	TCHAR msg[200];	

	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	
    DO_READ:
    SetFilePointer(FileHandle, 0L, NULL, FILE_BEGIN);
    if (ReadFile(FileHandle, Head, HeadLen, &dwread, NULL) == FALSE) {
		retry++;
		if (retry < MaxRetry) goto DO_READ;
		_stprintf(msg, _T("레코드 읽기를 %d회 시도 하였으나 실패! \n다시 한번 레코드 읽기를 시도 할까요?")
			, MaxRetry);
		if (AfxMessageBox(msg, 
			MB_APPLMODAL | MB_ICONQUESTION | MB_YESNO) == IDYES) {
            retry = 0;
            goto DO_READ;
        }
        return FALSE;
	}
	return TRUE;

}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::SaveHead (void *Head)
{
    DWORD dwriten;
	int retry = 0;
	TCHAR msg[200];	

	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	
    DO_SAVE:
    SetFilePointer(FileHandle, 0L, NULL, FILE_BEGIN);
	if (WriteFile(FileHandle, Head, HeadLen, &dwriten, NULL) == FALSE) {
		retry++;
		if (retry < MaxRetry) goto DO_SAVE;
		_stprintf(msg, _T("레코드 저장을 %d회 시도 하였으나 실패!\n다시 한번 레코드 저장을 시도 할까요?")
			, MaxRetry);
		if (AfxMessageBox(msg, 
			MB_APPLMODAL | MB_ICONQUESTION | MB_YESNO) == IDYES) {
            retry = 0;
            goto DO_SAVE;
        }
        return FALSE;
	}
	return TRUE;

}
//*********************************************************************
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::Read (int code, T *pt)
{
    DWORD offset, dwread;
	int retry = 0;
	TCHAR msg[200];	

	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	if (code >= GetLastRecordNo()) return FALSE;
	offset = HeadLen + (sizeof(T) * code);
	
    DO_READ:
    SetFilePointer(FileHandle, offset, NULL, FILE_BEGIN);
    if (ReadFile(FileHandle, pt, sizeof(T), &dwread, NULL) == FALSE) {
		retry++;
		if (retry < MaxRetry) goto DO_READ;
		_stprintf(msg, _T("레코드 읽기를 %d회 시도 하였으나 실패!\n다시 한번 레코드 읽기를 시도 할까요?"), MaxRetry);
		if (AfxMessageBox(msg, 
			MB_APPLMODAL | MB_ICONQUESTION | MB_YESNO) == IDYES) {
            retry = 0;
            goto DO_READ;
        }
        return FALSE;
	}
	return TRUE;

}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::ReadLock (int code, T *pt)
{
	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	if (Lock(code) == FALSE) return FALSE;

	return(Read(code, pt));
}

//*********************************************************************
template<class T>
BOOL tFILELIST<T>::Save (T *pt)
{
    DWORD offset, dwriten;
	int retry = 0;
	TCHAR msg[200];	

	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	offset = HeadLen + (sizeof(T) * pt->code);
	
    DO_SAVE:
    SetFilePointer(FileHandle, offset, NULL, FILE_BEGIN);
	if (WriteFile(FileHandle, pt, sizeof(T), &dwriten, NULL) == FALSE) {
		retry++;
		if (retry < MaxRetry) goto DO_SAVE;
		_stprintf(msg, _T("레코드 저장을 %d회 시도 하였으나 실패!\n다시 한번 레코드 저장을 시도 할까요.?"), MaxRetry);	
		if (AfxMessageBox(msg, 
			MB_APPLMODAL | MB_ICONQUESTION | MB_YESNO) == IDYES) {
            retry = 0;
            goto DO_SAVE;
        }
        return FALSE;
	}
	return TRUE;

}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::SaveUnLock (T *pt)
{
	BOOL rc;
	if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	rc = Save(pt);
	UnLock(pt->code);
	return(rc);
}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::LockHead (void)
{
    int rc, retry;
    TCHAR msg[200];	

	if (!RemoteDrive) return TRUE;
    if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	retry = 0;
	
    DO_LOCKING:
    rc = LockFile(FileHandle, 0L, 0, HeadLen, 0);
    if (rc == FALSE) {
        retry++;
        if (retry < MaxRetry) goto DO_LOCKING;
		_stprintf(msg, _T("레코드 잠금을 %d회 시도 하였으나 실패!\n다시 한번 레코드 잠금을 시도 할까요?"), MaxRetry);
		if (AfxMessageBox(msg, 
			MB_APPLMODAL | MB_ICONQUESTION | MB_YESNO) == IDYES) {
			retry = 0;
	        goto DO_LOCKING;
		}
		return FALSE;
    }
    return TRUE;

}
//*********************************************************************
template<class T>
void tFILELIST<T>::UnLockHead (void)
{
	if (!RemoteDrive) return;
	if (FileHandle == INVALID_HANDLE_VALUE) return;
	UnlockFile(FileHandle, 0L, 0, HeadLen, 0);
}
//*********************************************************************
template<class T>
BOOL tFILELIST<T>::Lock (int code)
{
    int rc, retry;
    TCHAR msg[200];	
    DWORD offset;

	if (!RemoteDrive) return TRUE;
    if (FileHandle == INVALID_HANDLE_VALUE) return FALSE;
	retry = 0;
	offset = HeadLen + (sizeof(T) * code);
	
    DO_LOCKING:
    rc = LockFile(FileHandle, offset, 0, sizeof(T), 0);
    if (rc == FALSE) {
        retry++;
        if (retry < MaxRetry) goto DO_LOCKING;
		_stprintf(msg, _T("레코드 잠금을 %d회 시도 하였으나 실패!\n다시 한번 레코드 잠금을 시도 할까요.?"), MaxRetry);
		if (AfxMessageBox(msg, 
			MB_APPLMODAL | MB_ICONQUESTION | MB_YESNO) == IDYES) {
			retry = 0;
	        goto DO_LOCKING;
		}
		return FALSE;
    }
    return TRUE;

}
//*********************************************************************
template<class T>
void tFILELIST<T>::UnLock (int code)
{
	if (!RemoteDrive) return;
	DWORD offset = HeadLen + (sizeof(T) * code);
	if (FileHandle == INVALID_HANDLE_VALUE) return;
	UnlockFile(FileHandle, offset, 0, sizeof(T), 0);
}
//***********************************************************************

//***********************************************************************
template<class T>
int tFILELIST<T>::Count (void)
{
    if (!TopNode) return(0);
    return(TopNode->PrevNode->No + 1);
}
//***********************************************************************
template<class T>
int tFILELIST<T>::CurNo (void)
{ 
	return(CurNode->No); 
}
//***********************************************************************
template<class T>
T *tFILELIST<T>::Add (T *pt)
{
	Bottom();
    return(_AddNode(pt, ADD_AFTER));
}
//***********************************************************************
template<class T>
T *tFILELIST<T>::AddSort (T *pt, CompareFunc_t CmpFunc)
{
    int rc;

    if (!TopNode) return(Add(pt));

    rc = (CmpFunc) ? CmpFunc(CurNode->Ptr, pt) :
        memcmp(CurNode->Ptr, pt, sizeof(T));

    if (rc > 0) {
        while (1) {
            if (Prev()) {
                rc = (CmpFunc) ? CmpFunc(CurNode->Ptr, pt) :
                    memcmp(CurNode->Ptr, pt, sizeof(T));
                if (rc <= 0) { Insert(pt, ADD_AFTER); break; }
            }
            else { Top(); _AddNode(pt, ADD_BEFORE); break; }
        }
    }
    else {
        while (1) {
            if (Next()) {
                rc = (CmpFunc) ? CmpFunc(CurNode->Ptr, pt) :
                    memcmp(CurNode->Ptr, pt, sizeof(T));
                if (rc > 0) { Insert(pt, ADD_BEFORE); break; }
            }
            else { Add(pt); break; }
        }
    }

	return(CurNode->Ptr);
}
//**********************************************************************
template<class T>
T *tFILELIST<T>::AddFilter (T *pt, FilterFunc_t FilterFunc)
{
    if (!FilterFunc) return(NULL);
    if (FilterFunc(pt)) return(Add(pt));
    return(NULL);
}
//**********************************************************************
template<class T>
T *tFILELIST<T>::Insert (T *pt, int InsertFlag) 
{ 
	return(_AddNode(pt, InsertFlag)); 
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::CurPtr (void)
{ 
	if (!CurNode) return(NULL);
	return(CurNode->Ptr); 
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::CurPrevPtr (void)
{ 
	return(CurNode->PrevNode->Ptr); 
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::CurNextPtr (void)
{ 
	return(CurNode->NextNode->Ptr); 
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::Top (void)
{
    if (!TopNode) return(NULL);
    CurNode = TopNode;
    return(CurNode->Ptr);
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::Bottom (void)
{
    if (!TopNode) return(NULL);
    CurNode = TopNode->PrevNode;
    return(CurNode->Ptr);
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::Prev (void)
{
    tFILENODE<T> *Node = CurNode->PrevNode;
    if (Node == TopNode->PrevNode) return(NULL);
    CurNode = Node;
    return(CurNode->Ptr);
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::Next (void)
{
    tFILENODE<T> *Node = CurNode->NextNode;
    if (Node == TopNode) return(NULL);
    CurNode = Node;
    return(CurNode->Ptr);
}
//**********************************************************************
// 인덱스에서 CurNode삭제.
template<class T>
T *tFILELIST<T>::FreeCur (void)
{
    int deltop;
    int delend;
    tFILENODE<T> *del;
	T *pt;

    if (!TopNode) return(NULL);
    del = CurNode;
    deltop = (del == TopNode) ? 1 : 0;
    delend = (del == TopNode->PrevNode) ? 1 : 0;

    if (deltop && delend) {
		if (del->Ptr) del->FreePtr();
		if (del) delete(del);
		CurNode = TopNode = NULL;
		TopCode = -1;
		return(NULL);
	}

    del->PrevNode->NextNode = del->NextNode;
    del->NextNode->PrevNode = del->PrevNode;

    if (deltop) {
		CurNode = TopNode = del->NextNode;
		pt = TopNode->Ptr;
		TopCode = pt->code; 
	}
	else if (delend) CurNode = del->PrevNode;
	else CurNode = del->NextNode;

    if (del->Ptr) del->FreePtr();
    if (del) delete(del);

    if (!delend) _CountAgain();

	return(CurNode->Ptr);

}
//**********************************************************************
template<class T>
int tFILELIST<T>::FreeAll (void)
{
    Bottom();
    while (FreeCur());
	TopCode = -1;
    return(TopNode ? 0 : 1);
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::Goto (int index)
{
    tFILENODE<T> *Node = CurNode;

    if (index >= Count()) return(NULL);
    if (index >= (Count() / 2)) {
        if (!Bottom()) return(NULL);
        do {
            if (CurNode->No == index) return(CurNode->Ptr);
        } while (Prev());
    }
    else {
        if (!Top()) return(NULL);
        do {
            if (CurNode->No == index) return(CurNode->Ptr);
        } while (Next());
    }
    CurNode = Node;
    return(NULL);
}
//************************************************************************
template<class T>
T *tFILELIST<T>::MoveTo (int index)
{
	int curid, i, id1, id2, n1, n2;

	curid = CurNode->No;
	if (index < 0) index = 0;
	if (index >= Count()) index = Count() - 1;
	if (curid == index) return(CurNode->Ptr);

	if (curid < index) { id1 = curid; id2 = index; }
	else { id1 = index; id2 = curid; }

	for (i = id1; i < id2; i++) {
		n1 = i;
		n2 = i+1;
		_SwapNode(n1, n2);
	}

	Goto(index);
	return(CurNode->Ptr);

}
//*************************************************************************
template<class T>
T *tFILELIST<T>::Find (CompareFunc_t CmpFunc, void *FindPt)
{
    int rc;
    tFILENODE<T> *Node = CurNode;

    if (!Top()) return(NULL);
    do {
        rc = CmpFunc(CurNode->Ptr, FindPt);
        if (rc == 0) return(CurNode->Ptr);
    } while (Next());
    CurNode = Node;
    return(NULL);
}
//***************************************************************************
template<class T>
void tFILELIST<T>::SetMark (int mark)
{
	if (!CurNode) return;
	CurNode->SetMark(mark);
}
//***************************************************************************
template<class T>
int tFILELIST<T>::GetMark (void)
{
	if (!CurNode) return(0);
	return(CurNode->GetMark());
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::DeleteMarkedAll (int mark)
{
	int mk;
    CurNode = TopNode;

    if (!CurNode) return(0);
    do {
		mk = CurNode->GetMark(); 
		while (mk == mark) { 
			_DeleteNode();
			mk = CurNode->GetMark(); 
		}
    } while (Next());
    return(CurNode->Ptr);
}
//***************************************************************************
template<class T>
T *tFILELIST<T>::Delete (void)
{
    if (!CurNode) return(NULL);
	return(_DeleteNode()); 
}
//***************************************************************************

#endif  // _FILELIST_HPP
