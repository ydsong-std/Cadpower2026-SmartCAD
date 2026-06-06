// ParkingDrawDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // modified by lado
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"
//#include "GetAppPath.h"


#include "ParkingDrawDlg.h"
#include "ParkingDrawProc.h"
#include "ParkingTypeDlg.h"
#include "ParkingLayerDlg.h"
#include "ParkingSettingDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

//extern void
//ParkingDrawProc(); // blocked by lado
//extern void
//ParkingDrawStart(); // blocked by lado

//extern char *setlayer(char *s_code);

//-- by iknow... 2004.12.13 --//	refactoring...
//extern bool setlayer(const char *s_code, char *layername = NULL); // modified by lado


//static HWND hWndACAD = NULL; // blocked by lado
//CParkingDrawDlg* m_pParkingDrawDlg = NULL;
CpParking* m_pParkingCFG = NULL;
//Adesk::Boolean m_bCreateParkingDrawDlg = Adesk::kFalse;

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

BOOL InitParkingCFG();

void
ParkingDrawProc(void)
{
	if (m_pParkingCFG == NULL) {
		if (!InitParkingCFG())
			return;
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CParkingDrawDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDCANCEL)
		return;	

	ParkingDrawStart();
}

BOOL InitParkingCFG()
{
	if ((m_pParkingCFG = new CpParking()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다.")); 
		return Adesk::kFalse;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////
	CString szTemp;

	// 주차장 리스트 위치
	m_pParkingCFG->setListPos(0);

	// 주차장 유형
	m_pParkingCFG->setType(CpParking::kParkingType1);
	
	// 주차장 형태
	m_pParkingCFG->setPattern(CpParking::kParkingPatternA);

	// 주차장 폭
	m_pParkingCFG->setWidth(2300);

	// 주차장 너비
	m_pParkingCFG->setHeight(5000);

	// Car Stopper Line Length
	m_pParkingCFG->setStopperLength(1700);

	// Car Stopper Line Width
	m_pParkingCFG->setStopperWidth(100);

	// Car Stopper Offset
	m_pParkingCFG->setStopperOffset(750);

	// 주차선 두께
	m_pParkingCFG->setThick(100);

	// 회전 각도
	m_pParkingCFG->setAngle(CpParking::kParkingAngle90);

	// 그려지는 방향
	m_pParkingCFG->setDirection(CpParking::kParkingUp);

	// 정렬 기준
	m_pParkingCFG->setJustify(CpParking::kParkingLeft);

	// 시작 번호
	m_pParkingCFG->setStart(1);

	// 증가치
	m_pParkingCFG->setIncrease(1);

	// 원의 지름
	m_pParkingCFG->setDiameter(6);

	// 사선그리기 여부
	m_pParkingCFG->isSetSlash(Adesk::kFalse);

	// 문자 기입하기 여부
	m_pParkingCFG->isSetText(Adesk::kTrue);

	// 문자 기입 유형
	m_pParkingCFG->setText(CpParking::kParkingCircleNumber);

	// 문자 유형 클래스
	m_pParkingCFG->setTextStyle(_T("HGTXT"));
	m_pParkingCFG->setTextHeight(3);

	// 주차장 레이어/색상 클래스
	//m_pParkingCFG->setParLayer(_T("PAR"));
	//szTemp.Format("%s", setlayer("C23"));
	setlayer(_T("C23"), szTemp.GetBuffer(10)); // modified by lado          
	m_pParkingCFG->setParLayer(szTemp);
	m_pParkingCFG->setParColor(rxDefs::kByLayer);

	// 문자 레이어/색상 클래스
	//m_pParkingCFG->setTxtLayer(_T("TXT"));
	//szTemp.Format("%s", setlayer("C17"));
	setlayer(_T("C17"), szTemp.GetBuffer(10)); // modified by lado      
	m_pParkingCFG->setTxtLayer(szTemp); 
	m_pParkingCFG->setTxtColor(rxDefs::kByLayer);

	// 심볼 레이어/색상 클래스
	//m_pParkingCFG->setSymLayer(_T("SYM"));
	//szTemp.Format("%s", setlayer("C20"));
	setlayer(_T("C20"), szTemp.GetBuffer(10)); // modified by lado         
	m_pParkingCFG->setSymLayer(szTemp);
	m_pParkingCFG->setSymColor(rxDefs::kByLayer);

	// 마지막 주차장 번호
	m_pParkingCFG->setLastNum(1);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CParkingDrawDlg dialog

CParkingDrawDlg::CParkingDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CParkingDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CParkingDrawDlg)
	m_nLocation = (int)m_pParkingCFG->getDirection();
	m_bSlash = (BOOL)m_pParkingCFG->isGetSlash();
	m_bText = (BOOL)m_pParkingCFG->isGetText();
	//}}AFX_DATA_INIT
}


void CParkingDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CParkingDrawDlg)
	DDX_Control(pDX, IDC_PARKING_INCREASE_SPIN, m_IncSpin);
	DDX_Control(pDX, IDC_PARKING_STARTNUM_SPIN, m_StartSpin);
	DDX_Control(pDX, IDC_PARKING_LIST, m_ParkingList);
	DDX_Control(pDX, IDC_PARKING_IMAGE1, m_ParkingType);
	DDX_Radio(pDX, IDC_PARKING_LOCATION, m_nLocation);
	DDX_Check(pDX, IDC_PARKING_SLASH, m_bSlash);
	DDX_Check(pDX, IDC_PARKING_TEXT, m_bText);
	//}}AFX_DATA_MAP
}

