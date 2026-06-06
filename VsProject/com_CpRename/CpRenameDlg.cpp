// CpRenameDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpRename.h"
#include "CpRenameDlg.h"
//#include "Path.h"
#include "Shlwapi.h"
#include "atlconv.h"
#include "SelectFolderDialog.h"
#include "DirectRenameDlg.h"
#include "CpIniUt.h"
#include "Token.h"
//#include ".\cprenamedlg.h"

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
// CCpRenameDlg dialog

CCpRenameDlg::CCpRenameDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCpRenameDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCpRenameDlg)
	m_bCase = FALSE;
	m_bAutoDigit = TRUE;	
	m_strTime = _T("");
	m_bFolder = FALSE;
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_pImageList = NULL;
	
}

void CCpRenameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCpRenameDlg)
	DDX_Control(pDX, IDC_CP_SELFNAME, m_btnMenu);
	DDX_Control(pDX, IDC_CP_DIGIT, m_cbDigit);
	DDX_Control(pDX, IDC_CP_INCNUM, m_cbIncNum);
	DDX_Control(pDX, IDC_CP_SNUM, m_cbStartNum);
	DDX_Control(pDX, IDC_CP_REPLACESTR, m_cbReplace);
	DDX_Control(pDX, IDC_CP_FINDSTR, m_cbFind);
	DDX_Control(pDX, IDC_CP_FILENAME, m_cbFileName);
	DDX_Control(pDX, IDC_CP_SETLIST, m_cbSetting);
	DDX_Check(pDX, IDC_CP_LUCASE, m_bCase);
	DDX_Check(pDX, IDC_CP_AUTONUM, m_bAutoDigit);
	DDX_Check(pDX, IDC_CP_FOLDER, m_bFolder);
	DDX_Control(pDX, IDC_CP_FLIST, m_fileList);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCpRenameDlg, CDialog)
	//{{AFX_MSG_MAP(CCpRenameDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_CP_SELFNAME, OnCpSelfname)
	ON_COMMAND(ID_FILENAME, OnFilename)
	ON_COMMAND(ID_FILENAME_AUTONUM, OnFilenameAutonum)
	ON_COMMAND(ID_FILENAME_DATE, OnFilenameDate)
	ON_COMMAND(ID_FILENAME_RANGE, OnFilenameRange)
	ON_COMMAND(ID_FILENAME_TIME, OnFilenameTime)
	ON_BN_CLICKED(IDC_CP_ADDFILE, OnCpAddfile)
	ON_BN_CLICKED(IDC_CP_ADDFOLDER, OnCpAddfolder)
	ON_CBN_EDITCHANGE(IDC_CP_FINDSTR, OnEditchangeCpFindstr)
	ON_CBN_EDITCHANGE(IDC_CP_REPLACESTR, OnEditchangeCpReplacestr)
	ON_CBN_EDITCHANGE(IDC_CP_FILENAME, OnEditchangeCpFilename)
	ON_CBN_EDITCHANGE(IDC_CP_SNUM, OnEditchangeCpSnum)
	ON_CBN_SELCHANGE(IDC_CP_SNUM, OnSelchangeCpSnum)
	ON_CBN_SELCHANGE(IDC_CP_FILENAME, OnSelchangeCpFilename)
	ON_CBN_SELCHANGE(IDC_CP_FINDSTR, OnSelchangeCpFindstr)
	ON_CBN_SELCHANGE(IDC_CP_REPLACESTR, OnSelchangeCpReplacestr)
	ON_CBN_EDITCHANGE(IDC_CP_INCNUM, OnEditchangeCpIncnum)
	ON_CBN_SELCHANGE(IDC_CP_INCNUM, OnSelchangeCpIncnum)
	ON_CBN_EDITCHANGE(IDC_CP_DIGIT, OnEditchangeCpDigit)
	ON_CBN_SELCHANGE(IDC_CP_DIGIT, OnSelchangeCpDigit)
	ON_BN_CLICKED(IDC_CP_AUTONUM, OnCpAutonum)
	ON_BN_CLICKED(IDC_CP_DOWN, OnCpDown)
	ON_BN_CLICKED(IDC_CP_UP, OnCpUp)
	ON_BN_CLICKED(IDC_CP_EDIT, OnCpEdit)
	ON_BN_CLICKED(IDC_CP_RENAME, OnCpRename)
	ON_BN_CLICKED(IDC_CP_UNDO, OnCpUndo)
	ON_BN_CLICKED(IDC_CP_REPORT, OnCpReport)
	ON_BN_CLICKED(IDCANCEL, OnDone)
	ON_BN_CLICKED(IDC_CP_SAVE, OnCpSave)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_CP_SETLIST, OnSelchangeCpSetlist)
	//}}AFX_MSG_MAP
	ON_CBN_KILLFOCUS(IDC_CP_FILENAME, OnCbnKillfocusCpFilename)
	ON_CBN_SETFOCUS(IDC_CP_FILENAME, OnCbnSetfocusCpFilename)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCpRenameDlg message handlers

BOOL CCpRenameDlg::OnInitDialog()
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

	ReadSetting();

	if(ReadVar()==FALSE){	
		m_cbFileName.AddString(_T("<N>")); 
		m_cbFileName.SetCurSel(0);
		
		m_cbStartNum.AddString(_T("1")); 
		m_cbStartNum.SetCurSel(0);

		m_cbIncNum.AddString(_T("1")); 
		m_cbIncNum.SetCurSel(0);
		
		m_cbDigit.AddString(_T("3")); 
		m_cbDigit.SetCurSel(0);
	}

	InitFileList();

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CCpRenameDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CCpRenameDlg::OnPaint() 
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
HCURSOR CCpRenameDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CCpRenameDlg::OnCpSelfname() 
{
	CRect	rWnd;
	m_btnMenu.GetWindowRect(rWnd);
	
	CMenu menu;
	menu.LoadMenu (IDR_MENU1);
	
	CMenu* menu1;
	menu1=menu.GetSubMenu(0);
	menu1->TrackPopupMenu (TPM_RIGHTBUTTON,rWnd.right, rWnd.top,this);
	
}

