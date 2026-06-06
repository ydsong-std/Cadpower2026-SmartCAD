#ifndef __CPSPIRALSTAIRDATA_H__
#define __CPSPIRALSTAIRDATA_H__ 

class CpSpiralStairData {
public:
	CpSpiralStairData();

	int			m_nStairNum;		// 계단 단수
	int			m_nStairWidth;		// 계단 너비
	int			m_nStairDir;		// 계단 방향
	int			m_nNonsThk;			// 논스립 두께
	int			m_nNonsDist;		// 논스립 거리
	double		m_dArrowSize;		// 화살표 크기
	double		m_dDotSize;			// 도트크기
	BOOL		m_bCut;				// 계단 절단하기
	BOOL	    m_bNumText;			// 계단 번호 표시
	BOOL		m_bAlign;			// 기울여 쓰기
	int			m_nTextHeight;		// 문자 크기
	CString		m_strTextStyle;		// 문자유형
	int			m_nNonsType;        // 논스립유형                       
	int			m_nCutType;			// 절단유형                         
	int			m_nArrowType;		// 화살표유형                       
	int			m_nDotType;			// 도트유형                         
	int			m_nHandPos;         // 손잡이위치
	CString		m_strStairLayer;    // 계단레이어                     
	CString		m_strSymLayer;      // 기호레이어                     
	CString		m_strTxtLayer;      // 문자레이어                      
	int			m_nStairColor;      // 계단색상                       
	int			m_nSymColor;        // 기호색상                       
	int			m_nTxtColor;        // 문자색상       

	void		Draw();
private:
	AcGePoint3d m_CenPt;
	AcGePoint3d	m_StartPt1;
	AcGePoint3d m_StartPt2;
	AcGePoint3d m_EndPt1;
	AcGePoint3d m_EndPt2;
	double		m_Scale;
	double		m_StartAng;
	double      m_EndAng;
	double      m_TreadAng;
	double      m_StairWidth;
	AcGePoint3dArray m_CutPt;


	BOOL		GetPoint(AcGePoint3d& cpt,AcGePoint3d& wpt1,AcGePoint3d& wpt2,AcGePoint3d& spt);
	BOOL		GetInters(AcDbObjectId idArc,AcDbObjectId idLine,AcGePoint3d& bpt,AcGePoint3d& rpt);
	void		SetStairData(AcGePoint3d& cpt,AcGePoint3d& wpt1,AcGePoint3d& wpt2,AcGePoint3d& spt);
	void		DrawArrowMark();
	void		GetMidNum(int& upp,int& lww);
	void		DrawArrow(AcGePoint3d& spt,AcGePoint3d& ept,int mode);
	void		DrawArrowType1(AcGePoint3d& bpt,double ang);
	void		DrawArrowType2(AcGePoint3d& bpt,double ang);
	void		DrawCutMark();
	void		DrawTread();
	void 		DrawText();
	void		DrawCutting(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& mpt);
	void		DrawOneNons(AcGePoint3d& spt,AcGePoint3d& ept,double dang,short side,short mode);
	void		ClipLine(AcGePoint3d& spt,AcGePoint3d& ept,short side,short mode,BOOL isBase=FALSE);
	void		DrawOneText(AcGePoint3d& cenPt,double baseAng,TCHAR *text);	
	double		ModAngle(double ang);
	void		GetThreadAngle();
	void		DrawHandle();
	void		OffsetPoint(AcGePoint3d spt,AcGePoint3d ept,int mode,double dist,AcGePoint3d& rspt,AcGePoint3d& rept);
	void		GetIntPoint(AcGePoint3d cpt,double rad,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& rpt);
	void		CreateSegLine(AcGePoint3d spt,AcGePoint3d ept,int mode);
};

#endif