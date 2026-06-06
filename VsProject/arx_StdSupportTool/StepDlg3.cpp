// StepDlg3.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "StepDlg3.h"
#include "AcadColor.h"

#include "ColorDlg.h"
// StepDlg3 대화 상자입니다.

IMPLEMENT_DYNAMIC(StepDlg3, CDialog)

StepDlg3::StepDlg3(CWnd* pParent /*=NULL*/)
	: CDialog(StepDlg3::IDD, pParent)
{
	m_pParent = pParent;
	
	m_iColor = 7;
}

StepDlg3::~StepDlg3()
{

}

void StepDlg3::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_CLAY, m_MapListCtrl);
	DDX_Control(pDX, IDC_BTN_COLOR, m_BtnColor);
	DDX_Control(pDX, IDC_BTN_LINETYPE, m_BtnLineType);
	DDX_Control(pDX, IDC_LIST_LINETYPE, m_LineTypeList);
}


BEGIN_MESSAGE_MAP(StepDlg3, CDialog)
	ON_WM_PAINT()
	ON_NOTIFY(NM_CLICK, IDC_LIST_LINETYPE, StepDlg3::OnNMClickListLinetype)
	ON_NOTIFY(NM_CLICK, IDC_LIST_CLAY, StepDlg3::OnNMClickListClay)
	ON_BN_CLICKED(IDC_BTN_COLOR, StepDlg3::OnBnClickedBtnColor)
	ON_BN_CLICKED(IDC_BTN_LINETYPE, StepDlg3::OnBnClickedBtnLinetype)
	ON_BN_CLICKED(IDC_BTN_APPEND, StepDlg3::OnBnClickedBtnAppend)
END_MESSAGE_MAP()


// StepDlg3 메시지 처리기입니다.