void CCpRenameDlg::InsertTag(LPCTSTR lpszTag)
{
	CString strText;

	m_cbFileName.GetWindowText(strText);
	strText.Insert(m_nStart, lpszTag);
	m_cbFileName.SetWindowText(strText);
}
// "<N> 파일명" 메뉴항목을 선택했을때
void CCpRenameDlg::OnFilename() 
{	
	InsertTag(_T("<N>")); 

	RenameFileNameString();

	//CString strText;

	//m_cbFileName.GetWindowText(strText);

	//strText += "<N>";
	//m_cbFileName.SetWindowText(strText);

	//RenameFileNameString();
}

// "<N#-#> 파일명 범위" 메뉴항목을 선택했을때
void CCpRenameDlg::OnFilenameAutonum() 
{
	InsertTag(_T("<C>")); 

	RenameFileNameString();
}

// "<YMD> 날짜" 메뉴항목을 선택했을때
void CCpRenameDlg::OnFilenameDate() 
{
	/*
	CTime t = CTime::GetCurrentTime();
	CString s = t.Format( "%Y-%m-%d");	
	*/
	InsertTag(_T("<YMD>"));	 

	RenameFileNameString();
	
}

// "<HMS> 시간" 메뉴항목을 선택했을때
void CCpRenameDlg::OnFilenameRange() 
{
	InsertTag(_T("<N#-#>"));	 

	RenameFileNameString();
}

// "<C> 자동번호" 메뉴항목을 선택했을때
void CCpRenameDlg::OnFilenameTime() 
{
	/*
	CTime t = CTime::GetCurrentTime();
	CString s = t.Format( "%H-%M-%S");	
	*/

	InsertTag(_T("<HMS>")); 

	RenameFileNameString();
}


void CCpRenameDlg::InitFileList()
{
	m_pImageList = new CImageList();
	
	m_pImageList->Create(16, 16, ILC_MASK | ILC_COLORDDB, 1, 1000);
	m_pImageList->SetBkColor(ILD_TRANSPARENT);

	AddIcon(GetDllExeIcon(), _T("*")); 

	m_fileList.SetImageList(m_pImageList);

	m_fileList.SetGridLines(TRUE);

	m_fileList.InsertColumn(0, _T("파일명"), LVCFMT_LEFT, 150, 0);	// 50
	m_fileList.InsertColumn(1, _T("새 파일명"), LVCFMT_LEFT, 150, 0);	// 100
	m_fileList.InsertColumn(2, _T("파일크기"), LVCFMT_RIGHT, 80, 0);	// 100
	m_fileList.InsertColumn(3, _T("수정한 날짜"), LVCFMT_RIGHT, 140, 0);	// 100	
	m_fileList.InsertColumn(4, _T("파일경로"), LVCFMT_LEFT, 500, 0);
	m_fileList.InsertColumn(5, _T(""), LVCFMT_LEFT, 0, 0);

    

	
//	m_fileList.SetItemBkColor(-1,0,RGB(128,128,128));

	

}

HICON CCpRenameDlg::GetDllExeIcon(CString szExeDll, int iIconIndex)
{
	HICON hLarge, hSmall;
	
	ExtractIconEx(szExeDll, iIconIndex, &hLarge, &hSmall, 1);
	return hSmall;
}

HICON CCpRenameDlg::GetExtIcon(CString szExt)
{
	SHFILEINFO shInfo;
	HICON hIcon;

	memset(&shInfo, 0, sizeof(shInfo));
	
	SHGetFileInfo(szExt,FILE_ATTRIBUTE_NORMAL, &shInfo, sizeof(shInfo), 
		SHGFI_USEFILEATTRIBUTES | SHGFI_DISPLAYNAME | 
		SHGFI_TYPENAME | SHGFI_ICON | SHGFI_SMALLICON);

	if(shInfo.hIcon == NULL)
		hIcon = m_pImageList->ExtractIcon(0);
		// if icon is empty then use the default file icon
	else
		hIcon = shInfo.hIcon;

		
	return hIcon;
}


int CCpRenameDlg::FindIconID(CString szID)
{
	szID.MakeLower();

	BOOL bFound = FALSE;

	int x; // 2007.1 x64 Migration
	for (x = 0; x != m_idList.GetSize(); x++)
		if(m_idList.GetAt(x) == szID) 
		{
			bFound = TRUE;
			break;
		}

		if(bFound == FALSE) return -1;

	return x;
}

int CCpRenameDlg::AddIcon(HICON hIcon, CString szID)
{	
	int index = m_pImageList->Add(hIcon);	

	return m_idList.Add(szID);
}

int CCpRenameDlg::AddExtIcon(CString szExt)
{
	/*
	int x = FindIconID(szExt);

	if(x == -1){		
		return AddIcon(GetExtIcon(szExt),szExt);
	}
	*/
	return m_pImageList->Add(GetExtIcon(szExt));

	//return x;	
}

CString CCpRenameDlg::GetFileExtension(CString strFile)
{
	int pos = strFile.ReverseFind(_T('.')); 
	if(pos<0 || pos==strFile.GetLength()-1) return _T(""); 

	return strFile.Mid(pos+1,strFile.GetLength()-pos-1);
}

