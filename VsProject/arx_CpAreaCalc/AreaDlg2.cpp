// AreaDlg2.cpp : implementation file
//

#include "stdafx.h"
#include "AreaDlg2.h"
#include "AreaCalc2.h"
#include "Function.h"

#ifndef WM_ACAD_MFC_BASE
#define WM_ACAD_MFC_BASE        (1000)
#endif

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
#endif

//////////////////////////////////////////////////////////////////////////
// Modeless dialog 표시중 Unload 지원...
struct CleanUpDlg
{
	~CleanUpDlg()	{ AreaDlg2::EndDlg(); }
};
static CleanUpDlg _Instance;
//////////////////////////////////////////////////////////////////////////


AreaDlg2* AreaDlg2::m_pDlg = NULL;

// AreaDlg2 dialog

IMPLEMENT_DYNAMIC(AreaDlg2, CDialog)

AreaDlg2::AreaDlg2(CWnd* pParent /*=NULL*/)
	: CDialog(AreaDlg2::IDD, pParent)
{
	m_nDefWidth = 542;
	m_nDefHeight = 372;
}

AreaDlg2::~AreaDlg2()
{
}

void AreaDlg2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ACA_LIST, m_List);
	DDX_Text(pDX, IDC_ACA_EDIT0, m_nEdt0);
	DDX_Text(pDX, IDC_ACA_EDIT1, m_nEdt1);
	DDX_Text(pDX, IDC_ACA_EDIT2, m_nEdt2);
	DDX_Control(pDX, IDC_ACA_COMBO_TEXT, m_cmboText);
	DDX_Text(pDX, IDC_ACA_EDIT_TEXT, m_dTextSize);
	DDX_Control(pDX, IDC_ACA_COMBO0, m_cmboLayer0);
	DDX_Control(pDX, IDC_ACA_COMBO1, m_cmboLayer1);
	DDX_Control(pDX, IDC_ACA_BUTTON0, m_btnClr0);
	DDX_Control(pDX, IDC_ACA_BUTTON1, m_btnClr1);
}


BEGIN_MESSAGE_MAP(AreaDlg2, CDialog)
	ON_BN_CLICKED(IDC_ACA_BUTTON_INS, OnBnClickedAcaButtonIns)
	ON_BN_CLICKED(IDC_ACA_BUTTON_TBL, OnBnClickedAcaButtonTbl)
	ON_BN_CLICKED(IDC_ACA_BUTTON_ADD, OnBnClickedAcaButtonAdd)
	ON_BN_CLICKED(IDC_ACA_BUTTON_DEL, OnBnClickedAcaButtonDel)
	ON_BN_CLICKED(IDC_ACA_BUTTON_CLS, OnBnClickedAcaButtonCls)
	ON_BN_CLICKED(IDC_ACA_BUTTON_CAL, OnBnClickedAcaButtonCal)
	ON_BN_CLICKED(IDC_ACA_BUTTON0, OnBnClickedTcrButton0)
	ON_BN_CLICKED(IDC_ACA_BUTTON1, OnBnClickedTcrButton1)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
	ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_WM_GETMINMAXINFO()
END_MESSAGE_MAP()


// AreaDlg2 message handlers

BOOL AreaDlg2::StartDlg()
{
	CAcModuleResourceOverride resOverride;

	HWND hwndAcad = acedGetAcadFrame()->m_hWnd;
	CWnd* pWnd = CWnd::FromHandle(hwndAcad);

	if (m_pDlg==NULL)
	{
		m_pDlg = new AreaDlg2(pWnd);
		m_pDlg->Create(AreaDlg2::IDD, pWnd);
	}   	
	return m_pDlg->ShowWindow(SW_SHOW);		// 최소화시 복원을 위해..	//SW_SHOW
}

BOOL AreaDlg2::EndDlg()
{
	if (m_pDlg!=NULL)
	{
		m_pDlg->ShowWindow(SW_SHOWDEFAULT);
		BOOL bOk = m_pDlg->DestroyWindow();	
		delete m_pDlg;
		m_pDlg = NULL;
		return bOk;
	}
	return FALSE;
}


