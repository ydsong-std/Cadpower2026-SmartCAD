// CpCurtainWallDlg.cpp : implementation file
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpCurtainWallDlg.h"



#define	DATA_FILE_HEADER	"// CadPower Curtain Wall Window(Elev) Data File.\n"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpCurtainWallDlg dialog


CpCurtainWallDlg::CpCurtainWallDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpCurtainWallDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpCurtainWallDlg)
	//}}AFX_DATA_INIT

	m_strRegPath=acpxProductKey()+_T("\\WindowCurtainWallElev"); 
	RegRead();
	xacCreateLayer(m_szLayer,4);
	SetListPos(-1);

}

CpCurtainWallDlg::~CpCurtainWallDlg()
{
}

void CpCurtainWallDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpCurtainWallDlg)
	DDX_Control(pDX, IDC_CWE_LIST, m_ListCtrl);	
	DDX_Control(pDX, IDC_CWE_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_CWE_HWIN_COL, m_bcHorWinColor);
	DDX_Control(pDX, IDC_CWE_FRAME_COL, m_bcFrameColor);
	DDX_Control(pDX, IDC_CWE_VWIN_COL, m_bcVerWinColor);
	DDX_Control(pDX, IDC_CWE_CENTER_COL, m_bcCenterColor);
	DDX_Text(pDX,IDC_CWE_XPOS,m_nXpos);
	DDX_Text(pDX,IDC_CWE_YPOS,m_nYpos);

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CpCurtainWallDlg, CDialog)
	//{{AFX_MSG_MAP(CpCurtainWallDlg)	
	ON_BN_CLICKED(IDC_CWE_FRAME_SPACE, OnCweFrameSpace)
	ON_EN_CHANGE(IDC_CWE_FRAME_SPACE_VALUE, OnChangeCweFrameSpaceValue)
	ON_EN_CHANGE(IDC_CWE_FRAME_SIZE, OnChangeCweFrameSize)
	ON_EN_CHANGE(IDC_CWE_HFRAME, OnChangeCweHorFrameSize)
	ON_EN_CHANGE(IDC_CWE_VFRAME, OnChangeCweVerFrameSize)
	ON_EN_CHANGE(IDC_CWE_HWIN_NUM, OnChangeCweHorWinNum)	
	ON_EN_CHANGE(IDC_CWE_VWIN_NUM, OnChangeCweVerWinNum)	
	ON_BN_CLICKED(IDC_CWE_OPENH, OnCweOpenh)
	ON_EN_CHANGE(IDC_CWE_OPEN_WIDTH, OnChangeCweOpenWidth)
	ON_BN_CLICKED(IDC_CWE_OPENV, OnCweOpenv)
	ON_EN_CHANGE(IDC_CWE_OPEN_HEIGHT, OnChangeCweOpenHeight)	
	ON_BN_CLICKED(IDC_CWE_LAYER, OnCweLayer)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_CWE_LIST, OnItemchangedCweList)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_CWE_LIST, OnEndlabeleditCweList)
	ON_BN_CLICKED(IDC_CWE_APPEND, OnCweAppend)
	ON_BN_CLICKED(IDC_CWE_DELETE, OnCweDelete)
	ON_BN_CLICKED(IDC_CWE_FILEOPEN, OnCweFileopen)
	ON_BN_CLICKED(IDC_CWE_FILESAVE, OnCweFilesave)
//	ON_BN_CLICKED(IDC_CWE_HELP, OnCweHelp)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_CWE_TYPEA, IDC_CWE_TYPEC, OnWinOption)
	ON_BN_CLICKED(IDC_CWE_HWIN_COL,   OnButtonHorWinColor)
	ON_BN_CLICKED(IDC_CWE_FRAME_COL,  OnButtonFrameColor)
	ON_BN_CLICKED(IDC_CWE_VWIN_COL,   OnButtonVerWinColor)
	ON_BN_CLICKED(IDC_CWE_CENTER_COL, OnButtonCenterColor)

	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpCurtainWallDlg message handlers




void CpCurtainWallDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("Type"),			m_nType); 
		reg.ReadValue(_T("IsFrameSpace"),	m_bFrameSpace); 
		reg.ReadValue(_T("FrameSpace"),		m_nFrameSpace); 
		reg.ReadValue(_T("FrameSize"),		m_nFrameSize);	 	
		reg.ReadValue(_T("HorFrameSize"),	m_nHorFrameSize); 		
		reg.ReadValue(_T("VerFrameSize"),	m_nVerFrameSize); 		
		reg.ReadValue(_T("HorWinNum"),		m_nHorWinNum); 		
		reg.ReadValue(_T("VerWinNum"),		m_nVerWinNum); 		
		reg.ReadValue(_T("IsOpenWidth"),	m_bOpenWidth); 
		reg.ReadValue(_T("OpenWidth"),		m_nOpenWidth); 
		reg.ReadValue(_T("IsOpenHeight"),	m_bOpenHeight); 
		reg.ReadValue(_T("OpenHeight"),		m_nOpenHeight); 
		reg.ReadValue(_T("Xpos"),			m_nXpos); 
		reg.ReadValue(_T("Ypos"),			m_nYpos); 		
		reg.ReadValue(_T("DataFile"),		m_szDataFile); 
		reg.ReadValue(_T("LayerName"),		m_szLayer); 
		reg.ReadValue(_T("FrameColor"),		m_nFrameColor); 
		reg.ReadValue(_T("HorWinColor"),	m_nHorWinColor); 
		reg.ReadValue(_T("VerWinColor"),	m_nVerWinColor); 
		reg.ReadValue(_T("CenterColor"),	m_nCenterColor); 
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nType = 0;		

		SetIsFrameSpace(FALSE);
		SetFrameSpace(10);
		SetFrameSize(50);
		SetHorFrameSize(50);
		SetVerFrameSize(50);			
		SetHorWinNum(4);
		SetVerWinNum(4);
		
		SetIsOpenWidth(TRUE);
		SetOpenWidth(3000);
		SetIsOpenHeight(TRUE);
		SetOpenHeight(2400);	
		SetXpos(0);
		SetYpos(0);

		szPath = acpxDataLocation(8)+_T("\\cwelist.cwe"); 
		SetDataFile(szPath);
		SetListPos(0);

		m_szLayer=CpGetDefaultLayer(_T("C07")); 
		if(m_szLayer.GetLength()==0){ 
			m_szLayer=_T("WID"); 
		}

		//SetLayer(_T("WIN"));
		SetFrameColor(BYLAYER);
		SetHorWinColor(BYLAYER);
		SetVerWinColor(BYLAYER);			
		SetCenterColor(1);

		RegWrite();
	}
}


void CpCurtainWallDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Type"),			m_nType); 
	reg.WriteValue(_T("IsFrameSpace"),	m_bFrameSpace); 
	reg.WriteValue(_T("FrameSpace"),	m_nFrameSpace); 
	reg.WriteValue(_T("FrameSize"),		m_nFrameSize); 		
	reg.WriteValue(_T("HorFrameSize"),	m_nHorFrameSize); 		
	reg.WriteValue(_T("VerFrameSize"),	m_nVerFrameSize); 		
	reg.WriteValue(_T("HorWinNum"),		m_nHorWinNum);	 	
	reg.WriteValue(_T("VerWinNum"),		m_nVerWinNum); 		
	reg.WriteValue(_T("IsOpenWidth"),	m_bOpenWidth); 
	reg.WriteValue(_T("OpenWidth"),		m_nOpenWidth); 
	reg.WriteValue(_T("IsOpenHeight"),	m_bOpenHeight); 
	reg.WriteValue(_T("OpenHeight"),	m_nOpenHeight);	 	
	reg.WriteValue(_T("Xpos"),			m_nXpos); 
	reg.WriteValue(_T("Ypos"),			m_nYpos); 
	reg.WriteValue(_T("DataFile"),		m_szDataFile); 
	reg.WriteValue(_T("LayerName"),		m_szLayer); 
	reg.WriteValue(_T("FrameColor"),	m_nFrameColor);  
	reg.WriteValue(_T("HorWinColor"),	m_nHorWinColor); 
	reg.WriteValue(_T("VerWinColor"),	m_nVerWinColor); 
	reg.WriteValue(_T("CenterColor"),	m_nCenterColor); 

}

