// DataMgrDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "DataMgrDlg.h"
#include "CopySymTBFunc.h"
#include "dbents.h"
#include "acaplmgr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

TCHAR CDataMgrDlg::szPath[_MAX_PATH] = _T("C:\\");	

/////////////////////////////////////////////////////////////////////////////
// CDataMgrDlg dialog


CDataMgrDlg::CDataMgrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDataMgrDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDataMgrDlg)
	m_strDetail1 = _T("");
	m_strDetail2 = _T("");
	//}}AFX_DATA_INIT
	m_bRegen = FALSE;
}


void CDataMgrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDataMgrDlg)
	DDX_Control(pDX, IDC_TREE_DATA2, m_tcData2);
	DDX_Control(pDX, IDC_TREE_DATA1, m_tcData1);
	DDX_Text(pDX, IDC_STATIC_DETAIL1, m_strDetail1);
	DDX_Text(pDX, IDC_STATIC_DETAIL2, m_strDetail2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDataMgrDlg, CDialog)
	//{{AFX_MSG_MAP(CDataMgrDlg)
	ON_BN_CLICKED(IDC_BUTTON_BROWSER1, OnButtonBrowser1)
	ON_BN_CLICKED(IDC_BUTTON_BROWSER2, OnButtonBrowser2)
	ON_BN_CLICKED(IDC_BUTTON_CURRENT1, OnButtonCurrent1)
	ON_BN_CLICKED(IDC_BUTTON_CURRENT2, OnButtonCurrent2)
	ON_BN_CLICKED(IDC_BUTTON_1TO2, OnButton1to2)
	ON_BN_CLICKED(IDC_BUTTON_2TO1, OnButton2to1)
	ON_BN_CLICKED(IDC_BUTTON_DEL1, OnButtonDel1)
	ON_BN_CLICKED(IDC_BUTTON_DEL2, OnButtonDel2)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_DATATREE_SELCHANGE, OnDataTreeSelChange)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDataMgrDlg message handlers

BOOL CDataMgrDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	// initialize 'CPathDisplay' control...
	m_ecPath1.SetInfo(IDC_BUTTON_PATH1, this, TRUE);
	m_ecPath1.SetBkColor(::GetSysColor(COLOR_WINDOW));
	m_ecPath1.SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));
	m_ecPath1.SetText(_T("(Current Drawing)"));	
	m_ecPath2.SetInfo(IDC_BUTTON_PATH2, this, TRUE);
	m_ecPath2.SetBkColor(::GetSysColor(COLOR_WINDOW));
	m_ecPath2.SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));
	m_ecPath2.SetText(_T("(Current Drawing)"));	

	// initialize 'CDataTreeCtrl' control...
	m_tcData1.Init(NULL);
	m_tcData2.Init(NULL);

	// initialize 'CBmpButton' control...
	//-- by iknow... 2007.4.24 --//
	m_bcDel1.SubclassDlgItem(IDC_BUTTON_DEL1, this);
	m_bcDel1.SetBitmaps(IDB_RECYCLE, RGB(255,0,0));
	m_bcDel1.SetTooltipText(_T("선택 자료 삭제"));
	m_bcDel2.SubclassDlgItem(IDC_BUTTON_DEL2, this);
	m_bcDel2.SetBitmaps(IDB_RECYCLE, RGB(255,0,0));
	m_bcDel2.SetTooltipText(_T("선택 자료 삭제"));	
	//m_bcDel1.SetTransparentColor(RGB(255,0,0));
	//m_bcDel1.SetInfo(IDC_BUTTON_DEL1, this, IDB_RECYCLE, false);
	//m_bcDel1.SetToolTip(_T("선택 자료 삭제"));	
	//m_bcDel2.SetTransparentColor(RGB(255,0,0));
	//m_bcDel2.SetInfo(IDC_BUTTON_DEL2, this, IDB_RECYCLE, false);
	//m_bcDel2.SetToolTip(_T("선택 자료 삭제"));	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDataMgrDlg::OnButtonBrowser1() 
{
	// TODO: Add your control notification handler code here
	TCHAR szRetFile[_MAX_PATH];	
	struct resbuf *pRb = ads_newrb(RTSTR);
	int rc = ads_getfiled(_T("1번째 파일 선택"), szPath, _T("dwg;dwt"), 16, pRb);	
	if (rc != RTNORM) { ads_relrb(pRb); return; }
	_tcscpy(szRetFile, pRb->resval.rstring);	
	ads_relrb(pRb);

	if (m_tcData1.Update(szRetFile))
		m_ecPath1.SetText(szRetFile);
	else m_tcData1.Update(m_ecPath1.GetText());

	_tcscpy(szPath, szRetFile);	
	*_tcsrchr(szPath, _T('\\')) = _T('\0');	
}

