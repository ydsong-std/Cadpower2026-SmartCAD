// KcSweDraw.h
//

#ifndef __KCSWEDRAW__H__INCLUDED
#define __KCSWEDRAW__H__INCLUDED


class CpSlidingData {
public:
	class CpCweFramePoint {
	public:
		AcGePoint3d		m_opt1;
		AcGePoint3d		m_opt2;
		AcGePoint3d		m_opt3;
		AcGePoint3d		m_opt4;
		AcGePoint3d		m_ipt1;
		AcGePoint3d		m_ipt2;
		AcGePoint3d		m_ipt3;
		AcGePoint3d		m_ipt4;
	};

	int				GetType() const
	{ return m_nType; }
	void			SetType(const int nType)
	{ m_nType = nType; }

	BOOL			GetIsOpenMark() const
	{ return m_bOpenMark; }
	void			SetIsOpenMark(const BOOL bOpenMark)
	{ m_bOpenMark = bOpenMark; }

	BOOL			GetIsFrameSpace() const
	{ return m_bFrameSpace; }
	void			SetIsFrameSpace(const BOOL bFrameSpace)
	{ m_bFrameSpace = bFrameSpace; }

	int				GetFrameSpace() const
	{ return m_nFrameSpace; }
	void			SetFrameSpace(const int nFrameSpace)
	{ m_nFrameSpace = nFrameSpace; }

	int				GetFrameSize() const
	{ return m_nFrameSize; }
	void			SetFrameSize(const int nFrameSize)
	{ m_nFrameSize = nFrameSize; }

	int				GetWinSize() const
	{ return m_nWinSize; }
	void			SetWinSize(const int nWinSize)
	{ m_nWinSize = nWinSize; }

	int				GetWinNum() const
	{ return m_nWinNum; }
	void			SetWinNum(const int nWinNum)
	{ m_nWinNum = nWinNum; }

	BOOL			GetIsOpenWidth() const
	{ return m_bOpenWidth; }
	void			SetIsOpenWidth(const BOOL bOpenWidth)
	{ m_bOpenWidth = bOpenWidth; }

	int				GetOpenWidth() const
	{ return m_nOpenWidth; }
	void			SetOpenWidth(const int nOpenWidth)
	{ m_nOpenWidth = nOpenWidth; }

	BOOL			GetIsOpenHeight() const
	{ return m_bOpenHeight; }
	void			SetIsOpenHeight(const BOOL bOpenHeight)
	{ m_bOpenHeight = bOpenHeight; }

	int				GetOpenHeight() const
	{ return m_nOpenHeight; }
	void			SetOpenHeight(const int nOpenHeight)
	{ m_nOpenHeight = nOpenHeight; }

	int				GetXpos() const
	{ return m_nXpos;}
	void			SetXpos(const int nPos)
	{ m_nXpos = nPos; }

	int				GetYpos() const
	{ return m_nYpos;}
	void			SetYpos(const int nPos)
	{ m_nYpos = nPos; }

	CString			GetLayer() const
	{ return m_szLayer; }
	void			SetLayer(const CString szLayer)
	{ m_szLayer = szLayer; }

	int				GetFrameColor() const
	{ return m_nFrameColor; }
	void			SetFrameColor(const int nFrameColor)
	{ m_nFrameColor = nFrameColor; }

	int				GetWinColor() const
	{ return m_nWinColor; }
	void			SetWinColor(const int nWinColor)
	{ m_nWinColor = nWinColor; }

	int				GetMarkColor() const
	{ return m_nMarkColor; }
	void			SetMarkColor(const int nMarkColor)
	{ m_nMarkColor = nMarkColor; }

	int				GetCenterColor() const
	{ return m_nCenterColor; }
	void			SetCenterColor(const int nCenterColor)
	{ m_nCenterColor = nCenterColor; }

	void			Draw();

	void			TypeADraw(const AcGePoint3d bpt);
	void			TypeBDraw(const AcGePoint3d bpt);

	void			FrameDraw(CpCweFramePoint& fpt, const AcGePoint3d bpt);
	void			WindowTypeADraw(CpCweFramePoint& fpt, const AcGePoint3d bpt);
	void			WindowTypeBDraw(CpCweFramePoint& fpt, const AcGePoint3d bpt);
	void			OpenMarkDraw1(AcGePoint3d cpt,double ang);
	void			OpenMarkDraw(const AcGePoint3d wpt1, const AcGePoint3d wpt2,
								 const double nUnitDist, const int nSide);

private:	
	// 유형
	int				m_nType;
	// 열림기호 여부
	BOOL			m_bOpenMark;
	// 프레임 간격 여부
	BOOL			m_bFrameSpace;
	// 프레임 간격
	int				m_nFrameSpace;
	// 프레임 크기
	int				m_nFrameSize;
	// 창 크기
	int				m_nWinSize;
	// 창 갯수
	int				m_nWinNum;
	// 개구부 크기 여부
	BOOL			m_bOpenWidth;
	// 개구부 크기
	int				m_nOpenWidth;
	// 개구부 높이 여부
	BOOL			m_bOpenHeight;
	// 개구부 높이
	int				m_nOpenHeight;	
	
	// X간격
	int				m_nXpos;

	//Y간격
	int				m_nYpos;

	// 레이어
	CString			m_szLayer;
	// 프레임 색상
	int				m_nFrameColor;
	// 창 색상
	int				m_nWinColor;
	// 열림기호 색상
	int				m_nMarkColor;
	// 중심선 색상
	int				m_nCenterColor;
};


#endif // __KCSWEDRAW__H__INCLUDED