#include "stdafx.h"
#include "ChangeDynBlockDlg.h"

void cmdChangeDynBlocks();
BOOL SelectDynBlocks(AcDbObjectIdArray& eidArr,AcDbObjectIdArray& bidArr);
void ShowBlockRecordInfo(AcDbObjectId blockRecord);

#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
void ShowValues(AcDbEvalVariantArray values,AcDb::DwgDataType type);
#else
void ShowValues(AcDbEvalVariantArray values,AcDbEvalVariant::Type type);
#endif
void ChangePropValue(AcDbDynBlockReferenceProperty& prop,CString strVal);
void ChangeDynBlock(AcDbDynBlockReference& dynBlock,CStringArray& nameList,CStringArray& valList);

void cmdChangeDynBlocks()
{
	AcDbObjectIdArray eidArr,bidArr;

	if(!SelectDynBlocks(eidArr,bidArr)) return;
	
	ads_command(RTSTR, _T("BLOCKICON"), RTSTR, _T("*"), RTNONE); // Document Comtext...
	
	CChangeDynBlockDlg dlg;
	
	dlg.SetObjectList(eidArr);
	dlg.SetBlockList(bidArr);
	
	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
	if(dlg.DoModal()!=IDOK) return;

	CString strBlockName;
	AcDbObjectId blockId;
	CStringArray nameList,valList;

	strBlockName = dlg.GetBlockName();
	blockId = dlg.GetBlockId();

	if(strBlockName.GetLength()==0) return;

	dlg.GetPropList(nameList,valList);

	for(int i=0;i<eidArr.length();i++){
		AcDbEntity* pEnt = NULL;

		acdbOpenObject(pEnt,eidArr[i],AcDb::kForRead);
		if(pEnt==NULL) continue;

		AcDbDynBlockReference dynBlock((AcDbBlockReference*)pEnt);		
		
		if(blockId == dynBlock.dynamicBlockTableRecord())
		{
			ChangeDynBlock(dynBlock,nameList,valList);
		}
		pEnt->close();
	}		
}

BOOL SelectDynBlocks(AcDbObjectIdArray& eidArr,AcDbObjectIdArray& bidArr)
{
	ads_name ename;
	ads_name  ss;
	long  i = 0L;

	acutPrintf(_T("\n동적 블럭 선택:"));	
	if(acedSSGet(NULL, NULL, NULL, NULL, ss) != RTNORM) return FALSE;

	while(acedSSName(ss, i, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;    
		}
		
		AcDbEntity* pEnt = NULL;
		if(acdbOpenObject(pEnt,objId,AcDb::kForRead)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;    
		}

		
		if(pEnt->isKindOf(AcDbBlockReference::desc()))
		{
			AcDbDynBlockReference dynBlock((AcDbBlockReference*)pEnt);

			if(dynBlock.isDynamicBlock()){
				eidArr.append(objId);
				
				AcDbObjectId bid;
				bid = dynBlock.dynamicBlockTableRecord();

				if(!bidArr.contains(bid)) bidArr.append(bid);
			}
		}	
		pEnt->close();

		i++;
	}
	ads_ssfree(ss);
	return TRUE;	
}


void ChangeDynBlock(AcDbDynBlockReference& dynBlock,CStringArray& nameList,CStringArray& valList)
{
	AcDbDynBlockReferencePropertyArray propArr;
	dynBlock.getBlockProperties(propArr);
	

	for(int i=0;i<propArr.length();i++){
		AcDbDynBlockReferenceProperty prop= propArr[i];
		
		CString propName;

		propName = (const TCHAR*)prop.propertyName();	// x64...

		for(int j=0;j<nameList.GetSize();j++)
		{
			
			if(propName.CompareNoCase(nameList.GetAt(j))==0){
				CString strVal = valList.GetAt(j);
//ads_printf("\n%s:[%s]:%s",propName,nameList.GetAt(j),strVal);

				if(strVal != _T("*다양함*")){
					ChangePropValue(prop,strVal);
				}
			}
		}
	}
}