BOOL AreaDlg2::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// 창위치 로딩..
	CRect rcWin, rcCad;
	acedGetAcadDwgView()->GetWindowRect(rcCad);
	GetWindowRect(rcWin);

	//-- by iknow... 2008.4.3 --//
	//CRect rcDef(rcCad.left, rcCad.top, rcWin.Width(), rcWin.Height());
	CString strDefPos;
	strDefPos.Format(_T("(%d,%d,%d,%d)"), rcCad.top, rcCad.left, rcWin.bottom, rcWin.right);

	CString strSec = _T("DlgAreaCalc");
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;
	_LoadPro(strSec, _T("WinRect"), rcWin, strDefPos, strIni);
	MoveWindow(rcWin);

	m_List.SetExtendedStyle(LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
	m_List.EnableToolTips(FALSE);
	InitListCtrl(m_List);

	LoadProfile(TRUE);
	m_cmboLayer0.Init(m_strLayer0);
	m_cmboLayer1.Init(m_strLayer1);
	SetColor(m_cmboLayer0, m_btnClr0, m_nClr0);
	SetColor(m_cmboLayer1, m_btnClr1, m_nClr1);

	m_cmboText.setTable(AcDbTextStyleTableRecord::desc(), acdbCurDwg());
	m_cmboText.Init(m_strTextStyle);

	LoadListData();

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void AreaDlg2::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class
	UpdateData(TRUE);

	m_strTextStyle = m_cmboText.getCurSelName();
	m_strLayer0 = m_cmboLayer0.GetName();
	m_strLayer1 = m_cmboLayer1.GetName();
	LoadProfile(FALSE);

	//-- by iknow... 2007.7.24 --// 결정면적을 수정하도록 요청이 왔으나.
	// 항목 삽입, 직접 계산시만 표 갱신 하는것으로 대체..
	//UpdateList();

	EndDlg();
	//CDialog::OnOK();
}

void AreaDlg2::OnCancel()
{
	// TODO: Add your specialized code here and/or call the base class

	EndDlg();
	//CDialog::OnCancel();
}

void AreaDlg2::OnDestroy()
{
	CDialog::OnDestroy();
	// TODO: Add your message handler code here

	SaveListData();

	// 창위치 저장..
	CRect rcWin;
	GetWindowRect(rcWin);
	CString strSec = _T("DlgAreaCalc");
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;
	_SavePro(strSec, _T("WinRect"), rcWin, strIni);
}

void AreaDlg2::UpdateList()
{
	int nRet = 0;
	m_List.LockWindowUpdate();

	CString strFormat1, strFormat2;
	strFormat1.Format(_T("0.%d"), m_nEdt1);
	strFormat1 = _T('%') + strFormat1 + _T('f');
	strFormat2.Format(_T("0.%d"), m_nEdt2);
	strFormat2 = _T('%') + strFormat2 + _T('f');

	for(int i=0;i<m_List.GetItemCount();i++) 
	{
		// 산식으로, 구적치 업데이트..
		CString strFormula = m_List.GetItemText(i, 1);
		//-- by iknow... 2007.2.6 --// 산식이 비어있으면.. 구적치 모두 비움...
		if (strFormula.IsEmpty())
		{
			m_List.SetItemText(i, 2, strFormula);
			m_List.SetItemText(i, 3, strFormula);
		}
		int nOpen, nClose;
		while ((nOpen = strFormula.Find(_T('(')))!=-1)	// (...) 삭제..
			if ((nClose = strFormula.Find(_T(')'), nOpen))!=-1)
				strFormula = strFormula.Left(nOpen) + strFormula.Mid(nClose+1);
		strFormula.TrimLeft();
		strFormula.TrimRight();

		if (!strFormula.IsEmpty())	// 구적치인 경우는 제외..
		{
			CString strResult = _T("");
			if (Calc(strFormula, m_nEdt2, strResult))
				m_List.SetItemText(i, 3, strResult);
			m_List.SetItemText(i, 3, strResult);
		}

		// 구적치로, 결정면적..업데이트..
		CString strArea = m_List.GetItemText(i, 3);
		if (strArea.IsEmpty())
			m_List.SetItemText(i, 2, _T(""));
		else
		{	
			strArea.Format(strFormat1, _tstof(strArea));
			m_List.SetItemText(i, 2, strArea);
		}

		double dTotal1;	// 결정면적..
		double dTotal2;	
		CString strTitle = m_List.GetItemText(i, 0);
		if (strTitle.GetAt(0)==_T('-'))
		{
			dTotal1 = 0.0;
			dTotal2 = 0.0;
		}
		else if (strTitle.GetAt(0)==_T('*'))
		{
			TCHAR szBuf[32] = {0};
			_stprintf(szBuf, strFormat1, dTotal1);
			m_List.SetItemText(i, 2, szBuf);
			_stprintf(szBuf, strFormat2, dTotal2);
			m_List.SetItemText(i, 3, szBuf);
		}
		else
		{
			CString str1 = m_List.GetItemText(i, 2);
			if (!str1.IsEmpty())
				dTotal1 += _tstof(str1);
			CString str2 = m_List.GetItemText(i, 3);
			if (!str2.IsEmpty())
				dTotal2 += _tstof(str2);
		}
	}

	m_List.UnlockWindowUpdate();
}

