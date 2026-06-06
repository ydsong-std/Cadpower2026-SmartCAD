// BlockMgrDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "BlockMgrDlg.h"

#include "DIBFunc.h"
#include "DBOBJPTR.h"
#include "acutmem.h"
#include "BlockFunc.h"
#include "PreviewFileDlg.h"
#include "dropSource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern AcDbObjectIdArray idarrBlkDef;

/////////////////////////////////////////////////////////////////////////////
// CBlockMgrDlg dialog


CBlockMgrDlg::CBlockMgrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBlockMgrDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBlockMgrDlg)
	m_strRPLFrom = _T("");
	m_strRPLTo = _T("");
	m_nSelCnt = 0;
	m_rSelFlag = -1;
	m_strChgTo = _T("");
	m_nListOption = 0;
	m_bNested = FALSE;
	m_dTextHeight = 10.0;
	//}}AFX_DATA_INIT

	m_bIgnoreChg = FALSE;
	m_lcBlock.EnableCount();
}

CBlockMgrDlg::~CBlockMgrDlg()
{
}

void CBlockMgrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBlockMgrDlg)
	DDX_Control(pDX, IDC_BUTTON_COLOR_LINE, m_bcLineColor);
	DDX_Control(pDX, IDC_COMBO_LAYER_LINE, m_cbLineLayer);
	DDX_Control(pDX, IDC_BUTTON_COLOR_TEXT, m_bcTextColor);
	DDX_Control(pDX, IDC_COMBO_STYTLE_TEXT, m_cbTextStyle);
	DDX_Control(pDX, IDC_COMBO_LAYER_TEXT, m_cbTextLayer);
	DDX_Control(pDX, IDC_LIST_BLOCK, m_lcBlock);
	DDX_Text(pDX, IDC_EDIT_RPLFROM, m_strRPLFrom);
	DDX_Text(pDX, IDC_EDIT_RPLTO, m_strRPLTo);
	DDX_Text(pDX, IDC_STATIC_SELCNT, m_nSelCnt);
	DDX_Radio(pDX, IDC_RADIO_RPLFROM, m_rSelFlag);
	DDX_Text(pDX, IDC_EDIT_CHGTO, m_strChgTo);
	DDX_Radio(pDX, IDC_RADIO_SELECTION, m_nListOption);
	DDX_Check(pDX, IDC_CHECK_NESTED, m_bNested);
	DDX_Text(pDX, IDC_EDIT_HEIGHT_TEXT, m_dTextHeight);
	//}}AFX_DATA_MAP
}

#ifndef WM_ACAD_MFC_BASE
#define WM_ACAD_MFC_BASE        (1000)
#endif

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
#endif

BEGIN_MESSAGE_MAP(CBlockMgrDlg, CDialog)
	//{{AFX_MSG_MAP(CBlockMgrDlg)
	ON_BN_CLICKED(IDC_BUTTON_PURGE, OnButtonPurge)
	ON_BN_CLICKED(IDC_BUTTON_IMPORT, OnButtonImport)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_PICKFROM, OnButtonPickfrom)
	ON_BN_CLICKED(IDC_BUTTON_PICKTO, OnButtonPickto)
	ON_BN_CLICKED(IDC_BUTTON_REPLACE, OnButtonReplace)
	ON_BN_CLICKED(IDC_BUTTON_SELBR, OnButtonSelBR)
	ON_BN_CLICKED(IDC_BUTTON_PICK3, OnButtonPick3)
	ON_BN_CLICKED(IDC_BUTTON_CHANGE, OnButtonChange)
	ON_BN_CLICKED(IDC_RADIO_LISTATTR1, OnRadioListAttr1)
	ON_BN_CLICKED(IDC_RADIO_LISTATTR2, OnRadioListAttr2)
	ON_BN_CLICKED(IDC_BUTTON_REFRESH, OnButtonRefresh)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_BLOCK, OnItemchangedListBlock)
	ON_BN_CLICKED(IDC_RADIO_RPLFROM, OnRadioRplFrom)
	ON_BN_CLICKED(IDC_RADIO_RPLTO, OnRadioRplTo)
	ON_BN_CLICKED(IDC_RADIO_CHGTO, OnRadioChgTo)
	ON_BN_CLICKED(IDC_BUTTON_INSERT, OnButtonInsert)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_UTIL, OnSelchangeTabUtil)
	ON_BN_CLICKED(IDC_BUTTON_PICKTOEX, OnButtonPicktoex)
	ON_BN_CLICKED(IDC_BUTTON_PICK3EX, OnButtonPick3ex)
	ON_BN_CLICKED(IDC_BUTTON_COLOR_TEXT, OnButtonColorText)
	ON_BN_CLICKED(IDC_BUTTON_DRAWTABLE, OnButtonDrawTable)
	ON_BN_CLICKED(IDC_BUTTON_SELALL, OnButtonSelAll)
	ON_BN_CLICKED(IDC_BUTTON_UNSELALL, OnButtonUnselAll)
	ON_BN_CLICKED(IDC_BUTTON_SELEXCEPT, OnButtonSelExcept)
	ON_NOTIFY(LVN_BEGINDRAG, IDC_LIST_BLOCK, OnBegindragListBlock)
	ON_BN_CLICKED(IDC_BUTTON_COLOR_LINE, OnButtonColorLine)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_MESSAGE(WM_COMBOSTYLE_SELCHANGE, OnStyleSelChanged)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBlockMgrDlg message handlers

