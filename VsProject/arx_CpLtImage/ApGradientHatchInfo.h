#ifndef _AP_GRADIENTHATCHINFO_H_
#define _AP_GRADIENTHATCHINFO_H_


typedef struct 
{
	AcGePoint3dArray hatchLoop;
	int				 gradientType;
	COLORREF		 startColor;
	COLORREF		 endColor;
	int				 hueVal;
	int		         angle;
	BOOL			 bShift; 
} APGRADIENTHATCHINFO;


#endif