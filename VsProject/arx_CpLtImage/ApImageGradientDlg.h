#ifndef CAP_IMAGEGRADIENTDLG_H
#define CAP_IMAGEGRADIENTDLG_H

#include "resource.h"
//#include "ApTabPage.h"	//-- by iknow... 2006.6.9 --// Common의 TabPageSSL.h 로 통합..


#include "ApColorButton.h"

class CApImageGradientDlg : public CTabPageSSL
{	
#ifndef _ACR15
	DECLARE_DYNCREATE(CApImageGradientDlg)
#endif	

public:
	CApImageGradientDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CApImageGradientDlg();

	
	inline	CString GetImageFile(){ return m_strImageFile;};
	CString			GetImageName();
	inline  void	SetImageFile(CString strFile){ m_strImageFile=strFile;};
	void			RegWrite();
	
// 대화 상자 데이터입니다.
	enum { IDD = IDD_AP_GRADENT1 };

private:
	CListCtrl		m_ListCtrl;	
	CImageList		m_ImageList;
	CString			m_strImagePath;
	CString			m_strImageFile;
	CString			m_strRegPath;

	int				m_nImageWidth;
	int				m_nImageHeight;

	void	RegRead();
	void	InitGradientList();
	void	DeleteImageList();	
	void	DisplayImageList(CStringArray& fileList);
	void	DrawBitmap(CString filename,CDC* pDC,int nWidth,int nHeight);
	CString GetFileName(CString& pathName);	
	void	GetFileList(CStringArray& fileList);
	void	SortStringArray (CStringArray& csa, BOOL bDescending=FALSE);
	void	GetImageList(CStringArray& fileList);
	BOOL	IsExistFile(CString strFile);
	CString GetFileTitle(CString& pathName);
	int		FindImageIndex(CStringArray& fileList,CString strFile);
	void	GetSelImageFile();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};


#endif