#ifndef __APRUBBERBAND_H__
#define __APRUBBERBAND_H__

#include <rxmfcapi.h>

class ApRubLine
{
public:
	ApRubLine();
	ApRubLine(AcGePoint3d spt,AcGePoint3d ept);

	void				set(AcGePoint3d spt,AcGePoint3d ept);
	inline AcGePoint3d  startPoint() const { return m_spt;};
	inline AcGePoint3d  endPoint() const { return m_ept;};
	
private:
	AcGePoint3d m_spt;
	AcGePoint3d m_ept;
};

class ApRubberband
{
public:
	ApRubberband();
	~ApRubberband();
		
	void		setBasePoint(AcGePoint3d bpt);
	void		setBasePoint(AcGePoint3dArray ptArr);
	BOOL	    getBasePoint(AcGePoint3d& bpt);
	void		append(AcGePoint3d spt,AcGePoint3d ept);
	void		append(AcGePoint3dArray pa,BOOL bClosed=FALSE);
	void		append(double width,double height);
	void		transPoint(AcGePoint3d& pt);
	
	//int			getPoint(const char* szMsg,AcGePoint3d& rpt);
	void		begin();
	void		end();
	void        init();
	AcGePoint3d getDwgPoint(CPoint winPt);
	void		drawRubberband(AcGePoint3d pt);
	void		nextBasePoint();

	inline void			setOrigin(AcGePoint3d pt){ m_origin=pt;};
	inline int			getViewSize(){ return m_nViewSize;};
	inline void			setViewSize(int nViewSize){ m_nViewSize=nViewSize;};
	inline void			setFirstMode(BOOL bMode){ m_bFirst=bMode;};
	inline AcGePoint3d	getOldPoint(){ return m_oldPt;};
	inline void			setOldPoint(AcGePoint3d pt){ m_oldPt=pt; };		
	inline BOOL			isFirst(){ return m_bFirst;};
	inline void			setAngle(double angle){ m_angle=angle;};
	inline void			setBaseIndex(int nIndex){ m_nBaseIndex=nIndex;};
	inline int			getBaseIndex(){ return m_nBaseIndex;};
private:		
	AcGePoint3d			m_origin;
	AcGePoint3dArray    m_basePt;
	AcDbVoidPtrArray	m_segArr;
	int					m_nBaseIndex;
	BOOL				m_bFirst;	
	int					m_nViewSize;
	AcGePoint3d			m_oldPt;
	double				m_angle;

	void        clear();
	
	
	
};

extern ApRubberband gapRubberband;

#endif