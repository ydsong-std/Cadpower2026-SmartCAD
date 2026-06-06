// InfoPrintView.cpp : implementation file
//
#include "stdafx.h"
#include "InfoPrintView.h"
#include "ConfigDlg.h"
#include "TextDlg.h"
#include "Utility.h"

extern tROOMRECORD	*pDATA;

/////////////////////////////////////////////////////////////////////////////
// Printing Dialog

class CInfoPrintingDlg : public CDialog
{
public:
	//{{AFX_DATA(CInfoPrintingDlg)
	enum { IDD = AFX_IDD_PRINTDLG };
	//}}AFX_DATA
	CInfoPrintingDlg::CInfoPrintingDlg(CWnd* pParent)
		{
			Create(CInfoPrintingDlg::IDD, pParent);      // modeless !
		}
	virtual ~CInfoPrintingDlg() { }

	virtual BOOL OnInitDialog();
	virtual void OnCancel();

protected:

};

BOOL CInfoPrintingDlg::OnInitDialog()
{
	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	SetWindowText(AfxGetAppName());
	CenterWindow();
	return CDialog::OnInitDialog();
}

void CInfoPrintingDlg::OnCancel()
{
	CDialog::OnCancel();
}
/////////////////////////////////////////////////////////////////////////////
// CInfoPrintView

IMPLEMENT_DYNCREATE(CInfoPrintView, CView)

CInfoPrintView::CInfoPrintView()
{
	m_font.CreateFont(16*6, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
		DEFAULT_PITCH|FF_DONTCARE, _T("굴림"));

	m_pen.CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
	m_date = _T("");
	m_writer = _T("");

	m_OffsetLeft = 200;
	m_OffsetRight = 100;
	m_OffsetTop = 800;
	m_OffsetColumn = 50;
	m_RowBlankSpace = 10;
	m_HorizRes = 0;
	m_VertRes = 0;
	
}

CInfoPrintView::~CInfoPrintView()
{
	m_font.DeleteObject();
	m_pen.DeleteObject();
}


BEGIN_MESSAGE_MAP(CInfoPrintView, CView)
	//{{AFX_MSG_MAP(CInfoPrintView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInfoPrintView drawing

void CInfoPrintView::OnDraw(CDC* pDC)
{
	
}

/////////////////////////////////////////////////////////////////////////////
// CInfoPrintView diagnostics

#ifdef _DEBUG
void CInfoPrintView::AssertValid() const
{
	CView::AssertValid();
}

void CInfoPrintView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CInfoPrintView message handlers


void CInfoPrintView::SetInfoPrintView(int ReportType, tFILELIST<tROOMRECORD> mDataList)
{

	m_ReportType = ReportType; //CurrentData
	m_DataList = mDataList;

}

