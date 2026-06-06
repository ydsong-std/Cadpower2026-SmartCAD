// CpElevatorDlg.cpp : implementation file
//

#include "stdafx.h"		//-- by iknow... 2004.01.28 --//
#include "CpElevatorDlg.h"
#include "CpElevData.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpElevatorDlg dialog


CpElevatorDlg::CpElevatorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpElevatorDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpElevatorDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_strRegPath=acpxProductKey()+_T("\\Elevator2");	
	m_nPos=0;

	RegRead();	

	xacCreateLayer(m_strElevLayer,4);
	xacCreateLayer(m_strWallLayer,2);
}

CpElevatorDlg::~CpElevatorDlg()
{
}


void CpElevatorDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("Maker"),		m_nMaker);	
		reg.ReadValue(_T("Product"),	m_nProduct);	
		reg.ReadValue(_T("Num"),		m_nNum);	
		reg.ReadValue(_T("Method"),		m_nMethod);	
		reg.ReadValue(_T("Dist"),		m_nDist);	
		reg.ReadValue(_T("ElevLayer"),	m_strElevLayer);	
		reg.ReadValue(_T("WallLayer"),	m_strWallLayer);	
		reg.ReadValue(_T("ElevColor"),	m_nElevColor);	
		reg.ReadValue(_T("WallColor"),	m_nWallColor);		
		reg.ReadValue(_T("ElevPos"),	m_nPos);		
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);
		
		m_nMethod=0;
		m_nDist=1000;
		m_nMaker=0;
		m_nProduct=0;
		m_nNum=0;
		m_nPos=0;

		m_strElevLayer=CpGetDefaultLayer(_T("C15"));	
		if(m_strElevLayer.GetLength()==0){
			m_strElevLayer=_T("COR");	
		}
		m_strWallLayer=CpGetDefaultLayer(_T("C03"));	
		if(m_strWallLayer.GetLength()==0){
			m_strWallLayer=_T("COL");	
		}

		m_nElevColor=BYLAYER;     
		m_nWallColor=BYLAYER;  

		RegWrite();
	}
}



void CpElevatorDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);	
	reg.WriteValue(_T("Maker"),		m_nMaker);	
	reg.WriteValue(_T("Product"),	m_nProduct);	
	reg.WriteValue(_T("Num"),		m_nNum);	
	reg.WriteValue(_T("Method"),	m_nMethod);	
	reg.WriteValue(_T("Dist"),		m_nDist);	
	reg.WriteValue(_T("ElevLayer"),	m_strElevLayer);	
	reg.WriteValue(_T("WallLayer"),	m_strWallLayer);	
	reg.WriteValue(_T("ElevColor"),	m_nElevColor);	
	reg.WriteValue(_T("WallColor"),	m_nWallColor);	
	reg.WriteValue(_T("ElevPos"),	m_nPos);		
}



void CpElevatorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpElevatorDlg)
	DDX_Control(pDX, IDC_EVT_LIST, m_ListCtrl);	
	DDX_Control(pDX, IDC_EVT_ELEV_LAYER,	 m_cbElevLayer);
	DDX_Control(pDX, IDC_EVT_WALL_LAYER,	 m_cbWallLayer);
	DDX_Control(pDX, IDC_EVT_ELEV_COLOR,	 m_bcElevColor);
	DDX_Control(pDX, IDC_EVT_WALL_COLOR,	 m_bcWallColor);
	DDX_Text(pDX,IDC_EVT_OFFSET_DIST,m_nDist);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpElevatorDlg, CDialog)
	//{{AFX_MSG_MAP(CpElevatorDlg)
	ON_CBN_SELCHANGE(IDC_EVT_MAKER, OnSelchangeEvtMaker)
	ON_CBN_SELCHANGE(IDC_EVT_USE, OnSelchangeEvtUse)	
	ON_CBN_SELCHANGE(IDC_EVT_TYPE, OnSelchangeEvtType)
	ON_BN_CLICKED(IDC_EVT_ELEV_COLOR,	OnButtonElevColor)
	ON_BN_CLICKED(IDC_EVT_WALL_COLOR,	OnButtonWallColor)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_EVT_LIST, OnItemchangedList)
	ON_BN_CLICKED(IDC_EVT_POINT, OnEvtPoint)
	ON_BN_CLICKED(IDC_EVT_OFFSET, OnEvtOffset)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpElevatorDlg message handlers



