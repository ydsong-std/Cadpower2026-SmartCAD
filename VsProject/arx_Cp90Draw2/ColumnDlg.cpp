// ColumnDlg.cpp : implementation file
//

#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // modified by lado
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"


#include "ColumnCFG.h"
#include "ColumnDlg.h"
#include "ColumnSetDlg.h"
#include "ColumnLayerDlg.h"
#include "ColumnTypeDlg.h"
//#include "GetAppPath.h"


/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CColumnCFG* m_pColumnCFG;

/////////////////////////////////////////////////////////////////////////////
// CColumnDlg dialog


CColumnDlg::CColumnDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CColumnDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColumnDlg)
	m_nHorSize = m_pColumnCFG->getHorSize();
	m_nHorPos = m_pColumnCFG->getHorPos();
	m_nVerSize = m_pColumnCFG->getVerSize();
	m_nVerPos = m_pColumnCFG->getVerPos();
	m_bFinChk = m_pColumnCFG->isFinish();
	m_nFinThk = m_pColumnCFG->getFinish();
	m_bHatchChk = m_pColumnCFG->isHatch();
	m_nHatchThk = m_pColumnCFG->getHatch();
	m_bColRotateChk = m_pColumnCFG->isColRotate();
	m_nColRotateAng = m_pColumnCFG->getColRotate();
	m_bStlRotateChk = m_pColumnCFG->isStlRotate();
	m_nStlRotateAng = m_pColumnCFG->getStlRotate();
	m_bAutoBreak = m_pColumnCFG->isAutoBreak();
	m_nMethod = m_pColumnCFG->getMethod();
	//}}AFX_DATA_INIT
	m_nColType = m_pColumnCFG->getType();
}


void CColumnDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColumnDlg)
	DDX_Control(pDX, IDC_COLUMN_STLSIZE_LIST, m_StlList);
	DDX_Text(pDX, IDC_COLUMN_HORSIZE, m_nHorSize);
	DDX_Text(pDX, IDC_COLUMN_HORPOS, m_nHorPos);
	DDX_Text(pDX, IDC_COLUMN_VERSIZE, m_nVerSize);
	DDX_Text(pDX, IDC_COLUMN_VERPOS, m_nVerPos);
	DDX_Check(pDX, IDC_COLUMN_FINCHK, m_bFinChk);
	DDX_Text(pDX, IDC_COLUMN_FINTHK, m_nFinThk);
	DDX_Check(pDX, IDC_COLUMN_HATCHCHK, m_bHatchChk);
	DDX_Text(pDX, IDC_COLUMN_HATCHTHK, m_nHatchThk);
	DDX_Check(pDX, IDC_COLUMN_COLROT_CHK, m_bColRotateChk);
	DDX_Text(pDX, IDC_COLUMN_COLROT_ANG, m_nColRotateAng);
	DDX_Check(pDX, IDC_COLUMN_STLROT_CHK, m_bStlRotateChk);
	DDX_Text(pDX, IDC_COLUMN_STLROT_ANG, m_nStlRotateAng);
	DDX_Check(pDX, IDC_COLUMN_AUTOTRIM, m_bAutoBreak);
	DDX_Radio(pDX, IDC_COLUMN_METHOD1, m_nMethod);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColumnDlg, CDialog)
	//{{AFX_MSG_MAP(CColumnDlg)
	ON_BN_CLICKED(IDC_COLUMN_TYPE, OnColumnType)
	ON_BN_CLICKED(IDC_COLUMN_DETAIL, OnColumnDetail)
	ON_BN_CLICKED(IDC_COLUMN_LAYER, OnColumnLayer)
	ON_BN_CLICKED(IDC_COLUMN_UNDO, OnColumnUndo)
	ON_BN_CLICKED(IDC_COLUMN_HELP, OnColumnHelp)
	ON_EN_CHANGE(IDC_COLUMN_HORSIZE, OnChangeColumnHorsize)
	ON_EN_CHANGE(IDC_COLUMN_VERSIZE, OnChangeColumnVersize)
	ON_EN_CHANGE(IDC_COLUMN_HORPOS, OnChangeColumnHorpos)
	ON_EN_CHANGE(IDC_COLUMN_VERPOS, OnChangeColumnVerpos)
	ON_CBN_SELCHANGE(IDC_COLUMN_STLSIZE_LIST, OnSelchangeColumnStlsizeList)
	ON_BN_CLICKED(IDC_COLUMN_FINCHK, OnColumnFinchk)
	ON_EN_CHANGE(IDC_COLUMN_FINTHK, OnChangeColumnFinthk)
	ON_BN_CLICKED(IDC_COLUMN_HATCHCHK, OnColumnHatchchk)
	ON_EN_CHANGE(IDC_COLUMN_HATCHTHK, OnChangeColumnHatchthk)
	ON_BN_CLICKED(IDC_COLUMN_COLROT_CHK, OnColumnColrotChk)
	ON_EN_CHANGE(IDC_COLUMN_COLROT_ANG, OnChangeColumnColrotAng)
	ON_BN_CLICKED(IDC_COLUMN_STLROT_CHK, OnColumnStlrotChk)
	ON_EN_CHANGE(IDC_COLUMN_STLROT_ANG, OnChangeColumnStlrotAng)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColumnDlg message handlers

