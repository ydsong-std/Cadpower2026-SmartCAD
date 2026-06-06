// ColumnSetDlg.cpp : implementation file
//

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // modified by lado
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"


#include "ColumnCFG.h"
#include "ColumnSetDlg.h"
//#include "GetAppPath.h"


/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CColumnCFG* m_pColumnCFG;

/////////////////////////////////////////////////////////////////////////////
// CColumnSetDlg dialog


CColumnSetDlg::CColumnSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CColumnSetDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CColumnSetDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CColumnSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CColumnSetDlg)
	DDX_Control(pDX, IDC_COLUMN_STLLIST, m_StlList);
	DDX_Control(pDX, IDC_COLUMN_STLIMG, m_StlImage);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CColumnSetDlg, CDialog)
	//{{AFX_MSG_MAP(CColumnSetDlg)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_COLUMN_STLLIST, OnEndlabeleditColumnStllist)
	ON_BN_CLICKED(IDC_COLUMN_APPEND, OnColumnAppend)
	ON_BN_CLICKED(IDC_COLUMN_DELETE, OnColumnDelete)
	ON_NOTIFY(LVN_ITEMCHANGING, IDC_COLUMN_STLLIST, OnItemchangingColumnStllist)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColumnSetDlg message handlers

BOOL CColumnSetDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	m_StlList.SetFullRowSel(TRUE);

	if (!InitImage())
		return FALSE;

	if (!InitColumnHeader())
		return FALSE;

	if (!InitList())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CColumnSetDlg::InitImage()
{
	m_StlImage.LoadBitmap(IDB_COLUMN_STEEL, false);
	m_StlImage.SetToolTip(_T("철골 구조")); 

	return TRUE;
}

BOOL CColumnSetDlg::InitColumnHeader()
{
	// List 각 컬럼들의 이름
	static _TCHAR *ColumnLabel[4] = { 
		_T("높이(H)"), _T("폭(B)"), _T("웨브 두께(T1)"), _T("플렌지 두께(T2)") };

	// List 각 컬럼들의 간격
	static int ColumnWidth[7] =  { 70, 70, 100, 105 };

	for(int i = 0; i < 4; i++)
		m_StlList.InsertColumn(i, ColumnLabel[i], LVCFMT_CENTER, ColumnWidth[i], i);

	return TRUE;
}

//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
BOOL CColumnSetDlg::InitList()
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Steel.Dat"), acpxDataLocation(8)); // modified by lado   

	CFileFind finder;
	if (!finder.FindFile(szDatFile, 0)) 
	{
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

			CString szHeight, szWidth, szWeb, szFlange;
			DataParsing(BUF, szHeight, szWidth, szWeb, szFlange);
			m_StlList.InsertItem(i, szHeight);
			m_StlList.SetItemText(i, 1, szWidth);
			m_StlList.SetItemText(i, 2, szWeb);
			m_StlList.SetItemText(i, 3, szFlange);
			i++;
		}
		fclose(fp);
	} 
	else
		AfxMessageBox(_T("데이타 파일 읽기 오류"), MB_ICONSTOP);


	//CFileFind filder;
	//if (!filder.FindFile(szDatFile, 0)) 
	//{
	//	TRY 
	//	{
	//		CFile file(szDatFile, CFile::modeCreate | CFile::modeWrite);
	//		CArchive ar(&file, CArchive::store);
	//		CString info(_T("//CADPOWER v9.0 Steel Data File.\n"));
	//		ar.WriteString(info);	//etc information recording
	//		// Data List
	//		// Format : Height, Width, Web, Flange
	//		info.Format(_T("300,150,6.5,9\n")); 
	//		ar.WriteString(info);
	//		info.Format(_T("300,300,10,15\n")); 
	//		ar.WriteString(info); 
	//		info.Format(_T("300,305,15,15\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("340,250,9,14\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("344,348,10,16\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("346,174,6,9\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("350,175,7,11\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("350,350,12,19\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("388,402,15,15\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("390,300,10,16\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("394,398,11,18\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("396,199,7,11\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("400,200,8,13\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("400,400,13,21\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("400,408,21,21\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("414,405,18,28\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("428,407,20,35\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("440,300,11,18\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("446,199,8,12\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("450,200,9,14\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("458,417,30,50\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("482,300,11,15\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("488,300,11,18\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("496,199,9,14\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("498,432,45,70\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("500,200,10,16\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("506,201,11,19\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("582,300,12,17\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("588,300,12,20\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("594,302,14,23\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("596,199,10,15\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("600,200,11,17\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("606,201,12,20\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("692,300,13,20\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("700,300,13,24\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("792,300,14,22\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("800,300,14,26\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("890,299,15,23\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("900,300,16,28\n"));
	//		ar.WriteString(info);
	//		info.Format(_T("912,302,18,34\n"));
	//		ar.WriteString(info);
	//		ar.Close();
	//		file.Close();
	//	}
	//	CATCH (CFileException, e) 
	//	{
	//		CString msg;
	//		msg.Format(_T("철골 데이타 파일 생성 오류\n%s"), e->m_cause);
	//		AfxMessageBox(msg, MB_ICONSTOP);			
	//		return FALSE;
	//	}
	//	END_CATCH
	//}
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
	//		return FALSE;
	//	}		
	//	CString szHeight, szWidth, szWeb, szFlange;
	//	while(ar.ReadString(info)) 
	//	{
	//		DataParsing(info, szHeight, szWidth, szWeb, szFlange);
	//		m_StlList.InsertItem(i, szHeight);
	//		m_StlList.SetItemText(i, 1, szWidth);
	//		m_StlList.SetItemText(i, 2, szWeb);
	//		m_StlList.SetItemText(i, 3, szFlange);
	//		i++;
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("철골 데이타 파일 읽기 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);			
	//	return FALSE;
	//}
	//END_CATCH

	int nIndex = m_pColumnCFG->getListPos();
	m_StlList.SetItemState(nIndex, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);

	m_pColumnCFG->setListPos(nIndex);

	return TRUE;
}

