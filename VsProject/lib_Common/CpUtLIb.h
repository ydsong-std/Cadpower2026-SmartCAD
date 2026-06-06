#pragma once



//////////////////////////////////////////////////////////////////////////

// cpaclib.cpp 로 통합.
//#define EOK(eval)	{ Acad::ErrorStatus es; if ( (es =(eval)) != Acad::eOk ) { throw acadErrorStatusText(es); } }
//#define HOK(eval)	{ HRESULT hr; if ( FAILED(hr =(eval)) ) { throw _com_error(hr).ErrorMessage(); } }
//
//#define EOKN(eval, ifNot)	{ Acad::ErrorStatus es; if ( (es =(eval)) != Acad::eOk ) {	ifNot; } }
//#define ROKN(eval, ifNot)	{ if ( eval!=RTNORM ) { ifNot; } }
//#define HOKN(eval, ifNot)	{ HRESULT hr; if ( FAILED(hr =(eval)) ) {	ifNot; } }
// 
//#define RXOK(what)			{ Acad::ErrorStatus es; if ( (es =(what)) != Acad::eOk ) return es; }
//#define RXOK2(what, does)	{ Acad::ErrorStatus es; if ( (es =(what)) != Acad::eOk ) {	does; return es; }	}
//#define RXNULL(what)		if ( (what) == NULL )	return Acad::eNullObjectPointer;
//#define RXCLOSE(what)	if ( what != NULL && what->objectId () != AcDbObjectId::kNull ) { what->close () ; }\
//						else if ( what != NULL ) { delete what ; what =NULL ; }
//
//#define acLockDocument() acDocManager->lockDocument(acDocManager->curDocument())
//#define acUnlockDocument() acDocManager->unlockDocument(acDocManager->curDocument())




//////////////////////////////////////////////////////////////////////////
// 대화상자 변수..

// 콤보
void InitCombo(CWnd* pWnd, int id);
void SetComboSel(CWnd* pWnd, int id, LPCTSTR str);
CString GetComboSel(CWnd* pWnd, int id);
BOOL HasCombo(CWnd* pWnd, int id, LPCTSTR str);

void SetComboData(CWnd* pWnd, int id, CStringArray& rArray, bool bInit = true);
void GetListCtrlData(CListCtrl* pListCtrl, int isub, CStringArray& rArray);

void SetCheckData(CWnd* pWnd, int id, int nVal);
int GetCheckData(CWnd* pWnd, int id);

void SetWndData(CWnd* pWnd, int id, LPCTSTR str);
BOOL GetWndData(CWnd* pWnd, int id, CString& sval);

void SetWndData(CWnd* pWnd, int id, int val);
BOOL GetWndData(CWnd* pWnd, int id, int& val);

void SetWndData(CWnd* pWnd, int id, double val);
BOOL GetWndData(CWnd* pWnd, int id, double& val);

void DlgCtrlMove(CWnd* pWnd, int x, int y, int width=-1, int height=-1);
void DlgCtrlOffset(CWnd* pParent, int id, int offX=0, int offY=0);


//////////////////////////////////////////////////////////////////////////
// 파일 폴더
BOOL DeleteFolder(LPCTSTR lpszTarget);
BOOL CopyFolder(LPCTSTR lpszSource, LPCTSTR lpszTarget);
void MakeDir(CString Path);

CString xxGetFileTitle(LPCTSTR lpszFilePath);

//////////////////////////////////////////////////////////////////////////
