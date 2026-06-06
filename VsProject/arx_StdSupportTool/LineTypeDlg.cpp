// LineTypeDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LineTypeDlg.h"


// LineTypeDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(LineTypeDlg, CDialog)

LineTypeDlg::LineTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(LineTypeDlg::IDD, pParent)
{

}

LineTypeDlg::~LineTypeDlg()
{
}

void LineTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_LINETYPE, m_BtnLineType);
	DDX_Control(pDX, IDC_LIST_LINETYPE, m_LineTypeList);
}


BEGIN_MESSAGE_MAP(LineTypeDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_LINETYPE, OnBnClickedBtnLinetype)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_LINETYPE, OnLvnItemchangedListLinetype)
END_MESSAGE_MAP()


// LineTypeDlg 메시지 처리기입니다.

BOOL LineTypeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	if (m_post.x && m_post.y)
		SetWindowPos(NULL, m_post.x, m_post.y, 0,0, SWP_NOZORDER | SWP_NOSIZE);

	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnLineType.SetBitmapMode(IDB_BITMAP_OPEN, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnLineType.SetFlat(true);

	rg_SetDlgData(this, IDC_EDIT_LINETYPE_PREV, m_sPreType);
	rg_SetDlgData(this, IDC_EDIT_LINETYPE_NEW, m_sPreType);

	SetLineTypeListData(TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
	
BOOL LineTypeDlg::SetLineTypeListData(BOOL binit)
{
	CRect rect;
	m_LineTypeList.GetClientRect(&rect);

	int nColWid[] = {(int)((rect.Width() - 16)*0.5), (int)((rect.Width() - 16)*0.5)};
	if(binit)
	{
		m_LineTypeList.InsertColumn(0, _T("선종류"), LVCFMT_LEFT, nColWid[0]);
		m_LineTypeList.InsertColumn(1, _T("설명"), LVCFMT_LEFT, nColWid[1]);
		m_LineTypeList.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_LineTypeList.SetSortable(FALSE);
	}
	else
	{
		m_LineTypeList.DeleteAllItems();
	}
		
	int in1=0, in2=0;
	RgLineTypeArray LtAry;
	rg_GetLineTypeList(acdbCurDwg(), &LtAry);
	for(in1=0; in1<LtAry.Length(); in1++)
	{
		if(LtAry[in1].sName == _T("ByLayer") || LtAry[in1].sName == _T("BYLAYER") || LtAry[in1].sName == _T("bylayer") ||
			LtAry[in1].sName == _T("ByBlock") || LtAry[in1].sName == _T("BYBLOCK") || LtAry[in1].sName == _T("byblock"))
			continue;

		int CNT = m_LineTypeList.GetItemCount();
		
		m_LineTypeList.InsertItem(CNT, LtAry[in1].sName);
		if(LtAry[in1].sDescription.IsEmpty())
			m_LineTypeList.SetItemText(CNT, 1, _T("Solid line"));
		else
		    m_LineTypeList.SetItemText(CNT, 1, LtAry[in1].sDescription);
	}

	return TRUE;
}

BOOL LineTypeDlg::linetyperead(CString sPath, RgStringArray& slist)
{
	RgFileCtrl fc;

	if(!fc.readOpen(sPath))
		return FALSE;

	slist.RemoveAll();

	CString stmp;
	while(fc.getString(stmp)!=NULL){
		if(stmp.Left(1)==_T("*")){
			stmp = stmp.Mid(1);
			slist.Append(stmp);
		}
	}

	fc.fileClose();

	return TRUE;
}

void LineTypeDlg::OnBnClickedBtnLinetype()
{
	UpdateData(TRUE);

	CString fname;
	CFileDialog *fdlg = new CFileDialog(TRUE,_T("LIN"),NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,_T("선 종류(*.lin)|*.lin"));

	if(fdlg->DoModal()==IDOK){
		fname = fdlg->GetPathName();
		m_ltypePathList.Append(fname);
	}
	delete fdlg;

	if(!fname.IsEmpty ()){	
		RgStringArray slist;
		linetyperead(fname, slist);
		
		int in1, in2;
		for(in1=0; in1<slist.Length(); in1++)
		{
			RgStringArray LtAry;
			rg_strsplit(slist[in1],LtAry,_T(','));
			if(LtAry.Length() == 2)
			{
				BOOL bCheck = TRUE;
				LtAry[0].MakeUpper();;

				if(LtAry[0] == _T("BYBLOCK") || LtAry[0] == _T("BYLAYER"))
					bCheck = FALSE;
				
				for(in2=0; in2<m_LineTypeList.GetItemCount(); in2++)
				{
					CString sLT = m_LineTypeList.GetItemText(in2, 0);
					if(LtAry[0] == sLT)
					{
						bCheck = FALSE;
						break;
					}
				}
				
				if(bCheck == TRUE)
				{	
					int CNT = m_LineTypeList.GetItemCount();
					m_LineTypeList.InsertItem(CNT, LtAry[0]);
					if(LtAry[1].IsEmpty())
						m_LineTypeList.SetItemText(CNT, 1, _T("Solid line"));
					else
					    m_LineTypeList.SetItemText(CNT, 1, LtAry[1]);
				
				}
			}
		}
	}
}

void LineTypeDlg::OnLvnItemchangedListLinetype(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	
	CDWordArray anDragIndexes;
	anDragIndexes.RemoveAll();
	POSITION pos = m_LineTypeList.GetFirstSelectedItemPosition(); //iterator for the CListCtrl
	while(pos) //so long as we have a valid POSITION, we keep iterating
	{
		anDragIndexes.Add(m_LineTypeList.GetNextSelectedItem(pos));
	}

	CString sSelLT;
	int nSize = anDragIndexes.GetSize();
	int index = 0;
	
	if(nSize == 1)
	{
		sSelLT = m_LineTypeList.GetItemText(anDragIndexes[index],0);

		rg_SetDlgData(this, IDC_EDIT_LINETYPE_NEW, sSelLT);
	}

	*pResult = 0;
}

void LineTypeDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_LINETYPE_NEW, m_sNewType);

	CDialog::OnOK();
}
