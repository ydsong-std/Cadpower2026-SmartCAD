// WallDrawDlg.cpp : implementation file
//

#include "stdafx.h"
#include "aced.h" // added by lado
//#include "rxLib.h"
//#include "GetAppPath.h"

#include "WallCommonHeader.h"
#include "WallDrawCFG.h"
#include "WallDrawDlg.h"
#include "WallDrawLayerDlg.h"
#include "WallDrawSettingDlg.h"

#include "rxmfcapi.h" // added by lado


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

//static HWND hWndACAD = NULL;
//CWallDrawDlg* m_pWallDrawDlg = NULL;
extern CWallDrawCFG* m_pWallDrawCFG;
//Adesk::Boolean m_bCreateWallDrawDlg = Adesk::kFalse;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

//BOOL InitWallCFG();


/////////////////////////////////////////////////////////////////////////////
// CWallDrawDlg dialog

CWallDrawDlg::CWallDrawDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWallDrawDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWallDrawDlg)
	//}}AFX_DATA_INIT
}


void CWallDrawDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallDrawDlg)
	DDX_Control(pDX, IDC_WALL_IMAGE1, m_WallType);
	DDX_Control(pDX, IDC_WALL_CENLOC_VALUE, m_CenLocValue);
	DDX_Control(pDX, IDC_WALL_BOT_FINISH, m_BotFin);
	DDX_Control(pDX, IDC_WALL_TOP_FINISH, m_TopFin);
	DDX_Control(pDX, IDC_WALL_LIST, m_WallList);
	//}}AFX_DATA_MAP
}

//#ifndef WM_ACAD_MFC_BASE
//#define WM_ACAD_MFC_BASE        (1000)
//#endif

//#ifndef WM_ACAD_KEEPFOCUS
//#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
//#endif

BEGIN_MESSAGE_MAP(CWallDrawDlg, CDialog)
	//{{AFX_MSG_MAP(CWallDrawDlg)
	ON_BN_CLICKED(IDC_WALL_SETTING, OnWallSetting)
	ON_BN_CLICKED(IDC_WALL_LAYER, OnWallLayer)
	ON_BN_CLICKED(IDC_WALL_UNDO, OnWallUndo)
	ON_BN_CLICKED(IDC_WALL_HELP, OnWallHelp)
	ON_CBN_SELCHANGE(IDC_WALL_CENLOC, OnSelchangeWallCenloc)
	ON_CBN_SELCHANGE(IDC_WALL_DRAW_METHOD, OnSelchangeWallDrawMethod)
	ON_BN_CLICKED(IDC_WALL_AUTOBREAK, OnWallAutobreak)
	ON_BN_CLICKED(IDC_WALL_MESSAGE_ONOFF, OnWallMessageOnoff)
	ON_CBN_SELCHANGE(IDC_WALL_LIST, OnSelchangeWallList)
	ON_CBN_SELCHANGE(IDC_WALL_TOP_FINISH, OnSelchangeWallTopFinish)
	ON_CBN_SELCHANGE(IDC_WALL_BOT_FINISH, OnSelchangeWallBotFinish)
	ON_CBN_SELCHANGE(IDC_WALL_CENLOC_VALUE, OnSelchangeWallCenlocValue)
	//}}AFX_MSG_MAP
	//ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallDrawDlg message handlers

void CWallDrawDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
	
	CString str;
	int index;
