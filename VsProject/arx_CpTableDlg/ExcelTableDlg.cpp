// ExcelTableDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Resource.h"
#include "ExcelTableDlg.h"

//#include "extDxfLib.h"

#include <io.h>
#include "excel9.h"
//#include "xl5ko32.h"
#include "ProgressWnd.h"

//#include "CpVersion.h"
//#include "ProfileFunc.h"

#define INIFILE _T("CPCFG.info")	

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern HINSTANCE _hdllInstance;

/////////////////////////////////////////////////////////////////////////////
// CExcelTableDlg dialog


CExcelTableDlg::CExcelTableDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CExcelTableDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CExcelTableDlg)
	m_bDrawTitle = FALSE;
	m_strExcelSource = _T("");
	m_nTitleRow = 0;
	m_bSelRange = FALSE;
	m_strRangeFrom = _T("");
	m_strRangeTo = _T("");
	m_dTextHeight = 0.0;
	m_dHMargin = 20.0;
	m_dVMargin = 20.0;
	m_nSheetIndex = 0;
	//}}AFX_DATA_INIT
	m_nLineColor = 256;
	m_nTextColor = 256;
//	m_bExcelOpen = FALSE;

	m_nExcelVersion = 9;

	m_pTable = NULL;
	m_pDispApp = NULL;
	pDispApp = NULL;
//	m_pDispSheet = NULL;

	DWORD dwType = CEditEx::FT_DIGIT | CEditEx::FT_ALPHA;
	m_ecRangeFrom.SetFilterType(dwType);
	m_ecRangeTo.SetFilterType(dwType);

	m_strOldSource = _T("");
}

CExcelTableDlg::~CExcelTableDlg()
{
	ResetTable();

//	if (m_pDispSheet) {
//		delete m_pDispSheet;
//	}

	if (m_pDispApp) {
		m_pDispApp->ReleaseDispatch();
		delete m_pDispApp;
	}
	if (pDispApp) {
		pDispApp->ReleaseDispatch();
		delete pDispApp;
	}
}

void CExcelTableDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CExcelTableDlg)
	DDX_Control(pDX, IDC_EDIT_RANGETO, m_ecRangeTo);
	DDX_Control(pDX, IDC_EDIT_RANGEFROM, m_ecRangeFrom);
	DDX_Control(pDX, IDC_BUTTON_EXCELOPEN, m_bcExcelOpen);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_COMBO_TEXTSTYLE, m_cbTextStyle);
	DDX_Control(pDX, IDC_BUTTON_TEXTCOLOR, m_bcTextColor);
	DDX_Control(pDX, IDC_BUTTON_LINECOLOR, m_bcLineColor);
	DDX_Check(pDX, IDC_CHECK_TITLE, m_bDrawTitle);
	DDX_Text(pDX, IDC_EDIT_EXCELSOURCE, m_strExcelSource);
	DDX_Text(pDX, IDC_EDIT_TITLEROW, m_nTitleRow);
	DDX_Check(pDX, IDC_CHECK_RANGE, m_bSelRange);
	DDX_Text(pDX, IDC_EDIT_RANGEFROM, m_strRangeFrom);
	DDX_Text(pDX, IDC_EDIT_RANGETO, m_strRangeTo);
	DDX_Text(pDX, IDC_EDIT_TEXTHEIGHT, m_dTextHeight);
	DDX_Text(pDX, IDC_EDIT_HMARGIN, m_dHMargin);
	DDX_Text(pDX, IDC_EDIT_VMARGIN, m_dVMargin);
	DDX_CBIndex(pDX, IDC_COMBO_EXCELSHEET, m_nSheetIndex);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CExcelTableDlg, CDialog)
	//{{AFX_MSG_MAP(CExcelTableDlg)
	ON_BN_CLICKED(IDC_BUTTON_EXCELBROWSE, OnButtonExcelbrowse)
	ON_BN_CLICKED(IDC_BUTTON_EXCELOPEN, OnButtonExcelopen)
	ON_BN_CLICKED(IDC_BUTTON_LINECOLOR, OnButtonLinecolor)
	ON_BN_CLICKED(IDC_BUTTON_TEXTCOLOR, OnButtonTextcolor)
	ON_BN_CLICKED(IDC_CHECK_RANGE, OnCheckRange)
	ON_BN_CLICKED(IDC_CHECK_TITLE, OnCheckTitle)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOSTYLE_SELCHANGE, OnStyleSelChanged)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CExcelTableDlg message handlers

