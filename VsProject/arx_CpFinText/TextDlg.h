// TextDlg.h : main header file for the TEXTDLG DLL
//

#if !defined(AFX_TEXTDLG_H__718EFE28_4310_11D2_8A3D_0000C0B28FD8__INCLUDED_)
#define AFX_TEXTDLG_H__718EFE28_4310_11D2_8A3D_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH	
#endif

#include "FileList.hpp"
#include "ListCtrlEx.h"


#define IDO_ROOMNAME	0
#define IDO_FLOOR		1
#define IDO_BASE		2
#define IDO_WALLEXT		3
#define IDO_WALLINT		4
#define IDO_CEILING		5
#define IDO_REMARK		6
#define IDO_ROOMFIN		7
#define IDO_STRETCH		8
#define IDO_REGEN		9
#define IDO_INFO		10

#define IDM_ROOMNAME	0
#define IDM_FLOOR		1
#define IDM_BASE		2
#define IDM_WALL		3
#define IDM_CEILING		4
#define IDM_REMARK		5


#define LIMIT_MATERIAL	80
#define LIMIT_ROOMNO	10
#define LIMIT_ROOMNAME	40

//////////////////////////////////////////////////////////////////////////


typedef struct t_roomhead {
	int code;
} tROOMHEAD;


//-- by iknow... 2006.6.16 --//  unicode 지원으로 수정해야 하나. 하위버전 호환을 위해.. MBCS 유지..
typedef struct t_finrecord {
	char RoomNo[LIMIT_ROOMNO+1];	
	char RoomName[LIMIT_ROOMNAME+1];	
	char Floor1[LIMIT_MATERIAL+1];	
	char Floor2[LIMIT_MATERIAL+1];	
	char Base[LIMIT_MATERIAL+1];	
	char WallExt[LIMIT_MATERIAL+1];	
	char WallInt[LIMIT_MATERIAL+1];	
	char WallFin[LIMIT_MATERIAL+1];	
	char Ceiling1[LIMIT_MATERIAL+1];	
	char Ceiling2[LIMIT_MATERIAL+1];	
	char Remark[LIMIT_MATERIAL+1];	
	double Height;
	double Area;
	long Count;
	int  code;
	int  prev;
	int  next;
	BOOL deleted;
} tROOMRECORD;



/////////////////////////////////////////////////////////////////////////////
// CTextDlg dialog

class CTextDlg : public CDialog
{

private:

	TCHAR		m_DataPath[_MAX_PATH];	
	CString		m_Project;
	int			m_Order;
	BOOL		m_Modify;
	CImageList *m_ImageList;
	int			m_ListCurId;

	void InitProjectComboBox();
	void InitDataListBox();
	void InitNewProject(CString NewProject);
	void SaveDataRecord();
	void PutDataEditBox(int index);
	void SetHangulMode();
	void SetEnglishMode();

// Construction
public:

	CTextDlg(CWnd* pParent = NULL);   // standard constructor
	CTextDlg::~CTextDlg();

	int				getOrder() const { return m_Order; };

	tROOMHEAD*					m_DataHead;
	tFILELIST<tROOMRECORD>		m_DataList;


// Dialog Data
	//{{AFX_DATA(CTextDlg)
	enum { IDD = IDD_DIALOG_MAIN };
	CEdit			m_EditRoomNo;
	CEdit			m_EditRoomName;
	CEdit			m_EditBase;
	CEdit			m_EditWallInt;
	CEdit			m_EditWallFin;
	CEdit			m_EditWallExt;
	CEdit			m_EditRemark;
	CEdit			m_EditFloor2;
	CEdit			m_EditFloor1;
	CEdit			m_EditCeiling2;
	CEdit			m_EditCeiling1;
	CListCtrlEx		m_ListCtrl;
	CButton			m_ButtonDelete;
	CComboBox		m_ComboProject;
	CString	m_Base;
	CString	m_Ceiling1;
	CString	m_Ceiling2;
	CString	m_Floor1;
	CString	m_Floor2;
	CString	m_Remark;
	CString	m_RoomName;
	CString	m_RoomNo;
	CString	m_WallExt;
	CString	m_WallFin;
	CString	m_WallInt;
	double	m_Area;
	double	m_Height;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTextDlg)
	public:
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTextDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnClickList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonDelete();
	afx_msg void OnSelchangeComboProject();
	afx_msg void OnButtonStretch();
	afx_msg void OnKillfocusComboProject();
	afx_msg void OnKillfocusEditRoomno();
	afx_msg void OnKillfocusEditRoomname();
	afx_msg void OnPopFloor1();
	afx_msg void OnPopRoomname();
	afx_msg void OnPopFloor2();
	afx_msg void OnPopWallext();
	afx_msg void OnPopWallfin();
	afx_msg void OnPopWallint();
	afx_msg void OnPopBase();
	afx_msg void OnPopCeiling1();
	afx_msg void OnPopCeiling2();
	afx_msg void OnPopRemark();
	afx_msg void OnButtonFloor();
	afx_msg void OnButtonBase();
	afx_msg void OnButtonWallext();
	afx_msg void OnButtonWallint();
	afx_msg void OnButtonCeiling();
	afx_msg void OnButtonConfig();
	afx_msg void OnButtonRoomName();
	afx_msg void OnKillfocusEditArea();
	afx_msg void OnKillfocusEditHeight();
	afx_msg void OnButtonRoomFin();
	afx_msg void OnButtonRegen();
	afx_msg void OnChangeEditMaterial();
	afx_msg void OnButtonPrint();
	afx_msg void OnButtonInfo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TEXTDLG_H__718EFE28_4310_11D2_8A3D_0000C0B28FD8__INCLUDED_)
