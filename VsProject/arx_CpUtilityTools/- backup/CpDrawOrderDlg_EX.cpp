// CpDrawOrderDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"

//-- by iknow... 2005.7.6 --//
//#include "CpDrawOrderDlg.h"
//#include "CpSelectBlockDlg.h"
//#include <imgdef.h>
//#include <imgent.h>
//#include <dbmline.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpDrawOrderDlg dialog


CpDrawOrderDlg::CpDrawOrderDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpDrawOrderDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpDrawOrderDlg)
	m_nType = 0;
	m_nOrderType = 0;
	m_nTarget = 0;
	//}}AFX_DATA_INIT
	m_nMode =0;
	m_bBlockIcon = FALSE;
}

void CpDrawOrderDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if(m_ImageList.m_hImageList) {		
		m_ImageList.DeleteImageList();
	}
	
}

void CpDrawOrderDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDrawOrderDlg)
	DDX_Control(pDX, IDC_CDO_BROWSE, m_btnBrowse);
	DDX_Control(pDX, IDC_CP_SELOBJ, m_btnSelobj);
	DDX_Control(pDX, IDC_CDO_BLIST, m_cbBlockList);
	DDX_Control(pDX, IDC_CDO_LIST, m_itemList);
	DDX_Radio(pDX, IDC_CDO_COLOR, m_nType);
	DDX_Radio(pDX, IDC_CDO_TOP, m_nOrderType);
	DDX_Radio(pDX, IDC_CDO_CURDWG, m_nTarget);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpDrawOrderDlg, CDialog)
	//{{AFX_MSG_MAP(CpDrawOrderDlg)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_CDO_LAYER, OnCdoLayer)
	ON_BN_CLICKED(IDC_CDO_OBJECT, OnCdoObject)
	ON_BN_CLICKED(IDC_CDO_COLOR, OnCdoColor)
	ON_BN_CLICKED(IDC_CP_SELOBJ, OnCpSelobj)
	ON_BN_CLICKED(IDC_CDO_TODOWN, OnCdoTodown)
	ON_BN_CLICKED(IDC_CDO_TOUP, OnCdoToup)
	ON_BN_CLICKED(IDC_CDO_BROWSE, OnCdoBrowse)
	ON_BN_CLICKED(IDC_CDO_CURDWG, OnCdoCurdwg)
	ON_BN_CLICKED(IDC_CDO_BLOCK, OnCdoBlock)
	ON_CBN_SELCHANGE(IDC_CDO_BLIST, OnSelchangeCdoBlist)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpDrawOrderDlg message handlers

BOOL CpDrawOrderDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	GetObjectInfo(m_idArr);
	ShowItemList();
	
	m_btnSelobj.SetIcon(IDI_SELOBJ,16,16);
	m_btnSelobj.SetFlat(FALSE);
	m_btnSelobj.DrawTransparent();
	
	GetBlockNameList();
	InitTargetMode();

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpDrawOrderDlg::InitListCtrl()
{
	m_itemList.DeleteColumn(0);
	
	switch(m_nType){
	case 0:	// 색상순
		m_itemList.InsertColumn(0,"색상",LVCFMT_LEFT,200);
		break;
	case 1: // 도면층 순
		m_itemList.InsertColumn(0,"도면층",LVCFMT_LEFT,200);
		break;
	case 2: // 객체순
		m_itemList.InsertColumn(0,"객체형태",LVCFMT_LEFT,200);
		break;
	}
}

void CpDrawOrderDlg::InitTargetMode()
{
	switch(m_nTarget){
	case 0:
		m_cbBlockList.EnableWindow(FALSE);
		m_btnBrowse.EnableWindow(FALSE);
		m_btnSelobj.EnableWindow(TRUE);
		break;
	case 1:
		m_cbBlockList.EnableWindow(TRUE);
		m_btnBrowse.EnableWindow(TRUE);
		m_btnSelobj.EnableWindow(FALSE);
		break;
	}
}

