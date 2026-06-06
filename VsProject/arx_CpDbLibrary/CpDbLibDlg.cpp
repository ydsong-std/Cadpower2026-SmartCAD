// CpDbLibDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpDbLibDlg.h"
#include "LibDraw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



//;코드	메이커	용량	크기		모델명		형태	파일명(이미지파일명)
//에어컨	LG	36평	750x1900x530	LH-K1300T	슬림	에어콘LG-750x1900x530-슬림형
//냉장고	삼성	24평	750x1900x530	sam-K1300T	업소용	에어콘LG-750x1900x530-업소용
//세탁기	대우	12평	750x1900x530	de-K1300T	벽걸이	에어콘LG-750x1900x530-벽걸이

//  목록을 파일에서 읽어와서 뿌려줌.
//  코드 .enum 으로 처리.
//	줄 선택 이벤트에서..
//	선택된 줄에서 코드를 읽어옴.
//	코드를 기준으로 하위 콤보가 결정됨... 메이커, 용량, 크기, 모델명. 형태. 파일명.
//	그림 타입을 결정. (보류.)
//	그림이 있으면. 그림 뿌려주기.
//	소트가 가능하도록 하자(보류.)
//	제품에 대한 코드를 enum으로 받아.. 처리 하도록. 하자.    
//  태그 목록을 읽어오자..
// 
// 콤보는 자동 확장 되어야 한다..

//[COMMON]
//CODECOUNT=3
//CODE1="냉장고"
//CODE2="세탁기"
//CODE3="에어콘"

//[CODE1]
//TYPECOUNT=3
//TYPE1="단문형"
//TYPE2="양문개페형"
//TYPE3="업소용"

//[CODE1]
//TYPECOUNT=3
//TYPE1="단문형"
//TYPE2="양문개페형"
//TYPE3="업소용"
//


/////////////////////////////////////////////////////////////////////////////
// CpDbLibDlg dialog


CpDbLibDlg::CpDbLibDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpDbLibDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpDbLibDlg)
	//}}AFX_DATA_INIT
	m_nColorIndex = 256; // 'by layer'
	m_strLayer = _T("0");
	m_bOpenDraw = TRUE;
	m_nSelection = 0;
}


void CpDbLibDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDbLibDlg)
	DDX_Check(pDX, IDC_CHECK_OPEN, m_bOpenDraw);
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_PIC_BMP, m_Bmp);
	DDX_Control(pDX, IDC_PIC_IMG, m_Img);	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpDbLibDlg, CDialog)
	//{{AFX_MSG_MAP(CpDbLibDlg)
	ON_BN_CLICKED(IDC_STATIC_GRID, OnStaticGrid)
	ON_BN_CLICKED(IDC_BUTTON_EXPORT, OnButtonExport)
	ON_BN_CLICKED(IDC_BUTTON_IMPORT, OnButtonImport)
	ON_BN_CLICKED(IDC_BUTTON_COLOR, OnButtonColor)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, OnButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
	ON_NOTIFY(GVN_SELCHANGED, IDC_STATIC_GRID, OnGridSelChange)		//-- by iknow... 2004.07.24 --//
	ON_WM_PAINT()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpDbLibDlg message handlers

BOOL CpDbLibDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	CRect rcGrid;
	GetDlgItem(IDC_STATIC_GRID)->GetWindowRect(&rcGrid);
	ScreenToClient(&rcGrid);
	m_GridCtrl.Create(rcGrid, this, IDC_STATIC_GRID, WS_CHILD|WS_BORDER|WS_TABSTOP|WS_VISIBLE);
	m_GridCtrl.SetSingleRowSelection();
	InitListData();

	LoadProfile();

	m_cbLayer.Init(m_strLayer);
	SetColor();
	m_GridCtrl.SetSelectRow(m_nSelection);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpDbLibDlg::InitListData()
{
	CString strFile = acpxLocation() + _T("\\LibNew\\EssLib\\library.ess");
	if (!LoadListData(strFile)) {
		AfxMessageBox(_T("데이터를 열수 없습니다. 불러올 파일을 선택하세요!"));	
		OnButtonImport();
		return;
	}
}

