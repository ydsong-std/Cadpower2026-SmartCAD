#pragma once


// CMakeLayerDlg 대화 상자입니다.

class CMakeLayerDlg : public CDialog
{
	DECLARE_DYNAMIC(CMakeLayerDlg)

public:
	CMakeLayerDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMakeLayerDlg();

	void	InitListCtrl(CXListCtrl& list);
	void	LoadListData(CXListCtrl& list);

	void	InitCombo();
	AcDbObjectId GetLinetypeId(CString linetype);
	void MakeLayer(CString layer, int Color, CString linetype);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_MAKELAYER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bUpdate;
	CComboBox m_LahCombo;
	CXListCtrl m_LayerList;
	CString m_strCurLah;

	afx_msg void OnCbnSelchangeMlComboLah();
	afx_msg void OnBnClickedMlButtonAdd();
	afx_msg void OnBnClickedOk();
	afx_msg void OnNMDblclkMlListLayer(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL OnInitDialog();
};
