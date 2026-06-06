#ifndef __WORKPALETTE_SET_H__
#define __WORKPALETTE_SET_H__

//////////////////////////////////////////////////////////////////////////

class CustPaletteSet : public CAdUiPaletteSet 
{    
	DECLARE_DYNCREATE(CustPaletteSet)

public:
	CustPaletteSet ();
	virtual ~CustPaletteSet ();

	void CreateNew(CString Name, CRect rect);

protected:
	virtual void GetMinimumSize(CSize& size);
	virtual void GetMaximumSize(CSize& size);

public:
	DECLARE_MESSAGE_MAP()

};

//////////////////////////////////////////////////////////////////////////

class WorkPaletteSet
{
public:
	CustPaletteSet* m_pPaletteSet;

public:
	WorkPaletteSet(){
		m_pPaletteSet = NULL;
	}

	WorkPaletteSet(CString name, CRect rect=NULL){
		m_pPaletteSet = NULL;
		CreateNew(name, rect);
	}

	~WorkPaletteSet()
	{
		Destroy();
	}

	void CreateNew(CString name, CRect rect=NULL)
	{
		Destroy();

		m_pPaletteSet = new CustPaletteSet();
		m_pPaletteSet->CreateNew(name, rect);
	}	

	int GetOpacity()
	{
		if(m_pPaletteSet != NULL)
			return m_pPaletteSet->GetOpacity();
		return 100;
	}

	BOOL GetAutoRollup()
	{
		if(m_pPaletteSet != NULL)
			return m_pPaletteSet->GetAutoRollup();
		return FALSE;
	}
	
	int GetActivePaletteTabIndex()
	{
		if(m_pPaletteSet != NULL)
			return m_pPaletteSet->GetActivePaletteTabIndex();
		return -1;
	}


	CAdUiPaletteSet::AdUiTitleBarLocation TitleBarLocation()
	{
		if(m_pPaletteSet != NULL)
			m_pPaletteSet->TitleBarLocation();
		return CAdUiPaletteSet::kLeft;

	}
	
	void EnableDocking(DWORD dwDockStyle)
	{
		if(m_pPaletteSet != NULL)
			m_pPaletteSet->EnableDocking(dwDockStyle);
	}

	DWORD GetDockStyle()
	{
		if(m_pPaletteSet != NULL)
			m_pPaletteSet->GetDockStyle();
		return CBRS_ALIGN_LEFT|CBRS_ALIGN_RIGHT;
	}

	void RestoreControlBar()
	{
		if(m_pPaletteSet != NULL)
			m_pPaletteSet->RestoreControlBar();
	}

	void Destroy()
	{
		if (m_pPaletteSet != NULL)
		{
			m_pPaletteSet->DestroyWindow();
			delete m_pPaletteSet;
			m_pPaletteSet = NULL;
		}
	}

};


#endif 