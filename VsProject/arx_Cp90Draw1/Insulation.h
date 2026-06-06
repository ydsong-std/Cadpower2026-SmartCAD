#ifndef _INSULATION_H_
#define _INSULATION_H_
/*
extern "C" void InsulationDraw();
extern "C" void InsulationRegen();
extern "C" void regenAll(ads_real scale);
*/
bool ladoMInsert(const TCHAR* file, const AcGePoint3d& ptPos, double dScale, double dAngle 
				 , int nRows, double dRowSpacing, int nColumns, double dColumnSpacing);

#endif // _INSULATION_H_