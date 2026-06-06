// CpWallHatchDlg.cpp : implementation file
//

#include "stdafx.h"		//-- by iknow... 2004.01.28 --//
#include "CpWallHatchDlg.h"
#include "CpWallTypeDlg.h"
#include "CpHatchTypeDlg.h"

//#include "CpTokenizer.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpWallHatchDlg dialog


CpWallHatchDlg::CpWallHatchDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpWallHatchDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpWallHatchDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	
	m_strRegPath=acpxProductKey()+_T("\\WallHatchDraw"); 	

	RegRead();	
}

CpWallHatchDlg::~CpWallHatchDlg()
{
}

void CpWallHatchDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);				
		reg.ReadValue(_T("WallIndex"),	m_nWallIndex);	 		
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);		
		m_nWallIndex=0;		

		RegWrite();
	}
}


void CpWallHatchDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	
	reg.WriteValue(_T("WallIndex"),		m_nWallIndex);	 		
}


void CpWallHatchDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpWallHatchDlg)
	DDX_Control(pDX, IDC_WHD_WLIST, m_wallList);
	DDX_Control(pDX, IDC_WHD_HLIST, m_hatchList);
	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpWallHatchDlg, CDialog)
	//{{AFX_MSG_MAP(CpWallHatchDlg)
	ON_BN_CLICKED(IDC_WHD_WADD,    OnWallTypeAdd)
	ON_BN_CLICKED(IDC_WHD_WDEL,    OnWallTypeDelete)
	ON_BN_CLICKED(IDC_WHD_WCOPY,   OnWallTypeCopy)
	ON_BN_CLICKED(IDC_WHD_HADD,    OnHatchTypeAdd)
	ON_BN_CLICKED(IDC_WHD_HDEL,    OnHatchTypeDelete)
	ON_BN_CLICKED(IDC_WHD_HCOPY,   OnHatchTypeCopy)
	ON_NOTIFY(NM_CLICK, IDC_WHD_HLIST, OnClickWhdHlist)
	ON_NOTIFY(NM_DBLCLK, IDC_WHD_HLIST, OnDblclkWhdHlist)
	ON_LBN_DBLCLK(IDC_WHD_WLIST, OnDblclkWhdWlist)
	ON_LBN_SELCHANGE(IDC_WHD_WLIST, OnSelchangeWhdWlist)
	//}}AFX_MSG_MAP

END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpWallHatchDlg message handlers



