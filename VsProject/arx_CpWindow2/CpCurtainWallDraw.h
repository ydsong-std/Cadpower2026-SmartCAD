#ifndef __KCCWEDRAW__H__INCLUDED
#define __KCCWEDRAW__H__INCLUDED


class CpCurtainWallData {
public:

	int				GetType() const
	{ return m_nType; }
	void			SetType(const int nType)
	{ m_nType = nType; }

	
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
	
	int				GetHorFrameSize() const
	{ return m_nHorFrameSize; }
	void			SetHorFrameSize(const int nFrameSize)
	{ m_nHorFrameSize = nFrameSize; }

	int				GetVerFrameSize() const
	{ return m_nVerFrameSize; }
	void			SetVerFrameSize(const int nFrameSize)
	{ m_nVerFrameSize = nFrameSize; }

	int				GetHorWinNum() const
	{ return m_nHorWinNum; }
	void			SetHorWinNum(const int nWinNum)
	{ m_nHorWinNum = nWinNum; }

	int				GetVerWinNum() const
	{ return m_nVerWinNum; }
	void			SetVerWinNum(const int nWinNum)
	{ m_nVerWinNum = nWinNum; }
	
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

	int				GetHorWinColor() const
	{ return m_nHorWinColor; }
	void			SetHorWinColor(const int nColor)
	{ m_nHorWinColor = nColor; }

	int				GetVerWinColor() const
	{ return m_nVerWinColor; }
	void			SetVerWinColor(const int nColor)
	{ m_nVerWinColor = nColor; }

	int				GetCenterColor() const
	{ return m_nCenterColor; }
	void			SetCenterColor(const int nCenterColor)
	{ m_nCenterColor = nCenterColor; }

	void			Draw();
	void			DrawWindow(AcGePoint3d bpt);	
	void			DrawCenterLine(AcGePoint3dArray& winBox);
	void			DrawHorType(AcGePoint3dArray& pbox);
	void			DrawVerType(AcGePoint3dArray& pbox);
	void			DrawPlanType(AcGePoint3dArray& pbox);
private:	
	// 유형
	int				m_nType;
	
	// 프레임 간격 여부
	BOOL			m_bFrameSpace;
	// 프레임 간격
	int				m_nFrameSpace;
	// 프레임 크기
	int				m_nFrameSize;
	// 가로창살
	int				m_nHorFrameSize;
	// 세로창살
	int				m_nVerFrameSize;
	
	// 수평창 갯수
	int				m_nHorWinNum;
	// 수직창 갯수
	int				m_nVerWinNum;
	// 개구부 크기 여부
	BOOL			m_bOpenWidth;
	// 개구부 크기
	int				m_nOpenWidth;
	// 개구부 높이 여부
	BOOL			m_bOpenHeight;
	// 개구부 높이
	int				m_nOpenHeight;	
	
	int				m_nXpos;
	int				m_nYpos;

	// 레이어
	CString			m_szLayer;
	// 프레임 색상
	int				m_nFrameColor;
	// 가로창살 색상
	int				m_nHorWinColor;
	// 세로창살 색상
	int				m_nVerWinColor;	
	// 중심선 색상
	int				m_nCenterColor;
};


#endif