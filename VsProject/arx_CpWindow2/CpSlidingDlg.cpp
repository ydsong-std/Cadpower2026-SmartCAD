// CpSlidingDlg.cpp : implementation file
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpSlidingDlg.h"


#define	DATA_FILE_HEADER	"// CadPower Sliding Window(Elev) Data File.\n"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpSlidingDlg dialog


CpSlidingDlg::CpSlidingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpSlidingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpSlidingDlg)
	m_nFrameSize = 0;
	m_nFrameSpace = 0;
	m_nWinSize = 0;
	//}}AFX_DATA_INIT

	//m_strSlidePath="c:\\drawings";
	

	m_strRegPath=acpxProductKey()+_T("\\WindowSlidingElev");  
	RegRead();

	xacCreateLayer(m_szLayer,4);
	SetListPos(-1);

}

CpSlidingDlg::~CpSlidingDlg()
{
}

void CpSlidingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpSlidingDlg)
	DDX_Radio(pDX, IDC_SWE_TYPEA, m_nType);
	DDX_Control(pDX, IDC_SWE_LIST, m_ListCtrl);	
	DDX_Control(pDX, IDC_SWE_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_SWE_WIN_COL,    m_bcWinColor);
	DDX_Control(pDX, IDC_SWE_FRAME_COL,  m_bcFrameColor);
	DDX_Control(pDX, IDC_SWE_MARK_COL,   m_bcMarkColor);
	DDX_Control(pDX, IDC_SWE_CENTER_COL, m_bcCenterColor);
	DDX_Text(pDX,IDC_SWE_XPOS,m_nXpos);
	DDX_Text(pDX,IDC_SWE_YPOS,m_nYpos);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CpSlidingDlg, CDialog)
	//{{AFX_MSG_MAP(CpSlidingDlg)
	ON_BN_CLICKED(IDC_SWE_TYPEA, OnSweTypea)
	ON_BN_CLICKED(IDC_SWE_TYPEB, OnSweTypeb)
	ON_BN_CLICKED(IDC_SWE_MARK, OnSweMark)
	ON_BN_CLICKED(IDC_SWE_FRAME_SPACE, OnSweFrameSpace)
	ON_EN_CHANGE(IDC_SWE_FRAME_SPACE_VALUE, OnChangeSweFrameSpaceValue)
	ON_EN_CHANGE(IDC_SWE_FRAME_SIZE, OnChangeSweFrameSize)
	ON_EN_CHANGE(IDC_SWE_WIN_SIZE, OnChangeSweWinSize)
	ON_EN_CHANGE(IDC_SWE_WIN_NUM, OnChangeSweWinNum)
	ON_BN_CLICKED(IDC_SWE_OPENH, OnSweOpenh)
	ON_EN_CHANGE(IDC_SWE_OPEN_WIDTH, OnChangeSweOpenWidth)
	ON_BN_CLICKED(IDC_SWE_OPENV, OnSweOpenv)
	ON_EN_CHANGE(IDC_SWE_OPEN_HEIGHT, OnChangeSweOpenHeight)
	ON_BN_CLICKED(IDC_SWE_LAYER, OnSweLayer)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_SWE_LIST, OnItemchangedSweList)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_SWE_LIST, OnEndlabeleditSweList)
	ON_BN_CLICKED(IDC_SWE_APPEND, OnSweAppend)
	ON_BN_CLICKED(IDC_SWE_DELETE, OnSweDelete)
	ON_BN_CLICKED(IDC_SWE_FILEOPEN, OnSweFileopen)
	ON_BN_CLICKED(IDC_SWE_FILESAVE, OnSweFilesave)
//	ON_BN_CLICKED(IDC_SWE_HELP, OnSweHelp)
	ON_BN_CLICKED(IDC_SWE_WIN_COL,    OnButtonWinColor)
	ON_BN_CLICKED(IDC_SWE_FRAME_COL,  OnButtonFrameColor)
	ON_BN_CLICKED(IDC_SWE_MARK_COL,   OnButtonMarkColor)
	ON_BN_CLICKED(IDC_SWE_CENTER_COL, OnButtonCenterColor)

	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpSlidingDlg message handlers



void CpSlidingDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);
		reg.ReadValue(_T("Type"),			m_nType);  
		reg.ReadValue(_T("OpenMark"),		m_bOpenMark);  
		reg.ReadValue(_T("IsFrameSpace"),	m_bFrameSpace);  
		reg.ReadValue(_T("FrameSpace"),		m_nFrameSpace);  
		reg.ReadValue(_T("FrameSize"),		m_nFrameSize);	//-- by iknow... 2004.02.09 --// 항목 추가         
		reg.ReadValue(_T("WinSize"),		m_nWinSize);  
		reg.ReadValue(_T("WinNum"),			m_nWinNum);  
		reg.ReadValue(_T("IsOpenWidth"),	m_bOpenWidth);  
		reg.ReadValue(_T("OpenWidth"),		m_nOpenWidth);  
		reg.ReadValue(_T("IsOpenHeight"),	m_bOpenHeight);  
		reg.ReadValue(_T("OpenHeight"),		m_nOpenHeight);  
		reg.ReadValue(_T("Xpos"),			m_nXpos);  
		reg.ReadValue(_T("Ypos"),			m_nYpos);  
		reg.ReadValue(_T("DataFile"),		m_szDataFile);  
		reg.ReadValue(_T("LayerName"),		m_szLayer);  
		reg.ReadValue(_T("FrameColor"),		m_nFrameColor);  
		reg.ReadValue(_T("WinColor"),		m_nWinColor); 
		reg.ReadValue(_T("MarkColor"),		m_nMarkColor);  
		reg.ReadValue(_T("CenterColor"),	m_nCenterColor);  
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nType = 0;
			
		SetIsOpenMark(FALSE);

		SetIsFrameSpace(FALSE);
		SetFrameSpace(10);
		SetFrameSize(50);
		SetWinSize(50);
		SetWinNum(3);
		
		SetIsOpenWidth(TRUE);
		SetOpenWidth(1500);
		SetIsOpenHeight(TRUE);
		SetOpenHeight(1600);

		SetXpos(0);
		SetYpos(0);

		szPath = acpxDataLocation(8)+_T("\\swelist.swe");  
		SetDataFile(szPath);
		SetListPos(0);

		m_szLayer=CpGetDefaultLayer(_T("C07")); 
		if(m_szLayer.GetLength()==0){
			m_szLayer=_T("WID");  
		}

		//SetLayer(_T("WIN"));
		SetFrameColor(BYLAYER);
		SetWinColor(BYLAYER);
		SetMarkColor(BYLAYER);
		SetCenterColor(1);

		RegWrite();
	}
}

void CpSlidingDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Type"),			m_nType);  
	reg.WriteValue(_T("OpenMark"),		m_bOpenMark);  
	reg.WriteValue(_T("IsFrameSpace"),	m_bFrameSpace);  
	reg.WriteValue(_T("FrameSpace"),	m_nFrameSpace);  
	reg.WriteValue(_T("FrameSize"),		m_nFrameSize);	//-- by iknow... 2004.02.09 --// 항목 추가    
	reg.WriteValue(_T("WinSize"),		m_nWinSize);  
	reg.WriteValue(_T("WinNum"),		m_nWinNum);  
	reg.WriteValue(_T("IsOpenWidth"),	m_bOpenWidth);  
	reg.WriteValue(_T("OpenWidth"),		m_nOpenWidth);  
	reg.WriteValue(_T("IsOpenHeight"),	m_bOpenHeight);  
	reg.WriteValue(_T("OpenHeight"),	m_nOpenHeight);  
	reg.WriteValue(_T("Xpos"),			m_nXpos);  
	reg.WriteValue(_T("Ypos"),			m_nYpos);  
	reg.WriteValue(_T("DataFile"),		m_szDataFile);  
	reg.WriteValue(_T("LayerName"),		m_szLayer); 
	reg.WriteValue(_T("FrameColor"),	m_nFrameColor);  
	reg.WriteValue(_T("WinColor"),		m_nWinColor);  
	reg.WriteValue(_T("MarkColor"),		m_nMarkColor);  
	reg.WriteValue(_T("CenterColor"),	m_nCenterColor);  
}