BOOL CpWallHatchDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_hImage.SubclassDlgItem(IDC_WHD_HIMAGE,this);

	InitHatchListData();
	InitWallListData();	

	ReadHatchPattern();

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CpWallHatchDlg::InitWallListData()
{	
	BOOL bRet=ReadWallHatchInfo();

	if(bRet==FALSE || m_wallList.GetCount()==0){
		m_wallList.AddString(_T("조적조 : 125+50+125")); 
		m_wallList.AddString(_T("콘크리트 : 200")); 
		m_whdInfo.AddWallType(_T("조적벽 : 125+50+125")); 
		m_whdInfo.AddWallType(_T("콘크리트 : 200")); 

		m_whdInfo.AddHatchInfo(0,_T("ANSI31"),_T("HAT"),256,10); 
		m_whdInfo.AddHatchInfo(0,_T("$단열재1"),_T("HAT"),256,10); 
		m_whdInfo.AddHatchInfo(0,_T("ANSI31"),_T("HAT"),256,10); 

		m_whdInfo.AddHatchInfo(1,_T("ANSI31"),_T("HAT"),256,10); 			
		 
		m_wallList.SetCurSel(0);
		OnSelchangeWhdWlist();
	}
	else{
		if(m_nWallIndex>=0 && m_nWallIndex< m_wallList.GetCount()) m_wallList.SetCurSel(m_nWallIndex);
		else m_wallList.SetCurSel(0);

		OnSelchangeWhdWlist();
	}	
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
BOOL CpWallHatchDlg::ReadWallHatchInfo()
{
	CString strFileName = acpxDataLocation(8) + _T("\\whd.dat");
	FILE* fp;
	if(fp = _tfopen(strFileName,_T("r")))
	{
		int index = 0;
		for(;;)
		{
			char buffer[100] = {0}; 	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
			fgets(buffer, 100, fp); 	
			if(feof(fp)) break;
			
			
			if(buffer[0]==_T('*'))
			{ 
				CString strTemp = CA2T(&buffer[1]);
				strTemp.TrimRight();				
				m_wallList.AddString(strTemp);				
				m_whdInfo.AddWallType(strTemp);
				index++;
			}
			else
			{
				CString strTemp = CA2T(buffer);
				strTemp.TrimLeft();
				strTemp.TrimRight();

				CString cs;
				CTokenizer tok(strTemp, _T(",")); 
	
				tok.Next(cs);
				CString strHatchName = cs;

				tok.Next(cs);
				CString strLayer = cs;

				tok.Next(cs);
				int nColor=_ttoi((LPCTSTR)cs);

				tok.Next(cs);
				double scale=_tstof((LPCTSTR)cs); 

				m_whdInfo.AddHatchInfo(index-1, strHatchName, strLayer, nColor, scale);
			}
		}
		fclose(fp);
		return TRUE;
	}
	return FALSE;	
}

//-- by iknow... 2006.5.23 --// AutoCAD 데이터 파일은 아스키로 유지됨..
void CpWallHatchDlg::ReadHatchPattern()
{
	CString strFileName=acpxLocation() + _T("\\acad.pat"); 

	FILE* fp;	
	if(fp = _tfopen((LPCTSTR)strFileName,_T("r")))
	{ 
		for(;;)
		{
			char buffer[100] = {0};		//-- by iknow... 2006.6.14 --// 아스키로 유지됨..
			fgets(buffer, 100, fp);
			if(feof(fp)) break;
			
			if(buffer[0]==_T('*'))
			{ 
				CString strTemp = GetHatchName(CA2T(&buffer[1]));
				m_hpatList.AddHead(strTemp);
				
			}
		}
		fclose(fp);
	}	
}

CString CpWallHatchDlg::GetHatchName(TCHAR* buffer) 
{
	CString strTemp;

	strTemp = buffer; // x64...
	
	strTemp.TrimRight();
	int pos=strTemp.Find(_T(',')); 
	if(pos>0){
		strTemp=strTemp.Left(pos);
		strTemp.TrimRight();
		return strTemp;
	}
	else 
		return strTemp;
}


void CpWallHatchDlg::InitHatchListData()
{
	m_hatchList.SetFullRowSel(TRUE);
	m_hatchList.SetParent(this);

	m_hatchList.InsertColumn(0, _T("해치패턴"), LVCFMT_CENTER, 90, 0);	// 50
	m_hatchList.InsertColumn(1, _T("레이어"), LVCFMT_CENTER, 80, 0);	// 100
	m_hatchList.InsertColumn(2, _T("색상"), LVCFMT_CENTER, 85, 0);	// 85
	m_hatchList.InsertColumn(3, _T("스케일"), LVCFMT_CENTER, 60, 0);	// 85

}


void CpWallHatchDlg::AddHatchInfo(CString strHatch,CString strLayer,int nColor,double scale)
{
	CString strColor,strScale;

	strColor.Format(_T("%d"),nColor); 

	if(strHatch.GetAt(0)==_T('$')) strScale=_T(""); 
	else xacStrFtos(scale,strScale); 		
	

	int count = m_hatchList.GetItemCount();
	int index = m_hatchList.InsertItem(count, strHatch);
	m_hatchList.SetItemText(index, 1, strLayer);	
	m_hatchList.SetItemText(index, 2, strColor);
	m_hatchList.SetItemText(index, 3, strScale);
}


void CpWallHatchDlg::OnWallTypeAdd()
{
	CpWallTypeDlg dlg;

	if(dlg.DoModal()==IDOK){
		CString strTemp=dlg.m_strWallType;

		if(strTemp.GetLength()>0){
			
			m_whdInfo.AddWallType(strTemp);
			
			m_wallList.AddString(strTemp);
			m_wallList.SetCurSel(m_wallList.GetCount()-1); 
		}
	}
}

void CpWallHatchDlg::OnWallTypeDelete()
{
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;

	m_wallList.DeleteString(curSel);
	m_wallList.SetCurSel(m_wallList.GetCount()-1); 

	m_whdInfo.RemoveAt(curSel);
}



void CpWallHatchDlg::OnWallTypeCopy()
{
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;

	CString strText;
	m_wallList.GetText(curSel,strText);	
	m_wallList.AddString(strText);

	m_whdInfo.CopyItem(curSel);

}

void CpWallHatchDlg::OnSelchangeWhdWlist() 
{
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;
	
	m_nWallIndex=curSel;

	m_hatchList.DeleteAllItems();

	CWallHatchInfo* pWall=m_whdInfo.GetListItem(curSel);
	if(pWall==NULL) return;

	POSITION pos;		

	pos=pWall->m_hatchList.GetHeadPosition();

	while(pos){
		CHatchInfo* pInfo=(CHatchInfo*)pWall->m_hatchList.GetNext(pos);
		if(pInfo!=NULL){			
			AddHatchInfo(pInfo->m_strHatchName,pInfo->m_strLayer,pInfo->m_nColor,pInfo->m_dScale); 
		}
	}
	
	if(m_hatchList.GetItemCount()>0){
		m_hatchList.SetItemState(0, LVIS_SELECTED , LVIS_SELECTED );
		CString strHatchName=m_hatchList.GetItemText(0,0);
		InitImage(strHatchName);
	}
	else InitImage(_T("")); 
}


void CpWallHatchDlg::OnDblclkWhdWlist() 
{
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;

	CString strText;
	m_wallList.GetText(curSel,strText);	

	CpWallTypeDlg dlg;
	dlg.m_strWallType =strText;
	
	if(dlg.DoModal()==IDOK){
		m_wallList.DeleteString(curSel); 
		m_wallList.InsertString(curSel,dlg.m_strWallType);
		m_wallList.SetCurSel(curSel);		

		CWallHatchInfo* pInfo=m_whdInfo.GetListItem(curSel);
		if(pInfo!=NULL){
			pInfo->m_strWallName =dlg.m_strWallType;
		}
	}	
}


void CpWallHatchDlg::OnHatchTypeAdd()
{
	CHatchTypeDlg dlg;
	
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;

	dlg.m_hpatList.AddTail(&m_hpatList);

	if(dlg.DoModal()==IDOK){		
		AddHatchInfo(dlg.m_strHatchName,dlg.m_szLayer,dlg.m_nColor,dlg.m_dScale); 
		
		m_whdInfo.AddHatchInfo(curSel,dlg.m_strHatchName,dlg.m_szLayer,dlg.m_nColor,dlg.m_dScale);

		int index=m_hatchList.GetItemCount()-1; 
		if(index>=0) m_hatchList.SetItemState(index, LVIS_SELECTED , LVIS_SELECTED );
		
		InitImage(dlg.m_strHatchName);
	}	

}

//삭제버튼
void CpWallHatchDlg::OnHatchTypeDelete()
{
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;

	int index = m_hatchList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;

	m_hatchList.DeleteItem(index); 
	
	m_whdInfo.RemoveAt(curSel,index);
	
	index=m_hatchList.GetItemCount()-1; 
	if(index>=0){
		m_hatchList.SetItemState(index, LVIS_SELECTED , LVIS_SELECTED );
		CString strHatchName=m_hatchList.GetItemText(index,0);
		InitImage(strHatchName);
	}
	else InitImage(_T("")); 

}

//복사버튼
void CpWallHatchDlg::OnHatchTypeCopy()
{
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;

	int index = m_hatchList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	
	CString strHatchName=m_hatchList.GetItemText(index,0);
	CString strLayer=m_hatchList.GetItemText(index,1);
	CString strColor=m_hatchList.GetItemText(index,2);
	CString strScale=m_hatchList.GetItemText(index,3);

	AddHatchInfo(strHatchName,strLayer,_ttoi((LPCTSTR)strColor),_tstof((LPCTSTR)strScale));

	m_whdInfo.CopyItem(curSel,index);

}

void CpWallHatchDlg::OnOK() 
{
	UpdateData(TRUE);
	
	RegWrite();
	
	m_whdInfo.SaveData(acpxDataLocation(8) + _T("\\whd.dat"));

	CDialog::OnOK();
}
	

void CpWallHatchDlg::OnClickWhdHlist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int index = m_hatchList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	
	CString strTemp=m_hatchList.GetItemText(index,0);

	InitImage(strTemp);
	

	*pResult = 0;
}

