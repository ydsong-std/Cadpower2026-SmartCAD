// KcSlbDraw.h
//

#ifndef __CPSLBDRAW__H__INCLUDED
#define __CPSLBDRAW__H__INCLUDED


class CpSlabBeamData 
{
public:
	int				GetSlabThick() const
	{ return m_nSlabThick; }
	void			SetSlabThick(const int nSlabThick)
	{ m_nSlabThick = nSlabThick; }

	int				GetSlabPos() const
	{ return m_nSlabPos; }
	void			SetSlabPos(const int nSlabPos)
	{ m_nSlabPos = nSlabPos; }


	int				GetOBeamThick() const
	{ return m_nOBeamThick; }
	void			SetOBeamThick(const int nOBeamThick)
	{ m_nOBeamThick = nOBeamThick; }

	int				GetOBeamHeight() const
	{ return m_nOBeamHeight; }
	void			SetOBeamHeight(const int nOBeamHeight)
	{ m_nOBeamHeight = nOBeamHeight; }

	int				GetOBeamOffset() const
	{ return m_nOBeamOffset; }
	void			SetOBeamOffset(const int nOBeamOffset)
	{ m_nOBeamOffset = nOBeamOffset; }

	BOOL			GetIsCBeam() const
	{ return m_bCBeam; }
	void			SetIsCBeam(const BOOL bCBeam)
	{ m_bCBeam = bCBeam; }

	int				GetCBeamThick() const
	{ return m_nCBeamThick; }
	void			SetCBeamThick(const int nCBeamThick)
	{ m_nCBeamThick = nCBeamThick; }

	int				GetCBeamHeight() const
	{ return m_nCBeamHeight; }
	void			SetCBeamHeight(const int nCBeamHeight)
	{ m_nCBeamHeight = nCBeamHeight; }

	int				GetCBeamOffset() const
	{ return m_nCBeamOffset; }
	void			SetCBeamOffset(const int nCBeamOffset)
	{ m_nCBeamOffset = nCBeamOffset; }

	int				GetIBeamThick() const
	{ return m_nIBeamThick; }
	void			SetIBeamThick(const int nIBeamThick)
	{ m_nIBeamThick = nIBeamThick; }

	int				GetIBeamHeight() const
	{ return m_nIBeamHeight; }
	void			SetIBeamHeight(const int nIBeamHeight)
	{ m_nIBeamHeight = nIBeamHeight; }

	int				GetIBeamOffset() const
	{ return m_nIBeamOffset; }
	void			SetIBeamOffset(const int nIBeamOffset)
	{ m_nIBeamOffset = nIBeamOffset; }


	CString			GetLayer() const
	{ return m_szLayer; }
	void			SetLayer(const CString szLayer)
	{ m_szLayer = szLayer; }

	int				GetColor() const
	{ return m_nColor; }
	void			SetColor(const int nColor)
	{ m_nColor = nColor; }
	
	void			Draw();
//	void			UnitDraw1(const int nMode, const int nDir, const McGePoint bpt1, const McGePoint bpt2);
//	void			UnitDraw2(const int nMode, const int nDir, const McGePointArray ptArr);

private:
	int				m_nSlabThick;
	int				m_nSlabPos;
	int				m_nOBeamThick;
	int				m_nOBeamHeight;
	int				m_nOBeamOffset;
	BOOL			m_bCBeam;
	int				m_nCBeamThick;
	int				m_nCBeamHeight;
	int				m_nCBeamOffset;
	int				m_nIBeamThick;
	int				m_nIBeamHeight;
	int				m_nIBeamOffset;

	CString			m_szLayer;
	int				m_nColor;

	BOOL			GetEntList(const TCHAR* msg,AcDbObjectIdArray& eidArr);	
	void			GetBasePt(AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& bspt,AcGePoint3d& bept);
	void			GetIntersPoint(AcGePoint3d spt,AcGePoint3d ept,AcDbObjectIdArray beamArr,AcGePoint3dArray& ptArr);
	void			SortPoints(AcGePoint3dArray& ptArr,AcGePoint3d bspt);
	void			DrawOneSlab(AcGePoint3dArray ptArr,AcGePoint3d bspt,AcGePoint3d bept);
	void			GetOneBeamPos(AcGePoint3d bpt,double dang,double sang,double h1,double wid,double h2,BOOL bRev,AcGePoint3dArray& pa);
};


#endif 