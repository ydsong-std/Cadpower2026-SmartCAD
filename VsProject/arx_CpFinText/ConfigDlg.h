#if !defined(AFX_CONFIGDLG_H__F616C221_6CB6_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_CONFIGDLG_H__F616C221_6CB6_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ConfigDlg.h : header file
//

#include "TextDlg.h"
//#include "CBButton.h"		//-- by iknow... 2006.5.15 --//
//#include "ButtonColor.h"
#include "ComboUniFont.h"
#include "ComboBigFont.h"
#include "ComboLayer.h"


/////////////////////////////////////////////////////////////////////////////
// CConfigDlg dialog

class CConfigDlg : public CDialog
{
private:
	CCBButton2		m_RadioArrow[4];
	CCBButton2		m_RadioBox[6];
	CString			m_Project;
	
	int			m_ListCurId;

	CString		m_TextUniFont;
	CString		m_TextBigFont;
	CString		m_TextLayer;
	int			m_TextColor;

	CString		m_ArrowLayer;
	int			m_ArrowColor;

	CString		m_RoomUniFont;
	CString		m_RoomBigFont;
	CString		m_RoomLayer;
	int			m_RoomColor;

	void InitRadioArrow();
	void InitRadioBox();

// Construction
public:
	CConfigDlg(CWnd* pParent = NULL);   // standard constructor
	~CConfigDlg() {};

	void ReadConfigValue();
	void SaveConfigValue();

	CString	getTextUniFont() { return m_TextUniFont; };
	CString	getTextBigFont() { return m_TextBigFont; };
	double	getTextHeight() { return m_TextHeight; };
	double	getTextWidth() { return m_TextWidth; };
	CString	getTextLayer() { return m_TextLayer; };
	int 	getTextColor() { return m_TextColor; };

	CString	getArrowLayer() { return m_ArrowLayer; };
	double	getArrowSize() { return m_ArrowSize; };
	int		getArrowType() { return m_ArrowType; };
	int 	getArrowColor() { return m_ArrowColor; };
	
	CString	getProject() { return m_Project; };
	int		getListCurId() { return m_ListCurId; };
	int		getBoxId() { return m_BoxId; };

	CString	getRoomUniFont() { return m_RoomUniFont; };
	CString	getRoomBigFont() { return m_RoomBigFont; };
	double	getRoomHeight() { return m_RoomHeight; };
	double	getRoomWidth() { return m_RoomWidth; };
	CString	getRoomLayer() { return m_RoomLayer; };
	int 	getRoomColor() { return m_RoomColor; };
	
	double	getBoxHeight() { return m_BoxHeight; };
	int		getAreaDigitNo() { return m_AreaDigitNo; };

	void	setTextUniFont(CString UniFont) { m_TextUniFont = UniFont; };
	void	setTextBigFont(CString BigFont) { m_TextBigFont = BigFont; };
	void	setTextHeight(double Height) { m_TextHeight = Height; };
	void	setTextWidth(double Width) { m_TextWidth = Width; };
	void	setTextLayer(CString Layer) { m_TextLayer = Layer; };
	void	setTextColor(int Color) { m_TextColor = Color; };

	void	setArrowLayer(CString Layer) { m_ArrowLayer = Layer; };
	void	setArrowSize(double Size) { m_ArrowSize = Size; };
	void	setArrowType(int Type) { m_ArrowType = Type; };
	void	setArrowColor(int Color) { m_ArrowColor = Color; };
	
	void	setRoomUniFont(CString UniFont) { m_RoomUniFont = UniFont; };
	void	setRoomBigFont(CString BigFont) { m_RoomBigFont = BigFont; };
	void	setRoomHeight(double Height) { m_RoomHeight = Height; };
	void	setRoomWidth(double Width) { m_RoomWidth = Width; };
	void	setRoomLayer(CString Layer) { m_RoomLayer = Layer; };
	void	setRoomColor(int Color) { m_RoomColor = Color; };

	void	setProject(CString Project) { m_Project = Project; };
	void	setListCurId(int Id) { m_ListCurId = Id; };
	void	setBoxId(int Id) { m_BoxId = Id; };

// Dialog Data
	//{{AFX_DATA(CConfigDlg)
	//}}AFX_DATA
	enum { IDD = IDD_DIALOG_CONFIG };
	CComboUniFont	m_ComboTextUniFont;
	CComboBigFont	m_ComboTextBigFont;
	CComboUniFont	m_ComboRoomUniFont;
	CComboBigFont	m_ComboRoomBigFont;
	CComboLayer		m_ComboTextLayer;
	CComboLayer		m_ComboArrowLayer;
	CComboLayer		m_ComboRoomLayer;
	CButtonColor	m_BtnRoomColor;	
	CButtonColor	m_BtnTextColor;	
	CButtonColor	m_BtnArrowColor;
	int				m_ArrowType;
	double			m_TextHeight;
	// blocked by iknow......   plot configuration changed.
	//	CString			m_RoomPenNo;
	//	CString			m_RoomPenWidth;
	//	CString			m_TextPenNo;
	//	CString			m_TextPenWidth;
	//	CString			m_ArrowPenNo;
	//	CString			m_ArrowPenWidth;
	double			m_TextWidth;
	double			m_ArrowSize;
	int				m_BoxId;
	double	m_BoxHeight;
	int		m_AreaDigitNo;
	double	m_RoomHeight;
	double	m_RoomWidth;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CConfigDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CConfigDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDestroy();
	afx_msg void OnTextColor();
	afx_msg void OnArrowColor();
	afx_msg void OnRoomtextColor();
	afx_msg void OnDeltaposTextHeightSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposTextWidthSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposArrowSizeSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinRoomTextHeight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinRoomTextWidth(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinBoxheight(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinAreaDigit(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnColorSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUniFontSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnBigFontSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

extern CConfigDlg pCFG;

#endif // !defined(AFX_CONFIG_H__F616C221_6CB6_11D2_8A3E_0000C0B28FD8__INCLUDED_)
