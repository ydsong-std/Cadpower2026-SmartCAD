// ImportExcelDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ImportExcelDlg.h"

IMPLEMENT_DYNAMIC(ImportExcelDlg, CDialog)

ImportExcelDlg::ImportExcelDlg(int nTab, CListCtrlEx* pStructDataList, CWnd* pParent /*=NULL*/)
	: CDialog(ImportExcelDlg::IDD, pParent)
	, m_FilePath(_T(""))
{
	m_nTabMode = nTab;
	m_pStructDataList = pStructDataList;
}

ImportExcelDlg::~ImportExcelDlg()
{

}

void ImportExcelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_FILE, m_FilePath);
	DDX_Control(pDX, IDC_LIST_DATA, m_ListCtrl);
}


BEGIN_MESSAGE_MAP(ImportExcelDlg, CDialog)

	ON_BN_CLICKED(IDOK, &ImportExcelDlg::OnBnClickedOk)
END_MESSAGE_MAP()

// ImportExcelDlg 메시지 처리기입니다.

BOOL ImportExcelDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_ListCtrl.SetExtendedStyle(m_ListCtrl.GetExtendedStyle()
									| LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	initListCtrl();
	SetListCtrl();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL ImportExcelDlg::GetExcelFile()
{
	CFileDialog dialog(TRUE, _T("xlsx"), _T("*.xlsx"), OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,	
		_T("Excel 통합문서(*.xlsx)|*.xlsx|Excel 97 - 2003 통합문서(*.xls)|*.xls|"));	
	dialog.m_ofn.lpstrTitle = _T("Excel File 선택");	
	
	if (dialog.DoModal()!=IDOK) return FALSE;

	m_FilePath = dialog.GetPathName();

	CWaitCursor wait;
	if(!m_xlsLib.Import(m_FilePath))
		return false;

	return TRUE;
}

BOOL ImportExcelDlg::initListCtrl()
{
	while (m_ListCtrl.DeleteColumn(0));

	int CNT = m_xlsLib.GetMaxDataRow();
	if (CNT==0)
		return FALSE;

	RgXlsCellList list;
	m_xlsLib.GetDataList(1, list);

	CString str;
	int nCol = 0, width;
    
	POSITION pos = list.GetHeadPosition();
	while(pos)
	{
		RgXlsCell* pCell = list.GetNext(pos);

		if (pCell->m_range.col1==0)
			continue;

		str = pCell->m_pData->string;
		width = m_xlsLib.GetSize(TYP_COL, pCell->m_range.col1)*9.0;
		m_ListCtrl.InsertColumn(nCol, str, LVCFMT_CENTER, width);
		nCol++;
	}

	return TRUE;
	
}

BOOL ImportExcelDlg::SetListCtrl()
{
	m_ListCtrl.DeleteAllItems();

	int col;
	CString str;
	RgXlsCellList list;

	int start=2;	// 맨 위줄은 Header
	int index=0;	// GridCtrl 라인 index

	int CNT = m_xlsLib.GetMaxDataRow();
	if(CNT < start)
		return FALSE;

	for (int row=start; row<=CNT; row++)
	{
		m_xlsLib.GetDataList(row, list);

		index = row-2;
		POSITION pos = list.GetHeadPosition();
		while(pos)
		{
			RgXlsCell* pCell = list.GetNext(pos);
			col = pCell->m_range.col1-1;
			str = pCell->m_pData->string;
			if(col==0) 
				index = m_ListCtrl.InsertItem(index, str);
			else 
				m_ListCtrl.SetItemText(index, col, str);
		}
	}

	return TRUE;
}

BOOL ImportExcelDlg::CheckFormat()
{
	int ncol = m_ListCtrl.GetHeaderCtrl()->GetItemCount();
	BOOL check = TRUE;

	switch (m_nTabMode) {
	case 0 : // Footing
		if(ncol != 10)
			check = FALSE;
		break;
	case 1 : // PileFoot
		if(ncol != 4)
			check = FALSE;
		break;
	case 2 : // Column
		if(ncol != 15)
			check = FALSE;
		break;
	case 3 : // Girder
		if(ncol != 21)
			check = FALSE;
		break;
	case 4 : // Slab
		if(ncol != 13)
			check = FALSE;
		break;
	case 5 : // Wall
		if(ncol != 11)
			check = FALSE;
		break;
	}
	
	if(check == FALSE)
		AfxMessageBox(_T("Excel File 형식이 일치 하지 않습니다."));

	return check;
}

void ImportExcelDlg::OnBnClickedOk()
{
	if(CheckFormat() == FALSE){
		OnCancel();
		return;
	}

	m_pStructDataList->DeleteAllItems();

	int count = m_ListCtrl.GetItemCount();
	int ncol = m_ListCtrl.GetHeaderCtrl()->GetItemCount();

	for (int row=0; row<count; row++)
	{
		for (int col=0; col<ncol; col++)
		{
			CString str = m_ListCtrl.GetItemText(row, col);
			
			if(col == 0)
				m_pStructDataList->InsertItem(row, str);
			else
				m_pStructDataList->SetItemText(row, col, str);
		}
	}

	OnOK();
}