BOOL CpCurtainWallDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	

	m_btnType.SubclassDlgItem(IDC_CWE_IMAGE,this);		
	
	if (!InitType())
		return FALSE;

	CheckRadioButton(IDC_CWE_TYPEA, IDC_CWE_TYPEC, IDC_CWE_TYPEA+m_nType);

	if (!InitFrameOption())
		return FALSE;

	if (!InitWindowOption())
		return FALSE;

	m_ListCtrl.SetFullRowSel(TRUE);
	if (!InitDataList())
		return FALSE;

	m_cbLayer.Init(m_szLayer);
	SetColor(m_cbLayer,m_bcHorWinColor,m_nHorWinColor);
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);
	SetColor(m_cbLayer,m_bcVerWinColor,m_nVerWinColor);
	SetColor(m_cbLayer,m_bcCenterColor,m_nCenterColor);
	
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CpCurtainWallDlg::InitType()
{
	CString szTemp;
	szTemp.Format(_T("cwetype%d"),m_nType+1);	 

#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	CString strTemp;
	//strTemp.Format("%s\\%s",m_strSlidePath,szTemp);
	strTemp.Format(_T("%s(*%s*)"),acpxLocation(7)+_T("\\cpx"),szTemp); 
	m_btnType.SetSlide(strTemp);	
	m_btnType.Invalidate();
#endif

	return TRUE;
}

BOOL CpCurtainWallDlg::InitFrameOption()
{
	CButton* pButton = (CButton*)GetDlgItem(IDC_CWE_FRAME_SPACE);
	if (!pButton)
		return FALSE;
	pButton->SetCheck(GetIsFrameSpace());

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_FRAME_SPACE_VALUE);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), GetFrameSpace()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit->EnableWindow(GetIsFrameSpace());

	pEdit = (CEdit*)GetDlgItem(IDC_CWE_FRAME_SIZE);
	if (!pEdit) return FALSE;
	szTemp.Format(_T("%d"), GetFrameSize()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_CWE_VFRAME);
	if (!pEdit) return FALSE;
	szTemp.Format(_T("%d"), GetVerFrameSize()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_CWE_HFRAME);
	if (!pEdit) return FALSE;
	szTemp.Format(_T("%d"), GetHorFrameSize()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);


	return TRUE;
}

BOOL CpCurtainWallDlg::InitWindowOption()
{
	CButton* pButton = (CButton*)GetDlgItem(IDC_CWE_OPENH);
	if (!pButton)
		return FALSE;
	pButton->SetCheck(GetIsOpenWidth());

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_WIDTH);
	if (!pEdit)
		return FALSE;
	CString szTemp;
	szTemp.Format(_T("%d"), GetOpenWidth()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit->EnableWindow(GetIsOpenWidth());

	pButton = (CButton*)GetDlgItem(IDC_CWE_OPENV);
	if (!pButton)
		return FALSE;
	pButton->SetCheck(GetIsOpenHeight());

	pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_HEIGHT);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), GetOpenHeight()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit->EnableWindow(GetIsOpenHeight());

	pEdit = (CEdit*)GetDlgItem(IDC_CWE_HWIN_NUM);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), GetHorWinNum()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	pEdit = (CEdit*)GetDlgItem(IDC_CWE_VWIN_NUM);
	if (!pEdit)
		return FALSE;
	szTemp.Format(_T("%d"), GetVerWinNum()); 
	pEdit->SetWindowText((LPCTSTR)szTemp);

	
	return TRUE;
}

BOOL CpCurtainWallDlg::InitDataList()
{
	InitListColumn();
	SetDataList(GetDataFile());

	return TRUE;
}

