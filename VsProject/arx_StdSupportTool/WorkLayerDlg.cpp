// WorkLayerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WorkLayerDlg.h"
#include "AcadColor.h"

#include "LineTypeDlg.h"
#include "LineWeightDlg.h"
#include "UnStdLayerPropDlg.h"

void ads_regen();

IMPLEMENT_DYNAMIC(WorkLayerDlg, CDialog)

void sdtRefreshDisplay()
{ 
 applyCurDwgLayerTableChanges();

 actrTransactionManager->queueForGraphicsFlush();
 actrTransactionManager->flushGraphics();
 acedUpdateDisplay();
 
 ::SetFocus(adsw_acadMainWnd()); 
}

WorkLayerDlg::WorkLayerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(WorkLayerDlg::IDD, pParent)
{
	m_nDelta = 0;
}

WorkLayerDlg::~WorkLayerDlg()
{
}

void WorkLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRIDCTRL, m_GridCtrl);
	DDX_Control(pDX, IDC_TREE_GROUP, m_TreeCtrl);
	DDX_Control(pDX, IDC_BTN_CUR, m_BtnCur);
	DDX_Control(pDX, IDC_BTN_OFF, m_BtnOff);
	DDX_Control(pDX, IDC_BTN_FREEZE, m_BtnFre);
	DDX_Control(pDX, IDC_BTN_LOCK, m_BtnLoc);
}


BEGIN_MESSAGE_MAP(WorkLayerDlg, CDialog)
	ON_WM_SIZE()
	ON_MESSAGE(DWG_CHANGE_MESSAGE, OnDwgChangeMessage)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE_GROUP, OnTvnSelchangedTreeGroup)
	ON_NOTIFY(NM_DBLCLK, IDC_GRIDCTRL, OnGridDblClick) 
	ON_BN_CLICKED(IDC_BTN_CUR, OnBnClickedBtnCur)
	ON_BN_CLICKED(IDC_BTN_OFF, OnBnClickedBtnOff)
	ON_BN_CLICKED(IDC_BTN_FREEZE, OnBnClickedBtnFreeze)
	ON_BN_CLICKED(IDC_BTN_LOCK, OnBnClickedBtnLock)
	ON_BN_CLICKED(IDC_BTN_MOD, OnBnClickedBtnMod)
	ON_BN_CLICKED(IDC_BTN_ADD, OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_DEL, OnBnClickedBtnDel)
END_MESSAGE_MAP()

///////////////////////////////////////////////////////////////////
// 도면이 바뀌었을때 옵션 리스트 갱신
LRESULT WorkLayerDlg::OnDwgChangeMessage(WPARAM wParam, LPARAM lParam)
{
	OnTvnSelchangedTreeGroup(NULL, NULL);
	return 1;
}

