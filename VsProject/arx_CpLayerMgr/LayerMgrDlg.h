#if !defined(AFX_LAYERMGRDLG_H__F8DDDCEE_CA36_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_LAYERMGRDLG_H__F8DDDCEE_CA36_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LayerMgrDlg.h : header file
//

#include "gfxlistctrl.h"
//#include "doublelinklist.hpp"
//#include "BmpButton.h"
#include <adeskabb.h>
#include <dbid.h>



typedef struct t_layer {
	AcDbObjectId	objectId;
	CString			name;
	int				color;
	Adesk::Boolean	isOff;
	Adesk::Boolean	isFrozen;
	Adesk::Boolean	isLocked;
} tLAYER;


/////////////////////////////////////////////////////////////////////////////
// CLayerMgrDlg dialog

class CLayerMgrDlg : public CDialog
{
// Construction
public:
	CLayerMgrDlg(CWnd* pParent = NULL);   // standard constructor

	void ClearScreen();
	void InitOpenedDwg();
	BOOL MakeDwgLayerList();
	BOOL FindDwgLayer(CString csLayerName);
	void AddDwgLayerList(AcDbObjectId objectId);
	void ModifyDwgLayerList(AcDbObjectId objectId);
	void DeletedDwgLayerList(AcDbObjectId objectId);

	void GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs);
	void ModifyListCtrlItem(int index, int column, int objCode);
	void ModifyLayerTableRecordBoolean(AcDbObjectId objectId, int type, Adesk::Boolean bBool);
	void ModifyLayerTableRecordColor(AcDbObjectId objectId, Adesk::UInt16 color);
	BOOL CreateLayer(CString csName, Adesk::UInt16 nColor = 7, TCHAR* szLinetype = _T("CONTINUOUS"));	

	BOOL FIRST;

// Dialog Data
	//{{AFX_DATA(CLayerMgrDlg)
	enum { IDD = IDD_DIALOG1 };
	CBmpButton	m_ButtonOffset;
	CBmpButton	m_ButtonChange;
	CBmpButton	m_ButtonDelete;
	CBmpButton	m_ButtonLock;
	CBmpButton	m_ButtonFrozen;
	CBmpButton	m_ButtonOff;
	CBmpButton	m_ButtonCurrent;
	CBmpButton	m_ButtonNew;
	CGfxListCtrl	m_ListCtrl;
	//}}AFX_DATA
	CImageList				m_ImageList;
	tDoubleLinkList<tLAYER> m_LayerList;
	AcDbObjectId			m_CurLayerObjectId;
	int m_OldIndex;
	int m_DialogMinimumWidth;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerMgrDlg)
	public:
	virtual BOOL Create(CWnd* pParent = NULL);
//	virtual BOOL PreTranslateMessage(MSG* pMsg); // blocked by lado
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLayerMgrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnClose();
	afx_msg void OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	afx_msg void OnDblclkList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRclickList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnPopupMenuLayerOn();
	afx_msg void OnPopupMenuLayerOff();
	afx_msg void OnPopupMenuLayerOnAll();
	afx_msg void OnPopupMenuLayerOffAll();
	afx_msg void OnPopupMenuLayerThow();
	afx_msg void OnPopupMenuLayerFrozen();
	afx_msg void OnPopupMenuLayerThowAll();
	afx_msg void OnPopupMenuLayerFrozenAll();
	afx_msg void OnPopupMenuLayerLock();
	afx_msg void OnPopupMenuLayerUnLock();
	afx_msg void OnPopupMenuLayerLockAll();
	afx_msg void OnPopupMenuLayerUnLockAll();
	afx_msg void OnButtonCurrent();
	afx_msg void OnButtonNew();
	afx_msg void OnButtonDelete();
	afx_msg void OnButtonOff();
	afx_msg void OnButtonFrozen();
	afx_msg void OnButtonLock();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnButtonChange();
	afx_msg void OnButtonOffset();
	//}}AFX_MSG
	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; } 	//-- by iknow... 2007.5.3 --//	x64 Migration
	afx_msg LRESULT OnListExNotify(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnListItemClick(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnEndLabelEdited(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERMGRDLG_H__F8DDDCEE_CA36_11D2_8A3E_0000C0B28FD8__INCLUDED_)