BOOL CpSlidingDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_btnType.SubclassDlgItem(IDC_SWE_IMAGE,this);		
	
	if (!InitType())
		return FALSE;

	if (!InitFrameOption())
		return FALSE;

	if (!InitWindowOption())
		return FALSE;

	m_ListCtrl.SetFullRowSel(TRUE);
	if (!InitDataList())
		return FALSE;

	
	m_cbLayer.Init(m_szLayer);
	SetColor(m_cbLayer,m_bcWinColor,m_nWinColor);
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);
	SetColor(m_cbLayer,m_bcMarkColor,m_nMarkColor);
	SetColor(m_cbLayer,m_bcCenterColor,m_nCenterColor);

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CpSlidingDlg::InitType()
{
	CString szTemp;

	CButton* pButton = (CButton*)GetDlgItem(IDC_SWE_MARK);
	if (!pButton)
		return FALSE;
	pButton->SetCheck(GetIsOpenMark());

	switch(m_nType) {
	// A 유형
	case 0:
		if (!GetIsOpenMark())
			szTemp.Format(_T("swetype1"));	  	
		else
			szTemp.Format(_T("swetype3"));  
		break;
	// B 유형
	case 1:
		if (!GetIsOpenMark())
			szTemp.Format(_T("swetype2"));  
		else
			szTemp.Format(_T("swetype4"));  
		break;
	}

#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	CString strTemp;
	//strTemp.Format("%s\\%s",m_strSlidePath,szTemp);
	strTemp.Format(_T("%s(*%s*)"),acpxLocation(7)+_T("\\cpx"),szTemp);  
	m_btnType.SetSlide(strTemp);	
	m_btnType.Invalidate();
#endif

	return TRUE;
}

BOOL CpSlidingDlg::InitFrameOption()
{
	CButton* pButton = (CButton*)GetDlgItem(IDC_SWE_FRAME_SPACE);
	if (!pButton)
		return FALSE;
	pButton->SetCheck(GetIsFrameSpace());

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_FRAME_SPACE_VALUE);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), GetFrameSpace());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit->EnableWindow(GetIsFrameSpace());

	pEdit = (CEdit*)GetDlgItem(IDC_SWE_FRAME_SIZE);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), this->GetFrameSize());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_SWE_WIN_SIZE);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), GetWinSize());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_SWE_WIN_NUM);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), GetWinNum());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	return TRUE;
}

BOOL CpSlidingDlg::InitWindowOption()
{
	CButton* pButton = (CButton*)GetDlgItem(IDC_SWE_OPENH);
	if (!pButton)
		return FALSE;
	pButton->SetCheck(GetIsOpenWidth());

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), GetOpenWidth());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit->EnableWindow(GetIsOpenWidth());

	pButton = (CButton*)GetDlgItem(IDC_SWE_OPENV);
	if (!pButton)
		return FALSE;
	pButton->SetCheck(GetIsOpenHeight());

	pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), GetOpenHeight());  
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit->EnableWindow(GetIsOpenHeight());

	return TRUE;
}

BOOL CpSlidingDlg::InitDataList()
{
	InitListColumn();
	SetDataList(GetDataFile());

	return TRUE;
}