///////////////////////////////////////////////////////////////////
//Dialog 초기화
BOOL WorkLayerDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Entity 선택 버튼 이미지 설정 
	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnCur.SetBitmapMode(IDB_LAYER_CUR, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnOff.SetBitmapMode(IDB_LAYER_OFF, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnFre.SetBitmapMode(IDB_LAYER_FRE, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnLoc.SetBitmapMode(IDB_LAYER_LOC, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnCur.SetFlat(true);
	m_BtnOff.SetFlat(true);
	m_BtnFre.SetFlat(true);
	m_BtnLoc.SetFlat(true);
	
	// Split 생성
	CRect rc;
	GetDlgItem(IDC_PP_SPLITBAR)->GetWindowRect(rc);
	ScreenToClient(rc);
	m_hSplitBar.Create(WS_CHILD | WS_VISIBLE, rc, this, IDC_PP_SPLITBAR);
	m_hSplitBar.SetRange(90,50, 200);

	//표준 레이어 리스트 로드
	CString strmap = acpxDataLocation(8) + _T("\\") + _T("std_layer.map");
	if(!m_DBList.Load(strmap))
		return FALSE;

	// 레이어 리스트 초기화
	initGridCtrl();
	//트리 설정 
	SetTreeCtrl();

	ReSize();
	return TRUE;  // return TRUE unless you set the focus to a control
}

///////////////////////////////////////////////////////////////////
//트리 컨트롤 초기화 하고 데이터 설정 
void WorkLayerDlg::SetTreeCtrl()
{
	m_TreeImageList.Create(IDB_TREEIMAGE, 16, 0, RGB(255,255,255));
	m_TreeCtrl.SetImageList(&m_TreeImageList, TVSIL_NORMAL);
	
	m_TreeCtrl.makeTree(_T("1"), _T("전체"), 0, 1);
	m_TreeCtrl.makeTree(_T("2"), _T("비표준"), 0, 1);
	m_TreeCtrl.makeTree(_T("3"), _T("표준"), 0, 1);

	int index1 = -1, index2 = -1;
	CString tempGP1 = _T(""), tempGP2 = _T(""), spos = _T("");
	POSITION pos = m_DBList.GetHeadPosition();
	while(pos)
	{
		STDLAY* pLay = m_DBList.GetAt(pos);
		if(pLay){
			if(pLay->sGroup1 != tempGP1){
				spos.Format(_T("3%d"), ++index1);
				m_TreeCtrl.makeTree(spos, pLay->sGroup1, 0, 1);
				tempGP1 = pLay->sGroup1;
				index2 = -1;
			}

			if(pLay->sGroup2 != tempGP2){
				spos.Format(_T("3%d%d"), index1, ++index2);
				m_TreeCtrl.makeTree(spos, pLay->sGroup2, 0, 1);
				tempGP2 = pLay->sGroup2;
			}
		}
		
		m_DBList.GetNext(pos);
	}

	m_TreeCtrl.SelectIndexItem(_T("0"));
}

///////////////////////////////////////////////////////////////////
//레이어 그리드 컨트롤 Header 초기화 
void WorkLayerDlg::initGridCtrl()
{
	m_GridCtrl.EnableDragAndDrop(FALSE);
	m_GridCtrl.EnableTitleTips(FALSE);
	m_GridCtrl.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xFF));

	m_GridCtrl.SetEditable(false);
    m_GridCtrl.SetAutoSizeStyle();
	m_GridCtrl.SetListMode();
    m_GridCtrl.AutoSize();
	m_GridCtrl.SetFixedColumnSelection(FALSE);
	m_GridCtrl.SetCompareFunction(CGridCtrl::pfnCellTextCompare);
	m_GridCtrl.SetHeaderSort();

	m_GridCtrl.SetRowCount(1);
	m_GridCtrl.SetColumnCount(9);
	m_GridCtrl.SetFixedRowCount(1);
	m_GridCtrl.SetFixedColumnCount(0);
	
	m_GridCtrl.SetFixedBkColor(RGB(127, 127, 255));
	m_GridCtrl.SetFixedTextColor(RGB(255, 255, 255));

	m_GridImageList.Create(IDB_GRIDIMAGE, 15, 0, RGB(255,0,255));
	m_GridCtrl.SetImageList(&m_GridImageList);

	GV_ITEM Item;
	TCHAR *	lpszHeaders[] = {_T("도면층"), _T("현재"), _T("켜기"), 
							 _T("동결"), _T("잠금"), _T("색상"), 
							 _T("선종류"), _T("선두께"), _T("표준정보"), NULL };
	int colwidths[] = {120,30,30,30,30,30,50,60,100}; 

	for (int i = 0; ; i++){
		if (lpszHeaders[i] == NULL)
			break;

		Item.mask = GVIF_TEXT;
		Item.row = 0;
		Item.col = i;
		Item.strText = lpszHeaders[i];
		m_GridCtrl.SetColumnWidth(Item.col, colwidths[i]);
		m_GridCtrl.SetItem(&Item);
	}
}

///////////////////////////////////////////////////////////////////
//트리 컨트롤에 선택된 그룹명에 따른 그리드 컨트롤 데이터 설정
void WorkLayerDlg::SetGridCtrl(CString sTreePath)
{
	if(sTreePath.IsEmpty())
		return;

	m_GridCtrl.DeleteNonFixedRows();

	if(acdbCurDwg() == NULL){
		return;
	}

	AcDbLayerTable* pLTable = (AcDbLayerTable*)rg_OpenSymbolTable(_T("LAYER"), false);
	if(pLTable == NULL)
		return;

	CString sStep1 = _T(""), sStep2 = _T(""), sStep3 = _T("");

	RgStringArray slist;
	rg_strsplit(sTreePath, slist, _T(';'), false);
	int istep = slist.Length();
	if(istep == 1){
		sStep1 = slist[0];
	}else if(istep == 2){
		sStep1 = slist[0];
		sStep2 = slist[1];
	}else if(istep == 3){
		sStep1 = slist[0];
		sStep2 = slist[1];
		sStep3 = slist[2];
	}else{
		pLTable->close();
		return;
	}

	m_GridCtrl.LockWindowUpdate();

	AcDbLayerTableIterator *pLIterator;
	pLTable->newIterator(pLIterator);
	
	if(sStep1 == _T("전체")){	
		for( ; !pLIterator->done(); pLIterator->step()){
			AcDbLayerTableRecord *pLTableRecord;
			pLIterator->getRecord(pLTableRecord, AcDb::kForRead);
			GridAddRow(pLTableRecord);
			pLTableRecord->close();
		}
	}else if(sStep1 == _T("비표준")){
		for( ; !pLIterator->done(); pLIterator->step()){
			AcDbLayerTableRecord *pLTableRecord;
			pLIterator->getRecord(pLTableRecord, AcDb::kForRead);
			TCHAR* sName;
			pLTableRecord->getName(sName);
			if(!m_DBList.HasData(sName, _T("")))	
				GridAddRow(pLTableRecord);
			pLTableRecord->close();
		}
	}else if(sStep1 == _T("표준")){
		for( ; !pLIterator->done(); pLIterator->step()){
			AcDbLayerTableRecord *pLTableRecord;
			pLIterator->getRecord(pLTableRecord, AcDb::kForRead);

			TCHAR* sName;
			pLTableRecord->getName(sName);
			STDLAY* pLay = m_DBList.GetData(sName);		
			
			if(m_DBList.HasData(sName, _T("")))
			{
			   if(istep==1 || (istep==2 && pLay->sGroup1 == sStep2) ||
				  (istep==3 && pLay->sGroup1 == sStep2 && pLay->sGroup2 == sStep3))
				GridAddRow(pLTableRecord);
			}
			   
			pLTableRecord->close();
		}		
	}

	m_GridCtrl.UnlockWindowUpdate();
	
	delete pLIterator; 
	
	pLTable->close();

	m_GridCtrl.Invalidate();
}

///////////////////////////////////////////////////////////////////
//그리트 컨트롤에 해당 레코드 추가
BOOL WorkLayerDlg::GridAddRow(AcDbLayerTableRecord* pDb)
{
	TCHAR* sName;
	pDb->getName(sName);

	for(int in=1; in<m_GridCtrl.GetRowCount(); in++){
		CString sLayer = m_GridCtrl.GetItemText(in, 0);
		if(sLayer == sName)
			return FALSE;
	}

	int row = m_GridCtrl.InsertRow(NULL);

	CString sNewOn = pDb->isOff() ? STR_LAY_OFF : STR_LAY_ON;
	CString sFreeze = pDb->isFrozen() ? STR_LAY_FRE : STR_LAY_NFRE;
	CString sLock = pDb->isLocked() ? STR_LAY_LOCK : STR_LAY_NLOCK;
	AcCmColor aCol = pDb->color();
	AcDbObjectId ltObjID = pDb->linetypeObjectId();
	AcDb::LineWeight lweight = pDb->lineWeight();

	SetLayerName(row, sName, false);
	m_GridCtrl.SetItemFormat(row, 0, DT_LEFT|DT_VCENTER);

	AcDbObjectId curLayId = acdbCurDwg()->clayer();

	if(pDb->objectId() == curLayId){
		m_GridCtrl.SetItemImage(row, 1, 6);
	    m_GridCtrl.SetItemText(row, 1, STR_LAY_CUR);
	}else{
		m_GridCtrl.SetItemImage(row, 1, 7);
		m_GridCtrl.SetItemText(row, 1, STR_LAY_NOT);
	}
	m_GridCtrl.SetItemFormat(row, 1, DT_LEFT|DT_VCENTER);

	SetLayerOn(row, sNewOn, false);
	m_GridCtrl.SetItemFormat(row, 2, DT_LEFT|DT_VCENTER);

	SetLayerFreeze(row, sFreeze, false);
	m_GridCtrl.SetItemFormat(row, 3, DT_LEFT|DT_VCENTER);

	SetLayerLock(row, sLock, false);
	m_GridCtrl.SetItemFormat(row, 4, DT_LEFT|DT_VCENTER);

	SetLayerColor(row, aCol, false);
	m_GridCtrl.SetItemFormat(row, 4, DT_CENTER|DT_VCENTER);
					
	RgStringArray strArr;
	CString ltname = rg_GetSymbolTableRecordName(ltObjID);
	SetLayerLinetype(row, ltname, strArr, false);
	m_GridCtrl.SetItemFormat(row, 6, DT_LEFT|DT_VCENTER);

	CString lwstr;
	if(lweight == AcDb::kLnWtByLwDefault)
		lwstr = _T("Default");
	else if(lweight != AcDb::kLnWtByBlock && lweight != AcDb::kLnWtByLayer)
		lwstr = rg_strFtos(lweight*0.01, -2);;;
	SetLayerLineWeight(row, lwstr, false);
	m_GridCtrl.SetItemFormat(row, 7, DT_LEFT|DT_VCENTER);

	CString sdoc;
	STDLAY* pLay = m_DBList.GetData(sName);
	sdoc = pLay ?  pLay->sDoc : _T("비표준");
	SetLayerDoc(row, sdoc, false);
	m_GridCtrl.SetItemFormat(row, 8, DT_LEFT|DT_VCENTER);
	
	return TRUE;
}

///////////////////////////////////////////////////////////////////
//팔레트 셋 크기가 변경 되었을때 컨트롤 크기 변경
void WorkLayerDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	
	ReSize();
}