BOOL CpElevatorDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_btnType1.SubclassDlgItem(IDC_EVT_IMAGE,this);

	m_cbElevLayer.Init(m_strElevLayer);
	m_cbWallLayer.Init(m_strWallLayer);

	SetColor(m_cbElevLayer,m_bcElevColor,m_nElevColor);
	SetColor(m_cbWallLayer,m_bcWallColor,m_nWallColor);
	
	InitListColumn();	

	InitMaker();
	InitProduct();
	InitSpeed();

	InitListData();

	CheckRadioButton(IDC_EVT_POINT,IDC_EVT_OFFSET,IDC_EVT_POINT+m_nMethod);
	EnDisMode();

	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


BOOL CpElevatorDlg::InitImage(int nType)
{
	CString szTemp;	
	
	szTemp.Format(_T("%s(*elev%d*)"),acpxLocation(7) + _T("\\cpx"),nType+1);		
	
	m_btnType1.SetSlide(szTemp);	
	m_btnType1.Invalidate();		

	return TRUE;
}

void CpElevatorDlg::InitListColumn()
{
	// List 각 컬럼들의 이름
	static _TCHAR *ColumnLabel[6] = { 
		_T("속도"),_T("인승"), _T("Kg"), _T("W"), _T("A x B"),_T("X x Y") };

	// List 각 컬럼들의 간격
	static int ColumnWidth[6] =  {40, 80, 80, 60, 100,100};

	for(int i = 0; i < 6; i++)
		m_ListCtrl.InsertColumn(i, ColumnLabel[i], LVCFMT_CENTER, ColumnWidth[i], i);

	m_ListCtrl.SetFullRowSel(TRUE);
}

void CpElevatorDlg::InitListData()
{
	CpElevInfo eInfo;
	CString strFileName;
	
	strFileName=GetFileName();

	eInfo.ReadData(strFileName);

	m_ListCtrl.DeleteAllItems();
	m_OffsetList.RemoveAll();
	
	InitImage(eInfo.m_nType);
	m_nType=eInfo.m_nType;

	int i=0;
	POSITION pos;	
	
	pos=eInfo.m_elevList.GetHeadPosition();
	while(pos){
		CpElevData* pData=(CpElevData*)eInfo.m_elevList.GetNext(pos);
		if(pData!=NULL){
			if(pData->m_strOutSize[m_nNum]!=_T("-")){	
				m_ListCtrl.InsertItem(i, pData->m_strSpeed);			
				m_ListCtrl.SetItemText(i, 1, pData->m_strMan);
				m_ListCtrl.SetItemText(i, 2, pData->m_strKg);
				m_ListCtrl.SetItemText(i, 3, pData->m_strWidth);
				m_ListCtrl.SetItemText(i, 4, pData->m_strInSize);
				m_ListCtrl.SetItemText(i, 5, pData->m_strOutSize[m_nNum]);
				m_OffsetList.AddTail(pData->m_strOffset);

				i++;
			}
		}
	}

	if(i>0 && m_nPos<i){		
		m_ListCtrl.SetItemState(m_nPos, LVIS_SELECTED , LVIS_SELECTED );
	}
}

void CpElevatorDlg::InitMaker()
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_EVT_MAKER);
	pCombo->AddString(_T("LG-OTIS"));	
	pCombo->AddString(_T("현대"));	
	pCombo->AddString(_T("동양"));	
	pCombo->SetCurSel(m_nMaker);	
}

