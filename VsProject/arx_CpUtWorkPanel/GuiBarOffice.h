#pragma once
#include "StdArx.h"
#include "guiofficebar.h"
#include "GuiWorkPanel.h"
#include "GuiLabelButton.h"
#include "GuiImageLinkButton.h"
#include "GuiContainer.h"


class CGuiBarOffice :	public CGuiOfficeBar
{
public:
	CGuiBarOffice(void);
	virtual ~CGuiBarOffice(void);
	CGuiWorkPanel m_wndPanel;
	//CGuiWorkPanel m_wndPanelPrj;
	CGuiContainer m_ctClassView;
	CGuiLabelButton m_ArrLabels[30];
	CGuiImageLinkButton m_ArrLinks[30];
	//CList<CGuiImageLinkButton, CGuiImageLinkButton&> m_lstLinks; // modified by lado
	CTreeCtrl*	m_TreeGaleria;
	void OnNuevoDoc();
	void OnNuevoWeb();
	void OnOpenDoc();
	virtual void OnBack();
	virtual void OnForWard();
	virtual void OnMenu();
	void UpdateChilds();
	void LoadLinkData();
/*
	void OnBtn0();
	void OnBtn1();
	void OnBtn2();
	void OnBtn3();
	void OnBtn4();
	void OnBtn5();
	void OnBtn6();
	void OnBtn7();
	void OnBtn8();
	void OnBtn9();
*/
	void OnButtons(UINT nID); // modified by lado
	void InitList(); // added by lado

protected:
	CStringList m_lstFiles; // added by lado

	//{{AFX_MSG(CMyBar)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	bool OpenDwgFile(LPCTSTR lpctDPNE);
	afx_msg void OnWindowPosChanged(WINDOWPOS* lpwndpos);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
