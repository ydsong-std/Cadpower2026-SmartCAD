#ifndef _AC_SELECTION_H_
#define _AC_SELECTION_H_



Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum);
Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum);
Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection, AcRxClass* pDesc[], int nDescNum);


#endif _AC_SELECTION_H_