void CpSlidingDlg::InitListColumn()
{
	// List 각 컬럼들의 이름
	static _TCHAR *ColumnLabel[4] = { 
		_T("이름"), _T("개구부 폭"), _T("개구부 높이"), _T("창 갯수") };

	// List 각 컬럼들의 간격
	static int ColumnWidth[4] =  { 60, 90, 90, 70 };

	for(int i = 0; i < 4; i++)
		m_ListCtrl.InsertColumn(i, ColumnLabel[i], LVCFMT_CENTER, ColumnWidth[i], i);
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CpSlidingDlg::SetDataList(const CString szDataFile)
{
	CFileFind finder;
	if (!finder.FindFile(szDataFile, 0)) 
	{
		FILE *fp = NULL;
		if (fp = _tfopen(szDataFile, _T("w")))
		{
			fprintf(fp, DATA_FILE_HEADER);
			fprintf(fp, "SWE3-15, 1500, 1600, 3\n");
			fprintf(fp, "SWE4-24, 2400, 1600, 4\n");
			fclose(fp);
		} 
		else
			AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);
	}

	FILE *fp = NULL;
	if (fp = _tfopen(szDataFile, _T("rt")))
	{
		int i=0;
		while (TRUE) 
		{
			if (feof(fp))	break;

			char BUF[80] = {0};			
			fgets(BUF, 80, fp);

			if (strlen(BUF)<1)	break;
			if (strncmp(BUF, "//", 2)==0)	continue;	// 헤더 처리를 주석처리로 수정..	

			CString szName, szWidth, szHeight, szNum;
			DataParsing(BUF, szName, szWidth, szHeight, szNum);

			m_ListCtrl.InsertItem(i, szName);
			m_ListCtrl.SetItemText(i, 1, szWidth);
			m_ListCtrl.SetItemText(i, 2, szHeight);
			m_ListCtrl.SetItemText(i, 3, szNum);

			if (i == GetListPos())
			{
				SetOpenWidth(_ttoi((LPCTSTR)szWidth));
				SetOpenHeight(_ttoi((LPCTSTR)szHeight));
				SetWinNum(_ttoi((LPCTSTR)szNum));
			}

			i++;
		}
		fclose(fp);
	} 
	else
		AfxMessageBox(_T("데이타 파일 읽기 오류"), MB_ICONSTOP);


	//CFileFind finder;
	//if (!finder.FindFile(szDataFile, 0)) {
	//	TRY {
	//		CFile file(szDataFile, CFile::modeCreate | CFile::modeReadWrite | CFile::shareExclusive);
	//		CArchive ar(&file, CArchive::store);

	//		CString info;
	//		info.Format(_T("// CadPower Sliding Window(Elev) Data File.\n"));
	//		ar.WriteString(info);

	//		info.Format(_T("SWE3-15, 1500, 1600, 3\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("SWE4-24, 2400, 1600, 4\n"));
	//		ar.WriteString(info);
	//		
	//		ar.Close();
	//		file.Close();
	//	}
	//	CATCH (CFileException,e) {
	//		CString msg;
	//		msg.Format(_T("슬라이딩 창 데이타 파일 생성 오류\n%d"), e->m_cause);
	//		AfxMessageBox(msg, MB_ICONSTOP);
	//	
	//		return;
	//	}
	//	END_CATCH
	//}

	//TRY {
	//	CFile file(szDataFile, CFile::modeRead | CFile::shareExclusive);
	//	CArchive ar(&file, CArchive::load);

	//	int i = 0;
	//	CString info;
	//	ar.ReadString(info);
	//	if (info.Compare(_T("// CadPower Sliding Window(Elev) Data File."))) {
	//		ar.Close();
	//		file.Close();
	//		return;
	//	}

	//	CString szName, szWidth, szHeight, szNum;
	//	while(ar.ReadString(info))
	//	{
	//		DataParsing(info, szName, szWidth, szHeight, szNum);
	//		m_ListCtrl.InsertItem(i, szName);
	//		m_ListCtrl.SetItemText(i, 1, szWidth);
	//		m_ListCtrl.SetItemText(i, 2, szHeight);
	//		m_ListCtrl.SetItemText(i, 3, szNum);

	//		if (i == GetListPos())
	//		{
	//			SetOpenWidth(_ttoi((LPCTSTR)szWidth));
	//			SetOpenHeight(_ttoi((LPCTSTR)szHeight));
	//			SetWinNum(_ttoi((LPCTSTR)szNum));
	//		}

	//		i++;
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) {
	//	CString msg;
	//	msg.Format(_T("슬라이딩 창 데이타 파일 읽기 오류\n%d"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);
	//		
	//	return;
	//}
	//END_CATCH
}

