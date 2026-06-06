// CpDivideDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpDivideDlg.h"
#include "CpSelectBlockDlg.h"
#include "CpCommonVars.h"
//#include "CpRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpDivideDlg dialog


CpDivideDlg::CpDivideDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpDivideDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpDivideDlg)	
	m_bAlignment = TRUE;	
	m_nOffset = 30;
	m_nCount = 5;
	m_strEntity = _T("");
	//}}AFX_DATA_INIT

	m_strRegPath=gapRegRoot+_T("\\CpDivide"); 

	RegRead();

	m_bBlockIcon = FALSE;
	m_nDoneMode = 0;
	m_strBlockName = _T(""); 
}


void CpDivideDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(HKEY_CURRENT_USER, m_strRegPath)){
		reg.Open(HKEY_CURRENT_USER,m_strRegPath);		
		
		reg.ReadValue(_T("Type"),		 m_nType);	 	
		reg.ReadValue(_T("ObjectType"),  m_nObjectType); 
		reg.ReadValue(_T("DivideCount"), m_nCount); 
		reg.ReadValue(_T("MeasureOffset"),m_nOffset); 
		reg.ReadValue(_T("Alignment"),   m_bAlignment); 
	}
	else{
		reg.CreateKey(HKEY_CURRENT_USER, m_strRegPath);

		m_nType = 0;
		m_nObjectType = 2;
		m_bAlignment = TRUE;

		RegWrite();
	}
}

void CpDivideDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(HKEY_CURRENT_USER,m_strRegPath);


	reg.WriteValue(_T("Type"),		  m_nType);	  	
	reg.WriteValue(_T("ObjectType"),  m_nObjectType); 
	reg.WriteValue(_T("DivideCount"), m_nCount); 
	reg.WriteValue(_T("MeasureOffset"),m_nOffset); 
	reg.WriteValue(_T("Alignment"),   m_bAlignment); 	
	
}


void CpDivideDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDivideDlg)	
	DDX_Control(pDX, IDC_CP_BROWSE, m_btnBrowse);
	DDX_Control(pDX, IDC_CP_BLIST, m_cbBlockList);	
	DDX_Check(pDX, IDC_CP_CHECK1, m_bAlignment);
	DDX_Text(pDX, IDC_CP_OFFSET, m_nOffset);
	DDX_Text(pDX, IDC_CP_COUNT, m_nCount);
	DDX_Control(pDX,IDC_CP_SELOBJ, m_btnSelect);	
	DDX_Text(pDX, IDC_CP_ETEXT, m_strEntity);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpDivideDlg, CDialog)
	//{{AFX_MSG_MAP(CpDivideDlg)
	ON_BN_CLICKED(IDC_CP_DIVIDE, OnCpDivide)
	ON_BN_CLICKED(IDC_CP_MEASURE, OnCpMeasure)
	ON_BN_CLICKED(IDC_CP_SELOBJ, OnCpSelobj)
	ON_BN_CLICKED(IDC_CP_BLOCK, OnCpBlock)
	ON_BN_CLICKED(IDC_CP_POINT, OnCpPoint)
	ON_BN_CLICKED(IDC_CP_SPLIT, OnCpSplit)
	ON_BN_CLICKED(IDC_CP_ENTITY, OnCpEntity)
	ON_BN_CLICKED(IDC_CP_BROWSE, OnCpBrowse)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpDivideDlg message handlers

