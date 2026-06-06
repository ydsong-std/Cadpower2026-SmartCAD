// WallModifyCFG.h

#ifndef __WALLMODIFYCFG__H__INCLUDED
#define __WALLMODIFYCFG__H__INCLUDED

class CWallModifyCFG
{
public:
	typedef enum {
		CrossTrim = 1,
		TeeTrim,
		CornerTrim,
		WallCap,
	} WallModifyMethod;

	typedef enum {
		TrimType1 = 1,
		TrimType2,
		TrimType3,
		TrimType4
	} WallModifyTrimType;

	CWallModifyCFG();
	virtual ~CWallModifyCFG();
	CWallModifyCFG& operator = (CWallModifyCFG& cfg);
	
	//----------------------------------------------------------------
	int				getMethod() const
	{ return m_nMethod; }
	int				getTrimWidth() const 
	{ return m_nTrimWidth; }
	BOOL			getDiffWall() const
	{ return m_bDiffWall; }
	int				getTrimType() const
	{ return m_nTrimType; }

	//----------------------------------------------------------------
	void			setMethod(const int nMethod)
	{ m_nMethod = nMethod; }
	void			setTrimWidth(const int nWidth)
	{ m_nTrimWidth = nWidth; }
	void			setDiffWall(const BOOL bDiffWall)
	{ m_bDiffWall = bDiffWall; }
	void			setTrimType(const int nTrimType)
	{ m_nTrimType = nTrimType; }

private:
	int				m_nMethod;			// 벽체 수정하기 방법
	int				m_nTrimWidth;		// 마구리 정리 폭
	BOOL			m_bDiffWall;		// 서로 다른 벽체
	int				m_nTrimType;		// 마구리 정리 유형
};

#endif // __WALLMODIFYCFG__H__INCLUDED