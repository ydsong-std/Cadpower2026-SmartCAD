#ifndef _AP_INSERTIMAGEINFO_H_
#define _AP_INSERTIMAGEINFO_H_


typedef struct 
{
	CString		szImageName;
	CString		szImagePath;
	double		imageWidth;
	double		imageHeight;
	int			nType;         // 0:객체, 1:소재
	int			hatchStyle;   // 영역지정방법
	int			drawStyle;    // 그리기방법
	int			xOffset;
	int			yOffset;
	BOOL		rectDraw;
	int			nAngle;  // 각도
} APINSERTIMAGEINFO;


#endif