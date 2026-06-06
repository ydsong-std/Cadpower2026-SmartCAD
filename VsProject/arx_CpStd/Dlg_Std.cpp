// Dlg_Std.cpp : implementation file
//

#include "StdAfx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "Dlg_Std.h"
#include "layer.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "acadcolor.h"

#include "stdData.h"
#include "CpDbList.h"
#include "CpGeMath.h"
// Component
#include "CpDbHBeam.h"
#include "CpDbIBeam.h"
#include "CpDbCBeam.h"
#include "CpDbCTBeam.h"
#include ".\dlg_std.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"	//-- by iknow... 2004.07.28 --//



//-- by iknow... 2005.11.29 --//	마지막 선택값 저장...
CString g_strItemPath=_T("");
int g_nLastListPos=0;


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dlg_Std dialog


Dlg_Std::Dlg_Std(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_Std::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_Std)
	m4_nYPos = 1;
	m4_nXPos = 1;
	m5_sColorName = _T("ByLayer");
	m5_sLayer = _T("0");
	m3_dAngle = 0.0;
	//}}AFX_DATA_INIT
	m_indexColor = 256;
}


void Dlg_Std::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_Std)
	DDX_Control(pDX, IDC_PREVIEW, m2_ctrlPreview);
	DDX_Control(pDX, IDC_5_LAYER, m5_ctrlLayer);
	DDX_Control(pDX, IDC_5_COLOR, m5_ctrlColor);
	DDX_Control(pDX, IDC_1_LIST, m1_ctrlList);
	DDX_Control(pDX, IDC_1_TREE, m1_ctrlTree);
	DDX_Radio(pDX, IDC_4_TOP, m4_nYPos);
	DDX_Radio(pDX, IDC_4_LEFT, m4_nXPos);
	DDX_Text(pDX, IDC_5_COLORNAME, m5_sColorName);
	DDX_CBString(pDX, IDC_5_LAYER, m5_sLayer);
	DDX_Text(pDX, IDC_3_ANGLE, m3_dAngle);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_Std, CDialog)
	//{{AFX_MSG_MAP(Dlg_Std)
	ON_BN_CLICKED(IDC_5_COLOR, On5Color)
	ON_NOTIFY(TVN_SELCHANGED, IDC_1_TREE, OnSelchanged1Tree)
	ON_NOTIFY(HDN_ITEMCHANGED, IDC_1_LIST, OnItemchanged1List)
	ON_EN_CHANGE(IDC_3_ANGLE, OnChange3Angle)
	ON_EN_UPDATE(IDC_3_ANGLE, OnUpdate3Angle)
	ON_BN_CLICKED(IDC_3_30, On330)
	ON_BN_CLICKED(IDC_3_45, On345)
	ON_BN_CLICKED(IDC_3_90, On390)
	ON_BN_CLICKED(IDC_3_0, On30)
	ON_CBN_SELCHANGE(IDC_5_LAYER, OnSelchange5Layer)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_4_LEFT, On4Left)
	ON_BN_CLICKED(IDC_4_CENTER, On4Left)
	ON_BN_CLICKED(IDC_4_RIGHT, On4Left)
	ON_BN_CLICKED(IDC_4_TOP, On4Top)
	ON_BN_CLICKED(IDC_4_MIDDLE, On4Top)
	ON_BN_CLICKED(IDC_4_BOTTM, On4Top)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_Std message handlers

BOOL Dlg_Std::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// 0. Tree Control
	InitTree();

// 040725, mania
//	CString sDPNE;
//	sDPNE.Format("%s\\posco.cvs", acpxDataLocation(8));
//	m1_ctrlTree.Load("c:\\posco.csv");

	SetWindowText(_T("철골 그리기"));
//-- by iknow... 2004.07.28 --//
	CString sDPNE;
	sDPNE.Format(_T("%s\\posco.csv"), acpxDataLocation(8)); 
	m1_ctrlTree.Load(sDPNE);	

	// 1. ListCtrl
	InitHeader();
	m1_ctrlList.SetFullRowSel(true);
	m1_ctrlList.ModifyStyle(0, WS_BORDER|WS_CHILD|WS_VISIBLE/*LVS_EDITLABELS*/);
	// 2. Layer & color
	m5_ctrlColor.Attach(IDC_5_COLOR, this);
	m5_ctrlLayer.Initialize(m5_sLayer);
	int index = m5_ctrlLayer.FindString(-1, _T("DEFPOINTS")); 
	if (index != CB_ERR)
		m5_ctrlLayer.DeleteString(index);
	SetColorBtn();
	// 3.PreviewControl
	m2_ctrlPreview.SetEnableOption(PreviewCtrl::EN_NONE);

	//-- by iknow... 2005.11.28 --// 마지막 선택 아이템 로딩.	
	ExpandTreePath(m1_ctrlTree, m1_ctrlTree.GetRootItem(), g_strItemPath);
	m1_ctrlList.SelectItem(g_nLastListPos);
	ListToPreview();

	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


