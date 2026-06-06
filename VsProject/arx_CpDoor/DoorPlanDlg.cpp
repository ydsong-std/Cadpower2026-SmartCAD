// DoorPlanDlg.cpp : implementation file
//

#include "stdafx.h"
//#include "AcadStdAfx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"
//#include "AcExtensionModule.h"

#include "DoorPlanDlg.h"
#include "DoorCFG.h"
#include "DoorConfigDlg.h"
#include "DoorLayerDlg.h"
#include "DoorTypeDlg.h"
//#include "common.h" // blocked by lado
//#include <afxcoll.h> // blocked by lado



/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CDoorCFG* m_pDoorCFG;

extern CStringArray DoorSizeList;
extern CStringArray FrameWidthList;
extern CStringArray PosValueList;

/////////////////////////////////////////////////////////////////////////////
// CDoorPlanDlg dialog

CDoorPlanDlg::CDoorPlanDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDoorPlanDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDoorPlanDlg)
	m_CheckPoint = FALSE;
	m_WallDist = 0.0;
	//}}AFX_DATA_INIT
}


void CDoorPlanDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDoorPlanDlg)
	DDX_Control(pDX, IDC_DOOR_MARGIN, m_ctrlDoorPos);
	DDX_Control(pDX, IDC_DOOR_MARGIN_VALUE, m_DoorMargin);
	DDX_Control(pDX, IDC_DOOR_FRAME_WIDTH, m_FrameWidth);
	DDX_Control(pDX, IDC_DOOR_SIZE, m_DoorSize);
	DDX_Control(pDX, IDC_DOOR_TYPE_SELECT, m_DoorType);
	DDX_Check(pDX, IDC_CHECK_POINT, m_CheckPoint);
	DDX_Text(pDX, IDC_DOOR_WALLDIST, m_WallDist);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDoorPlanDlg, CDialog)
	//{{AFX_MSG_MAP(CDoorPlanDlg)
	ON_BN_CLICKED(IDC_DOOR_TYPE_SELECT, OnDoorTypeSelect)
	ON_BN_CLICKED(IDC_DOOR_SETTING, OnDoorSetting)
	ON_BN_CLICKED(IDC_DOOR_LAYER, OnDoorLayer)
	ON_CBN_SELCHANGE(IDC_DOOR_SILL_SELECT, OnSelchangeDoorSillSelect)
	ON_CBN_SELCHANGE(IDC_DOOR_MARGIN, OnSelchangeDoorMargin)
	ON_CBN_SELCHANGE(IDC_DOOR_METHOD, OnSelchangeDoorMethod)
	ON_BN_CLICKED(IDC_DOOR_FRAME_CHECK, OnDoorFrameCheck)
	ON_CBN_SELCHANGE(IDC_DOOR_FRAME_WIDTH, OnSelchangeDoorFrameWidth)
	ON_CBN_SELCHANGE(IDC_DOOR_MARGIN_VALUE, OnSelchangeDoorMarginValue)
	ON_EN_CHANGE(IDC_DOOR_WALLDIST, OnChangeDoorWalldist)
	ON_CBN_KILLFOCUS(IDC_DOOR_FRAME_WIDTH, OnKillfocusDoorFrameWidth)
	ON_CBN_KILLFOCUS(IDC_DOOR_SIZE, OnKillfocusDoorSize)
	ON_CBN_KILLFOCUS(IDC_DOOR_MARGIN_VALUE, OnKillfocusDoorMarginValue)
	ON_BN_CLICKED(IDC_CHECK_POINT, OnCheckPoint)
	ON_BN_CLICKED(IDC_DOOR_KIND, OnDoorKind)

	ON_CBN_SELCHANGE(IDC_DOOR_DATUM_POINT, OnSelchangeDoorDatumPoint)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDoorPlanDlg message handlers

void CDoorPlanDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	int nPos = m_DoorSize.GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		m_DoorSize.GetLBText(nPos, szTemp);		
		int nDoorSize = _ttoi((LPCTSTR)szTemp);	
		m_pDoorCFG->setDoorSize(nDoorSize);
	} 

	BOOL bol = m_pDoorCFG->getFrameCheck();
	if (bol) m_pDoorCFG->setFrameCheck(FALSE);
	else m_pDoorCFG->setFrameCheck(TRUE);
	m_pDoorCFG->setCheckPoint(m_CheckPoint);