//afx_msg LONG CBlockMgrDlg::onAcadKeepFocus(UINT, LONG) // 2007.1 x64 Migration
//{
//	return TRUE;
//}

void CBlockMgrDlg::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	// drag & drop termination...
//	m_DummyDropTarget.Revoke();
    OleUninitialize();

	CDialog::PostNcDestroy();

	delete this;
}

void CBlockMgrDlg::ClearData()
{
	m_strRPLFrom = _T("");
	m_strRPLTo = _T("");
	m_strChgTo = _T("");

	while (!m_idArrRPLFrom.isEmpty()) m_idArrRPLFrom.removeLast();
	m_idRPLTo = AcDbObjectId::kNull;
	while (!m_idArrChgFrom.isEmpty()) m_idArrChgFrom.removeLast();
	m_idChgTo = AcDbObjectId::kNull;
}

BOOL CBlockMgrDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
//	m_lcBlock.ModifyStyle(LVS_SINGLESEL, 0);
	CRect rect;
	m_lcBlock.GetClientRect(&rect);
	m_lcBlock.InsertColumn(0, _T("블록명"), LVCFMT_CENTER, 128); 
	m_lcBlock.InsertColumn(1, _T("수량"), LVCFMT_CENTER, rect.Width()-144); 

	m_bcSelAll.SetInfo(IDC_BUTTON_SELALL, this, IDB_SELALL, false);
	m_bcSelAll.SetToolTip(_T("모두 선택")); 
	m_bcUnselAll.SetInfo(IDC_BUTTON_UNSELALL, this, IDB_UNSELALL, false);
	m_bcUnselAll.SetToolTip(_T("모두 선택 해제")); 
	m_bcSelExcept.SetInfo(IDC_BUTTON_SELEXCEPT, this, IDB_SELEXCEPT, false);
	m_bcSelExcept.SetToolTip(_T("선택 항목 반전")); 

	m_bcIconView.SetInfo(IDC_RADIO_LISTATTR1, this, IDB_LARGEICON, false);
	m_bcIconView.SetToolTip(_T("큰 아이콘 보기")); 
	m_bcListView.SetInfo(IDC_RADIO_LISTATTR2, this, IDB_LIST, false);
	m_bcListView.SetToolTip(_T("목록 보기")); 
	m_bcIconView.SetCheck(1); // 기본값

	m_bcRPLToEx.SetBkColor(RGB(255,0,0));
	m_bcRPLToEx.SetInfo(IDC_BUTTON_PICKTOEX, this, IDB_EXPLORER, false);
	m_bcRPLToEx.SetToolTip(_T("외부 도면에서 선택")); 
	m_bcChgToEx.SetBkColor(RGB(255,0,0));
	m_bcChgToEx.SetInfo(IDC_BUTTON_PICK3EX, this, IDB_EXPLORER, false);
	m_bcChgToEx.SetToolTip(_T("외부 도면에서 선택")); 

//	icedPostCommand("blockicon \n"); // 이거도 되긴 되지만 실행이 늦어진다.
	int ret = ads_command(RTSTR, _T("BLOCKICON"), RTSTR, _T("*"), RTNONE); // Document Comtext...   

	ShowCtrlOnTab(0);	//

	m_lcBlock.Init(acdbCurDwg());

	m_cbTextStyle.Init();
	m_cbTextLayer.Init();
	m_cbLineLayer.Init();
	LONG_PTR lOldId = (LONG_PTR)m_cbTextStyle.GetItemData(m_cbTextStyle.GetCurSel()); // 2007.1 x64 Migration
	m_idTextStyle.setFromOldId(lOldId);
	m_strTextLayer = m_cbTextLayer.GetName();
	m_nTextColor = 256; // by layer
	m_dTextHeight = m_cbTextStyle.GetHeight();
	m_strLineLayer = m_cbLineLayer.GetName();
	m_nLineColor = 256;
	SetColorText();
	SetColorLine();

	// initialize tab..
	CTabCtrl* pTab = (CTabCtrl*)GetDlgItem(IDC_TAB_UTIL);
	TC_ITEM tcit;
	tcit.mask = TCIF_TEXT;
	tcit.cchTextMax = 0;
	tcit.iImage = 0;
	tcit.lParam = NULL;
	tcit.pszText = _T("블록 관리"); 
	pTab->InsertItem(0, &tcit);
	tcit.pszText = _T("범례표 작성"); 
	pTab->InsertItem(1, &tcit);
	pTab->SetCurSel(0);

//	ShowCtrlOnTab(0);

	GetConfigData(); // initiate control value.

	UpdateData(FALSE);

	// drag & drop initialization...
	if (FAILED(OleInitialize(NULL))) TRACE(_T("ERROR!! Can't initialize ole\n")); 
//	m_DummyDropTarget.Register(this);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CBlockMgrDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	SetConfigData(); // save control value.

//	CDialog::OnCancel();
	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("_BlockMgr")); 
}

void CBlockMgrDlg::OnButtonInsert() 
{
	// TODO: Add your control notification handler code here

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.   
	icedPostCommand(_T("_CpBlockInsert")); // Document Context에서 수행하기 위한 장치..   
}

