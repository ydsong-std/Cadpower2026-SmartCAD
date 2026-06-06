// InfoPrintView.cpp : implementation file
//
#include "stdafx.h"
#include "InfoPrintView.h"
//#include "cisBitmap.h"
#include "resource.h"

#include "CpRegUser.h"
#include "CpRegSys.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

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
	//m_font.CreateFont(-12, 0, 0, 0, 0, 0, 0, 0, HANGEUL_CHARSET, 0, 
	//	0, 0, FIXED_PITCH|FF_MODERN, _T("굴림"));
	m_font.CreateFont(16*6, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
		DEFAULT_PITCH|FF_DONTCARE, _T("굴림"));
	m_pen.CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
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

////////////////////////////////////////////////////////////////////////////////////////
void CInfoPrintView::DrawForm(CDC* pDC, CRect rect, int Height) 
{
	int bx, by;
	/*CCISBitmap bmp;
	bmp.LoadBitmap(IDB_PRINTTITLE);
	
	bx = rect.left + rect.Width() / 2 - 1500;
	by = rect.top + 100;
	int nh = bmp.DrawWidth(pDC, rect.left, rect.top, 3000);
	
	bmp.DeleteObject();
	bmp.LoadBitmap(IDB_MARK);
	bx = rect.left + rect.Width() / 2 - 400;
	by = rect.bottom - 200;
	bmp.DrawWidth(pDC, 0, nh+100, 800); //CDC::DrawState????*/
	
	//header line
	SetFontSize(16*4*int(m_rate));
	pDC->SelectObject(&m_font);
	CString date;
	CTime time;
	time = CTime::GetCurrentTime();
	date.Format(_T("일자 : %ld/%ld/%ld"), time.GetYear(), time.GetMonth(), time.GetDay()); // 
	CRect comRect;
	comRect.SetRect(rect.left, rect.top, rect.right, rect.top+100*int(m_rate));
	pDC->Rectangle(&comRect);
	comRect.DeflateRect(50*int(m_rate), 0);
	CString buf;
	buf.LoadString(IDS_CARD_ADDRESS);
	pDC->DrawText(buf, &comRect, DT_VCENTER | DT_LEFT | DT_SINGLELINE);
	buf.LoadString(IDS_CARD_PHONE);
	pDC->DrawText(buf, &comRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	
	//comRect.InflateRect(50, 0);
	comRect.OffsetRect(0, 100*int(m_rate));
	//pDC->Rectangle(&comRect);
	//comRect.DeflateRect(50, 0);
	pDC->DrawText(date, &comRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);

	//title
	by = rect.top+500*int(m_rate);
	bx = rect.left+500*int(m_rate);
	SetFontSize(16*10*int(m_rate));
	SetUnderline(true);
	SetBold(true);
	pDC->SelectObject(&m_font);
	CRect TR;
	TR.SetRect(rect.left, by, rect.Width(), by + 300*int(m_rate));

//-- by iknow... 2005.6.30 --//
	CString strPname = acpxProductName();
	buf = strPname + _T(" 권한 코드 신청서");

	pDC->DrawText(buf, &TR, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);

	//contents
	DefaultFont();
	pDC->SelectObject(&m_font);
	by += 600*int(m_rate);
	int LD = 120*int(m_rate), NX = 1000*int(m_rate);
	CRect TRect;
	TRect.SetRect(m_rect.left+300*int(m_rate), by, m_rect.right-300*int(m_rate), by);

	// User Information...
	{
	//	CString company, companyAddress, companyUser, companyPhone, cardDisplay, dealer, dealerPhone;
		CString company, companyAddress, companyUser, companyPhone, companyFax, dealer, dealerPhone;
		CpRegUser rUser;
	//	rUser.Get(company, companyAddress, companyUser, companyPhone, cardDisplay, dealer, dealerPhone);
		rUser.Get(company, companyAddress, companyUser, companyPhone, companyFax, dealer, dealerPhone);
		PrintText(pDC, bx, by, NX, LD, _T("회사 :"), company);
		PrintText(pDC, bx, by, NX, LD, _T("주소 :"), companyAddress);
		PrintText(pDC, bx, by, NX, LD, _T("사용자 :"), companyUser);
		PrintText(pDC, bx, by, NX, LD, _T("전화 :"), companyPhone);
		PrintText(pDC, bx, by, NX, LD, _T("팩스 :"), companyFax);
	//	PrintText(pDC, bx, by, NX, LD, _T("카드 표기 :"), cardDisplay);
		by += 100*int(m_rate);
		PrintText(pDC, bx, by, NX, LD, _T("공급자 :"), dealer);
		PrintText(pDC, bx, by, NX, LD, _T("전화 :"), dealerPhone);
	}

	by += 100*int(m_rate);

//-- by iknow... 2005.6.30 --//
	buf.Format(_T("%s S/N :"), strPname);
	PrintText(pDC, bx, by, NX, LD, buf, m_SerialNumber);
	buf.Format(_T("%s A/C 1 :"), strPname);
	PrintText(pDC, bx, by, NX, LD, buf, m_ApplicationCode1);
	buf.Format(_T("%s A/C 2 :"), strPname);
	PrintText(pDC, bx, by, NX, LD, buf, m_ApplicationCode2);

	by += 100*int(m_rate);

//-- by iknow... 2005.6.30 --//
	if (!m_autoproduct.IsEmpty())
		PrintText(pDC, bx, by, NX, LD, _T("SmartCAD 제품 :"), m_autoproduct);

	// System Information...
	{
		CString cpu, ram, os, card, plotter, printer, email, brand, hangul;
		CString sInternet, sServer;
		BOOL internet, server;
		CpRegSys rSys;
		rSys.Get(cpu, os, card, ram, brand, plotter, 
			printer, internet, server, email, hangul);
		sInternet = internet ? _T("사용") : _T("미사용"); 
		sServer = server ? _T("사용") : _T("미사용"); 
		by += 200*int(m_rate);
		//Line(rect.left, by, rect.right, by);
		PrintText(pDC, bx, by, NX, LD, _T("컴퓨터 브랜드 :"), brand);
		PrintText(pDC, bx, by, NX, LD, _T("Operating System :"), os);
		PrintText(pDC, bx, by, NX, LD, _T("CPU :"), cpu);
		PrintText(pDC, bx, by, NX, LD, _T("RAM :"), ram);
		PrintText(pDC, bx, by, NX, LD, _T("그래픽 카드 :"), card);
		PrintText(pDC, bx, by, NX, LD, _T("플로터 :"), plotter);
		PrintText(pDC, bx, by, NX, LD, _T("프린터 :"), printer);
		PrintText(pDC, bx, by, NX, LD, _T("한글 :"), hangul);
		PrintText(pDC, bx, by, NX, LD, _T("Internet :"), sInternet);
		PrintText(pDC, bx, by, NX, LD, _T("Server :"), sServer);
		by+=100*int(m_rate);
		PrintText(pDC, bx, by, NX, LD, _T("e-mail :"), email);
	}

	TRect.bottom = by;
	TRect.InflateRect(0, 50*int(m_rate));
	pDC->SelectStockObject(NULL_BRUSH);
	pDC->Rectangle(&TRect);

	TRect.OffsetRect(0, TRect.Height()+100*int(m_rate));
	TRect.bottom = rect.bottom - 500*int(m_rate);
	pDC->Rectangle(&TRect);

	//bottom line
	CRect homeRect;
	homeRect.SetRect(rect.left, rect.bottom - 100*int(m_rate), rect.right, rect.bottom);
	DefaultFont();
	SetFontSize(16*4*int(m_rate));
	pDC->SelectObject(&m_font);
	pDC->Rectangle(&homeRect);
	homeRect.DeflateRect(50*int(m_rate), 0);
	buf.LoadString(IDS_CARD_HTTP);
	pDC->DrawText(buf, &homeRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	buf.LoadString(IDS_CARD_NAME);
	pDC->DrawText(buf, &homeRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

void CInfoPrintView::Draw(CDC* pDC, CPrintInfo* pInfo) 
{
	/////////Graphic Init/////////////////////////////
	CPen *oldpen; CFont *oldfont;
	UINT oldalign;
	oldpen = pDC->SelectObject(&m_pen);
	oldfont = pDC->SelectObject(&m_font);
	oldalign = pDC->SetTextAlign(TA_LEFT);
	//////////////////////////////////////////////////

	DrawForm(pDC, m_rect, m_rect.Height());

	//////////////Delete Graphic Info////////////////////////////////
	pDC->SelectObject(oldpen);
	pDC->SelectObject(oldfont);
	pDC->SetTextAlign(oldalign);
	////////////////////////////////////////////////////
}
////////////////////////////////////////////////////////////////////////////////////////

void CInfoPrintView::Printing()
{
	// get default print info
	CPrintInfo printInfo;
	ASSERT(printInfo.m_pPD != NULL);    // must be set

	//Page 설정 부분과 파일 출력을 숨기게 한다.
	//printInfo.m_pPD->m_pd.Flags |= PD_HIDEPRINTTOFILE | PD_NOPAGENUMS;
	printInfo.m_pPD->m_pd.Flags |= PD_HIDEPRINTTOFILE | PD_NOPAGENUMS | PD_NOSELECTION;
	if (OnPreparePrinting(&printInfo))
	{
		// hDC must be set (did you remember to call DoPreparePrinting?)
		ASSERT(printInfo.m_pPD->m_pd.hDC != NULL);
		CString buf;
//-- by iknow... 2005.6.30 --//
		buf = acpxProductName() + _T(" 권한 코드 신청서");

		DOCINFO docInfo;
		memset(&docInfo, 0, sizeof(DOCINFO));
		docInfo.cbSize = sizeof(DOCINFO);
	//	docInfo.lpszDocName = _T("CADPOWER 2002 고객 권한 코드 신청서");
		docInfo.lpszDocName = buf;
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

	//	dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_DOCNAME, _T("CADPOWER 2002 고객 권한 코드 신청서"));
		dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_DOCNAME, buf);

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
		
		OnPrepareDC(&dcPrint, &printInfo);
		MyPrepareDC(&dcPrint);
		// write current page
	//	dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_PAGENUM, _T("CADPOWER 2002 고객 권한 코드 신청서"));
		dlgPrintStatus.SetDlgItemText(AFX_IDC_PRINT_PAGENUM, buf);
		// set up drawing rect to entire page (in logical coordinates)
		printInfo.m_rectDraw.SetRect(0, 0, 
			dcPrint.GetDeviceCaps(HORZRES),
			dcPrint.GetDeviceCaps(VERTRES));
		double Height = printInfo.m_rectDraw.Height();
		m_rate =  (double)Height / 6778;
		m_rect.SetRect(0, 0, 4672*int(m_rate), 6778*int(m_rate)); //MM_TEXT
		dcPrint.DPtoLP(&printInfo.m_rectDraw);
		dcPrint.StartPage();
		Draw(&dcPrint, &printInfo);
		dcPrint.EndPage();
		printInfo.m_nCurPage++;
		/////////////////////////////////////////////////////////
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
	logfont.lfHeight = 16*6*int(m_rate);
	logfont.lfWeight = FW_NORMAL;
	logfont.lfUnderline = 0;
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

void CInfoPrintView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) 
{
	LPDEVMODE mode = pInfo->m_pPD->GetDevMode();
	mode->dmOrientation = DMORIENT_PORTRAIT;

	pDC->ResetDC(mode);

	CView::OnBeginPrinting(pDC, pInfo);
}

void CInfoPrintView::SetBold(bool value)
{
	LOGFONT logfont;

	m_font.GetLogFont(&logfont);
	if (value) 
		logfont.lfWeight = FW_BOLD;
	else logfont.lfWeight = FW_NORMAL;
	m_font.DeleteObject();
	m_font.CreateFontIndirect(&logfont);
}

void CInfoPrintView::SetUnderline(bool value)
{
	LOGFONT logfont;

	m_font.GetLogFont(&logfont);
	if (value) 
		logfont.lfUnderline = 1;
	else logfont.lfUnderline = 0;
	m_font.DeleteObject();
	m_font.CreateFontIndirect(&logfont);
}

void CInfoPrintView::PrintText(CDC *pDC, int x, int& y, 
							   int cx, int cy, CString title, CString data)
{
	CRect rect;
	rect.SetRect(x, y, x+cx, y+cy);

	pDC->DrawText(title, &rect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);
	//pDC->TextOut(x, y, title);
	//pDC->TextOut(x+cx, y, data);
	rect.OffsetRect(cx+100, 0);
	pDC->DrawText(data, &rect, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_NOCLIP);
	y += cy;
}