BOOL CExcelTableDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_bcExcelOpen.SetIcon(IDI_EXCEL, 48, 48);
	m_bcExcelOpen.SetImagePos(CPoint(SXBUTTON_CENTER, 8));
	m_bcExcelOpen.SetTextPos(CPoint(SXBUTTON_CENTER, 60));
//	m_bcExcelView.SetIcon(::LoadIcon(_hdllInstance, MAKEINTRESOURCE(IDI_EXCEL)));
//	m_bcExcelView.SetIcon(IDI_EXCEL, 48, 48);
//	m_bcExcelView.SetImagePos(CPoint(SXBUTTON_CENTER, 8));
//	m_bcExcelView.SetTextPos(CPoint(SXBUTTON_CENTER, 60));

	m_cbLayer.Init();
	m_cbTextStyle.Init();
//	m_dTextHeight = m_cbTextStyle.GetHeight(); // m_dTextHeight 용도가 바뀌어서..

	LoadProfile();

	SetLineColor();
	SetTextColor();

	UpdateData(FALSE);

	InitForExcel();
	OnCheckRange();
	OnCheckTitle();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CExcelTableDlg::InitForExcel()
{
	CWaitCursor cursor;

	if (m_pDispApp) {
		m_pDispApp->ReleaseDispatch();
		delete m_pDispApp;
		m_pDispApp = NULL;
	}

	UpdateData(TRUE);
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_EXCELSHEET);
	pCombo->ResetContent();

	if (m_strExcelSource.IsEmpty() || _taccess(m_strExcelSource, 0) == -1) {	
		pCombo->EnableWindow(FALSE);
		return FALSE;
	}

//	if (m_nExcelVersion == 9) {
		m_pDispApp = new Application9;
		//if (!m_pDispApp->CreateDispatch("Excel.Application.9")) {
		if (!m_pDispApp->CreateDispatch(_T("Excel.Application"))) {	
			AfxMessageBox(_T("Excel이 설치되어 있지 않습니다."));	
			delete m_pDispApp;
			return FALSE;
		}

		((Application9*)m_pDispApp)->SetVisible(FALSE);
		((Application9*)m_pDispApp)->SetUserControl(FALSE);

		COleVariant VOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);
		Workbook9 objBook;
		Workbooks9 objBooks;
		Worksheets9 objSheets;
		Worksheet9 objSheet;
		
		objBooks = ((Application9*)m_pDispApp)->GetWorkbooks();
		objBook = objBooks.Open(m_strExcelSource,
			VOptional, COleVariant((short)TRUE), VOptional, VOptional, VOptional, VOptional,
			VOptional, VOptional, VOptional, VOptional, VOptional, VOptional);
		objSheets = objBook.GetWorksheets();

		long lCount = objSheets.GetCount();
		for (short i=1; i<=lCount; i++) {
			objSheet = objSheets.GetItem(COleVariant(i));
			pCombo->AddString(objSheet.GetName());
		}
		
		objSheet = ((Application9*)m_pDispApp)->GetActiveSheet();
		//m_strExcelSheet = objSheet.GetName();
		m_nSheetIndex = pCombo->FindString(-1, objSheet.GetName());

	//	if (m_pDispSheet) {
	//		delete m_pDispSheet;
	//		m_pDispSheet = NULL;
	//	}
	//	objSheet.m_bAutoRelease = FALSE;
	//	m_pDispSheet = new Worksheet9(objSheet.m_lpDispatch);