//#ifndef WM_ACAD_MFC_BASE
//#define WM_ACAD_MFC_BASE        (1000)
//#endif

//#ifndef WM_ACAD_KEEPFOCUS
//#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
//#endif

BEGIN_MESSAGE_MAP(CParkingDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CParkingDrawDlg)
	ON_BN_CLICKED(IDC_PARKING_IMAGE1, OnParkingImage1)
	ON_BN_CLICKED(IDC_PARKING_SETTING, OnParkingSetting)
	ON_BN_CLICKED(IDC_PARKING_LAYER, OnParkingLayer)
	ON_BN_CLICKED(IDC_PARKING_UNDO, OnParkingUndo)
	ON_BN_CLICKED(IDC_PARKING_HELP, OnParkingHelp)
	ON_CBN_SELCHANGE(IDC_PARKING_LIST, OnSelchangeParkingList)
	ON_EN_CHANGE(IDC_PARKING_STARTNUM, OnChangeParkingStartnum)
	ON_EN_CHANGE(IDC_PARKING_INCREASE, OnChangeParkingIncrease)
	ON_CBN_SELCHANGE(IDC_PARKING_ANGLE, OnSelchangeParkingAngle)
	ON_CBN_SELCHANGE(IDC_PARKING_JUSTIFY, OnSelchangeParkingJustify)
	ON_CBN_SELCHANGE(IDC_PARKING_NUMTEXT, OnSelchangeParkingNumtext)
	ON_BN_CLICKED(IDC_PARKING_TEXT, OnParkingText)
	//}}AFX_MSG_MAP
	//ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CParkingDrawDlg message handlers

//
//	CParkingDrawDlg::onAcadKeepFocus()
//
//	This function gets called repeatedly whenever the mouse is moved over
//	the AutoCAD window.
//
//afx_msg LONG CParkingDrawDlg::onAcadKeepFocus(UINT, LONG)
//{
//	return TRUE;
//}

void CParkingDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	// begin-lado
	CComboBox *pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_NUMTEXT);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos == CB_ERR) {
		MessageBox(_T("문자 유형을 선택하시기 바랍니다."), _T("ParkingDraw"));      
		return;
	}
	// end-lado

	m_pParkingCFG->setStart((Adesk::UInt16)m_StartSpin.GetPos());
	m_pParkingCFG->setDirection((CpParking::parkingDirection)m_nLocation);
	m_pParkingCFG->isSetSlash((Adesk::Boolean)m_bSlash);	
	m_pParkingCFG->setIncrease((Adesk::UInt16)m_IncSpin.GetPos());
	m_pParkingCFG->isSetText((Adesk::Boolean)m_bText);

	SetCheckParkingType5();

	CDialog::OnOK();
}

void CParkingDrawDlg::OnCancel() 
{
	// TODO: Add extra cleanup here

	CDialog::OnCancel();
}

