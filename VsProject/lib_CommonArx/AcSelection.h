#pragma once

Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum);
Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum);
Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection, AcRxClass* pDesc[], int nDescNum);

Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* pDesc[]);