///////////////////////////////////////////////////////////////////
//ESC, Enter Key 무시
BOOL WorkLayerDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN){
		if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
		{
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

///////////////////////////////////////////////////////////////////
// 레이어 이름 설정 
BOOL WorkLayerDlg::SetLayerName(int row, CString sNewName, BOOL isDB)
{
	CString sCurName = m_GridCtrl.GetItemText(row, 0);

	if(isDB){
		rg_SetLayerName(sCurName.GetBuffer(sCurName.GetLength()-1), 
							sNewName.GetBuffer(sNewName.GetLength()-1));
	}
	m_GridCtrl.SetItemText(row, 0, sNewName);

	return TRUE;
}
	
///////////////////////////////////////////////////////////////////
// 현재 레이어 설정 
BOOL WorkLayerDlg::SetLayerCurrent(int row, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);
	CString sOn = m_GridCtrl.GetItemText(row, 2);
	CString sFreez = m_GridCtrl.GetItemText(row, 3);
	
	if(isDB){
		if(sOn == STR_LAY_OFF){
			if(IDYES != rg__MessageBox(this, _T("현재 도면층 끄기"), _T("OFF된 도면층을 현재 도면층으로 설정하려고 합니다. 계속하시겠습니까?"), MB_ICONEXCLAMATION|MB_YESNO))
				return FALSE;
		}
		if(sFreez == STR_LAY_FRE){
			rg_MessageBox(this, _T("현재 도면층 Freeze"), _T("Freeze된 도면층은 현재 도면층으로 설정할 수 없습니다."));
			return FALSE;
		}
		rg_SetCLayer(sName.GetBuffer(sName.GetLength()-1));
	}

	for(int in=1; in<m_GridCtrl.GetRowCount(); in++){
		if(in == row){
			m_GridCtrl.SetItemImage(in, 1, 6);
			m_GridCtrl.SetItemText(in, 1, STR_LAY_CUR);	
		}else{
			m_GridCtrl.SetItemImage(in, 1, 7);
			m_GridCtrl.SetItemText(in, 1, STR_LAY_NOT);
		}
	}

	return TRUE;
}
	
///////////////////////////////////////////////////////////////////
// 레이어 켜기 설정
BOOL WorkLayerDlg::SetLayerOn(int row, CString sNewOn, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);
	CString sCur = m_GridCtrl.GetItemText(row, 1);

	if(sNewOn == STR_LAY_OFF){
		if(isDB){
			if(sCur == STR_LAY_CUR){
				if(IDYES != rg__MessageBox(this, _T("현재 도면층 끄기"), _T("현재 도면층입니다 끄려고합니다. 계속하시겠습니까?"), MB_ICONEXCLAMATION|MB_YESNO))
					return FALSE;
			}
			rg_SetLayerOff(sName.GetBuffer(sName.GetLength()-1), true);
		}
		m_GridCtrl.SetItemImage(row, 2, 1);
	}else{
		if(isDB)
			rg_SetLayerOff(sName.GetBuffer(sName.GetLength()-1), false);
		m_GridCtrl.SetItemImage(row, 2, 0);
	}
	m_GridCtrl.SetItemText(row, 2, sNewOn);

	return TRUE;
}
	