/*
	CWnd *pWnd = GetFocus()->GetParent(); // 대체 이게 뭐하는 짓이지...?
//	if (GetFocus() == GetDlgItem(IDOK)) AfxMessageBox("Indeed!!");
	if (pWnd == GetDlgItem(IDC_WALL_TOP_FINISH)) {
		m_TopFin.GetWindowText(str);
		if (CheckString(str)) {
			index = m_TopFin.FindStringExact(-1, str);
			if (index == CB_ERR) {
				index = m_TopFin.AddString(str);
				m_pWallDrawCFG->m_TopFinList.AddTail(str);
				if (index != CB_ERR) m_TopFin.SetCurSel(index);
				
				int nTopFin = atoi((LPCTSTR)str);
				m_pWallDrawCFG->setTopFin(nTopFin);
			} else m_TopFin.SetCurSel(index);
		}
		return;
	}
	else if (pWnd == GetDlgItem(IDC_WALL_BOT_FINISH)) {
		m_BotFin.GetWindowText(str);
		if (CheckString(str)) {
			index = m_BotFin.FindStringExact(-1, str);
			if (index == CB_ERR) {
				index = m_BotFin.AddString(str);
				m_pWallDrawCFG->m_BotFinList.AddTail(str);
				if (index != CB_ERR) m_BotFin.SetCurSel(index);

				int nBotFin = atoi((LPCTSTR)str);
				m_pWallDrawCFG->setBotFin(nBotFin);
			} else m_BotFin.SetCurSel(index);
		}
		return;
	}
	else if (pWnd == GetDlgItem(IDC_WALL_CENLOC_VALUE)) {
		m_CenLocValue.GetWindowText(str);
		if (CheckString(str)) {
			index = m_CenLocValue.FindStringExact(-1, str);
			if (index == CB_ERR) {
				index = m_CenLocValue.AddString(str);
				m_pWallDrawCFG->m_CenLocList.AddTail(str);
				if (index != CB_ERR) m_CenLocValue.SetCurSel(index);

				int nCenLoc = atoi((LPCTSTR)str);
				m_pWallDrawCFG->setCenLocValue(nCenLoc);
			} else m_CenLocValue.SetCurSel(index);
		}
		return;
	}
*/ // blocked by lado - 이게 뭐하는 짓인지 알아내면 풀어주든지...

	m_TopFin.GetWindowText(str);
	if (CheckString(str)) {
		if (m_TopFin.FindStringExact(-1, str) == CB_ERR) {
			//m_TopFin.AddString(str);
			// begin-lado
			index = m_TopFin.AddString(str);
			m_pWallDrawCFG->m_TopFinList.AddTail(str);
			if (index != CB_ERR) m_TopFin.SetCurSel(index);
			// end-lado - modified by lado - 2002/03/19

			int nTopFin = _ttoi((LPCTSTR)str);   
			m_pWallDrawCFG->setTopFin(nTopFin);
		}
		else {
			int nPos = m_TopFin.GetCurSel();
			if (nPos != CB_ERR) {
				m_pWallDrawCFG->setTopFinPos(nPos);

				CString szTemp;
				m_TopFin.GetLBText(nPos, szTemp);
				int nThk = _ttoi((LPCTSTR)szTemp);   
				m_pWallDrawCFG->setTopFin(nThk);
			}
		}
	}

	m_BotFin.GetWindowText(str);
	if (CheckString(str)) {
		if (m_BotFin.FindStringExact(-1, str) == CB_ERR) {
			//m_BotFin.AddString(str);
			// begin-lado
			index = m_BotFin.AddString(str);
			m_pWallDrawCFG->m_BotFinList.AddTail(str);
			if (index != CB_ERR) m_BotFin.SetCurSel(index);
			// end-lado - modified by lado - 2002/03/19

			int nBotFin = _ttoi((LPCTSTR)str);   
			m_pWallDrawCFG->setBotFin(nBotFin);
		}
		else {
			int nPos = m_BotFin.GetCurSel();
			if (nPos != CB_ERR) {
				m_pWallDrawCFG->setBotFinPos(nPos);

				CString szTemp;
				m_BotFin.GetLBText(nPos, szTemp);
				int nThk = _ttoi((LPCTSTR)szTemp);   
				m_pWallDrawCFG->setBotFin(nThk);
			}
		}
	}

	m_CenLocValue.GetWindowText(str);
	if (CheckString(str)) {
		if (m_CenLocValue.FindStringExact(-1, str) == CB_ERR) {
			//m_CenLocValue.AddString(str);
			// begin-lado
			index = m_CenLocValue.AddString(str);
			m_pWallDrawCFG->m_CenLocList.AddTail(str);
			if (index != CB_ERR) m_CenLocValue.SetCurSel(index);
			// end-lado - modified by lado - 2002/03/19
		
			// begin-lado - 왜 여기만 이게 빠져 있었을까...
			int nCenLocValue = _ttoi((LPCTSTR)str);   
			m_pWallDrawCFG->setCenLocValue(nCenLocValue);
			// end-lado - added by lado - 2002/03/19
		}
		else {
			int nPos = m_CenLocValue.GetCurSel();
			if (nPos != CB_ERR) {
				m_pWallDrawCFG->setCenLocPos(nPos);

				CString szTemp;
				m_CenLocValue.GetLBText(nPos, szTemp);
				int nThk = _ttoi((LPCTSTR)szTemp);   
				m_pWallDrawCFG->setCenLocValue(nThk);
			}
		}
	}

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_CENLOC);
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) 
		m_pWallDrawCFG->setCenLocPos(nPos);

	// 외부 마감 데이타를 저장
	//SaveOutFinList();

	// 내부 마감 데이타를 저장
	//SaveInFinList();
	
	CDialog::OnOK();
}

void CWallDrawDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	//OnClose();
	
	CDialog::OnCancel();
}

BOOL CWallDrawDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here	
	CRect rect, rect1;
	acedGetAcadDwgView()->GetWindowRect(rect);
	GetWindowRect(rect1);
	MoveWindow(rect.left, rect.top, rect1.Width(), rect1.Height());

	m_WallList.ResetContent(5, DT_LEFT, FALSE, EDGE);
	//m_WallType.SubclassDlgItem(IDC_WALL_IMAGE1, this);	

	// 벽체 유형 리스트를 초기화한다.
	if (!InitWallList())
		return FALSE;

	// 벽체 유형 이미지를 초기화한다.
	if (!InitWallType())
		return FALSE;

	// 마감선 두께를 초기화한다.
	if (!InitFinishWidth())
		return FALSE;

	// 중심선 위치를 초기화한다.
	if (!InitCenterLoc())
		return FALSE;

	// 그리기 방법을 초기화한다.
	if (!InitDrawMethod())
		return FALSE;

	// 옵션을 초기화한다.
	if (!InitOption())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

// 벽체 유형 이미지를 초기화한다.
BOOL CWallDrawDlg::InitWallType()
{
	/*CButton* pButton = (CButton*)GetDlgItem(IDC_WALL_IMAGE1);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;*/

	CString szOutThk, szSpcThk, szInThk;

	int nPos = m_WallList.GetCurSel();
	m_WallList.GetLBText(nPos, szOutThk, 2);
	m_WallList.GetLBText(nPos, szSpcThk, 3);
	m_WallList.GetLBText(nPos, szInThk, 4);

	int nOutThk = _ttoi((LPCTSTR)szOutThk);  
	int nSpcThk = _ttoi((LPCTSTR)szSpcThk);  
	int nInThk = _ttoi((LPCTSTR)szInThk);  

	m_pWallDrawCFG->setOutThk(nOutThk);
	m_pWallDrawCFG->setSpcThk(nSpcThk);
	m_pWallDrawCFG->setInThk(nInThk);

	if (nOutThk > 0 && nSpcThk > 0 && nInThk > 0)
		m_WallType.LoadBitmap(IDB_WALL_TYPE2, false);
	else
		m_WallType.LoadBitmap(IDB_WALL_TYPE1, false);

	/*if (nSpcThk == 0 && nInThk == 0) {
		//m_WallType.SetBitmap(IDB_WALL_TYPE1, width, height);
		m_WallType.LoadBitmap(IDB_WALL_TYPE1, false);
	}
	else {
		//m_WallType.SetBitmap(IDB_WALL_TYPE2, width, height);
		m_WallType.LoadBitmap(IDB_WALL_TYPE2, false);
	}*/

	return TRUE;
}

