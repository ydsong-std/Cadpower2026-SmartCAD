// LineWeightDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LineWeightDlg.h"


// LineWeightDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(LineWeightDlg, CDialog)

LineWeightDlg::LineWeightDlg(CWnd* pParent /*=NULL*/)
	: CDialog(LineWeightDlg::IDD, pParent)
{

}

LineWeightDlg::~LineWeightDlg()
{
}

void LineWeightDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_LINEWEIGHT, m_LineWeightList);
}


BEGIN_MESSAGE_MAP(LineWeightDlg, CDialog)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_LINEWEIGHT, OnLvnItemchangedListLineweight)
END_MESSAGE_MAP()


// LineWeightDlg 메시지 처리기입니다.

BOOL LineWeightDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	if (m_post.x && m_post.y)
		SetWindowPos(NULL, m_post.x, m_post.y, 0,0, SWP_NOZORDER | SWP_NOSIZE);

	rg_SetDlgData(this, IDC_EDIT_LINEWEIGHT_PREV, m_sPreWeight);
	rg_SetDlgData(this, IDC_EDIT_LINEWEIGHT_NEW, m_sPreWeight);

	SetLineWeightListData(TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL LineWeightDlg::SetLineWeightListData(BOOL binit)
{
	CRect rect;
	m_LineWeightList.GetClientRect(&rect);

	if(binit)
	{
		m_LineWeightList.InsertColumn(0, _T("선두께"), LVCFMT_LEFT, rect.Width());
		m_LineWeightList.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_LineWeightList.SetSortable(FALSE);
	}
	else
	{
		m_LineWeightList.DeleteAllItems();
	}

	RgStringArray sLWList;
	sLWList.Append(_T("Default"));
	sLWList.Append(_T("0.00"));
	sLWList.Append(_T("0.05"));
	sLWList.Append(_T("0.09"));
	sLWList.Append(_T("0.13"));
	sLWList.Append(_T("0.15"));
	sLWList.Append(_T("0.18"));
	sLWList.Append(_T("0.20"));
	sLWList.Append(_T("0.25"));
	sLWList.Append(_T("0.30"));
	sLWList.Append(_T("0.35"));
	sLWList.Append(_T("0.40"));
	sLWList.Append(_T("0.50"));
	sLWList.Append(_T("0.53"));
	sLWList.Append(_T("0.60"));
	sLWList.Append(_T("0.70"));
	sLWList.Append(_T("0.80"));
	sLWList.Append(_T("0.90"));
	sLWList.Append(_T("1.00"));
	sLWList.Append(_T("1.06"));
	sLWList.Append(_T("1.20"));
	sLWList.Append(_T("1.40"));
	sLWList.Append(_T("1.58"));
	sLWList.Append(_T("2.00"));
	sLWList.Append(_T("2.11"));

	int in1=0;
	for(in1=0; in1<sLWList.Length(); in1++)
	{
		int CNT = m_LineWeightList.GetItemCount();
		m_LineWeightList.InsertItem(CNT, sLWList[in1]);

	}

	return TRUE;
}
void LineWeightDlg::OnLvnItemchangedListLineweight(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	
	CDWordArray anDragIndexes;
	anDragIndexes.RemoveAll();
	POSITION pos = m_LineWeightList.GetFirstSelectedItemPosition(); //iterator for the CListCtrl
	while(pos) //so long as we have a valid POSITION, we keep iterating
	{
		anDragIndexes.Add(m_LineWeightList.GetNextSelectedItem(pos));
	}

	CString sSelLT;
	int nSize = anDragIndexes.GetSize();
	int index = 0;
	
	if(nSize == 1)
	{
		sSelLT = m_LineWeightList.GetItemText(anDragIndexes[index],0);

		rg_SetDlgData(this, IDC_EDIT_LINEWEIGHT_NEW, sSelLT);
	}

	*pResult = 0;
}

void LineWeightDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_LINEWEIGHT_NEW, m_sNewWeight);

	CDialog::OnOK();
}