//-- by iknow... 2003.12.04 --//	OnOK시 환경값 저장.
	m_pDoorCFG->saveDoorCFG();
	CDialog::OnOK();
}

void CDoorPlanDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

/*BOOL CDoorPlanDlg::Create(CWnd* pParent)
{
	return CDialog::Create(CDoorPlanDlg::IDD, pParent);
}*/

/*void CDoorPlanDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnOK();

	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
	//endDoorPlanDlg();
}*/

/*void CDoorPlanDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnSysCommand(nID, lParam);
	if (nID == SC_CLOSE)
		OnClose();
}*/

/*void CDoorPlanDlg::OnDoorClose() 
{
	// TODO: Add your control notification handler code here
	OnClose();
}*/

BOOL CDoorPlanDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	m_bmpDoorKind.Attach(IDC_DOOR_KIND, this);
	m_bmpDoorKind.SetToolTip(_T("Detail/Simple 변환"));	

	m_CheckPoint = m_pDoorCFG->getCheckPoint();
	GetDlgItem(IDC_DOOR_WALLDIST)->EnableWindow(m_CheckPoint);

	m_WallDist = m_pDoorCFG->getWallDist();

	if (!InitDoorType(FALSE)) return FALSE;
	if (!InitDoorSize()) return FALSE;
	if (!InitDoorSill()) return FALSE;
	if (!InitDoorPosition()) return FALSE;
	if (!InitDoorMethod()) return FALSE;
	if (!InitDoorFrame()) return FALSE;
	if (!InitWallDist()) return FALSE;
	if (!InitDatumPoint()) return FALSE;

	int i;
	
	i = m_DoorSize.GetCurSel();
	if (i == CB_ERR && m_DoorSize.GetCount()) m_DoorSize.SetCurSel(0);

	m_FrameWidth.EnableWindow(m_pDoorCFG->getFrameCheck());

	UpdateData(FALSE);

	return TRUE;
}

BOOL CDoorPlanDlg::InitDoorType(BOOL _SET)
{

	int nDetailBitmap[] = { 
		IDB_DOOR_DETAIL1, IDB_DOOR_DETAIL2, IDB_DOOR_DETAIL3, IDB_DOOR_DETAIL4, 
		IDB_DOOR_DETAIL5, IDB_DOOR_DETAIL6, IDB_DOOR_DETAIL7, IDB_DOOR_DETAIL8, 
		IDB_DOOR_DETAIL9, IDB_DOOR_DETAIL10, IDB_DOOR_DETAIL11, IDB_DOOR_DETAIL12 
	}; 
	int nSimpleBitmap[] = { 
		IDB_DOOR_SIMPLE1, IDB_DOOR_SIMPLE2, IDB_DOOR_SIMPLE3, IDB_DOOR_SIMPLE4, 
		IDB_DOOR_SIMPLE5, IDB_DOOR_SIMPLE6, IDB_DOOR_SIMPLE7, IDB_DOOR_SIMPLE8, 
		IDB_DOOR_SIMPLE9, IDB_DOOR_SIMPLE10, IDB_DOOR_SIMPLE11, IDB_DOOR_SIMPLE12 
	}; 
		
	switch(m_pDoorCFG->getDetailSimple()) {
	case CDoorCFG::Detail:
		m_DoorType.LoadBitmap(nDetailBitmap[m_pDoorCFG->getDoorType()], false);
		m_bmpDoorKind.LoadBitmap(IDB_KIND_DETAIL, false);
		break;
	case CDoorCFG::Simple:
		m_DoorType.LoadBitmap(nSimpleBitmap[m_pDoorCFG->getDoorType()], false);
		m_bmpDoorKind.LoadBitmap(IDB_KIND_SIMPLE, false);
		break;
	}	

	m_ctrlDoorPos.EnableWindow(TRUE);
	if (!_SET) m_ctrlDoorPos.SetCurSel(m_pDoorCFG->getPosition()); 

	int i;
	int type = m_pDoorCFG->getDoorType();
	if ((type == CDoorCFG::DoorType9) ||
		(type == CDoorCFG::DoorType10) ||
		(type == CDoorCFG::DoorType12))
	{
		m_ctrlDoorPos.SetCurSel(1); //[위치지정]
		m_ctrlDoorPos.EnableWindow(FALSE);
		m_pDoorCFG->setPosition(1);

		i = m_DoorMargin.FindStringExact(-1, _T("0"));	
		if (i == CB_ERR) i = m_DoorMargin.AddString(_T("0"));	
		m_DoorMargin.SetCurSel(i);
		m_DoorMargin.EnableWindow(FALSE);
		m_pDoorCFG->setPositionValue(0);
	}
	
	if (type == CDoorCFG::DoorType11)
	{
		i = m_DoorSize.FindStringExact(-1, _T("1500"));	
		if (i == CB_ERR) i = m_DoorSize.AddString(_T("1500"));	
		m_DoorSize.SetCurSel(i);
		if (_SET) m_pDoorCFG->setDoorSize(1500);
	}
	else if (type == CDoorCFG::DoorType2 || type == CDoorCFG::DoorType4 ||
			 type == CDoorCFG::DoorType6 || type == CDoorCFG::DoorType8 ||
			 type == CDoorCFG::DoorType10)
	{
		i = m_DoorSize.FindStringExact(-1, _T("1800"));	
		if (i == CB_ERR) i = m_DoorSize.AddString(_T("1800"));	
		m_DoorSize.SetCurSel(i);
		if (_SET) m_pDoorCFG->setDoorSize(1800);
	}
	else {
		i = m_DoorSize.FindStringExact(-1, _T("900"));	
		if (i == CB_ERR) i = m_DoorSize.AddString(_T("900"));	
		m_DoorSize.SetCurSel(i);
		if (_SET) m_pDoorCFG->setDoorSize(900);
	}
	if (m_ctrlDoorPos.IsWindowEnabled() && m_ctrlDoorPos.GetCurSel() == 1)
		m_DoorMargin.EnableWindow(TRUE);
	else m_DoorMargin.EnableWindow(FALSE);

	return TRUE;
}

