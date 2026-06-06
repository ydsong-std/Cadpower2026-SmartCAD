#ifndef _IMPORT_FUNC_H_
#define _IMPORT_FUNC_H_

//bool countOpen4Block(const AcDbObjectId& idBlkDef, int& nCount1, int& nCount2);
bool cpaoGetSubEntId(AcDbObjectId idOpen, AcDbObjectId& idSubEnt);
//int CallLibDlg(char FN[_MAX_PATH], char BN[64], char LN[256], int& LC
//	, BOOL& bDirect, double& scalex, double& scaley, double& angle, double& width);
int ColorSelect(UINT& ColorIndex, BOOL LogicalColor, UINT LayerColor, UINT BlockColor);

//-- by iknow... 2007.4.30 --//
int CallAttrDlg(LONG_PTR lObjId);

bool GetDefaultForm(AcDbObjectId& idForm);

#endif // _IMPORT_FUNC_H_