void CpElevatorDlg::InitProduct()
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_EVT_USE);
	pCombo->ResetContent();

	switch(m_nMaker){
	case 0:
		pCombo->AddString(_T("중저속DI"));	
		pCombo->AddString(_T("초고속DI"));	
		pCombo->AddString(_T("시그마(아파트용) TRUNK형"));		
		pCombo->AddString(_T("시그마(아파트용) 일반형"));		
		pCombo->AddString(_T("병원용 BED용 로프식(관통형)"));	
		pCombo->AddString(_T("병원용 BED용 로프식(일방형)"));	
		pCombo->AddString(_T("병원용 BED용 유압식(관통형)"));	
		pCombo->AddString(_T("병원용 BED용 유압식(일방형)"));		
		break;
	case 1:
		pCombo->AddString(_T("중저속 주택용(트렁크부착)"));	
		pCombo->AddString(_T("중저속 승객용 ROPE식"));	
		pCombo->AddString(_T("고속 승객용 ROPE식"));	
		pCombo->AddString(_T("병원용 ROPE식(표준형)"));	
		pCombo->AddString(_T("병원용 ROPE식(관통형)"));	
		break;
	case 2:
		pCombo->AddString(_T("일반빌딩 및 아파트용"));	
		pCombo->AddString(_T("고층용"));	
		pCombo->AddString(_T("아파트용(운구형)"));	
		pCombo->AddString(_T("병원용"));	
		break;
	}
	pCombo->SetCurSel(m_nProduct);		
}

CString CpElevatorDlg::GetFileName()
{
	CString strFile,prodName,retStr;
	int nIndex;
	
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_EVT_USE);
	nIndex=pCombo->GetCurSel();
	pCombo->GetLBText(nIndex,prodName);

	switch(m_nMaker){
	case 0:
		if(prodName.CompareNoCase(_T("중저속DI"))==0)						  strFile=_T("[LG-OTIS] 중저속DI.evt");					
		else if(prodName.CompareNoCase(_T("초고속DI"))==0)					  strFile=_T("[LG-OTIS] 초고속DI.evt");	
		else if(prodName.CompareNoCase(_T("시그마(아파트용) TRUNK형"))==0)	  strFile=_T("[LG-OTIS] 시그마(아파트용) TRUNK형.evt");			
		else if(prodName.CompareNoCase(_T("시그마(아파트용) 일반형"))==0)	  strFile=_T("[LG-OTIS] 시그마(아파트용) 일반형.evt");			
		else if(prodName.CompareNoCase(_T("병원용 BED용 로프식(관통형)"))==0) strFile=_T("[LG-OTIS] 병원용 BED용 로프식(관통형).evt");	
		else if(prodName.CompareNoCase(_T("병원용 BED용 로프식(일방형)"))==0) strFile=_T("[LG-OTIS] 병원용 BED용 유압식(일방형).evt");	
		else if(prodName.CompareNoCase(_T("병원용 BED용 유압식(관통형)"))==0) strFile=_T("[LG-OTIS] 병원용 BED용 유압식(관통형).evt");	
		else if(prodName.CompareNoCase(_T("병원용 BED용 유압식(일방형)"))==0) strFile=_T("[LG-OTIS] 병원용 BED용 로프식(일방형).evt");		
		break;
	case 1:
		if(prodName.CompareNoCase(_T("중저속 주택용(트렁크부착)"))==0)		  strFile=_T("[현대] 중저속 주택용(트렁크부착).evt");	
		else if(prodName.CompareNoCase(_T("중저속 승객용 ROPE식"))==0)		  strFile=_T("[현대] 중저속 승객용 ROPE식.evt");	
		else if(prodName.CompareNoCase(_T("고속 승객용 ROPE식"))==0)		  strFile=_T("[현대] 고속 승객용 ROPE식.evt");	
		else if(prodName.CompareNoCase(_T("병원용 ROPE식(표준형)"))==0)		  strFile=_T("[현대] 병원용 ROPE식(표준형).evt");	
		else if(prodName.CompareNoCase(_T("병원용 ROPE식(관통형)"))==0)		  strFile=_T("[현대] 병원용 ROPE식(관통형).evt");	
		break;
	case 2:
		if(prodName.CompareNoCase(_T("일반빌딩 및 아파트용"))==0)			  strFile=_T("[동양] 일반빌딩 및 아파트용.evt");	
		else if(prodName.CompareNoCase(_T("고층용"))==0)			          strFile=_T("[동양] 고층용.evt");	
		else if(prodName.CompareNoCase(_T("아파트용(운구형)"))==0)            strFile=_T("[동양] 아파트용(운구형).evt");	
		else if(prodName.CompareNoCase(_T("병원용"))==0)                      strFile=_T("[동양] 병원용.evt");	
		break;
	}
	

	retStr.Format(_T("%s\\%s"),acpxDataLocation(8),strFile);	
	return retStr;
}	