//-- by iknow... 2005.11.29 --//
void Dlg_Std::GetTreePath(CTreeCtrl& rTreeCtrl, HTREEITEM hTarget, CString& rStrPath)
{
	if (hTarget==NULL)	return;
	rStrPath = rTreeCtrl.GetItemText(hTarget) + _T("\\") + rStrPath; 
	HTREEITEM hItem = rTreeCtrl.GetParentItem(hTarget);
	GetTreePath(rTreeCtrl, hItem, rStrPath);
}

void Dlg_Std::ExpandTreePath(CTreeCtrl& rTreeCtrl, HTREEITEM hRoot, CString StrPath)
{
	//-- by iknow... 2006.3.9 --//
	//StrPath = StrPath.TrimRight("\\");
	if (StrPath.Right(1)==_T("\\"))
		StrPath = StrPath.Left(StrPath.GetLength()-1);

	CString strTarget;
	int nPos = StrPath.Find(_T("\\")); 
	if (nPos==-1)
		strTarget = StrPath;
	else
		strTarget = StrPath.Left(nPos);

	if (strTarget.CompareNoCase(m1_ctrlTree.GetItemText(hRoot)))		return;
	StrPath = StrPath.Mid(nPos+1);

	nPos = StrPath.Find(_T("\\")); 
	if (nPos==-1)
		strTarget = StrPath;
	else
		strTarget = StrPath.Left(nPos);

	HTREEITEM hItem = m1_ctrlTree.GetChildItem(hRoot);
	while (hItem)
	{
		if (!strTarget.CompareNoCase(m1_ctrlTree.GetItemText(hItem)))
		{
			rTreeCtrl.Expand(hItem, TVE_EXPAND);
			rTreeCtrl.EnsureVisible(hItem);
			rTreeCtrl.SelectItem(hItem);
			ExpandTreePath(rTreeCtrl, hItem, StrPath);
		}
		hItem = m1_ctrlTree.GetNextSiblingItem(hItem);
	}
}

void Dlg_Std::GetLayers()
{
	int index;
	index = m5_ctrlLayer.GetCurSel();
	if (index != CB_ERR) m5_ctrlLayer.GetLBText(index, m5_sLayer);
	else m5_sLayer.Format(_T("0")); 
}


//-- by iknow... 2004.12.13 --//	refactoring...
COLORREF GetRGBColor(int acadcolor, CString LAYER)
{
	COLORREF color;
	int layercolor = acadLayer::getLayerColor(LAYER.GetBuffer(LAYER.GetLength()));

	if (acadcolor == 0 || acadcolor == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layercolor); //layer color로 구하기....
	else color = AcadRgb(acadcolor);
	return color;
}


void Dlg_Std::SetColorBtn()
{
	GetLayers();
	COLORREF color;
	// Get Color
	color = GetRGBColor(m_indexColor, m5_sLayer);
	m5_ctrlColor.SetBkColor(color);
	// Color Text
	m5_sColorName = AcadColorText(m_indexColor, TRUE);
	UpdateData(false);
}

void Dlg_Std::On5Color() 
{
	// TODO: Add your control notification handler code here
	GetLayers();
	int nColor = m_indexColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, 
		acadLayer::getLayerColor(m5_sColorName.GetBuffer(m5_sColorName.GetLength()))) == Adesk::kTrue) {
		m_indexColor = nColor;
	}
	SetColorBtn();		
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
bool PopChar2(char str[], char ret[])
{
	int len=(int)strlen(str);
	if(len<1)return false;
	int index=-1;
	bool bPop=false;

	char temp[255] = {0}; 
	memset(temp, 0, sizeof(temp));	//-- by iknow... 2006.5.25 --// strset(temp, _T('\0'));

	for(int i=0; i<len; i++)
	{
		if(str[i] != 'h' && str[i] != 'H' && str[i] != 'X'
			&& str[i] != 'x' && str[i] != '/' && str[i] != ' '
			&& str[i] != 'L' && str[i] != 'l'
			&& str[i] != 'I' && str[i] != 'i')
		{
			temp[++index] = str[i];
			bPop = true;
		}
		else
			if(bPop){
				strcpy(ret, temp);
				// Trim Source String.
				memset(temp, 0, sizeof(temp));	//-- by iknow... 2006.5.25 --//	strset(temp, _T('\0'));
				memcpy(temp, &str[i], len-i);
				strcpy(str, temp);
				return true;
			}
	}
	if(temp[0] != _T('\0'))
	{
		strcpy(ret, temp);
		return true;
	}
	return false;
}