BOOL AreaDlg2::Calc(LPCTSTR lpszFormula, int nPrec, CString& rStrResult)
{
	CFunction calc;
	TCHAR szbuf[_MAX_PATH] = {0};
	_tcscpy(szbuf, lpszFormula);
	double dResult = calc.Run(szbuf);

	CString strFormat;
	strFormat.Format(_T("0.%d"), nPrec);
	strFormat = _T('%') + strFormat + _T('f');
	rStrResult.Format(strFormat, dResult);

	return TRUE;
}

// 면적지정..
void AreaDlg2::OnBnClickedAcaButtonIns()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nSel = m_List.GetNextItem(-1, LVIS_SELECTED);
	if (nSel==-1)	
	{
		AfxMessageBox(_T("면적 입력할 행을 정확하게 선택하세요."));
		return;
	}
	CString strTmp = m_List.GetItemText(nSel, 0);
	if (strTmp.GetAt(0)==_T('-') || strTmp.GetAt(0)==_T('*'))		
	{
		AfxMessageBox(_T("다른행을 선택하세요."));
		return;
	}

	// modeless 대화상자에서 "-boundary" 명령 사용을 위해..
	icedPostCommand(_T("CpAreaCalcInput"));

	acedGetAcadFrame()->SetFocus();
}

void AreaDlg2::OnBnClickedAcaButtonTbl()
{
	// TODO: Add your control notification handler code here

	//-- by iknow... 2007.7.23 --// 연속클릭시 GEDIT 에러방지..
	static BOOL bEnable = TRUE;
	if (!bEnable)	return;
	bEnable = FALSE;

	UpdateData(TRUE);

	m_strTextStyle = m_cmboText.getCurSelName();
	m_strLayer0 = m_cmboLayer0.GetName();
	m_strLayer1 = m_cmboLayer1.GetName();
	LoadProfile(FALSE);

	//-- by iknow... 2007.7.24 --// 결정면적을 수정하도록 요청이 왔으나.
	// 항목 삽입, 직접 계산시만 표 갱신 하는것으로 대체..
	//UpdateList();

	SaveListData();

	acDocManager->lockDocument(acDocManager->curDocument());
	acedGetAcadFrame()->SetFocus();

	// 소멸후 unlock 진행을 위해...
	{	
		AreaCalc2 ac;
		ac.Draw();
	}

	acDocManager->unlockDocument(acDocManager->curDocument());
	SetFocus();

	bEnable = TRUE;
}