void CpCurtainWallDlg::InitListColumn()
{
	// List 각 컬럼들의 이름
	static _TCHAR *ColumnLabel[5] = { 
		_T("이름"), _T("개구부 폭"), _T("개구부 높이"), _T("수평창 갯수"),_T("수직창 갯수") };

	// List 각 컬럼들의 간격
	static int ColumnWidth[5] =  { 60, 90, 90, 90,90 };

	for(int i = 0; i < 5; i++)
		m_ListCtrl.InsertColumn(i, ColumnLabel[i], LVCFMT_CENTER, ColumnWidth[i], i);
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CpCurtainWallDlg::SetDataList(const CString szDataFile)
{
	CFileFind finder;
	if (!finder.FindFile(szDataFile, 0)) 
	{
		FILE *fp = NULL;
		if (fp = _tfopen(szDataFile, _T("w")))
		{
			fprintf(fp, DATA_FILE_HEADER);
			fprintf(fp, "CWE3-30, 3000, 2400, 4, 4\n");
			fprintf(fp, "CWE4-24, 3000, 2400, 2, 6\n");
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

			CString szName, szWidth, szHeight, szNum, szNum2;
			DataParsing(BUF, szName, szWidth, szHeight, szNum, szNum2);

			m_ListCtrl.InsertItem(i, szName);
			m_ListCtrl.SetItemText(i, 1, szWidth);
			m_ListCtrl.SetItemText(i, 2, szHeight);
			m_ListCtrl.SetItemText(i, 3, szNum);
			m_ListCtrl.SetItemText(i, 4, szNum2);

			if (i == GetListPos())
			{
				SetOpenWidth(_ttoi((LPCTSTR)szWidth));
				SetOpenHeight(_ttoi((LPCTSTR)szHeight));
				SetHorWinNum(_ttoi((LPCTSTR)szNum));
				SetVerWinNum(_ttoi((LPCTSTR)szNum2));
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
	//		info.Format(_T("// CadPower Curtain Wall Window(Elev) Data File.\n"));
	//		ar.WriteString(info);

	//		info.Format(_T("CWE3-30, 3000, 2400, 4, 4\n")); 
	//		ar.WriteString(info);
	//		info.Format(_T("CWE4-24, 3000, 2400, 2, 6\n")); 
	//		ar.WriteString(info);
	//		
	//		ar.Close();
	//		file.Close();
	//	}
	//	CATCH (CFileException,e) {
	//		CString msg;
	//		msg.Format(_T("프로젝트 창 데이타 파일 생성 오류\n%d"), e->m_cause); 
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
	//	if (info.Compare(_T("// CadPower Curtain Wall Window(Elev) Data File."))) {
	//		ar.Close();
	//		file.Close();
	//		return;
	//	}

	//	CString szName, szWidth, szHeight, szNum,szNum2;
	//	
	//	while(ar.ReadString(info)) {
	//		DataParsing(info, 
	//					szName, szWidth, szHeight, szNum,szNum2);
	//		m_ListCtrl.InsertItem(i, szName);
	//		m_ListCtrl.SetItemText(i, 1, szWidth);
	//		m_ListCtrl.SetItemText(i, 2, szHeight);
	//		m_ListCtrl.SetItemText(i, 3, szNum);
	//		m_ListCtrl.SetItemText(i, 4, szNum2);

	//		if (i == GetListPos()) {
	//			SetOpenWidth(_ttoi((LPCTSTR)szWidth)); 
	//			SetOpenHeight(_ttoi((LPCTSTR)szHeight)); 
	//			SetHorWinNum(_ttoi((LPCTSTR)szNum)); 
	//			SetVerWinNum(_ttoi((LPCTSTR)szNum2)); 
	//		}

	//		i++;
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) {
	//	CString msg;
	//	msg.Format(_T("프로젝트 창 데이타 파일 읽기 오류\n%d"), e->m_cause); 
	//	AfxMessageBox(msg, MB_ICONSTOP);
	//		
	//	return;
	//}
	//END_CATCH
//
}

//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CpCurtainWallDlg::DataParsing(CString info, CString& szName, 
							  CString& szWidth, CString& szHeight, CString& szNum,CString& szNum2)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[132];

	_stprintf(szTemp, _T("%s"), (LPCTSTR)info); 

	szName =  _tcstok(szTemp, szComma); 
	szWidth =  _tcstok(NULL, szComma); 
	szHeight =  _tcstok(NULL, szComma); 
	szNum =  _tcstok(NULL, szComma); 
	szNum2 =  _tcstok(NULL, szComma); 
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CpCurtainWallDlg::SaveDataFile(const CString szDataFile)
{
	int nCount;
	nCount = m_ListCtrl.GetItemCount();
	if (nCount == 0)
		return;

	FILE *fp = NULL;
	if (fp = _tfopen(szDataFile, _T("w")))
	{
		fprintf(fp, DATA_FILE_HEADER);

		CString szName, szWidth, szHeight, szNum, szNum2, info;
		for(int i = 0;i < nCount;i++)
		{
			szName = m_ListCtrl.GetItemText(i, 0);
			szWidth = m_ListCtrl.GetItemText(i, 1);
			szHeight = m_ListCtrl.GetItemText(i, 2);
			szNum = m_ListCtrl.GetItemText(i, 3);
			szNum2 = m_ListCtrl.GetItemText(i, 4);
			info.Format(_T("%s, %s, %s, %s, %s\n"), szName, szWidth, szHeight, szNum, szNum2);
			fprintf(fp, CT2A(info));
		}
		fclose(fp);
	} 
	else
		AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);

	//int nCount;
	//nCount = m_ListCtrl.GetItemCount();
	//if (nCount == 0)
	//	return;

	//TRY {
	//	CFile file(szDataFile, CFile::modeCreate | CFile::modeReadWrite | CFile::shareExclusive);
	//	CArchive ar(&file, CArchive::store);

	//	CString info;
	//	info.Format(_T("// CadPower Curtain Wall Window(Elev) Data File.\n"));
	//	ar.WriteString(info);

	//	CString szName, szWidth, szHeight, szNum,szNum2;
	//	for(int i = 0;i < nCount;i++) {
	//		szName = m_ListCtrl.GetItemText(i, 0);
	//		szWidth = m_ListCtrl.GetItemText(i, 1);
	//		szHeight = m_ListCtrl.GetItemText(i, 2);
	//		szNum = m_ListCtrl.GetItemText(i, 3);
	//		szNum2 = m_ListCtrl.GetItemText(i, 4);

	//		info.Format(_T("%s, %s, %s, %s, %s\n"),  
	//			szName, szWidth, szHeight, szNum, szNum2);
	//		ar.WriteString(info);
	//	}

	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException,e) {
	//	CString msg;
	//	msg.Format(_T("커튼월창 데이타 파일 생성 오류\n%d"), e->m_cause); 
	//	AfxMessageBox(msg, MB_ICONSTOP);
	//
	//	return;
	//}
	//END_CATCH
}



void CpCurtainWallDlg::OnCweFrameSpace() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_CWE_FRAME_SPACE);
	if (!pButton)
		return;
	SetIsFrameSpace(pButton->GetCheck());
	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_FRAME_SPACE_VALUE);
	if (!pEdit)
		return;
	pEdit->EnableWindow(GetIsFrameSpace());
}