void Dlg_Std::ListToPreview()
{
	UpdateData(true);
	// Parsing
	bool bGeoMade = false;
	int nItem=-1;

	POSITION pos2 = m1_ctrlList.GetFirstSelectedItemPosition();
	if (pos2 == NULL) return;
	nItem = m1_ctrlList.GetNextSelectedItem(pos2);

	CString sFormular = m1_ctrlList.GetItemText(nItem,2);
	if(sFormular.IsEmpty()) return;

	CpGeMath m;
	double dx=0;
	double dy=0;
	double web=0;
	double flg=0;
	double rot=DEG_TO_RAD(m3_dAngle);

	char strr[1024]={0}, temp[1024]={0};

	memset(strr, 0, sizeof(strr));
	strcpy(strr, CT2A(sFormular));

	memset(temp, 0, sizeof(temp));
	PopChar2(strr, temp); 
	dx = atof(temp); 

	memset(temp, 0, sizeof(temp));
	PopChar2(strr, temp); 
	dy = atof(temp); 

	memset(temp, 0, sizeof(temp));
	PopChar2(strr, temp); 
	web = atof(temp); 

	memset(temp, 0, sizeof(temp));
	PopChar2(strr, temp);
	flg = atof(temp); 

	// DRAW
	CpGePoint2dList *pPtList = new CpGePoint2dList;	// 꼭 지워야 한다.
	CpDbList		*pList = m2_ctrlPreview.GetObjList();
	CpDbPoint		*pPt = NULL;
	CpDbBeam		*pBeam=NULL;
	switch (m_dwType)
	{
	case S_H:	//H형강
		pBeam = new CpDbHBeam;
		break;
	case S_I:	//I형강
		pBeam = new CpDbIBeam;
		break;
	case S_C:	//C형강
		pBeam = new CpDbCBeam;
		break;
	case S_CT:	//CT형강
		pBeam = new CpDbCTBeam;
		break;
	case S_L:	//L형강
		break;
	case S_D:	// ㄷ형강
		break;
	case S_M:	// 구조용 각형강
		break;
	}

	if(pBeam){
		// Append Point to Preview Ctrl.
		pList->RemoveAllData();
		pBeam->Set(dx,dy,web,flg, rot, m4_nXPos, m4_nYPos);
		pBeam->GeneratePolygon(pPtList);

		// Make Preview data...
		POSITION pos = pPtList->GetHeadPosition();
		while(pos)
		{
			CpGePoint2d *pPt = pPtList->GetNext(pos);
			CpDbPoint *pDbPt = new CpDbPoint;

			// Set Point.
			pDbPt->SetPoint(pPt->x, pPt->y);
			pList->AddTail(pDbPt);
		}
	}	

	// Free Point list data.
	if(pPtList->GetCount() > 0)
		pPtList->RemoveAllData();
	delete pPtList;
	delete pBeam;

	m2_ctrlPreview.ZoomExt();	
}

void Dlg_Std::InitHeader()
{
	int num=4;
	TCHAR g_DbMarkItemTitle[5][32]={_T("번호"),_T("제품명"), _T("규격"), _T("설명")};  
	m1_ctrlList.InsertColumn(0, g_DbMarkItemTitle[0], LVCFMT_CENTER, 40, 0);
	m1_ctrlList.InsertColumn(1, g_DbMarkItemTitle[1], LVCFMT_CENTER, 75, 0);
	m1_ctrlList.InsertColumn(2, g_DbMarkItemTitle[2], LVCFMT_LEFT, 175, 0);
	m1_ctrlList.InsertColumn(3, g_DbMarkItemTitle[3], LVCFMT_CENTER, 75, 0);
}