BOOL CpDbLibDlg::LoadListData(const CString& strFile)
{
	LibInfo info;
	BOOL ok = info.ReadData(strFile);
	if (!ok)	return FALSE;

	m_GridCtrl.SetRowCount(info.m_LibList.GetCount());		// 칸수 늘리기.

	int i=1;
	POSITION pos;
	pos=info.m_LibList.GetHeadPosition();
	while(pos){
		LibData* pData=(LibData*)info.m_LibList.GetNext(pos);
		if(pData!=NULL){
			m_GridCtrl.SetColumnData(i, *pData);
			i++;
		}
	}
	m_GridCtrl.AutoSizeColumns();
	return TRUE;
}


BOOL CpDbLibDlg::SaveListData(CString strFile)
{
	LibInfo info;
	int nCount = m_GridCtrl.GetRowCount();
	for (int i=1;i<nCount;i++) {
		LibData* pData = new LibData;
		m_GridCtrl.GetColumnData(i, *pData);
		info.m_LibList.AddTail(pData);
	}
	info.WriteData(strFile);
	return TRUE;
}

void CpDbLibDlg::LoadProfile(BOOL bLoad)
{
	CString strSec = _T("EleSymbolDraw");
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");

	if (bLoad)
	{
		_LoadPro(strSec, _T("nSelection"), m_nSelection, 1, strIni);
		_LoadPro(strSec, _T("strLayer"), m_strLayer, _T("0"), strIni);
		_LoadPro(strSec, _T("nColorIndex"), m_nColorIndex, 256, strIni);
		_LoadPro(strSec, _T("bOpenDraw"), m_bOpenDraw, 1, strIni);
	}
	else
	{
		_SavePro(strSec, _T("nSelection"), m_nSelection, strIni);
		_SavePro(strSec, _T("strLayer"), m_strLayer, strIni);
		_SavePro(strSec, _T("nColorIndex"), m_nColorIndex, strIni);
		_SavePro(strSec, _T("bOpenDraw"), m_bOpenDraw, strIni);
	}
}

void CpDbLibDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CDialog::OnPaint() for painting messages

	LibData data;
	if (m_GridCtrl.GetCurrentData(data)) 
	{
		m_GridCtrl.SetComboData(data.m_strCode);
		SetImage(data);		
		SetBmp(data);
	}
	m_Bmp.Invalidate();
	m_Img.Invalidate();
}


void CpDbLibDlg::SetBmp(const LibData &data)
{
	UINT uID;
	if (!_tcscmp(data.m_strCode, _T("냉장고"))) 
	{	
		if (!_tcscmp(data.m_strType, _T("단문형"))) 
			uID = IDB_BITMAP_FRIDGE;
		else if (!_tcscmp(data.m_strType, _T("양문형")))
			uID = IDB_BITMAP_FRIDGE2;
		else if (!_tcscmp(data.m_strType, _T("업소용")))
			uID = IDB_BITMAP_FRIDGE3;
		else
			uID = IDB_BITMAP_FRIDGE;
	} 
	else if(!_tcscmp(data.m_strCode, _T("세탁기"))) 
	{	
		if (!_tcscmp(data.m_strType, _T("일반")))
			uID = IDB_BITMAP_WASHER;
		else if (!_tcscmp(data.m_strType, _T("드럼"))) 
			uID = IDB_BITMAP_WASHER2;
		else
			uID = IDB_BITMAP_WASHER;
	} 
	else if(!_tcscmp(data.m_strCode, _T("에어컨"))) 
	{	
		if (!_tcscmp(data.m_strType, _T("슬림형")))
			uID = IDB_BITMAP_AIRCON;
		else if (!_tcscmp(data.m_strType, _T("벽걸이형"))) 
			uID = IDB_BITMAP_AIRCON2;
		else
			uID = IDB_BITMAP_AIRCON;
	}
	else
		uID = IDB_BITMAP_NOIMG;

	m_picBmp.Load(uID, _T("BMP"));

	CRect rect;
	m_Bmp.GetClientRect(rect);
	m_picBmp.Show(m_Bmp.GetDC(), rect);
}