BOOL CColumnDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	UpdateData(FALSE);

	m_preview.Attach(IDC_COLUMN_TYPE, this);
	SetPreview();

	if (!InitType())
		return FALSE;

	if (!InitStlList())
		return FALSE;

	if (!InitFinish())
		return FALSE;

	if (!InitHatch())
		return FALSE;

	if (!InitColRotate())
		return FALSE;

	if (!InitStlRotate())
		return FALSE;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CColumnDlg::InitType()
{
	CEdit* pHorSize = (CEdit*)GetDlgItem(IDC_COLUMN_HORSIZE);
	if (!pHorSize)
		return FALSE;

	CEdit* pVerSize = (CEdit*)GetDlgItem(IDC_COLUMN_VERSIZE);
	if (!pVerSize)
		return FALSE;
	
	CEdit* pHorPos = (CEdit*)GetDlgItem(IDC_COLUMN_HORPOS);
	if (!pHorPos)
		return FALSE;
	
	CEdit* pVerPos = (CEdit*)GetDlgItem(IDC_COLUMN_VERPOS);
	if (!pVerPos)
		return FALSE;
	
	CComboBox* pStlList = (CComboBox*)GetDlgItem(IDC_COLUMN_STLSIZE_LIST);
	if (!pStlList)
		return FALSE;

	switch(m_pColumnCFG->getType()) {
	// 사각기둥
	case CColumnCFG::kColumnType1:
		pHorSize->EnableWindow();
		pVerSize->EnableWindow();
		pHorPos->EnableWindow();
		pVerPos->EnableWindow();
		pStlList->ShowWindow(SW_HIDE);
		//m_StlList.EnableWindow(FALSE);
		break;
	// 사각기둥 + 철골 
	case CColumnCFG::kColumnType2:
		pHorSize->EnableWindow();
		pVerSize->EnableWindow();
		pHorPos->EnableWindow();
		pVerPos->EnableWindow();
		pStlList->ShowWindow(SW_SHOW);
		//m_StlList.EnableWindow();
		break;
	// 원기둥
	case CColumnCFG::kColumnType3:
		pHorSize->EnableWindow();
		pVerSize->EnableWindow(FALSE);
		pHorPos->EnableWindow();
		pVerPos->EnableWindow();
		pStlList->ShowWindow(SW_HIDE);
		//m_StlList.EnableWindow(FALSE);
		break;
	// 원기둥 + 철골
	case CColumnCFG::kColumnType4:
		pHorSize->EnableWindow();
		pVerSize->EnableWindow(FALSE);
		pHorPos->EnableWindow();
		pVerPos->EnableWindow();
		pStlList->ShowWindow(SW_SHOW);
		//m_StlList.EnableWindow();
		break;
	// 철골
	case CColumnCFG::kColumnType5:
		pHorSize->EnableWindow(FALSE);
		pVerSize->EnableWindow(FALSE);
		pHorPos->EnableWindow();
		pVerPos->EnableWindow();
		pStlList->ShowWindow(SW_SHOW);
		//m_StlList.EnableWindow();
		break;
	}

	return TRUE;
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
BOOL CColumnDlg::InitStlList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Steel.Dat"), acpxDataLocation(8)); // modified by lado  

	CFileFind filder;
	if (!filder.FindFile(szDatFile, 0))
	{
		//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
		FILE *fp = NULL;
		if (fp = _tfopen(szDatFile, _T("w")))
		{
			fprintf(fp, COD_DATA_FILE_HEADER);
			fprintf(fp, "300,150,6.5,9\n");
			fprintf(fp, "300,300,10,15\n");
			fprintf(fp, "300,305,15,15\n");
			fprintf(fp, "340,250,9,14\n"); 
			fprintf(fp, "344,348,10,16\n");
			fprintf(fp, "346,174,6,9\n");
			fprintf(fp, "350,175,7,11\n");
			fprintf(fp, "350,350,12,19\n");
			fprintf(fp, "388,402,15,15\n");
			fprintf(fp, "390,300,10,16\n");
			fprintf(fp, "394,398,11,18\n");
			fprintf(fp, "396,199,7,11\n");
			fprintf(fp, "400,200,8,13\n");
			fprintf(fp, "400,400,13,21\n");
			fprintf(fp, "400,408,21,21\n");
			fprintf(fp, "414,405,18,28\n");
			fprintf(fp, "428,407,20,35\n");
			fprintf(fp, "440,300,11,18\n");
			fprintf(fp, "446,199,8,12\n");
			fprintf(fp, "450,200,9,14\n");
			fprintf(fp, "458,417,30,50\n");
			fprintf(fp, "482,300,11,15\n");
			fprintf(fp, "488,300,11,18\n");
			fprintf(fp, "496,199,9,14\n");
			fprintf(fp, "498,432,45,70\n");
			fprintf(fp, "500,200,10,16\n");
			fprintf(fp, "506,201,11,19\n");
			fprintf(fp, "582,300,12,17\n");
			fprintf(fp, "588,300,12,20\n");
			fprintf(fp, "594,302,14,23\n");
			fprintf(fp, "596,199,10,15\n");
			fprintf(fp, "600,200,11,17\n");
			fprintf(fp, "606,201,12,20\n");
			fprintf(fp, "692,300,13,20\n");
			fprintf(fp, "700,300,13,24\n");
			fprintf(fp, "792,300,14,22\n");
			fprintf(fp, "800,300,14,26\n");
			fprintf(fp, "890,299,15,23\n");
			fprintf(fp, "900,300,16,28\n");
			fprintf(fp, "912,302,18,34\n");
			fclose(fp);
		} 
		else
			AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);
		//TRY 
		//{
		//	CFile file(szDatFile, CFile::modeCreate | CFile::modeWrite);
		//	CArchive ar(&file, CArchive::store);
		//	CString info(_T("//CADPOWER v9.0 Steel Data File.\n"));
		//	ar.WriteString(info);	//etc information recording
		//	// Data List
		//	// Format : Height, Width, Web, Flange
		//	info.Format(_T("300,150,6.5,9\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("300,300,10,15\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("300,305,15,15\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("340,250,9,14\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("344,348,10,16\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("346,174,6,9\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("350,175,7,11\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("350,350,12,19\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("388,402,15,15\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("390,300,10,16\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("394,398,11,18\n")); 
		//	ar.WriteString(info); 
		//	info.Format(_T("396,199,7,11\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("400,200,8,13\n")); 
		//	ar.WriteString(info);
		//	info.Format(_T("400,400,13,21\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("400,408,21,21\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("414,405,18,28\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("428,407,20,35\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("440,300,11,18\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("446,199,8,12\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("450,200,9,14\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("458,417,30,50\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("482,300,11,15\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("488,300,11,18\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("496,199,9,14\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("498,432,45,70\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("500,200,10,16\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("506,201,11,19\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("582,300,12,17\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("588,300,12,20\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("594,302,14,23\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("596,199,10,15\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("600,200,11,17\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("606,201,12,20\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("692,300,13,20\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("700,300,13,24\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("792,300,14,22\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("800,300,14,26\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("890,299,15,23\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("900,300,16,28\n"));
		//	ar.WriteString(info);
		//	info.Format(_T("912,302,18,34\n"));
		//	ar.WriteString(info);
		//	ar.Close();
		//	file.Close();
		//}
		//CATCH (CFileException, e)
		//{
		//	CString msg;
		//	msg.Format(_T("철골 데이타 파일 생성 오류\n%s"), e->m_cause);
		//	AfxMessageBox(msg, MB_ICONSTOP);		
		//	return FALSE;
		//}
		//END_CATCH
	}
	if (m_pColumnCFG->getType() == CColumnCFG::kColumnType2 ||
		m_pColumnCFG->getType() == CColumnCFG::kColumnType4 ||
		m_pColumnCFG->getType() == CColumnCFG::kColumnType5) 
	{
		SetSteelList(szDatFile);
	}
	return TRUE;
}

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CColumnDlg::SetSteelList(CString szDatFile)
{
	FILE *fp = NULL;
	if (fp = _tfopen(szDatFile, _T("rt")))
	{
		m_StlList.ResetContent(4, DT_LEFT, FALSE, EDGE);
		int i=0;
		while (TRUE) 
		{
			if (feof(fp))	break;

			char BUF[80] = {0};			
			fgets(BUF, 80, fp);

			if (strlen(BUF)<1)	break;
			if (strncmp(BUF, "//", 2)==0)	continue;	// 헤더 처리를 주석처리로 수정..	

			CString szHeight, szWidth, szWeb, szFlange;
			DataParsing(BUF, szHeight, szWidth, szWeb, szFlange);
				
			if (i == m_pColumnCFG->getListPos()) 
			{
				int nStlHeight = (int)_ttoi((LPCTSTR)szHeight);
				m_pColumnCFG->setStlHeight(nStlHeight);
				int nStlWidth = (int)_ttoi((LPCTSTR)szWidth);
				m_pColumnCFG->setStlWidth(nStlWidth);
				m_pColumnCFG->setStlWeb(_tstof((LPCTSTR)szWeb)); //-- by iknow... 2003.08.22 --// 웨브와 플렌지를 double 형으로 교체
				m_pColumnCFG->setStlFlange(_tstof((LPCTSTR)szFlange));
			}
			m_StlList.AddItem(szHeight, 0, i);
			m_StlList.AddItem(szWidth, 1, i);
			m_StlList.AddItem(szWeb, 2, i);
			m_StlList.AddItem(szFlange, 3, i);
			i++;
		}
		m_StlList.SetCurSel(m_pColumnCFG->getListPos());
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
	//	if (info.Compare(_T("//CADPOWER v9.0 Steel Data File."))) 
	//	{
	//		ar.Close();
	//		file.Close();
	//		return;
	//	}		
	//	CString szHeight, szWidth, szWeb, szFlange;		
	//	m_StlList.ResetContent(4, DT_LEFT, FALSE, EDGE);
	//	while(ar.ReadString(info)) 
	//	{
	//		DataParsing(info, szHeight, szWidth, szWeb, szFlange);
	//		if (i == m_pColumnCFG->getListPos()) 
	//		{
	//			int nStlHeight = (int)_ttoi((LPCTSTR)szHeight);
	//			m_pColumnCFG->setStlHeight(nStlHeight);
	//			int nStlWidth = (int)_ttoi((LPCTSTR)szWidth);
	//			m_pColumnCFG->setStlWidth(nStlWidth);
	//			m_pColumnCFG->setStlWeb(_tstof((LPCTSTR)szWeb)); //-- by iknow... 2003.08.22 --// 웨브와 플렌지를 double 형으로 교체
	//			m_pColumnCFG->setStlFlange(_tstof((LPCTSTR)szFlange));
	//		}
	//		m_StlList.AddItem(szHeight, 0, i);
	//		m_StlList.AddItem(szWidth, 1, i);
	//		m_StlList.AddItem(szWeb, 2, i);
	//		m_StlList.AddItem(szFlange, 3, i);
	//		i++;
	//	}
	//	m_StlList.SetCurSel(m_pColumnCFG->getListPos());
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("철골 데이타 파일 읽기 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);			
	//	return;
	//}
	//END_CATCH
}

//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CColumnDlg::DataParsing(CString info, CString& szHeight, CString& szWidth, CString& szWeb, CString& szFlange)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[132];

	_stprintf(szTemp, _T("%s"), (LPCTSTR)info);

	szHeight.Format(_T("%s    "), _tcstok(szTemp, szComma));
	szWidth.Format(_T("%s    "), _tcstok(NULL, szComma));
	szWeb.Format(_T("%s    "), _tcstok(NULL, szComma));
	szFlange.Format(_T("%s    "), _tcstok(NULL, szComma));
}

BOOL CColumnDlg::InitFinish()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_FINTHK);
	if (!pEdit)
		return FALSE;
	pEdit->EnableWindow(m_bFinChk);

	return TRUE;
}