/*BOOL CParkingDrawDlg::Create(CWnd* pParent)
{
	return CDialog::Create(CParkingDrawDlg::IDD, pParent);
}*/

/*void CParkingDrawDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	UpdateData(TRUE);

	m_pParkingCFG->setStart((Adesk::UInt16)m_StartSpin.GetPos());
	m_pParkingCFG->setDirection((CpParking::parkingDirection)m_nLocation);
	m_pParkingCFG->isSetSlash((Adesk::Boolean)m_bSlash);	
	m_pParkingCFG->setIncrease((Adesk::UInt16)m_IncSpin.GetPos());
	m_pParkingCFG->isSetText((Adesk::Boolean)m_bText);

	endParkingDrawDlg();
}*/

/*void CParkingDrawDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnSysCommand(nID, lParam);
	if (nID == SC_CLOSE)
		OnClose();
}*/

/*void CParkingDrawDlg::OnParkingClose() 
{
	// TODO: Add your control notification handler code here
	OnClose();	
}*/

BOOL CParkingDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	UpdateData(FALSE);
	
	// TODO: Add extra initialization here
	m_ParkingList.ResetContent(7, DT_LEFT, FALSE, EDGE);
	//m_ParkingType.SubclassDlgItem(IDC_PARKING_IMAGE1, this);	

	m_StartSpin.SetRange(1, 1000);
	m_IncSpin.SetRange(1, 1000);

	if (!InitParkingType())
		return FALSE;

	if (!InitParkingList())
		return FALSE;

	if (!InitParkingSlash())
		return FALSE;

	if (!InitParkignStartNum())
		return FALSE;

	if (!InitParkingIncrease())
		return FALSE;

	if (!InitParkingAngle())
		return FALSE;

	if (!InitParkingJustify())
		return FALSE;

	if (!InitParkingNumText())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CParkingDrawDlg::InitParkingType()
{
	/*CButton* pButton = (CButton*)GetDlgItem(IDC_PARKING_IMAGE1);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;*/

	switch(m_pParkingCFG->getType()) {
	case CpParking::kParkingType1:
		if (m_pParkingCFG->getPattern() == CpParking::kParkingPatternA)
			//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A1, width, height);
			m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A1, false);
		else if (m_pParkingCFG->getPattern() == CpParking::kParkingPatternB)
			//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_B1, width, height);
			m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_B1, false);
		break;
	case CpParking::kParkingType2:
		if (m_pParkingCFG->getPattern() == CpParking::kParkingPatternA)
			//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A2, width, height);
			m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A2, false);
		else if (m_pParkingCFG->getPattern() == CpParking::kParkingPatternB)
			//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_B2, width, height);
			m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_B2, false);
		break;
	case CpParking::kParkingType3:
		//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A3, width, height);
		m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A3, false);
		break;
	case CpParking::kParkingType4:
		//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A4, width, height);
		m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A4, false);
		break;
	case CpParking::kParkingType5:
		//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A5, width, height);
		m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A5, false);
		break;
	/*case CpParking::kParkingType6:
		//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A6, width, height);
		m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A6, false);
		break;
	case CpParking::kParkingType7:
		//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A7, width, height);
		m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A7, false);
		break;
	case CpParking::kParkingType8:
		//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A8, width, height);
		m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A8, false);
		break;
	case CpParking::kParkingType9:
		//m_ParkingType.SetBitmap(IDB_PARKING_TYPE_A9, width, height);
		m_ParkingType.LoadBitmap(IDB_PARKING_TYPE_A9, false);
		break;*/
	}	

	return TRUE;
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
BOOL CParkingDrawDlg::InitParkingList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Parking.Dat"), acpxDataLocation(8));

	CFileFind filder;
	if (!filder.FindFile(szDatFile, 0)) 
	{
		//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
		FILE *fp = NULL;
		if (fp = _tfopen(szDatFile, _T("w")))
		{
			fprintf(fp, PAD_DATA_FILE_HEADER);
			fprintf(fp, "A유형, 자동차1, 2300, 5000, 0, 0, 0\n");
			fprintf(fp, "B유형, 자동차2, 2300, 5000, 0, 0, 0\n");
			fprintf(fp, "A유형, 자동차1, 2300, 5000, 1700, 100, 750\n");
			fprintf(fp, "B유형, 자동차2, 2300, 5000, 1700, 100, 750\n");
			fclose(fp);
		} 
		else
			AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);
		//TRY {
		//	CFile file(szDatFile, CFile::modeCreate | CFile::modeWrite);
		//	CArchive ar(&file, CArchive::store);
		//	CString info(_T("//CADPOWER v9.0 Parking Data File.\n"));
		//	ar.WriteString(info);	//etc information recording
		//	// Data List
		//	// Format : 패턴, 이름, 폭, 길이, Stopper Length, Stopper Width, Stopper Offset
		//	// Format : 이름, 두께, 외벽두께, 공간벽 두께, 내벽두께
		//	info.Format(_T("A유형, 자동차1, 2300, 5000, 0, 0, 0\n"));    
		//	ar.WriteString(info);
		//	info.Format(_T("B유형, 자동차2, 2300, 5000, 0, 0, 0\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("A유형, 자동차1, 2300, 5000, 1700, 100, 750\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("B유형, 자동차2, 2300, 5000, 1700, 100, 750\n"));
		//	ar.WriteString(info);
		//	ar.Close();
		//	file.Close();
		//}
		//CATCH (CFileException, e) 
		//{
		//	CString msg;
		//	msg.Format(_T("주차장 데이타 파일 생성 오류\n%s"), e->m_cause);
		//	AfxMessageBox(msg, MB_ICONSTOP);			
		//	return FALSE;
		//}
		//END_CATCH
	}

	SetParkingList();

	return TRUE;
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CParkingDrawDlg::SetParkingList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Parking.Dat"), acpxDataLocation(8));

	FILE *fp = NULL;
	if (fp = _tfopen(szDatFile, _T("rt")))
	{
		m_ParkingList.ResetContent(7, DT_LEFT, FALSE, EDGE);
		int i=0;
		while (TRUE) 
		{
			if (feof(fp))	break;

			char BUF[80] = {0};			
			fgets(BUF, 80, fp);

			if (strlen(BUF)<1)	break;
			if (strncmp(BUF, "//", 2)==0)	continue;	// 헤더 처리를 주석처리로 수정..	

			CString szPattern, szName, szWidth, szHeight;
			CString szStopperLength, szStopperWidth, szStopperOffset;
			DataParsing(BUF, szPattern, szName, szWidth, szHeight, szStopperLength, szStopperWidth, szStopperOffset);
			if (i == m_pParkingCFG->getListPos()) 
			{
				if (szPattern.CompareNoCase(_T("A유형")) == 0) 
					m_pParkingCFG->setPattern(CpParking::kParkingPatternA);
				else if (szPattern.CompareNoCase(_T("B유형")) == 0) 
					m_pParkingCFG->setPattern(CpParking::kParkingPatternB);
				Adesk::UInt16 nWidth = (Adesk::UInt16)_ttoi((LPCTSTR)szWidth);
				m_pParkingCFG->setWidth(nWidth);
				Adesk::UInt16 nHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szHeight);
				m_pParkingCFG->setHeight(nHeight);
				Adesk::UInt16 nStopperLength = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperLength);
				m_pParkingCFG->setStopperLength(nStopperLength);
				Adesk::UInt16 nStopperWidth = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperWidth);
				m_pParkingCFG->setStopperWidth(nStopperWidth);
				Adesk::UInt16 nStopperOffset = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperOffset);
				m_pParkingCFG->setStopperOffset(nStopperOffset);
			}
			m_ParkingList.AddItem(szPattern, 0, i);
			m_ParkingList.AddItem(szName, 1, i);
			m_ParkingList.AddItem(szWidth, 2, i);
			m_ParkingList.AddItem(szHeight, 3, i);
			m_ParkingList.AddItem(szStopperLength, 4, i);			
			m_ParkingList.AddItem(szStopperWidth, 5, i);
			m_ParkingList.AddItem(szStopperOffset, 6, i);
			i++;
		}
		m_ParkingList.SetCurSel(m_pParkingCFG->getListPos());
		fclose(fp);
	}
	else
		AfxMessageBox(_T("데이타 파일 읽기 오류"), MB_ICONSTOP);

	//TRY 
	//{
	//	CFile file(szDatFile, CFile::modeRead);
	//	CArchive ar(&file, CArchive::load);
	//	int i = 0;		
	//	CString info;

	//	ar.ReadString(info);
	//	if (info.Compare(_T("//CADPOWER v9.0 Parking Data File."))) 
	//	{
	//		ar.Close();
	//		file.Close();
	//		return;
	//	}		
	//	CString szPattern, szName, szWidth, szHeight;
	//	CString szStopperLength, szStopperWidth, szStopperOffset;
	//	m_ParkingList.ResetContent(7, DT_LEFT, FALSE, EDGE);
	//	while(ar.ReadString(info)) 
	//	{
	//		DataParsing(info, szPattern, szName, szWidth, szHeight, szStopperLength, szStopperWidth, szStopperOffset);
	//		if (i == m_pParkingCFG->getListPos()) 
	//		{
	//			if (szPattern.CompareNoCase(_T("A유형")) == 0) 
	//				m_pParkingCFG->setPattern(CpParking::kParkingPatternA);
	//			else if (szPattern.CompareNoCase(_T("B유형")) == 0) 
	//				m_pParkingCFG->setPattern(CpParking::kParkingPatternB);
	//			Adesk::UInt16 nWidth = (Adesk::UInt16)_ttoi((LPCTSTR)szWidth);
	//			m_pParkingCFG->setWidth(nWidth);
	//			Adesk::UInt16 nHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szHeight);
	//			m_pParkingCFG->setHeight(nHeight);
	//			Adesk::UInt16 nStopperLength = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperLength);
	//			m_pParkingCFG->setStopperLength(nStopperLength);
	//			Adesk::UInt16 nStopperWidth = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperWidth);
	//			m_pParkingCFG->setStopperWidth(nStopperWidth);
	//			Adesk::UInt16 nStopperOffset = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperOffset);
	//			m_pParkingCFG->setStopperOffset(nStopperOffset);
	//		}
	//		m_ParkingList.AddItem(szPattern, 0, i);
	//		m_ParkingList.AddItem(szName, 1, i);
	//		m_ParkingList.AddItem(szWidth, 2, i);
	//		m_ParkingList.AddItem(szHeight, 3, i);
	//		m_ParkingList.AddItem(szStopperLength, 4, i);			
	//		m_ParkingList.AddItem(szStopperWidth, 5, i);
	//		m_ParkingList.AddItem(szStopperOffset, 6, i);
	//		i++;
	//	}
	//	m_ParkingList.SetCurSel(m_pParkingCFG->getListPos());
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("주차장 데이타 파일 읽기 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);			
	//	return;
	//}
	//END_CATCH
}

