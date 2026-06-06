// ColumnCFG.h

#ifndef __COLUMNCFG__H__INCLUDED
#define __COLUMNCFG__H__INCLUDED

#include "CommonClass.h"

class CColumnCFG
{
public:
	typedef enum {
		kColumnType1 = 0,
		kColumnType2,
		kColumnType3,
		kColumnType4,
		kColumnType5
	} ColumnType;

	typedef enum {
		kColumnMethod1 = 0,
		kColumnMethod2
	} ColumnMethod;

	CColumnCFG();
	virtual ~CColumnCFG();
	CColumnCFG& operator = (CColumnCFG& cfg);
	
	//----------------------------------------------------------------
	int						getType() const
	{ return m_nType;	}
	int						getHorSize() const
	{ return m_nHorSize; }
	int						getVerSize() const
	{ return m_nVerSize; }
	int						getHorPos() const
	{ return m_nHorPos; }
	int						getVerPos() const
	{ return m_nVerPos; }
	int						getListPos() const
	{ return m_nListPos; }
	int						getStlHeight() const
	{ return m_nStlHeight; }
	int						getStlWidth() const
	{ return m_nStlWidth; }
//-- by iknow... 2003.08.22 --//
	double	getStlWeb() const		{ return m_nStlWeb; }
	double	getStlFlange() const	{ return m_nStlFlange; }
//	int						getStlWeb() const
//	{ return m_nStlWeb; }
//	int						getStlFlange() const
//	{ return m_nStlFlange; }
	BOOL				isFinish() const
	{ return m_bFinish; }
	int						getFinish() const
	{ return m_nFinish; }
	BOOL				isHatch() const
	{ return m_bHatch; }
	int						getHatch() const
	{ return m_nHatch; }
	BOOL				isColRotate() const
	{ return m_bColRotate; }
	int						getColRotate() const
	{ return m_nColRotate; }
	BOOL				isStlRotate() const
	{ return m_bStlRotate; }
	int						getStlRotate() const
	{ return m_nStlRotate; }
	BOOL				isAutoBreak() const
	{ return m_bAutoBreak; }
	int						getMethod() const
	{ return m_nMethod; }

	CString				getColLayer() const
	{ return m_ColLayerColor.getLayer(); }
	Adesk::UInt16 getColColor() const
	{ return m_ColLayerColor.getColor(); }
	CString				getFinLayer() const
	{ return m_FinLayerColor.getLayer(); }
	Adesk::UInt16 getFinColor() const
	{ return m_FinLayerColor.getColor(); }
	CString				getStlLayer() const
	{ return m_StlLayerColor.getLayer(); }
	Adesk::UInt16 getStlColor() const
	{ return m_StlLayerColor.getColor(); }
	CString				getHatLayer() const
	{ return m_HatLayerColor.getLayer(); }
	Adesk::UInt16 getHatColor() const
	{ return m_HatLayerColor.getColor(); }