void CDataMgrDlg::OnButtonBrowser2() 
{
	// TODO: Add your control notification handler code here
	TCHAR szRetFile[_MAX_PATH];	
	struct resbuf *pRb = ads_newrb(RTSTR);
	int rc = ads_getfiled(_T("2번째 파일 선택"), szPath, _T("dwg;dwt"), 16, pRb);	
	if (rc != RTNORM) { ads_relrb(pRb); return; }
	_tcscpy(szRetFile, pRb->resval.rstring);	
	ads_relrb(pRb);

	if (m_tcData2.Update(szRetFile))
		m_ecPath2.SetText(szRetFile);
	else m_tcData2.Update(m_ecPath2.GetText());

	_tcscpy(szPath, szRetFile);	
	*_tcsrchr(szPath, _T('\\')) = _T('\0');	
}

void CDataMgrDlg::OnButtonCurrent1() 
{
	// TODO: Add your control notification handler code here
	m_tcData1.Update(NULL);
	m_ecPath1.SetText(_T("(Current Drawing)"));	
}

void CDataMgrDlg::OnButtonCurrent2() 
{
	// TODO: Add your control notification handler code here
	m_tcData2.Update(NULL);
	m_ecPath2.SetText(_T("(Current Drawing)"));	
}

void CDataMgrDlg::OnButton1to2() 
{
	// TODO: Add your control notification handler code here
	CString strFile1 = m_ecPath1.GetText();
	CString strFile2 = m_ecPath2.GetText();
	if (strFile1.CompareNoCase(strFile2)==0) {
		MessageBox(_T("양쪽이 동일한 도면입니다."));	
		return;
	}

	AcDbObjectIdArray idArr;
	if (!m_tcData1.GetDataIdArray(idArr)) {
		MessageBox(_T("선택된 자료가 없습니다!!"));	
		return;
	}

	if (!CopyData(TRUE, idArr)) {
		MessageBox(_T("자료 복사 실패!!"));	
		return;
	}
	//if (!m_tcData1.CopyData(m_tcData2.GetDB())) {
	//	MessageBox("자료 복사 실패!!");
	//	return;
	//}

	if (strFile2.CompareNoCase(_T("(Current Drawing)"))) {	
		m_tcData2.GetDB()->saveAs(strFile2);
		m_tcData2.Update(strFile2);
	} else {
		m_tcData2.Update(NULL);
	//	AcApLayoutManager* pMgr = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	//	pMgr->updateLayoutTabs();
	}

//	m_tcData1.SetFocus();
}

void CDataMgrDlg::OnButton2to1() 
{
	// TODO: Add your control notification handler code here
	CString strFile1 = m_ecPath1.GetText();
	CString strFile2 = m_ecPath2.GetText();
	if (strFile1.CompareNoCase(strFile2)==0) {
		MessageBox(_T("양쪽이 동일한 도면입니다."));	
		return;
	}

	AcDbObjectIdArray idArr;
	if (!m_tcData2.GetDataIdArray(idArr)) {
		MessageBox(_T("선택된 자료가 없습니다!!"));	
		return;
	}

	if (!CopyData(FALSE, idArr)) {
		MessageBox(_T("자료 복사 실패!!"));	
		return;
	}
	//if (!m_tcData1.CopyData(m_tcData2.GetDB())) {
	//	MessageBox("자료 복사 실패!!");
	//	return;
	//}

	if (strFile1.CompareNoCase(_T("(Current Drawing)"))) {	
		m_tcData1.GetDB()->saveAs(strFile1);
		m_tcData1.Update(strFile1);
	} else {
		m_tcData1.Update(NULL);
	//	AcApLayoutManager* pMgr = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	//	pMgr->updateLayoutTabs();
	}

//	m_tcData2.SetFocus();
}