//	}
/*	else if (m_nExcelVersion == 10) {
		m_pDispApp = new Application10;
		if (!m_pDispApp->CreateDispatch("Excel.Application.10")) {
			AfxMessageBox("Excel 파일을 읽을 수 없습니다.");
			delete m_pDispApp;
			return FALSE;
		}

		((Application10*)m_pDispApp)->SetVisible(COleVariant((short)FALSE));

		COleVariant VOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);
		Workbook10 objBook;
		Workbooks10 objBooks;
		Worksheets10 objSheets;
		Worksheet10 objSheet;

		VARIANT vBooks = ((Application10*)m_pDispApp)->Workbooks(VOptional);
		objBooks = vBooks.pdispVal;
		VARIANT vSource;
		vSource.vt = VT_BSTR;
		vSource.bstrVal = m_strExcelSource.AllocSysString();
		VARIANT vBook = objBooks.Open(vSource,
			VOptional, VOptional, VOptional, VOptional, VOptional, VOptional,
			VOptional, VOptional, VOptional, VOptional, VOptional);//, VOptional);
		::SysFreeString(vSource.bstrVal);
		objBook = vBook.pdispVal;
		VARIANT vSheets = objBook.Worksheets(VOptional);
		objSheets = vSheets.pdispVal;

		VARIANT vCount = objSheets.GetCount();
		for (short i=1; i<=vCount.lVal; i++) {
			VARIANT vSheet = objSheets.Item(COleVariant(i));
			objSheet = vSheet.pdispVal;
			VARIANT vName = objSheet.GetName();
			CString temp = vName.bstrVal;
			::SysFreeString(vName.bstrVal);
			pCombo->AddString(temp);
		}

		VARIANT vSheet = ((Application10*)m_pDispApp)->GetActiveSheet();
		objSheet = vSheet.pdispVal;
		VARIANT vSName = objSheet.GetName();
		m_strExcelSheet = vSName.bstrVal;
		::SysFreeString(vSName.bstrVal);

	//	if (m_pDispSheet) {
	//		delete m_pDispSheet;
	//		m_pDispSheet = NULL;
	//	}
	//	objSheet.m_bAutoRelease = FALSE;
	//	m_pDispSheet = new Worksheet10(objSheet.m_lpDispatch);
	}*/

	pCombo->EnableWindow(TRUE);

	UpdateData(FALSE);
	return TRUE;
}

void CExcelTableDlg::SetLineColor()
{
	int nLayerColor = m_cbLayer.GetSelLayerColor();
//	GetLayerColor(byLayer, byBlock);

	m_bcLineColor.SetWindowText(AcadColorText(m_nLineColor, TRUE));

	if (m_nLineColor == 256) m_bcLineColor.SetBkColor(AcadRgb(nLayerColor));
//	else if (m_nLineColor == 0) m_bcLineColor.SetBkColor(AcadRgb(m_nBlockColor));
	else m_bcLineColor.SetBkColor(AcadRgb(m_nLineColor));
}

void CExcelTableDlg::SetTextColor()
{
	int nLayerColor = m_cbLayer.GetSelLayerColor();
//	GetLayerColor(byLayer, byBlock);

	m_bcTextColor.SetWindowText(AcadColorText(m_nTextColor, TRUE));

	if (m_nTextColor == 256) m_bcTextColor.SetBkColor(AcadRgb(nLayerColor));
//	else if (m_nLineColor == 0) m_bcLineColor.SetBkColor(AcadRgb(m_nBlockColor));
	else m_bcTextColor.SetBkColor(AcadRgb(m_nTextColor));
}

void CExcelTableDlg::OnButtonExcelbrowse() 
{
	struct resbuf *pRb = ads_newrb(RTSTR);
	if (ads_getfiled(_T("Excel 파일 선택"), m_strOldSource, _T("xls"), 2, pRb) != RTNORM) {	
		ads_relrb(pRb);
		return;
	}
	m_strExcelSource = pRb->resval.rstring;
	ads_relrb(pRb);

	UpdateData(FALSE);

	InitForExcel();
}

