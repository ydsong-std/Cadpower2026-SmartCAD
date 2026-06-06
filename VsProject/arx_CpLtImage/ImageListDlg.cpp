// ImageListDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "ImageListDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CStringArray existImageList;

/////////////////////////////////////////////////////////////////////////////
// CImageListDlg dialog


CImageListDlg::CImageListDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CImageListDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CImageListDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_strImg2Attach = _T("");
	m_arrImg2Detach.RemoveAll();
}


void CImageListDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CImageListDlg)
	DDX_Control(pDX, IDC_IMAGELIST, m_lcList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CImageListDlg, CDialog)
	//{{AFX_MSG_MAP(CImageListDlg)
	ON_BN_CLICKED(IDC_ATTACH, OnAttach)
	ON_BN_CLICKED(IDC_DETACH, OnDetach)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CImageListDlg message handlers

BOOL CImageListDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
//	InitList();
	m_lcList.DeleteAllItems();
	//ASSERT(m_lcList.GetItemCount() == 0);

	m_lcList.InsertColumn(0, _T("이미지 이름"), LVCFMT_CENTER, 120);
	m_lcList.InsertColumn(1, _T("상태"), LVCFMT_CENTER, 48);

	for(int i=0; i<existImageList.GetSize(); i++) {
		CString temp = existImageList[i];
		if(temp.Find(_T('\t'))<0) {
			m_lcList.InsertItem(i, temp);
			m_lcList.SetItemText(i, 1, _T("참조"));
		}
		else {
			temp.Delete(0);
			//temp.Remove(_T('\t'));
			m_lcList.InsertItem(i, temp);
			m_lcList.SetItemText(i, 1, _T("비참조"));
		}
	}

	if(bIsAttach) {
		SetWindowText(_T("이미지 부착"));
		GetDlgItem(IDC_DETACH)->ShowWindow(SW_HIDE);
	}
	else {
		SetWindowText(_T("이미지 분리"));
		GetDlgItem(IDC_ATTACH)->ShowWindow(SW_HIDE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CImageListDlg::OnAttach() 
{
	// TODO: Add your control notification handler code here
	POSITION pos = m_lcList.GetFirstSelectedItemPosition();
	m_strImg2Attach = m_lcList.GetItemText(m_lcList.GetNextSelectedItem(pos), 0);
	EndDialog(IDC_ATTACH);
}

void CImageListDlg::OnDetach() 
{
	// TODO: Add your control notification handler code here
	CString temp;
	POSITION pos = m_lcList.GetFirstSelectedItemPosition();
//-- by iknow... 2005.12.19 --// 다중으로 제거가 가능하도록 수정
	CUIntArray array;
	while(pos)	array.Add(m_lcList.GetNextSelectedItem(pos));
	int nSize = array.GetSize();
	for (int i=nSize-1;i>=0;i--)
	{
		temp = m_lcList.GetItemText(array.GetAt(i), 0);
		m_arrImg2Detach.Add(temp);
		m_lcList.DeleteItem(array.GetAt(i));
	}
	//int nToDetach = m_lcList.GetNextSelectedItem(pos);
	//temp = m_lcList.GetItemText(nToDetach, 0);
	//m_arrImg2Detach.Add(temp);
	//m_lcList.DeleteItem(nToDetach);
	//m_lcList.SetItem(nToDetach, 0, LVIF_STATE, NULL, 0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED, 0);
//

	//m_lcList.EnsureVisible(nToDetach, FALSE);
}

void CImageListDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

int CImageListDlg::CountDetachList()
{
	return m_arrImg2Detach.GetSize();
}

CString CImageListDlg::ImageToAttach()
{
	return m_strImg2Attach;
}

CString CImageListDlg::ImageToDetach(int index)
{
	if(index<0 || index>m_arrImg2Detach.GetUpperBound()) return CString(_T(""));

	return m_arrImg2Detach[index];
}