void CInfoPrintView::Printing()
{
	// get default print info
	CPrintInfo printInfo;
	ASSERT(printInfo.m_pPD != NULL);    // must be set

	//Page 설정 부분과 파일 출력을 숨기게 한다.
	printInfo.m_pPD->m_pd.Flags |= PD_HIDEPRINTTOFILE | PD_NOPAGENUMS;
	if (OnPreparePrinting(&printInfo))
	{
		// hDC must be set (did you remember to call DoPreparePrinting?)
		ASSERT(printInfo.m_pPD->m_pd.hDC != NULL);

		DOCINFO docInfo;
		memset(&docInfo, 0, sizeof(DOCINFO));
		docInfo.cbSize = sizeof(DOCINFO);
		docInfo.lpszDocName = _T("CADPOWER 건축 마감재료 출력");
		CString strPortName;
		int nFormatID;
		docInfo.lpszOutput = NULL;
		strPortName = printInfo.m_pPD->GetPortName();
		nFormatID = AFX_IDS_PRINTONPORT;

		// setup the printing DC
		CDC dcPrint;
		dcPrint.Attach(printInfo.m_pPD->m_pd.hDC);  // attach printer dc
		dcPrint.m_bPrinting = TRUE;
		OnBeginPrinting(&dcPrint, &printInfo);

		// disable main window while printing & init printing status dialog
		AfxGetMainWnd()->EnableWindow(FALSE);
		CInfoPrintingDlg dlgPrintStatus(this);

		dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_DOCNAME, 
									  _T("CADPOWER 건축 마감재료 출력"));

		dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_PRINTERNAME,
									  printInfo.m_pPD->GetDeviceName());
		CString strTemp;
		AfxFormatString1(strTemp, nFormatID, strPortName);
		dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_PORTNAME, strTemp);

		dlgPrintStatus.ShowWindow(SW_SHOW);
		dlgPrintStatus.UpdateWindow();

		// start document printing process
		if (dcPrint.StartDoc(&docInfo) == SP_ERROR)
		{
			// enable main window before proceeding
			AfxGetMainWnd()->EnableWindow(TRUE);

			// cleanup and show error message
			OnEndPrinting(&dcPrint, &printInfo);
			dlgPrintStatus.DestroyWindow();
			dcPrint.Detach();   // will be cleaned up by CPrintInfo destructor
			AfxMessageBox(AFX_IDP_FAILED_TO_START_PRINT);
			return;
		}

		////////////////출력///////////////////////
		m_rect.DeflateRect(10, 10);
		printInfo.m_nCurPage = 1;
		
		long Height;

		OnPrepareDC(&dcPrint, &printInfo);
		MyPrepareDC(&dcPrint);
		// write current page
		dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_PAGENUM, _T("건축 마감재료 출력"));
		// set up drawing rect to entire page (in logical coordinates)
		printInfo.m_rectDraw.SetRect(0, 0, 
			dcPrint.GetDeviceCaps(HORZRES),
			dcPrint.GetDeviceCaps(VERTRES));
		Height = printInfo.m_rectDraw.Height();
		
		m_rate =  (double)Height / 6778;
		m_rect.SetRect(0, 0, (int)(4672*m_rate), (int)(6778*m_rate)); //MM_TEXT
	
		m_HorizRes = dcPrint.GetDeviceCaps(HORZRES);
		m_VertRes = dcPrint.GetDeviceCaps(VERTRES) - m_OffsetTop;

		TEXTMETRIC tm;
		dcPrint.GetTextMetrics(&tm);
		m_TextRowHeight = tm.tmHeight + tm.tmExternalLeading + m_RowBlankSpace;
		SetColumnWidth(&dcPrint);

		dcPrint.DPtoLP(&printInfo.m_rectDraw);

		////////////////////////////////////////////
		PrintCpFinTexTList(&dcPrint, &printInfo);
		////////////////////////////////////////////

		dcPrint.EndDoc();
		AfxGetMainWnd()->EnableWindow();    // enable main window

		OnEndPrinting(&dcPrint, &printInfo);    // clean up after printing
		dlgPrintStatus.DestroyWindow();

		dcPrint.Detach();   // will be cleaned up by CPrintInfo destructor
	}
}

BOOL CInfoPrintView::OnPreparePrinting(CPrintInfo* pInfo) 
{
	//return CView::OnPreparePrinting(pInfo);
	return CView::DoPreparePrinting(pInfo);
}

void CInfoPrintView::MyPrepareDC(CDC * pDC)
{
	//default MM_TEXT mode
	pDC->SetMapMode(MM_TEXT);
	m_rect.SetRect(0, 0, 4672, 6778); //MM_TEXT
	pDC->SelectStockObject(NULL_BRUSH);
}

void CInfoPrintView::Line(CDC * pDC, int sx, int sy, int ex, int ey)
{
	pDC->MoveTo(sx, sy);
	pDC->LineTo(ex, ey);
}

void CInfoPrintView::DefaultFont()
{
	LOGFONT logfont;

	m_font.GetLogFont(&logfont);
	logfont.lfHeight = (int)(16*6*m_rate);
	logfont.lfWeight = FW_NORMAL;
	m_font.DeleteObject();
	m_font.CreateFontIndirect(&logfont);
}

void CInfoPrintView::SetFontSize(int Height)
{
	LOGFONT logfont;

	m_font.GetLogFont(&logfont);
	logfont.lfHeight = Height;
	m_font.DeleteObject();
	m_font.CreateFontIndirect(&logfont);
}

void CInfoPrintView::SetDate(CString str)
{
	m_date = str;
}

void CInfoPrintView::SetWriter(CString str)
{
	m_writer = str;
}

void CInfoPrintView::SetCompany(CString Company)
{
	m_company = Company;
}


void CInfoPrintView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	LPDEVMODE mode = pInfo->m_pPD->GetDevMode();
	mode->dmOrientation = DMORIENT_PORTRAIT;

	pDC->ResetDC(mode);

	CView::OnBeginPrinting(pDC, pInfo);
}

void CInfoPrintView::SetFontBoldOnOff(bool value)
{
	LOGFONT logfont;

	m_font.GetLogFont(&logfont);
	if (value) 
		logfont.lfWeight = FW_BOLD;
	else logfont.lfWeight = FW_NORMAL;
	m_font.DeleteObject();
	m_font.CreateFontIndirect(&logfont);
}

