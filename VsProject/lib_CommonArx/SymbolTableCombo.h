#if !defined(AFX_SYMBOLTABLECOMBO_H__90CEC793_1602_4AE6_8053_57F056781644__INCLUDED_)
#define AFX_SYMBOLTABLECOMBO_H__90CEC793_1602_4AE6_8053_57F056781644__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SymbolTableCombo.h : header file
//

//===========================================================================================
//
//  FILE:       SymbolTableCombo.h
//
//  PROJECT:    LeaderUi
//
//  COMPONENT:  SymbolTableCombo
//
//  AUTHOR:     iknow
//
//  DATE:       2003.03.06
//
//  COMMENTS:   심볼테이블에 대한 콤보로 통합.
//              필요시 특정 테이블에 대한 메서드 추가계획.
//              
//===========================================================================================


///////////////////////////////////////////////////////////////////////

#define WM_SYMBOLTABLE_COMBO_SELCHANGE		WM_USER+381

/////////////////////////////////////////////////////////////////////////////
// SymbolTableCombo window

class SymbolTableCombo : public CComboBox
{
// Construction
public:
	SymbolTableCombo();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SymbolTableCombo)
	//}}AFX_VIRTUAL

// Implementation
public:

	//-- by iknow... 2006.3.22 --// 현재 파일 이외에도 가능하도록 수정...
	void			setDatabase(LPCTSTR lpszFilePath);
	void			setTable(AcRxClass* symTblRecClass, AcDbDatabase* pDb = NULL);

	//	common...
	//-- by iknow... 2006.3.27 --//
	void			setMask(LPCTSTR lpMask)				{ _tcscpy(m_lpMask, lpMask); }
//	void			setMask(LPCTSTR lpMask)				{ strcpy(m_lpMask, lpMask); }
	void			Init(LPCTSTR lpName=NULL);
	bool			setCurSelName(LPCTSTR lpName);
	bool			setCurSelId(AcDbObjectId idItem);
	CString			getCurSelName()		{ return m_strCur; }
	AcDbObjectId	getCurSelId();

	Acad::ErrorStatus		symbolIdToName(const AcDbObjectId& symbolId, CString& name);
	Acad::ErrorStatus		nameToSymbolId(LPCTSTR name, AcDbObjectId& recordId);
	AcDbSymbolTableRecord*	openSymbolTableRecord(const TCHAR *strRec, AcDb::OpenMode mode);
	AcDbSymbolTable*		openSymbolTable(AcDb::OpenMode mode);

	virtual ~SymbolTableCombo();

	AcRxClass*		m_pTblRecClass;
	CString			m_strCur;
	TCHAR			m_lpMask[_MAX_PATH];

	//-- by iknow... 2006.3.22 --//
	AcDbDatabase* m_pDb;
	BOOL bDeleteDb;			// 지울..DB 체크..


	// Generated message map functions
protected:
	//{{AFX_MSG(SymbolTableCombo)
	afx_msg void OnSelchange();
	//}}AFX_MSG


	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SYMBOLTABLECOMBO_H__90CEC793_1602_4AE6_8053_57F056781644__INCLUDED_)
