// registDlg.cpp : implementation file
//

#include "stdafx.h"
#include "registDlg.h"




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
// CRegistDlg dialog

CRegistDlg::CRegistDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRegistDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRegistDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CRegistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRegistDlg)
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_LIST_ACAD, m_List);
}

BEGIN_MESSAGE_MAP(CRegistDlg, CDialog)
	//{{AFX_MSG_MAP(CRegistDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_APPLY, OnBnClickedButtonApply)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRegistDlg message handlers

BOOL CRegistDlg::OnInitDialog()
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

	//-- by iknow... 2006.1.24 --//
	CString strCheck;
	strCheck.Format(_T("\".dwg\" 확장자를 \"%s\"와 연결하기"), acpxProductName());
	GetDlgItem(IDC_CHECK_USE_CPXDDE)->SetWindowText(strCheck);

	((CButton*)GetDlgItem(IDC_CHECK_USE_CPXDDE))->SetCheck(IsEnableDwgDDE()?BST_CHECKED:BST_UNCHECKED);

	
	m_List.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	m_List.EnableToolTips(FALSE);
	InitListCtrl(m_List);
	LoadListData(m_List);	

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CRegistDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
}

void CRegistDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CRegistDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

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
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CRegistDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CRegistDlg::InitListCtrl(CXListCtrl& list)
{
	// set column width according to window rect
	CRect rect;
	list.GetWindowRect(&rect);

	int w = rect.Width() - 2;
	int colwidths[2] = {5, 150};
	TCHAR *	lpszHeaders[] = { _T(""),
		_T("설치된 SmartCAD 제품"),
		NULL };
	int i;
	int total_cx = 0;
	LV_COLUMN lvcolumn;
	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// add columns
	for (i = 0; ; i++)
	{
		if (lpszHeaders[i] == NULL)
			break;

		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
		lvcolumn.fmt = LVCFMT_LEFT;
		//		lvcolumn.fmt = (i == 1 || i == 5) ? LVCFMT_LEFT : LVCFMT_CENTER;
		lvcolumn.pszText = lpszHeaders[i];
		lvcolumn.iSubItem = i;
		lvcolumn.cx = (lpszHeaders[i+1] == NULL) ? w - total_cx - 2 : (w * colwidths[i]) / 70;
		total_cx += lvcolumn.cx;
		list.InsertColumn(i, &lvcolumn);
	}

	// create the image list from bitmap resource
	VERIFY(list.m_cImageList.Create(IDB_CHECKBOXES, 16, 3, RGB(255, 0, 255)));
	list.m_HeaderCtrl.SetImageList(&list.m_cImageList);

	// iterate through header items and attach the image list
	HDITEM hditem;
	for (i = 0; i < list.m_HeaderCtrl.GetItemCount(); i++)
	{
		hditem.mask = HDI_IMAGE | HDI_FORMAT;
		list.m_HeaderCtrl.GetItem(i, &hditem);
		hditem.fmt |=  HDF_IMAGE;
		if (i == 0)
			hditem.iImage = XHEADERCTRL_UNCHECKED_IMAGE;
		else
			hditem.iImage = XHEADERCTRL_NO_IMAGE;
		list.m_HeaderCtrl.SetItem(i, &hditem);
	}

	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// set the format again - must do this twice or first column does not get set
	for (i = 0; ; i++)
	{
		if (lpszHeaders[i] == NULL)
			break;
		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM;
		lvcolumn.fmt = LVCFMT_LEFT;
		//		lvcolumn.fmt = (i == 1 || i == 2) ? LVCFMT_LEFT : LVCFMT_CENTER;
		lvcolumn.iSubItem = i;
		list.SetColumn(i, &lvcolumn);
	}
}

void CRegistDlg::LoadListData(CXListCtrl& list)
{
	UpdateExceptList(m_ArrExcept, TRUE);	// 제외 리스트 불러오기

	list.LockWindowUpdate();

	list.DeleteAllItems();
	if (!AcSupportProductList(m_ArrInfo))	//-- by iknow... 2006.5.17 --//
	{
		AfxMessageBox(_T("설치된 SmartCAD 정보를 얻지 못했습니다!"));
		return;
	}

	int nCount = m_ArrInfo.GetCount();
	int nSubItem = 0;
	for (int i=0;i<nCount;i++)
	{
		CpAcInfo ac(m_ArrInfo.GetAt(i));
		for (nSubItem = 0; nSubItem < 2; nSubItem++) {

			if (nSubItem == 0) {		// checkbox
				list.InsertItem(i, _T(""));

				if (IsExcept(m_ArrExcept, m_ArrInfo[i]))
					list.SetCheckbox(i, nSubItem, 0);
				else
					list.SetCheckbox(i, nSubItem, 1);
			}
			else if (nSubItem == 1) {	// text
				list.SetItemText(i, nSubItem, ac.ProductName());
			}
		}
	}

	list.UnlockWindowUpdate();	// ***** unlock window updates *****
}


void CRegistDlg::OnOK() 
{
	 //TODO: Add extra validation here

	OnBnClickedButtonApply();
	CDialog::OnOK();
}

void CRegistDlg::OnBnClickedButtonApply()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CString Key, Val;
	int nCount = m_List.GetItemCount();
	for (int i=0;i<nCount;i++)						// 현 체크 상태 확인후..
	{
		if (m_List.GetCheckbox(i, 0))			
			SetExcept(m_ArrExcept, m_ArrInfo[i], FALSE);
		else
			SetExcept(m_ArrExcept, m_ArrInfo[i], TRUE);
	}

	UpdateExceptList(m_ArrExcept, FALSE);	// 제외 리스트 저장

	//int nVal = ((CButton*)GetDlgItem(IDC_CHECK_USE_CPXDDE))->GetCheck();
	//SetEnableDwgDDE(BST_CHECKED==nVal);
	//SetDwgDDE(BST_CHECKED==nVal);
}