void CpDrawOrderDlg::ShowItemList()
{
	m_itemList.DeleteAllItems();
	m_ImageList.Detach();
	
	if(m_ImageList.m_hImageList) {		
		m_ImageList.DeleteImageList();
	}
	
	InitListCtrl();
	
	switch(m_nType){
	case 0:	ShowColorList(); break;
	case 1: ShowLayerList(); break;
	case 2: ShowObjectTypeList(); break;
	}
}


void CpDrawOrderDlg::ShowColorList()
{
	CString strColorText;
	
	CreateColorImage();
	
	m_itemList.SetImageList(&(m_ImageList),LVSIL_SMALL);

	for(int i=0;i<m_colorList.length();i++){
		if(GetColorText(m_colorList[i],strColorText)){
			m_itemList.InsertItem(i,strColorText,i);
		}
	}
}


void CpDrawOrderDlg::CreateColorImage()
{
	CClientDC dc(&m_itemList);
	CDC	 dcMem;
	CBitmap	mbmp;
	int nWidth,nHeight;

	nWidth =16;
	nHeight =16;
	
	
	m_ImageList.Create(nWidth,nHeight,ILC_COLOR24|ILC_MASK,0,0);		

	if(!dcMem) dcMem.CreateCompatibleDC(&dc);		
	
	for(int i=0;i<m_colorList.length();i++){
		if (!mbmp.m_hObject) mbmp.CreateCompatibleBitmap(&dc, nWidth, nHeight);
		
		COLORREF acadCol =(COLORREF)acdbGetRGB(m_colorList[i]);

		//CBrush	brush(RGB(128,128,128));
		CBrush	brush(RGB(255,255,255));
		CBrush* pOldBrush = dcMem.SelectObject(&brush);
		CBitmap* pOldBitmap = dcMem.SelectObject(&mbmp);
		dcMem.PatBlt(0,0,nWidth,nHeight,PATCOPY);
		
		CPen penBlack;
		penBlack.CreatePen(PS_SOLID, 1, RGB(10, 10, 10));
		CPen* pOldPen = dcMem.SelectObject(&penBlack);
		
		dcMem.FillSolidRect(2,2,nWidth-4,nHeight-4,acadCol);
		
		dcMem.MoveTo(2,2);
		dcMem.LineTo(CPoint(nWidth-2,2));
		dcMem.LineTo(CPoint(nWidth-2,nHeight-2));
		dcMem.LineTo(CPoint(2,nHeight-2));
		dcMem.LineTo(CPoint(2,2));

		dcMem.SelectObject(pOldPen);
		dcMem.SelectObject(pOldBitmap);
		dcMem.SelectObject(pOldBrush);
		brush.DeleteObject();

		m_ImageList.Add(&mbmp,RGB(128,126,126)); 		
		
		if(mbmp.m_hObject) mbmp.DeleteObject();	
	}
	ReleaseDC(&dc);
}

BOOL CpDrawOrderDlg::GetColorText(int nColor,CString& strColor)
{
	BOOL bRet = TRUE;

	switch(nColor){
	case 1:	strColor = "빨간색"; break;
	case 2:	strColor = "노란색"; break;
	case 3:	strColor = "초록색"; break;
	case 4:	strColor = "하늘색"; break;
	case 5:	strColor = "파란색"; break;
	case 6:	strColor = "선홍색"; break;
	case 7:	strColor = "흰색"; break;
	default:
		if(nColor>1 && nColor <256){
			strColor.Format("색상(%d)",nColor);
		}
		else bRet = FALSE;
		break;
	}

	return bRet;
}

void CpDrawOrderDlg::ShowLayerList()
{
	int nIndex =0;	
	
	m_ImageList.Create(IDB_EMPTY, 1, 4, RGB(255,0,0));	
	m_itemList.SetImageList(&(m_ImageList),LVSIL_SMALL);

	POSITION pos = m_layerList.GetHeadPosition();
	while(pos){
		CString strItem = m_layerList.GetNext(pos);
		if(strItem.GetLength()>0){		
			m_itemList.InsertItem(nIndex++,strItem);
		}		
	}
}


