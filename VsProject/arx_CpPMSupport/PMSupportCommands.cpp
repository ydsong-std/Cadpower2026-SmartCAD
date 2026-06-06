//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "XRecFunc.h"
#include "SummaryFunc.h"

int RegForm(const AcDbObjectId& idForm)
{
	if (!RegForm2DWG(idForm)) return -1;

	if (!PutFormData2DWGProps(idForm)) return 0;

//	if (!RegReactor(acdbCurDwg())) return false;

	return 1;
}

bool GetDefForm(AcDbObjectId& idForm)
{
	struct resbuf *pRb;
	if (!GetXRec(_T("CP_DWGFORM_REGISTERED"), &pRb)) return false; 
	Acad::ErrorStatus es = acdbGetObjectId(idForm, pRb->resval.rlname);
	ads_relrb(pRb);
	if (es != Acad::eOk) return false;

	AcDbEntity* pEnt;
	es = acdbOpenObject(pEnt, idForm, AcDb::kForRead);
	if (es != Acad::eOk) {
		DelXRec(_T("CP_DWGFORM_REGISTERED")); 
		idForm = AcDbObjectId::kNull;
		return false;
	}

	pEnt->close();
	return true;
}

// This is command 'CPSETTODEFAULTFORM'
void SetToDefaultForm()
{
	// TODO: Implement the command
	ads_printf(_T("\nSet to default form..")); 

	ads_name ename;
	ads_point pt;
	if (ads_entsel(_T("\nSelect DWG Form Block : "), ename, pt) != RTNORM) return; 

	AcDbObjectId idForm;
	if (acdbGetObjectId(idForm, ename) != Acad::eOk) return;

	if (!RegForm(idForm)) ads_alert(_T("Error!!")); 
}

// This is command 'CPUPDATEDWGFORM'
void UpdateDwgForm()
{
	// TODO: Implement the command
	AcDbObjectId idForm;
	if (!GetDefForm(idForm)) {
		ads_printf(_T("\n등록된 기본 도면폼이 없습니다.")); 
		return;
	}

	PutDWGProps2FormData(idForm);
}

// This is command 'CPUPDATEDWGPROPS'
void UpdateDwgProps()
{
	// TODO: Implement the command
	AcDbObjectId idForm;
	if (!GetDefForm(idForm)) {
		ads_printf(_T("\n등록된 기본 도면폼이 없습니다.")); 
		return;
	}

	PutFormData2DWGProps(idForm);
}
/*
// This is command 'CPLASTSETTODEFAULTFORM'
void LastSetToDefaultForm()
{
	// TODO: Implement the command
	ads_name ename;
	if (ads_entlast(ename) != RTNORM) return;

	AcDbObjectId idForm;
	if (acdbGetObjectId(idForm, ename) != Acad::eOk) return;

	if (!RegForm(idForm)) ads_alert("Error!!");
}
*/
// This is command 'CPINITDWGPROPS'
void InitDwgProps()
{
	// TODO: Implement the command
	InitDWGProps();
}

// This is command 'CPVIEWDEFAULTFORM'
void ViewDefaultForm()
{
	// TODO: Implement the command
	ads_printf(_T("\n기본 도면폼 보기..")); 

	AcDbObjectId idForm;
	if (!GetDefForm(idForm)) {
		ads_printf(_T("\n등록된 기본 도면폼이 없습니다.")); 
		return;
	}

	AcDbObject* pObj;
	if (acdbOpenObject(pObj, idForm, AcDb::kForRead) != Acad::eOk) return;
	AcDbHandle handle;
	pObj->getAcDbHandle(handle);
	pObj->close();
	if (handle.isNull()) return;

	TCHAR buf[16]; 
	handle.getIntoAsciiBuffer(buf);
	ads_printf(_T("\n>> 현재 기본 도면 폼 : %s"), buf); 
}