BOOL CColumnDlg::InitHatch()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_HATCHTHK);
	if (!pEdit)
		return FALSE;
	pEdit->EnableWindow(m_bHatchChk);

	return TRUE;
}

BOOL CColumnDlg::InitColRotate()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_COLROT_ANG);
	if (!pEdit)
		return FALSE;
	pEdit->EnableWindow(m_bColRotateChk);

	return TRUE;
}

BOOL CColumnDlg::InitStlRotate()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_STLROT_ANG);
	if (!pEdit)
		return FALSE;
	pEdit->EnableWindow(m_bStlRotateChk);

	return TRUE;
}

void CColumnDlg::OnColumnType() 
{
	CRect rect;
	GetDlgItem(IDC_COLUMN_TYPE)->GetWindowRect(&rect);

	CColumnTypeDlg dlg(rect);
	dlg.m_type = m_pColumnCFG->getType();

	if (dlg.DoModal() == IDOK) {
		m_pColumnCFG->setType(dlg.m_type);
		SetPreview();

		InitType();

		CString szDatFile;
		//szDatFile.Format("%s\\Info\\Cp9Steel.Dat", acpxDataLocation());
		szDatFile.Format(_T("%s\\Cp9Steel.Dat"), acpxDataLocation(8)); // modified by lado 
		
		SetSteelList(szDatFile);
	}
}