void CBlockMgrDlg::OnButtonPurge() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_lcBlock.GetItemCount();
	if (nCount <= 0) return;

	AcDbObjectIdArray idArr;
	for (; nCount>0; nCount--) {
		idArr.append(m_lcBlock.GetBlockId(nCount-1));
	}

	acDocManager->lockDocument(acDocManager->mdiActiveDocument()); // for R15

	AcDbDatabase *pDB = acdbCurDwg();
	if (pDB->purge(idArr) != Acad::eOk) return;

	nCount = idArr.length();
	if (nCount <= 0) return;

	AcDbBlockTableRecord *pRecord;
	for (; nCount>0; nCount--) {
		if (acdbOpenObject(pRecord, idArr[nCount-1], AcDb::kForWrite) != Acad::eOk)
			break;
		pRecord->erase();
		pRecord->close();
	}

	acDocManager->unlockDocument(acDocManager->mdiActiveDocument()); // for R15

	m_lcBlock.UpdateList();
}

void CBlockMgrDlg::OnButtonImport() 
{
	// TODO: Add your control notification handler code here
	CString dwgPath, toName;
//	m_strOpenPath = "D:\\Documents and Settings\\lado\\My Documents\\";
	if (m_strOpenPath.IsEmpty()) m_strOpenPath = acpxLocation(9) + _T("\\"); 

	CPreviewFileDlg openDlg(TRUE, _T("DWG"), _T("*.DWG"),  
		OFN_ALLOWMULTISELECT |
		OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY,
		_T("Drawing(*.DWG)|*.dwg||"), this); 

	openDlg.m_ofn.lpstrInitialDir = m_strOpenPath;
	openDlg.m_ofn.lpstrTitle = _T("가져올 블록 선택");
	openDlg.m_ofn.lpstrFile = new TCHAR[1016]; // 이 값이 에러 안나는 최대 값이다. 
	openDlg.m_ofn.lpstrFile[0] = _T('\0');  
	openDlg.m_ofn.nMaxFile = 1016; // system이 다르면 이 부분에서 문제가 생길 지도...
	openDlg.m_bMultiBlockSelect = TRUE;
	if (openDlg.DoModal() != IDOK) return;
//	if (openDlg.m_strToName.IsEmpty()) {
//		AfxMessageBox("삽입후의 블록명을 명기하여 주십시요.");
//		return;
//	}

	m_strOpenPath = openDlg.GetPathName();

	dwgPath = openDlg.GetPathName();
	toName = openDlg.m_strToName;
	
	CStringList lstTemp;
	POSITION pos = openDlg.GetStartPosition();
	while (pos) lstTemp.AddTail(openDlg.GetNextPathName(pos));

	acDocManager->lockDocument(acDocManager->mdiActiveDocument()); // for R15

	if (lstTemp.GetCount() > 1) {
		pos = lstTemp.GetHeadPosition();
		while (pos) {
			AcDbObjectId idTemp;
			if (!ImportDwgAsBlock(lstTemp.GetNext(pos), NULL, idTemp))
				AfxMessageBox(_T("블럭 가져오기 실패 !"));  
		}
	}
	else {
	
		// multi selection mode...
		AcDbObjectId idTemp;
		if (openDlg.m_strBlockList.GetCount() > 1) {
			POSITION pos = openDlg.m_strBlockList.GetHeadPosition();
			while (pos) {
				if (!ImportBlockInDwg(dwgPath, openDlg.m_strBlockList.GetNext(pos), NULL, idTemp))
					AfxMessageBox(_T("블럭 가져오기 실패 !")); 
			}
		} else if (openDlg.m_strBlockList.GetCount() == 1) {
			if (!ImportBlockInDwg(dwgPath, openDlg.m_strBlock, toName, idTemp))
				AfxMessageBox(_T("블럭 가져오기 실패 !")); 
		} else {
			if (!ImportDwgAsBlock(dwgPath, toName, idTemp))
				AfxMessageBox(_T("블럭 가져오기 실패 !")); 
		}
	/*
		// single selection mode...
		if (!openDlg.m_strBlock.IsEmpty()) {
			AcDbObjectId idTemp;
			if (!ImportBlockInDwg(dwgPath, openDlg.m_strBlock, toName, idTemp))
				AfxMessageBox("블럭 가져오기 실패 !");
		}
		else {
			AcDbObjectId idTemp;
			if (!ImportDwgAsBlock(dwgPath, toName, idTemp))
				AfxMessageBox("블럭 가져오기 실패 !");
		}
	*/
	}

	acDocManager->unlockDocument(acDocManager->mdiActiveDocument()); // for R15

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("blockicon"));  

	m_lcBlock.UpdateList();
}

void CBlockMgrDlg::OnButtonDelete() 
{
	// TODO: Add your control notification handler code here
	UINT nCount = m_lcBlock.GetSelectedCount();
	if (nCount <= 0) {
		AfxMessageBox(_T("먼저 블럭을 선택하시기 바랍니다.")); 
		return;
	}

	acDocManager->lockDocument(acDocManager->mdiActiveDocument()); // for R15

	int nIndex = m_lcBlock.GetNextItem(-1, LVNI_SELECTED);
	while (nIndex >= 0) {
		if (!DeleteBlockDef(m_lcBlock.GetBlockId(nIndex))) break;
		nIndex = m_lcBlock.GetNextItem(nIndex, LVNI_SELECTED);
	}

	acDocManager->unlockDocument(acDocManager->mdiActiveDocument()); // for R15

	m_lcBlock.UpdateList();

	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, _T('^'), 0);  
	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_BACK, 0); // regen 대용..
}

