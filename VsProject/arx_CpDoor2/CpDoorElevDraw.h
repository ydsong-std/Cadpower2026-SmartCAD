// KcPweDraw.h
//

#ifndef __KCDOORELEVDRAW__H__INCLUDED
#define __KCDOORELEVDRAW__H__INCLUDED


class CpDoorElevData {
public:
	int				m_nType;		// 문유형
	double			m_dWidth;		// 폭
	double			m_dHeight;		// 높이
	BOOL			m_bBottomDraw;	// 문틀그리기
	int				m_nDir;			// 개폐방향(0:왼쪽,1:오른쪽)
	BOOL			m_bFixUpper;	// 고정창 상부
	BOOL			m_bFixLeft;		// 고정창 왼쪽
	BOOL			m_bFixRight;    // 고정창 오른쪽
	double			m_dFixWidth;	// 고정창 폭
	double			m_dFixHeight;	// 고정창 높이
	BOOL			m_bHinge;		// 힌지 그리기
	int				m_nHingeMode;	// 힌지 갯수(0:2개,1:3개)
	int				m_nHandle;		// 손잡이 종류

	double			m_dXpos;		// x간격
	double			m_dYpos;		// y간격	

	CString			m_strDodLayer;
	int				m_nDodColor;

	void Draw();
	void DrawMain(AcGePoint3d bpt);
private:	

	void DrawDoorBody(AcGePoint3dArray bbox);
	void DrawOpenLine(AcGePoint3d bpt1,AcGePoint3d bpt2,AcGePoint3d bpt3,AcGePoint3d bpt4,int nType,int nDir,int nHandle);
	void CreateBox(AcGePoint3d bpt,double width,double height,BOOL mode);
	void DrawDashLine(AcGePoint3d spt,AcGePoint3d ept) ;
	void DrawLoopLine(AcGePoint3d bpt,double ang,double width,double height);
	void DrawHinge(AcGePoint3d spt,AcGePoint3d ept,int nSide);

};


#endif // __KCDOORELEVDRAW__H__INCLUDED