BOOL CDoorPlanDlg::InitDoorSize()
{
	int count = DoorSizeList.GetSize();
	int nPos;
	for(int i=0; i<count; i++) {
		nPos = m_DoorSize.FindStringExact(-1, DoorSizeList.GetAt(i));
		if (nPos == CB_ERR) m_DoorSize.AddString(DoorSizeList.GetAt(i));
	}

	CString szTemp;
	szTemp.Format(_T("%d"), m_pDoorCFG->getDoorSize());	
	nPos = m_DoorSize.FindStringExact(-1, szTemp);
	if (nPos == CB_ERR) nPos = m_DoorSize.AddString(szTemp);
	m_DoorSize.SetCurSel(nPos);

	return TRUE;
}

BOOL CDoorPlanDlg::InitDoorSill()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_SILL_SELECT);
	if (!pCombo) return FALSE;
	pCombo->SetCurSel(m_pDoorCFG->getSillType());

	return TRUE;
}

BOOL CDoorPlanDlg::InitDoorPosition()
{
	m_DoorMargin.SetCurSel(m_pDoorCFG->getPosition());

	int count = PosValueList.GetSize();
	for(int i=0; i<count; i++) 
		m_DoorMargin.AddString(PosValueList.GetAt(i));

	CString szTemp;
	szTemp.Format(_T("%d"), m_pDoorCFG->getPositionValue());	
	int nPos = m_DoorMargin.FindStringExact(-1, szTemp);
	if (nPos == CB_ERR)
		nPos = m_DoorMargin.AddString(szTemp);
	m_DoorMargin.SetCurSel(nPos);

	return TRUE;
}

BOOL CDoorPlanDlg::InitDoorMethod()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_METHOD);
	if (!pCombo)
		return FALSE;
	int nPos = m_pDoorCFG->getMethod();
	pCombo->SetCurSel(nPos);
	BOOL VIEW;
	if (nPos == 1)
		VIEW = FALSE;
	else VIEW = TRUE;
	GetDlgItem(IDC_CHECK_POINT)->EnableWindow(VIEW);
	GetDlgItem(IDC_DOOR_WALLDIST)->EnableWindow(VIEW & m_CheckPoint);
	
	if (nPos != 0) 
		VIEW = FALSE;
	else VIEW = TRUE;
	GetDlgItem(IDC_DOOR_DATUM_POINT)->EnableWindow(VIEW);

	return TRUE;
}

