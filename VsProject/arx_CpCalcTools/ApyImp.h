#pragma once

	

class ApyImp
{
public:
	ApyImp(void);

public:
	~ApyImp(void);

public:
	void LoadProfile(BOOL bLoad = TRUE);
	void Run();					

	void Draw(AcDbObjectId idObj);
	BOOL Calc(AcDbObjectId idObj);


	// Imp class 변수
	int	m_nMethod;	// 선택방법 사용값
	CString m_strOutM2, m_strOutPY, m_strOutF2, m_strOutM1;

	// 대화상자 변수
	BOOL	m_bUseM2, m_bUsePY, m_bUseF2, m_bUseM1;
	int		m_nPrecM2, m_nPrecPY, m_nPrecF2, m_nPrecM1; 
	CString	m_strTagM2, m_strTagPY, m_strTagF2, m_strTagM1;
	int		m_nColor;
	CString m_strLayer;
	CString m_strTxtStyle;
	double	m_dTxtSize;	 

	BOOL	m_bFrontNum;
						
	EntMaker TextDrawer;
};
