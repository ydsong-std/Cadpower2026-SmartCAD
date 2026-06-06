#if !defined(AFX_LAYERCOMBOBOX_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_LAYERCOMBOBOX_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_

//CList를 이용해서 내용들을 정리한다.
//Initialize(LayerName)을 통해서 초기화 작업을 한다.
//도면에 해당 레이어가 없을경우 0로 초기화 한다.
//0도 없으면 선택은 하지 않는다.

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LayerComboBox.h : header file
#include <afxtempl.h>
//

typedef struct t_layer {
	TCHAR Name[20];	
	TCHAR LineType[20];	
	int  Color;
	TCHAR Title[80];	
} tLAYER;

/////////////////////////////////////////////////////////////////////////////
// CLayerComboBox window

class CLayerComboBox : public CComboBox
{
// Construction
public:
	CLayerComboBox();

	void Initialize(CString CurLayerName);

	CString		GetLayerName() { return m_LayerName; };
	CString		GetLayerLineType() { return m_LayerLineType; };
	int			GetLayerColor() { return m_LayerColor; };
	int			GetLayerNameColor(const TCHAR *LayerName);	

private:
	void		SpliteString(CString csString,
							 CString &csTitle,
							 CString &csLayerName, 
							 int &iColor,
							 CString &csLineType);
// Attributes
public:
	CString		m_LayerName;
	CString		m_LayerLineType;
	int			m_LayerColor;

// Operations
public:
	CList<tLAYER*, tLAYER*> 	m_LayerList;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerComboBox)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLayerComboBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CLayerComboBox)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERCOMBOBOX_H__CE37FD24_86A4_11D2_8A3E_0000C0B28FD8__INCLUDED_)