//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CParkingDrawDlg::DataParsing(CString info, 
								  CString& szPattern, CString& szName, 
								  CString& szWidth, CString& szHeight,
								  CString& szStopperLength, 
								  CString& szStopperWidth, 
								  CString& szStopperOffset)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[132]; 

	_stprintf(szTemp, _T("%s"), (LPCTSTR)info);

	szPattern = _tcstok(szTemp, szComma);	// x64...
	szName.Format(_T("%-15s"), _tcstok(NULL, szComma));
	szWidth.Format(_T("%-6s"), _tcstok(NULL, szComma));
	szHeight.Format(_T("%-6s"), _tcstok(NULL, szComma));
	szStopperLength.Format(_T("%-6s"), _tcstok(NULL, szComma));
	szStopperWidth.Format(_T("%-4s"), _tcstok(NULL, szComma));
	szStopperOffset.Format(_T("%-4s"), _tcstok(NULL, szComma));
}

BOOL CParkingDrawDlg::InitParkingSlash()
{
	CButton* pButton = (CButton*)GetDlgItem(IDC_PARKING_SLASH);
	if (!pButton)
		return FALSE;

	if (m_pParkingCFG->getType() == CpParking::kParkingType5)
		pButton->SetCheck(1);

	switch(m_pParkingCFG->getType()) {
	case CpParking::kParkingType1:
	case CpParking::kParkingType2:
	case CpParking::kParkingType5:
	//case CpParking::kParkingType6:
		pButton->EnableWindow(FALSE);
		break;
	case CpParking::kParkingType3:
	case CpParking::kParkingType4:	
	//case CpParking::kParkingType7:
	//case CpParking::kParkingType8:
	//case CpParking::kParkingType9:
		pButton->EnableWindow();
		break;
	}

	return TRUE;
}

