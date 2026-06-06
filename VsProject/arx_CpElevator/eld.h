#ifndef ELEVATORDRAW_H_200004
#define ELEVATORDRAW_H_200004

#include "ads.h"
#include "adslib.h"


//-- by iknow... 2007.5.2 --// CpMacro.h »ç¿ë..
//#define PI 3.14159265358979323846
//#define RTD(x) (((x) * 180.0) / 3.14159265358979323846)
//#define DTR(x) (3.14159265358979323846 * ((x) / 180.0))


int Elevator_Insert(ads_point pt1, ads_point pt2, UINT Data[10], TCHAR *ele_layer, int layer_color);	
int Elevator_Draw(ads_point pnt1, ads_point pnt2, UINT Data[10], TCHAR *ele_layer, int layer_color);	

#endif