#include "stdafx.h"
#include "AreaPropDlg.h"

IMPLEMENT_DYNAMIC(CAreaPropDlg, CDialog)

CAreaPropDlg::CAreaPropDlg(CLegalityAreaOption& op)	: CDialog(CAreaPropDlg::IDD)
	, m_nMultiBuild(BST_UNCHECKED)
	, m_buildStart(0)
	, m_buildEnd(0)
	, m_nMultiFloor(BST_UNCHECKED)
	, m_levelStartFloor(1)
	, m_levelEndFloor(0)
	, m_bFloorArea(TRUE)
	, m_option(op)
{
	
}

CAreaPropDlg::~CAreaPropDlg()
{

}

void CAreaPropDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Check(pDX, IDC_CHK_BUILDING, m_nMultiBuild);
	DDX_Check(pDX, IDC_CHK_FLOOR, m_nMultiFloor);

	DDX_Text(pDX, IDC_EDT_BSTART, m_buildStart);
	DDX_Text(pDX, IDC_EDT_BEND, m_buildEnd);
	DDX_Text(pDX, IDC_EDT_START_NUM, m_levelStartFloor);
	DDX_Text(pDX, IDC_EDT_END_NUM, m_levelEndFloor);

	DDV_MinMaxInt(pDX, m_buildStart, 0, 1000);
	DDV_MinMaxInt(pDX, m_buildEnd, 0, 1000);	
	DDV_MinMaxInt(pDX, m_levelStartFloor, 0, 1000);
	DDV_MinMaxInt(pDX, m_levelEndFloor, 0, 1000);

	DDX_Control(pDX, IDC_CMB_START_POS, m_cmbStartFloor);
	DDX_Control(pDX, IDC_CMB_END_POS, m_cmbEndFloor);
	DDX_Control(pDX, IDC_RAD_FLOOR_AREA, m_floorArea);
	DDX_Control(pDX, IDC_RAD_EXCT_AREA, m_exceptArea);
}

BEGIN_MESSAGE_MAP(CAreaPropDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CAreaPropDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHK_BUILDING, &CAreaPropDlg::OnBnClickedChkBuilding)
	ON_BN_CLICKED(IDC_CHK_FLOOR, &CAreaPropDlg::OnBnClickedChkFloor)
END_MESSAGE_MAP()

BOOL CAreaPropDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_option.Load();
	Update(FALSE);

	if( m_nMultiBuild == BST_CHECKED )
	{
		GetDlgItem(IDC_EDT_BSTART)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_BEND)->EnableWindow(TRUE);
	}

	if( m_nMultiFloor == BST_CHECKED )
	{
		GetDlgItem(IDC_CMB_END_POS)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_END_NUM)->EnableWindow(TRUE);
	}
	
	m_levelMap[_T('B')] = _T("지하");
	m_levelMap[_T('F')] = _T("지상");
	m_levelMap[_T('R')] = _T("옥탑");

	std::map<TCHAR, CString> ::iterator it;

	for(it=m_levelMap.begin(); it != m_levelMap.end(); it++)
	{
		m_cmbStartFloor.AddString(it->second);
		m_cmbEndFloor.AddString(it->second);
	}

	CString startFloor = m_levelMap[m_option.m_levelStartCode.GetAt(0)];
	CString endFloor   = m_levelMap[m_option.m_levelEndCode.GetAt(0)];
	int startIndex     = GetCmbboxIndexOf(&m_cmbStartFloor, startFloor);
	int endIndex       = GetCmbboxIndexOf(&m_cmbEndFloor, endFloor);

	if( startIndex == -1 ) startIndex = 0;
	if( endIndex   == -1 ) endIndex   = 0;

	m_cmbStartFloor.SetCurSel(startIndex);
	m_cmbEndFloor.SetCurSel(endIndex);

	if ( m_option.m_floorCode.CompareNoCase(_T("A")) == 0)
		m_floorArea.SetCheck(BST_CHECKED);
	else
		m_exceptArea.SetCheck(BST_CHECKED);

	return TRUE;
}

