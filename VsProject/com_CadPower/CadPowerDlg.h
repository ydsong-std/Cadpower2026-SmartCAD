// CadPowerDlg.h : header file
//

#if !defined(AFX_CADPOWERDLG_H__8219A39D_BE40_482B_A891_233431D377D6__INCLUDED_)
#define AFX_CADPOWERDLG_H__8219A39D_BE40_482B_A891_233431D377D6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#include "Key.h"

/////////////////////////////////////////////////////////////////////////////
// CCadPowerDlg dialog

//struct MenuData
//{
//	CString acad; // AutoCAD가 설치된 Path
//	CString profile; // AutoCAD에 기본으로 잡히는 Support Path
//	CString serialNumber; // AutoCAD의 Serial Number
//	CString productName; // 해당 AutoCAD의 정확한 제품명
//	CString regPath; // 해당 AutoCAD의 Registry Path
//	int selection; // AutoCAD type 구분 (R14 - 1, R15 - 2, R16 - 3,...)
//	BOOL draw; // sort되었는지 안되었는지... - 사용 안함
//	HICON icon; // 연결시킬 icon의 handle
//};


class CCadPowerDlg : public CDialog
{
// Construction
public:
	CCadPowerDlg(CWnd* pParent = NULL);	// standard constructor
	CString GetSelectedString()	{ return m_keyArray[m_selectItem]; }

// Dialog Data
	//{{AFX_DATA(CCadPowerDlg)
	enum { IDD = IDD_CADPOWER_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCadPowerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL



private:
	HICON GetIcon(const CpAcInfo& rAc);
	void AddButton(CDC &dc, CString productName, int count, HICON icon);
	DWORD SetFontAndColor(CDC &dc, CFont &font, CFont *oldfont, CGdiObject * oldobj);
	void ReleaseFontAndColor(CDC &dc, CFont &font, CFont *oldfont, CGdiObject * oldobj);

	CStringArray m_keyArray;
	CString m_strSel;

//	void CopyMenuData(MenuData &source, MenuData &target);
//	int GetInfo();
//	BOOL CheckAddingStatus(CString ver, CString productId, CString localeId, int count);

//	void DupeDataCheck(int count, CString acadLocation, BOOL &addOk);
//	void SortList();
	//void AddMenuData(HICON icon,
	//				BOOL draw,
	//				CString acad,
	//				CString productName,
	//				CString profile,
	//				CString serialNumber,
	//				CString regPath,
	//				int count);

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CCadPowerDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CSize m_buttonSize;
	int leftMargin;
	int rightMargin;
	int topMargin;
	int bottomMargin;
	int iconGab;
	int iconToTextGab;
	int xGab, yGab;

public:	
	int m_selectItem;
//	MenuData m_menuData[16];


};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CADPOWERDLG_H__8219A39D_BE40_482B_A891_233431D377D6__INCLUDED_)