void CpDrawOrderDlg::ShowObjectTypeList()
{
	int nIndex =0;

	m_ImageList.Create(IDB_EMPTY, 1, 4, RGB(255,0,0));	
	m_itemList.SetImageList(&(m_ImageList),LVSIL_SMALL);


	POSITION pos = m_etypeList.GetHeadPosition();
	while(pos){
		CString strItem = m_etypeList.GetNext(pos);
		if(strItem.GetLength()>0){
			m_itemList.InsertItem(nIndex++,strItem);
		}		
	}
}

void CpDrawOrderDlg::GetObjectInfo(AcDbObjectIdArray idArr)
{		
	for(int i=0;i<idArr.length();i++)
	{
		GetObjectInfo(idArr[i]);	
	}
}


void CpDrawOrderDlg::GetObjectInfo(AcDbObjectId eid)
{
	int nColor;
	CString strLayer;
	CString	strType;
	
	AcDbEntity *pEnt=NULL;
	acdbOpenObject(pEnt, eid,AcDb::kForRead);

	if(pEnt==NULL) return;
	
	nColor = pEnt->colorIndex();
	if(nColor == 256){
		nColor = GetLayerColor(pEnt->layerId());
	}

	if(m_colorList.contains(nColor)==false){
		m_colorList.append(nColor);
	}	
	
	strLayer.Format("%s",pEnt->layer());
	if(IsExistItem(m_layerList,strLayer)==FALSE){
		m_layerList.AddTail(strLayer);
	}

	if(GetEntityTypeText(pEnt,strType)){
		if(IsExistItem(m_etypeList,strType)==FALSE){
			m_etypeList.AddTail(strType);
		}
	}
	
	pEnt->close();		
}

int CpDrawOrderDlg::GetLayerColor(AcDbObjectId layerId)
{
	int nColor;

	AcDbLayerTableRecord* pRecord=NULL;

	if(acdbOpenObject(pRecord, layerId, AcDb::kForRead)!= Acad::eOk) return Adesk::kFalse;
	
	nColor = pRecord->color().colorIndex();
	pRecord->close();

	return nColor;
}

BOOL CpDrawOrderDlg::GetEntityTypeText(AcDbEntity* pEnt,CString& strType)
{
	if(pEnt==NULL) return FALSE;

	strType = "";

	if (pEnt->isKindOf(AcDbPoint::desc()))					strType = "점";
	else if (pEnt->isKindOf(AcDbLine::desc()))				strType = "선";
	else if (pEnt->isKindOf(AcDbCircle::desc()))			strType = "원";
	else if (pEnt->isKindOf(AcDbArc::desc()))				strType = "호";
	else if (pEnt->isKindOf(AcDbPolyline::desc()))			strType = "폴리선";
	else if (pEnt->isKindOf(AcDb2dPolyline::desc()))		strType = "폴리선";
	else if (pEnt->isKindOf(AcDb3dPolyline::desc()))		strType = "폴리선";
	else if (pEnt->isKindOf(AcDbSpline::desc()))			strType = "스플라인";
	else if (pEnt->isKindOf(AcDbHatch::desc()))				strType = "해치";
	else if (pEnt->isKindOf(AcDbText::desc()))				strType = "문자";
	else if (pEnt->isKindOf(AcDbDimension::desc()))			strType = "치수";
	else if (pEnt->isKindOf(AcDbBlockReference::desc()))	strType = "블럭";
	else if (pEnt->isKindOf(AcDbRasterImage::desc()))		strType = "이미지";
	else if (pEnt->isKindOf(AcDbMline::desc()))				strType = "다중선";

	return TRUE;
}

