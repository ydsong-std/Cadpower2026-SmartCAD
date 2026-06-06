// CpRecoverDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpRecover.h"
#include "CpRecoverDlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "CpRegVar.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCpRecoverDlg dialog

CCpRecoverDlg::CCpRecoverDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCpRecoverDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCpRecoverDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_selectItem = -1;
	m_buttonSize.cx = m_buttonSize.cy = 0;
	leftMargin = 15;
	rightMargin = 15;
	topMargin = 15;
	bottomMargin = 10;
	iconGab = 10;
	iconToTextGab = 5;
	xGab = yGab = 5;
}

void CCpRecoverDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCpRecoverDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCpRecoverDlg, CDialog)
	//{{AFX_MSG_MAP(CCpRecoverDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCpRecoverDlg message handlers

BOOL CCpRecoverDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	DWORD nSel;
	if (GetVariable(_T("LastSelection"), _T(""), nSel))
		m_selectItem = (int)nSel;
	else m_selectItem = -1;

	AcSupportProductList(m_keyArray);		//-- by iknow... 2006.5.17 --//
	int nCount = m_keyArray.GetSize();

	if (nCount < 0) // AutoCAD product의 registry 정보를 읽지 못한 경우
	{
		//CCadPowerApp::ErrorMessage(3);
		OnCancel();
	}
	else if (nCount == 0) // 해당하는 AutoCAD product를 찾지 못했을 경우
	{
		//CCadPowerApp::ErrorMessage(1);
		OnCancel();
	}
	else if (nCount == 1) // 해당하는 AutoCAD product가 단 하나 존재하는 경우
	{
		m_selectItem = 0;
	//	OnOK();
	}

	if (nCount <= m_selectItem) m_selectItem = 0; // 이전 실행 제품 tag 오류

	CClientDC dc(this);
	int i; // 2007.1 x64 Migration
	for (i=0;i<nCount;i++)
	{
		CpAcInfo ac(m_keyArray[i]);
		HICON hicon = GetIcon(ac);
		AddButton(dc, ac.ProductName(), i, hicon);
		if (i==m_selectItem)
			m_strSel = ac.ProductName();
	}
//-- by iknow... 2005.7.11 --//
	AddButton(dc, _T("모든 SmartCAD 제품"), i, m_hIcon);
