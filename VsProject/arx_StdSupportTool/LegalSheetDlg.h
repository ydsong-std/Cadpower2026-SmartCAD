# pragma once
#include "resource.h"
#include "afxwin.h"
#include "DwgStatic.h"
#include "afxext.h"
#include "afxcmn.h"

# define     DESELECT_COLOR     RGB(235,235,235)
# define     SELECTED_COLOR     RGB(255,255,0)

class CLegalSheetDlg : public CDialog
{
	DECLARE_DYNAMIC(CLegalSheetDlg)
public:
	CLegalSheetDlg(CStdSheetData* sData, CWnd* pParent = NULL);
	virtual ~CLegalSheetDlg();

	enum { IDD = IDD_LEGAL_SHEET };
	
	void Init();

private:
	CStdSheetData*  m_sheetData;
	double          m_dScale;
	UINT            m_uiA3;
	UINT            m_uiA2;
	UINT            m_uiA1;
	UINT            m_uiA0;
	CButton         m_btn_vert;
	CButton         m_btn_hor;
	CSpinButtonCtrl m_spin_scale;
	COLORREF        m_vRGB;
	COLORREF        m_hRGB;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL    OnInitDialog();
	afx_msg HBRUSH  OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void    OnBnClickedRadVa3();
	afx_msg void    OnBnClickedRadHa3();
	afx_msg void    OnBnClickedOk();
	afx_msg void    OnDeltaposSpnScale(NMHDR *pNMHDR, LRESULT *pResult);
};