BOOL CpDrawOrderDlg::IsExistItem(CStringList& strList,CString strText)
{
	POSITION pos = strList.GetHeadPosition();
	while(pos){
		CString strItem = strList.GetNext(pos);
		if(strItem.CompareNoCase(strText)==0) return TRUE;
	}

	return FALSE;
}



void CpDrawOrderDlg::OnCdoLayer() 
{
	m_nType = 1;

	ShowItemList();
}

void CpDrawOrderDlg::OnCdoObject() 
{
	m_nType = 2;
	ShowItemList();
	
}

void CpDrawOrderDlg::OnCdoColor() 
{
	m_nType = 0;
	ShowItemList();
}

void CpDrawOrderDlg::OnCpSelobj() 
{
	m_nMode = 1;

	CDialog::OnOK();	
}

void CpDrawOrderDlg::OnCdoTodown() 
{
	int index = m_itemList.GetNextItem( -1, LVNI_SELECTED);

	if(index<0 || index>=m_itemList.GetItemCount()-1) return;

	SwapListItem(index,index+1);

	m_colorList.swap(index,index+1);

	SwapStringList(m_layerList,index,index+1);
	SwapStringList(m_etypeList,index,index+1);

}

void CpDrawOrderDlg::OnCdoToup() 
{
	int index = m_itemList.GetNextItem( -1, LVNI_SELECTED);
	if(index<=0 || index>=m_itemList.GetItemCount()) return;
	
	SwapListItem(index,index-1);
	
	m_colorList.swap(index,index-1);
	SwapStringList(m_layerList,index,index-1);
	SwapStringList(m_etypeList,index,index-1);
	
}

void CpDrawOrderDlg::SwapListItem(int index1,int index2)
{
	CString strItem1,strItem2;
	
	HICON icon1=m_ImageList.ExtractIcon(index1);
	HICON icon2=m_ImageList.ExtractIcon(index2);

	if(m_ImageList.GetImageCount()>1){	
		m_ImageList.Replace(index1,icon2);
		m_ImageList.Replace(index2,icon1);
	}

	strItem1 = m_itemList.GetItemText(index1,0);
	strItem2 = m_itemList.GetItemText(index2,0);
	
	
	m_itemList.SetItemText(index1,0,strItem2);
	m_itemList.SetItemText(index2,0,strItem1);

	m_itemList.SetItemState(index2,LVIS_SELECTED | LVIS_FOCUSED , LVIS_SELECTED | LVIS_FOCUSED);
}

void CpDrawOrderDlg::SwapStringList(CStringList& strList,int index1,int index2)
{
	POSITION pos1 = strList.FindIndex(index1);		
	POSITION pos2 = strList.FindIndex(index2);	
	
	if(pos1==NULL || pos2 ==NULL) return;
	
	CString strItem1,strItem2;

	strItem1=strList.GetAt(pos1);
	strItem2=strList.GetAt(pos2);

	strList.SetAt(pos1,strItem2);
	strList.SetAt(pos2,strItem1);
}

void CpDrawOrderDlg::OnOK() 
{
	m_nMode =0;
	
	
	CDialog::OnOK();
}

void CpDrawOrderDlg::GetBlockNameList()
{
	Acad::ErrorStatus es;

	AcDbDatabase *pDB = acdbCurDwg();
	AcDbBlockTable *pBT;
	if ((es = pDB->getBlockTable(pBT, AcDb::kForRead)) != Acad::eOk) return;
		
	AcDbBlockTableIterator* pIter;
	if ((es = pBT->newIterator(pIter)) != Acad::eOk) {
		pBT->close();
		return;
	}

	CString strName;
	AcDbObjectId id;		
	for (pIter->start(); !pIter->done(); pIter->step()) {
		AcDbBlockTableRecord *pBTR;
		if ((es = pIter->getRecord(pBTR, AcDb::kForRead)) != Acad::eOk) {
			delete pIter;
			pBT->close();
			return;
		}
		if (pBTR->isFromExternalReference()) { // Xref는 제외...
			pBTR->close();
			continue;
		}
		char *buf;
		if ((es = pBTR->getName(buf)) != Acad::eOk) {
			delete pIter;
			pBTR->close();
			pBT->close();
			return;
		}
		strName = buf;
		free(buf);
		if (strName[0] == '*' || strchr(strName, '|') != NULL) { // Xref내 블록 제외..
			pBTR->close();
			continue;
		}
			
		pBTR->close();

		m_cbBlockList.AddString(strName);		
	}

	delete pIter;
	pBT->close();
	
	if(m_cbBlockList.GetCount()>0) m_cbBlockList.SetCurSel(0);

}