//	AddButton(dc, _T("모든 AutoCAD 제품"), ++i, m_hIcon);


	CRect rect;
	GetClientRect(&rect);

	rect.top = rect.left = 0;
	rect.right = m_buttonSize.cx + leftMargin + rightMargin + iconToTextGab;
	rect.bottom = (32 + iconGab) * ++i + topMargin + bottomMargin + 20;

	MoveWindow(&rect);
	CenterWindow();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CCpRecoverDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CCpRecoverDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	if (IsIconic())
	{
		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		int gab = 3;
		CFont font, * oldfont = NULL;
		CGdiObject * oldobj = NULL;


		int nCount = m_keyArray.GetSize();
		
		int i;  // 2007.1 x64 Migration
		for (i=0;i<nCount;i++)
		{
			CpAcInfo ac(m_keyArray[i]);
			HICON hicon = GetIcon(ac);
			AddButton(dc, ac.ProductName(), i, hicon);		
		}
//-- by iknow... 2005.7.11 --//
		AddButton(dc, _T("모든 SmartCAD 제품"), i, m_hIcon);
//		AddButton(dc, _T("모든 AutoCAD 제품"), ++i, m_hIcon);


		SetFontAndColor(dc, font, oldfont, oldobj);

		if (m_selectItem != -1)
		{
			CSize textSize = dc.GetTextExtent(m_strSel);
			CRect textRect = CRect
				(
					leftMargin + 32 + iconToTextGab - gab, 
					topMargin + (32 + iconGab) * m_selectItem + 13 - gab, 
					leftMargin + 32 + iconToTextGab + textSize.cx + gab, 
					topMargin + (32 + iconGab) * m_selectItem + textSize.cy + 13 + gab
				);
			dc.DrawFocusRect(&textRect);
		}

		ReleaseFontAndColor(dc, font, oldfont, oldobj);
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CCpRecoverDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CCpRecoverDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	
	int nCount = m_keyArray.GetSize();
	int xpos, ypos;
	for (int i=0; i<nCount; i++)
	{
		xpos = leftMargin;
		ypos = topMargin + (m_buttonSize.cy + iconGab) * i;
		rect.SetRect(xpos - 2, ypos - 2, xpos + m_buttonSize.cx + 2, ypos + m_buttonSize.cy + 2);

		if (rect.PtInRect(point))
		{
			m_selectItem = i;
			OnOK();
			break;
		}
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CCpRecoverDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	CClientDC dc(this);
	
	int nCount = m_keyArray.GetSize();
	int xpos, ypos;
	int selectedItem = -1;

	for (int i = 0; i < nCount; i++)
	{
		xpos = leftMargin;
		ypos = topMargin + (m_buttonSize.cy + iconGab) * i;

		dc.SetTextColor(RGB(0, 0, 0));
		dc.SetBkColor(GetSysColor(COLOR_BTNFACE));

		rect.SetRect(xpos - xGab, ypos - yGab, xpos + m_buttonSize.cx + xGab, ypos + m_buttonSize.cy + yGab);

		if (rect.PtInRect(point))
		{
			dc.Draw3dRect(&rect, RGB(255, 255, 255), RGB(128, 128, 128));
			selectedItem = i;
		}
		else dc.Draw3dRect(&rect, GetSysColor(COLOR_BTNFACE), GetSysColor(COLOR_BTNFACE));
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CCpRecoverDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(true);

//	DWORD nSel = (DWORD)m_selectItem;
//	SetVariable(_T("LastSelection"), _T(""), nSel);

	CDialog::OnOK();
}

//-- by iknow... 2005.6.28 --//
//	해당 제품에 Uninstall 정보가 있을경우 해당정보 사용
HICON CCpRecoverDlg::GetIcon(const CpAcInfo& rAc)
{
//-- by iknow... 2006.6.20 --// autocad lt 2007 지원
	CString strPath;
	strPath.Format(_T("%s\\SmartCAD.EXE"), rAc.Location()/*, rAc.MgroupStr()*/);
	//CString strPath = rAc.Location();
	//if (CPX::eACLT==rAc.AcMgroup())
	//	strPath += _T("\\aclt.exe");
	//else
	//	strPath += _T("\\acad.exe");
//

	CString strKey = _T("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\") + rAc.ProductCode();
	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	RegKey kPath(strKey, HKEY_LOCAL_MACHINE, TRUE);
	if (HKEY(kPath)) 
	{
		CString strOther = kPath.GetString(_T("DisplayIcon"));
		CFileFind ff;
		if (ff.FindFile(strOther))
			return ExtractIcon(AfxGetInstanceHandle(), strOther, 0);
	}
	return ExtractIcon(AfxGetInstanceHandle(), strPath, 0);

	// ExtractIcon destroy....
}


void CCpRecoverDlg::AddButton(CDC &dc, CString productName, int count, HICON icon)
{
	CSize textSize;
	CFont font, * oldfont = NULL;
	CGdiObject * oldobj = NULL;
	DWORD dwFormat = SetFontAndColor(dc, font, oldfont, oldobj);

	textSize = dc.GetTextExtent(productName);

	if (m_buttonSize.cx < textSize.cx + 32 + iconToTextGab)
	{
		m_buttonSize.cx = textSize.cx + 32 + iconToTextGab;
		m_buttonSize.cy = 32;
	}

	DrawIcon(dc, leftMargin, topMargin + (32 + iconGab) * count, icon);

	CRect textRect = CRect
		(
			leftMargin + 32 + iconToTextGab, 
			topMargin + (32 + iconGab) * count + 13, 
			leftMargin + 32 + iconToTextGab + textSize.cx, 
			topMargin + (32 + iconGab) * count + textSize.cy + 13
		);

	dc.DrawText(productName, textRect, dwFormat);

	ReleaseFontAndColor(dc, font, oldfont, oldobj);
}

DWORD CCpRecoverDlg::SetFontAndColor(CDC &dc, CFont & font, CFont *oldfont, CGdiObject * oldobj)
{
	font.CreateFont(-12, 0, 0, 0, 400, 0, 0, 0, 129, 0, 0, 0, 2, _T("굴림"));
	dc.SetTextColor(RGB(0, 0, 0));
	dc.SetBkColor(GetSysColor(COLOR_BTNFACE));
	oldfont = dc.SelectObject(&font);
	oldobj = dc.SelectStockObject(NULL_BRUSH);
	DWORD dwFormat = DT_END_ELLIPSIS | DT_CENTER | DT_VCENTER | DT_SINGLELINE;

	dc.SetTextColor(RGB(0, 0, 0));
	dc.SetBkColor(GetSysColor(COLOR_BTNFACE));

	return dwFormat;
}

void CCpRecoverDlg::ReleaseFontAndColor(CDC &dc, CFont & font, CFont *oldfont, CGdiObject * oldobj)
{
	dc.SelectObject(oldobj);
	dc.SelectObject(oldfont);
	font.DeleteObject();
}
