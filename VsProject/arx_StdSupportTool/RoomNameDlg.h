#pragma once

#include "Resource.h"
#include "SignsMan.h"

class RoomNameDlg : public CDialog
{
	DECLARE_DYNAMIC(RoomNameDlg)

public:
	RoomNameDlg(RoomNameData* pData, CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~RoomNameDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ROOMNAME_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	RoomNameData* m_pData;

	CAcadColorButton   m_BtnLineColor;

	void TypeChange(int type);
	void SetColor(CAcadColorButton& rCButn, int nClr);
public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg void OnBnClickedType1();
	afx_msg void OnBnClickedType2();
	afx_msg void OnBnClickedType3();
	afx_msg void OnBnClickedType4();
	afx_msg void OnBnClickedType5();
	afx_msg void OnBnClickedType6();
	afx_msg void OnBnClickedBtnColor1();
	afx_msg void OnDeltaposSpin(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpin2(NMHDR *pNMHDR, LRESULT *pResult);
};
