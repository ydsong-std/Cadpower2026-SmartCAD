#ifndef __WMODCLASS_LINECLASS_H_200002
#define __WMODCLASS_LINECLASS_H_200002

//#include "cadmath.h"
#include <afxtempl.h>
#include "gepnt3d.h"
#include "dbid.h"
#include "dbents.h"
#include "geassign.h"

struct _LINE {
	AcDbObjectId objId;
	double dist;
	int code;
};

class LINELIST {
public:
	LINELIST();
	~LINELIST();
	void setRadian(ads_name& name);
	void setRadian(AcDbObjectId objId);
	void setRadian(double radian);
	double getRadian();
	BOOL isParallel(ads_name& name);
	BOOL isParallel(AcDbObjectId objId);
	void append(ads_name& name);
	void append(AcDbObjectId objId);
	POSITION GetHeadPosition();
	int GetCount();
	AcDbObjectId GetNext(POSITION& POS);
	AcDbObjectId GetHead();
	AcDbObjectId GetTail();
	AcDbObjectId RemoveHead();
	AcDbObjectId RemoveTail();
	void AddHead(AcDbObjectId objId);
	POSITION Find(AcDbObjectId objId);
	void RemoveAt(POSITION POS);
	void removeAll();
	void removeLayer(CString layer);
	void extractLayer(LINELIST *LL, CString layer);
	void gatherLayer(LINELIST *LL, CString layer);
	void sort(const ads_point pt);

	CList<AcDbObjectId, AcDbObjectId> m_lineList;
	double m_radian;
};

class _WallList {
public:
	_WallList();
	void append(ads_name& name);
	void append(AcDbObjectId objId);
	POSITION GetHeadPosition();
	LINELIST* GetNext(POSITION& POS);
	LINELIST* GetHead();
	void removeAll();
	int count();
	int modifyType(ads_point pt1, ads_point pt2);

	CList<LINELIST*, LINELIST*> m_wallList;
};

extern _WallList g_WallList;

#endif