void CDataMgrDlg::OnButtonDel1() 
{
	// TODO: Add your control notification handler code here
	AcDbObjectIdArray idArr;
	if (!m_tcData1.GetDataIdArray(idArr)) {
		MessageBox(_T("선택된 자료가 없습니다!!"));	
		return;
	}

	Acad::ErrorStatus es;
	CString msg;
	int nCount = idArr.length();
	for (int i=0; i<nCount; i++) {
		AcDbSymbolTableRecord* pRecord;
		es = acdbOpenObject(pRecord, idArr[i], AcDb::kForWrite);
		if (es != Acad::eOk) continue;

		es = pRecord->erase();
		if (es != Acad::eOk) {
			TCHAR* buf;	
			pRecord->getName(buf);
			msg += buf; msg += _T(", ");	
			free(buf);
		}
		pRecord->close();
	}

	CString strFile = m_ecPath1.GetText();
	if (strFile.CompareNoCase(_T("(Current Drawing)"))) {	
		m_tcData1.GetDB()->saveAs(strFile);
		m_tcData1.Update(strFile);
	} else {
		m_tcData1.Update(NULL);
	//	AcApLayoutManager* pMgr = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	//	pMgr->updateLayoutTabs();
	}

	if (!msg.IsEmpty()) {
		m_strDetail1.Format(_T("다음 자료를 지울 수 없습니다. <%s>"), msg.Left(msg.GetLength()-2));	
		((CStatic*)GetDlgItem(IDC_STATIC_ICON1))->SetIcon(NULL);
		UpdateData(FALSE);
	}

//	m_tcData1.SetFocus();
}

void CDataMgrDlg::OnButtonDel2() 
{
	// TODO: Add your control notification handler code here
	AcDbObjectIdArray idArr;
	if (!m_tcData2.GetDataIdArray(idArr)) {
		MessageBox(_T("선택된 자료가 없습니다!!"));	
		return;
	}

	Acad::ErrorStatus es;
	CString msg;
	int nCount = idArr.length();
	for (int i=0; i<nCount; i++) {
		AcDbSymbolTableRecord* pRecord;
		es = acdbOpenObject(pRecord, idArr[i], AcDb::kForWrite);
		if (es != Acad::eOk) continue;

		es = pRecord->erase();
		if (es != Acad::eOk) {
			TCHAR* buf;	
			pRecord->getName(buf);
			msg += buf; msg += _T(", ");	
			free(buf);
		}
		pRecord->close();
	}

	CString strFile = m_ecPath2.GetText();
	if (strFile.CompareNoCase(_T("(Current Drawing)"))) {	
		m_tcData2.GetDB()->saveAs(strFile);
		m_tcData2.Update(strFile);
	} else {
		m_tcData2.Update(NULL);
	//	AcApLayoutManager* pMgr = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	//	pMgr->updateLayoutTabs();
	}

	if (!msg.IsEmpty()) {
		m_strDetail2.Format(_T("다음 자료를 지울 수 없습니다. <%s>"), msg.Left(msg.GetLength()-2));	
		((CStatic*)GetDlgItem(IDC_STATIC_ICON2))->SetIcon(NULL);
		UpdateData(FALSE);
	}

//	m_tcData2.SetFocus();
}

