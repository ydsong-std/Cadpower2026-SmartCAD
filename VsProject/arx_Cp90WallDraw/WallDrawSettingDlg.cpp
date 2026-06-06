// WallDrawSettingDlg.cpp : implementation file
//

#include "stdafx.h"
//#include "GetAppPath.h" // blocked by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "aced.h"


#include "WallDrawCFG.h"
#include "WallDrawSettingDlg.h"

extern CWallDrawCFG* m_pWallDrawCFG;

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CWallDrawSettingDlg dialog


CWallDrawSettingDlg::CWallDrawSettingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWallDrawSettingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWallDrawSettingDlg)
	m_nMethod = 0;
	//}}AFX_DATA_INIT
}


void CWallDrawSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallDrawSettingDlg)
	DDX_Control(pDX, IDC_WALL_IMAGE3, m_WallType);
	DDX_Control(pDX, IDC_WALL_CONFIG_LIST, m_WallList);
	DDX_Radio(pDX, IDC_WALL_CONFIG_METHOD1, m_nMethod);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWallDrawSettingDlg, CDialog)
	//{{AFX_MSG_MAP(CWallDrawSettingDlg)
	ON_BN_CLICKED(IDC_WALL_CONFIG_ADD, OnWallConfigAdd)
	ON_BN_CLICKED(IDC_WALL_CONFIG_DEL, OnWallConfigDel)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_WALL_CONFIG_LIST, OnEndlabeleditWallConfigList)
	ON_NOTIFY(LVN_ITEMCHANGING, IDC_WALL_CONFIG_LIST, OnItemchangingWallConfigList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallDrawSettingDlg message handlers

BOOL CWallDrawSettingDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	m_WallList.SetFullRowSel(TRUE);
	//m_WallType.SubclassDlgItem(IDC_WALL_IMAGE3, this);	

	if (!InitColumnList())
		return FALSE;

	if (!InitWallList())
		return FALSE;

	if (!InitWallType())
		return FALSE;

	if (!InitDrawMethod())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWallDrawSettingDlg::InitColumnList()
{
	// List 각 컬럼들의 이름
	static _TCHAR *ColumnLabel[5] = { 
		_T("유형"), _T("두께(A)"), _T("B"), _T("C"),_T("D")};

	// List 각 컬럼들의 간격
	static int ColumnWidth[5] =  { 95, 60, 35, 35, 35 };

	for(int i = 0; i < 5; i++)
		m_WallList.InsertColumn(i, ColumnLabel[i], LVCFMT_CENTER, ColumnWidth[i], i);

	return TRUE;
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
BOOL CWallDrawSettingDlg::InitWallList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Wall.Dat"), acpxDataLocation(8));

	CFileFind filder;
	if (!filder.FindFile(szDatFile, 0)) 
	{
		AfxMessageBox(_T("벽체 데이터 파일이 없습니다."));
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

			CString szName, szThk, szOutThk, szSpcThk, szInThk;
			DataParsing(BUF, szName, szThk, szOutThk,szSpcThk, szInThk);
				
			m_WallList.InsertItem(i, szName);
			szThk.Format(_T("%d"), _ttoi(szOutThk) + _ttoi(szSpcThk) + _ttoi(szInThk));
			m_WallList.SetItemText(i, 1, szThk);
			m_WallList.SetItemText(i, 2, szOutThk);
			m_WallList.SetItemText(i, 3, szSpcThk);
			m_WallList.SetItemText(i, 4, szInThk);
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
	//	if (info.Compare(_T("//CADPOWER v9.0 Wall Data File."))) 
	//	{
	//		ar.Close();
	//		file.Close();
	//		return FALSE;
	//	}		
	//	CString szName, szThk, szOutThk, szSpcThk, szInThk;
	//	while(ar.ReadString(info)) 
	//	{
	//		DataParsing(info, szName, szThk, szOutThk,szSpcThk, szInThk);		
	//		m_WallList.InsertItem(i, szName);
	//		szThk.Format(_T("%d"), _ttoi((LPCTSTR)szOutThk) + _ttoi((LPCTSTR)szSpcThk) + _ttoi((LPCTSTR)szInThk));
	//		m_WallList.SetItemText(i, 1, szThk);
	//		m_WallList.SetItemText(i, 2, szOutThk);
	//		m_WallList.SetItemText(i, 3, szSpcThk);
	//		m_WallList.SetItemText(i, 4, szInThk);
	//		i++;
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("벽체 데이타 파일 읽기 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);			
	//	return FALSE;
	//}
	//END_CATCH

	// 벽체 리스트의 현재 위치를 설정한다.
	int nIndex = m_pWallDrawCFG->getWallTypePos();
	m_WallList.SetItemState(nIndex, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);

	setPos(nIndex);
	return TRUE;
}

BOOL CWallDrawSettingDlg::InitWallType()
{
	CString szOutThk, szSpcThk, szInThk;
	
	szOutThk = m_WallList.GetItemText(getPos(), 2);
	szSpcThk = m_WallList.GetItemText(getPos(), 3);
	szInThk = m_WallList.GetItemText(getPos(), 4);

	int nOutThk = _ttoi((LPCTSTR)szOutThk);  
	int nSpcThk = _ttoi((LPCTSTR)szSpcThk);  
	int nInThk = _ttoi((LPCTSTR)szInThk);  

	/*CButton* pButton = (CButton*)GetDlgItem(IDC_WALL_IMAGE3);
	if (!pButton) 
		return FALSE;
	CRect rect;
	pButton->GetClientRect(rect);

	int width = rect.Width() - 10;
	int height = rect.Height() - 10;*/
	
	m_WallType.SetBkColor(RGB(0, 0, 0));
	if (nSpcThk == 0 && nInThk == 0) {
		//m_WallType.SetBitmap(IDB_WALL_TYPE1, width, height);		
		m_WallType.LoadBitmap(IDB_WALL_SET_TYPE1, false);
	}
	else
		//m_WallType.SetBitmap(IDB_WALL_TYPE2, width, height);
		m_WallType.LoadBitmap(IDB_WALL_SET_TYPE2, false);

	return TRUE;
}

BOOL CWallDrawSettingDlg::InitDrawMethod()
{
	UINT nID[5] = { IDC_WALL_CONFIG_METHOD1, IDC_WALL_CONFIG_METHOD2, 
		IDC_WALL_CONFIG_METHOD3, IDC_WALL_CONFIG_METHOD4 };
	UINT rID[5] = { IDB_WALL_METHOD1, IDB_WALL_METHOD2, 
		IDB_WALL_METHOD3, IDB_WALL_METHOD4 };
	_TCHAR *MSG[5] = {_T("포인트 지정"), _T("중심선 선택"), 
		_T("두점 지정"), _T("기둥 벽체")};
	
	for (int i = 0; i < 4; i++) {
		m_MethodButton[i].Attach(nID[i], this);
		m_MethodButton[i].SetBkColor(RGB(0, 0, 0));
		m_MethodButton[i].LoadBitmap(rID[i], false);
		m_MethodButton[i].SetToolTip((CString)MSG[i]);
	}

	m_nMethod = m_pWallDrawCFG->getDrawMethod();
	UpdateData(FALSE);
	
	return TRUE;
}

// 벽체 데이터 파일을 읽어 파싱한다.
//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CWallDrawSettingDlg::DataParsing(CString info, 
									  CString& szName, CString& szThk, 
									  CString& szOutThk, CString& szSpcThk, CString& szInThk)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[80];  
	int  i = 0;

	_stprintf(szTemp, _T("%s"), (LPCTSTR)info);  

	szName = _tcstok(szTemp, szComma); 	// x64... 
	szThk = _tcstok(NULL, szComma);  
	szOutThk = _tcstok(NULL, szComma);  
	szSpcThk = _tcstok(NULL, szComma);  
	szInThk = _tcstok(NULL, szComma);  
}

void CWallDrawSettingDlg::OnWallConfigAdd() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_WallList.GetItemCount();

	m_WallList.InsertItem(nCount, _T("유형"));
	m_WallList.SetItemText(nCount, 1, _T("300"));
	m_WallList.SetItemText(nCount, 2, _T("300"));
	m_WallList.SetItemText(nCount, 3, _T("0"));
	m_WallList.SetItemText(nCount, 4, _T("0"));
}