void CpElevatorDlg::InitSpeed()
{	
	CComboBox* pCombo1=(CComboBox*)GetDlgItem(IDC_EVT_TYPE);
	pCombo1->ResetContent();


	switch(m_nMaker){
	case 0:
		switch(m_nProduct){
		case 0:  
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			break;
		case 1:
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			pCombo1->AddString(_T("3대 병렬"));	
			break;
		case 2:
			pCombo1->AddString(_T("1대 단독"));	
			break;
		case 3:
			pCombo1->AddString(_T("1대 단독"));	
			break;
		case 4:
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			break;
		case 5:
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			break;
		case 6:
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			break;
		case 7:
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			break;
		}
		break;
	case 1:
		switch(m_nProduct){
		case 0:  
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			pCombo1->AddString(_T("3대 병렬"));	
			break;
		case 1:  
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			pCombo1->AddString(_T("3대 병렬"));	
			break;
		case 2:  
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			pCombo1->AddString(_T("3대 병렬"));	
			break;
		case 3:
			pCombo1->AddString(_T("1대 단독"));			
			break;
		case 4:
			pCombo1->AddString(_T("1대 단독"));			
			break;
		}
		break;
	case 2:
		switch(m_nProduct){
		case 0:  
			pCombo1->AddString(_T("1대 단독"));	
			pCombo1->AddString(_T("2대 병렬"));	
			break;
		case 1:  
			pCombo1->AddString(_T("2대 병렬"));	
			pCombo1->AddString(_T("3대 병렬"));	
			pCombo1->AddString(_T("4대 병렬"));	
			break;
		case 2:  
			pCombo1->AddString(_T("1대 단독"));		
			break;
		case 3:
			pCombo1->AddString(_T("1대 단독"));		
			break;
		}
		break;
	}

	pCombo1->SetCurSel(m_nNum);
}

void CpElevatorDlg::OnOK() 
{
	// TODO: Add extra validation here	
	if(m_nPos<0 || m_nPos>=m_ListCtrl.GetItemCount()){
		AfxMessageBox(_T("선택된 항목이 없습니다."));	
		return;
	}

	CDialog::OnOK();
	
	UpdateData(TRUE);

	

	CString szMan,szWidth,szSize,szOffset;

	szMan = m_ListCtrl.GetItemText(m_nPos, 1);
	m_nMan=_ttoi((LPCTSTR)szMan);	

	szWidth = m_ListCtrl.GetItemText(m_nPos, 3);
	m_nWidth=_ttoi((LPCTSTR)szWidth);	

	szSize = m_ListCtrl.GetItemText(m_nPos, 4);
	GetSize(szSize,m_nInWidth,m_nInDepth);


	szSize = m_ListCtrl.GetItemText(m_nPos, 5);
	GetSize(szSize,m_nOutWidth,m_nOutDepth);
	
	POSITION pos=m_OffsetList.FindIndex(m_nPos);
	szOffset=m_OffsetList.GetAt(pos);
	m_nOffset=_ttoi((LPCTSTR)szOffset);	

	int nIndex;
	CString strType;

	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_EVT_TYPE);
	nIndex=pCombo->GetCurSel();
	pCombo->GetLBText(nIndex,strType);

	m_nElevNum=_ttoi((LPCTSTR)strType.Mid(0,1));	

	RegWrite();
}
	
