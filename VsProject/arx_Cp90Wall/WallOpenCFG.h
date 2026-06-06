// WallOpenCFG.h

#ifndef __WALLOPENCFG__H__INCLUDED
#define __WALLOPENCFG__H__INCLUDED

class CWallOpenCFG
{
public:
	typedef enum {
		AutoPick = 1,
		BasePoint
	} WallOpenMethod;

	typedef enum {
		TrimType1 = 1,
		TrimType2,
		TrimType3,
		TrimType4
	} WallOpenTrimType;

	CWallOpenCFG();
	virtual ~CWallOpenCFG();
	CWallOpenCFG& operator = (CWallOpenCFG& cfg);
	
	//----------------------------------------------------------------
	int				getWidth() const
	{ return m_nWidth; }
	int				getMethod() const
	{ return m_nMethod; }
	int				getDist() const
	{ return m_nDist; }
	BOOL			getSill() const
	{ return m_bSill; }
	int				getTrimType() const
	{ return m_nTrimType; }
	double			getTrimWidth() const // added by lado
	{ return m_dTrimWidth; }

	//----------------------------------------------------------------
	void			setWidth(const int nWidth)
	{ m_nWidth = nWidth; }
	void			setMethod(const int nMethod)
	{ m_nMethod = nMethod; }
	void			setDist(const int nDist)
	{ m_nDist = nDist; }
	void			setSill(const BOOL bSill)
	{ m_bSill = bSill; }
	void			setTrimType(const int nTrimType)
	{ m_nTrimType = nTrimType; }
	void			setTrimWidth(const double dTrimWidth) // added by lado
	{ m_dTrimWidth = dTrimWidth; }

private:
	int				m_nWidth;			// 俺备何 气
	int				m_nMethod;			// 规过
	int				m_nDist;			// Distance
	BOOL			m_bSill;			// Sill lines
	int				m_nTrimType;		// 付备府 沥府 蜡屈
	double			m_dTrimWidth;		// 付备府 滴膊 - added by lado
};

#endif // __WALLOPENCFG__H__INCLUDED