// 벽체 유형 리스트를 초기화한다.
//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
BOOL CWallDrawDlg::InitWallList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Wall.Dat"), acpxDataLocation(8)); // modified by lado

	CFileFind filder;
	if (!filder.FindFile(szDatFile, 0)) 
	{
		//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
		FILE *fp = NULL;
		if (fp = _tfopen(szDatFile, _T("w")))
		{
			fprintf(fp, WALL_DATA_FILE_HEADER);
			fprintf(fp, "조적조   , 350, 150, 50, 150\n");
			fprintf(fp, "조적조   , 300, 125, 50, 125\n");
			fprintf(fp, "콘크리트, 250, 250, 0, 0\n");
			fprintf(fp, "콘크리트, 200, 200, 0, 0\n");
			fprintf(fp, "콘크리트, 180, 180, 0, 0\n");
			fprintf(fp, "콘크리트, 150, 150, 0, 0\n");
			fprintf(fp, "콘크리트, 120, 120, 0, 0\n");
			fprintf(fp, "콘크리트, 100, 100, 0, 0\n");
			fprintf(fp, "콘크리트, 80, 80, 0, 0\n");
			fclose(fp);
		} 
		else
			AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);
		//TRY 
		//{
		//	CFile file(szDatFile, CFile::modeCreate | CFile::modeWrite);
		//	CArchive ar(&file, CArchive::store);
		//	CString info(_T("//CADPOWER v9.0 Wall Data File.\n"));  
		//	ar.WriteString(info);	//etc information recording
		//	// Data List
		//	// Format : 이름, 두께, 외벽두께, 공간벽 두께, 내벽두께
		//	info.Format(_T("조적조   , 350, 150, 50, 150\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("조적조   , 300, 125, 50, 125\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("콘크리트, 250, 250, 0, 0\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("콘크리트, 200, 200, 0, 0\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("콘크리트, 180, 180, 0, 0\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("콘크리트, 150, 150, 0, 0\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("콘크리트, 120, 120, 0, 0\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("콘크리트, 100, 100, 0, 0\n"));  
		//	ar.WriteString(info);
		//	info.Format(_T("콘크리트, 80, 80, 0, 0\n"));  
		//	ar.WriteString(info);
		//	ar.Close();
		//	file.Close();
		//}
		//CATCH (CFileException, e) 
		//{
		//	CString msg;
		//	msg.Format(_T("벽체 데이타 파일 생성 오류\n%s"), e->m_cause);  
		//	AfxMessageBox(msg, MB_ICONSTOP);			
		//	return FALSE;
		//}
		//END_CATCH
	}
	SetWallList();
	return TRUE;
}

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CWallDrawDlg::SetWallList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Wall.Dat"), acpxDataLocation(8));

	FILE *fp = NULL;
	if (fp = _tfopen(szDatFile, _T("rt")))
	{
		m_WallList.ResetContent(5, DT_LEFT, FALSE, EDGE);
		int i=0;
		while (TRUE) 
		{
			if (feof(fp))	break;

			char BUF[80] = {0};			
			fgets(BUF, 80, fp);

			if (strlen(BUF)<1)	break;
			if (strncmp(BUF, "//", 2)==0)	continue;	// 헤더 처리를 주석처리로 수정..	

			CString szName, szThk, szOutThk, szSpcThk, szInThk;
			DataParsing(BUF, szName, szThk, szOutThk,szSpcThk, szInThk);

			if (i == m_pWallDrawCFG->getWallTypePos())
			{
				int nOutThk = _ttoi(szOutThk);  
				m_pWallDrawCFG->setOutThk(nOutThk);
				int nSpcThk = _ttoi(szSpcThk);  
				m_pWallDrawCFG->setSpcThk(nSpcThk);
				int nInThk = _ttoi(szInThk);  
				m_pWallDrawCFG->setInThk(nInThk);
			}
			m_WallList.AddItem(szName, 0, i);
			szThk.Format(_T("%d"), _ttoi(szOutThk) + _ttoi(szSpcThk) + _ttoi(szInThk));  
			m_WallList.AddItem(szThk, 1, i);
			m_WallList.AddItem(szOutThk, 2, i);
			m_WallList.AddItem(szSpcThk, 3, i);
			m_WallList.AddItem(szInThk, 4, i);
			i++;
		}
		m_WallList.SetCurSel(m_pWallDrawCFG->getWallTypePos());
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
	//	if (info.Compare(_T("//CADPOWER v9.0 Wall Data File."))) 
	//	{
	//		ar.Close();
	//		file.Close();
	//		return;
	//	}		
	//	CString szName, szThk, szOutThk, szSpcThk, szInThk;
	//	m_WallList.ResetContent(5, DT_LEFT, FALSE, EDGE);
	//	while(ar.ReadString(info)) 
	//	{
	//		DataParsing(info, szName, szThk, szOutThk,szSpcThk, szInThk);
	//		if (i == m_pWallDrawCFG->getWallTypePos())
	//		{
	//			int nOutThk = _ttoi((LPCTSTR)szOutThk);  
	//			m_pWallDrawCFG->setOutThk(nOutThk);
	//			
	//			int nSpcThk = _ttoi((LPCTSTR)szSpcThk);  
	//			m_pWallDrawCFG->setSpcThk(nSpcThk);
	//			
	//			int nInThk = _ttoi((LPCTSTR)szInThk);  
	//			m_pWallDrawCFG->setInThk(nInThk);
	//		}
	//	
	//		m_WallList.AddItem(szName, 0, i);
	//		szThk.Format(_T("%d"), _ttoi((LPCTSTR)szOutThk) + _ttoi((LPCTSTR)szSpcThk) + _ttoi((LPCTSTR)szInThk));  
	//		m_WallList.AddItem(szThk, 1, i);
	//		m_WallList.AddItem(szOutThk, 2, i);
	//		m_WallList.AddItem(szSpcThk, 3, i);
	//		m_WallList.AddItem(szInThk, 4, i);
	//		i++;
	//	}
	//	m_WallList.SetCurSel(m_pWallDrawCFG->getWallTypePos());
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("벽체 데이타 파일 읽기 오류\n%s"), e->m_cause);   
	//	AfxMessageBox(msg, MB_ICONSTOP);			
	//	return;
	//}
	//END_CATCH
}