//파일추가
void CCpRenameDlg::OnCpAddfile() 
{
	UpdateData(TRUE);

	if(m_bFolder)
	{
		//CSelectFolderDialog dlg(FALSE,
		//						NULL,
		//						OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_ALLOWMULTISELECT,
		//						_T("*.*"), this); 
		//if(dlg.DoModal()==IDOK){
		//	CString strPath = dlg.GetSelectedPath();
		//	AddNewFolder(strPath.Mid(0,strPath.GetLength()-1));		
		//}

		CString szSelFolder;
		if(!SelFolder(szSelFolder)) return;

		szSelFolder += _T("\\");
		AddNewFolder(szSelFolder.Mid(0,szSelFolder.GetLength()-1));		
	}
	else
	{
	
		CFileDialog	dlgFile (TRUE, NULL, NULL
			, OFN_HIDEREADONLY | OFN_ENABLESIZING | OFN_ALLOWMULTISELECT
			, _T ("모든 파일 (*.*)|*.*||")) ;

	   DWORD MAXFILE = 2562; //2562 is the max
	   dlgFile.m_ofn.nMaxFile = MAXFILE;
	   TCHAR* pc = new TCHAR[MAXFILE]; 
	   dlgFile.m_ofn.lpstrFile = pc;
	   dlgFile.m_ofn.lpstrFile[0] = NULL;


		if(dlgFile.DoModal () != IDOK ) return;

		POSITION pos = dlgFile.GetStartPosition();
		while(pos){
			AddNewFile(dlgFile.GetNextPathName(pos));
			
		}
	}
}