void CExcelTableDlg::OnButtonExcelopen() 
{
	UpdateData(TRUE);

	if (!m_pDispApp) {
		AfxMessageBox(_T("먼저 Excel 파일을 선택하시기 바랍니다."));	
		return;
	}

//	static COleDispatchDriver* pDispApp = NULL;

//	if (m_nExcelVersion == 9) {
		Workbook9 objBook;
		Worksheets9 objSheets;
		Worksheet9 objSheet;

		if (pDispApp && ((Application9*)pDispApp)->GetActiveWorkbook()) {
			objBook = ((Application9*)pDispApp)->GetActiveWorkbook();
		} else {
			if (pDispApp) {
				pDispApp->ReleaseDispatch();
				delete pDispApp;
			}

			pDispApp = new Application9;
			pDispApp->CreateDispatch(_T("Excel.Application"));	

			COleVariant VOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);			
			Workbooks9 objBooks = ((Application9*)pDispApp)->GetWorkbooks();
			objBook = objBooks.Open(m_strExcelSource,
				VOptional, COleVariant((short)TRUE), VOptional, VOptional, VOptional, VOptional,
				VOptional, VOptional, VOptional, VOptional, VOptional, VOptional);
		}

		((Application9*)pDispApp)->SetVisible(TRUE);
		((Application9*)pDispApp)->SetUserControl(FALSE);

		objSheets = objBook.GetSheets();
		objSheet = objSheets.GetItem(COleVariant(short(m_nSheetIndex+1)));
		objSheet.Activate();
//	}

/*	if (m_nExcelVersion == 9) {
		if (m_bExcelOpen) {
			((Application9*)m_pDispApp)->SetVisible(FALSE);
			m_bcExcelOpen.SetWindowText("Excel 열기");
			m_bExcelOpen = FALSE;
		} else {
			((Application9*)m_pDispApp)->SetVisible(TRUE);
		//	((Worksheet9*)m_pDispSheet)->Activate();
			m_bcExcelOpen.SetWindowText("Excel 닫기");
			m_bExcelOpen = TRUE;
		}
	}
	else if (m_nExcelVersion == 10) {
		if (m_bExcelOpen) {
			((Application10*)m_pDispApp)->SetVisible(COleVariant((short)FALSE));
			m_bcExcelOpen.SetWindowText("Excel 열기");
			m_bExcelOpen = FALSE;
		} else {
			((Application10*)m_pDispApp)->SetVisible(COleVariant((short)TRUE));
			((Worksheet10*)m_pDispSheet)->Activate();
			m_bcExcelOpen.SetWindowText("Excel 닫기");
			m_bExcelOpen = TRUE;
		}
	}*/
}

LRESULT CExcelTableDlg::OnStyleSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;

	if ((UINT)wParam == IDC_COMBO_TEXTSTYLE) {
	//	m_strTextStyle = m_cbTextStyle.GetStyleName();
		m_dTextHeight = m_cbTextStyle.GetHeight();

		UpdateData(FALSE);
	}

	return 1L;
}

LRESULT CExcelTableDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{
	if ((UINT)wParam == IDC_COMBO_LAYER) {
	//	m_strLayer = m_cbLayer.GetName();
		int nLayerColor = m_cbLayer.GetSelLayerColor();

		m_bcLineColor.SetBkColor(AcadRgb(nLayerColor));
		m_bcLineColor.SetWindowText(_T("ByLayer"));
		m_nLineColor = 256;
		m_bcTextColor.SetBkColor(AcadRgb(nLayerColor));
		m_bcTextColor.SetWindowText(_T("ByLayer"));
		m_nTextColor = 256;
	}

	return 1L;
}