void AreaDlg2::OnBnClickedAcaButtonAdd()
{
	// TODO: Add your control notification handler code here

	// 선택된 행번호에 삽입..
	int nSel = m_List.GetNextItem(-1, LVIS_SELECTED);

	// 분류항목 에서는 삽입이 안돼도록...
	CString strTmp = m_List.GetItemText(nSel, 0);
	if (strTmp.GetAt(0)==_T('-'))		return;

	m_List.LockWindowUpdate();

	if (nSel >= 0)
	{
		m_List.InsertItem(nSel, _T(""));
		m_List.SetInPlaceEdit(nSel, 0, TRUE);
		m_List.SetInPlaceEdit(nSel, 1, TRUE);

		m_List.SetItemState(nSel+1, 0, LVNI_FOCUSED|LVIS_SELECTED);
		m_List.SetItemState(nSel, LVNI_FOCUSED|LVIS_SELECTED, LVNI_FOCUSED|LVIS_SELECTED);
	}

	m_List.UnlockWindowUpdate();
}

void AreaDlg2::OnBnClickedAcaButtonDel()
{
	// TODO: Add your control notification handler code here
	m_List.LockWindowUpdate();

	int nSel = m_List.GetNextItem(-1, LVIS_SELECTED);

	int nCount = m_List.GetItemCount();
	for(int i = 0; i < nCount; i++) 
	{
		if (!m_List.GetItemState(i, LVIS_SELECTED))		continue;

		CString strText = m_List.GetItemText(i, 0);
		if (!strText.IsEmpty() && strText.GetAt(0)==_T('*'))	continue;

		m_List.DeleteItem(i);
		i--;
	}

	m_List.SetItemState(nSel, LVNI_FOCUSED|LVIS_SELECTED, LVNI_FOCUSED|LVIS_SELECTED);

	m_List.UnlockWindowUpdate();
}

void AreaDlg2::OnBnClickedAcaButtonCls()
{
	// TODO: Add your control notification handler code here
	LoadListData(_T("DefaultData"));
}

void AreaDlg2::OnBnClickedAcaButtonCal()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	UpdateList();
}

void AreaDlg2::InitListCtrl(CXListCtrl& list)
{
	// set column width according to window rect
	CRect rect;
	list.GetWindowRect(&rect);

	//-- by iknow... 2006.3.10 --//
	const int nScrollBarWidth = 16;

	int w = rect.Width() - 2; // 전체 폭...
	int colwidths[] = {14, 56, 12, 100};
	TCHAR *	lpszHeaders[] = { _T("구분"), _T("산 식"), _T("결정면적"), _T("CAD구적치"), NULL };
	int i;
	int total_cx = 0;
	LV_COLUMN lvcolumn;
	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// add columns
	for (i = 0; ; i++)
	{
		if (lpszHeaders[i] == NULL)			break;

		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
		lvcolumn.fmt = (i==0||i==1)?LVCFMT_LEFT:LVCFMT_RIGHT;
		lvcolumn.pszText = lpszHeaders[i];
		lvcolumn.iSubItem = i;
		lvcolumn.cx = (lpszHeaders[i+1]==NULL)?w-total_cx-2-nScrollBarWidth:(w*colwidths[i])/100; 
		total_cx += lvcolumn.cx;
		list.InsertColumn(i, &lvcolumn);
	}

// 체크 박스
	// create the image list from bitmap resource
	//VERIFY(list.m_cImageList.Create(IDB_CHECKBOXES, 16, 3, RGB(255, 0, 255)));
	//list.m_HeaderCtrl.SetImageList(&list.m_cImageList);

	//// iterate through header items and attach the image list
	//HDITEM hditem;
	//for (i = 0; i < list.m_HeaderCtrl.GetItemCount(); i++)
	//{
	//	hditem.mask = HDI_IMAGE | HDI_FORMAT;
	//	list.m_HeaderCtrl.GetItem(i, &hditem);
	//	hditem.fmt |=  HDF_IMAGE;
	//	if (i == 0)
	//		hditem.iImage = XHEADERCTRL_UNCHECKED_IMAGE;
	//	else
	//		hditem.iImage = XHEADERCTRL_NO_IMAGE;
	//	list.m_HeaderCtrl.SetItem(i, &hditem);
	//}
//
	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// set the format again - must do this twice or first column does not get set
	for (i = 0; ; i++)
	{
		if (lpszHeaders[i] == NULL)			break;
		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM;
		lvcolumn.fmt = (i==0||i==1)?LVCFMT_LEFT:LVCFMT_RIGHT;
		lvcolumn.iSubItem = i;
		list.SetColumn(i, &lvcolumn);
	}
}


