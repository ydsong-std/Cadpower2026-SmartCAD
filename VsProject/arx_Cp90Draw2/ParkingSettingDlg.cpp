// ParkingSettingDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "CpVersion.h" // modified by lado
//#include "rxLib.h"

//#include "GetAppPath.h"   

#include "ParkingSettingDlg.h"
#include "ParkingDrawProc.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CpParking* m_pParkingCFG;

/////////////////////////////////////////////////////////////////////////////
// CParkingSettingDlg dialog


CParkingSettingDlg::CParkingSettingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CParkingSettingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CParkingSettingDlg)
	m_nPattern = 0;
	//}}AFX_DATA_INIT
}


void CParkingSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CParkingSettingDlg)
	DDX_Control(pDX, IDC_PARKING_LIST, m_ParkingList);
	DDX_Control(pDX, IDC_PARKING_IMAGE2, m_ParkingSettingImage);
	DDX_Radio(pDX, IDC_PARKING_PATTERN, m_nPattern);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CParkingSettingDlg, CDialog)
	//{{AFX_MSG_MAP(CParkingSettingDlg)
	ON_BN_CLICKED(IDC_PARKING_ADD, OnParkingAdd)
	ON_BN_CLICKED(IDC_PARKING_DEL, OnParkingDel)
	ON_NOTIFY(LVN_ITEMCHANGING, IDC_PARKING_LIST, OnItemchangingParkingList)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_PARKING_LIST, OnEndlabeleditParkingList)
	ON_BN_CLICKED(IDC_PARKING_SETTING_OK, OnParkingSettingOk)
	ON_BN_CLICKED(IDC_PARKING_PATTERN, OnParkingPattern)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	ON_EN_CHANGE(IDC_PARKING_CIRDIA, OnChangeParkingCirdia)
	ON_CBN_SELCHANGE(IDC_PARKING_STYLE_LIST, OnSelchangeParkingStyleList)
	ON_EN_CHANGE(IDC_PARKING_TEXT_HEIGHT, OnChangeParkingTextHeight)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CParkingSettingDlg message handlers

BOOL CParkingSettingDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	UpdateData(FALSE);

	m_ParkingList.SetFullRowSel(TRUE);
	//m_ParkingSettingImage.SubclassDlgItem(IDC_PARKING_IMAGE2, this);	

	/*CButton* pButton = (CButton*)GetDlgItem(IDC_PARKING_IMAGE2);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;
	
	m_ParkingSettingImage.SetBitmap(IDB_PARKING_SETTING, width, height);*/
	switch(m_nPattern) {
	case 0:
		m_ParkingSettingImage.LoadBitmap(IDB_PARKING_SETTING1, false);
		break;
	case 1:
		m_ParkingSettingImage.LoadBitmap(IDB_PARKING_SETTING2, false);
		break;
	}

	if (!InitColumnList())
		return FALSE;

	if (!InitParkingList())
		return FALSE;

	if (!InitParkingStyle())
		return FALSE;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CParkingSettingDlg::InitColumnList()
{
	// List 각 컬럼들의 이름
	static _TCHAR *ColumnLabel[7] = { 
		_T("유형"), _T("이름"), _T("폭(A)"), _T("길이(B)"), _T("C"), _T("D"), _T("E") };

	// List 각 컬럼들의 간격
	static int ColumnWidth[7] =  { 40, 90, 60, 60, 60, 60, 60 };

	for(int i = 0; i < 7; i++)
		m_ParkingList.InsertColumn(i, ColumnLabel[i], LVCFMT_CENTER, ColumnWidth[i], i);

	return TRUE;
}

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
BOOL CParkingSettingDlg::InitParkingList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Parking.Dat"), acpxDataLocation(8));

	CFileFind filder;
	if (!filder.FindFile(szDatFile, 0)) 
	{
		AfxMessageBox(_T("주차장 데이터 파일이 없습니다."));
		return FALSE;
	}

	FILE *fp = NULL;
	if (fp = _tfopen(szDatFile, _T("rt")))
	{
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
			m_ParkingList.InsertItem(i, szPattern);
			m_ParkingList.SetItemText(i, 1, szName);
			m_ParkingList.SetItemText(i, 2, szWidth);
			m_ParkingList.SetItemText(i, 3, szHeight);
			m_ParkingList.SetItemText(i, 4, szStopperLength);
			m_ParkingList.SetItemText(i, 5, szStopperWidth);
			m_ParkingList.SetItemText(i, 6, szStopperOffset);
			i++;
		}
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
	//		return FALSE;
	//	}		
	//	CString szPattern, szName, szWidth, szHeight;
	//	CString szStopperLength, szStopperWidth, szStopperOffset;
	//	while(ar.ReadString(info))
	//	{
	//		DataParsing(info, szPattern, szName, szWidth, szHeight, szStopperLength, szStopperWidth, szStopperOffset);
	//		m_ParkingList.InsertItem(i, szPattern);
	//		m_ParkingList.SetItemText(i, 1, szName);
	//		m_ParkingList.SetItemText(i, 2, szWidth);
	//		m_ParkingList.SetItemText(i, 3, szHeight);
	//		m_ParkingList.SetItemText(i, 4, szStopperLength);
	//		m_ParkingList.SetItemText(i, 5, szStopperWidth);
	//		m_ParkingList.SetItemText(i, 6, szStopperOffset);
	//		i++;
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("주차장 데이타 파일 읽기 오류\n%s"), e->m_cause);  
	//	AfxMessageBox(msg, MB_ICONSTOP);			
	//	return FALSE;
	//}
	//END_CATCH

	// 주차장 리스트의 현재 위치를 설정한다.
	int nIndex = m_pParkingCFG->getListPos();
	m_ParkingList.SetItemState(nIndex, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);

	setPos(nIndex);

	return TRUE;
}