void CExcelTableDlg::OnButtonLinecolor() 
{
	int color = m_nLineColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;
//	if (!ColorSelect((UINT&)color, TRUE, nLayerColor, m_nBlockColor)) return;

	m_nLineColor = color;
	SetLineColor();
}

void CExcelTableDlg::OnButtonTextcolor() 
{
	int color = m_nTextColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;
//	if (!ColorSelect((UINT&)color, TRUE, nLayerColor, m_nBlockColor)) return;

	m_nTextColor = color;
	SetTextColor();
}

void CExcelTableDlg::OnCheckRange() 
{
	UpdateData(TRUE);

	GetDlgItem(IDC_EDIT_RANGEFROM)->EnableWindow(m_bSelRange);
	GetDlgItem(IDC_EDIT_RANGETO)->EnableWindow(m_bSelRange);
}

void CExcelTableDlg::OnCheckTitle() 
{
	UpdateData(TRUE);

	GetDlgItem(IDC_EDIT_TITLEROW)->EnableWindow(m_bDrawTitle);
}

void CExcelTableDlg::OnOK() 
{
	if (m_strExcelSource.IsEmpty()) {
		MessageBox(_T("Excel 파일을 선택하시기 바랍니다."), _T("Excel2Table"));
		return;
	}

//-- by iknow... 2003.10.08 --//
//	이전 사용 파일 명을 불러오는 관계로 파일이 없을경우 생기는 오류 방지.
	if (!m_pDispApp) {
		AfxMessageBox(_T("Excel 파일이 바르지 않습니다. 다시 선택하시기 바랍니다."));	
		return;
	}

	if (!PutToTable()) {
		ResetTable();
		return;
	}

	SaveProfile();

	COleVariant VOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	if (pDispApp) {
	//	if (m_nExcelVersion == 9) {
			Workbook9 objBook = ((Application9*)pDispApp)->GetActiveWorkbook();
			if (objBook.m_lpDispatch)
				objBook.Close(COleVariant((short)FALSE), VOptional, VOptional);

			((Application9*)pDispApp)->Quit();
	//	}
	}

	if (m_pDispApp) {
	//	if (m_nExcelVersion == 9) {
			//Workbook9 objBook = ((Worksheet9*)m_pDispSheet)->GetParent();
			Workbook9 objBook = ((Application9*)m_pDispApp)->GetActiveWorkbook();
			if (objBook.m_lpDispatch)
				objBook.Close(COleVariant((short)FALSE), VOptional, VOptional);

			((Application9*)m_pDispApp)->Quit();
	//	}
	/*	else if (m_nExcelVersion == 10) {
			VARIANT vBook = ((Worksheet10*)m_pDispSheet)->GetParent();
			Workbook10 objBook = vBook.pdispVal;
			objBook.Close(COleVariant((short)FALSE), VOptional, VOptional);

			((Application10*)m_pDispApp)->Quit();
		}*/

		m_pDispApp->ReleaseDispatch();
		delete m_pDispApp;
		m_pDispApp = NULL;
	}

	CDialog::OnOK();
}

void CExcelTableDlg::OnCancel() 
{
	COleVariant VOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	if (pDispApp) {
	//	if (m_nExcelVersion == 9) {
			Workbook9 objBook = ((Application9*)pDispApp)->GetActiveWorkbook();
			if (objBook.m_lpDispatch)
					objBook.Close(COleVariant((short)FALSE), VOptional, VOptional);

			((Application9*)pDispApp)->Quit();
	//	}
	}

	if (m_pDispApp) {
	//	if (m_nExcelVersion == 9) {
			//Workbook9 objBook = ((Worksheet9*)m_pDispSheet)->GetParent();
			Workbook9 objBook = ((Application9*)m_pDispApp)->GetActiveWorkbook();
			if (objBook.m_lpDispatch)
				objBook.Close(COleVariant((short)FALSE), VOptional, VOptional);

			((Application9*)m_pDispApp)->Quit();
	//	}
	/*	else if (m_nExcelVersion == 10) {
			VARIANT vBook = ((Worksheet10*)m_pDispSheet)->GetParent();
			Workbook10 objBook = vBook.pdispVal;
			objBook.Close(COleVariant((short)FALSE), VOptional, VOptional);

			((Application10*)m_pDispApp)->Quit();
		}*/

		m_pDispApp->ReleaseDispatch();
		delete m_pDispApp;
		m_pDispApp = NULL;
	}

	CDialog::OnCancel();
}