BOOL CDataMgrDlg::CopyData(BOOL bIsLeft, const AcDbObjectIdArray& idArr)
{
	int nCount = idArr.length();
	if (nCount < 1) return FALSE;

	AcDbDatabase* pSourceDB = bIsLeft ? m_tcData1.GetDB() : m_tcData2.GetDB(); // 이거 맞으니까 헷갈리지 마라...
	AcDbDatabase* pTargetDB = bIsLeft ? m_tcData2.GetDB() : m_tcData1.GetDB(); // 이거 맞으니까 헷갈리지 마라...

	Acad::ErrorStatus es;
	AcDbSymbolTable* pTargetTbl;
	AcDbSymbolTableRecord* pSourceRcd, * pTargetRcd;
	AcDbObjectId idTemp;
	for (int i=0; i<nCount; i++) {
		es = acdbOpenObject(pSourceRcd, idArr[nCount-i-1], AcDb::kForRead); // idArr의 index 주의...
		//es = acdbOpenObject(pSourceRcd, idArr[nCount-i-1], AcDb::kForWrite); // idArr의 index 주의...
		if (es != Acad::eOk) continue;

		if (pSourceRcd->isKindOf(AcDbBlockTableRecord::desc())) {
			pTargetRcd = new AcDbBlockTableRecord;
			es = pTargetDB->getBlockTable(pTargetTbl, AcDb::kForWrite);
		}
		else if (pSourceRcd->isKindOf(AcDbDimStyleTableRecord::desc())) {
			dealDimStyleStuff(pSourceDB, AcDbDimStyleTableRecord::cast(pSourceRcd), pTargetDB, true);

			pTargetRcd = new AcDbDimStyleTableRecord;
			es = pTargetDB->getDimStyleTable(pTargetTbl, AcDb::kForWrite);
		}
		else if (pSourceRcd->isKindOf(AcDbLayerTableRecord::desc())) {
			pTargetRcd = new AcDbLayerTableRecord;
			es = pTargetDB->getLayerTable(pTargetTbl, AcDb::kForWrite);
		}
		else if (pSourceRcd->isKindOf(AcDbLinetypeTableRecord::desc())) {
			pTargetRcd = new AcDbLinetypeTableRecord;
			es = pTargetDB->getLinetypeTable(pTargetTbl, AcDb::kForWrite);
		}
		else if (pSourceRcd->isKindOf(AcDbTextStyleTableRecord::desc())) {
			pTargetRcd = new AcDbTextStyleTableRecord;
			es = pTargetDB->getTextStyleTable(pTargetTbl, AcDb::kForWrite);
		}

		TCHAR* name;	
		pSourceRcd->getName(name);
		if (pTargetTbl->has(name)) { // duplicate의 경우...
			delete pTargetRcd;
			es = pTargetTbl->getAt(name, pTargetRcd, AcDb::kForWrite);
			pTargetTbl->close();
			if (es != Acad::eOk) {
				pTargetRcd->close();
				pSourceRcd->close();
				free(name);
				continue;
			}
		}
		else {
			//pTargetRcd->setName("temp"); // for R14
			pTargetRcd->setName(name); // for R15
			es = pTargetTbl->add(idTemp, pTargetRcd);
			pTargetTbl->close();
			if (es != Acad::eOk) {
				delete pTargetRcd;
				pSourceRcd->close();
				free(name);
				continue;
			}
		}
		free(name);

		es = copySymbolTableRecord(pTargetRcd, pSourceRcd);
/*
		AcDbIdMapping idMap;
		es = pSourceRcd->wblockClone(pTargetTbl, (AcDbObject*&)pTargetRcd, idMap, Adesk::kFalse);
		//es = pTargetTbl->add(idTemp, pTargetRcd);
		es = pTargetTbl->add(pTargetRcd);
		pTargetTbl->close();
*/
		pTargetRcd->close();
		pSourceRcd->close();
	}

	return TRUE;
}

static Acad::ErrorStatus GetSymTRName(const AcDbObjectId& id, TCHAR* pszResult)	
{
	Acad::ErrorStatus es;
	AcDbSymbolTableRecord* pRecord;
	es = acdbOpenObject(pRecord, id, AcDb::kForRead);
	if (es != Acad::eOk) return es;

	TCHAR* name;	
	es = pRecord->getName(name);
	pRecord->close();
	if (es != Acad::eOk) return es;

	_tcscpy(pszResult, name);	
	free(name);
	return es;
}

