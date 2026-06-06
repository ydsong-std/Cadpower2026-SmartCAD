#ifndef __SHFILEINFO_H__
#define __SHFILEINFO_H__

typedef struct
{
	BOOL	bDateCheck;		// 화일날짜 검사
	int		iDateMode;		// 0=수정날짜, 1=만든날짜
	CTime	dDateStart;		// 시작날짜
	CTime	dDateEnd;		// 끝날짜

	BOOL	bSizeCheck;		// 화일크기 검사
	long	fSizeMax;		// 최대값	-1=무시
	long	fSizeMin;		// 최소값	-1=무시
} FILEMASK;

/////////////////////////////////////////////////////////////////////////////
// CSHFileInfo class

class  CSHFileInfo
{
// Construction
public:
	CSHFileInfo(LPCTSTR lpszFileName = NULL);
	CSHFileInfo(CFileFind *pFoundFile);

// Attributes
public:
    int			m_iImageIndex;
    CString		m_strPath;
    CString		m_strInitDir;
    CString		m_strSelDir;
    CString		m_strTitle;
protected:
	CFileFind	m_finder;
	CFileFind*	m_pFoundFile;
	CString		m_strFileName;
	TCHAR		m_szDrive[_MAX_DRIVE];
	TCHAR		m_szDir[_MAX_DIR];
	TCHAR		m_szFname[_MAX_FNAME];
	TCHAR		m_szExt[_MAX_EXT];

// Operations
public:
	CString GetFileSize();
	CString GetLastWriteTime();
	CString GetCreationTime();
	CString	GetDisplayName();
	
	double	GetFileSizef(BOOL bMega=true);
	void	GetLastWriteTime(CTime& time);
	void	GetCreationTime(CTime& time);

	int 	GetIconIndex();
	void	SetFileName(LPCTSTR lpszFileName=NULL);
	CString	GetFileName();
	CString	GetRoot();
	CString	GetFileTitle();
	CString GetFileExt();
	CString	GetDescription();
	bool	Exist();
	void	GetSystemImageList(CImageList * pSmallList, CImageList * pLargeList);
	BOOL	BrowseForFolder(CWnd* pParentWnd);
	BOOL	CheckMask(FILEMASK& data);

// Implementation
public:
	virtual ~CSHFileInfo();
};

/////////////////////////////////////////////////////////////////////////////

#endif // __SHFILEINFO_H__

