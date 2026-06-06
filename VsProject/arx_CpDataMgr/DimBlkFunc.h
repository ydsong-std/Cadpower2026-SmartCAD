#ifndef _DIM_BLK_FUNC_H_
#define _DIM_BLK_FUNC_H_

bool ImportDimBlock(AcDbDatabase* pTargetDB,
					AcDbDatabase* pSourceDB,
					const TCHAR* pBlockName,	
					AcDbObjectId& blkDefId,
					bool bOverwrite = false);
bool ImportDimBlock(AcDbDatabase* pTargetDB,
					AcDbDatabase* pSourceDB,
					AcDbObjectId idBlkDef,
					AcDbObjectId& blkDefId,
					bool bOverwrite = false);

#endif // _DIM_BLK_FUNC_H_