void AreaDlg2::LoadProfile(BOOL bLoad)
{
	CString strSec = _T("AreaDlg2");
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;

	if (bLoad)
	{
		_LoadPro(strSec, _T("Edt0"), m_nEdt0, 2, strIni);
		_LoadPro(strSec, _T("Edt1"), m_nEdt1, 2, strIni);
		_LoadPro(strSec, _T("Edt2"), m_nEdt2, 6, strIni);
		_LoadPro(strSec, _T("TextStyle"), m_strTextStyle, _T("STANDARD"), strIni);
		_LoadPro(strSec, _T("TextSize"), m_dTextSize, 2.5, strIni);
		_LoadPro(strSec, _T("Layer0"), m_strLayer0, _T("0"), strIni);
		_LoadPro(strSec, _T("Layer1"), m_strLayer1, _T("0"), strIni);
		_LoadPro(strSec, _T("Clr0"), m_nClr0, 256, strIni);
		_LoadPro(strSec, _T("Clr1"), m_nClr1, 256, strIni);
	}
	else
	{
		_SavePro(strSec, _T("Edt0"), m_nEdt0, strIni);
		_SavePro(strSec, _T("Edt1"), m_nEdt1, strIni);
		_SavePro(strSec, _T("Edt2"), m_nEdt2, strIni);
		_SavePro(strSec, _T("TextStyle"), m_strTextStyle, strIni);
		_SavePro(strSec, _T("TextSize"), m_dTextSize, strIni);
		_SavePro(strSec, _T("Layer0"), m_strLayer0, strIni);
		_SavePro(strSec, _T("Layer1"), m_strLayer1, strIni);
		_SavePro(strSec, _T("Clr0"), m_nClr0, strIni);
		_SavePro(strSec, _T("Clr1"), m_nClr1, strIni);
	}
}

void AreaDlg2::LoadListData(LPCTSTR lpszSectionName)
{
	CString strSection = (lpszSectionName)?lpszSectionName:_T("CurrentData");

	CStringArray strArray;
	CString strDataFile = acpxDataLocation(8) + _T("\\AreaCalc2.dat");
	if (!LoadSection(strDataFile, strSection, strArray))		return;

	m_List.LockWindowUpdate();
	m_List.DeleteAllItems();

	for (int i=0;i<strArray.GetSize();i++)
	{
		CStringArray strArrayLine;
		SplitSectionLine(strArray[i], strArrayLine);
		int nCol = strArrayLine.GetSize();
		if (nCol<4)	continue;

		m_List.InsertItem(i, _T(""));

		// 구분 컬럼..
		BOOL bEnableEdit = FALSE;
		TCHAR chTag;
		CString strTmp;
		strTmp = strArrayLine[0];
		if (!strTmp.IsEmpty())	
			chTag = strTmp.GetAt(0);

		bEnableEdit = (strTmp.IsEmpty())?TRUE:(chTag!=_T('*') && chTag!=_T('-'));
		m_List.SetInPlaceEdit(i, 0, bEnableEdit);

		if (chTag==_T('-'))		// 구분항목 적색으로...
			m_List.SetItemText(i, 0, strTmp, RGB(255,0,0), GetSysColor(COLOR_WINDOW));
		else
			m_List.SetItemText(i, 0, strTmp);

		BOOL bBold = (chTag==_T('*'));	// 소개항목 굵게...
		m_List.SetBold(i, 0, bBold);

		// 산식 컬럼..
		strTmp = strArrayLine[1];
		m_List.SetItemText(i, 1, strTmp);
		m_List.SetInPlaceEdit(i, 1, bEnableEdit);
		m_List.SetBold(i, 1, bBold);

		// 결정면적 컬럼..
		strTmp = strArrayLine[2];
		m_List.SetItemText(i, 2, strTmp);
		m_List.SetBold(i, 2, bBold);

		// CAD 구적치 컬럼..
		strTmp = strArrayLine[3];
		m_List.SetItemText(i, 3, strTmp);
		m_List.SetBold(i, 3, bBold);

		//-- by iknow... 2007.7.23 --// 편집 가능하도록 요청.
		m_List.SetInPlaceEdit(i, 2, TRUE);	
	}

	m_List.UnlockWindowUpdate();
}