//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CParkingSettingDlg::DataParsing(CString info, 
									 CString& szPattern, CString& szName, 
									 CString& szWidth, CString& szHeight,
									 CString& szStopperLength, 
									 CString& szStopperWidth, 
									 CString& szStopperOffset)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[132];

	_stprintf(szTemp, _T("%s"), (LPCTSTR)info); 

	szPattern = _tcstok(szTemp, szComma); 	// x64...
	szName = _tcstok(NULL, szComma); 
	szWidth = _tcstok(NULL, szComma); 
	szHeight = _tcstok(NULL, szComma); 
	szStopperLength = _tcstok(NULL, szComma); 
	szStopperWidth = _tcstok(NULL, szComma); 
	szStopperOffset = _tcstok(NULL, szComma); 
}

BOOL CParkingSettingDlg::InitParkingStyle()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_STYLE_LIST);
	if (!pCombo) 
		return FALSE;

	CString szTemp;
	rxSortedStrList styleList;
	rxSymTbl::iterateTextStyleTable(styleList);
	rxStrListIterator styleIter(styleList);
	for( ;!styleIter.done();styleIter.next()) {
		szTemp = styleIter.item();
		pCombo->AddString((LPCTSTR)szTemp);
	}
	int nPos = pCombo->FindString(0, (LPCTSTR)m_pParkingCFG->getTextStyle());
	if (nPos != CB_ERR)
		pCombo->SetCurSel(nPos);
//-- by iknow... 2005.12.20 --// 문자열 비어 있는경우 에러발생 방지.
	else
		pCombo->SetCurSel(0);
	OnSelchangeParkingStyleList();
//

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PARKING_TEXT_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pParkingCFG->getTextHeight()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_PARKING_CIRDIA);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), (int)m_pParkingCFG->getDiameter()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);
	
	return TRUE;
}


void CParkingSettingDlg::OnParkingAdd() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_ParkingList.GetItemCount();

	UpdateData(TRUE);
	if (!m_nPattern)
		m_ParkingList.InsertItem(nCount, _T("A유형"));
	else
		m_ParkingList.InsertItem(nCount, _T("B유형"));
	m_ParkingList.SetItemText(nCount, 1, _T("주차장"));
	m_ParkingList.SetItemText(nCount, 2, _T("2300"));
	m_ParkingList.SetItemText(nCount, 3, _T("5000"));
	if (!m_nPattern) {
		m_ParkingList.SetItemText(nCount, 4, _T("0"));	
		m_ParkingList.SetItemText(nCount, 5, _T("0"));	
		m_ParkingList.SetItemText(nCount, 6, _T("0"));	
	}
	else {
		m_ParkingList.SetItemText(nCount, 4, _T("1700"));	
		m_ParkingList.SetItemText(nCount, 5, _T("100"));	
		m_ParkingList.SetItemText(nCount, 6, _T("750"));	
	}
}

void CParkingSettingDlg::OnParkingDel() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_ParkingList.GetItemCount();

	for(int i = 0; i < nCount; i++) {
		if (m_ParkingList.GetItemState(i, LVIS_SELECTED)) {
			m_ParkingList.DeleteItem(i);
			i--;
		}
	}

	if (getPos() == nCount - 1)
		setPos(nCount - 2);
	
	// 주차장 리스트의 현재 위치를 설정한다.
	m_ParkingList.SetItemState(getPos(), LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}

void CParkingSettingDlg::OnItemchangingParkingList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	// TODO: Add your control notification handler code here
	setPos(pNMListView->iItem);

	*pResult = 0;
}