BOOL CParkingDrawDlg::InitParkignStartNum()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PARKING_STARTNUM);
	if (!pEdit)
		return FALSE;
	
	CString szTemp;
	szTemp.Format(_T("%d"), m_pParkingCFG->getStart());
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CParkingDrawDlg::InitParkingIncrease()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PARKING_INCREASE);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), (int)m_pParkingCFG->getIncrease());
	pEdit->SetWindowText((LPCTSTR)szTemp);
	
	return TRUE;
}

BOOL CParkingDrawDlg::InitParkingAngle()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_ANGLE);
	if (!pCombo)
		return FALSE;
	pCombo->SetCurSel((int)m_pParkingCFG->getAngle());

	if (m_pParkingCFG->getType() == CpParking::kParkingType5) {
		m_pParkingCFG->setAngle(CpParking::kParkingAngle90);
		pCombo->SetCurSel((int)m_pParkingCFG->getAngle());
		pCombo->EnableWindow(FALSE);
	}
	else
		pCombo->EnableWindow();

	return TRUE;
}

BOOL CParkingDrawDlg::InitParkingJustify()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_JUSTIFY);
	if (!pCombo)
		return FALSE;
	pCombo->SetCurSel((int)m_pParkingCFG->getJustify());

	return TRUE;
}