void CBlockMgrDlg::OnRadioRplFrom() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	OnRadioCommon();

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnRadioRplTo() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	OnRadioCommon();

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnRadioChgTo() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	OnRadioCommon();

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnRadioCommon() 
{
	// TODO: Add your control notification handler code here
	m_bIgnoreChg = TRUE;

	if (m_rSelFlag) {
		m_lcBlock.ModifyStyle(0, LVS_SINGLESEL);
		m_bcSelAll.EnableWindow(FALSE);
		m_bcSelExcept.EnableWindow(FALSE);
		m_bcUnselAll.EnableWindow(FALSE);
	} else {
		m_lcBlock.ModifyStyle(LVS_SINGLESEL, 0);
		m_bcSelAll.EnableWindow(TRUE);
		m_bcSelExcept.EnableWindow(TRUE);
		m_bcUnselAll.EnableWindow(TRUE);
	}

	int nCount = m_lcBlock.GetItemCount();
	if (nCount <= 0) return;
	for (; nCount>0; nCount--)
		m_lcBlock.SetItemState(nCount-1, 0, LVIS_SELECTED);

	CString strEdit;
	AcDbObjectId idEdit;
	AcDbObjectIdArray idArrEdit;
	switch (m_rSelFlag) {
	case 0: strEdit = m_strRPLFrom; idArrEdit = m_idArrRPLFrom; break;
	case 1: strEdit = m_strRPLTo; idEdit = m_idRPLTo; break;
	case 2: strEdit = m_strChgTo; idEdit = m_idChgTo; break;
	}

	if (!strEdit.IsEmpty()) {
		if (m_rSelFlag) {
			int nIndex = m_lcBlock.FindItemWithBlockId(idEdit);
			m_lcBlock.SetItemState(nIndex, LVIS_SELECTED, LVIS_SELECTED);
		}
		else {
			nCount = idArrEdit.length();
			for (int i=0; i<nCount; i++) {
				int nIndex = m_lcBlock.FindItemWithBlockId(idArrEdit[i]);
				m_lcBlock.SetItemState(nIndex, LVIS_SELECTED, LVIS_SELECTED);
			}
		}
	}

	m_bIgnoreChg = FALSE;
}

void CBlockMgrDlg::OnButtonPickfrom() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_rSelFlag != 0) m_rSelFlag = 0;
/*
	AcDbObjectIdArray idArray;
	ShowWindow(SW_HIDE);
	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	int ret = CpSSGet("교체될 블록 정의 선택...", idArray);
	ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		int count = idArray.length();
		for (int i=0; i<count; i++) {
			char buf[128];
			AcDbObjectId idBlkDef;
			if (GetBlockDefName(idArray[i], idBlkDef, buf) &&
				!m_idArrRPLFrom.contains(idBlkDef)) {
				m_idArrRPLFrom.append(idBlkDef);
				if (!m_strRPLFrom.IsEmpty()) m_strRPLFrom += ";";
				m_strRPLFrom += buf;
			}
		}

		OnRadioCommon();
	}
*/
	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("_CpButtonPickFrom"));  

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonPickto() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_rSelFlag != 1) m_rSelFlag = 1;
/*
	AcDbObjectId idObj;
	ShowWindow(SW_HIDE);
	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	int ret = CpEntSel("교체할 블록 정의 선택...", idObj);
	ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		char buf[128];
		AcDbObjectId idBlkDef;
		if (GetBlockDefName(idObj, idBlkDef, buf)) {
			m_strRPLTo = buf;
			m_idRPLTo = idBlkDef;
		}

		OnRadioCommon();
	}
*/
	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("_CpButtonPickTo"));  

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonPicktoex() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_rSelFlag != 1) m_rSelFlag = 1;

	CString dwgPath, toName;
//	m_strOpenPath = "D:\\Documents and Settings\\lado\\My Documents\\";
	if (m_strOpenPath.IsEmpty()) m_strOpenPath = acpxLocation(9) + _T("\\"); 

	CPreviewFileDlg openDlg(TRUE, _T("DWG"), _T("*.DWG"),  
		OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY,
		_T("Drawing(*.DWG)|*.dwg||"), NULL); 

	openDlg.m_ofn.lpstrInitialDir = m_strOpenPath;
	openDlg.m_ofn.lpstrTitle = _T("교체할 블록 선택");
	if (openDlg.DoModal() != IDOK) return;
	if (openDlg.m_strToName.IsEmpty()) {
		AfxMessageBox(_T("삽입후의 블록명을 명기하여 주십시요.")); 
		return;
	}

	m_strOpenPath = openDlg.GetPathName();

	m_strRPLToPath = openDlg.GetPathName();
	m_strRPLTo = openDlg.m_strToName;
	m_strRPLToBlock = openDlg.m_strBlock;

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonSelBR() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_rSelFlag != -1) m_rSelFlag = -1;
/*
	AcDbObjectIdArray idArray;
	ShowWindow(SW_HIDE);
	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	int ret = CpSSGet("변경될 블록 참조 선택...", idArray);
	ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		m_nSelCnt = idArray.length();
		m_idArrChgFrom = idArray;

		OnRadioCommon();
	}
*/
	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("_CpButtonSelBR"));  

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonPick3() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_rSelFlag != 2) m_rSelFlag = 2;
/*
	AcDbObjectId idObj;
	ShowWindow(SW_HIDE);
	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	int ret = CpEntSel("변경할 블록 정의 선택...", idObj);
	ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		char buf[128];
		AcDbObjectId idBlkDef;
		if (GetBlockDefName(idObj, idBlkDef, buf)) {
			m_strChgTo = buf;
			m_idChgTo = idBlkDef;
		}

		OnRadioCommon();
	}
*/
	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.   
	icedPostCommand(_T("_CpButtonPick3")); 

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonPick3ex() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if (m_rSelFlag != 2) m_rSelFlag = 2;

	CString dwgPath, toName;
