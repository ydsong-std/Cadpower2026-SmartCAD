// DoorConfigDlg.cpp : implementation file
//

#include "stdafx.h"
//#include "aced.h"
#include "DoorCFG.h"
#include "DoorConfigDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CDoorCFG* m_pDoorCFG;

/////////////////////////////////////////////////////////////////////////////
// CDoorConfigDlg dialog


CDoorConfigDlg::CDoorConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDoorConfigDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDoorConfigDlg)
	m_nFrame = m_pDoorCFG->getWoodSteel();
	m_nFrameType = m_pDoorCFG->getFrameType();
	m_nSill = m_pDoorCFG->getSillType();
	m_nTrimType = m_pDoorCFG->getTrimType();
	m_GapSize = m_pDoorCFG->getGapSize();
	//}}AFX_DATA_INIT
}


void CDoorConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDoorConfigDlg)
	DDX_Radio(pDX, IDC_DOOR_FRAME_WOOD, m_nFrame);
	DDX_Radio(pDX, IDC_DOOR_FRAME1, m_nFrameType);
	DDX_Radio(pDX, IDC_DOOR_SILL1, m_nSill);
	DDX_Radio(pDX, IDC_DOOR_TRIMTYPE1, m_nTrimType);
	DDX_Text(pDX, IDC_EDIT_GAP, m_GapSize);
	DDV_MinMaxUInt(pDX, m_GapSize, 0, 30);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDoorConfigDlg, CDialog)
	//{{AFX_MSG_MAP(CDoorConfigDlg)
	ON_EN_CHANGE(IDC_DOOR_FINISH_WIDTH, OnChangeDoorFinishWidth)
	ON_BN_CLICKED(IDC_DOOR_FRAME_WOOD, OnDoorFrameChange)
	ON_BN_CLICKED(IDC_DOOR_FRAME_STEEL, OnDoorFrameChange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDoorConfigDlg message handlers

BOOL CDoorConfigDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here	
	//if (!InitImage())
	//	return FALSE;

	if (!InitFrame())
		return FALSE;

	if (!InitSill())
		return FALSE;

	if (!InitFinish())
		return FALSE;

	if (!InitTrim())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDoorConfigDlg::InitImage()
{
	//m_SettingImage.SubclassDlgItem(IDC_DOOR_CONFIG_IMAGE, this);

	/*CButton* pButton = (CButton*)GetDlgItem(IDC_DOOR_CONFIG_IMAGE);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_SettingImage.SetBitmap(IDB_DOOR_SETTING, width, height);*/
	//m_SettingImage.LoadBitmap(IDB_DOOR_SETTING, false);

	return TRUE;
}

BOOL CDoorConfigDlg::InitFrame()
{
	UINT nID[4] = { IDC_DOOR_FRAME1, IDC_DOOR_FRAME2, 
		IDC_DOOR_FRAME3, IDC_DOOR_FRAME4 };
	_TCHAR *MSG[4] = {_T("문틀 유형1"), _T("문틀 유형2"),	
		_T("문틀 유형3"), _T("문틀 유형4")};	

	for (int i = 0; i < 4; i++) {
		m_FrameButton[i].Attach(nID[i], this);
		m_FrameButton[i].SetToolTip((CString)MSG[i]);
	}
	SetFrame();
		
	return TRUE;
}

void CDoorConfigDlg::SetFrame()
{
	UINT rID1[4] = { IDB_DOOR_WFRAME1, IDB_DOOR_WFRAME2, 
		IDB_DOOR_WFRAME3, IDB_DOOR_WFRAME4 };
	UINT rID2[4] = { IDB_DOOR_SFRAME1, IDB_DOOR_SFRAME2, 
		IDB_DOOR_SFRAME3, IDB_DOOR_SFRAME4 };

	for (int i = 0; i < 4; i++) {
		switch(m_pDoorCFG->getWoodSteel()) {
		case CDoorCFG::Wood:
			m_FrameButton[i].LoadBitmap(rID1[i], false);
			break;
		case CDoorCFG::Steel:
			m_FrameButton[i].LoadBitmap(rID2[i], false);
			break;
		}
	}
}

BOOL CDoorConfigDlg::InitSill()
{
	UINT nID[3] = { IDC_DOOR_SILL1, IDC_DOOR_SILL2, IDC_DOOR_SILL3 };
	UINT rID[3] = { IDB_DOOR_SILL1, IDB_DOOR_SILL3, IDB_DOOR_SILL2 };
	_TCHAR *MSG[3] = {_T("그려짐"), _T("안그려짐"), _T("양쪽에만") };	
	
	for (int i = 0; i < 3; i++) {
		m_SillButton[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_SillButton[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);

	return TRUE;
}

BOOL CDoorConfigDlg::InitFinish()
{
	UpdateData(FALSE);

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_DOOR_FINISH_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), m_pDoorCFG->getFinishWidth());	
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CDoorConfigDlg::InitTrim()
{
	UINT nID[4] = { IDC_DOOR_TRIMTYPE1, IDC_DOOR_TRIMTYPE2, 
		IDC_DOOR_TRIMTYPE3, IDC_DOOR_TRIMTYPE4 };
	UINT rID[4] = { IDB_TRIM_TYPE2, IDB_TRIM_TYPE4, 
		IDB_TRIM_TYPE3, IDB_TRIM_TYPE1 };
	_TCHAR *MSG[4] = {_T("마구리 유형1"), _T("마구리 유형2"), 
		_T("마구리 유형3"), _T("마구리 유형4") };
	
	for (int i = 0; i < 4; i++) {
		m_TrimButton[i].SetInfo(nID[i], this, rID[i], TRUE);
		m_TrimButton[i].SetToolTip((CString)MSG[i]);
	}

	UpdateData(FALSE);

	return TRUE;
}

void CDoorConfigDlg::OnChangeDoorFinishWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_DOOR_FINISH_WIDTH);
	if (!pEdit || !pEdit->GetModify()) return;

	CString szTemp;
	pEdit->GetWindowText(szTemp);
	int nFinishWidth = (int)_ttoi((LPCTSTR)szTemp);	
	m_pDoorCFG->setFinishWidth(nFinishWidth);	
}

void CDoorConfigDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pDoorCFG->setWoodSteel(m_nFrame);
	m_pDoorCFG->setFrameType(m_nFrameType);
	m_pDoorCFG->setSillType(m_nSill);
	m_pDoorCFG->setTrimType(m_nTrimType);
	m_pDoorCFG->setGapSize(m_GapSize);

	CDialog::OnOK();
}

void CDoorConfigDlg::OnDoorFrameChange() 
{
	UpdateData(true);
	m_pDoorCFG->setWoodSteel(m_nFrame);
	SetFrame();	
}
