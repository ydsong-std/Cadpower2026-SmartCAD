#if !defined(AFX_CPDRAWORDERDLG_H__CB0975F1_BF15_4077_8C7A_95B52181D2BA__INCLUDED_)
#define AFX_CPDRAWORDERDLG_H__CB0975F1_BF15_4077_8C7A_95B52181D2BA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpDrawOrderDlg.h : header file
//

#include "resource.h"
//#include "CpImageButton.h"
/////////////////////////////////////////////////////////////////////////////
// CpDrawOrderDlg dialog

class CpDrawOrderDlg : public CDialog
{
// Construction
public:
	CpDrawOrderDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpDrawOrderDlg)
	enum { IDD = IDD_CP_DRAWORDER };
	CButton	m_btnBrowse;
	CButtonST	m_btnSelobj;	
	CListCtrl	m_itemList;					// 선택객체 리스트
	int		m_nType;						// 표시기준 순서(0: 색상순, 1:도면층 순, 2:객체순)
	int		m_nOrderType;					// 표시순서(0: 맨앞으로, 1:맨뒤로, 2:객체위로, 3:객체 아래로)
	
	//}}AFX_DATA
	
	void	SetObjectList(AcDbObjectIdArray& idArr){ m_idArr = idArr;};
	void	AddObjectList(AcDbObjectIdArray& idArr){ m_idArr.append(idArr);};
	void	GetObjectList(AcDbObjectIdArray& idArr){ idArr = m_idArr;};
	void	GetColorList(AcGeIntArray& colorList){ colorList = m_colorList;};
	void	GetLayerList(CStringList& layerList){ layerList.AddTail(&m_layerList);};
	void	GetTypeList(CStringList& typeList){ typeList.AddTail(&m_etypeList);};
	
	int		GetOrderType(){ return m_nOrderType;};
	int		GetMode(){ return m_nMode;};
	int		GetType(){ return m_nType;};
	void	RegRead();
	void	RegWrite();
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpDrawOrderDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CStringList			m_etypeList;	// 객체유형 리스트
	AcGeIntArray		m_colorList;	// 색상 리스트
	CStringList			m_layerList;    // 레이어 리스트

	int					m_nMode;

	AcDbObjectIdArray	m_idArr;		// 선택된 ObjectId 리스트
	CImageList			m_ImageList;

	CString				m_strRegPath;

	int		GetLayerColor(AcDbObjectId layerId);
	void	GetObjectInfo(AcDbObjectIdArray idArr);
	void	GetObjectInfo(AcDbObjectId eid);	
	BOOL	IsExistItem(CStringList& strList,CString strText);
	void	InitListCtrl();
	void	ShowItemList();
	void	ShowColorList();
	void	ShowLayerList();
	void	ShowObjectTypeList();
	void	CreateColorImage();
	BOOL	GetColorText(int nColor,CString& strColor);
	void	SwapListItem(int index1,int index2);
	void	SwapStringList(CStringList& strList,int index1,int index2);
	void	GetBlockInfo(const TCHAR* lpszBlockName); 


	// Generated message map functions
	//{{AFX_MSG(CpDrawOrderDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnCdoLayer();
	afx_msg void OnCdoObject();
	afx_msg void OnCdoColor();
	afx_msg void OnCpSelobj();
	afx_msg void OnCdoTodown();
	afx_msg void OnCdoToup();
	virtual void OnOK();
	afx_msg void OnCdoBrowse();
	afx_msg void OnCdoCurdwg();
	afx_msg void OnCdoBlock();
	afx_msg void OnSelchangeCdoBlist();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPDRAWORDERDLG_H__CB0975F1_BF15_4077_8C7A_95B52181D2BA__INCLUDED_)
