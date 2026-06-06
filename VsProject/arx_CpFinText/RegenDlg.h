//{{AFX_INCLUDES()
#include "dwgthumbnail.h"
//}}AFX_INCLUDES

#if !defined(AFX_REGENDLG_H__724C03C1_6AA8_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_REGENDLG_H__724C03C1_6AA8_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// RegenDlg.h : header file
//

#include "DirComboBox.h"
#include "ListCtrlEx.h"
#include "NodeList.hpp"

typedef struct t_FileItem {
	int  Type;					//folder=0, file=1
	TCHAR Fname[_MAX_FNAME];	
	TCHAR Folder[_MAX_DIR];		//directory name without filename	
	TCHAR DwgTitle[81];			//도면명	
	TCHAR Building[81];			//건물명	
	TCHAR Project[81];			//공사명	
	DWORD FileSize;			//파일 크기
	FILETIME ftLastWriteTime;	//최종 수정	일자
} tFILEITEM;


/////////////////////////////////////////////////////////////////////////////
// CRegenDlg dialog

class CRegenDlg : public CDialog
{
private:
	CImageList*				m_ImageList;
	tNODELIST<tFILEITEM>	m_DwgList;
	tNODELIST<tFILEITEM>	m_RegenList;
	TCHAR					m_CurrentDirectory[_MAX_DIR];	
	int						m_CurIndex;

	void PutListColumnTitle();
	void MakeDwgFileList();
	void PutFileList();
	void PutDwgListItem(const int id, tFILEITEM *pItem);
	void ReadDataDwgFileItem(tFILEITEM* pItem);
	void PutRegenFileList();
	int  MakeScriptFileRegen();
	void SetDwgPreView(CString DwgPath);

// Construction
public:
	CRegenDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CRegenDlg)
	enum { IDD = IDD_DIALOG_REGEN };
	CButton				m_RegenDelete;
	CButton				m_RegenAdd;
	CBitmapButton		m_BtnDirUp;
	CListCtrlEx			m_ListCtrlRegen;
	CListCtrlEx			m_ListCtrlFolder;
	CDirComboBox		m_ComboDrive;
	CString				m_StaticFolder;
	//-- by iknow... 2007.5.4 --// 미리보기 컨트롤 대체..
	CStatic				m_DwgFilePreView;
	CString				m_strDwgPath;		
	//CDwgThumbnail		m_DwgFilePreView;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRegenDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CRegenDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeComboDrive();
	afx_msg void OnDblclkListFolder(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClickListFolder(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonDirup();
	afx_msg void OnDestroy();
	afx_msg void OnButtonRegenAdd();
	afx_msg void OnButtonRemove();
	afx_msg void OnClickListRegen(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnPaint();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_REGENDLG_H__724C03C1_6AA8_11D2_8A3E_0000C0B28FD8__INCLUDED_)