BOOL StepDlg3::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnLineType.SetBitmapMode(IDB_BITMAP_OPEN, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnLineType.SetFlat(true);
	
	rg_SetButtonCheck(this, IDC_CHECK_COLOR, TRUE);
	rg_SetButtonCheck(this, IDC_CHECK_LTYPE, TRUE);
	rg_SetButtonCheck(this, IDC_CHECK_LWEIGHT, TRUE);
	rg_SetButtonCheck(this, IDC_CHECK_LOCKLAYER, TRUE);
	SetColor(m_BtnColor, m_iColor);

	initData();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void StepDlg3::initData()
{
	SetMapListData(true);
	SetLineTypeListData(true);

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

	rg_SetComboList(this, IDC_COMBO_LINEWEIGHT, &sLWList);
	rg_SetComboIndex(this, IDC_COMBO_LINEWEIGHT, 0);
	rg_SetDlgData(this, IDC_EDIT_LINETYPE, _T("CONTINUOUS"));
}

BOOL StepDlg3::SetMapListData(BOOL binit)
{
	CRect rect;
	m_MapListCtrl.GetClientRect(&rect);
	
	int nColWid[] = {(int)((rect.Width() - 16)*0.25), 
					 (int)((rect.Width() - 16)*0.25),
					 (int)((rect.Width() - 16)*0.1),
					 (int)((rect.Width() - 16)*0.2),
					 (int)((rect.Width() - 16)*0.2)};
	if(binit)
	{
		m_MapListCtrl.InsertColumn(0, _T("현재 레이어"), LVCFMT_LEFT, nColWid[0]);
		m_MapListCtrl.InsertColumn(1, _T("적용 레이어"), LVCFMT_LEFT, nColWid[1]);
		m_MapListCtrl.InsertColumn(2, _T("색상"), LVCFMT_CENTER, nColWid[2]);
		m_MapListCtrl.InsertColumn(3, _T("선종류"), LVCFMT_LEFT, nColWid[3]);
		m_MapListCtrl.InsertColumn(4, _T("선굵기(mm)"), LVCFMT_CENTER, nColWid[4]);
		m_MapListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_MapListCtrl.SetSortable(FALSE);
	}
	else
	{
		m_MapListCtrl.DeleteAllItems();
	}
	
	int index = 0;
	POSITION pos = m_LayMapList.GetHeadPosition();
	while(pos)
	{
		MAPLAY* pMapLay = m_LayMapList.GetNext(pos);
		if(pMapLay)
		{
			CString sType = _T(""), sColor = _T(""), sLinetype = _T(""), sLweight = _T(""), sDoc = _T("");

			m_stdLayList.GetData(pMapLay->sSLayer, sType, sColor, sLinetype, sLweight, sDoc);
			COLORREF rgb = AcadRgb(rg_atoi(sColor));
			m_MapListCtrl.InsertItem(index, pMapLay->sCLayer);
			m_MapListCtrl.SetItemText(index, 1, pMapLay->sSLayer);
			m_MapListCtrl.SetItemText(index, 2, sColor);
			m_MapListCtrl.SetItemBkColor(index, 2, rgb, false);
			m_MapListCtrl.SetItemTextColor(index, 2, CompleRgb(rgb), false);
			m_MapListCtrl.SetItemText(index, 3, sLinetype);
			m_MapListCtrl.SetItemText(index, 4, sLweight);
			index++;
		}
	}

	return TRUE;
}

BOOL StepDlg3::SetLineTypeListData(BOOL binit)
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

	m_LineTypeList.InsertItem(0, _T("CONTINUOUS"));
	m_LineTypeList.SetItemText(0, 1, _T("Solid line"));

	/*int indwg, in1, in2;
	CString str;
	for(indwg=0; indwg<m_DwgPathList.Length(); indwg++)
	{
		RgStringArray slist;
		rg_strsplit(m_DwgPathList[indwg], slist, _T(';'), false);
		if(rg_ExistFile(slist[1]))
		{	
			Acad::ErrorStatus es;
			AcDbDatabase* pDataBase = new AcDbDatabase(Adesk::kFalse);
			if(pDataBase == NULL){
				str.Format(_T("Out of Memory : %s"), rg_getFileName(slist[1]));
				AfxMessageBox(str);
				return FALSE;
			}

			if((es = pDataBase->readDwgFile(slist[1])) != Acad::eOk){
				str.Format(_T("Can't Read File : %s"), rg_getFileName(slist[1]));
				AfxMessageBox(str);
				return FALSE;
			}
			
			RgLineTypeArray LtAry;
			rg_getLineTypeList(pDataBase, &LtAry);
	
			for(in1=0; in1<LtAry.Length(); in1++)
			{
				BOOL bCheck = TRUE;
				LtAry[in1].sName.MakeUpper();
				if(LtAry[in1].sName == _T("BYBLOCK") || LtAry[in1].sName == _T("BYLAYER"))
					bCheck = FALSE;

				for(in2=0; in2<m_LineTypeList.GetItemCount(); in2++)
				{
					CString sLT = m_LineTypeList.GetItemText(in2, 0);
					if(LtAry[in1].sName == sLT)
					{
						bCheck = FALSE;
						break;
					}
				}

				if(bCheck == TRUE)
				{	
					int CNT = m_LineTypeList.GetItemCount();
					m_LineTypeList.InsertItem(CNT, LtAry[in1].sName);
					if(LtAry[in1].sDescription.IsEmpty())
						m_LineTypeList.SetItemText(CNT, 1, _T("Solid line"));
					else
					    m_LineTypeList.SetItemText(CNT, 1, LtAry[in1].sDescription);
				
				}
			}

			pDataBase->closeInput(true);

			delete pDataBase;
		}
	}*/

	return TRUE;
}

void StepDlg3::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}