//	m_strOpenPath = "D:\\Documents and Settings\\lado\\My Documents\\";
	if (m_strOpenPath.IsEmpty()) m_strOpenPath = acpxLocation(9) + _T("\\"); 

	CPreviewFileDlg openDlg(TRUE, _T("DWG"), _T("*.DWG"),   
		OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY,
		_T("Drawing(*.DWG)|*.dwg||"), NULL);  

	openDlg.m_ofn.lpstrInitialDir = m_strOpenPath;
	openDlg.m_ofn.lpstrTitle = _T("변경할 블록 선택");
	if (openDlg.DoModal() != IDOK) return;
	if (openDlg.m_strToName.IsEmpty()) {
		AfxMessageBox(_T("삽입후의 블록명을 명기하여 주십시요."));  
		return;
	}

	m_strOpenPath = openDlg.GetPathName();

	m_strChgToPath = openDlg.GetPathName();
	m_strChgTo = openDlg.m_strToName;
	m_strChgToBlock = openDlg.m_strBlock;

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonReplace() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if (m_strRPLFrom.IsEmpty() || m_strRPLTo.IsEmpty()) {
		AfxMessageBox(_T("선택된 블록이 없습니다. 검토 후 다시 시도하시기 바랍니다."));  
	}
	else {
		if (m_strRPLTo.Find(_T(";")) >= 0) {  
			AfxMessageBox(_T("블록 선택이 잘못 되었습니다. 다시 시도하시기 바랍니다."));  
			m_strRPLTo.Empty();
			UpdateData(FALSE);
			return;
		}

		acDocManager->lockDocument(acDocManager->mdiActiveDocument());
		if (!m_strRPLTo.IsEmpty() && m_idRPLTo == AcDbObjectId::kNull) {
			if (m_strRPLToBlock.IsEmpty()) {
				if (!ImportDwgAsBlock(m_strRPLToPath, m_strRPLTo, m_idRPLTo)) {
					AfxMessageBox(_T("교체 작업 실패 !"));  
					return;
				}
			} else {
				if (!ImportBlockInDwg(m_strRPLToPath, m_strRPLToBlock, m_strRPLTo, m_idRPLTo)) {
					AfxMessageBox(_T("교체 작업 실패 !"));  
					return;
				}
			}
		}

		for (int i=0; i<m_idArrRPLFrom.length(); i++) {
			if (!ReplaceBlockDef(m_idArrRPLFrom[i], m_idRPLTo)) {
				AfxMessageBox(_T("교체 작업 실패 !"));  
				break;
			}
		}
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());

		OnButtonRefresh();

		acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, _T('^'), 0);  
		acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_BACK, 0); // regen 대용..
		//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
		//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	    //acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
		acedGetAcadDwgView()->SetFocus();
	}

	m_strRPLFrom.Empty();
	while (!m_idArrRPLFrom.isEmpty()) m_idArrRPLFrom.removeLast();
	m_strRPLTo.Empty();
	m_idRPLTo = AcDbObjectId::kNull;
	m_strRPLToPath.Empty();
	m_strRPLToBlock.Empty();
	m_rSelFlag = -1;
	m_lcBlock.ModifyStyle(LVS_SINGLESEL, 0);
	m_lcBlock.UpdateList();

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonChange() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if (m_nSelCnt <= 0 || m_strChgTo.IsEmpty()) {
		AfxMessageBox(_T("선택된 블록이 없습니다. 검토 후 다시 시도하시기 바랍니다.")); 
	}
	else {
		if (m_strChgTo.Find(_T(";")) >= 0) {  
			AfxMessageBox(_T("블록 선택이 잘못 되었습니다. 다시 시도하시기 바랍니다."));  
			m_strChgTo.Empty();
			UpdateData(FALSE);
			return;
		}

		acDocManager->lockDocument(acDocManager->mdiActiveDocument());
		if (!m_strChgTo.IsEmpty() && m_idChgTo == AcDbObjectId::kNull) {
			if (m_strChgToBlock.IsEmpty()) {
				if (!ImportDwgAsBlock(m_strChgToPath, m_strChgTo, m_idChgTo)) {
					AfxMessageBox(_T("변경 작업 실패 !"));  
					return;   
				}
			} else {
				if (!ImportBlockInDwg(m_strChgToPath, m_strChgToBlock, m_strChgTo, m_idChgTo)) {
					AfxMessageBox(_T("변경 작업 실패 !"));  
					return;
				}
			}
		}

		for (int i=0; i<m_idArrChgFrom.length(); i++) {
			if (!ModifyBlockRef(m_idArrChgFrom[i], m_idChgTo)) {
				AfxMessageBox(_T("변경 작업 실패 !"));  
				break; 
			}
		}
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());

		acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, _T('^'), 0);  
		acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_BACK, 0); // regen 대용..
	//	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	}

	m_nSelCnt = 0;
	while (!m_idArrChgFrom.isEmpty()) m_idArrChgFrom.removeLast();
	m_strChgTo.Empty();
	m_idChgTo = AcDbObjectId::kNull;
	m_strChgToPath.Empty();
	m_strChgToBlock.Empty();
	m_rSelFlag = -1;
	m_lcBlock.ModifyStyle(LVS_SINGLESEL, 0);
	m_lcBlock.UpdateList();

	UpdateData(FALSE);
}