void CpElevatorDlg::GetSize(CString strSize,int& nWidth,int& nDepth)
{
	CTokenizer tok(strSize, _T("x"));	
	CString cs;
	
	tok.Next(cs);
	nWidth=_ttoi((LPCTSTR)cs);	

	tok.Next(cs);
	nDepth=_ttoi((LPCTSTR)cs);	
}

void CpElevatorDlg::OnSelchangeEvtMaker() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_EVT_MAKER);
	m_nMaker=pCombo->GetCurSel();
	m_nProduct=0;
	m_nNum=0;

	InitProduct();	
	InitListData();

}

void CpElevatorDlg::OnSelchangeEvtUse() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_EVT_USE);
	m_nProduct=pCombo->GetCurSel();
	m_nNum=0;

	InitSpeed();
	InitListData();
}


void CpElevatorDlg::OnSelchangeEvtType() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_EVT_TYPE);
	m_nNum=pCombo->GetCurSel();	

	InitListData();
}

void CpElevatorDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


LRESULT CpElevatorDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor;

	if ((UINT)wParam == IDC_EVT_ELEV_LAYER) {
		nLayerColor = m_cbElevLayer.GetSelLayerColor();		
		m_strElevLayer = m_cbElevLayer.GetName();
		if(m_nElevColor==256){
			m_bcElevColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcElevColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_EVT_WALL_LAYER) {
		nLayerColor = m_cbWallLayer.GetSelLayerColor();		
		m_strWallLayer = m_cbWallLayer.GetName();
		if(m_nWallColor==256){
			m_bcWallColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcWallColor.SetWindowText(_T("ByLayer"));
		}	
	}	

	return 1L;
}

void CpElevatorDlg::OnButtonElevColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nElevColor;
	int nLayerColor = m_cbElevLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nElevColor = color;
	SetColor(m_cbElevLayer,m_bcElevColor,m_nElevColor);	
}


void CpElevatorDlg::OnButtonWallColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nWallColor;
	int nLayerColor = m_cbWallLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nWallColor = color;
	SetColor(m_cbWallLayer,m_bcWallColor,m_nWallColor);	
}

void CpElevatorDlg::OnItemchangedList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM* plvItem = &pDispInfo->item;

	m_nPos=pNMListView->iItem;

	
	*pResult = 0;
}

void CpElevatorDlg::GetElevInfo(CpElevatorData& elevData)
{
	elevData.m_nMethod		= m_nMethod;
	elevData.m_nDist		= m_nDist;
	elevData.m_nType	    = m_nType;
	elevData.m_nMan			= m_nMan;
	elevData.m_nElevNum		= m_nElevNum;
	elevData.m_nWidth	    = m_nWidth;
	elevData.m_nOffset		= m_nOffset;
	elevData.m_nInWidth     = m_nInWidth;
	elevData.m_nInDepth     = m_nInDepth;
	elevData.m_nOutWidth    = m_nOutWidth;
	elevData.m_nOutDepth    = m_nOutDepth;
	elevData.m_strElevLayer = m_strElevLayer;
	elevData.m_strWallLayer = m_strWallLayer;
	elevData.m_nElevColor   = m_nElevColor;
	elevData.m_nWallColor   = m_nWallColor;

}


void CpElevatorDlg::OnEvtPoint() 
{
	m_nMethod=0;
	EnDisMode();
}

void CpElevatorDlg::OnEvtOffset() 
{
	m_nMethod=1;

	EnDisMode();	
}

void CpElevatorDlg::EnDisMode()
{
	if(m_nMethod==1){
		dlgEnableWindow(this,IDC_EVT_OFFSET_DIST,TRUE);		
	}
	else{
		dlgEnableWindow(this,IDC_EVT_OFFSET_DIST,FALSE);		
	}
}

