#ifndef __CPDIMENSIONFUNC_H
#define __CPDIMENSIONFUNC_H


double	getCpScale();			// 우선은 LTSCALE
bool	setCpScale(double val);

CString getDimensionText(double val, AcDbObjectId dimstyle);

void DimArcDrawFunc();


//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
//
//void addArcDimXdata(AcDbObjectId arcDimId);
//void remArcDimReactor(AcDbObjectId arcDimId);
//
//void addArcDimReactor();
//void addArcDimReactor(AcDbEntity* pEnt);
//void addArcDimReactor(AcDbObjectId arcDimId);
//
//void updateArcDim();
//bool updateArcDim(AcDbObjectId arcDimId);



#endif //__CPDIMENSIONFUNC_H

	