void CpDbLibDlg::SetImage(const LibData &data)
{
//-- by iknow... 2007.4.24 --//
	CString strImg = acpxLocation() + _T("\\LibNew\\EssLib\\") + data.m_strFile;
	CFileFind ff;
	if (ff.FindFile(strImg))
		m_picImg.Load(strImg);
	else
		m_picImg.Load(IDB_BITMAP_NOIMG, _T("BMP"));

	CRect rect;
	m_Img.GetClientRect(rect);
	m_picImg.Show(m_Img.GetDC(), rect);
}

void CpDbLibDlg::OnStaticGrid() 
{
	// TODO: Add your control notification handler code here
}

void CpDbLibDlg::OnGridSelChange(NMHDR * pNotifyStruct, LRESULT * result)
{
	LibData data;
	if (m_GridCtrl.GetCurrentData(data)) 
	{
		m_GridCtrl.SetComboData(data.m_strCode);
		SetImage(data);		
		SetBmp(data);
	}
	m_GridCtrl.SendMessage(WM_PAINT);
}

void CpDbLibDlg::SetColor()
{
	int nColorLayer = m_cbLayer.GetSelLayerColor();
	m_bcColor.SetWindowText(AcadColorText(m_nColorIndex, TRUE));
	if (m_nColorIndex == 256) m_bcColor.SetBkColor(AcadRgb(nColorLayer));
	else m_bcColor.SetBkColor(AcadRgb(m_nColorIndex));
}

void CpDbLibDlg::OnButtonExport() 
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(FALSE, _T("ess"),  _T("*.ess"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,	
		_T("Data Files(*.ess)|*.ess|All Files(*.*)|*.*||"));	

	CString strPath = acpxDataLocation(8);	//-- by iknow... 2007.5.3 --//
	dlg.m_ofn.lpstrInitialDir = strPath;

	if (dlg.DoModal() == IDOK) {
		CString strFile = dlg.GetPathName();
		if (strFile.IsEmpty()) {
			AfxMessageBox(_T("화일 이름이 명시되지 않았습니다."), MB_ICONSTOP);	
			return;
		}
		SaveListData(strFile);	//
	}	
}

void CpDbLibDlg::OnButtonImport() 
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(TRUE, _T("ess"), _T("*.ess"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,	
		_T("Data Files(*.ess)|*.ess|All Files(*.*)|*.*||"));	

	CString strPath = acpxLocation() + _T("\\LibNew\\EssLib");
	dlg.m_ofn.lpstrInitialDir = strPath;

	if (dlg.DoModal() == IDOK) {
		CString strFile = dlg.GetPathName();
		if (strFile.IsEmpty()) {
			AfxMessageBox(_T("화일 이름이 명시되지 않았습니다."), MB_ICONSTOP);	
			return;
		}
		LoadListData(strFile);
	}
}

void CpDbLibDlg::OnButtonSave() 
{
	// TODO: Add your control notification handler code here
	if (AfxMessageBox(_T("현재 리스트의 내용을 저장할까요?"), MB_YESNO)!=IDOK) {	
		CString strFile = acpxLocation() + _T("\\LibNew\\EssLib\\library.ess");
		SaveListData(strFile);
	}
}


void CpDbLibDlg::OnButtonColor() 
{
	UpdateData(TRUE);
	int nColorLayer = m_cbLayer.GetSelLayerColor();

	int color = m_nColorIndex;
	if (!acedSetColorDialog(color, true, nColorLayer)) return;
	m_nColorIndex = color;

	SetColor();

	UpdateData(FALSE);	
}

LRESULT CpDbLibDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{
	UpdateData(TRUE);

	int nColorLayer = m_cbLayer.GetSelLayerColor();
	m_bcColor.SetBkColor(AcadRgb(nColorLayer));
	m_bcColor.SetWindowText(_T("ByLayer"));
	m_nColorIndex = 256;

	UpdateData(FALSE);
	return 1l;
}

void CpDbLibDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	LibDraw dr;
	LibData data;
	m_GridCtrl.GetCurrentData(data);
	dr.setDrawData(data, m_nColorIndex, m_strLayer, m_bOpenDraw);

	m_nSelection = m_GridCtrl.GetFocusCell().row;
	LoadProfile(FALSE);

	CDialog::OnOK();

	dr.draw();
}



void CpDbLibDlg::OnButtonAdd() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_GridCtrl.GetRowCount();
	m_GridCtrl.SetRowCount(nCount+1);	
}