void CpCurtainWallDlg::OnChangeCweFrameSpaceValue() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_FRAME_SPACE_VALUE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetFrameSpace(_ttoi((LPCTSTR)szTemp)); 
}

void CpCurtainWallDlg::OnChangeCweFrameSize() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_FRAME_SIZE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetFrameSize(_ttoi((LPCTSTR)szTemp)); 
}

void CpCurtainWallDlg::OnChangeCweHorFrameSize() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_HFRAME);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetHorFrameSize(_ttoi((LPCTSTR)szTemp)); 
}


void CpCurtainWallDlg::OnChangeCweVerFrameSize() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_VFRAME);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetVerFrameSize(_ttoi((LPCTSTR)szTemp)); 
}

void CpCurtainWallDlg::OnChangeCweHorWinNum() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_HWIN_NUM);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);	
	SetHorWinNum(_ttoi((LPCTSTR)szTemp)); 

	m_ListCtrl.SetItemText(GetListPos(), 3, szTemp);
}


void CpCurtainWallDlg::OnChangeCweVerWinNum() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_VWIN_NUM);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);	
	SetVerWinNum(_ttoi((LPCTSTR)szTemp)); 

	m_ListCtrl.SetItemText(GetListPos(), 4, szTemp);
}


void CpCurtainWallDlg::OnCweOpenh() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_CWE_OPENH);
	if (!pButton)
		return;
	SetIsOpenWidth(pButton->GetCheck());
	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_WIDTH);
	if (!pEdit)
		return;
	pEdit->EnableWindow(GetIsOpenWidth());	
}