////////////////////////////////////////////////////////////////////////////////


//***********************************************************************
void CInfoPrintView::PrintCpFinTexTList(CDC* pDC, CPrintInfo* pInfo)
{
	/////////Graphic Init/////////////////////////////
	CPen *oldpen; CFont *oldfont;
	UINT oldalign;
	oldpen = pDC->SelectObject(&m_pen);
	oldfont = pDC->SelectObject(&m_font);
	oldalign = pDC->SetTextAlign(TA_LEFT);
	//////////////////////////////////////////////////

	int bkres, rmres;
	pInfo->m_nCurPage = 1;
	m_LineNo = 0;

	switch (m_ReportType) {

	case 0:
		pDC->StartPage();
		DrawPrintHead(pDC, pInfo);
		PrintRoomData(pDC, pInfo, pDATA);
		pDC->EndPage();
		break;

	case 1:
		pDC->StartPage();
		DrawPrintHead(pDC, pInfo);

		tROOMRECORD *data;
		data = m_DataList.Top();
		while (data) {
			PrintRoomData(pDC, pInfo, data);
			bkres = m_BlockLineCount * m_TextRowHeight;
			rmres = m_VertRes - (m_OffsetTop + (m_LineNo+1) * m_TextRowHeight);
			if (rmres < bkres) {
				pDC->EndPage();
				m_LineNo = 0;
				pInfo->m_nCurPage++;
				pDC->StartPage();
				DrawPrintHead(pDC, pInfo);
			}
			data = m_DataList.Next();
		}
		pDC->EndPage();

		break;
	
	}

	////// Delete Graphic Info /////////////////////////
	pDC->SelectObject(oldpen);
	pDC->SelectObject(oldfont);
	pDC->SetTextAlign(oldalign);
	////////////////////////////////////////////////////

}
//************************************************************************
void CInfoPrintView::DrawPrintHead(CDC *pDC, CPrintInfo* pInfo)
{
	SYSTEMTIME st;
	int x, y;
	CString title;

	GetLocalTime(&st);

	x = m_OffsetLeft + m_OffsetColumn;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	title.Format(_T("제목명 : %s 실내마감재료표"), pCFG.getProject());	
	pDC->TextOut(x, y, title);
	m_LineNo++;

	x = m_OffsetLeft + m_OffsetColumn;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	title.Format(_T("보고일 : %d년 %d월 %d일. %d시 %d분"),	
		st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);
	pDC->TextOut(x, y, title);

	title.Format(_T("페이지 %d  "), pInfo->m_nCurPage);	
	CSize size = pDC->GetOutputTextExtent(title);
	x = m_OffsetLeft + (m_ColumnSPC[3] - size.cx);
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	pDC->TextOut(x, y, title);

	m_LineNo++;


}

//************************************************************************

