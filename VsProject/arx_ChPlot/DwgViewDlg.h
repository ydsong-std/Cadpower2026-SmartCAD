#pragma once
// DwgViewDlg 대화 상자입니다.

class DwgViewDlg : public CDialog
{
	DECLARE_DYNAMIC(DwgViewDlg)

public:
	struct ViewItem
	{
		double dLowerLeftX;
		double dLowerLeftY;
		double dUpperRightX;
		double dUpperRightY;
	};

	DwgViewDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~DwgViewDlg();

	void LoadDwgViewData();
	void SaveDwgViewData();

	void ShowView(LPCTSTR lpszViewName);
	void MakeView();

public:
	CListBox m_ListView;

// 대화 상자 데이터입니다.
	enum { IDD = IDD_VIEW_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonViewUp();
	afx_msg void OnBnClickedButtonViewDown();
	afx_msg void OnBnClickedButtonViewAdd();
	afx_msg void OnBnClickedButtonViewDel();
	afx_msg void OnBnClickedButtonViewShow();
	virtual BOOL OnInitDialog();
	virtual BOOL DestroyWindow();
protected:
	virtual void OnOK();
	virtual void OnCancel();
public:
	afx_msg void OnLbnDblclkListView();
};