int CAreaPropDlg::GetCmbboxIndexOf(CComboBox* pCombo, CString item)
{
	if( pCombo == NULL ) return -1;

	int length = pCombo->GetCount();
	CString strItem = _T("");

	for(int i=0; i<length; i++)
	{	
		pCombo->GetLBText(i,strItem);
		if( strItem == item )
			return i;
	}
	return -1;
}

void CAreaPropDlg::Update(BOOL bUpdateData)
{
	if(bUpdateData)	 UpdateData(TRUE);
	
	if(bUpdateData)
	{
		m_option.m_bMultiBuild     = (m_nMultiBuild == BST_CHECKED) ? true : false;
		m_option.m_buildStart      = m_buildStart;
		m_option.m_buildEnd        = m_buildEnd;
		m_option.m_bMultiFloor     = (m_nMultiFloor == BST_CHECKED) ? true : false;
		m_option.m_levelStartCode  = m_levelStartCode;
		m_option.m_levelStartFloor = m_levelStartFloor;
		m_option.m_levelEndCode    = m_levelEndCode;
		m_option.m_levelEndFloor   = m_levelEndFloor;
		m_option.m_floorCode       = m_bFloorArea ? _T("A") : _T("R");
	}
	else
	{
		m_nMultiBuild     = (m_option.m_bMultiBuild == true) ? BST_CHECKED : BST_UNCHECKED;
		m_buildStart      = m_option.m_buildStart;
		m_buildEnd        = m_option.m_buildEnd;
		m_nMultiFloor     = (m_option.m_bMultiFloor == true) ? BST_CHECKED : BST_UNCHECKED;
		m_levelStartCode  = m_option.m_levelStartCode;
		m_levelStartFloor = m_option.m_levelStartFloor;
		m_levelEndCode    = m_option.m_levelEndCode;
		m_levelEndFloor   = m_option.m_levelEndFloor;
		m_bFloorArea      = (m_option.m_floorCode == "A")? true : false;
	}
	
	if(!bUpdateData) UpdateData(FALSE);
}

void CAreaPropDlg::OnBnClickedOk()
{
	Update(TRUE);
	
	CString curItemStart = _T("");
	CString curItemEnd   = _T("");
	std::map<TCHAR, CString> ::iterator it;

	m_cmbStartFloor.GetLBText(m_cmbStartFloor.GetCurSel(), curItemStart);
	m_cmbEndFloor.GetLBText(m_cmbEndFloor.GetCurSel(), curItemEnd);

	for(it=m_levelMap.begin(); it != m_levelMap.end(); it++)
	{
		TCHAR   key  = it->first;
		CString item = it->second;

		if( curItemStart == item ) m_option.m_levelStartCode = key;
		if( curItemEnd   == item ) m_option.m_levelEndCode   = key;
	}

	if( m_floorArea.GetCheck() == BST_CHECKED )
		m_option.m_floorCode = _T("A");
	else
		m_option.m_floorCode = _T("R");

	m_option.Save();
	OnOK();
}

void CAreaPropDlg::OnBnClickedChkBuilding()
{
	UpdateData(TRUE);

	if( m_nMultiBuild == BST_CHECKED )
	{
		GetDlgItem(IDC_EDT_BSTART)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_BEND)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_EDT_BSTART)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_BEND)->EnableWindow(FALSE);

		m_buildStart = 0;
		m_buildEnd = 0;

		UpdateData(FALSE);
	}
}

void CAreaPropDlg::OnBnClickedChkFloor()
{
	UpdateData(TRUE);

	if( m_nMultiFloor == BST_CHECKED )
	{
		GetDlgItem(IDC_CMB_END_POS)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDT_END_NUM)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_CMB_END_POS)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_END_NUM)->EnableWindow(FALSE);

		m_levelEndFloor = 0;

		UpdateData(FALSE);
	}
}