void CColumnDlg::OnColumnDetail() 
{
	CColumnSetDlg dlg;	
	if (dlg.DoModal() == IDOK) {
		m_StlList.SetCurSel(m_pColumnCFG->getListPos());
		InitStlList();		//-- by iknow... 2003.06.10 --// 추가나 삭제후 목록 갱신.
	}
}

void CColumnDlg::OnColumnLayer() 
{
	CColumnLayerDlg dlg;	
	dlg.DoModal();	
}

void CColumnDlg::OnColumnUndo() 
{
	// TODO: Add your control notification handler code here
	
}

void CColumnDlg::OnColumnHelp() 
{
	// TODO: Add your control notification handler code here
	
}

void CColumnDlg::OnChangeColumnHorsize() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_HORSIZE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nHorSize = (int)_ttoi((LPCTSTR)szTemp); 
	m_pColumnCFG->setHorSize(nHorSize);
}

void CColumnDlg::OnChangeColumnVersize() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_VERSIZE);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nVerSize = (int)_ttoi((LPCTSTR)szTemp); 
	m_pColumnCFG->setVerSize(nVerSize);
}

void CColumnDlg::OnChangeColumnHorpos() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_HORPOS);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nHorPos = (int)_ttoi((LPCTSTR)szTemp); 
	m_pColumnCFG->setHorPos(nHorPos);
}