// 마감선 두께를 초기화한다.
BOOL CWallDrawDlg::InitFinishWidth()
{
	/*CString szDatFile;	

	// 외부 마감 데이타 파일이 없는 경우 새롭게 생성 
	}*/
	SetOutFinList();

	/*
	// 내부 마감 데이타 파일이 없는 경우 새롭게 생성 
	}*/
	SetInFinList();

	return TRUE;
}

void CWallDrawDlg::SetOutFinList()
{
	/*
	CString szDatFile;
	END_CATCH*/
	//int count = m_TopFinList.GetCount();
	CString item;
	POSITION Pos = m_pWallDrawCFG->m_TopFinList.GetHeadPosition();
	while (Pos) {
		item = m_pWallDrawCFG->m_TopFinList.GetNext(Pos);
		if (CheckString(item)) {
			if (m_TopFin.FindStringExact(-1, item) == CB_ERR) {
				m_TopFin.AddString(item);				
			}
		}
	}
	item.Format(_T("%d"), m_pWallDrawCFG->getTopFin());   
	int index;
	if (CheckString(item)) {
		index = m_TopFin.FindString(-1, item);
		if (index != CB_ERR)
			m_TopFin.SetCurSel(index);
		else m_TopFin.SetCurSel(0);
	}
}

void CWallDrawDlg::SetInFinList()
{
	/*CString szDatFile;
	END_CATCH*/
	CString item;
	POSITION Pos = m_pWallDrawCFG->m_BotFinList.GetHeadPosition();
	while (Pos) {
		item = m_pWallDrawCFG->m_BotFinList.GetNext(Pos);
		if (CheckString(item)) {
			if (m_BotFin.FindStringExact(-1, item) == CB_ERR) {
				m_BotFin.AddString(item);				
			}
		}
	}
	item.Format(_T("%d"), m_pWallDrawCFG->getBotFin());   
	int index;
	if (CheckString(item)) {
		index = m_BotFin.FindString(-1, item);
		if (index != CB_ERR)
			m_BotFin.SetCurSel(index);
		else m_BotFin.SetCurSel(0);
	}
}

// 중심선 위치를 초기화한다.
BOOL CWallDrawDlg::InitCenterLoc()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_CENLOC);
	if (!pCombo)
		return FALSE;
	
	int nPos = m_pWallDrawCFG->getCenLocPos();
	pCombo->SetCurSel(nPos);

	POSITION Pos = m_pWallDrawCFG->m_CenLocList.GetHeadPosition();
	while (Pos) 
		m_CenLocValue.AddString(
			(CString)m_pWallDrawCFG->m_CenLocList.GetNext(Pos));

	SetCenterLoc(nPos, FALSE);

	return TRUE;
}

void CWallDrawDlg::SetCenterLoc(int nListPos, BOOL First)
{
	CString szTemp;
	CString szThk, szOutThk, szSpcThk, szInThk;

	int nPos = m_WallList.GetCurSel();
	m_WallList.GetLBText(nPos, szThk, 1);
	m_WallList.GetLBText(nPos, szOutThk, 2);
	m_WallList.GetLBText(nPos, szSpcThk, 3);
	m_WallList.GetLBText(nPos, szInThk, 4);

	int nThk = _ttoi((LPCTSTR)szThk);  
	int nOutThk = _ttoi((LPCTSTR)szOutThk);  
	int nSpcThk = _ttoi((LPCTSTR)szSpcThk);  
	int nInThk = _ttoi((LPCTSTR)szInThk);  
	int nValue;

	switch(nListPos) {
	case kCenterWallMiddle:
		nValue = nThk / 2;
		break;
	case kCenterWallTop:
		nValue = 0;
		break;
	case kCenterWallBottom:
		nValue = nThk;		
		break;
	case kCenterUserDefine:
		m_CenLocValue.SetFocus();
		m_CenLocValue.GetWindowText(szTemp);
		nValue = _ttoi((LPCTSTR)szTemp);  
		break;
	}

	POSITION Pos;
	//if (nListPos != kCenterUserDefine) {
		szTemp.Format(_T("%d"), nValue);  
		if (CheckString(szTemp)) {
			Pos = m_pWallDrawCFG->m_CenLocList.Find(szTemp);
			if (Pos) 
				nPos = m_CenLocValue.FindStringExact(-1, szTemp);	
			else {
				m_pWallDrawCFG->m_CenLocList.AddTail(szTemp);
				nPos = m_CenLocValue.AddString(szTemp);
			}

			//초기화 작업일 때만 중심값으로 설정
			if (First || m_pWallDrawCFG->getCenLocValue() == -1) 
				m_CenLocValue.SetCurSel(nPos);
			else {
				szTemp.Format(_T("%d"), m_pWallDrawCFG->getCenLocValue());  
				if (CheckString(szTemp)) {
					nPos = m_CenLocValue.FindStringExact(-1, szTemp);
					if (nPos != CB_ERR) m_CenLocValue.SetCurSel(nPos);
				}
			}
			/*nPos = m_CenLocValue.FindStringExact(-1, szTemp);
			if (nPos == CB_ERR)
				nPos = m_CenLocValue.AddString(szTemp);
			m_CenLocValue.SetCurSel(nPos);

			m_pWallDrawCFG->setCenLocValue(nValue);*/
		}
	//}
}