///////////////////////////////////////////////////////////////////
// 레이어 동결 설정 
BOOL WorkLayerDlg::SetLayerFreeze(int row, CString sFreeze, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);
	CString sCur = m_GridCtrl.GetItemText(row, 1);

	if(sFreeze == STR_LAY_FRE){
		if(isDB){
			if(sCur == STR_LAY_CUR){
				rg_MessageBox(this, _T("현재 도면층 Freeze"), _T("현재 도면층은 Freeze 할 수 없습니다."));
				return FALSE;
			}
			rg_SetLayerFreez(sName.GetBuffer(sName.GetLength()-1), true);
		}
		m_GridCtrl.SetItemImage(row, 3, 3);
	}else{
		if(isDB)
			rg_SetLayerFreez(sName.GetBuffer(sName.GetLength()-1), false);
		m_GridCtrl.SetItemImage(row, 3, 2);
	}
	m_GridCtrl.SetItemText(row, 3, sFreeze);

	return TRUE;
}



///////////////////////////////////////////////////////////////////
// 레이어 잠금 설정 
BOOL WorkLayerDlg::SetLayerLock(int row, CString sLock, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);

	resbuf prelaylock, laylock;
	if(sLock == STR_LAY_LOCK){
		if(isDB){
			rg_SetLayerLock(sName.GetBuffer(sName.GetLength()-1), true);
			
			acedGetVar(_T("LAYLOCKFADECTL"), &prelaylock);
			laylock = prelaylock;
			laylock.resval.rint = 0;
			acedSetVar(_T("LAYLOCKFADECTL"), &laylock);
			acedSetVar(_T("LAYLOCKFADECTL"), &prelaylock);
		}
		m_GridCtrl.SetItemImage(row, 4, 5);
	}else{
		if(isDB){
			rg_SetLayerLock(sName.GetBuffer(sName.GetLength()-1), false);
			
			acedGetVar(_T("LAYLOCKFADECTL"), &prelaylock);
			laylock = prelaylock;
			laylock.resval.rint = 0;
			acedSetVar(_T("LAYLOCKFADECTL"), &laylock);
			acedSetVar(_T("LAYLOCKFADECTL"), &prelaylock);
		}
		m_GridCtrl.SetItemImage(row, 4, 4);
	}
	m_GridCtrl.SetItemText(row, 4, sLock);

	return TRUE;
}