BOOL CDoorPlanDlg::InitDoorFrame()
{

	BOOL bol = m_pDoorCFG->getFrameCheck();
	if (bol) m_pDoorCFG->setFrameCheck(FALSE);
	else m_pDoorCFG->setFrameCheck(TRUE);

	CButton* pButton = (CButton*)GetDlgItem(IDC_DOOR_FRAME_CHECK);
	if (!pButton) return FALSE;

	pButton->SetCheck(m_pDoorCFG->getFrameCheck());

	int count = FrameWidthList.GetSize();	
	for (int i=0; i<count; i++)
		m_FrameWidth.AddString(FrameWidthList.GetAt(i));

	CString szTemp;
	szTemp.Format(_T("%d"), m_pDoorCFG->getFrameWidth());	
	int nPos = m_FrameWidth.FindStringExact(-1, szTemp);
	if (nPos == CB_ERR)
		nPos = m_FrameWidth.AddString(szTemp);
	m_FrameWidth.SetCurSel(nPos);

	m_FrameWidth.EnableWindow(m_pDoorCFG->getFrameCheck());

	return TRUE;
}

BOOL CDoorPlanDlg::InitWallDist()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_DOOR_WALLDIST);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pDoorCFG->getWallDist());	
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CDoorPlanDlg::InitDatumPoint()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_DATUM_POINT);
	if (!pCombo) return FALSE;
	pCombo->SetCurSel(m_pDoorCFG->getDatumPointType());
	
	return TRUE;
}

BOOL CDoorPlanDlg::CheckString(CString& szTemp)
{
	CString s = szTemp;
	int length = szTemp.GetLength();

	if (!length)		
		return FALSE;
	
	int positive = szTemp.Find(_T('+'));	
	int negative = szTemp.Find(_T('-'));	
	
	if ((length == 1) && (positive > -1 || negative > -1))
		return FALSE;

	if (negative > 0)
		return FALSE;

	switch(positive) {
	case -1:
		if (negative)
			szTemp =  s;		// x64...
		return TRUE;
	case 1:
		return FALSE;
	default:
		return TRUE;
	}
}

void CDoorPlanDlg::OnDoorTypeSelect() 
{
	CDoorTypeDlg dlg;
	if (dlg.DoModal() == IDOK) {
		InitDoorType(TRUE);
	}
}

void CDoorPlanDlg::OnDoorSetting() 
{
	CDoorConfigDlg dlg;
	if (dlg.DoModal() == IDOK) {
		InitDoorSill();
	}
}

void CDoorPlanDlg::OnDoorLayer() 
{
	CDoorLayerDlg dlg;
	dlg.DoModal();	
}

void CDoorPlanDlg::OnSelchangeDoorSillSelect() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_SILL_SELECT);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pDoorCFG->setSillType(nPos);
}

void CDoorPlanDlg::OnSelchangeDoorMargin() 
{
	int nPos = m_ctrlDoorPos.GetCurSel();
	if (nPos != CB_ERR) {
		m_DoorMargin.EnableWindow(nPos);
		m_pDoorCFG->setPosition(nPos);
	}
}

void CDoorPlanDlg::OnSelchangeDoorMethod() 
{
	UpdateData(true);
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_METHOD);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pDoorCFG->setMethod(nPos);
	BOOL VIEW;
	if (nPos == 1) 
		VIEW = FALSE;
	else VIEW = TRUE;
	GetDlgItem(IDC_CHECK_POINT)->EnableWindow(VIEW);
	GetDlgItem(IDC_DOOR_WALLDIST)->EnableWindow(VIEW & m_CheckPoint);

	if (nPos != 0) 
		VIEW = FALSE;
	else VIEW = TRUE;
	GetDlgItem(IDC_DOOR_DATUM_POINT)->EnableWindow(VIEW);
}	

void CDoorPlanDlg::OnDoorFrameCheck() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_DOOR_FRAME_CHECK);
	if (!pButton) return;
	m_pDoorCFG->setFrameCheck(pButton->GetCheck());
	m_FrameWidth.EnableWindow(m_pDoorCFG->getFrameCheck());
}