// 그리기 방법을 초기화한다.
BOOL CWallDrawDlg::InitDrawMethod()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_DRAW_METHOD);
	if (!pCombo) 
		return FALSE;
	pCombo->AddString(_T("포인트 지정"));
	pCombo->AddString(_T("중심선 선택"));
	pCombo->AddString(_T("두점 지정"));
	pCombo->AddString(_T("기둥 벽체"));

	pCombo->SetCurSel(m_pWallDrawCFG->getDrawMethod());

	CButton* pAutoBreak = (CButton*)GetDlgItem(IDC_WALL_AUTOBREAK);
	if (!pAutoBreak)
		return FALSE;
	
	CButton* pMessageOnOff = (CButton*)GetDlgItem(IDC_WALL_MESSAGE_ONOFF);
	if (!pMessageOnOff)
		return FALSE;

	switch(m_pWallDrawCFG->getDrawMethod()) {
	case kPointDraw:
		pAutoBreak->EnableWindow();
		if (m_pWallDrawCFG->getAutoBreak())
			pMessageOnOff->EnableWindow();
		break;
	case kCenterSelect:
		pAutoBreak->EnableWindow(FALSE);
		pMessageOnOff->EnableWindow(FALSE);
		break;
	case kTwoPointDraw:
		pAutoBreak->EnableWindow();
		if (m_pWallDrawCFG->getAutoBreak())
			pMessageOnOff->EnableWindow();
		break;
	case kColumnWall:
		pAutoBreak->EnableWindow(FALSE);
		pMessageOnOff->EnableWindow(FALSE);
		break;
	}

	return TRUE;
}

// 옵션을 초기화한다.
BOOL CWallDrawDlg::InitOption()
{
	CButton* pAutoBreak = (CButton*)GetDlgItem(IDC_WALL_AUTOBREAK);
	if (!pAutoBreak)
		return FALSE;
	pAutoBreak->SetCheck((int)m_pWallDrawCFG->getAutoBreak());
	
	CButton* pMessageOnOff = (CButton*)GetDlgItem(IDC_WALL_MESSAGE_ONOFF);
	if (!pMessageOnOff)
		return FALSE;
	pMessageOnOff->EnableWindow(m_pWallDrawCFG->getAutoBreak());
	pMessageOnOff->SetCheck((int)m_pWallDrawCFG->getMessageOnOff());

	return TRUE;
}

// 벽체 데이터 파일을 읽어 파싱한다.
//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CWallDrawDlg::DataParsing(CString info, 
							   CString& szName, CString& szThk, 
							   CString& szOutThk, CString& szSpcThk, CString& szInThk)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[80];
	int  i = 0;
	_stprintf(szTemp, _T("%s"), (LPCTSTR)info);  
	szName.Format(_T("%-15s"), _tcstok(szTemp, szComma));  
	szThk.Format(_T("%-4s"), _tcstok(NULL, szComma));  
	szOutThk.Format(_T("%-4s"), _tcstok(NULL, szComma));  
	szSpcThk.Format(_T("%-4s"), _tcstok(NULL, szComma));  
	szInThk.Format(_T("%-4s"), _tcstok(NULL, szComma));  
}

BOOL CWallDrawDlg::CheckString(CString& str)
{
	CString s = str;
	int length = str.GetLength();

	if (!length)		
		return FALSE;
	
	int positive = str.Find(_T('+'));  
	int negative = str.Find(_T('-'));  
	
	if ((length==1) && (positive > -1 || negative > -1))
		return FALSE;

	if (negative > 0)
		return FALSE;

	switch(positive) {
	case -1:
		if (negative)
			str.Format(_T("+%s"), s);  
		return TRUE;
	case 1:
		return FALSE;
	default:
		return TRUE;
	}
}