BOOL CpDivideDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_btnSelect.SetIcon(IDI_SELOBJ,16,16);
	m_btnSelect.SetFlat(FALSE);
	m_btnSelect.DrawTransparent();
	
	InitTypeMode();
	InitObjectType();
	GetBlockNameList();


	m_strEntity.Format(_T(": %d개 객체 선택됨"),m_idArr.length()); 
	
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpDivideDlg::InitObjectType()
{
	CButton* pButton = NULL;
	
	switch(m_nObjectType)
	{
	case 0:  
		pButton =(CButton*)GetDlgItem(IDC_CP_ENTITY); 
		m_btnBrowse.EnableWindow(FALSE);
		m_btnSelect.EnableWindow(TRUE);
		m_cbBlockList.EnableWindow(FALSE);
		break;
	case 1:  
		pButton =(CButton*)GetDlgItem(IDC_CP_BLOCK); 
		m_btnBrowse.EnableWindow(TRUE);
		m_btnSelect.EnableWindow(FALSE);
		m_cbBlockList.EnableWindow(TRUE);
		break;
	case 2:  
		pButton =(CButton*)GetDlgItem(IDC_CP_POINT); 
		m_btnBrowse.EnableWindow(FALSE);
		m_btnSelect.EnableWindow(FALSE);
		m_cbBlockList.EnableWindow(FALSE);
		break;
	case 3:  
		pButton =(CButton*)GetDlgItem(IDC_CP_SPLIT); 
		m_btnBrowse.EnableWindow(FALSE);
		m_btnSelect.EnableWindow(FALSE);
		m_cbBlockList.EnableWindow(FALSE);
		break;
	}

	if(pButton!=NULL) pButton->SetCheck(TRUE);
}

void CpDivideDlg::InitTypeMode()
{
	CButton* pButton = NULL;

	CWnd* pWnd1 = GetDlgItem(IDC_CP_COUNT);
	CWnd* pWnd2 = GetDlgItem(IDC_CP_OFFSET);

	switch(m_nType)
	{
	case 0:
		pButton =(CButton*)GetDlgItem(IDC_CP_DIVIDE); 
		pWnd1->EnableWindow(TRUE);
		pWnd2->EnableWindow(FALSE);
		break;
	case 1:
		pButton =(CButton*)GetDlgItem(IDC_CP_MEASURE); 
		pWnd1->EnableWindow(FALSE);
		pWnd2->EnableWindow(TRUE);
		break;
	}
	if(pButton!=NULL) pButton->SetCheck(TRUE);
}

void CpDivideDlg::GetBlockNameList()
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
		TCHAR *buf; 
		if ((es = pBTR->getName(buf)) != Acad::eOk) {
			delete pIter;
			pBTR->close();
			pBT->close();
			return;
		}
		strName = buf;
		free(buf);
		if (strName[0] == _T('*') || _tcschr(strName, _T('|')) != NULL) { // Xref내 블록 제외..   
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

void CpDivideDlg::OnCpDivide() 
{
	m_nType = 0;
	InitTypeMode();	
}

void CpDivideDlg::OnCpMeasure() 
{
	m_nType = 1;
	InitTypeMode();		
}


void CpDivideDlg::OnCpEntity() 
{
	m_nObjectType =0;
	InitObjectType();
	
}


void CpDivideDlg::OnCpBlock() 
{
	m_nObjectType = 1;
	InitObjectType();
	
}

void CpDivideDlg::OnCpPoint() 
{
	m_nObjectType = 2;
	InitObjectType();
	
}

void CpDivideDlg::OnCpSplit() 
{
	m_nObjectType = 3;
	InitObjectType();
	
}


void CpDivideDlg::OnCpBrowse() 
{
	CpSelectBlockDlg dlg;

	if(m_bBlockIcon==FALSE){
		int ret = ads_command(RTSTR, _T("BLOCKICON"), RTSTR, _T("*"), RTNONE); // Document Comtext...  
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

void CpDivideDlg::OnCpSelobj() 
{
	m_nDoneMode =1;

	m_idArr.removeSubArray(0,m_idArr.length()-1);
	CDialog::OnOK();
}


void CpDivideDlg::OnOK() 
{
	UpdateData(TRUE);
	
	m_cbBlockList.GetWindowText(m_strBlockName);
	
	m_nDoneMode =0;
	
	RegWrite();
	
	CDialog::OnOK();
}