void AreaDlg2::SaveListData(LPCTSTR lpszSectionName)
{
	CString strSection = (lpszSectionName)?lpszSectionName:_T("CurrentData");

	CStringArray strArray;
	for(int i=0;i<m_List.GetItemCount();i++) 
	{
		CString strLine(_T(""));
		for(int j=0;j<m_List.GetColumns();j++)
		{
			strLine += m_List.GetItemText(i, j);
			if (j<m_List.GetColumns()-1)
				strLine += _T("|");
		}
		strArray.Add(strLine);
	}

	CString strDataFile = acpxDataLocation(8) + _T("\\AreaCalc2.dat");
	if (!SaveSection(strDataFile, strSection, strArray))
		acutPrintf(_T("\n데이터 저장 실패! - %s"), strDataFile);
}

void AreaDlg2::SetColor(CComboLayer2& cbLayer, CAcadColorButton& bcColor, int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();
	bcColor.SetWindowText(AcadColorText(nColor, TRUE));
	if (nColor == 0) 
		bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) 
		bcColor.SetBkColor(AcadRgb(nLayerColor));
	else 
		bcColor.SetBkColor(AcadRgb(nColor));
}

void AreaDlg2::OnBnClickedTcrButton0()
{
	// TODO: Add your control notification handler code here
	int color = m_nClr0;
	int nLayerColor = m_cmboLayer0.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nClr0 = color;
	SetColor(m_cmboLayer0, m_btnClr0, m_nClr0);
}

void AreaDlg2::OnBnClickedTcrButton1()
{
	// TODO: Add your control notification handler code here
	int color = m_nClr1;
	int nLayerColor = m_cmboLayer1.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nClr1 = color;
	SetColor(m_cmboLayer1, m_btnClr1, m_nClr1);	
}

LRESULT AreaDlg2::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	if ((UINT)wParam == IDC_ACA_COMBO0) 
		SetColor(m_cmboLayer0, m_btnClr0, m_nClr0);
	else if ((UINT)wParam == IDC_ACA_COMBO1) 
		SetColor(m_cmboLayer1, m_btnClr1, m_nClr1);
	return 1L;
}

void AreaDlg2::OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI) 
{
	lpMMI->ptMinTrackSize.x = m_nDefWidth;
	lpMMI->ptMinTrackSize.y = m_nDefHeight;
	CDialog::OnGetMinMaxInfo(lpMMI);
}

void AreaDlg2::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);

	ResizeContol(cx, cy);	
}

void AreaDlg2::ResizeContol(int cx, int cy)
{
	static int nCxPrev = cx;
	static int nCyPrev = cy;
	if (nCxPrev==cx && nCyPrev==cy)		return;
	LONG lx = cx - nCxPrev;
	LONG ly = cy - nCyPrev;
	nCxPrev = cx;
	nCyPrev = cy;

	LockWindowUpdate();
	CWnd* pWndFirst = GetNextWindow(GW_CHILD);
	CWnd* pWnd = pWndFirst;
	while (pWnd)
	{
		RECT rcWnd;
		pWnd->GetWindowRect(&rcWnd);
		ScreenToClient(&rcWnd);
		UINT nID = pWnd->GetDlgCtrlID();

		if (IDC_ACA_LIST==nID)
		{
			rcWnd.right += lx;
			rcWnd.bottom += ly;
		}
		else
		{
			rcWnd.top += ly;
			rcWnd.bottom += ly;
		}
		pWnd->MoveWindow(&rcWnd, FALSE);
		pWnd = pWnd->GetNextWindow(GW_HWNDNEXT);
		if (pWnd==pWndFirst)	break;
	}
	UnlockWindowUpdate();
	Invalidate();
}