BOOL CParkingDrawDlg::InitParkingNumText()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_NUMTEXT);
	if (!pCombo)
		return FALSE;
	pCombo->SetCurSel((int)m_pParkingCFG->getText());
	pCombo->EnableWindow((BOOL)m_pParkingCFG->isGetText());

	return TRUE;
}


void CParkingDrawDlg::OnParkingImage1() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CParkingTypeDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CParkingTypeDlg dlg;
	if (dlg.DoModal() == IDOK) {
		SetCheckParkingType5();
		InitParkingType();		
		InitParkingSlash();
		InitParkingAngle();
	}
}

void CParkingDrawDlg::OnParkingSetting() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CParkingSettingDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CParkingSettingDlg dlg;
	if (dlg.DoModal() != IDCANCEL) {
		m_pParkingCFG->setListPos(dlg.getPos());
		
		SetParkingList();
		SetCheckParkingType5();
	}
}

void CParkingDrawDlg::OnParkingLayer() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CParkingLayerDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CParkingLayerDlg dlg;
	dlg.DoModal();
}

void CParkingDrawDlg::OnParkingUndo() 
{
	// TODO: Add your control notification handler code here
	AfxMessageBox(_T("OnParkingUndo"));
}

void CParkingDrawDlg::OnParkingHelp() 
{
	// TODO: Add your control notification handler code here
	AfxMessageBox(_T("OnParkingHelp"));
}

void CParkingDrawDlg::OnSelchangeParkingList() 
{
	// TODO: Add your control notification handler code here
	m_pParkingCFG->setListPos(m_ParkingList.GetCurSel());

	SetParkingData(m_ParkingList.GetCurSel());

	if (m_pParkingCFG->getPattern() == CpParking::kParkingPatternB) {
		if (m_pParkingCFG->getType() > CpParking::kParkingType2)
			m_pParkingCFG->setType(CpParking::kParkingType2);
	}
	
	InitParkingType();
}

void CParkingDrawDlg::OnChangeParkingStartnum() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PARKING_STARTNUM);
	if (!pEdit)
		return;
	if (!pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	Adesk::UInt16 nStart = (Adesk::UInt16)_ttoi((LPCTSTR)szTemp); 
	m_pParkingCFG->setStart(nStart);
}

void CParkingDrawDlg::OnChangeParkingIncrease() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PARKING_INCREASE);
	if (!pEdit)
		return;
	if (!pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	Adesk::UInt16 nIncrease = (Adesk::UInt16)_ttoi((LPCTSTR)szTemp); 
	m_pParkingCFG->setIncrease(nIncrease);
}

void CParkingDrawDlg::OnSelchangeParkingAngle() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_ANGLE);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pParkingCFG->setAngle((CpParking::parkingAngle)nPos);
}