BOOL CExcelTableDlg::ResetTable()
{
	if (!m_pTable) return FALSE;

	int nRow = m_pTable->GetSize();
	if (nRow < 1) return FALSE;

	for (int j=0; j<nRow; j++) {
		ladoRecord *pRec = m_pTable->GetAt(j);
		for (int i=0; i<pRec->GetSize(); i++) {
			if (pRec->GetAt(i)->pRbXData) ads_relrb(pRec->GetAt(i)->pRbXData);
			delete pRec->GetAt(i);	
		}
		pRec->RemoveAll();
		delete pRec;
	}

	m_pTable->RemoveAll();

	return TRUE;
}

BOOL CExcelTableDlg::PutToTable()
{
	UpdateData(TRUE);

	if (!m_pTable) {
		AfxMessageBox(_T("표 자료 추출 오류!"));	
		return FALSE;
	}

	double dHeight = m_dTextHeight>0 ? m_dTextHeight : 1.0;
	AcDbObjectId idStyle;
	idStyle.setFromOldId((LONG_PTR)m_cbTextStyle.GetItemData(m_cbTextStyle.GetCurSel())); // 2007.1 x64 Migration

//	if (m_nExcelVersion == 9) {
		Workbook9 objBook;
		Worksheets9 objSheets;
		Worksheet9 objSheet;
		Range9 objRange;

		objBook = ((Application9*)m_pDispApp)->GetActiveWorkbook();
		if (!objBook.m_lpDispatch) return FALSE;
		objSheets = objBook.GetSheets();
		objSheet = objSheets.GetItem(COleVariant(short(m_nSheetIndex+1)));

		if (m_bSelRange) {
			if (m_strRangeFrom.IsEmpty() || m_strRangeTo.IsEmpty()) {
				AfxMessageBox(_T("범위 값을 올바로 입력하십시요."));	
				return FALSE;
			}

			VARIANT vCell1, vCell2;
			vCell1.vt = VT_BSTR;
			vCell2.vt = VT_BSTR;
			vCell1.bstrVal = m_strRangeFrom.AllocSysString();
			vCell2.bstrVal = m_strRangeTo.AllocSysString();

			//objRange = ((Worksheet9*)m_pDispSheet)->GetRange(vCell1, vCell2);
			objRange = objSheet.GetRange(vCell1, vCell2);

			::SysFreeString(vCell1.bstrVal);
			::SysFreeString(vCell2.bstrVal);
		}
		//else objRange = ((Worksheet9*)m_pDispSheet)->GetUsedRange();
		else objRange = objSheet.GetUsedRange();

		Range9 objRow, objCol;
		objRow = objRange.GetRows();
		objCol = objRange.GetColumns();
		long lRow = objRow.GetCount();
		long lCol = objCol.GetCount();

		CProgressWnd wnd;
		//wnd.GoModal("표 자료 추출 작업중..");
		wnd.Create(CWnd::FromHandle(adsw_acadMainWnd()), _T("표 자료 추출 작업중.."));	
		wnd.SetRange(0, lRow);

		Range9 objCell;
		Font9 objFont;
		for (short i=1; i<=lRow; i++) {
			ladoRecord* pRec = new ladoRecord;

			for (short j=1; j<=lCol; j++) {
				VARIANT vCell = objRange.GetItem(COleVariant(i), COleVariant(j));
				objCell = vCell.pdispVal;
				VARIANT vValue = objCell.GetValue();
				VARIANT vHAlign = objCell.GetHorizontalAlignment();
				VARIANT vVAlign = objCell.GetVerticalAlignment();
			//	VARIANT vHeight = objCell.GetHeight();
				objFont = objCell.GetFont();
				VARIANT vHeight = objFont.GetSize();
				//VARIANT vColor = objFont.GetColorIndex();
				VARIANT vColor = objFont.GetColor();
				COLORREF cColor = (DWORD)vColor.dblVal;

				ladoCell* pCell = new ladoCell;
				pCell->strData = Gen2String(&vValue);
				pCell->nHAlign = GenHAlign(&vHAlign);
				pCell->nVAlign = GenVAlign(&vVAlign);
				pCell->dHeight = vHeight.dblVal * dHeight;
				pCell->idStyle = idStyle;
				pCell->strLayer = m_cbLayer.GetName();
				pCell->nColor = m_nTextColor;
				//pCell->nColor = RgbAcad(cColor);
				pCell->pRbXData = NULL;

				pRec->Add(pCell);
			}

			m_pTable->Add(pRec);

			wnd.SetPos(i);

			wnd.PeekAndPump();
			if (wnd.Cancelled()) return FALSE;
		}
//	}
/*	else if (m_nExcelVersion == 10) {
		Range10 objRange;
		if (m_bSelRange) {
			VARIANT vCell1, vCell2;
			vCell1.vt = VT_BSTR;
			vCell2.vt = VT_BSTR;
			vCell1.bstrVal = m_strRangeFrom.AllocSysString();
			vCell2.bstrVal = m_strRangeTo.AllocSysString();

			VARIANT vRange = ((Worksheet10*)m_pDispSheet)->Range(vCell1, vCell2);
			objRange = vRange.pdispVal;

			::SysFreeString(vCell1.bstrVal);
			::SysFreeString(vCell2.bstrVal);
		}
		else {
			VARIANT vRange = ((Worksheet10*)m_pDispSheet)->GetUsedRange();
			objRange = vRange.pdispVal;
		}

		Range10 objRow, objCol;
		VARIANT vRow = objRange.Rows(COleVariant((short)1));
		objRow = vRow.pdispVal;
		VARIANT vCol = objRange.Columns(COleVariant((short)1));
		objCol = vCol.pdispVal;
		VARIANT lRow = objRow.GetCount();
		VARIANT lCol = objCol.GetCount();

		Range10 objCell;
		for (short i=1; i<=lRow.lVal; i++) {
			ladoRecord* pRec = new ladoRecord;

			for (short j=1; j<=lCol.lVal; j++) {
				VARIANT vCell = objRange.Item(COleVariant(i), COleVariant(j));
				objCell = vCell.pdispVal;
				VARIANT vValue = objCell.GetValue();
				VARIANT vAlign = objCell.GetHorizontalAlignment();
				VARIANT vHeight = objCell.GetHeight();

				ladoCell* pCell = new ladoCell;
				pCell->strData = Gen2String(&vValue);
				pCell->nAlign = GenAlign(&vAlign);
				pCell->dHeight = vHeight.dblVal * dHeight;
				pCell->idStyle.setFromOldId((long)m_cbTextStyle.GetItemData(m_cbTextStyle.GetCurSel()));
				pCell->strLayer = m_cbLayer.GetName();
				pCell->nColor = m_nTextColor;
				pCell->pRbXData = NULL;

				pRec->Add(pCell);
			}

			m_pTable->Add(pRec);
		}
	}*/

	return TRUE;
}

