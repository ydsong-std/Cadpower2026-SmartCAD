#pragma once

#include "Resource.h"
#include "SignsMan.h"
// DwgNameDlg dialog

class DwgNameDlg : public CDialog
{
	DECLARE_DYNAMIC(DwgNameDlg)

public:
	DwgNameDlg(DwgNameData* pData, CWnd* pParent = NULL);   // standard constructor
	virtual ~DwgNameDlg();

	DwgNameData* m_pData;

	CBitmap      m_TypeImg;  //Type ¿ÃπÃ¡ˆ

	CAcadColorButton   m_BtnColor;
	CSpinButtonCtrl    m_SpinCtrl1;
	CSpinButtonCtrl    m_SpinCtrl2;
	CSpinButtonCtrl    m_SpinCtrl3;

	void TypeChange(int type);
	void SetColor(CAcadColorButton& rCButn, int nClr);

// Dialog Data
	enum { IDD = IDD_DWGNAME_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

	virtual BOOL OnInitDialog();
	virtual void OnOK();

	afx_msg void OnBnClickedType1();
	afx_msg void OnBnClickedType2();
	afx_msg void OnBnClickedBtnColor();
	afx_msg void OnDeltaposSpin1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpin2(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpin3(NMHDR *pNMHDR, LRESULT *pResult);
};