LRESULT CDataMgrDlg::OnDataTreeSelChange(WPARAM wParam, LPARAM lParam)
{
	DWORD_PTR dwData = 0L;	//-- by iknow... 2007.5.2 --// x64 Migration
	HICON hIcon;
	BOOL bCategory = FALSE;
	switch ((UINT)wParam) {
	case IDC_TREE_DATA1:
		dwData = m_tcData1.GetItemData((HTREEITEM)lParam);
		if (!dwData) {
			m_strDetail1.Empty();
			((CStatic*)GetDlgItem(IDC_STATIC_ICON1))->SetIcon(NULL);
			UpdateData(FALSE);
			return 0L;
		}
		hIcon = m_tcData1.GetDataIcon((HTREEITEM)lParam);
		if (m_tcData1.GetParentItem((HTREEITEM)lParam) == m_tcData1.GetRootItem())
			bCategory = TRUE;
		break;
	case IDC_TREE_DATA2:
		dwData = m_tcData2.GetItemData((HTREEITEM)lParam);
		if (!dwData) {
			m_strDetail2.Empty();
			((CStatic*)GetDlgItem(IDC_STATIC_ICON2))->SetIcon(NULL);
			UpdateData(FALSE);
			return 0L;
		}
		hIcon = m_tcData2.GetDataIcon((HTREEITEM)lParam);
		if (m_tcData2.GetParentItem((HTREEITEM)lParam) == m_tcData2.GetRootItem())
			bCategory = TRUE;
		break;
	}

	AcDbObjectId idTemp;
	idTemp.setFromOldId((LONG_PTR)dwData); // 2007.1 x64 Migration

	AcDbSymbolTableRecord* pRecord;
	if (acdbOpenObject(pRecord, idTemp, AcDb::kForRead) != Acad::eOk)
		return 0L;

	CString strData;
//	char* name;
//	pRecord->getName(name);

	if (bCategory) {
		TCHAR* name;	
		if (pRecord->getName(name) == Acad::eOk) {
			strData.Format(_T("Current - '%s'"), name);	
			free(name);
		}
	}
	else if (pRecord->isKindOf(AcDbBlockTableRecord::desc())) {
		AcDbBlockTableRecord* pTemp = AcDbBlockTableRecord::cast(pRecord);

		if (pTemp->isFromExternalReference()) {
			TCHAR* path;	
			pTemp->pathName(path);
		//	strData.Format("%s File - %s",
		//		(pTemp->isFromOverlayReference() ? "Overlayed" : "Attached"), path);
			free(path);

			strData = _T("Status - ");	
			switch (pTemp->xrefStatus()) {
			case AcDb::kXrfNotAnXref:
				strData += _T("Not Xref"); break;	
			case AcDb::kXrfResolved:
				strData += _T("Resolved"); break;	
			case AcDb::kXrfUnloaded:
				strData += _T("Unloaded"); break;	
			case AcDb::kXrfUnreferenced:
				strData += _T("Unreferenced"); break;	
			case AcDb::kXrfFileNotFound:
				strData += _T("File not found"); break;	
			case AcDb::kXrfUnresolved:
				strData += _T("Unresolved"); break;	
			}
		}
//		strData.Format("%s", name);
	}
	else if (pRecord->isKindOf(AcDbDimStyleTableRecord::desc())) {
		AcDbDimStyleTableRecord* pTemp = AcDbDimStyleTableRecord::cast(pRecord);

		// 화살표 블록, 문자 유형, ...
//-- by iknow... 2004.12.13 --//	refactoring...
#if defined(_ACR14) // for R14
		TCHAR *dimblk1, *dimblk2;	
		pTemp->getDimblk1(dimblk1);
		pTemp->getDimblk2(dimblk2);
		strData.Format(_T("dimblk1 - %s / dimblk2 - %s"), dimblk1, dimblk2);	
		free(dimblk1); free(dimblk2);

//-- by iknow... 2004.12.13 --//	refactoring...
//#elif defined(_R15_) // for R15
#else
		TCHAR dimblk[64] = _T(""), dimblk1[64], dimblk2[64], dimldrblk[64];	
		if (pTemp->dimblk() == AcDbObjectId::kNull) {
			if (pTemp->dimblk1() == AcDbObjectId::kNull &&
				pTemp->dimblk2() == AcDbObjectId::kNull)
				_tcscpy(dimblk, _T("Closed filled"));	

			if (pTemp->dimblk1() == AcDbObjectId::kNull)
				_tcscpy(dimblk1, _T("Closed filled"));	
			else GetSymTRName(pTemp->dimblk1(), dimblk1);
			if (pTemp->dimblk2() == AcDbObjectId::kNull)
				_tcscpy(dimblk2, _T("Closed filled"));	
			else GetSymTRName(pTemp->dimblk2(), dimblk2);
		} else GetSymTRName(pTemp->dimblk(), dimblk);

		if (pTemp->dimldrblk() == AcDbObjectId::kNull)
			_tcscpy(dimldrblk, _T("Closed filled"));	
		else GetSymTRName(pTemp->dimldrblk(), dimldrblk);

		if (_tcslen(dimblk)>0)	
			strData.Format(_T("dimblk - %s / dimldrblk - %s"), dimblk, dimldrblk);	
		else
			strData.Format(_T("dimblk1 - %s / dimblk2 - %s / dimldrblk - %s"),	
							dimblk1, dimblk2, dimldrblk);
#endif
		TCHAR stylename[64];	
		if (GetSymTRName(pTemp->dimtxsty(), stylename) == Acad::eOk) {
			strData += _T(" / dimtxsty - ");	
			strData += stylename;
		}
	}
	else if (pRecord->isKindOf(AcDbLayerTableRecord::desc())) {
		AcDbLayerTableRecord* pTemp = AcDbLayerTableRecord::cast(pRecord);

		// 색상, 선종류, ...
		TCHAR linetype[64];	
		GetSymTRName(pTemp->linetypeObjectId(), linetype);
		strData.Format(_T("color - %d / linetype - %s"),	
						pTemp->color().colorIndex(), linetype);
	}
	else if (pRecord->isKindOf(AcDbLinetypeTableRecord::desc())) {
		AcDbLinetypeTableRecord* pTemp = AcDbLinetypeTableRecord::cast(pRecord);

		// comment, ...
		const TCHAR* comment;	
//-- by iknow... 2004.12.13 --//	refactoring...
//#if defined(_R14_) // for R14
#if defined(_ACR14) // for R14
		pTemp->asciiDescription(comment);
//-- by iknow... 2004.12.13 --//	refactoring...
//#elif defined(_R15_) // for R15
#else
		pTemp->comments(comment);
#endif
		strData.Format(_T("comment - %s"), comment);	
	}
	else if (pRecord->isKindOf(AcDbTextStyleTableRecord::desc())) {
		AcDbTextStyleTableRecord* pTemp = AcDbTextStyleTableRecord::cast(pRecord);

		// font name, big font name, text size, ...
		const TCHAR *fn, *bffn = NULL;	
		pTemp->fileName(fn);
		pTemp->bigFontFileName(bffn);
		if (bffn && _tcslen(bffn)>0)	
			strData.Format(_T("font file - %s / big font - %s / text size - %lf"),
							//strrchr(fn, '\\'), strrchr(bffn, '\\'), pTemp->textSize);
							fn, bffn, pTemp->textSize());
		else strData.Format(_T("font file - %s / text size - %lf"),
							//strrchr(fn, '\\'), pTemp->textSize);
							fn, pTemp->textSize());
	}

//	free(name);
	pRecord->close();

	switch ((UINT)wParam) {
	case IDC_TREE_DATA1:
		m_strDetail1 = strData;

		((CStatic*)GetDlgItem(IDC_STATIC_ICON1))->SetIcon(hIcon);
	//	::DeleteObject(hIcon); // 할 필요 없다. - petzold 참조.
		break;
	case IDC_TREE_DATA2:
		m_strDetail2 = strData;

		((CStatic*)GetDlgItem(IDC_STATIC_ICON2))->SetIcon(hIcon);
	//	::DeleteObject(hIcon); // 할 필요 없다. - petzold 참조.
		break;
	default:
	//	::DeleteObject(hIcon); // 할 필요 없다. - petzold 참조.
		return 0L;
	}

	UpdateData(FALSE);

	return 1L;
}

void CDataMgrDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	CString strFile1 = m_ecPath1.GetText();
	CString strFile2 = m_ecPath2.GetText();
	int nCheck = 0;
	if (strFile1.CompareNoCase(_T("(Current Drawing)"))==0) nCheck++;	
	if (strFile2.CompareNoCase(_T("(Current Drawing)"))==0) nCheck++;	
	if (nCheck == 1) m_bRegen = TRUE;

	CDialog::OnCancel();
}