	//----------------------------------------------------------------
	void					setType(const int nType)
	{ m_nType = nType; }
	void					setHorSize(const int nHorSize)
	{ m_nHorSize = nHorSize; }
	void					setVerSize(const int nVerSize)
	{ m_nVerSize = nVerSize; }
	void					setHorPos(const int nHorPos)
	{ m_nHorPos = nHorPos; }
	void					setVerPos(const int nVerPos)
	{ m_nVerPos = nVerPos; }
	void					setListPos(const int nListPos)
	{ m_nListPos = nListPos; }
	void					setStlHeight(const int nStlHeight)
	{ m_nStlHeight = nStlHeight; }
	void					setStlWidth(const int nStlWidth)
	{ m_nStlWidth = nStlWidth; }
//-- by iknow... 2003.08.22 --//	웨브와 플렌지를 double 형으로 교체
	void	setStlWeb(const double nStlWeb)			{ m_nStlWeb = nStlWeb; }
	void	setStlFlange(const double nStlFlange)	{ m_nStlFlange = nStlFlange; }
//	void					setStlWeb(const int nStlWeb)
//	{ m_nStlWeb = nStlWeb; }
//	void					setStlFlange(const int nStlFlange)
//	{ m_nStlFlange = nStlFlange; }
	void					isSetFinish(const BOOL bFinish )
	{ m_bFinish = bFinish; }
	void					setFinish(const int nFinish)
	{ m_nFinish = nFinish; }
	void					isSetHatch(const BOOL bHatch)
	{ m_bHatch = bHatch; }
	void					setHatch(const int nHatch)
	{ m_nHatch = nHatch; }
	void					isSetColRotate(const BOOL bColRotate)
	{ m_bColRotate = bColRotate; }
	void					setColRotate(const int nColRotate)
	{ m_nColRotate = nColRotate; }
	void					isSetStlRotate(const BOOL bStlRotate)
	{ m_bStlRotate = bStlRotate; }
	void					setStlRotate(const int nStlRotate)
	{ m_nStlRotate = nStlRotate; }
	void					isSetAutoBreak(const BOOL bAutoBreak)
	{ m_bAutoBreak = bAutoBreak; }
	void					setMethod(const int nMethod)
	{ m_nMethod = nMethod; }

	void					setColLayer(const CString szLayer)
	{ m_ColLayerColor.setLayer(szLayer); }
	void					setColColor(const Adesk::UInt16 nColor)
	{ m_ColLayerColor.setColor(nColor); }
	void					setFinLayer(const CString szLayer)
	{ m_FinLayerColor.setLayer(szLayer); }
	void					setFinColor(const Adesk::UInt16 nColor)
	{ m_FinLayerColor.setColor(nColor); }
	void					setStlLayer(const CString szLayer)
	{ m_StlLayerColor.setLayer(szLayer); }
	void					setStlColor(const Adesk::UInt16 nColor)
	{ m_StlLayerColor.setColor(nColor); }
	void					setHatLayer(const CString szLayer)
	{ m_HatLayerColor.setLayer(szLayer); }
	void					setHatColor(const Adesk::UInt16 nColor)
	{ m_HatLayerColor.setColor(nColor); }

private:
	// 기둥 유형
	int						m_nType;					
	// 기둥 크기 (A)
	int						m_nHorSize;				
	// 기둥 크기 (B)
	int						m_nVerSize;				
	// 기둥 위치 (X)
	int						m_nHorPos;				
	// 기둥 위치 (Y)
	int						m_nVerPos;				
	// 리스트 위치
	int						m_nListPos;
	// 철골 높이
	int						m_nStlHeight;		 
	// 철골 폭
	int						m_nStlWidth;
	// 철골 웨브 두께
	double					m_nStlWeb;		//-- by iknow... 2003.08.22 --//	int	m_nStlWeb;
	// 철골 플랜지 두께
	double					m_nStlFlange;	//-- by iknow... 2003.08.22 --//	int	m_nStlFlange;
	// 마감 여부
	BOOL				m_bFinish;
	// 마감 두께
	int						m_nFinish;
	// 해치 여부
	BOOL				m_bHatch;
	// 해치 두께
	int						m_nHatch;
	// 기둥회전각도 여부
	BOOL				m_bColRotate;
	// 기둥회전 각도
	int						m_nColRotate;
	// 철골회전각도 여부
	BOOL				m_bStlRotate;
	// 철골회전각도
	int						m_nStlRotate;
	// 벽체 자동 절단 여부
	BOOL				m_bAutoBreak;
	// 그리기 방법
	int						m_nMethod;

	// 기둥 레이어 & 색상
	CpLayerColor	m_ColLayerColor;
	// 마감선 레이어 & 색상
	CpLayerColor	m_FinLayerColor;
	// 철골 레이어 & 색상
	CpLayerColor	m_StlLayerColor;
	// 해치 레이어 & 색상
	CpLayerColor	m_HatLayerColor;
};

#endif // __COLUMNCFG__H__INCLUDED