void CParkingDrawDlg::OnSelchangeParkingJustify() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_JUSTIFY);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR)
		m_pParkingCFG->setJustify((CpParking::parkingJustify)nPos);
}

void CParkingDrawDlg::OnSelchangeParkingNumtext() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_NUMTEXT);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		pCombo->EnableWindow((BOOL)m_pParkingCFG->isGetText());
		m_pParkingCFG->setText((CpParking::parkingText)nPos);
	}
}

/*void CParkingDrawDlg::OnParkingStart() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_PARKING_START);
	if (!pButton)
		return;
	pButton->EnableWindow(FALSE);

	UpdateData(TRUE);

	m_pParkingCFG->setStart((Adesk::UInt16)m_StartSpin.GetPos());
	m_pParkingCFG->setDirection((CpParking::parkingDirection)m_nLocation);
	m_pParkingCFG->isSetSlash((Adesk::Boolean)m_bSlash);	
	m_pParkingCFG->setIncrease((Adesk::UInt16)m_IncSpin.GetPos());
	m_pParkingCFG->isSetText((Adesk::Boolean)m_bText);

	SetCheckParkingType5();

	ParkingDrawStart();
}*/

void CParkingDrawDlg::OnParkingText() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_pParkingCFG->isSetText((Adesk::Boolean)m_bText);

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_NUMTEXT);
	if (!pCombo)
		return;
	pCombo->EnableWindow((BOOL)m_pParkingCFG->isGetText());
}

void CParkingDrawDlg::SetParkingData(const int nPos)
{
	CString szPattern, szName, szWidth, szHeight;
	CString szStopperLength, szStopperWidth, szStopperOffset;

	m_ParkingList.GetLBText(nPos, szPattern, 0);
	m_ParkingList.GetLBText(nPos, szName, 1);
	m_ParkingList.GetLBText(nPos, szWidth, 2);
	m_ParkingList.GetLBText(nPos, szHeight, 3);
	m_ParkingList.GetLBText(nPos, szStopperLength, 4);
	m_ParkingList.GetLBText(nPos, szStopperWidth, 5);
	m_ParkingList.GetLBText(nPos, szStopperOffset, 6);

	// 주차장 형태
	if (szPattern == _T("A유형")) 
		m_pParkingCFG->setPattern(CpParking::kParkingPatternA);
	else if (szPattern == _T("B유형")) 
		m_pParkingCFG->setPattern(CpParking::kParkingPatternB);

	// 주차장 폭
	Adesk::UInt16 nWidth = (Adesk::UInt16)_ttoi((LPCTSTR)szWidth); 
	m_pParkingCFG->setWidth(nWidth);

	// 주차장 너비
	Adesk::UInt16 nHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szHeight); 
	m_pParkingCFG->setHeight(nHeight);

	// Car Stopper Length
	Adesk::UInt16 nStopperLength = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperLength); 
	m_pParkingCFG->setStopperLength(nStopperLength);

	// Car Stopper Width
	Adesk::UInt16 nStopperWidth = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperWidth); 
	m_pParkingCFG->setStopperWidth(nStopperWidth);

	// Car Stopper Offset
	Adesk::UInt16 nStopperOffset = (Adesk::UInt16)_ttoi((LPCTSTR)szStopperOffset); 
	m_pParkingCFG->setStopperOffset(nStopperOffset);
}

void CParkingDrawDlg::SetCheckParkingType5()
{
	CString szWidth, szHeight;

	m_ParkingList.GetLBText(m_ParkingList.GetCurSel(), szWidth, 2);
	m_ParkingList.GetLBText(m_ParkingList.GetCurSel(), szHeight, 3);

	Adesk::UInt16 nWidth = (Adesk::UInt16)_ttoi((LPCTSTR)szWidth); 
	Adesk::UInt16 nHeight = (Adesk::UInt16)_ttoi((LPCTSTR)szHeight); 

	//if (m_pParkingCFG->getType() == CpParking::kParkingType9) {
	if (m_pParkingCFG->getType() == CpParking::kParkingType5) {
		m_pParkingCFG->setWidth(nHeight);
		m_pParkingCFG->setHeight(nWidth);
	}
	else {
		m_pParkingCFG->setWidth(nWidth);
		m_pParkingCFG->setHeight(nHeight);
	}
}
