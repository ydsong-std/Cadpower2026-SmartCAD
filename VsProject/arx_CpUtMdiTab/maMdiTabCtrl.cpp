// maMdiTabCtrl.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "maMdiTabCtrl.h"

#define	ID_TABMENU_SHOW		4001
#define	ID_TABMENU_CLOSE	4002
#define ID_TABMENU_CLOSEALL	4003

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// added by lado
void CloseDocs(void*) { CloseAllDocs(); }
void CloseDocCur(void* pDoc) { 
	if(!pDoc) return;
	
	acDocManager->lockDocument((AcApDocument *)pDoc);
	acDocManager->closeDocument((AcApDocument *)pDoc);
	acDocManager->unlockDocument((AcApDocument *)pDoc);
	acedGetAcadWinApp()->PumpMessage();
}

// added by lado
static AcApDocument* selectDocument(int index)
{
    AcApDocument* pDoc;
    AcApDocumentIterator* pDocIter;
   	int i = 0;

    pDocIter = acDocManager->newAcApDocumentIterator();
    for ( ; !pDocIter->done(); pDocIter->step()) {
        pDoc = pDocIter->document();

		if (index == i++)
			return pDoc; 
    }
    delete pDocIter;
	return NULL;
}

/////////////////////////////////////////////////////////////////////////////
// maMdiTabCtrl

maMdiTabCtrl::maMdiTabCtrl()
{
//	m_pDoc = NULL;
}

maMdiTabCtrl::~maMdiTabCtrl()
{
}


BEGIN_MESSAGE_MAP(maMdiTabCtrl, CTabCtrl)
	//{{AFX_MSG_MAP(maMdiTabCtrl)
	ON_WM_RBUTTONDOWN()
	ON_NOTIFY_REFLECT(TCN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// maMdiTabCtrl message handlers

/////////////////////////////////////////////////////////////////////////////
//	by lado

void maMdiTabCtrl::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CMenu menu;
	menu.CreatePopupMenu();
	menu.AppendMenu(MF_STRING, ID_TABMENU_SHOW, _T("¸Ç À§·Î"));  
	menu.AppendMenu(MF_STRING, ID_TABMENU_CLOSE, _T("´Ý±â"));  
	menu.AppendMenu(MF_STRING, ID_TABMENU_CLOSEALL, _T("¸ðµÎ ´Ý±â"));  

	TCHITTESTINFO htInfo;
	htInfo.flags = TCHT_ONITEM;
	htInfo.pt = point;
	int nIndex = HitTest(&htInfo);

	if (nIndex == GetCurSel())
		menu.EnableMenuItem(ID_TABMENU_SHOW, MF_DISABLED | MF_GRAYED | MF_BYCOMMAND);

	POINT pt = point;
	//::GetCursorPos(&pt);
	ClientToScreen(&pt);
	DWORD select = menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_RETURNCMD,
					pt.x, pt.y, this);
	menu.DestroyMenu();

	AcApDocument* pDoc = NULL;
	switch (select) {
	case ID_TABMENU_SHOW:
		//AfxMessageBox("¸Ç À§·Î");
		pDoc = selectDocument(nIndex);
		if (pDoc) {
			acDocManager->activateDocument(pDoc);
			SetCurSel(nIndex);
		}
		break;
	case ID_TABMENU_CLOSE:
		//AfxMessageBox("´Ý±â");
		pDoc = selectDocument(nIndex);
		acDocManager->executeInApplicationContext(CloseDocCur, pDoc);

		//if (pDoc)
		//	acDocManager->closeDocument(pDoc);
		break;
	case ID_TABMENU_CLOSEALL:
	//	pDoc = selectDocument(nIndex);
	//	if (pDoc) acDocManager->closeDocument(pDoc);
		acDocManager->executeInApplicationContext(CloseDocs, NULL);
		break;
	}

	CTabCtrl::OnRButtonDown(nFlags, point);
}

void maMdiTabCtrl::OnSelchange(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	AcApDocument* pDoc = selectDocument(GetCurSel());

	if (pDoc == NULL) {
		acutPrintf(_T("No document selected.\n"));   
		return;
	}

	acDocManager->activateDocument(pDoc);
	//acDocManager->setCurDocument(pDoc);

	*pResult = 0;
}

void maMdiTabCtrl::Update()
{
	DeleteAllItems();

    AcApDocument* pDoc;
    AcApDocumentIterator* pDocIter;
    int n = 0;

	TCHAR path[_MAX_PATH];   
	TCHAR dir[_MAX_DIR], drive[_MAX_DRIVE], fname[_MAX_FNAME], ext[_MAX_EXT];   
	TCITEM tcItem;

    pDocIter = acDocManager->newAcApDocumentIterator();
    for ( ; !pDocIter->done(); pDocIter->step()) {
        pDoc = pDocIter->document();
		if(pDoc->database())
		{
			_tsplitpath((TCHAR*)pDoc->fileName() , drive, dir, fname, ext);   
			_tmakepath(path, NULL, NULL, fname, ext);   		
			tcItem.mask = TCIF_TEXT;
			tcItem.pszText = path;
			InsertItem(n, &tcItem);

			g_pDocVars->docData(pDoc).m_nIndex = n++;
		}
    }

    delete pDocIter;
}