void CpCurtainWallDlg::OnChangeCweOpenWidth() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_WIDTH);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetOpenWidth(_ttoi((LPCTSTR)szTemp)); 

	m_ListCtrl.SetItemText(GetListPos(), 1, szTemp);
}

void CpCurtainWallDlg::OnCweOpenv() 
{
	// TODO: Add your control notification handler code here
	CButton* pButton = (CButton*)GetDlgItem(IDC_CWE_OPENV);
	if (!pButton)
		return;
	SetIsOpenHeight(pButton->GetCheck());
	
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_HEIGHT);
	if (!pEdit)
		return;
	pEdit->EnableWindow(GetIsOpenHeight());	
}

void CpCurtainWallDlg::OnChangeCweOpenHeight() 
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_HEIGHT);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	SetOpenHeight(_ttoi((LPCTSTR)szTemp)); 

	m_ListCtrl.SetItemText(GetListPos(), 2, szTemp);
}


void CpCurtainWallDlg::OnCweLayer() 
{
}

void CpCurtainWallDlg::OnItemchangedCweList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM* plvItem = &pDispInfo->item;

	// TODO: Add your control notification handler code here
	SetListPos(pNMListView->iItem);

	CString szWidth, szHeight, szNum, szNum2;
	szWidth = m_ListCtrl.GetItemText(pNMListView->iItem, 1);
	szHeight = m_ListCtrl.GetItemText(pNMListView->iItem, 2);
	szNum = m_ListCtrl.GetItemText(pNMListView->iItem, 3);
	szNum2 = m_ListCtrl.GetItemText(pNMListView->iItem, 4);

	SetOpenWidth(_ttoi((LPCTSTR)szWidth)); 
	SetOpenHeight(_ttoi((LPCTSTR)szHeight)); 
	SetHorWinNum(_ttoi((LPCTSTR)szNum)); 
	SetVerWinNum(_ttoi((LPCTSTR)szNum2)); 

	InitFrameOption();
	InitWindowOption();
	
	*pResult = 0;
}

void CpCurtainWallDlg::OnEndlabeleditCweList(NMHDR* pNMHDR, LRESULT* pResult) 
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
				pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_WIDTH);
				if (!pEdit)
					return;
				SetOpenWidth(_ttoi((LPCTSTR)plvItem->pszText)); 
			}
			else if (plvItem->iSubItem == 2) {
				pEdit = (CEdit*)GetDlgItem(IDC_CWE_OPEN_HEIGHT);
				if (!pEdit)
					return;			
				SetOpenHeight(_ttoi((LPCTSTR)plvItem->pszText)); 
			}
			else if (plvItem->iSubItem == 3) {
				pEdit = (CEdit*)GetDlgItem(IDC_CWE_HWIN_NUM);
				if (!pEdit)
					return;			
				SetHorWinNum(_ttoi((LPCTSTR)plvItem->pszText)); 
			}
			else if (plvItem->iSubItem == 4) {
				pEdit = (CEdit*)GetDlgItem(IDC_CWE_VWIN_NUM);
				if (!pEdit)
					return;			
				SetVerWinNum(_ttoi((LPCTSTR)plvItem->pszText)); 
			}
			pEdit->SetWindowText(plvItem->pszText);
		}
	}
	
	*pResult = 0;
}

