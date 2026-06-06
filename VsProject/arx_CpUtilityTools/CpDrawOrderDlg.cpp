// CpDrawOrderDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpDrawOrderDlg.h"
#include "CpSelectBlockDlg.h"

//#include "CpRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..
#include "CpCommonVars.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpDrawOrderDlg dialog

extern BOOL CpGetEntityTypeText(AcDbEntity* pEnt,CString& strType);

CpDrawOrderDlg::CpDrawOrderDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpDrawOrderDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpDrawOrderDlg)
	m_nType = 0;
	m_nOrderType = 0;
	//}}AFX_DATA_INIT
	m_nMode =0;
	m_strRegPath=gapRegRoot+_T("\\CpDrawOrder"); 

	RegRead();

}

void CpDrawOrderDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	if(m_ImageList.m_hImageList) {		
		m_ImageList.DeleteImageList();
	}
	
}

void CpDrawOrderDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(HKEY_CURRENT_USER, m_strRegPath)){
		reg.Open(HKEY_CURRENT_USER,m_strRegPath);		
		
		reg.ReadValue(_T("Type"),		m_nType);	 	
		reg.ReadValue(_T("OrderType"),  m_nOrderType); 
	}
	else{
		reg.CreateKey(HKEY_CURRENT_USER, m_strRegPath);

		m_nType = 0;
		m_nOrderType = 0;

		RegWrite();
	}
}

void CpDrawOrderDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(HKEY_CURRENT_USER,m_strRegPath);


	reg.WriteValue(_T("Type"),			m_nType); 
	reg.WriteValue(_T("OrderType"),	    m_nOrderType);	 		
	
}

void CpDrawOrderDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDrawOrderDlg)
	DDX_Control(pDX, IDC_CP_SELOBJ, m_btnSelobj);
	DDX_Control(pDX, IDC_CDO_LIST, m_itemList);
	DDX_Radio(pDX, IDC_CDO_COLOR, m_nType);
	DDX_Radio(pDX, IDC_CDO_TOP, m_nOrderType);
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
	
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpDrawOrderDlg::InitListCtrl()
{
	m_itemList.DeleteColumn(0);
	
	switch(m_nType){
	case 0:	// 색상순
		m_itemList.InsertColumn(0,_T("색상"),LVCFMT_LEFT,200); 
		break;
	case 1: // 도면층 순
		m_itemList.InsertColumn(0,_T("도면층"),LVCFMT_LEFT,200); 
		break;
	case 2: // 객체순
		m_itemList.InsertColumn(0,_T("객체형태"),LVCFMT_LEFT,200); 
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
		
		COLORREF acadCol =(COLORREF)acedGetRGB(m_colorList[i]);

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
	case 1:	strColor = _T("빨간색"); break; 
	case 2:	strColor = _T("노란색"); break; 
	case 3:	strColor = _T("초록색"); break; 
	case 4:	strColor = _T("하늘색"); break; 
	case 5:	strColor = _T("파란색"); break; 
	case 6:	strColor = _T("선홍색"); break; 
	case 7:	strColor = _T("흰색"); break; 
	default:
		if(nColor>1 && nColor <256){
			strColor.Format(_T("색상(%d)"),nColor); 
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
	
	strLayer = pEnt->layer(); // x64...
	if(IsExistItem(m_layerList,strLayer)==FALSE){
		m_layerList.AddTail(strLayer);
	}

	if(CpGetEntityTypeText(pEnt,strType)){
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
	UpdateData(TRUE);

	m_nMode =0;
	
	RegWrite();
	
	CDialog::OnOK();
}





