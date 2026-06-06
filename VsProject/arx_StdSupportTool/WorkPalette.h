#ifndef __WORKPALETTE_H__
#define __WORKPALETTE_H__

//////////////////////////////////////////////////////////////////////////

class CustPalette : public CAdUiPalette 
{ 
	DECLARE_DYNCREATE(CustPalette)
public:
	CustPalette();
	virtual ~CustPalette();

public:
	CDialog* m_pDlg;

	void AttachDlg(UINT uId, CDialog* pDlg);
	virtual bool CanFrameworkTakeFocus();	//Called by AutoCAD to steal focus from the palette

protected:
	DECLARE_MESSAGE_MAP()

public:
	virtual void OnSetActive();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};

//////////////////////////////////////////////////////////////////////////
#include "WorkPaletteSet.h"

class WorkPalette
{
public:
	CustPalette* m_pPalette;

public:
	WorkPalette(){
		m_pPalette = NULL;
	}

	~WorkPalette(){
		if(m_pPalette != NULL)
			delete m_pPalette;
	}	

	void CreateNew(UINT uId, CDialog* pDlg, CString Name, WorkPaletteSet* pPalSet){
		if(m_pPalette != NULL)
			delete m_pPalette;

		m_pPalette = new CustPalette();
		m_pPalette->Create(pPalSet->m_pPaletteSet);
		m_pPalette->AttachDlg(uId, pDlg);
		m_pPalette->SetName(Name);

		pPalSet->m_pPaletteSet->AddPalette(m_pPalette);
	}

	void PostPaletteMessage(UINT message, WPARAM wParam, LPARAM lParam)
	{
		if(m_pPalette != NULL)
		{
			m_pPalette->m_pDlg->PostMessage(message, wParam, lParam);
		}
	}
};


#endif 