void CBlockMgrDlg::OnButtonSelAll() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_lcBlock.GetItemCount();
	if (nCount < 1) return;

	for (; nCount>0; nCount--)
		m_lcBlock.SetItemState(nCount-1, LVIS_SELECTED, LVIS_SELECTED);
}

void CBlockMgrDlg::OnButtonUnselAll() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_lcBlock.GetItemCount();
	if (nCount < 1) return;

	for (; nCount>0; nCount--)
		m_lcBlock.SetItemState(nCount-1, 0, LVIS_SELECTED);
}

void CBlockMgrDlg::OnButtonSelExcept() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_lcBlock.GetItemCount();
	if (nCount < 1) return;

	for (; nCount>0; nCount--) {
		UINT nState = m_lcBlock.GetItemState(nCount-1, LVIS_SELECTED);
		m_lcBlock.SetItemState(nCount-1, nState^LVIS_SELECTED, LVIS_SELECTED);
	}
}

void CBlockMgrDlg::OnRadioListAttr1() 
{
	// TODO: Add your control notification handler code here
	m_lcBlock.ModifyStyle(LVS_TYPEMASK, LVS_ICON);

//	OnButtonRefresh(); // 여기서 이걸 할 수도 있지만, 그에 따른 속도 저하도 감안을..
}

void CBlockMgrDlg::OnRadioListAttr2() 
{
	// TODO: Add your control notification handler code here
//	m_lcBlock.ModifyStyle(LVS_TYPEMASK, LVS_LIST);
	m_lcBlock.ModifyStyle(LVS_TYPEMASK, LVS_REPORT);

//	OnButtonRefresh(); // 여기서 이걸 할 수도 있지만, 그에 따른 속도 저하도 감안을..
}

void CBlockMgrDlg::OnButtonRefresh() 
{
	// TODO: Add your control notification handler code here
	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("blockicon")); // application context...  

	m_lcBlock.Init(acDocManager->curDocument()->database()); // 현재 도면이 바뀔 수 있다.
}

void CBlockMgrDlg::OnItemchangedListBlock(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	if (m_bIgnoreChg || pNMListView->uChanged != LVIF_STATE) {
		*pResult = 0;
		return;
	}

	UINT uOld = pNMListView->uOldState;
	UINT uNew = pNMListView->uNewState;
	if (!((uNew^uOld)&LVIS_SELECTED)) {
		*pResult = 0;
		return;
	}

	UpdateData(TRUE);

//	UINT nCount = m_lcBlock.GetSelectedCount();
	CString temp(_T(""));  
	AcDbObjectId idTemp;
	AcDbObjectIdArray idArr;

	int nIndex = m_lcBlock.GetNextItem(-1, LVNI_SELECTED);
	while (nIndex >= 0) {
		temp += m_lcBlock.GetBlockName(nIndex);
		idTemp = m_lcBlock.GetBlockId(nIndex);
		idArr.append(idTemp);

		nIndex = m_lcBlock.GetNextItem(nIndex, LVNI_SELECTED);
		if (nIndex >= 0) temp += _T(";");   
	}  

	switch (m_rSelFlag) {
	case 0: m_strRPLFrom = temp; m_idArrRPLFrom = idArr; break;
	case 1: m_strRPLTo = temp; m_idRPLTo = idTemp; break;
	case 2: m_strChgTo = temp; m_idChgTo = idTemp; break;
	}

	UpdateData(FALSE);
	
	*pResult = 0;
}

void CBlockMgrDlg::OnSelchangeTabUtil(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	int nTab = TabCtrl_GetCurSel(pNMHDR->hwndFrom);
	ShowCtrlOnTab(nTab);
	
	*pResult = 0;
}