//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CpSlidingDlg::DataParsing(CString info, CString& szName, 
							  CString& szWidth, CString& szHeight, CString& szNum)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[132];

	_stprintf(szTemp, _T("%s"), (LPCTSTR)info);

	szName =  _tcstok(szTemp, szComma);
	szWidth =  _tcstok(NULL, szComma);
	szHeight =  _tcstok(NULL, szComma);
	szNum =  _tcstok(NULL, szComma);
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CpSlidingDlg::SaveDataFile(const CString szDataFile)
{
	int nCount;
	nCount = m_ListCtrl.GetItemCount();
	if (nCount == 0)
		return;

	FILE *fp = NULL;
	if (fp = _tfopen(szDataFile, _T("w")))
	{
		fprintf(fp, DATA_FILE_HEADER);

		CString szName, szWidth, szHeight, szNum, info;
		for(int i = 0;i < nCount;i++)
		{
			szName = m_ListCtrl.GetItemText(i, 0);
			szWidth = m_ListCtrl.GetItemText(i, 1);
			szHeight = m_ListCtrl.GetItemText(i, 2);
			szNum = m_ListCtrl.GetItemText(i, 3);
			info.Format(_T("%s, %s, %s, %s\n"), szName, szWidth, szHeight, szNum);
			fprintf(fp, CT2A(info));
		}
		fclose(fp);
	} 
	else
		AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);


	//TRY {
	//	CFile file(szDataFile, CFile::modeCreate | CFile::modeReadWrite | CFile::shareExclusive);
	//	CArchive ar(&file, CArchive::store);

	//	CString info;
	//	info.Format(_T("// CadPower Sliding Window(Elev) Data File.\n"));
	//	ar.WriteString(info);

	//	CString szName, szWidth, szHeight, szNum;
	//	for(int i = 0;i < nCount;i++) {
	//		szName = m_ListCtrl.GetItemText(i, 0);
	//		szWidth = m_ListCtrl.GetItemText(i, 1);
	//		szHeight = m_ListCtrl.GetItemText(i, 2);
	//		szNum = m_ListCtrl.GetItemText(i, 3);

	//		info.Format(_T("%s, %s, %s, %s\n"),   
	//			szName, szWidth, szHeight, szNum);
	//		ar.WriteString(info);
	//	}

	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException,e) {
	//	CString msg; 
	//	msg.Format(_T("슬라이딩 창 데이타 파일 생성 오류\n%d"), e->m_cause);  
	//	AfxMessageBox(msg, MB_ICONSTOP);
	//
	//	return;
	//}
	//END_CATCH
}

BOOL CpSlidingDlg::InitLayerColor()
{
	CStatic* pStatic = NULL;

	// 커튼월 창 레이어 및 색상
	pStatic = (CStatic*)GetDlgItem(IDC_SWE_LAYER_VALUE);
	if (!pStatic) 
		return FALSE;
	pStatic->SetWindowText((LPCTSTR)GetLayer());


	return TRUE;
}


void CpSlidingDlg::OnSweTypea() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitType();	
}

void CpSlidingDlg::OnSweTypeb() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitType();	
}

void CpSlidingDlg::OnSweMark() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CButton* pButton = (CButton*)GetDlgItem(IDC_SWE_MARK);
	if (!pButton)
		return;
	SetIsOpenMark(pButton->GetCheck());

	InitType();
}

void CpSlidingDlg::OnSweFrameSpace() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_SWE_FRAME_SPACE);
	if (!pButton)
		return;
	SetIsFrameSpace(pButton->GetCheck());
	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_FRAME_SPACE_VALUE);
	if (!pEdit)
		return;
	pEdit->EnableWindow(GetIsFrameSpace());
}