///////////////////////////////////////////////////////////////////
// 레이어 색상 설정 
BOOL WorkLayerDlg::SetLayerColor(int row, CString sColor, BOOL isDB)
{
	int color = rg_atoi(sColor);
	CString sName = m_GridCtrl.GetItemText(row, 0);

	if(isDB)
		rg_SetLayerColor(sName.GetBuffer(sName.GetLength()-1), color);
				
	COLORREF rgb = AcadRgb(color);
	m_GridCtrl.SetItemBkColour(row, 5, rgb);
	m_GridCtrl.SetItemFgColour(row, 5, CompleRgb(rgb));
	m_GridCtrl.SetItemText(row, 5, sColor);

	return TRUE;
}

///////////////////////////////////////////////////////////////////
// 레이어 색상 설정 
BOOL WorkLayerDlg::SetLayerColor(int row, AcCmColor AcCol, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);

	if(isDB){
		Acad::ErrorStatus   es;

		AcDbLayerTable *pLayerTable;
		AcDbLayerTableRecord *pRec;

		rg_LockEnable();

		acdbCurDwg()->getLayerTable(pLayerTable, AcDb::kForWrite);

		if(pLayerTable->has(sName)==Adesk::kTrue) {
			if((es = pLayerTable->getAt(sName, pRec, AcDb::kForWrite, Adesk::kFalse))== Acad::eOk){/*const*/;
				pRec->setColor(AcCol);
				pRec->close();
			}
		}
		pLayerTable->close();	

		rg_LockDisable(); 	
	}
	
	COLORREF rgb;
	CString sColor;
	AcCmEntityColor::ColorMethod cMethod = AcCol.colorMethod();
	switch(cMethod){
		case AcCmEntityColor::kByColor:
			rgb = RGB(AcCol.red(), AcCol.green(), AcCol.blue());
			sColor = AcCol.colorNameForDisplay();
			break;
		case AcCmEntityColor::kByACI:
			rgb = AcadRgb(AcCol.colorIndex());
			sColor = rg_itoa(AcCol.colorIndex());
			break;
		default:
			break;
	}

	m_GridCtrl.SetItemBkColour(row, 5, rgb);
	m_GridCtrl.SetItemFgColour(row, 5, CompleRgb(rgb));
	m_GridCtrl.SetItemText(row, 5, sColor);

	return TRUE;
}
	