CString CExcelTableDlg::Gen2String(VARIANT* pVar)
{
	CString strResult;

	switch (V_VT(pVar)) {
	case VT_I4:
		strResult.Format(_T("%d"), V_I4(pVar));	
		break;
	case VT_R8:
		strResult.Format(_T("%.12g"), V_R8(pVar));	
		break;
	case VT_BSTR:
		strResult = V_BSTR(pVar);
		::SysFreeString(V_BSTR(pVar));
		{
			int nIndex = strResult.Find(_T("Φ"));	
			if (nIndex != -1) {
				LPTSTR buf = new TCHAR[strResult.GetLength()+4];
				_stprintf(buf, _T("%s%%%%c%s"), strResult.Left(nIndex), strResult.Mid(nIndex+sizeof(_T("Φ"))));	
				strResult = buf;
				delete [] buf;
			}
		}
		break;
	case VT_EMPTY:
		break;
	}

	return strResult;
}

long CExcelTableDlg::GenHAlign(VARIANT* pAlign)
{
	if (V_VT(pAlign) != VT_I4) return 0;

	switch (V_I4(pAlign)) {
	case 1l: return 0; // default
	case -4131l: return 0; // left
	case -4108l: return 1; // center
	case -4152l: return 2; // right
	default: return 0;
	}
}

