////////////////////////////////////////////////////////////////////////
#ifndef __DRAWLIST_H__
#define __DRAWLIST_H__

class CDrawList
{
public:
	CDrawList() {}
	~CDrawList() {}

	void DrawFinTextList();

private:
	double mSCALE;
	AcGePoint3d	 mLL;
	AcGePoint3d	 mUR;
	AcGePoint3d	 mUL;
	AcGePoint3d  mORGPT;
	
	double mLS;  //line space
    double mDX;  //x distance from UL
    double mDY;  //y distance from UL
    double mTH;
	double mHL;
	
	int  mMAXLINE;

	void CalcPaperLimit();
}

#endif  //__DRAWLIST_H__