void CCpRenameDlg::AddNewFolder(CString strFolder)
{
	CPath ph(strFolder,TRUE);
	CString strFolderName,strLocation;

	strFolderName = ph.GetDir(ph.GetDirCount()-1);
	
	//int pos = strLocation.ReverseFind('\\');
	strLocation = strFolder.Mid(0,strFolder.GetLength()-strFolderName.GetLength());

	SHFILEINFO shInfo;

	memset(&shInfo, 0, sizeof(shInfo));
	
	SHGetFileInfo(strFolder,0, &shInfo, sizeof(shInfo), SHGFI_ICON | SHGFI_SMALLICON);
	
	int idx = m_pImageList->Add(shInfo.hIcon);	

	WIN32_FIND_DATA wfd;
	HANDLE hFind;

	if((hFind=FindFirstFile(strFolder, &wfd))==INVALID_HANDLE_VALUE) return;

	if ((wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
	{
			
		CTime Time(wfd.ftLastWriteTime);
				
		CString strTime=Time.Format(_T("%Y-%m-%d %p %I:%S")); 
		
		strTime.Replace(_T("AM"),_T("오전")); 
		strTime.Replace(_T("PM"),_T("오후")); 

		int index = m_fileList.InsertItem(0, strFolderName, idx);	
		m_fileList.SetItemText(index,2,_T("")); 
		m_fileList.SetItemText(index,3,strTime);
		m_fileList.SetItemText(index,4,strLocation);
		m_fileList.SetItemText(index,5,_T("")); 
	}
}


void CCpRenameDlg::AddNewFile(CString strFileName)
{
	CString strExt;
	CPath filePath(strFileName);
	
	strExt = filePath.GetExtension();

	WIN32_FIND_DATA wfd;
	HANDLE hFind;

	if((hFind=FindFirstFile(strFileName, &wfd))==INVALID_HANDLE_VALUE) return;

	if (!(wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
	{
		UINT64 fileSize = ((UINT64) wfd.nFileSizeHigh * ((UINT64) MAXDWORD + (UINT64) 1)) + (UINT64) wfd.nFileSizeLow;
		WCHAR szSize[MAX_PATH];
				
		USES_CONVERSION;
		StrFormatByteSizeW(fileSize, szSize, MAX_PATH);
		
		CTime Time(wfd.ftLastWriteTime);
				
		CString strTime=Time.Format(_T("%Y-%m-%d %p %I:%S")); 
		
		strTime.Replace(_T("AM"),_T("오전")); 
		strTime.Replace(_T("PM"),_T("오후")); 

		int index = m_fileList.InsertItem(0, filePath.GetFileName(), AddExtIcon(strExt));	
		m_fileList.SetItemText(index,2,W2CT(szSize));
		m_fileList.SetItemText(index,3,strTime);
		m_fileList.SetItemText(index,4,filePath.GetLocation());
		m_fileList.SetItemText(index,5,_T("")); 
	}

	RenameFileNameString();
}

void CCpRenameDlg::OnCpAddfolder() 
{
	CString szSelFolder;

	if(!SelFolder(szSelFolder)) return;

	int nCount=0;
	FindAllFile(szSelFolder,nCount);

	RenameFileNameString();
	
}

BOOL CCpRenameDlg::SelFolder(CString &strSelFolder)
{
	BROWSEINFO bi;
	ZeroMemory(&bi, sizeof(BROWSEINFO));

	bi.hwndOwner = m_hWnd;
	bi.ulFlags   = BIF_RETURNONLYFSDIRS;
	bi.lpszTitle = _T("폴더를 선택하세요."); 

	LPITEMIDLIST pidl = SHBrowseForFolder(&bi);

	BOOL bRet = FALSE;

	TCHAR szFolder[MAX_PATH*2];
	szFolder[0] = _T('\0');

	if (pidl)
	{
		if (SHGetPathFromIDList(pidl, szFolder))
		{
			bRet = TRUE;
		}

		IMalloc *pMalloc = NULL; 
		if (SUCCEEDED(SHGetMalloc(&pMalloc)) && pMalloc) 
		{  
			pMalloc->Free(pidl);  
			pMalloc->Release(); 
		}
	}

	if(bRet) strSelFolder=szFolder;

	return bRet;
}

void CCpRenameDlg::FindAllFile(CString strCurPath,int& nCount)
{
	UpdateData(TRUE);

	if(strCurPath.GetAt(strCurPath.GetLength()-1) == _T('\\'))
		strCurPath = strCurPath + _T("*.*");
	else
		strCurPath = strCurPath + _T("\\*.*");

	CFileFind find;
	BOOL bFind = find.FindFile(strCurPath);  

	while (bFind){
		bFind = find.FindNextFile();
		if(!find.IsDirectory()){
			if(!m_bFolder){			
				AddNewFile(find.GetFilePath());	
				nCount++;			
			}
		}
		else if(!find.IsDots()){
			if(m_bFolder) AddNewFolder(find.GetFilePath());
		}
	}  
}


void CCpRenameDlg::OnEditchangeCpFilename() 
{
	RenameFileNameString();
}

void CCpRenameDlg::OnSelchangeCpFilename() 
{
	int index=m_cbFileName.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbFileName.GetLBText(index,strTemp);

	m_cbFileName.SetWindowText(strTemp);

	RenameFileNameString();		
	
}


void CCpRenameDlg::OnEditchangeCpFindstr() 
{
	RenameFileNameString();
	
}

void CCpRenameDlg::OnSelchangeCpFindstr() 
{
	int index=m_cbFind.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbFind.GetLBText(index,strTemp);

	m_cbFind.SetWindowText(strTemp);

	RenameFileNameString();	
	
}


void CCpRenameDlg::OnEditchangeCpReplacestr() 
{
	RenameFileNameString();
	
}

void CCpRenameDlg::OnSelchangeCpReplacestr() 
{
	int index=m_cbReplace.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbReplace.GetLBText(index,strTemp);

	m_cbReplace.SetWindowText(strTemp);

	RenameFileNameString();		
}

void CCpRenameDlg::OnEditchangeCpSnum() 
{
	RenameFileNameString();	
}

void CCpRenameDlg::OnSelchangeCpSnum() 
{
	int index=m_cbStartNum.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbStartNum.GetLBText(index,strTemp);

	m_cbStartNum.SetWindowText(strTemp);

	RenameFileNameString();		
}






void CCpRenameDlg::OnEditchangeCpIncnum() 
{
		RenameFileNameString();		
	
}

void CCpRenameDlg::OnSelchangeCpIncnum() 
{
	int index=m_cbIncNum.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbIncNum.GetLBText(index,strTemp);

	m_cbIncNum.SetWindowText(strTemp);

	RenameFileNameString();		
	
}

void CCpRenameDlg::OnEditchangeCpDigit() 
{
		RenameFileNameString();		
	
}

void CCpRenameDlg::OnSelchangeCpDigit() 
{
	int index=m_cbDigit.GetCurSel();
	
	if(index<0) return;
	
	CString strTemp;
	m_cbDigit.GetLBText(index,strTemp);

	m_cbDigit.SetWindowText(strTemp);

	RenameFileNameString();		
	
}


void CCpRenameDlg::OnCpAutonum() 
{	
	RenameFileNameString();			
}


void CCpRenameDlg::RenameFileNameString()
{
	CString strFind,strReplace;
	CString strExpr,strStartNum,strIncNum,strDigit;
	int nStartNum,nIncNum,nDigit;

	UpdateData(TRUE);

	m_cbFind.GetWindowText(strFind);
	m_cbReplace.GetWindowText(strReplace);
	m_cbFileName.GetWindowText(strExpr);
	
	m_cbStartNum.GetWindowText(strStartNum);

	m_cbIncNum.GetWindowText(strIncNum);
	m_cbDigit.GetWindowText(strDigit);

	nStartNum = _ttoi((LPCTSTR)strStartNum); 
	nIncNum = _ttoi((LPCTSTR)strIncNum); 
	nDigit = _ttoi((LPCTSTR)strDigit); 

	if(nIncNum<=0){
		//AfxMessageBox("증가값이 잘못되었습니다.");
		return;
	}

	if(!m_bAutoDigit &&  nIncNum<=0){
		//AfxMessageBox("자릿수가 잘못되었습니다.");
		return;
	}

	
	for(int i=0;i<m_fileList.GetItemCount();i++)
	{
		CString strFileName,strFileTitle,strFileExt;
		CString strNewFileName;

		strFileName = m_fileList.GetItemText(i,0);

		CPath path(strFileName);

		strFileTitle = path.GetFileTitle();
		strFileExt = path.GetExtension();
		
		strFileTitle = ReplaceNameExpr(strFileTitle,strExpr,nStartNum,nIncNum,m_bAutoDigit,nDigit,i);
	
		if(strFind.GetLength()>0 ) {		
			strNewFileName = ReplaceString(strFileTitle,strFind,strReplace,m_bCase);			
		}
		else{
			strNewFileName = strFileTitle;			
		}
		strNewFileName+=strFileExt;


		m_fileList.SetItemText(i,1,strNewFileName);
	}

	m_fileList.SetItemTextColor(-1,1,RGB(255,0,0));
}

CString CCpRenameDlg::ReplaceString(CString strOld,CString strFind, CString strReplace,BOOL bCase)
{
	CString strRet;

	if(bCase){		
		strOld.Replace(strFind,strReplace);
		return strOld;
	}
	
	CString strTempName = strOld;

	strTempName.MakeUpper();
	strFind.MakeUpper();
	
	int nPos=0;
	
	for(;;){			
		int pos=strTempName.Find(strFind,nPos);

		CString strTemp;
		if(pos>=0){
			int nStart = pos+strFind.GetLength();
			strTemp.Format(_T("%s%s"),strOld.Mid(nPos,pos),strReplace); 
									

			strRet += strTemp;
			nPos = nStart;
		}
		else break;				
	}

	strRet+= strOld.Mid(nPos,strOld.GetLength()-nPos);
	
	return strRet;		
}

CString CCpRenameDlg::ReplaceNameExpr(CString strBase,CString strExpr,int nStartNum,int nIncNum, BOOL bAutoDigit,int nDigit,int index)
{
//	strExpr.MakeUpper();

	
	strExpr.Replace(_T("<N>"),strBase); 
	
	CTime t = CTime::GetCurrentTime();

	CString strDate = t.Format( _T("%Y%m%d")); 		
	CString strTime = t.Format( _T("%H%M%S")); 	

	strExpr.Replace(_T("<YMD>"),strDate); 
	strExpr.Replace(_T("<HMS>"),strTime); 

	int nPos=0;
	
	CString strNewExpr;

	for(;;){			
		int pos=strExpr.Find(_T("<N"),nPos); 
		if(pos<0) break;
		
		int pos1 = pos+2;
		if( pos1 >= strExpr.GetLength()) break;

		int pos3 = strExpr.Find(_T(">"),pos1); 
		if(pos3<0) break;

		strNewExpr += strExpr.Mid(nPos,pos);

		CString strTemp,strRet;
		strTemp = strExpr.Mid(pos,pos3-pos+1);
		
		strRet = EvalExpr(strBase,strTemp);

		
		if(strRet.GetLength()>0){
			strNewExpr += strRet;
		}
		else{
			strNewExpr += strTemp;
		}

		nPos = pos3+1;
	}

	strNewExpr += strExpr.Mid(nPos,strExpr.GetLength()-nPos);


	CString strNum;

	if(bAutoDigit){
		strNum.Format(_T("%d"),nStartNum+index*nIncNum); 
	}
	else{
		strNum.Format(_T("%d"),nStartNum+index*nIncNum); 
		
		if(strNum.GetLength()<nDigit){
			CString strDigit;

			for(int i=0;i<(nDigit-strNum.GetLength());i++) strDigit += _T("0"); 

			strNum = strDigit+strNum;
		}
	}
	
	strNewExpr.Replace(_T("<C>"),strNum); 

	return strNewExpr;
}

//strExpr  =  "<N1-3>"
CString CCpRenameDlg::EvalExpr(CString strBase,CString strExpr)
{
	CString strRet=_T(""); 
	int pos;


	pos = strExpr.Find(_T("-")); 
	if(pos<0) return strRet; 

	CString strTemp1,strTemp2;

	strTemp1 = strExpr.Mid(2,pos-2);
	strTemp2 = strExpr.Mid(pos+1, strExpr.GetLength()-pos-1);

	int nPos = _ttoi((LPCTSTR)strTemp1); 
	int nCount = _ttoi((LPCTSTR)strTemp2); 

	if(nPos ==0 || nCount ==0) return strRet;

	
	strRet = GetSubString(strBase,nPos-1,nCount);
	
	return strRet;
}



CString CCpRenameDlg::GetSubString(CString strText,int nPos,int nCount)
{
	int nStart,nEnd;
	int pos1 = 0,pos2=0;
	
	nStart=0;
	nEnd =0;

	while(pos1<strText.GetLength())
	{
		if(nStart==nPos) break;

		if(IsDBCSLeadByte(strText.GetAt(pos1))) pos1+=2;
		else pos1++;
		
		nStart++;
	}
	
	while(pos2<strText.GetLength())
	{
		if(nEnd==(nPos+nCount)) break;

		if(IsDBCSLeadByte(strText.GetAt(pos2))) pos2+=2;
		else pos2++;
		
		nEnd++;
	}
	
	return strText.Mid(pos1,pos2-pos1);	
}



void CCpRenameDlg::OnCpUp() 
{
	int index = m_fileList.GetNextItem( -1, LVNI_SELECTED);
	if(index<=0 || index>=m_fileList.GetItemCount()) return;

	m_fileList.SwapItems(index,index-1);
	//SwapListItem(index,index-1);	
}

void CCpRenameDlg::OnCpDown() 
{
	int index = m_fileList.GetNextItem( -1, LVNI_SELECTED);

	if(index<0 || index>=m_fileList.GetItemCount()-1) return;

	m_fileList.SwapItems(index,index+1);
	//SwapListItem(index,index+1);	
}

void CCpRenameDlg::SwapListItem(int index1,int index2)
{
	CString strItem1,strItem2;

	strItem1 = m_fileList.GetItemText(index1,0);
	strItem2 = m_fileList.GetItemText(index2,0);	
		
	m_fileList.SetItemText(index1,0,strItem2);
	m_fileList.SetItemText(index2,0,strItem1);

	CPath f1(strItem1);
	CPath f2(strItem2);

	int id1 = FindIconID(f1.GetExtension());
	int id2 = FindIconID(f2.GetExtension());


	if(id1!=id2){	
		HICON icon1=m_pImageList->ExtractIcon(id1);
		HICON icon2=m_pImageList->ExtractIcon(id2);

		if(m_pImageList->GetImageCount()>1){	
			m_pImageList->Replace(index1,icon2);
			m_pImageList->Replace(index2,icon1);
		}
	}

	

	m_fileList.SetItemState(index2,LVIS_SELECTED | LVIS_FOCUSED , LVIS_SELECTED | LVIS_FOCUSED);
}



void CCpRenameDlg::OnCpEdit() 
{
	DirectRenameDlg dd;
	CString strNames;
	
	if(m_fileList.GetItemCount()==0) return;
	
	for(int i=0;i<m_fileList.GetItemCount();i++)
	{
		strNames += m_fileList.GetItemText(i,0);		
		strNames += _T("\r\n"); 
	}
	
	dd.SetNames(strNames);
	
	if(dd.DoModal()!=IDOK) return;
		
	CStringArray strArr;
	
	dd.GetLineStr(strArr);

	if(strArr.GetSize()!= m_fileList.GetItemCount()){
		AfxMessageBox(_T("입력한 파일명 갯수가 맞지 않습니다.")); 
		return;
	}

	for(int i=0;i<strArr.GetSize();i++)
	{
		CString strText;

		strText = strArr.GetAt(i);

		m_fileList.SetItemText(i,1,strText);
	}
}

BOOL CCpRenameDlg::RenameFile(LPCTSTR szFrom,LPCTSTR szTo)
{
	int ret;

	ret = _trename(szFrom,szTo); 

	if(ret==0) return TRUE;

	return FALSE;
}

void CCpRenameDlg::OnCpRename() 
{
	UpdateData(TRUE);

	int nCount=0;

	AddComboString(&m_cbFileName);
	AddComboString(&m_cbFind);
	AddComboString(&m_cbReplace);
	AddComboString(&m_cbStartNum);
	AddComboString(&m_cbIncNum);
	AddComboString(&m_cbDigit);

	
	m_report.RemoveAll();
	m_fromList.RemoveAll();
	m_toList.RemoveAll();

	if(m_fileList.GetItemCount()==0) return;

	for(int i=0;i<m_fileList.GetItemCount();i++)
	{
		CString strFrom,strTo;

		strFrom = m_fileList.GetItemText(i,4) + m_fileList.GetItemText(i,0);		
		strTo  =  m_fileList.GetItemText(i,4) + m_fileList.GetItemText(i,1);		
		
		m_fromList.Add(strFrom);
		m_toList.Add(strTo);


		CString strReport;
		
		if(strFrom.CompareNoCase(strTo)!=0){		
			if(RenameFile((LPCTSTR)strFrom,(LPCTSTR)strTo)){
				strReport.Format(_T("[성공] %s -> %s\n"),strFrom,strTo); 								 
				m_report.Add(strReport);
				nCount++;
			}
			else
			{
				strReport.Format(_T("[실패] %s -> %s\n"),strFrom,strTo); 
				m_report.Add(strReport);
			}
		}
		else nCount++;

		m_fileList.SetItemText(i,5,strReport);
	}
	if(nCount == m_fileList.GetItemCount()){
		AfxMessageBox(_T("파일(or폴더)명 변환이 성공적으로 이루어졌습니다")); 
	}
	else{
		AfxMessageBox(_T("파일(or폴더)명 변환이 일부만 성공했습니다.")); 
	}
	
	SaveReport();
	m_fileList.DeleteAllItems();
}


void CCpRenameDlg::SaveReport()
{
	if(m_report.GetSize()==0) return;

	FILE* fp;

	CString  strReportFile = m_strPath + _T("CpRename.txt"); 
	
	fp = _tfopen((LPCTSTR)strReportFile,_T("w+")); 

	if(fp==NULL) return;

	for(int i=0;i<m_report.GetSize();i++)
	{
		_fputts(m_report.GetAt(i),fp); 
	}

	fclose(fp);
}
void CCpRenameDlg::OnCpUndo() 
{
	UpdateData(TRUE);

	m_report.RemoveAll();

	int nCount =0;
	for(int i=0;i<m_fromList.GetSize();i++)
	{
		CString strFrom,strTo,strReport;

		strFrom = m_toList.GetAt(i);
		strTo  =  m_fromList.GetAt(i);
		
		if(RenameFile((LPCTSTR)strFrom,(LPCTSTR)strTo)){
			strReport.Format(_T("[복원 성공] %s ->  %s\n"),strFrom,strTo); 
			m_report.Add(strReport);
			nCount++;
		}
		else
		{
			strReport.Format(_T("[실패] %s -> %s\n"),strFrom,strTo);	 						 
			m_report.Add(strReport);
		}
	}

	if(nCount == m_fromList.GetSize()){
		AfxMessageBox(_T("파일(or폴더)명 복원이 성공적으로 이루어졌습니다")); 
	}
	else{
		AfxMessageBox(_T("파일(or폴더)명 복원이 일부만 성공했습니다.")); 
	}


	m_fromList.RemoveAll();
	m_toList.RemoveAll();

	SaveReport();


		
}

void CCpRenameDlg::OnCpReport() 
{	
	CString  strReportFile = m_strPath + _T("CpRename.txt"); 

	ShellExecute(NULL,_T("open"),strReportFile,NULL,NULL,SW_SHOWNORMAL); 
}


BOOL CCpRenameDlg::ReadVar()
{	
	CFileFind finder;

	m_strVarFile = m_strPath + _T("CpRename.info"); 
	
	if(!finder.FindFile(m_strVarFile)) return FALSE;

	
	CIniFile iniFile(m_strVarFile);	
	
	CString strLine;

	strLine = iniFile.GetKeyValue(_T("FileName"),_T("CpRename")); 	
	SetComboBox(&m_cbFileName,strLine);

	if(m_cbFileName.GetCount()>0) m_cbFileName.SetCurSel(0);

	strLine = iniFile.GetKeyValue(_T("FindString"),_T("CpRename"));	 
	SetComboBox(&m_cbFind,strLine);

	strLine = iniFile.GetKeyValue(_T("ReplaceString"),_T("CpRename")); 	
	SetComboBox(&m_cbReplace,strLine);

	strLine = iniFile.GetKeyValue(_T("StartNum"),_T("CpRename")); 	
	SetComboBox(&m_cbStartNum,strLine);

	if(m_cbStartNum.GetCount()>0) m_cbStartNum.SetCurSel(0);

	strLine = iniFile.GetKeyValue(_T("IncNum"),_T("CpRename"));	 
	SetComboBox(&m_cbIncNum,strLine);

	if(m_cbIncNum.GetCount()>0) m_cbIncNum.SetCurSel(0);

	strLine = iniFile.GetKeyValue(_T("Digit"),_T("CpRename")); 	
	SetComboBox(&m_cbDigit,strLine);

	if(m_cbDigit.GetCount()>0) m_cbDigit.SetCurSel(0);


	strLine = iniFile.GetKeyValue(_T("UseCase"),_T("CpRename")); 	
	
	if(strLine == _T("0"))	m_bCase = FALSE; 
	else				m_bCase = TRUE;
	
	strLine = iniFile.GetKeyValue(_T("AutoDigit"),_T("CpRename")); 	

	if(strLine == _T("0"))	m_bAutoDigit = FALSE; 
	else				m_bAutoDigit = TRUE;

//	strLine = iniFile.GetKeyValue("FolderMode","CpRename");	

//	if(strLine == "0")	m_bFolder = FALSE;
//	else				m_bFolder = TRUE;

	return TRUE;
}


void CCpRenameDlg::SetComboBox(CComboBox* pCombo,CString strData)
{
	CToken tok((LPCTSTR)strData, _T(",")); 
	TSTDSTRING token; // 2007.1 x64 Migration														
	
	while(tok.Next(token)){
		CString strLine;

		strLine = token.c_str(); // x64...

		if(strLine.GetLength()>0){		
			pCombo->AddString(strLine);
		}
	}	
}

void CCpRenameDlg::SaveVar()
{
	FILE* fp;

	m_strVarFile = m_strPath + _T("CpRename.info"); 
	
	fp = _tfopen((LPCTSTR)m_strVarFile,_T("w+")); 

	if(fp==NULL) return;
	
	_fputts(_T("[CpRename]\n"),fp); 

	CString strLine,strTemp;

	GetComboString(&m_cbFileName,strTemp);
 
	strLine.Format(_T("FileName=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbFind,strTemp);

	strLine.Format(_T("FindString=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbReplace,strTemp);

	strLine.Format(_T("ReplaceString=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	
	strLine.Format(_T("UseCase=%d\n"),m_bCase); 
	_fputts((LPCTSTR)strLine,fp); 


	GetComboString(&m_cbStartNum,strTemp);

	strLine.Format(_T("StartNum=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbIncNum,strTemp);

	strLine.Format(_T("IncNum=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 


	strLine.Format(_T("AutoDigit=%d\n"),m_bAutoDigit); 
	_fputts((LPCTSTR)strLine,fp); 

	GetComboString(&m_cbDigit,strTemp);

	strLine.Format(_T("Digit=%s\n"),(LPCTSTR)strTemp); 
	_fputts((LPCTSTR)strLine,fp); 

//	strLine.Format("FolderMode=%d\n",m_bFolder);
//	fputs((LPCTSTR)strLine,fp);

	fclose(fp);
}

void CCpRenameDlg::AddComboString(CComboBox* pCombo)
{
	CString strTemp;

	pCombo->GetWindowText(strTemp);

	if(pCombo->FindString(0,strTemp)>=0) return;

	pCombo->AddString(strTemp);

}

void CCpRenameDlg::GetComboString(CComboBox* pCombo,CString& strLine)
{
	CString strTemp;

	strLine = _T(""); 
	
	for(int i=0;i<pCombo->GetCount();i++)
	{
		pCombo->GetLBText(i,strTemp);
	
		if(strTemp.GetLength()==0) continue;
		
		strLine +=strTemp;
		strLine +=_T(","); 

		if(i>10) break;
	}

}

void CCpRenameDlg::OnDone() 
{
	UpdateData(TRUE);	

	AddComboString(&m_cbFileName);
	AddComboString(&m_cbFind);
	AddComboString(&m_cbReplace);
	AddComboString(&m_cbStartNum);
	AddComboString(&m_cbIncNum);
	AddComboString(&m_cbDigit);

	SaveVar();

	CDialog::OnCancel();	
}

void CCpRenameDlg::ReadSetting()
{
	m_strSetFile = m_strPath + _T("CpRename.dat"); 

	CIniFile iniFile(m_strSetFile);	
	
	CString strLine;

	strLine = iniFile.GetKeyValue(_T("Count"),_T("CpRename"));	 
	int nCount = _ttoi((LPCTSTR)strLine); 

	if(nCount<=0) return;

	for(int i=0;i<nCount;i++){
		CString strKey;

		CPRENDATA* pData = new CPRENDATA;

		strKey.Format(_T("RenameData%d"),i+1); 
		strLine = iniFile.GetKeyValue(_T("Name"),strKey); 	
		pData->szName = strLine;
		
		m_cbSetting.AddString(strLine);

		strLine = iniFile.GetKeyValue(_T("FileName"),strKey); 
		pData->szFileName = strLine;

		strLine = iniFile.GetKeyValue(_T("FindString"),strKey);	
		pData->szFind = strLine;

		strLine = iniFile.GetKeyValue(_T("ReplaceString"),strKey); 	
		pData->szReplace = strLine;

		strLine = iniFile.GetKeyValue(_T("StartNum"),strKey); 	
		pData->szStartNum = strLine;

		strLine = iniFile.GetKeyValue(_T("IncNum"),strKey);	 
		pData->szIncNum = strLine;

		strLine = iniFile.GetKeyValue(_T("Digit"),strKey);	 
		pData->szDigit = strLine;

		strLine = iniFile.GetKeyValue(_T("Case"),strKey);	 
		if(strLine == _T("0"))	pData->bCase = FALSE; 
		else				pData->bCase = TRUE;		

		strLine = iniFile.GetKeyValue(_T("AutoDigit"),strKey);	 
		if(strLine == _T("0"))	pData->bAutoDigit = FALSE; 
		else				pData->bAutoDigit = TRUE;		

		m_renList[pData->szName]=pData;
	
	}
}

void CCpRenameDlg::OnCpSave() 
{
	CString strName;

	m_cbSetting.GetWindowText(strName);
	if(strName.GetLength()==0){
		AfxMessageBox(_T("이름을 입력하세요")); 
		return;
	}

	if(m_cbSetting.FindString(0,strName)>=0){
		if(AfxMessageBox(_T("같은 이름이 존재합니다.\r\n덮어쓰시겠습니까?"),MB_YESNO|MB_ICONQUESTION)==IDNO) return; 
	}

	CPRENDATA* pData = GetSettingData();
	
	CpRenameIterator it = m_renList.find(strName);
	
	if(it != m_renList.end()){ // 같은이름이 존재
		CPRENDATA* pOldData = m_renList[strName];
		
		delete pOldData;
		m_renList[strName] = pData;
	}
	else{
		m_renList[strName] = pData;
	}
	

	FILE* fp;

	m_strSetFile = m_strPath + _T("CpRename.dat"); 
	
	fp = _tfopen((LPCTSTR)m_strSetFile,_T("w+")); 
	if(fp==NULL) return;
	
	_fputts(_T("[CpRename]\n"),fp); 

	CString strLine;

	strLine.Format(_T("Count=%d\n"),m_renList.size()); 
	_fputts(strLine,fp); 
	
	int nCount =0;
	for(it = m_renList.begin(); it != m_renList.end(); it++) {				
		CPRENDATA* pData = (*it).second;

		strLine.Format(_T("[RenameData%d]\n"),++nCount);  
		_fputts(strLine,fp); 

		strLine.Format(_T("Name=%s\n"),pData->szName);				_fputts(strLine,fp); 
		strLine.Format(_T("FileName=%s\n"),pData->szFileName);		_fputts(strLine,fp); 
		strLine.Format(_T("FindString=%s\n"),pData->szFind);		_fputts(strLine,fp); 
		strLine.Format(_T("ReplaceString=%s\n"),pData->szReplace);	_fputts(strLine,fp); 
		strLine.Format(_T("StartNum=%s\n"),pData->szStartNum);		_fputts(strLine,fp); 
		strLine.Format(_T("IncNum=%s\n"),pData->szIncNum);			_fputts(strLine,fp); 
		strLine.Format(_T("Digit=%s\n"),pData->szDigit);			_fputts(strLine,fp); 

		strLine.Format(_T("Case=%d\n"),pData->bCase);				_fputts(strLine,fp); 
		strLine.Format(_T("AutoDigit=%d\n"),pData->bAutoDigit);		_fputts(strLine,fp); 

	}
	

	fclose(fp);

	AfxMessageBox(_T("셋팅값이 정상적으로 저장되었습니다.")); 


}

CPRENDATA* CCpRenameDlg::GetSettingData()
{	
	CString strData;

	UpdateData(TRUE);
	
	CPRENDATA* pData = new CPRENDATA;

	m_cbSetting.GetWindowText(strData);
	pData->szName = strData;

	m_cbFileName.GetWindowText(strData);
	pData->szFileName = strData;

	m_cbFind.GetWindowText(strData);
	pData->szFind = strData;

	m_cbReplace.GetWindowText(strData);
	pData->szReplace = strData;

	m_cbStartNum.GetWindowText(strData);
	pData->szStartNum = strData;

	m_cbIncNum.GetWindowText(strData);
	pData->szIncNum = strData;

	m_cbDigit.GetWindowText(strData);
	pData->szDigit = strData;

	pData->bAutoDigit = m_bAutoDigit;
	pData->bCase = m_bCase;
	
	return pData;
}

void CCpRenameDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	CpRenameIterator it;
	
	if(m_renList.size()==0) return;

	for(it = m_renList.begin(); it != m_renList.end(); it++) {		
		delete (*it).second;
	}
	m_renList.clear();
	
}

void CCpRenameDlg::OnSelchangeCpSetlist() 
{
	int index = m_cbSetting.GetCurSel();

	if(index<0) return;

	CString strName;
	m_cbSetting.GetLBText(index,strName);

	CpRenameIterator it = m_renList.find(strName);
	
	if(it != m_renList.end()){ // 같은이름이 존재
		CPRENDATA* pData = m_renList[strName];
		if(pData!=NULL) 	ShowData(pData);
	}	
}

void CCpRenameDlg::ShowData(CPRENDATA* pData)
{
	m_cbFileName.ResetContent();
	m_cbFind.ResetContent();
	m_cbReplace.ResetContent();
	m_cbStartNum.ResetContent();
	m_cbIncNum.ResetContent();
	m_cbDigit.ResetContent();

	m_cbFileName.SetWindowText(pData->szFileName);
	m_cbFind.SetWindowText(pData->szFind);
	m_cbReplace.SetWindowText(pData->szReplace);
	m_cbStartNum.SetWindowText(pData->szStartNum);
	m_cbIncNum.SetWindowText(pData->szIncNum);
	m_cbDigit.SetWindowText(pData->szDigit);
	  
	m_bAutoDigit = pData->bAutoDigit;
	m_bCase = pData->bCase;

	UpdateData(FALSE);
}

BOOL CCpRenameDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->wParam == VK_DELETE) 
	{
		if (GetFocus()->GetDlgCtrlID()==IDC_CP_FLIST)	//-- by iknow... 2005.11.16 --//
		{
			OnDeleteFileList();	
			return TRUE;
		}
	}

	//-- by iknow... 2005.7.11 --//
	if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_LBUTTONUP )
	{
		CWnd *pWnd = GetFocus();
		if (pWnd && m_bDetect)
		{
			if (pWnd->GetParent()->GetDlgCtrlID()==IDC_CP_FILENAME||pWnd->GetDlgCtrlID()==IDC_CP_FILENAME)
			{				
				DWORD dwVal = m_cbFileName.GetEditSel();
				m_nStartTmp = HIWORD(dwVal);
				m_nEndTmp = LOWORD(dwVal);
			}
		}	
	}


	return CDialog::PreTranslateMessage(pMsg);
}

void CCpRenameDlg::OnDeleteFileList()
{
	int index = m_fileList.GetNextItem( -1, LVNI_SELECTED);
	if (index==-1)	return;
	

	CUIntArray selArr;

	POSITION pos = m_fileList.GetFirstSelectedItemPosition();
	while (pos){
		index = m_fileList.GetNextSelectedItem(pos);
		selArr.Add(index);			
	}

	int nCount=0;
	for(int i=0;i<selArr.GetSize();i++){
		m_fileList.DeleteItem(selArr.GetAt(i)-nCount++);
	}	
}

void CCpRenameDlg::OnCbnKillfocusCpFilename()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nStart = m_nStartTmp;
	m_nEnd = m_nEndTmp;
	m_bDetect = FALSE;
}



void CCpRenameDlg::OnCbnSetfocusCpFilename()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bDetect = TRUE;
}