///////////////////////////////////////////////////////////////////
// 레이어 라인타입 설정 
BOOL WorkLayerDlg::SetLayerLinetype(int row, CString sLinetype, RgStringArray ltypePathList, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);
	AcDbObjectId linetypeId;

	if(ltypePathList.Length() > 0){
		linetypeId = rg_LoadLineType(sLinetype.GetBuffer(sLinetype.GetLength()-1), ltypePathList); 	
	}else
		linetypeId = rg_GetSymbolObjectId(_T("LINETYPE"), sLinetype);

	if(linetypeId != NULL){
		if(isDB)
			rg_SetLayerLineType(sName.GetBuffer(sName.GetLength()-1), linetypeId);
		m_GridCtrl.SetItemText(row, 6, sLinetype);
	}

	return TRUE;
}
	
///////////////////////////////////////////////////////////////////
// 레이어 라인 두께 설정 
BOOL WorkLayerDlg::SetLayerLineWeight(int row, CString sLineWeight, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);

	AcDb::LineWeight lw = rg_GetLineWiehgt(sLineWeight);
	if(isDB)
		rg_SetLayerLineWeight(sName.GetBuffer(sName.GetLength()-1), lw);
	m_GridCtrl.SetItemText(row, 7, sLineWeight);

	return TRUE;
}
	
///////////////////////////////////////////////////////////////////
// 레이어 기타 설명 설정 
BOOL WorkLayerDlg::SetLayerDoc(int row, CString sDoc, BOOL isDB)
{
	CString sName = m_GridCtrl.GetItemText(row, 0);

	m_GridCtrl.SetItemText(row, 8, sDoc);

	return TRUE;
}

///////////////////////////////////////////////////////////////////
// 레이어 설정 
BOOL WorkLayerDlg::SetRow(CString sName, RgStringArray pDataList, BOOL bStd)
{
	int in=0;
	RgStringArray LtPathList;

	for(in=1; in<m_GridCtrl.GetRowCount(); in++)
	{
		CString sLay = m_GridCtrl.GetItemText(in, 0);
		if(sLay == sName)
		{
			SetLayerOn(in, pDataList[1]);
			SetLayerFreeze(in, pDataList[2]);
			SetLayerLock(in, pDataList[3]);
			SetLayerColor(in, pDataList[4]);
			SetLayerLinetype(in, pDataList[5], LtPathList);
			SetLayerLineWeight(in, pDataList[6]);
			
			SetLayerName(in, pDataList[0]);
		}
	}

	return TRUE;
}

