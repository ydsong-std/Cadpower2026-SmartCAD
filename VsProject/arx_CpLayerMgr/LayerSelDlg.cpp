// LayerSelDlg.cpp : implementation file
//

#include "stdafx.h"
#include "LayerSelDlg.h"
//#include <fstream.h> // blocked for R16..
#include <dbmain.h>
#include <dbsymtb.h>


/////////////////////////////////////////////////////////////////////////////
// CLayerSelDlg dialog


CLayerSelDlg::CLayerSelDlg(CWnd* pParent /*=NULL*/)
	: CResizingDialog(CLayerSelDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLayerSelDlg)
	//}}AFX_DATA_INIT

	SetRegKey(acpxProductKey()+_T("\\CpLayerMgr\\LayerSelDlg\\WindowSize")); // modified by lado	

	SetControlInfo(IDC_LIST2,	RESIZE_HOR | RESIZE_VER);
	SetControlInfo(IDOK, ANCHORE_BOTTOM | ANCHORE_RIGHT);
	SetControlInfo(IDCANCEL, ANCHORE_BOTTOM | ANCHORE_RIGHT);
}


void CLayerSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CResizingDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerSelDlg)
	DDX_Control(pDX, IDC_LIST2, m_ListBox);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerSelDlg, CResizingDialog)
	//{{AFX_MSG_MAP(CLayerSelDlg)
	ON_LBN_DBLCLK(IDC_LIST2, OnDblclkList2)
	//}}AFX_MSG_MAP
	ON_WM_SIZE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerSelDlg message handlers


void CLayerSelDlg::InitData()
{
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}

//	int icol; // blocked by lado
	TCHAR* szName;	
	AcCmColor color;
	AcDbLayerTableRecord* pRecord;

	for( ; !pIter->done(); pIter->step()) 
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}

		pRecord->getName(szName);
		CString csLayerName = szName;
		free(szName);
		color = pRecord->color();
		int iColor = color.colorIndex();
		pRecord->close();

		if (!csLayerName.IsEmpty())
		{
			int id = m_ListBox.AddString(csLayerName);
			m_ListBox.SetItemData(id, (DWORD_PTR)iColor);	//-- by iknow... 2007.5.2 --// x64 Migration
		}
	}
	delete pIter;
	pTable->close();

}

void CLayerSelDlg::SpliteString(CString csString,
							   CString &csTitle,
							   CString &csLayerName, 
							   int &iColor,
							   CString &csLineType) 
{
	csTitle.Empty();
	csLayerName.Empty();
	csLineType.Empty();
	iColor = 0;

	TCHAR *SourceStr = csString.GetBuffer(csString.GetLength());	
	int len = _tcslen(SourceStr);	
	if (len == 0) return;

	TCHAR szTitle[40];	
	TCHAR szName[40];	
	TCHAR szColor[20];	
	TCHAR szLine[20];	
	memset(szTitle, _T('\0'), 40);	
	memset(szName, _T('\0'), 40);	
	memset(szColor, _T('\0'), 20);	
	memset(szLine, _T('\0'), 20);	

	int i;
	for (i = 0; i < len; i++) {
		if (i < 36) szTitle[i] = SourceStr[i];
		else if (i >= 36 && i < 51) szName[i - 36] = SourceStr[i];
		else if (i >= 51 && i < 63) szColor[i - 51] = SourceStr[i];
		else if (i >= 63) szLine[i - 63] = SourceStr[i];
	}

	len = _tcslen(szTitle);	
	for (i = len - 1; i >= 0; i--) {
		if (szTitle[i] == _T(' ')) szTitle[i] = _T('\0');	
		else break;
	}

	len = _tcslen(szName);	
	for (i = len - 1; i >= 0; i--) {
		if (szName[i] == _T(' ')) szName[i] = _T('\0');	
		else break;
	}

	len = _tcslen(szColor);	
	for (i = len - 1; i >= 0; i--) {
		if (szColor[i] == _T(' ')) szColor[i] = _T('\0');	
		else break;
	}

	len = _tcslen(szLine);	
	for (i = len - 1; i >= 0; i--) {
		if (szLine[i] == _T(' ')) szLine[i] = _T('\0');	
		else break;
	}

	csTitle = szTitle;
	csLayerName = szName;
	csLineType = szLine;
	iColor = _ttoi(szColor);	

}


BOOL CLayerSelDlg::OnInitDialog() 
{
	CResizingDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	InitData();
	m_ListBox.SetCurSel(0);

	return TRUE;
}

void CLayerSelDlg::OnOK() 
{
	int id = m_ListBox.GetCurSel();
	if (id == LB_ERR) {
		AfxMessageBox(_T("선택된 Layer가 없으니, Layer를 선택한 다음 Ok button을 누르세요."));	
		return;
	}
	m_ListBox.GetText(id, m_csLayerName);
	m_iLayerColor = m_ListBox.GetItemData(id);

	CResizingDialog::OnOK();
}

void CLayerSelDlg::OnDblclkList2() 
{
	int id = m_ListBox.GetCurSel();
	if (id == -1) {
		AfxMessageBox(_T("선택된 Layer가 없으니, Layer를 선택한 다음 Ok button을 누르세요."));	
		return;
	}
	m_ListBox.GetText(id, m_csLayerName);
	m_iLayerColor = m_ListBox.GetItemData(id);

	CResizingDialog::OnOK();
}
