#if !defined(_DIVIDEMEASUREOFFSET_H_)
#define _DIVIDEMEASUREOFFSET_H_

class AcRxClass;


extern "C" void DivideMeasureOffset();
void OffsetProcess();
Acad::ErrorStatus DivideOffset(AcDbObjectId idObj1, AcDbObjectId idObj2, int nDiv);
Acad::ErrorStatus MeasureOffset(AcDbObjectId idObj1, AcDbObjectId idObj2, double dMea, AcGePoint3d bpt);

Acad::ErrorStatus offsetLine(AcDbLine* pLine1, AcDbLine* pLine2, int nDiv);
Acad::ErrorStatus offsetLine(AcDbLine* pLine1, AcDbLine* pLine2, double dMea, AcGePoint3d bpt);
Acad::ErrorStatus offsetArc(AcDbArc* pArc1, AcDbArc* pArc2, int nDiv);
Acad::ErrorStatus offsetArc(AcDbArc* pArc1, AcDbArc* pArc2, double dMea, AcGePoint3d bpt);
Acad::ErrorStatus offsetCircle(AcDbCircle* pCir1, AcDbCircle* pCir2, int nDiv);
Acad::ErrorStatus offsetCircle(AcDbCircle* pCir1, AcDbCircle* pCir2, double dMea, AcGePoint3d bpt);

//Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum);
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, AcRxClass* pDesc[], int nDescNum);
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection, AcRxClass* pDesc[], int nDescNum);



#endif // !defined(_DIVIDEMEASUREOFFSET_H_)