void CpCurtainWallDlg::OnCweAppend() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_ListCtrl.GetItemCount();

	m_ListCtrl.InsertItem(nCount, _T("CWE-USER"));
	m_ListCtrl.SetItemText(nCount, 1, _T("3000"));
	m_ListCtrl.SetItemText(nCount, 2, _T("2400"));
	m_ListCtrl.SetItemText(nCount, 3, _T("4"));
	m_ListCtrl.SetItemText(nCount, 4, _T("4"));
}

void CpCurtainWallDlg::OnCweDelete() 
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

void CpCurtainWallDlg::OnCweFileopen() 
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(TRUE, _T("cwe"), GetDataFile(), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, 
		_T("Data Files(*.cwe)|*.cwe|All Files(*.*)|*.*||")); 

	if (dlg.DoModal() == IDOK) {
		SetDataFile(dlg.GetPathName());

		SetListPos(0);

		m_ListCtrl.DeleteAllItems();

		SetDataList(GetDataFile());

		InitFrameOption();
		InitWindowOption();
	}
}

void CpCurtainWallDlg::OnCweFilesave() 
{
	// TODO: Add your control notification handler code here
	CFileDialog dlg(FALSE, _T("cwe"), GetDataFile(), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, 
		_T("Data Files(*.cwe)|*.cwe|All Files(*.*)|*.*||")); 

	if (dlg.DoModal() == IDOK) {
		SetDataFile(dlg.GetPathName());

		SaveDataFile(GetDataFile());
	}
}

void CpCurtainWallDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_CWE_HWIN_NUM);
	if (!pEdit)
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);
	int nWinNum = _ttoi((LPCTSTR)szTemp); 
	if (nWinNum < 2) {
		AfxMessageBox(_T("수평창 갯수는 2개 이상이어야 합니다.")); 
		return;
	}

	pEdit = (CEdit*)GetDlgItem(IDC_CWE_VWIN_NUM);
	if (!pEdit)
		return;
	
	pEdit->GetWindowText(szTemp);
	nWinNum = _ttoi((LPCTSTR)szTemp); 
	if (nWinNum < 2) {
		AfxMessageBox(_T("수직창 갯수는 2개 이상이어야 합니다.")); 
		return;
	}
		
	CDialog::OnOK();

	
	RegWrite();
}

void CpCurtainWallDlg::OnCweHelp() 
{

}

void CpCurtainWallDlg::OnWinOption(UINT nID)
{
	m_nType=nID-IDC_CWE_TYPEA;
	InitType();
}

void CpCurtainWallDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


void CpCurtainWallDlg::OnButtonHorWinColor()
{
	// TODO: Add your control notification handler code here
	int color = m_nHorWinColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nHorWinColor = color;
	SetColor(m_cbLayer,m_bcHorWinColor,m_nHorWinColor);	
}

void CpCurtainWallDlg::OnButtonFrameColor()
{
	int color = m_nFrameColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nFrameColor = color;
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);	
}

void CpCurtainWallDlg::OnButtonVerWinColor()
{
	int color = m_nVerWinColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nVerWinColor = color;
	SetColor(m_cbLayer,m_bcVerWinColor,m_nVerWinColor);	
}

void CpCurtainWallDlg::OnButtonCenterColor()
{
	int color = m_nCenterColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nCenterColor = color;
	SetColor(m_cbLayer,m_bcCenterColor,m_nCenterColor);	

}
LRESULT CpCurtainWallDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_CWE_LAYER) {
		m_szLayer = m_cbLayer.GetName();

		if(m_nHorWinColor==256){
			m_bcHorWinColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcHorWinColor.SetWindowText(_T("ByLayer"));
		}	
		
		if(m_nFrameColor==256){
			m_bcFrameColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcFrameColor.SetWindowText(_T("ByLayer"));
		}

		if(m_nVerWinColor==256){
			m_bcVerWinColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcVerWinColor.SetWindowText(_T("ByLayer"));
		}		
	
		if(m_nCenterColor==256){
			m_bcCenterColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcCenterColor.SetWindowText(_T("ByLayer"));
		}		

	}

	return 1L;
}