void CpSlidingDlg::OnChangeSweFrameSpaceValue() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_FRAME_SPACE_VALUE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetFrameSpace(_ttoi((LPCTSTR)szTemp));  
}

void CpSlidingDlg::OnChangeSweFrameSize() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_FRAME_SIZE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetFrameSize(_ttoi((LPCTSTR)szTemp));  
}

void CpSlidingDlg::OnChangeSweWinSize() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_WIN_SIZE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetWinSize(_ttoi((LPCTSTR)szTemp));  
}

void CpSlidingDlg::OnChangeSweWinNum() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_WIN_NUM);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);	
	SetWinNum(_ttoi((LPCTSTR)szTemp));  
}

void CpSlidingDlg::OnSweOpenh() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_SWE_OPENH);
	if (!pButton)
		return;
	SetIsOpenWidth(pButton->GetCheck());
	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_WIDTH);
	if (!pEdit)
		return;
	pEdit->EnableWindow(GetIsOpenWidth());	
}

void CpSlidingDlg::OnChangeSweOpenWidth() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_WIDTH);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetOpenWidth(_ttoi((LPCTSTR)szTemp));  

	m_ListCtrl.SetItemText(GetListPos(), 1, szTemp);
}

void CpSlidingDlg::OnSweOpenv() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_SWE_OPENV);
	if (!pButton)
		return;
	SetIsOpenHeight(pButton->GetCheck());
	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_HEIGHT);
	if (!pEdit)
		return;
	pEdit->EnableWindow(GetIsOpenHeight());	
}

void CpSlidingDlg::OnChangeSweOpenHeight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetOpenHeight(_ttoi((LPCTSTR)szTemp));  

	m_ListCtrl.SetItemText(GetListPos(), 2, szTemp);
}

void CpSlidingDlg::OnSweLayer() 
{
}

void CpSlidingDlg::OnItemchangedSweList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM* plvItem = &pDispInfo->item;

	// TODO: Add your control notification handler code here
	SetListPos(pNMListView->iItem);

	CString szWidth, szHeight, szNum;
	szWidth = m_ListCtrl.GetItemText(pNMListView->iItem, 1);
	szHeight = m_ListCtrl.GetItemText(pNMListView->iItem, 2);
	szNum = m_ListCtrl.GetItemText(pNMListView->iItem, 3);

	SetOpenWidth(_ttoi((LPCTSTR)szWidth));  
	SetOpenHeight(_ttoi((LPCTSTR)szHeight));  
	SetWinNum(_ttoi((LPCTSTR)szNum));  

	InitFrameOption();
	InitWindowOption();
	
	*pResult = 0;
}

void CpSlidingDlg::OnEndlabeleditSweList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM* plvItem = &pDispInfo->item;

	// TODO: Add your control notification handler code here
	if (plvItem->pszText) {
		if (plvItem->iSubItem != 0) {
			int nValue = (int)_ttoi((LPCTSTR)plvItem->pszText);  
			if (nValue <= 0) {
				AfxMessageBox(_T("개구부의 크기는 길이는 0보다 커야 합니다."));  
				return;
			}
		}

		m_ListCtrl.SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);

		if (plvItem->iSubItem != 0) {
			CEdit* pEdit = NULL;
			if (plvItem->iSubItem == 1) {
				pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_WIDTH);
				if (!pEdit)
					return;  
				SetOpenWidth(_ttoi((LPCTSTR)plvItem->pszText));  
			}
			else if (plvItem->iSubItem == 2) {
				pEdit = (CEdit*)GetDlgItem(IDC_SWE_OPEN_HEIGHT);
				if (!pEdit)
					return;			
				SetOpenHeight(_ttoi((LPCTSTR)plvItem->pszText));  
			}
			else if (plvItem->iSubItem == 3) {
				pEdit = (CEdit*)GetDlgItem(IDC_SWE_WIN_NUM);
				if (!pEdit)
					return;			
				SetWinNum(_ttoi((LPCTSTR)plvItem->pszText));  
			}
			pEdit->SetWindowText(plvItem->pszText);
		}
	}
	
	*pResult = 0;
}