void CDoorPlanDlg::OnSelchangeDoorFrameWidth() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_FrameWidth.GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		m_FrameWidth.GetLBText(nPos, szTemp);		
		int nFrameWidth = _ttoi((LPCTSTR)szTemp);	
		m_pDoorCFG->setFrameWidth(nFrameWidth);
	}
}

void CDoorPlanDlg::OnSelchangeDoorMarginValue() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_DoorMargin.GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		m_DoorMargin.GetLBText(nPos, szTemp);		
		int nPosValue  = _ttoi((LPCTSTR)szTemp);	
		m_pDoorCFG->setPositionValue(nPosValue);
	}
}

void CDoorPlanDlg::OnChangeDoorWalldist() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_DOOR_WALLDIST);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nWallDist = (int)_ttoi((LPCTSTR)szTemp);	
	m_pDoorCFG->setWallDist(nWallDist);
}

/*void CDoorPlanDlg::OnDoorStart() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnOK();	
}
*/

BOOL CDoorPlanDlg::PreTranslateMessage(MSG* pMsg) 
{
	// ENTER key를 누르면
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
	{
		// ENTER key를 Tab키로 바꾼다.
		if (GetDlgItem(IDOK)->m_hWnd != pMsg->hwnd &&
			GetDlgItem(IDCANCEL)->m_hWnd != pMsg->hwnd)	
			pMsg->wParam = VK_TAB;
	}	
	return CDialog::PreTranslateMessage(pMsg);
}

void CDoorPlanDlg::OnKillfocusDoorFrameWidth() 
{
	CString szTemp;
	m_FrameWidth.GetWindowText(szTemp);
	if (m_FrameWidth.FindStringExact(-1, szTemp) == CB_ERR) {
		m_FrameWidth.AddString(szTemp);
		FrameWidthList.Add(szTemp);
	}
	int nFrameWidth = _ttoi((LPCTSTR)szTemp);	
	m_pDoorCFG->setFrameWidth(nFrameWidth);
}

void CDoorPlanDlg::OnKillfocusDoorSize() 
{
	CString szTemp;
	m_DoorSize.GetWindowText(szTemp);
	if (m_DoorSize.FindStringExact(-1, szTemp) == CB_ERR) {
		m_DoorSize.AddString(szTemp);
		DoorSizeList.Add(szTemp);
	//	int nDoorSize = atoi((LPCTSTR)szTemp);
	//	m_pDoorCFG->setDoorSize(nDoorSize);
	}
	int nDoorSize = _ttoi((LPCTSTR)szTemp); // moved by lado - 2002/03/15	
	m_pDoorCFG->setDoorSize(nDoorSize); // moved by lado - 2002/03/15
}

void CDoorPlanDlg::OnKillfocusDoorMarginValue() 
{
	CString szTemp;
	m_DoorMargin.GetWindowText(szTemp);
	if (CheckString(szTemp)) {
		if (m_DoorMargin.FindStringExact(-1, szTemp) == CB_ERR) {
			m_DoorMargin.AddString(szTemp);
			PosValueList.Add(szTemp);
		}
			
		int nDoorMargin = _ttoi((LPCTSTR)szTemp);	
		m_pDoorCFG->setPositionValue(nDoorMargin);
	}
}

void CDoorPlanDlg::OnCheckPoint() 
{
	UpdateData(TRUE);
	GetDlgItem(IDC_DOOR_WALLDIST)->EnableWindow(m_CheckPoint);
}

void CDoorPlanDlg::OnDoorKind() 
{
	UpdateData(TRUE);
	CDoorCFG::DoorDetailSimple DDS;
	DDS = (CDoorCFG::DoorDetailSimple)m_pDoorCFG->getDetailSimple();	
	switch (DDS) {
	case CDoorCFG::Detail :
		m_pDoorCFG->setDetailSimple(CDoorCFG::Simple);
		break;
	case CDoorCFG::Simple :
		m_pDoorCFG->setDetailSimple(CDoorCFG::Detail);
		break;
	}
	InitDoorType(TRUE);
}

void CDoorPlanDlg::OnSelchangeDoorDatumPoint() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_DOOR_DATUM_POINT);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pDoorCFG->setDatumPointType(nPos);
}