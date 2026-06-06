#ifndef __KCSFEDRAW__H__INCLUDED
#define __KCSFEDRAW__H__INCLUDED


class CpSlidingFixData {
public:
	int				GetType() const
	{ return m_nType; }
	void			SetType(const int nType)
	{ m_nType = nType; }

	int				GetSlidingPos() const
	{ return m_nSlidingPos; }
	void			SetSlidingPos(const int nPos)
	{ m_nSlidingPos = nPos; }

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

	int				GetSlidingSize() const
	{ return m_nSlidingSize; }
	void			SetSlidingSize(const int nSlidingSize)
	{ m_nSlidingSize = nSlidingSize; }

	int				GetLeftSize() const
	{ return m_nLeftSize; }
	void			SetLeftSize(const int nLeftSize)
	{ m_nLeftSize = nLeftSize; }

	int				GetRightSize() const
	{ return m_nRightSize; }
	void			SetRightSize(const int nRightSize)
	{ m_nRightSize = nRightSize; }


	int				GetFixSize() const
	{ return m_nFixSize; }
	void			SetFixSize(const int nFixSize)
	{ m_nFixSize = nFixSize; }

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
	void			DrawWindow(AcGePoint3d bpt);
	void			DrawCenterLine(AcGePoint3dArray& winBox);
	void			DrawSlidingWindow(AcGePoint3dArray& sbox,BOOL mode);
	void			OpenMarkDraw(AcGePoint3d cpt,double ang);
	
private:	
	// 유형
	int				m_nType;

	//슬라이딩창 위치
	int				m_nSlidingPos;

	// 열림기호 여부
	BOOL			m_bOpenMark;
	// 프레임 간격 여부
	BOOL			m_bFrameSpace;
	// 프레임 간격
	int				m_nFrameSpace;
	// 프레임 크기
	int				m_nFrameSize;
	
	// 개구부 크기 여부
	BOOL			m_bOpenWidth;
	// 개구부 크기
	int				m_nOpenWidth;
	// 개구부 높이 여부
	BOOL			m_bOpenHeight;
	// 개구부 높이
	int				m_nOpenHeight;	
	// 슬라이딩 창틀 크기
	int				m_nSlidingSize;			
	
	// 좌측창 크기
	int				m_nLeftSize;

	// 우측창 크기
	int				m_nRightSize;

	// 고정창 크기
	int				m_nFixSize;	
	

	int				m_nXpos;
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


#endif 