void CpDrawOrderDlg::OnCdoBrowse() 
{
	CpSelectBlockDlg dlg;

	if(m_bBlockIcon==FALSE){
		int ret = ads_command(RTSTR, "BLOCKICON", RTSTR, "*", RTNONE); // Document Comtext...
		m_bBlockIcon = TRUE;
	}

	if(dlg.DoModal()==IDOK){
		CString strBlockName = dlg.GetBlockName();
		int nIndex = m_cbBlockList.FindString(0,strBlockName);
		if(nIndex>=0 && nIndex<m_cbBlockList.GetCount()){
			m_cbBlockList.SetCurSel(nIndex);
		}
	}
	
}

void CpDrawOrderDlg::OnCdoCurdwg() 
{
	m_nTarget = 0;
	InitTargetMode();
	
}

void CpDrawOrderDlg::OnCdoBlock() 
{
	m_nTarget = 1;
	InitTargetMode();	
	OnSelchangeCdoBlist();
}


void CpDrawOrderDlg::GetBlockInfo(const char* lpszBlockName)
{
	AcDbDatabase *pDb = acdbCurDwg();
	AcDbBlockTable *pBlkTbl;
    pDb->getBlockTable(pBlkTbl, AcDb::kForRead);

    AcDbBlockTableRecord *pBlkTblRcd;
    pBlkTbl->getAt(lpszBlockName, pBlkTblRcd, AcDb::kForRead);
    pBlkTbl->close();

    AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlkTblRcd->newIterator(pBlkTblRcdItr);

    AcDbEntity *pEnt;

	m_colorList.removeSubArray(0,m_colorList.length()-1);
	m_layerList.RemoveAll();
	m_etypeList.RemoveAll();
	
	int nColor;
	CString strLayer,strType;
	for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
		Acad::ErrorStatus status;

		//잠겨져 있는 레이어의 엔터티를 open한 경우에는 eOnLockedLayer(87)을 리턴함.
        status=pBlkTblRcdItr->getEntity(pEnt,AcDb::kForRead);
		
		if(pEnt==NULL || status != Acad::eOk) continue;

		nColor = pEnt->colorIndex();
		if(nColor == 256){
			nColor = GetLayerColor(pEnt->layerId());
		}

		if(m_colorList.contains(nColor)==false){
			m_colorList.append(nColor);
		}	
	
		strLayer.Format("%s",pEnt->layer());
		if(IsExistItem(m_layerList,strLayer)==FALSE){
			m_layerList.AddTail(strLayer);
		}

		if(GetEntityTypeText(pEnt,strType)){
			if(IsExistItem(m_etypeList,strType)==FALSE){
				m_etypeList.AddTail(strType);
			}
		}
			
		pEnt->close();		
		
	}
	pBlkTblRcd->close();
    delete pBlkTblRcdItr;
}

void CpDrawOrderDlg::OnSelchangeCdoBlist() 
{
	int nIndex = m_cbBlockList.GetCurSel();
	if(nIndex<0 || nIndex>= m_cbBlockList.GetCount()) return;

	CString strBlock;

	m_cbBlockList.GetLBText(nIndex,strBlock);
	GetBlockInfo((LPCTSTR)strBlock);
	ShowItemList();	
}