void CColumnDlg::OnChangeColumnVerpos() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_VERPOS);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nVerPos = (int)_ttoi((LPCTSTR)szTemp); 
	m_pColumnCFG->setVerPos(nVerPos);
}

void CColumnDlg::OnSelchangeColumnStlsizeList() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_StlList.GetCurSel();

	m_pColumnCFG->setListPos(nPos);

	CString szHeight, szWidth, szWeb, szFlange;

	if (m_StlList.GetLBText(m_pColumnCFG->getListPos(), szHeight, 0) == CB_ERR)
		return;
	m_pColumnCFG->setStlHeight((int)_ttoi((LPCTSTR)szHeight)); 

	if (m_StlList.GetLBText(m_pColumnCFG->getListPos(), szWidth, 1) == CB_ERR)
		return;
	m_pColumnCFG->setStlWidth((int)_ttoi((LPCTSTR)szWidth)); 

//-- by iknow... 2003.08.22 --//	웨브와 플렌지를 double 형으로 교체
	if (m_StlList.GetLBText(m_pColumnCFG->getListPos(), szWeb, 2) == CB_ERR)		
		return;
	m_pColumnCFG->setStlWeb(_tstof((LPCTSTR)szWeb));

	if (m_StlList.GetLBText(m_pColumnCFG->getListPos(), szFlange, 3) == CB_ERR)		
		return;
	m_pColumnCFG->setStlFlange(_tstof((LPCTSTR)szFlange));