//-- by iknow... 2006.6.28 --// 추가함수...
CString GetPropValues(AcDbDynBlockReferenceProperty prop)
{
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	AcDb::DwgDataType propType;
#else
	AcDbEvalVariant::Type propType;
#endif

	propType = prop.propertyType();
	AcDbEvalVariant val = prop.value();
	AcDbDynBlockReferenceProperty::UnitsType unit = prop.unitsType();

	CString strTemp;

#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	switch(propType)
	{
	case AcDb::kDwgInt16:	strTemp.Format(_T("%d"), val.resval.rint);   break;
	case AcDb::kDwgInt32:	strTemp.Format(_T("%ld"),val.resval.rlong);  break;
	case AcDb::kDwgReal:
		if(unit == AcDbDynBlockReferenceProperty::kAngular){		
			strTemp.Format(_T("%g"), XRTD(val.resval.rreal));  
		}
		else{
			strTemp.Format(_T("%g"), val.resval.rreal);  
		}
		break;
	case AcDb::kDwgText:	strTemp =  val.resval.rstring;break;	// x64...
	}
#else
	switch(propType)
	{
	case AcDbEvalVariant::kShort:	strTemp.Format(_T("%d"), val.resval.rint);   break;
	case AcDbEvalVariant::kLong:	strTemp.Format(_T("%ld"),val.resval.rlong);  break;
	case AcDbEvalVariant::kDouble:
		if(unit == AcDbDynBlockReferenceProperty::kAngular){		
			strTemp.Format(_T("%g"), XRTD(val.resval.rreal));  
		}
		else{
			strTemp.Format(_T("%g"), val.resval.rreal);  
		}
		break;
	case AcDbEvalVariant::kString:	strTemp =  val.resval.rstring;break;	// x64...
	}
#endif

	return strTemp;
}


void ChangePropValue(AcDbDynBlockReferenceProperty& prop,CString strVal)
{
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	AcDb::DwgDataType propType;
#else
	AcDbEvalVariant::Type propType;
#endif

	propType = prop.propertyType();

	if(strVal.GetLength()==0) return;

	AcDbEvalVariant newVal;
 
	switch(propType)
	{
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	case AcDb::kDwgInt16:
#else
	case AcDbEvalVariant::kShort:
#endif
		if(strVal==_T("0")) newVal=(short)0;
		else{
			short tval= (short)_ttoi((LPCTSTR)strVal);
			if(tval==0) return;

			newVal = tval;
		}

		prop.setValue(newVal);		
		break;
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	case AcDb::kDwgInt32:
#else
	case AcDbEvalVariant::kLong:
#endif
		if(strVal==_T("0")) newVal=0L;
		else{
			long tval= (long)_ttol((LPCTSTR)strVal);
			if(tval==0L) return;

			newVal = tval;
		}

		prop.setValue(newVal);		
		break;
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	case AcDb::kDwgReal:		
#else
	case AcDbEvalVariant::kDouble:
#endif
		if(strVal==_T("0") || strVal==_T("0.0")) newVal=0.0;
		else{
			double tval= (double)_tstof((LPCTSTR)strVal);
			if(tval==0.0) return;
			
			if(prop.unitsType() == AcDbDynBlockReferenceProperty::kAngular)	newVal = XDTR(tval);
			else newVal = tval;

		}
	//	ads_printf("\nangle:%d",newVal.restype);

		prop.setValue(newVal);

//-- by iknow... 2006.6.28 --// 몇몇 값은 변경되지 않는경우가 있어. 호출시 동작...
		GetPropValues(prop);	
//

		prop.setValue(newVal);
		break;
#if (defined(_ACR18)||defined(_ACR19)||defined(_ACR23))
	case AcDb::kDwgText:	
#else
	case AcDbEvalVariant::kString:	
#endif
		newVal = (LPCTSTR)strVal;

		prop.setValue(newVal);
		break;
	}
}