void CWallDrawSettingDlg::OnWallConfigDel() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_WallList.GetItemCount();

	for(int i = 0; i < nCount; i++) {
		if (m_WallList.GetItemState(i, LVIS_SELECTED)) {
			m_WallList.DeleteItem(i);
			i--;
		}
	}

	if (getPos() == nCount - 1)
		setPos(nCount - 2);
	
	// 벽체 리스트의 현재 위치를 설정한다.
	m_WallList.SetItemState(getPos(), LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}

void CWallDrawSettingDlg::OnEndlabeleditWallConfigList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM *plvItem = &pDispInfo->item;
	
	// TODO: Add your control notification handler code here
	if (plvItem->iSubItem == 1) {
		AfxMessageBox(_T("벽체 전체 두께(A)는 수정이 안됩니다."));  
		return;
	}

	if (plvItem->pszText) {
		m_WallList.SetItemText(plvItem->iItem, plvItem->iSubItem, plvItem->pszText);

		if (plvItem->iSubItem == 2 || plvItem->iSubItem ==3 || plvItem->iSubItem == 4)
			SetWallThick(plvItem->iItem);
	}
	
	*pResult = 0;
}

// 벽체 두께를 다시 설정한다.
void CWallDrawSettingDlg::SetWallThick(int nIndex)
{
	CString szTemp;
	int nValue;
	
	nValue = _ttoi(m_WallList.GetItemText(nIndex, 2));  
	nValue += _ttoi(m_WallList.GetItemText(nIndex, 3));  
	nValue += _ttoi(m_WallList.GetItemText(nIndex, 4));  

	szTemp.Format(_T("%d"), nValue);  
	m_WallList.SetItemText(nIndex, 1, szTemp);
}

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CWallDrawSettingDlg::OnOK() 
{
	// TODO: Add extra validation here
	int nPos;
	if (!ValidWallListCheck(nPos)) 
	{
		CString szTemp;
		szTemp.Format(_T("%d번째 벽체가 잘못 구성되었습니다."), nPos);
		AfxMessageBox(szTemp);
		return;
	}
	UpdateData(TRUE);	
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Wall.Dat"), acpxDataLocation(8));

	FILE *fp = NULL;
	if (fp = _tfopen(szDatFile, _T("w")))
	{
		fprintf(fp, WALL_DATA_FILE_HEADER);
		int nCount = m_WallList.GetItemCount();	
		for(int i = 0; i < nCount; i++) 
		{
			CString info;
			info.Format(_T("%s, %s, %s, %s, %s\n"),
				m_WallList.GetItemText(i, 0),
				m_WallList.GetItemText(i, 1),
				m_WallList.GetItemText(i, 2),
				m_WallList.GetItemText(i, 3),
				m_WallList.GetItemText(i, 4));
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
	//	CString info(_T("//CADPOWER v9.0 Wall Data File.\n"));
	//	ar.WriteString(info);
	//	// Data List
	//	// Format : 이름, 두께, 외벽두께, 공간벽 두께, 내벽두께
	//	int nCount = m_WallList.GetItemCount();	
	//	for(int i = 0; i < nCount; i++) 
	//	{
	//		info.Format(_T("%s, %s, %s, %s, %s\n"),
	//			m_WallList.GetItemText(i, 0), 
	//			m_WallList.GetItemText(i, 1),
	//			m_WallList.GetItemText(i, 2), 
	//			m_WallList.GetItemText(i, 3), 
	//			m_WallList.GetItemText(i, 4));
	//		ar.WriteString(info);
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("벽체 데이타 파일 생성 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);		
	//	return;
	//}
	//END_CATCH

	m_pWallDrawCFG->setWallTypePos(getPos());
	
	CDialog::OnOK();
}

BOOL CWallDrawSettingDlg::ValidWallListCheck(int& nPos)
{
	int nCount = m_WallList.GetItemCount();

	int nOutThk, nSpcThk, nInThk;

	for(int i = 0;i < nCount;i++) {
		nOutThk = _ttoi((LPCTSTR)m_WallList.GetItemText(i, 2));  
		nSpcThk = _ttoi((LPCTSTR)m_WallList.GetItemText(i, 3));  
		nInThk = _ttoi((LPCTSTR)m_WallList.GetItemText(i, 4));  

		nPos = i;

		if (nOutThk == 0 && nSpcThk == 0 && nInThk == 0)
			return FALSE;

		// 1. Single Wall 체크사항
		// - 공간벽이 지정된 경우
		if (nSpcThk != 0 && nOutThk == 0 && nInThk == 0)
			return FALSE;
		// - 내벽이 지정된 경우
		if (nInThk != 0 && nOutThk == 0 && nSpcThk == 0)
			return FALSE;

		// 2. Double Wall 체크사항
		// - 외벽이 지정되지 않은 경우
		if (nSpcThk != 0 && nInThk !=0 && nOutThk == 0)
			return FALSE;
		// - 공간벽이 지정되지 않은 경우
		if (nOutThk != 0 && nInThk != 0 && nSpcThk == 0)
			return FALSE;
		// - 내벽이 지정되지 않은 경우
		if (nOutThk != 0 && nSpcThk != 0 && nInThk == 0)
			return FALSE;
	}

	return TRUE;
}

void CWallDrawSettingDlg::OnItemchangingWallConfigList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	// TODO: Add your control notification handler code here
	setPos(pNMListView->iItem);

	InitWallType();
	
	*pResult = 0;
}