void CBlockMgrDlg::ShowCtrlOnTab(int nTab)
{
	UpdateData(TRUE);

	if (nTab == 0) {
		if (m_rSelFlag) {
			m_lcBlock.ModifyStyle(0, LVS_SINGLESEL);
			m_bcSelAll.EnableWindow(FALSE);
			m_bcSelExcept.EnableWindow(FALSE);
			m_bcUnselAll.EnableWindow(FALSE);
		} else {
			m_lcBlock.ModifyStyle(LVS_SINGLESEL, 0);
			m_bcSelAll.EnableWindow(TRUE);
			m_bcSelExcept.EnableWindow(TRUE);
			m_bcUnselAll.EnableWindow(TRUE);
		}

		GetDlgItem(IDC_BUTTON_IMPORT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_DELETE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_INSERT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_PURGE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_EXCHANGE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO_RPLFROM)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RPLFROM)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_PICKFROM)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO_RPLTO)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_RPLTO)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_PICKTO)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_PICKTOEX)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_REPLACE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_MODIFY)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_SELBR)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_SELCNT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_SELCNTTEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO_CHGTO)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_CHGTO)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_PICK3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_PICK3EX)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_CHANGE)->ShowWindow(SW_SHOW);

	//	GetDlgItem(IDC_STATIC_LISTOPTION)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_SELECTION)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_ALL)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_CHECK_NESTED)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_STATIC_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_STATIC_STYLE_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_COMBO_STYTLE_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_STATIC_HEIGHT_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_EDIT_HEIGHT_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_STATIC_LAYER_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_COMBO_LAYER_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_STATIC_COLOR_TITLE)->ShowWindow(SW_HIDE);
	//	GetDlgItem(IDC_BTN_COLOR_TITLE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_LAYER_LINE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_LAYER_LINE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_COLOR_LINE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_COLOR_LINE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_STYLE_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_STYTLE_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_HEIGHT_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_HEIGHT_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_LAYER_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_LAYER_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_COLOR_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_COLOR_TEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_DRAWTABLE)->ShowWindow(SW_HIDE);
	}
	else if (nTab == 1) {
		m_lcBlock.ModifyStyle(LVS_SINGLESEL, 0);
		m_bcSelAll.EnableWindow(TRUE);
		m_bcSelExcept.EnableWindow(TRUE);
		m_bcUnselAll.EnableWindow(TRUE);

		GetDlgItem(IDC_BUTTON_IMPORT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_DELETE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_INSERT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_PURGE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_EXCHANGE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_RPLFROM)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_RPLFROM)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_PICKFROM)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_RPLTO)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_RPLTO)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_PICKTO)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_PICKTOEX)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_REPLACE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_MODIFY)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_SELBR)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_SELCNT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_SELCNTTEXT)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_CHGTO)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_CHGTO)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_PICK3)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_PICK3EX)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BUTTON_CHANGE)->ShowWindow(SW_HIDE);

	//	GetDlgItem(IDC_STATIC_LISTOPTION)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO_SELECTION)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO_ALL)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_CHECK_NESTED)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_STATIC_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_STATIC_STYLE_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_COMBO_STYTLE_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_STATIC_HEIGHT_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_EDIT_HEIGHT_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_STATIC_LAYER_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_COMBO_LAYER_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_STATIC_COLOR_TITLE)->ShowWindow(SW_SHOW);
	//	GetDlgItem(IDC_BTN_COLOR_TITLE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_LAYER_LINE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_COMBO_LAYER_LINE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_COLOR_LINE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_COLOR_LINE)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_STYLE_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_COMBO_STYTLE_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_HEIGHT_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_HEIGHT_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_LAYER_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_COMBO_LAYER_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_STATIC_COLOR_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_COLOR_TEXT)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BUTTON_DRAWTABLE)->ShowWindow(SW_SHOW);
	}

	UpdateData(FALSE);
}

LRESULT CBlockMgrDlg::OnStyleSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;

	AcDbObjectId styleId;
	styleId.setFromOldId((LONG_PTR)m_cbTextStyle.GetItemData(nIndex)); // 2007.1 x64 Migration
	m_idTextStyle = styleId;

	AcDbTextStyleTableRecord *pRecord;
	if (acdbOpenObject(pRecord, styleId, AcDb::kForRead) == Acad::eOk) {
		m_dTextHeight = pRecord->textSize();
		pRecord->close();
	}

	return 1L;
}

LRESULT CBlockMgrDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;
	int nLayerColor;

	if ((UINT)wParam == IDC_COMBO_LAYER_TEXT) {
		nLayerColor = m_cbTextLayer.GetSelLayerColor();

		m_strTextLayer = m_cbTextLayer.GetName();
		m_bcTextColor.SetBkColor(AcadRgb(nLayerColor));
		m_bcTextColor.SetWindowText(_T("ByLayer"));
		m_nTextColor = 256;
	}
	else if ((UINT)wParam == IDC_COMBO_LAYER_LINE) {
		nLayerColor = m_cbLineLayer.GetSelLayerColor();

		m_strLineLayer = m_cbLineLayer.GetName();
		m_bcLineColor.SetBkColor(AcadRgb(nLayerColor));
		m_bcLineColor.SetWindowText(_T("ByLayer"));
		m_nLineColor = 256;
	}

	return 1L;
}

void CBlockMgrDlg::SetColorText()
{
	int nLayerColor = m_cbTextLayer.GetSelLayerColor();

	m_bcTextColor.SetWindowText(AcadColorText(m_nTextColor, TRUE));

	if (m_nTextColor == 256) m_bcTextColor.SetBkColor(AcadRgb(nLayerColor));
//	else if (m_nTextColor == 0) m_bcTextColor.SetBkColor(AcadRgb(m_nBlockColor));
	else m_bcTextColor.SetBkColor(AcadRgb(m_nTextColor));
}