/*
BOOL CWallDrawDlg::Create(CWnd* pParent)
{
	return CDialog::Create(CWallDrawDlg::IDD, pParent);
}
*/

/*
void CWallDrawDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	endWallDrawDlg();	
}
*/

/*
void CWallDrawDlg::OnSysCommand(UINT nID, LPARAM lParam) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnSysCommand(nID, lParam);
	if (nID == SC_CLOSE)
		OnClose();
}
*/

/*
void CWallDrawDlg::OnWallClose() 
{
	// TODO: Add your control notification handler code here
	// 외부 마감 데이타를 저장
	SaveOutFinList();

	// 내부 마감 데이타를 저장
	SaveInFinList();

	OnClose();	
}
*/

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CWallDrawDlg::SaveOutFinList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9OutFin.Dat"), acpxDataLocation(8));

	FILE *fp = NULL;
	if (fp = _tfopen(szDatFile, _T("w")))
	{
		fprintf(fp, "//CADPOWER v9.0 Out Finish Data File.\n");
		int nCount = m_TopFin.GetCount();	
		for(int i = 0; i < nCount; i++) 
		{
			CString info;
			m_TopFin.GetLBText(i, info);
			info += _T("\n");
			fprintf(fp, CT2A(info));
		}
		fclose(fp);
	} 
	else
		AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);

	//TRY {
	//	CFile file(szDatFile, CFile::modeCreate | CFile::modeWrite);
	//	CArchive ar(&file, CArchive::store);
	//	CString info(_T("//CADPOWER v9.0 Out Finish Data File.\n"));
	//	ar.WriteString(info);
	//	int nCount = m_TopFin.GetCount();	
	//	for(int i = 0; i < nCount; i++) 
	//	{
	//		m_TopFin.GetLBText(i, info);
	//		info += _T("\n");
	//		ar.WriteString(info);
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("외부 마감 데이타 파일 생성 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);		
	//	return;
	//}
	//END_CATCH
}

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CWallDrawDlg::SaveInFinList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9InFin.Dat"), acpxDataLocation(8));

	FILE *fp = NULL;
	if (fp = _tfopen(szDatFile, _T("w")))
	{
		fprintf(fp, "//CADPOWER v9.0 In Finish Data File.\n");
		int nCount = m_BotFin.GetCount();
		for(int i = 0; i < nCount; i++)
		{
			CString info;
			m_BotFin.GetLBText(i, info);
			info += _T("\n");
			fprintf(fp, CT2A(info));
		}
		fclose(fp);
	} 
	else
		AfxMessageBox(_T("데이타 파일 생성 오류"), MB_ICONSTOP);
	//TRY 
	//{
	//	CFile file(szDatFile, CFile::modeCreate | CFile::modeWrite);
	//	CArchive ar(&file, CArchive::store);
	//	CString info(_T("//CADPOWER v9.0 In Finish Data File.\n"));
	//	ar.WriteString(info);
	//	int nCount = m_BotFin.GetCount();
	//	for(int i = 0; i < nCount; i++)
	//	{
	//		m_BotFin.GetLBText(i, info);
	//		info += _T("\n");
	//		ar.WriteString(info);
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("내부 마감 데이타 파일 생성 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);		
	//	return;
	//}
	//END_CATCH
}

//
//	CSpacePlanDlg::onAcadKeepFocus()
//
//	This function gets called repeatedly whenever the mouse is moved over
//	the AutoCAD window.
//
/*
afx_msg LONG CWallDrawDlg::onAcadKeepFocus(UINT, LONG)
{
	return TRUE;
}
*/

void CWallDrawDlg::OnWallSetting() 
{
	// TODO: Add your control notification handler code here
	CAcModuleResourceOverride thisResource;
	//CWallDrawSettingDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CWallDrawSettingDlg dlg;
	if (dlg.DoModal() == IDOK) {
		m_pWallDrawCFG->setWallTypePos(dlg.getListPos());
		SetWallList();
		
		m_pWallDrawCFG->setDrawMethod(dlg.getMethod());
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_DRAW_METHOD);
		if (!pCombo) 
			return;	
		pCombo->SetCurSel(m_pWallDrawCFG->getDrawMethod());
		InitWallType();
	}
}

void CWallDrawDlg::OnWallLayer() 
{
	// TODO: Add your control notification handler code here
	//CTemporaryResourceOverride thisResource;
	//CWallDrawLayerDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	CWallDrawLayerDlg dlg;
	dlg.DoModal();
}