long CExcelTableDlg::GenVAlign(VARIANT* pAlign)
{
	if (V_VT(pAlign) != VT_I4) return 0;

	switch (V_I4(pAlign)) {
	//case -4107l: return 1; // bottom
	case -4107l: return 0; // bottom
	case -4108l: return 2; // vertmid
	case -4160l: return 3; // top
	default: return 0;
	}
}

BOOL CExcelTableDlg::LoadProfile()
{
	CString inifile = acpxDataLocation(8) + _T("\\") + INIFILE;	
	if (_taccess(inifile, 0) == -1) return FALSE;		

	TCHAR section[50] = _T("EXCELTABLEDLG");		
	TCHAR buf[64] = {0};

	_LoadPro(section, _T("TEXT_STYLE"), buf, _T("Standard"), inifile);	
	m_cbTextStyle.SelectString(-1, buf);
	_LoadPro(section, _T("TEXT_HEIGHT"), m_dTextHeight, m_dTextHeight, inifile); // "" 
	_LoadPro(section, _T("HOR_MARGIN"), m_dHMargin, m_dHMargin, inifile); 
	_LoadPro(section, _T("VER_MARGIN"), m_dVMargin, m_dVMargin, inifile); 
	_LoadPro(section, _T("LAYER"), buf, _T("0"), inifile); 
	m_cbLayer.SelectString(-1, buf);
	_LoadPro(section, _T("LINE_COLOR"), m_nLineColor, m_nLineColor, inifile); 
	_LoadPro(section, _T("TEXT_COLOR"), m_nTextColor, m_nTextColor, inifile); 

	_LoadPro(section, _T("LASTSOURCE"), m_strOldSource, _T(""), inifile); 
//-- by iknow... 2003.10.08 --//
//	이전 사용값이 안남아 있는 오류 수정. 전 사용값 저장.
	m_strExcelSource = m_strOldSource;

	return TRUE;
}

BOOL CExcelTableDlg::SaveProfile()
{
	CString inifile = acpxDataLocation(8) + _T("\\") + INIFILE; 

	TCHAR section[50] = _T("EXCELTABLEDLG"); 
	TCHAR buf[64] = {0};

	_tcscpy(buf, m_cbTextStyle.GetStyleName()); 
	_SavePro(section, _T("TEXT_STYLE"), buf, inifile); 
	_SavePro(section, _T("TEXT_HEIGHT"), m_dTextHeight, inifile); // "" 
	_SavePro(section, _T("HOR_MARGIN"), m_dHMargin, inifile); 
	_SavePro(section, _T("VER_MARGIN"), m_dVMargin, inifile); 
	_tcscpy(buf, m_cbLayer.GetName()); 
	_SavePro(section, _T("LAYER"), buf, inifile); 
	_SavePro(section, _T("LINE_COLOR"), m_nLineColor, inifile); 
	_SavePro(section, _T("TEXT_COLOR"), m_nTextColor, inifile); 

	_SavePro(section, _T("LASTSOURCE"), m_strExcelSource, inifile); 

	return TRUE;
}
