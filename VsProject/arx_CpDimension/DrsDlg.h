#if !defined(AFX_DRSDLG_H__8FC9DCE4_CBC6_11D2_BD6D_004845807D0F__INCLUDED_)
#define AFX_DRSDLG_H__8FC9DCE4_CBC6_11D2_BD6D_004845807D0F__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DrsDlg.h : header file
#include "afxtempl.h"
//#include "cbbutton.h"
//#include "colorbtn.h"
#include "layercombobox.h"
#include "editex.h"
#include "resource.h"



//
//struct _NumBuf {
//	int type; //0 : 숫자   1 : 연산자
//	double data;
//};

struct _NameBuf {
	ads_name ename;
	double dist;
};

struct _NumBuf {
	int type; //0 : 숫자   1 : 연산자
	double data;
};





/////////////////////////////////////////////////////////////////////////////
// CDrsDlg dialog

class CDrsDlg : public CDialog
{
// Construction
public:

//	LayerPart
	void GetLayers();
	void SetColorBtn();
	COLORREF GetRGBColor(int acadcolor, CString LAYER);
	void PrintColorText();

	CButtonColor m_cencolorbtn, m_txtcolorbtn, m_symcolorbtn;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	int m_cencolor, m_txtcolor, m_symcolor;
	CString m_cenlayer, m_txtlayer, m_symlayer;

//	SetupDlgPart
	CString m_txtstyle;
	CString m_dimstyle;

//	메인 부분.
	void LoadProfile();
	void SaveProfile();
	void ErrMsg();

	enum { _NONE=0, _TOP, _LEFT, _RIGHT, _BTM };
	int Sum();
	void SetBtnStatus();
	void SetPreview();

	CDrsDlg(CWnd* pParent = NULL);   // standard constructor
	BOOL StrFilter(CString _STR, double &data, CList<_NumBuf *, _NumBuf *> &DL);

	CCBButton m_preview;
	CCBButton m_arrowbtn[4];
	bool m_type;	// 2007.1 x64 Migration
	CList<_NumBuf *, _NumBuf *> m_top_list, m_lt_list, m_rt_list, m_btm_list;
	int m_topindex;
	int m_ltindex;
	int m_btmindex;
	int m_rtindex;
// Dialog Data
	//{{AFX_DATA(CDrsDlg)
	enum { IDD = IDD_DRS_DIALOG };
	CComboBox	m_dimstycombo;
	CComboBox	m_txstycombo;
	CLayerComboBox	m_symcombo;
	CLayerComboBox	m_txtcombo;
	CLayerComboBox	m_cencombo;
	CComboBox	m_btmcombo;
	CEditEx	m_topeditctrl;
	CEditEx	m_rteditctrl;
	CEditEx	m_lteditctrl;
	CEditEx	m_btmeditctrl;
	CComboBox	m_topcombo;
	CComboBox	m_rtcombo;
	CComboBox	m_ltcombo;
	double	m_btmang;
	CString	m_btmstr;
	BOOL	m_btmsymchk;
	BOOL	m_btmchk;
	BOOL	m_dimdrawchk;
	double	m_ltang;
	double	m_btmsum;
	BOOL	m_ltchk;
	CString	m_ltstr;
	double	m_ltsum;
	BOOL	m_ltsymchk;
	double	m_rtang;
	BOOL	m_rtchk;
	CString	m_rtstr;
	double	m_rtsum;
	BOOL	m_rtsymchk;
	double	m_topang;
	BOOL	m_topchk;
	CString	m_topstr;
	double	m_topsum;
	BOOL	m_topsymchk;
//	int		m_arrowtype;
	CString	m_censtr;
	CString	m_txtstr;
	CString	m_symstr;
	double	m_symdia;
	double	m_symlen;
	double	m_symtxtheight;
	double	m_assist;
	double	m_cenext;
	double	m_gab;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDrsDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDrsDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnPreview();
	afx_msg void OnKillfocusEdit();
	afx_msg void OnLtChk();
	afx_msg void OnChk();
	afx_msg void OnRtChk();
	afx_msg void OnBtmChk();
	afx_msg void OnTopChk();
	afx_msg void OnCenColor();
	afx_msg void OnTxtColor();
	afx_msg void OnSymColor();
	afx_msg void OnSelchangeCencombo();
	afx_msg void OnSelchangeTxtcombo();
	afx_msg void OnSelchangeSymcombo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DRSDLG_H__8FC9DCE4_CBC6_11D2_BD6D_004845807D0F__INCLUDED_)