void CpSlidingDlg::OnSweAppend() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_ListCtrl.GetItemCount();

	m_ListCtrl.InsertItem(nCount, _T("SWE-USER"));
	m_ListCtrl.SetItemText(nCount, 1, _T("1500"));
	m_ListCtrl.SetItemText(nCount, 2, _T("1600"));
	m_ListCtrl.SetItemText(nCount, 3, _T("3"));
}

void CpSlidingDlg::OnSweDelete() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_ListCtrl.GetItemCount();

	for(int i = 0; i < nCount; i++) {
		if (m_ListCtrl.GetItemState(i, LVIS_SELECTED)) {
			m_ListCtrl.DeleteItem(i);
			i--;
		}
	}

	if (GetListPos() == nCount - 1)
		SetListPos(nCount - 2);
	
	// 리스트의 현재 위치를 설정한다.
	m_ListCtrl.SetItemState(GetListPos(), LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}

void CpSlidingDlg::OnSweFileopen() 
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(TRUE, _T("swe"), GetDataFile(), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,  
		_T("Data Files(*.swe)|*.swe|All Files(*.*)|*.*||"));  

	if (dlg.DoModal() == IDOK) {
		SetDataFile(dlg.GetPathName());

		SetListPos(0);

		m_ListCtrl.DeleteAllItems();

		SetDataList(GetDataFile());

		InitFrameOption();
		InitWindowOption();
	}
}

void CpSlidingDlg::OnSweFilesave() 
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(FALSE, _T("swe"), GetDataFile(), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,  
		_T("Data Files(*.swe)|*.swe|All Files(*.*)|*.*||"));  

	if (dlg.DoModal() == IDOK) {
		SetDataFile(dlg.GetPathName());

		SaveDataFile(GetDataFile());
	}
}

void CpSlidingDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_SWE_WIN_NUM);
	if (!pEdit)
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	int nWinNum = _ttoi((LPCTSTR)szTemp);  
	if (nWinNum < 2) {
		AfxMessageBox(_T("창문 갯수는 2개 이상이어야 합니다."));  
		return;
	}
		
	CDialog::OnOK();

	RegWrite();
}

void CpSlidingDlg::OnSweHelp() 
{
	// TODO: Add your control notification handler code here
//	xmcHtmlHelp("swe_main.htm");
}

void CpSlidingDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


void CpSlidingDlg::OnButtonWinColor()
{
	// TODO: Add your control notification handler code here
	int color = m_nWinColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nWinColor = color;
	SetColor(m_cbLayer,m_bcWinColor,m_nWinColor);	
}

void CpSlidingDlg::OnButtonFrameColor()
{
	int color = m_nFrameColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nFrameColor = color;
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);	
}

void CpSlidingDlg::OnButtonMarkColor()
{
	int color = m_nMarkColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nMarkColor = color;
	SetColor(m_cbLayer,m_bcMarkColor,m_nMarkColor);	
}

void CpSlidingDlg::OnButtonCenterColor()
{
	int color = m_nCenterColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nCenterColor = color;
	SetColor(m_cbLayer,m_bcCenterColor,m_nCenterColor);	

}
LRESULT CpSlidingDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_SWE_LAYER) {
		m_szLayer = m_cbLayer.GetName();

		if(m_nWinColor==256){
			m_bcWinColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcWinColor.SetWindowText(_T("ByLayer"));
		}		
		
		if(m_nFrameColor==256){
			m_bcFrameColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcFrameColor.SetWindowText(_T("ByLayer"));
		}		
		
		if(m_nMarkColor==256){
			m_bcMarkColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcMarkColor.SetWindowText(_T("ByLayer"));
		}		
		
		if(m_nCenterColor==256){
			m_bcCenterColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcCenterColor.SetWindowText(_T("ByLayer"));
		}		

	}

	return 1L;
}