//-- by iknow... 2006.6.7 --// 토큰중 특수문자 추가...  유니코드 적용...
void CColumnSetDlg::DataParsing(CString info, CString& szHeight, CString& szWidth, CString& szWeb, CString& szFlange)
{
	TCHAR szComma[] = _T(", \t\r\n");	//-- by iknow... 2006.6.7 --// ", "
	TCHAR szTemp[132];

	_stprintf(szTemp, _T("%s"), (LPCTSTR)info);

	szHeight = _tcstok(szTemp, szComma); 	// x64...
	szWidth = _tcstok(NULL, szComma);
	szWeb = _tcstok(NULL, szComma);
	szFlange = _tcstok(NULL, szComma);
}

void CColumnSetDlg::OnEndlabeleditColumnStllist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;

	int retcode = pDispInfo->item.state;
	int iItem = pDispInfo->item.iItem;
	int iSubItem = pDispInfo->item.iSubItem;
	if (retcode == ITEM_ENTER || retcode == ITEM_KILLFOCUS) {
		m_StlList.SetItemText(iItem, iSubItem, pDispInfo->item.pszText);
	}

	*pResult = 0;
}

void CColumnSetDlg::OnColumnAppend() 
{
	int index = AddItem(_T("0"), _T("0"), _T("0"), _T("0"), true);
	m_StlList.EditSubLabel(index, 0);

	m_pColumnCFG->setListPos(index);

	// 주차장 리스트의 현재 위치를 설정한다.
	m_StlList.SetItemState(m_pColumnCFG->getListPos(), LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}

int CColumnSetDlg::AddItem(CString H, CString W, CString T1, CString T2, bool focus)
{
	LV_ITEM item;
	int nCount = m_StlList.GetItemCount(), index;

	item.mask = LVIF_TEXT | LVIF_PARAM;
	if (focus) item.mask |= LVIF_STATE;
	item.state = 0;
	if (focus) item.state = LVIS_FOCUSED;
	item.stateMask = 0;
	item.iSubItem = 0;
	item.pszText = H.GetBuffer(H.GetLength());
	item.iItem = nCount;
	item.lParam = (LPARAM)nCount;
	index = m_StlList.InsertItem(&item);

	item.mask = LVIF_TEXT;
	item.iItem = index;
	item.iSubItem = 1;
	item.pszText = W.GetBuffer(W.GetLength());
	m_StlList.SetItem(&item);
	
	item.mask = LVIF_TEXT;
	item.iItem = index;
	item.iSubItem = 2;
	item.pszText = T1.GetBuffer(T1.GetLength());
	m_StlList.SetItem(&item);
	
	item.mask = LVIF_TEXT;
	item.iItem = index;
	item.iSubItem = 3;
	item.pszText = T2.GetBuffer(T2.GetLength());
	m_StlList.SetItem(&item);

	return index;
}

void CColumnSetDlg::OnColumnDelete() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_StlList.GetItemCount();

	for(int i = 0; i < nCount; i++) {
		if (m_StlList.GetItemState(i, LVIS_SELECTED)) {
			m_StlList.DeleteItem(i);
			i--;
		}
	}

	if (m_pColumnCFG->getListPos() == nCount - 1)
		m_pColumnCFG->setListPos(nCount - 2);
	
	// 주차장 리스트의 현재 위치를 설정한다.
	m_StlList.SetItemState(m_pColumnCFG->getListPos(), LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}


//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
void CColumnSetDlg::OnOK() 
{
	CString szDatFile;
	szDatFile.Format(_T("%s\\Cp9Steel.Dat"), acpxDataLocation(8));

	//-- by iknow... 2007.3.22 --// 수정내용 반영이 안돼는 문제..
	//CFileFind filder;
	//if (!filder.FindFile(szDatFile, 0))		
	//{
		//-- by iknow... 2006.5.23 --// data 파일은 버전별 호환을 위해 아카이브에서 아스키로...
		FILE *fp = NULL;
		if (fp = _tfopen(szDatFile, _T("w")))
		{
			fprintf(fp, COD_DATA_FILE_HEADER);

			CString szItem0, szItem1, szItem2, szItem3, info;
			int nCount = m_StlList.GetItemCount();
			for(int i = 0;i < nCount;i++)
			{
				szItem0 = m_StlList.GetItemText(i, 0);
				szItem1 = m_StlList.GetItemText(i, 1);
				szItem2 = m_StlList.GetItemText(i, 2);
				szItem3 = m_StlList.GetItemText(i, 3);
				info.Format(_T("%s, %s, %s, %s\n"), szItem0, szItem1, szItem2, szItem3);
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
	//	CString info(_T("//CADPOWER v9.0 Steel Data File.\n"));
	//	ar.WriteString(info);
	//	// Data List
	//	// Format : Height, Width, Web, Flange
	//	int nCount = m_StlList.GetItemCount();	
	//	for(int i = 0; i < nCount; i++) 
	//	{
	//		info.Format(_T("%s, %s, %s, %s\n"),
	//			m_StlList.GetItemText(i, 0),
	//			m_StlList.GetItemText(i, 1),
	//			m_StlList.GetItemText(i, 2),
	//			m_StlList.GetItemText(i, 3));

	//		ar.WriteString(info);
	//	}
	//	ar.Close();
	//	file.Close();
	//}
	//CATCH (CFileException, e) 
	//{
	//	CString msg;
	//	msg.Format(_T("철골 데이타 파일 생성 오류\n%s"), e->m_cause);
	//	AfxMessageBox(msg, MB_ICONSTOP);		
	//	return;
	//}
	//END_CATCH

	CDialog::OnOK();
}

void CColumnSetDlg::OnItemchangingColumnStllist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here

	m_pColumnCFG->setListPos(pNMListView->iItem);

	CString szHeight, szWidth, szWeb, szFlange;

	szHeight = m_StlList.GetItemText(m_pColumnCFG->getListPos(), 0);
	m_pColumnCFG->setStlHeight((int)_ttoi((LPCTSTR)szHeight)); 

	szWidth = m_StlList.GetItemText(m_pColumnCFG->getListPos(), 1);
	m_pColumnCFG->setStlWidth((int)_ttoi((LPCTSTR)szWidth)); 

//-- by iknow... 2003.08.22 --//	웨브와 플렌지를 double 형으로 교체
	szWeb = m_StlList.GetItemText(m_pColumnCFG->getListPos(), 2);
	m_pColumnCFG->setStlWeb(_tstof((LPCTSTR)szWeb));

	szFlange = m_StlList.GetItemText(m_pColumnCFG->getListPos(), 3);
	m_pColumnCFG->setStlFlange(_tstof((LPCTSTR)szFlange));
//	szWeb = m_StlList.GetItemText(m_pColumnCFG->getListPos(), 2);
//	m_pColumnCFG->setStlWeb((int)atoi((LPCTSTR)szWeb));
//
//	szFlange = m_StlList.GetItemText(m_pColumnCFG->getListPos(), 3);
//	m_pColumnCFG->setStlFlange((int)atoi((LPCTSTR)szFlange));
	
	*pResult = 0;
}
