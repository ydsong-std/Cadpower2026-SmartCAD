#ifndef __RG_TRIFACE_H__
#define __RG_TRIFACE_H__

typedef struct _TRIOBJECT_
{
	RgPoint m_p1;
	RgPoint m_p2;
	RgPoint m_p3;
} TRI_OBJECT;


#include <afxtempl.h>
#define _CLEAR_LIST_ while(GetCount()) { delete RemoveHead(); }

typedef CList <TRI_OBJECT *, TRI_OBJECT *> TRIOBJECTLIST;
/////////////////////////////////////////////////////////
/// 
class  RgTriface : public TRIOBJECTLIST
{
public:
	RgTriface(RgPointArray& ptArray);
	RgTriface(int i_pt, RgPoint p_pt[]);
	~RgTriface();

public:
	void		clear() { _CLEAR_LIST_ }

public:
	void		makeTriangle(RgPointArray& ptArray);
	void		Add3Point(RgPoint& p1, RgPoint& p2, RgPoint& p3);
	BOOL		CheckTri(RgPointArray& arrpt);
	void		initPtArray(RgPointArray& arrpt);

	TRI_OBJECT*	GetFace(int index);
	TRI_OBJECT* GetFace(RgPoint& pt);
	BOOL		isAreaIn(RgPoint& pt);
	BOOL		SetPtHeight(RgPoint& pt);
	double		GetArea();
};

#endif