//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
void CInfoPrintView::PrintRoomData(CDC* pDC, CPrintInfo* pInfo, tROOMRECORD* pData)
{
	int x, y, x1, y1, y2;
	CString string;

	int OldLineNo = m_LineNo;
	m_LineNo++;

	x = m_OffsetLeft;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight - m_RowBlankSpace;
	y1 = y;
	Line(pDC, x, y, x + m_ColumnSPC[3], y);

	x = m_OffsetLeft + m_OffsetColumn;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	string.Format(_T("%s - %s"), rg_ConvertcharToCString(pData->RoomNo, CP_ACP), rg_ConvertcharToCString(pData->RoomName, CP_ACP));
	pDC->TextOut(x, y, string);
	
	if (pData->Area > 0) {
		string.Format(_T("면적: %g M2   "), pData->Area);
		CSize size = pDC->GetOutputTextExtent(string);
		x = m_OffsetLeft + (m_ColumnSPC[3] - size.cx);
		pDC->TextOut(x, y, string);
	}

	m_LineNo++;

	x = m_OffsetLeft;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight - m_RowBlankSpace;
	Line(pDC, x, y, x + m_ColumnSPC[3], y);
	y2 = y;

	//바닥/////////////////////////////////////////////////////
	x = m_OffsetLeft + m_OffsetColumn;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	string = _T("바닥마감");
	pDC->TextOut(x, y, string);
	x1 = x + m_ColumnSPC[0];
	string = _T("바탕재료");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->Floor1) > 0) 
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->Floor1, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	x1 = x + m_ColumnSPC[0];
	string = _T("마감재료");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->Floor2) > 0)
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->Floor2, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	x = m_OffsetLeft;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight - m_RowBlankSpace;
	Line(pDC, x, y, x + m_ColumnSPC[3], y);

	// 벽 ////////////////////////////////////////////////
	x = m_OffsetLeft + m_OffsetColumn;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	string = _T("벽마감");
	pDC->TextOut(x, y, string);
	x1 = x + m_ColumnSPC[0];
	string = _T("걸레받이");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->Base) > 0) 
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->Base, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	x1 = x + m_ColumnSPC[0];
	string = _T("외측바탕");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->WallExt) > 0) 
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->WallExt, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	x1 = x + m_ColumnSPC[0];
	string = _T("내측바탕");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->WallInt) > 0)
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->WallInt, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	x1 = x + m_ColumnSPC[0];
	string = _T("마감재료");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->WallFin) > 0) 
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->WallFin, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	x = m_OffsetLeft;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight - m_RowBlankSpace;
	Line(pDC, x, y, x + m_ColumnSPC[3], y);

	//천정//////////////////////////////////////////////////////
	x = m_OffsetLeft + m_OffsetColumn;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	string = _T("천정마감");
	pDC->TextOut(x, y, string);
	x1 = x + m_ColumnSPC[0];
	string = _T("바탕재료");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->Ceiling1) > 0)
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->Ceiling1, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	x1 = x + m_ColumnSPC[0];
	string = _T("마감재료");
	pDC->TextOut(x1, y, string);
	if (strlen(pData->Ceiling2) > 0)
	{
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->Ceiling2, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	x1 = x + m_ColumnSPC[0];
	string = _T("천정고");
	pDC->TextOut(x1, y, string);
	if (pData->Height > 0) {
		x1 = x1 + m_ColumnSPC[1];
		string.Format(_T("%g"), pData->Height);
		pDC->TextOut(x1, y, string);
	}

	m_LineNo++;
	x = m_OffsetLeft;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight - m_RowBlankSpace;
	Line(pDC, x, y, x + m_ColumnSPC[3], y);

	Line(pDC, x+m_ColumnSPC[1], y2, x+m_ColumnSPC[1], y);	//Vertical line

	//비고//////////////////////////////////////////////////////
	x = m_OffsetLeft + m_OffsetColumn;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight;
	string = _T("비고");
	pDC->TextOut(x, y, string);
	if (strlen(pData->Remark) > 0)
	{
		x1 = x + m_ColumnSPC[0] + m_ColumnSPC[1];
		string.Format(_T("%s"), rg_ConvertcharToCString(pData->Remark, CP_ACP));
		pDC->TextOut(x1, y, string);
	}
	m_LineNo++;

	// 하단 수평선 그리기
	x = m_OffsetLeft;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight - m_RowBlankSpace;
	Line(pDC, x, y, x + m_ColumnSPC[3], y);					//bottom horiz line
	x1 = x + m_ColumnSPC[0] + m_ColumnSPC[1];
	Line(pDC, x1, y2, x1, y);	//Vertical line

	x = m_OffsetLeft;
	y = m_OffsetTop + m_LineNo * m_TextRowHeight - m_RowBlankSpace;
	Line(pDC, x, y1, x, y);										//Left Vertical line
	Line(pDC, x + m_ColumnSPC[3], y1, x + m_ColumnSPC[3], y);	//Right Vertical line

	m_BlockLineCount = m_LineNo - OldLineNo;
}


//***********************************************************************
void CInfoPrintView::SetColumnWidth(CDC* pDC)
{
    int i, sum;
    CString string;
	CSize size;
	
    for (i = 0; i < 3; i++) m_ColumnSPC[i] = 0;
	
	string = _T("천정마감");	
	size = pDC->GetOutputTextExtent(string);
	if (size.cx > m_ColumnSPC[0]) m_ColumnSPC[0] = size.cx;

	string = _T("내측바탕");	
	size = pDC->GetOutputTextExtent(string);
	if (size.cx > m_ColumnSPC[1]) m_ColumnSPC[1] = size.cx;

    for (i = 0; i < 3; i++) {
		m_ColumnSPC[i] = m_ColumnSPC[i] + m_OffsetColumn;
    }

	sum = m_ColumnSPC[0] + m_ColumnSPC[1];
	m_ColumnSPC[2] =  m_HorizRes - m_OffsetLeft - m_OffsetRight - sum;
	m_ColumnSPC[3] = m_ColumnSPC[0] + m_ColumnSPC[1] + m_ColumnSPC[2];

}
//***********************************************************************

