#ifndef __RG_ENTDRAG_H__
#define __RG_ENTDRAG_H__

class RgEntDrag
{
public:
	RgEntDrag();
	~RgEntDrag();

	AcGePoint3d m_basePt;
	ads_name	m_eset;

	AcGePoint3dArray m_apt1;	// Draing Line Start
	AcGePoint3dArray m_apt2;	//             End

	void  AddLine(AcGePoint3d ps, AcGePoint3d pe)
	{
		m_apt1.append(ps);
		m_apt2.append(pe);
	}

	void  AddRectang(AcGePoint3d p1, AcGePoint3d p2)
	{
		AddLine(p1, AcGePoint3d(p2.x, p1.y, p1.z));
		AddLine(AcGePoint3d(p2.x, p1.y, p1.z), p2);
		AddLine(p2, AcGePoint3d(p1.x, p2.y, p1.z));
		AddLine(AcGePoint3d(p1.x, p2.y, p1.z), p1);
	}

	void AddApt(AcGePoint3dArray& apt)
	{
		int CNT = apt.length();
		for (int i=1; i<CNT; i++)
			AddLine(apt[i-1], apt[i]);
	}

public:
	void  setInit();
	void  free();
	BOOL  getPoint(LPCTSTR lpmsg, AcGePoint3d& pt);
};

#endif