void CpWallHatchDlg::OnDblclkWhdHlist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int curSel=m_wallList.GetCurSel();
	if(curSel<0) return;

	int index = m_hatchList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	
	CString strHatchName=m_hatchList.GetItemText(index,0);
	CString strLayer=m_hatchList.GetItemText(index,1);
	CString strColor=m_hatchList.GetItemText(index,2);
	CString strScale=m_hatchList.GetItemText(index,3);

	CHatchTypeDlg dlg;
	
	dlg.m_hpatList.AddTail(&m_hpatList);
	dlg.m_strHatchName =strHatchName;
	dlg.m_szLayer =strLayer;
	dlg.m_nColor =_ttoi((LPCTSTR)strColor); 
	dlg.m_dScale=_tstof((LPCTSTR)strScale); 
	if(dlg.DoModal()==IDOK){
		m_hatchList.SetItemText(index,0,dlg.m_strHatchName);
		m_hatchList.SetItemText(index,1,dlg.m_szLayer);		
		
		strColor.Format(_T("%d"),dlg.m_nColor); 

		if(dlg.m_strHatchName.GetAt(0)==_T('$')) strScale=_T(""); 
		else xacStrFtos(dlg.m_dScale,strScale); 		

		m_hatchList.SetItemText(index,2,strColor);
		m_hatchList.SetItemText(index,3,strScale);

		CHatchInfo* pInfo=m_whdInfo.GetHatchListItem(curSel,index);
		if(pInfo!=NULL){
			pInfo->m_strHatchName =dlg.m_strHatchName;
			pInfo->m_strLayer=dlg.m_szLayer;
			pInfo->m_nColor =dlg.m_nColor;
			pInfo->m_dScale= dlg.m_dScale;
		}
//		AddHatchInfo(dlg.m_strHatchName,dlg.m_szLayer,dlg.m_nColor); 
	}	

	
	*pResult = 0;
}


void CpWallHatchDlg::InitImage(CString strName)
{
	CString szTemp;	
	
	if(strName.CompareNoCase(_T("$단열재1"))==0){ 
		szTemp.Format(_T("%s\\CADP2(*INS0*)"),acpxLocation(7));	 
	}else if(strName.CompareNoCase(_T("$단열재2"))==0){   
		szTemp.Format(_T("%s\\CADP2(*INS2*)"),acpxLocation(7));	 
	} 
	else{
		szTemp.Format(_T("%s\\ACAD(*%s*)"), acpxLocation() ,strName);	 
	}
	
	m_hImage.SetSlide(szTemp);	
	m_hImage.Invalidate();		

}


void CpWallHatchDlg::GetWallHatchInfo(CpWallHatchData& whdData)
{
	CWallHatchInfo* pInfo=m_whdInfo.GetListItem(m_nWallIndex);
	if(pInfo!=NULL)	whdData.m_hatchList.AddTail(&pInfo->m_hatchList); 
}
