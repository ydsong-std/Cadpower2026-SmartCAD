// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "ExportFunc.h"
#include "SummaryFunc.h"

int RegForm(const AcDbObjectId& idForm);
bool GetDefForm(AcDbObjectId& idForm);

INT_PTR RegisterForm(LONG_PTR lObjId) // 2007.1 x64 Migration
{
	AcDbObjectId idForm;
	idForm.setFromOldId(lObjId);

	return RegForm(idForm);
}

bool GetDefaultForm(LONG_PTR* lObjId)// 2007.1 x64 Migration
{
	AcDbObjectId idForm;
	if (!GetDefForm(idForm)) return false;
	*lObjId = idForm.asOldId();
	return true;
}

bool SetFormBTRwDWGProps(LONG_PTR lObjId)// 2007.1 x64 Migration
{
	AcDbObjectId idFormBTR;
	idFormBTR.setFromOldId(lObjId);

	return PutDWGProps2FormBTR(idFormBTR);
}

bool SetDWGPropswFormBTR(LONG_PTR lObjId)// 2007.1 x64 Migration
{
	AcDbObjectId idFormBTR;
	idFormBTR.setFromOldId(lObjId);

	return PutFormBTR2DWGProps(idFormBTR);
}

bool GetDWGProps(CMapStringToString* pMap)
{
	return GetFromDWGProps(*pMap);
}

bool SetDWGProps(const CMapStringToString* pMap)
{
	return Put2DWGProps(*pMap);
}
