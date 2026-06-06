#ifndef __KCGRIDELEVDRAW__H__INCLUDED
#define __KCGRIDELEVDRAW__H__INCLUDED


class CpGridElevData {
public:
	CString		m_strUpperLevel;		// 지상층
	CString		m_strBottomLevel;		// 지하층
	CString		m_strBubble;			// 주열
	BOOL		m_bBubbleDraw;			// 주열 그리기
	int			m_nSymType;				// 심볼유형
	int			m_nSymPos;				// 심볼위치
	int			m_nLevelPos;			// 층고위치
	CString		m_strSymTextStyle;		// 심볼 문자 유형
	double		m_dSymTextHeight;		// 심볼 문자 크기
	double		m_dGlPos;				// GL.위치

	BOOL		m_bDimLeft;
	BOOL		m_bDimRight;
	BOOL		m_bDimTop;
	BOOL	    m_bDimBottom;

	CString		m_strDimStyle;			// 치수유형
	double		m_dBubDia;				// 주열 지름
	double		m_dBubLen;				// 주열 길이
	double		m_dBubTextHeight;		// 주열 문자 크기
	int			m_nBubType;				// 주열 유형
	CString		m_strCenLayer;			// 중심선 레이어
	CString		m_strSymLayer;			// 심볼 레이어
	CString		m_strTxtLayer;			// 문자 레이어
	CString		m_strDimLayer;			// 치수 레이어
	int			m_nCenColor;			// 중심선 색상
	int			m_nSymColor;			// 심볼 색상
	int			m_nTxtColor;			// 문자 색상
	int			m_nDimColor;			// 치수 색상

	AcGeDoubleArray		m_hDistArr;			// 수평간격
	AcGeDoubleArray		m_vDistArr;			// 수직간격
	double				m_hDistSum;			// 수평간격합
	double				m_vDistSum1;		// 지하층합
	double				m_vDistSum2;		// 지상층합
	AcGePoint3dArray	m_leftArr;		
	AcGePoint3dArray	m_rightArr;		
	AcGePoint3dArray	m_topArr;		
	AcGePoint3dArray	m_bottomArr;		
	int					m_nCols;
	int					m_nRows;
	int					m_nUppers;
	int					m_nBottoms;

	double				m_dScale;

	void Draw();
	
private:	
	void		DrawMain(AcGePoint3d bpt);
	void		CalDistance();
	int			CalSum(CString strTemp,AcGeDoubleArray& distArr);
	int			CalOneSum(CString strTemp,AcGeDoubleArray& distArr);
	void		DrawOneGrid(AcGePoint3d bpt,double gang,double ddang,AcGeDoubleArray& disArr,double dSum,
				AcGePoint3dArray& spa,AcGePoint3dArray& epa);
	void		DrawSymLevel(AcGePoint3dArray bpa,AcGePoint3dArray pa,double dang);	
	void		InsertSymbol(AcGePoint3d ipt);
	void		CreateLevelText(AcGePoint3d tpt,int index,double dist,BOOL bLast);
	void		GetLevelText1(int index,CString& szTemp1,BOOL bLast);	
	void		GetLevelText2(int index,CString& szTemp2,double dist);
	void		GetFloorText(int index,CString& szText);
	void		DrawDim();
	void		DrawOneDim(AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d rpt,TCHAR* type);	
	void		DrawOneSideDim(AcGePoint3dArray pa,double offset,double dang,TCHAR* type);	
	void		StrComma(TCHAR *str,TCHAR ch,TCHAR *rstr);	
	void		DrawBubble();
	void		GetBubbleText(int n,CString& text);
	void		DrawOneBubble(AcGePoint3d spt,double ang,int n);
	void		DrawGLLine(AcGePoint3d spt,double dang,int mode,double dsum);

};


#endif // __KCDOORELEVDRAW__H__INCLUDED