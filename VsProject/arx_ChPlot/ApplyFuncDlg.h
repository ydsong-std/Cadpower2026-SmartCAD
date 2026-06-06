#pragma once

#include "resource.h"



// ApplyFuncDlg 대화 상자입니다.

class ApplyFuncDlg : public CDialog
{
	DECLARE_DYNAMIC(ApplyFuncDlg)

	enum Options
	{
		kDelFilter =		0x1,
		kDelGhost =			0x2,
		kDelEmptyGroup =	0x4,
		kPurge =			0x8,
		kUpdateLimits =		0x10,
		kZoomExtents =		0x20,
		kMakePreview =		0x40,
		kInitUcs =			0x80,
		kConvertFormat =	0x100,
	};


public:
	ApplyFuncDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~ApplyFuncDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_APPLYFUNC_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bDelFilter;
	BOOL m_bDelGhost;
	BOOL m_bDelEmptyGroup;
	BOOL m_bPurge;
	BOOL m_bUpdateLimits;
	BOOL m_bZoomExtents;
	BOOL m_bMakePreview;
	BOOL m_bInitUcs;
	BOOL m_bConvertFormat;

	int	 m_nFormat;			//	<AcApDocument::SaveFormat>
	CComboBox m_comboFormat;
	const CStringArray* m_pFilearray;

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();

	int LoadProfile(void);
	int SaveProfile(void);

	void GetDlgData(int& rnChkVal, int& rnFormat);
};