///////////////////////////////////////////////////////////////////
// 그리드 더블 클릭 선택시
void WorkLayerDlg::OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	int in=0, color;
	CRect rect;

	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	
	if ((pItem->iRow > 0)&&(pItem->iRow<m_GridCtrl.GetRowCount())){
		CString sName = m_GridCtrl.GetItemText(pItem->iRow, 0);
		CString sData = m_GridCtrl.GetItemText(pItem->iRow, pItem->iColumn);

		if(pItem->iColumn == 1){ // 현재
			SetLayerCurrent(pItem->iRow);
		}else if(pItem->iColumn == 2){// 켜기
			if(sData == STR_LAY_OFF){
				SetLayerOn(pItem->iRow, STR_LAY_ON);
			}else{
				SetLayerOn(pItem->iRow, STR_LAY_OFF);
			}
		}else if(pItem->iColumn == 3){// 동결
			if(sData == STR_LAY_FRE)
				SetLayerFreeze(pItem->iRow, STR_LAY_NFRE);
			else
				SetLayerFreeze(pItem->iRow, STR_LAY_FRE);

			icedPostCommand(_T("regen"));
		}else if(pItem->iColumn == 4){// 잠금
			if(sData == STR_LAY_LOCK)
				SetLayerLock(pItem->iRow, STR_LAY_NLOCK);
			else
				SetLayerLock(pItem->iRow, STR_LAY_LOCK);
			icedPostCommand(_T("regen"));
		}else if(pItem->iColumn == 5){// 색상
			color = rg_atoi(sData);
			if (!acedSetColorDialog(color, Adesk::kFalse, 0))	
				return;
			SetLayerColor(pItem->iRow, rg_itoa(color));
		}else if(pItem->iColumn == 6){// 선종류
			m_GridCtrl.GetWindowRect(rect);
					
			LineTypeDlg dlg;
			dlg.m_post = CPoint(rect.left, rect.top);
			dlg.m_sPreType = sData;
			if(dlg.DoModal() == IDOK)				
				SetLayerLinetype(pItem->iRow, dlg.m_sNewType, dlg.m_ltypePathList);
		}else if(pItem->iColumn == 7){// 선두께
			m_GridCtrl.GetWindowRect(rect);

			LineWeightDlg dlg;
			dlg.m_post = CPoint(rect.left, rect.top);
			dlg.m_sPreWeight = sData;
			if(dlg.DoModal() == IDOK)
				SetLayerLineWeight(pItem->iRow, dlg.m_sNewWeight);
		}else{
			 return;
		}

		sdtRefreshDisplay();

		m_GridCtrl.Invalidate(false);

		if(acedGetAcadDwgView() != NULL){
			acedGetAcadDwgView()->Invalidate(false);
			acedGetAcadDwgView()->SetFocus();

		}
	}
}

///////////////////////////////////////////////////////////////////
// 레이어 그룹 선택이 바뀌었을때 
void WorkLayerDlg::OnTvnSelchangedTreeGroup(NMHDR *pNMHDR, LRESULT *pResult)
{	
	CString sPath = _T("");
	HTREEITEM item = m_TreeCtrl.GetSelectedItem();
	int iStep = m_TreeCtrl.GetPath(item, sPath, _T(';'));
	
	SetGridCtrl(sPath);
}

///////////////////////////////////////////////////////////////////
// Entity 선택의 현재 레이어로 선택 버튼
void WorkLayerDlg::OnBnClickedBtnCur()
{
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	icedPostCommand(_T("CANCELCMD"));
	icedPostCommand(_T("_ComPaletteCur"));
}

///////////////////////////////////////////////////////////////////
// Entity 선택의 레이어 끄기 버튼 
void WorkLayerDlg::OnBnClickedBtnOff()
{
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	icedPostCommand(_T("CANCELCMD"));
	icedPostCommand(_T("_ComPaletteOff"));
}

///////////////////////////////////////////////////////////////////
// Entity 선택의 레이어 동결 버튼 
void WorkLayerDlg::OnBnClickedBtnFreeze()
{
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	icedPostCommand(_T("CANCELCMD"));
	icedPostCommand(_T("_ComPaletteFreez"));
}

///////////////////////////////////////////////////////////////////
// Entity 선택의 레이어 잠금 버튼 
void WorkLayerDlg::OnBnClickedBtnLock()
{
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	icedPostCommand(_T("CANCELCMD"));
	icedPostCommand(_T("_ComPaletteLock"));
}

///////////////////////////////////////////////////////////////////
// 현재 레이어가 수정되었을때 
BOOL WorkLayerDlg::ModifyLayerMessage(const AcDbObject* dbObj)
{
	if(dbObj)
	{
		AcDbObjectId ObjID = dbObj->id();
		CString layername = rg_GetSymbolTableRecordName(ObjID);

		AcDbLayerTableRecord *pRec = (AcDbLayerTableRecord*)rg_OpenSymbolTableRecord(ObjID, true);
		if(pRec)
		{
			CString sNewOn = pRec->isOff() ? STR_LAY_OFF : STR_LAY_ON;
			CString sFreeze = pRec->isFrozen() ? STR_LAY_FRE : STR_LAY_NFRE;
			CString sLock = pRec->isLocked() ? STR_LAY_LOCK : STR_LAY_NLOCK;
			AcCmColor aCol = pRec->color();
			AcDbObjectId ltObjID = pRec->linetypeObjectId();
			AcDb::LineWeight lweight = pRec->lineWeight();
			pRec->close();
		
			for(int in=1; in<m_GridCtrl.GetRowCount(); in++){
				CString sLay = m_GridCtrl.GetItemText(in, 0);
				if(sLay == layername)
				{
					SetLayerOn(in, sNewOn, false);
					SetLayerFreeze(in, sFreeze, false);
					SetLayerLock(in, sLock, false);
					SetLayerColor(in, aCol, false);
							
					RgStringArray strArr;
					CString ltname = rg_GetSymbolTableRecordName(ltObjID);
					SetLayerLinetype(in, ltname, strArr, false);
							
					CString lwstr;
					if(lweight == AcDb::kLnWtByLwDefault)
						lwstr = _T("Default");
					else if(lweight != AcDb::kLnWtByBlock && lweight != AcDb::kLnWtByLayer)
						lwstr = rg_strFtos(lweight*0.01, -2);
					SetLayerLineWeight(in, lwstr, false);
					break;
				}
			}

			m_GridCtrl.Invalidate(false);
		}
	}
	else
	{
		OnTvnSelchangedTreeGroup(NULL, NULL);
	}

	return TRUE;
}