void Dlg_Std::UpdateList(LPCTSTR lpClass1, LPCTSTR lpClass2, LPCTSTR lpCompanyName)
{

	CString s;
	int iItem = 0, iSubItem, iActualItem;
	LV_ITEM		lvitem;
	CString		stName, msg;

	m1_ctrlList.DeleteAllItems();
	stdList *pList = &m1_ctrlTree.m_list;
	POSITION pos = pList->GetHeadPosition();
	while(pos)
	{
		stdData *pData = &(stdData&) pList->GetNext(pos);

		if(pData->sClass1.CompareNoCase(lpClass1) == 0 &&
			pData->sClass2.CompareNoCase(lpClass2) == 0 &&
			pData->sCompanyName.CompareNoCase(lpCompanyName) == 0)
		//for(int i=0; i<1; i++)
		for (iSubItem = 0; iSubItem <3; iSubItem++)
		{
			lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
			lvitem.iItem = (iSubItem == 0)? iItem : iActualItem;
			lvitem.iSubItem = iSubItem;
			lvitem.iImage = (iItem%2)?0:2;
			
			// Data Setting LV_ITEM;
			if(iSubItem == 0){
				msg.Format(_T("%d"), iItem); 
				lvitem.pszText = msg.GetBuffer(0);
			}
			if(iSubItem == 1)
				lvitem.pszText = pData->sProductName.GetBuffer(0);
			else if(iSubItem == 2)
				lvitem.pszText = pData->sStandard.GetBuffer(0);
			else if (iSubItem == 3)
				lvitem.pszText = pData->sDescription.GetBuffer(0);

			// Insert Data from ListCtrl
			if (iSubItem == 0)
				iActualItem = m1_ctrlList.InsertItem(&lvitem);
			else
				m1_ctrlList.SetItem(&lvitem);
		}
		iItem++;
	}
}

void Dlg_Std::InitTree()
{
	//-- by iknow... 2005.11.28 --//
	CAcModuleResourceOverride UseThis;	

	CTreeCtrl *pTreeCtrl = &m1_ctrlTree;
	m_cImageList.Create(IDB_TREEIMAGE, 16, 10, RGB(255, 255, 255));
	pTreeCtrl->SetImageList(&m_cImageList, TVSIL_NORMAL);
	// Branch 지점
/*	TVINSERTSTRUCT tvInsert;
	tvInsert.hParent = NULL;
	tvInsert.hInsertAfter = NULL;
	tvInsert.item.mask = TVIF_IMAGE|TVIF_TEXT;
	tvInsert.item.pszText = "Item Classes";
	tvInsert.item.iImage = 0;
	//tvInsert.item.iSelectedImage = 12;
    
	HTREEITEM hRoot = pTreeCtrl->InsertItem(&tvInsert);
	pTreeCtrl->SetItemData(hRoot, (DWORD_PTR)1);	//-- by iknow... 2007.5.2 --// x64 Migration
*/
}

void Dlg_Std::OnSelchanged1Tree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	TV_ITEM iItem=pNMTreeView->itemNew, oldItem = pNMTreeView->itemOld;

	CString ss, s1, s2, s3;
	s3 = m1_ctrlTree.GetItemText(iItem.hItem);

	if(iItem.lParam == 1)
	{
		HTREEITEM hParent2 = m1_ctrlTree.GetParentItem(iItem.hItem);
		if(hParent2 != NULL)
		{
			s2 = m1_ctrlTree.GetItemText(hParent2);
			if(s2.IsEmpty()) return;
			HTREEITEM hParent1 = m1_ctrlTree.GetParentItem(hParent2);
			if(hParent1 != NULL)
			{
				HTREEITEM hParent0 = m1_ctrlTree.GetParentItem(hParent1);
				if(hParent0 == m1_ctrlTree.GetRootItem())
				{
					s1 = m1_ctrlTree.GetItemText(hParent1);
					if(s1.IsEmpty()) return;
					UpdateList(s1,s2,s3);
					// 종류별 dwType으로 전환한다.
					if(s1.CollateNoCase(_T("H형강")) == 0 )
						m_dwType = S_H;
//-- by iknow... 2005.11.28 --//	LH 형강 없어서 표시되지 않는현상....
					if(s1.CollateNoCase(_T("LH형강")) == 0 )
						m_dwType = S_H;
					if(s1.CollateNoCase(_T("I형강")) == 0 )
						m_dwType = S_I;
					if(s1.CollateNoCase(_T("C형강")) == 0 )
						m_dwType = S_C;
					if(s1.CollateNoCase(_T("CT형강")) == 0 )
						m_dwType = S_CT;
					if(s1.CollateNoCase(_T("ㄱ형강")) == 0 )
						m_dwType = S_L;
					if(s1.CollateNoCase(_T("ㄷ형강")) == 0 )
						m_dwType = S_D;
					if(s1.CollateNoCase(_T("ㅁ형강")) == 0 )
						m_dwType = S_M;
				}
			}
		}
	}