BOOL StepDlg3::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN){
		if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
		{
			m_pParent->PostMessage(pMsg->message, pMsg->wParam, pMsg->lParam);
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void StepDlg3::OnNMClickListClay(NMHDR *pNMHDR, LRESULT *pResult)
{   

	//CDWordArray anDragIndexes;
	//anDragIndexes.RemoveAll();
	//POSITION pos = m_MapListCtrl.GetFirstSelectedItemPosition(); //iterator for the CListCtrl
	//while(pos) //so long as we have a valid POSITION, we keep iterating
	//{
	//	anDragIndexes.Add(m_MapListCtrl.GetNextSelectedItem(pos));
	//}

	//CString sSelCol, sSelLT, sSelLW;
	//int nSize = anDragIndexes.GetSize();
	//int index = 0;
	//
	//if(nSize == 1)
	//{
	//	sSelCol = m_MapListCtrl.GetItemText(anDragIndexes[index],2);
	//	sSelLT  = m_MapListCtrl.GetItemText(anDragIndexes[index],3);
	//	sSelLW  = m_MapListCtrl.GetItemText(anDragIndexes[index],4);

	//	rg_SetDlgData(this, IDC_EDIT_LINETYPE, sSelLT);
	//	
	//	m_iColor = rg_atoi(sSelCol);
	//	SetColor(m_BtnColor, m_iColor);

	//	rg_SetCombo(this, IDC_COMBO_LINEWEIGHT, sSelLW);
	//}

	//*pResult = 0;
}


void StepDlg3::OnNMClickListLinetype(NMHDR *pNMHDR, LRESULT *pResult)
{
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

		rg_SetDlgData(this, IDC_EDIT_LINETYPE, sSelLT);
	}
   
	*pResult = 0;
}


void StepDlg3::OnBnClickedBtnColor()
{
	if (!acedSetColorDialog(m_iColor, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnColor, m_iColor);
}

void StepDlg3::OnBnClickedBtnLinetype()
{
	UpdateData(TRUE);

	CString fname;
	CString path;
	//path =  rg_getAppPath() + _T("\\support\\*.lin");
	// 파일 다이얼로그 호출
	CFileDialog *fdlg = new CFileDialog(TRUE,_T("LIN"),NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,_T("라인 타입(*.lin)|*.lin"));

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
				//LtAry[1] = LtAry[1].Mid(LtAry[1].Find(_T("_")));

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

void StepDlg3::OnBnClickedBtnAppend()
{
	CString sSelLT, sSelLW;
	rg_GetDlgData(this, IDC_EDIT_LINETYPE, sSelLT);
	rg_GetDlgData(this, IDC_COMBO_LINEWEIGHT, sSelLW);

	if(sSelLW.IsEmpty())
	{
		AfxMessageBox(_T("선 굵기를 선택해야 합니다."));
		return;
	}

	CDWordArray anDragIndexes;
	anDragIndexes.RemoveAll();
	POSITION pos = m_MapListCtrl.GetFirstSelectedItemPosition(); //iterator for the CListCtrl
	while(pos) //so long as we have a valid POSITION, we keep iterating
	{
		anDragIndexes.Add(m_MapListCtrl.GetNextSelectedItem(pos));
	}

	int nSize = anDragIndexes.GetSize();
	int index = 0;
	
	while( index < nSize )
	{
		COLORREF rgb = AcadRgb(m_iColor);
		m_MapListCtrl.SetItemText(anDragIndexes[index],2, rg_itoa(m_iColor));
		m_MapListCtrl.SetItemBkColor(anDragIndexes[index], 2, rgb, false);
		m_MapListCtrl.SetItemTextColor(anDragIndexes[index], 2, CompleRgb(rgb), false);
		m_MapListCtrl.SetItemText(anDragIndexes[index],3, sSelLT);
		m_MapListCtrl.SetItemText(anDragIndexes[index],4, sSelLW);

		index++;
	}
	
}

BOOL StepDlg3::linetyperead(CString sPath, RgStringArray& slist)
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

void StepDlg3::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	
	m_MapListCtrl.RedrawWindow();
	m_LineTypeList.RedrawWindow();
}