//	if (m_StlList.GetLBText(m_pColumnCFG->getListPos(), szWeb, 2) == CB_ERR)
//		return;
//	m_pColumnCFG->setStlWeb((int)atoi((LPCTSTR)szWeb));
//
//	if (m_StlList.GetLBText(m_pColumnCFG->getListPos(), szFlange, 3) == CB_ERR)
//		return;
//	m_pColumnCFG->setStlFlange((int)atoi((LPCTSTR)szFlange));

}

void CColumnDlg::OnColumnFinchk() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	InitFinish();
}

void CColumnDlg::OnChangeColumnFinthk() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_FINTHK);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nFinThk = (int)_ttoi((LPCTSTR)szTemp); 
	m_pColumnCFG->setFinish(nFinThk);
}

void CColumnDlg::OnColumnHatchchk() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	InitHatch();
}

void CColumnDlg::OnChangeColumnHatchthk() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_HATCHTHK);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nHatchThk = (int)_ttoi((LPCTSTR)szTemp); 
	m_pColumnCFG->setHatch(nHatchThk);
}

void CColumnDlg::OnColumnColrotChk() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	InitColRotate();
}

void CColumnDlg::OnChangeColumnColrotAng() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_COLROT_ANG);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nColRotate = (int)_ttoi((LPCTSTR)szTemp);
	m_pColumnCFG->setColRotate(nColRotate);
}

void CColumnDlg::OnColumnStlrotChk() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	InitStlRotate();
}

void CColumnDlg::OnChangeColumnStlrotAng() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_COLUMN_STLROT_ANG);
	if (!pEdit || !pEdit->GetModify())
		return;
	CString szTemp;
	pEdit->GetWindowText(szTemp);

	int nStlRotate = (int)_ttoi((LPCTSTR)szTemp); 
	m_pColumnCFG->setStlRotate(nStlRotate);	
}

void CColumnDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pColumnCFG->setHorSize(m_nHorSize);
	m_pColumnCFG->setVerSize(m_nVerSize);
	m_pColumnCFG->setHorPos(m_nHorPos);
	m_pColumnCFG->setVerPos(m_nVerPos);
	m_pColumnCFG->isSetFinish(m_bFinChk);
	m_pColumnCFG->setFinish(m_nFinThk);
	m_pColumnCFG->isSetHatch(m_bHatchChk);
	m_pColumnCFG->setHatch(m_nHatchThk);
	m_pColumnCFG->isSetColRotate(m_bColRotateChk);
	m_pColumnCFG->setColRotate(m_nColRotateAng);
	m_pColumnCFG->isSetStlRotate(m_bStlRotateChk);
	m_pColumnCFG->setStlRotate(m_nStlRotateAng);
	m_pColumnCFG->isSetAutoBreak(m_bAutoBreak);
	m_pColumnCFG->setMethod(m_nMethod);

	CDialog::OnOK();
}

void CColumnDlg::SetPreview()
{
	int rID[5] = {IDB_COLUMN_TYPE_RS, IDB_COLUMN_TYPE_RHS, IDB_COLUMN_TYPE_CS, IDB_COLUMN_TYPE_CHS, IDB_COLUMN_TYPE_HS };

	m_preview.LoadBitmap(rID[m_pColumnCFG->getType()], false);
}
