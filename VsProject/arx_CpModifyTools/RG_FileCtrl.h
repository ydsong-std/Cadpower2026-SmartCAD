// filectrol.h : header file
#ifndef __FILECTROL_H
#define __FILECTROL_H

#define RF_ERROR   -1.0e10
#define IF_ERROR   -32766

class  RgFileCtrl{
public:
	RgFileCtrl();
	~RgFileCtrl();

public:
	FILE*	m_fp;
	BOOL	m_OpenStatus;
	CString	m_fild;
	BOOL	m_bTabConvert;  //--- Tab을 space로 변환
	
	char*   m_string;

public:
	void	fileClose();
	BOOL	readOpen(LPCTSTR);
	BOOL	writeOpen(LPCTSTR sFile);
	BOOL	open(LPCTSTR sFile, LPCTSTR smode=_T("rw"));

	void	setTabConvert(BOOL bconv) { m_bTabConvert=bconv; }

	double  convfloat(LPCTSTR sval);
	int		convint(LPCTSTR sval);

	//int     getString(CString& str, TCHAR split=';');
	int     getString(CString& str);

	double	getReal();
	int		getInt();
	BOOL	FindString(LPCTSTR sFild, bool bMask=false);

	void	setFild(LPCTSTR lpsFild);
	int		getFild(LPCTSTR sFild, CString& String);

	BOOL	next();
	BOOL	nextLine();

	BOOL	putString(LPCTSTR str);
	BOOL	putStringf(PTSTR sz,...);

public:

	char*    ConvertWcharTochar(LPCTSTR from, UINT codepage=CP_ACP);
	void     ConvertcharToWchar(const char* from, LPTSTR to, UINT codepage=CP_ACP);
};

#endif