/*	m_hTree = iItem.hItem;
	//아이콘 변경을 통해서 현재 편집중인 계획을 표현한다.
	HTREEITEM hRoot = Get1LevelChild(oldItem.hItem);
	if (hRoot)
	{	//해당 아이템의 이미지 정보를 가져온다.
		rItem.hItem = hRoot;
		m_wndTree.GetItem(&rItem);
		if (rItem.iImage > rItem.iSelectedImage)
		{
			int iImage = rItem.iImage;
			rItem.iImage = rItem.iSelectedImage;
			rItem.iSelectedImage = iImage;
		}
	}
	if (hRoot && m_wndTree.GetChildItem(hRoot)) //자식 노드도 존재할 경우
		m_wndTree.SetItem(hRoot, TVIF_IMAGE | TVIF_SELECTEDIMAGE, NULL, 
						rItem.iImage, rItem.iSelectedImage, 0, 0, NULL);
	if (!iItem.hItem) return;
	
	//계획에 해당하는 노드를 가져온다.
	hRoot = Get1LevelChild(iItem.hItem);
	if (hRoot)
	{	//해당 아이템의 이미지 정보를 가져온다.
		rItem.hItem = hRoot;
		m_wndTree.GetItem(&rItem);
		if (rItem.iImage < rItem.iSelectedImage)
		{
			int iImage = rItem.iImage;
			rItem.iImage = rItem.iSelectedImage;
			rItem.iSelectedImage = iImage;
		}
	}
	if (hRoot && m_wndTree.GetChildItem(hRoot)) 
		m_wndTree.SetItem(hRoot, TVIF_IMAGE | TVIF_SELECTEDIMAGE, NULL, 
							rItem.iImage, rItem.iSelectedImage, 0, 0, NULL);

	//선택 노드에 대한 정보를 구축해서 메인 프레임으로 전달한다.
	CString sRoot = hRoot ? m_wndTree.GetItemText(hRoot) : "";
	DWORD dwData = m_wndTree.GetItemData(iItem.hItem);
	NMHDR Info;
	Info.hwndFrom = m_hWnd;
	Info.idFrom = GetDlgCtrlID(); //윈도우 ID
	Info.code = dwData;
	AfxGetMainWnd()->SendMessage(WM_NOTIFY, (WPARAM)&sRoot, (LPARAM)&Info);*/
	*pResult = 0;
}

void Dlg_Std::OnItemchanged1List(NMHDR* pNMHDR, LRESULT* pResult) 
{
	HD_NOTIFY *phdn = (HD_NOTIFY *) pNMHDR;
	// TODO: Add your control notification handler code here
	UpdateData(true);
	ListToPreview();	
	*pResult = 0;
}


void Dlg_Std::On4Left() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	ListToPreview();	
}

void Dlg_Std::On4Top() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	ListToPreview();	
}


void Dlg_Std::OnChange3Angle() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(true);
	double ang = m3_dAngle;
	ListToPreview();	
}

void Dlg_Std::OnUpdate3Angle() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_UPDATE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CString sText;
	double ang = m3_dAngle;	
/*	CWnd *pWnd = GetDlgItem(IDC_3_ANGLE);
	pWnd->GetWindowText(sText);
	if(sText.IsEmpty()){
		pWnd->SetWindowText("0");
		this->SetFocus();
	}*/
}

void Dlg_Std::On30() 
{
	// TODO: Add your control notification handler code here
	m3_dAngle = 0;
	UpdateData(false);
	ListToPreview();
}

void Dlg_Std::On330() 
{
	// TODO: Add your control notification handler code here
	m3_dAngle = 30;
	UpdateData(false);
	ListToPreview();
}

void Dlg_Std::On345() 
{
	// TODO: Add your control notification handler code here
	m3_dAngle = 45;
	UpdateData(false);
	ListToPreview();	
}

void Dlg_Std::On390() 
{
	// TODO: Add your control notification handler code here
	m3_dAngle = 90;
	UpdateData(false);
	ListToPreview();
}

void Dlg_Std::OnSelchange5Layer() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	SetColorBtn();
}

void Dlg_Std::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	GetTreePath(m1_ctrlTree, m1_ctrlTree.GetSelectedItem(), g_strItemPath);

	g_nLastListPos = 0;
	POSITION pos = m1_ctrlList.GetFirstSelectedItemPosition();
	if (pos)
		g_nLastListPos = m1_ctrlList.GetNextSelectedItem(pos);

	CDialog::OnOK();
}