void WorkLayerDlg::OnBnClickedBtnAdd()
{
	
}

void WorkLayerDlg::OnBnClickedBtnMod()
{
	//CString sName = _T(""), sCur = STR_LAY_NOT, sOn = STR_LAY_ON,sFreeze = STR_LAY_NFRE;
	//CString sLock = STR_LAY_NLOCK, sColor = LAY_C_DEF, sLinetype = LAY_L_DEF, sLineWeight = LAY_W_DEF;
	//CString sStdDoc = _T("");

	//CCellRange cellRange = m_GridCtrl.GetSelectedCellRange();
	//if((cellRange.GetMaxRow()-cellRange.GetMinRow())==0)
	//{
	//	sName = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 0);
	//	sCur = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 1);
	//	sOn = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 2);
	//	sFreeze = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 3);
	//	sLock = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 4);
	//	sColor = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 5);
	//	sLinetype = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 6);
	//	sLineWeight = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 7);
	//	sStdDoc = m_GridCtrl.GetItemText(cellRange.GetMinRow(), 8);
	//	
	//	CRect rect;
	//	m_GridCtrl.GetWindowRect(rect);
	//	UnStdLayerPropDlg dlg;
	//	dlg.m_post = CPoint(rect.left, rect.top);
	//	dlg.m_mode = 1; //수정 모드

	//	dlg.m_sName = sName;
	//	dlg.m_sOn = sOn;
	//	dlg.m_sFreeze = sFreeze;
	//	dlg.m_sLock = sLock;
	//	dlg.m_sColor = sColor;
	//	dlg.m_sLinetype = sLinetype;
	//	dlg.m_sLineWeight = sLineWeight;
	//	if(dlg.DoModal() == IDOK){
	//		RgStringArray sDataList;
	//		sDataList.Append4(&dlg.m_sName, &dlg.m_sOn, &dlg.m_sFreeze, &dlg.m_sLock);
	//		sDataList.Append(dlg.m_sColor);
	//		sDataList.Append(dlg.m_sLinetype);
	//		sDataList.Append(dlg.m_sLineWeight);
	//		SetRow(sName, sDataList);
	//	}
	//}
	//else
	//{
	//	for(int row = cellRange.GetMinRow(); row<=cellRange.GetMaxRow(); row++)
	//	{

	//	}
	//}	

	//m_GridCtrl.Invalidate();
}

void WorkLayerDlg::OnBnClickedBtnDel()
{
	
}

LRESULT WorkLayerDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_NOTIFY)
	{
		if (wParam == IDC_PP_SPLITBAR) 
		{	
			SPC_NMHDR* pHdr = (SPC_NMHDR*) lParam;
			
			ads_printf(_T("%d"), pHdr->delta);
			CSplitterControl::ChangeHeight(&m_TreeCtrl, pHdr->delta);
			CSplitterControl::ChangeHeight(&m_GridCtrl, -pHdr->delta, CW_BOTTOMALIGN);
		}			
	}	
	
	return CDialog::DefWindowProc(message, wParam, lParam);
}

void WorkLayerDlg::ReSize()
{
	int lroffset=5;
	CRect cRC, ctrlRC, resRC;

	GetClientRect(&cRC);	
	
	m_GridCtrl.GetWindowRect(&ctrlRC);
	ScreenToClient(&ctrlRC);
	resRC.SetRect(ctrlRC.left, ctrlRC.top, cRC.right-lroffset, cRC.bottom);
	m_GridCtrl.MoveWindow(resRC);
}