void CWallDrawDlg::OnWallUndo() 
{
	// TODO: Add your control notification handler code here
	CString cmd(_T("\x1B\x1Bu "));
	COPYDATASTRUCT cmdMsg;
	cmdMsg.dwData = (DWORD)1;
	cmdMsg.cbData = (DWORD)_tcslen(cmd) + 1;
	cmdMsg.lpData = cmd.GetBuffer(cmd.GetLength()+1) ;
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_COPYDATA, NULL, (LPARAM)&cmdMsg);	
}

void CWallDrawDlg::OnWallHelp() 
{
	// TODO: Add your control notification handler code here
}

void CWallDrawDlg::OnSelchangeWallCenloc() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_CENLOC);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos == CB_ERR)
		return;
	m_pWallDrawCFG->setCenLocPos(nPos);

	SetCenterLoc(nPos, TRUE);	
}

void CWallDrawDlg::OnSelchangeWallDrawMethod() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_DRAW_METHOD);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		m_pWallDrawCFG->setDrawMethod(nPos);

		CButton* pAutoBreak = (CButton*)GetDlgItem(IDC_WALL_AUTOBREAK);
		if (!pAutoBreak)
			return;
		
		CButton* pMessageOnOff = (CButton*)GetDlgItem(IDC_WALL_MESSAGE_ONOFF);
		if (!pMessageOnOff)
			return;

		switch(m_pWallDrawCFG->getDrawMethod()) {
		case kPointDraw:
			pAutoBreak->EnableWindow();
			if (m_pWallDrawCFG->getAutoBreak())
				pMessageOnOff->EnableWindow();
			break;
		case kCenterSelect:
			pAutoBreak->EnableWindow(FALSE);
			pMessageOnOff->EnableWindow(FALSE);
			break;
		case kTwoPointDraw:
			pAutoBreak->EnableWindow();
			if (m_pWallDrawCFG->getAutoBreak())
				pMessageOnOff->EnableWindow();
			break;
		case kColumnWall:
			pAutoBreak->EnableWindow(FALSE);
			pMessageOnOff->EnableWindow(FALSE);
			break;
		}
	}
}

void CWallDrawDlg::OnWallAutobreak() 
{
	// TODO: Add your control notification handler code here
	CButton* pAutoBreak = (CButton*)GetDlgItem(IDC_WALL_AUTOBREAK);
	if (!pAutoBreak)
		return;
	m_pWallDrawCFG->setAutoBreak(pAutoBreak->GetCheck());

	CButton* pMessageOnOff = (CButton*)GetDlgItem(IDC_WALL_MESSAGE_ONOFF);
	if (!pMessageOnOff)
		return;
	pMessageOnOff->EnableWindow(pAutoBreak->GetCheck());
}

void CWallDrawDlg::OnWallMessageOnoff() 
{
	// TODO: Add your control notification handler code here
	CButton* pMessageOnOff = (CButton*)GetDlgItem(IDC_WALL_MESSAGE_ONOFF);
	if (!pMessageOnOff)
		return;
	m_pWallDrawCFG->setMessageOnOff(pMessageOnOff->GetCheck());
}

void CWallDrawDlg::OnSelchangeWallList() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_LIST);
	if (!pCombo)
		return;

	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		m_pWallDrawCFG->setWallTypePos(nPos);
		CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_CENLOC);
		int nPos = pCombo->GetCurSel();
		if (nPos != CB_ERR) SetCenterLoc(nPos, TRUE);	
	}

	InitWallType();
}


void CWallDrawDlg::OnSelchangeWallTopFinish() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_TOP_FINISH);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		m_pWallDrawCFG->setTopFinPos(nPos);

		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);		
		int nThk = _ttoi((LPCTSTR)szTemp);  
		m_pWallDrawCFG->setTopFin(nThk);
	}
}

void CWallDrawDlg::OnSelchangeWallBotFinish() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_BOT_FINISH);
	if (!pCombo)
		return;
	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		m_pWallDrawCFG->setBotFinPos(nPos);

		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		int nThk = _ttoi((LPCTSTR)szTemp);  
		m_pWallDrawCFG->setBotFin(nThk);
	}
}

void CWallDrawDlg::OnSelchangeWallCenlocValue() 
{
	// TODO: Add your control notification handler code here
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_WALL_CENLOC_VALUE);
	if (!pCombo)
		return;

	int nPos = pCombo->GetCurSel();
	if (nPos != CB_ERR) {
		CString szTemp;
		pCombo->GetLBText(nPos, szTemp);
		int nCenLocValue = _ttoi((LPCTSTR)szTemp);  
		m_pWallDrawCFG->setCenLocValue(nCenLocValue);
	}
}