void CBlockMgrDlg::SetColorLine()
{
	int nLayerColor = m_cbLineLayer.GetSelLayerColor();

	m_bcLineColor.SetWindowText(AcadColorText(m_nLineColor, TRUE));

	if (m_nLineColor == 256) m_bcLineColor.SetBkColor(AcadRgb(nLayerColor));
//	else if (m_nLineColor == 0) m_bcLineColor.SetBkColor(AcadRgb(m_nBlockColor));
	else m_bcLineColor.SetBkColor(AcadRgb(m_nLineColor));
}

void CBlockMgrDlg::OnButtonColorText() 
{
	// TODO: Add your control notification handler code here
	int color = m_nTextColor;
	int nLayerColor = m_cbTextLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;
//	if (!ColorSelect((UINT&)color, TRUE, nLayerColor, m_nBlockColor)) return;

	m_nTextColor = color;
	SetColorText();
}

void CBlockMgrDlg::OnButtonColorLine() 
{
	// TODO: Add your control notification handler code here
	int color = m_nLineColor;
	int nLayerColor = m_cbLineLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;
//	if (!ColorSelect((UINT&)color, TRUE, nLayerColor, m_nBlockColor)) return;

	m_nLineColor = color;
	SetColorLine();
}

void CBlockMgrDlg::OnButtonDrawTable() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nCount = m_lcBlock.GetItemCount();
	if (nCount < 1) {
		AfxMessageBox(_T("현재 도면에 블록이 없습니다."));  
		return;
	}

	if (m_nListOption==0) {
		if (m_lcBlock.GetSelectedCount() < 1) {
			AfxMessageBox(_T("선택된 블록이 없습니다."));  
			return;
		}

		int nIndex = m_lcBlock.GetNextItem(-1, LVNI_SELECTED);
		while (nIndex >= 0) {
			idarrBlkDef.append(m_lcBlock.GetBlockId(nIndex));

			nIndex = m_lcBlock.GetNextItem(nIndex, LVNI_SELECTED);
		}
	}
	else if (m_nListOption==1) {
		for (int i=0; i<nCount; i++) {
			idarrBlkDef.append(m_lcBlock.GetBlockId(i));
		}
	}

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.   
	icedPostCommand(_T("_CpButtonDrawTable")); // Document Context에서 수행하기 위한 장치..   
}

BOOL CBlockMgrDlg::GetConfigData()
{
	CpCoVariable varListOption(_T("CpBlockMgr\\RadioListOption"), false); 
	if (varListOption.Type()) m_nListOption = (int)varListOption;
	CpCoVariable varNested(_T("CpBlockMgr\\CheckNested"), false); 
	if (varNested.Type()) m_bNested = (int)varNested;
	CpCoVariable varTextHeight(_T("CpBlockMgr\\ListTextHeight"), false); 
	if (varTextHeight.Type()) m_dTextHeight = (double)varTextHeight;
	CpCoVariable varLastBlockPath(_T("CpBlockMgr\\LastBlockPath"), false); 
	if (varLastBlockPath.Type() && _tcslen(varLastBlockPath)>0) 
		m_strOpenPath = (const TCHAR*)varLastBlockPath; 

	UpdateData(FALSE);
	return TRUE;
}

BOOL CBlockMgrDlg::SetConfigData()
{
	UpdateData(TRUE);

	CpCoVariable varListOption(_T("CpBlockMgr\\RadioListOption"), false);  
	varListOption = m_nListOption;
	CpCoVariable varNested(_T("CpBlockMgr\\CheckNested"), false);  
	varNested = (int)m_bNested;
	CpCoVariable varTextHeight(_T("CpBlockMgr\\ListTextHeight"), false); 
	varTextHeight = m_dTextHeight;
	if (m_strOpenPath.IsEmpty()) {
		CpCoVariable varLastBlockPath(_T("CpBlockMgr\\LastBlockPath"), false);  
		varLastBlockPath = (const TCHAR*)m_strOpenPath;  
	}

	return TRUE;
}

void CBlockMgrDlg::OnBegindragListBlock(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	*pResult = 0;

	if (pNMListView->iSubItem != 0) return;

	CString blockname = m_lcBlock.GetBlockName(pNMListView->iItem);
	COleDataSource *pSource = generateDataSource(blockname);
	CMyOverrideDropTarget myDT;
	CDropSource myDS;

	// Start overriding AutoCAD's Droptarget
	if (!acedStartOverrideDropTarget(&myDT))
		TRACE(_T("Error in overriding Custom drop target!\n"));  

	DROPEFFECT dwEffect = pSource->DoDragDrop(DROPEFFECT_NONE | DROPEFFECT_MOVE | DROPEFFECT_COPY, NULL, &myDS);

	// End overriding AutoCAD default droptarget
	if (!acedEndOverrideDropTarget(&myDT))
		TRACE(_T("Error in ending override drop target\n"));  

	delete pSource;
}

COleDataSource* CBlockMgrDlg::generateDataSource(const CString& blockname)
{
    COleDataSource* pSource = new COleDataSource();

    HGLOBAL temp = ::GlobalAlloc(GHND, blockname.GetLength()+1);
    TCHAR *data = (TCHAR*) ::GlobalLock(temp);  
    _tcscpy(data, blockname);  
    ::GlobalUnlock(temp);
    pSource->CacheGlobalData(CF_TEXT, temp);
    
    return pSource;                               
}
