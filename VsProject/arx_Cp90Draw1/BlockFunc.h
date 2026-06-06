#ifndef _BLOCK_FUNC_H_
#define _BLOCK_FUNC_H_


//-- by iknow... 2004.03.02 --//	버그 수정하여 별도 파일로 분리.
//Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId);
bool IsBlockInThisDwg(const TCHAR* pcszBlockName, AcDbObjectId& recordId);  
bool GetBlkRefIdArray(const AcDbObjectId& idBlkDef, AcDbObjectIdArray& idArray);
bool ReplaceBlockDef(AcDbObjectId idFrom, AcDbObjectId idTo);
bool ModifyBlockRef(AcDbObjectId idBlkRef, AcDbObjectId idBlkDef);
bool ImportDwgAsBlock(const TCHAR* DwgPath, const TCHAR* ToName, AcDbObjectId& blkDefId);  
bool ImportBlockInDwg(const TCHAR* DwgPath, const TCHAR* BlockName, const TCHAR* ToName, AcDbObjectId& blkDefId);  
bool HandleDictInBlock(AcDbDatabase& extDatabase);
bool DeleteBlockDef(AcDbObjectId idBlkDef);
bool GetBlockDef(AcDbObjectId idBlkRef, AcDbObjectId& idBlkDef);
bool GetBlockDefName(AcDbObjectId idBlkRef, AcDbObjectId& idBlkDef, TCHAR* pszName);  
bool CreateBlockRef(AcDbObjectId idBlkDef
					, AcDbObjectId& idBlkRef
					, AcGePoint3d ptBase = AcGePoint3d(0, 0, 0)
					, AcGeScale3d scale = AcGeScale3d(1, 1, 1)
					, double dAngle = 0.0
					, const TCHAR* LN = _T("0"), int LC = 256  
					);
//블록 삽입
AcDbObjectId InsertBlock(const TCHAR* pszFilename,  
						 const TCHAR* pszToName,  
						 AcGePoint3d ipt = AcGePoint3d(0, 0, 0),
						 TCHAR LN[256] = _T("0"),  
						 int LC = 256,
						 AcGeScale3d scale = AcGeScale3d(1, 1, 1),
						 double dAngle = 0.0);

#endif // _BLOCK_FUNC_H_