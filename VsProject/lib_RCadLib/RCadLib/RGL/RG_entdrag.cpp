#include "stdafx.h"

RgEntDrag::RgEntDrag()
{
}

RgEntDrag::~RgEntDrag()
{
}

void RgEntDrag::setInit()
{
	AcGePoint3d min, max;
	rg_getScreenMBox(min, max);

	ads_name ename;
	ads_ssadd(NULL,NULL,m_eset);

	AcDbObjectId EntID;
	
	for(int i=0; i<m_apt1.length(); i++)
	{
		EntID = rg_MakeLine(rg_AdditionPoint(max, m_apt1[i]), rg_AdditionPoint(max, m_apt2[i]));
		rg_GetEntName(EntID, ename);
		ads_ssadd(ename,m_eset,m_eset);
	}

	m_basePt = max;
}

void RgEntDrag::free()
{
	long len;
	ads_sslength(m_eset, &len);

	ads_name ename;
	for(int i=0; i<len; i++)
	{
        ads_ssname(m_eset, i, ename);
		rg_EntDelete(ename);
    }

	acedSSFree(m_eset);
}

BOOL RgEntDrag::getPoint(LPCTSTR lpmsg, AcGePoint3d& pt)
{
	gfSetDragMode(0);

	setInit();
	int ret = rg_GetPointDrag(m_eset, m_basePt, pt, lpmsg);
	free();

	return ret;
}