void CParkingSettingDlg::OnEndlabeleditParkingList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM *plvItem = &pDispInfo->item;

	// TODO: Add your control notification handler code here	
	if (plvItem->pszText) {
		CString szTemp;
		int nWidth, nHeight, nStopperLength, nStopperWidth, nStopperOffset;
		
		switch(plvItem->iSubItem) {
		// 유형
		case 0:
			return;
		// 폭(A)
		case 2:
			nWidth = (int)_ttoi((LPCTSTR)plvItem->pszText);
			if (nWidth <= 0) {
				AfxMessageBox(_T("A의 길이는 0보다 커야 합니다.")); 
				return;
			}

			szTemp = m_ParkingList.GetItemText(plvItem->iItem, 0);
			if (szTemp.CompareNoCase(_T("B유형")) == 0) {	 			
				szTemp = m_ParkingList.GetItemText(plvItem->iItem, 4);
				nStopperLength = (int)_ttoi((LPCTSTR)szTemp); 

				if (nWidth < nStopperLength) {
					AfxMessageBox(_T("A의 길이는 C의 길이보다 커야 합니다.")); 
					return;
				}
			}
			break;
		// 길이(B)
		case 3:
			nHeight = (int)_ttoi((LPCTSTR)plvItem->pszText); 
			if (nHeight <= 0) {
				AfxMessageBox(_T("B의 길이는 0보다 커야 합니다.")); 
				return;
			}

			szTemp = m_ParkingList.GetItemText(plvItem->iItem, 0);
			if (szTemp.CompareNoCase(_T("B유형")) == 0) { 
				szTemp = m_ParkingList.GetItemText(plvItem->iItem, 5);
				nStopperWidth = (int)_ttoi((LPCTSTR)szTemp); 

				if (nHeight < nStopperWidth) {
					AfxMessageBox(_T("B의 길이는 D의 길이보다 커야 합니다.")); 
					return;
				}
			}
			break;
		// Car Stopper Length(C)
		case 4:
			nStopperLength = (int)_ttoi((LPCTSTR)plvItem->pszText); 
			
			szTemp = m_ParkingList.GetItemText(plvItem->iItem, 0);
			if (szTemp.CompareNoCase(_T("A유형")) == 0) { 
				AfxMessageBox(_T("A유형일 경우에는 값을 입력할 수 없습니다.")); 
				return;
			}
			else if (szTemp.CompareNoCase(_T("B유형")) == 0) { 
				szTemp = m_ParkingList.GetItemText(plvItem->iItem, 2);
				nWidth = (int)_ttoi((LPCTSTR)szTemp); 

				if (nStopperLength > nWidth) {
					AfxMessageBox(_T("C의 길이는 A의 길이보다 작아야 합니다.")); 
					return;
				}
			}
			break;
		// Car Stopper Width(D)
		case 5:
			nStopperWidth = (int)_ttoi((LPCTSTR)plvItem->pszText); 

			szTemp = m_ParkingList.GetItemText(plvItem->iItem, 0);
			if (szTemp.CompareNoCase(_T("A유형")) == 0) { 
				AfxMessageBox(_T("A유형일 경우에는 값을 입력할 수 없습니다.")); 
				return;
			}
			else if (szTemp.CompareNoCase(_T("B유형")) == 0) { 
				szTemp = m_ParkingList.GetItemText(plvItem->iItem, 3);
				nHeight = (int)_ttoi((LPCTSTR)szTemp); 

				if (nStopperWidth > nHeight) {
					AfxMessageBox(_T("D의 길이는 B의 길이보다 작아야 합니다.")); 
					return;
				}
			}
			break;
		// Car Stopper Offset(E)
		case 6:
			nStopperOffset = (int)_ttoi((LPCTSTR)plvItem->pszText);

			szTemp = m_ParkingList.GetItemText(plvItem->iItem, 0);
			if (szTemp.CompareNoCase(_T("A유형")) == 0) {
				AfxMessageBox(_T("A유형일 경우에는 값을 입력할 수 없습니다."));
				return;
			}
			else if (szTemp.CompareNoCase(_T("B유형")) == 0) {
				szTemp = m_ParkingList.GetItemText(plvItem->iItem, 3);
				nHeight = (int)_ttoi((LPCTSTR)szTemp);

				if (nStopperOffset > nHeight) {
					AfxMessageBox(_T("E의 길이는 B의 길이보다 작아야 합니다."));
					return;
				}
			}
			break;
		}

		m_ParkingList.SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);
	}
	
	*pResult = 0;
}

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CParkingSettingDlg::OnParkingSettingOk() 
{
	UpdateData(TRUE);

	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Parking.Dat"), acpxDataLocation(8));

	//-- by iknow... 2007.3.22 --// 수정내용 반영이 안돼는 문제..
	//CFileFind filder;
	//if (!filder.FindFile(szDatFile, 0))
	//{
		//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
		FILE *fp = NULL;
		if (fp = _tfopen(szDatFile, _T("w")))
		{
			fprintf(fp, PAD_DATA_FILE_HEADER);
			CString szItem0, szItem1, szItem2, szItem3, szItem4, szItem5, szItem6, info;
			int nCount = m_ParkingList.GetItemCount();
			for(int i = 0; i < nCount; i++) 
			{
				szItem0 = m_ParkingList.GetItemText(i, 0);
				szItem1 = m_ParkingList.GetItemText(i, 1);
				szItem2 = m_ParkingList.GetItemText(i, 2);
				szItem3 = m_ParkingList.GetItemText(i, 3);
				szItem4 = m_ParkingList.GetItemText(i, 4);
				szItem5 = m_ParkingList.GetItemText(i, 5);
				szItem6 = m_ParkingList.GetItemText(i, 6);
				info.Format(_T("%s, %s, %s, %s, %s, %s, %s\n"), szItem0, szItem1, szItem2, szItem3, szItem4, szItem5, szItem6);
				fprintf(fp, CT2A(info));
			}
			fclose(fp);
		} 
		else
			AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);
	//}


	//TRY
	//{
	//	CFile file(szDatFile, CFile::modeCreate | CFile::modeWrite);
	//	CArchive ar(&file, CArchive::store);
	//	CString info(_T("//CADPOWER v9.0 Parking Data File.\n"));
	//	ar.WriteString(info);
	//	// Data List
	//	// Format : 패턴, 이름, 폭, 길이, Stopper Length, Stopper Width, Stopper Offset
	//	int nCount = m_ParkingList.GetItemCount();
	//	for(int i = 0; i < nCount; i++) 
	//	{
	//		info.Format(_T("%s, %s, %s, %s, %s, %s, %s\n"), 
	//			m_ParkingList.GetItemText(i, 0),
	//			m_ParkingList.GetItemText(i, 1),
	//			m_ParkingList.GetItemText(i, 2),
	//			m_ParkingList.GetItemText(i, 3),
	//			m_ParkingList.GetItemText(i, 4),
	//			m_ParkingList.GetItemText(i, 5),
	//			m_ParkingList.GetItemText(i, 6));
	//		ar.WriteString(info);
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("주차장 데이타 파일 생성 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);		
	//	return;
	//}
	//END_CATCH

	m_pParkingCFG->setListPos(getPos());
	
	CDialog::OnOK();
}

void CParkingSettingDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	//CDialog::OnOK();
}

void CParkingSettingDlg::OnParkingPattern() 
{
	// TODO: Add your control notification handler code here
	m_ParkingSettingImage.LoadBitmap(IDB_PARKING_SETTING1, false);	
}

void CParkingSettingDlg::OnRadio2() 
{
	// TODO: Add your control notification handler code here
	m_ParkingSettingImage.LoadBitmap(IDB_PARKING_SETTING2, false);
}

void CParkingSettingDlg::OnChangeParkingCirdia() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PARKING_CIRDIA);
	if (!pEdit) 
		return;
	if (!pEdit->GetModify()) 
		return;

	CString szTemp;
	pEdit->GetWindowText(szTemp);
	
	if (szTemp.IsEmpty()) 
		return;
	if (_tstof((LPCTSTR)szTemp) <= 0.0) 
	{
		pEdit->SetWindowText(_T(""));
		AfxMessageBox(_T("양의 값을 입력하세요"));
		return;
	}
	
	m_pParkingCFG->setDiameter((Adesk::UInt16)_ttoi(szTemp));
}

void CParkingSettingDlg::OnSelchangeParkingStyleList() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PARKING_STYLE_LIST);
	if (pCombo == NULL) return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		m_pParkingCFG->setTextStyle(szTemp);
	}	
}

void CParkingSettingDlg::OnChangeParkingTextHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_PARKING_TEXT_HEIGHT);
	if (pEdit == NULL) return;
	if (!pEdit->GetModify()) return;

	CString szTemp;
	pEdit->GetWindowText(szTemp);

	if (szTemp.IsEmpty())
		return;
	if (_tstof((LPCTSTR)szTemp) < 0) 
	{
		pEdit->SetWindowText(_T(""));
		AfxMessageBox(_T("양의 값을 입력하세요"));
		return;
	}	

	m_pParkingCFG->setTextHeight((Adesk::UInt16)_ttoi((LPCTSTR)szTemp)); 
} 
