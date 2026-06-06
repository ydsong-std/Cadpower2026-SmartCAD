// DoorWindowDelete.cpp : implementation file
//
/*
//#include "..\stdafx.h"   // modified by iknow
#include "stdafx.h"
#include "rxLib.h"
#include "adsdef.h"
#include "common.h"
#include "dbmain.h"
*/

#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "adsdlg.h"
//#include "dbents.h"
//#include "gept2dar.h"
//#include "gepnt3d.h"
//#include "rxLib.h"
//#include "common.h"
//#include "swlock.h"
//#include "IsActiveCmd.h"


#include "DoorWindowDelete.h"




//extern void DoorWindowDelete(void);

//extern char *Check_Layer(char *);  // modified by lado
//extern bool Check_Layer(const char *s_code, char *layername = NULL);



extern "C"
void DoorWindowDelete(void)
{
	ads_printf(_T("\n>> Door/Window Delete"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

	cpads_init();

	DoorWindowDeleteProc();

	cpads_reco();
	ads_retvoid();
}


void
DoorWindowDeleteProc(void)
{
	int loop = TRUE;
	AcGePoint3d pt1, pt2;
	rxCmdPrompt::Status stat;
	
	rxCmdPromptPoint keyDef1(_T(""), _T(""));  
	keyDef1.setAllowNone(TRUE);
	keyDef1.setFlag(RSG_OTHER);

	rxCmdPromptCorner keyDef2(_T(""), _T(""), pt1);  

	while(loop) {
		keyDef1.setMessage(_T("시작점"));			
		stat = keyDef1.getPoint();
		if (stat != rxCmdPrompt::kOk)
			return;
		pt1 = keyDef1.value();

		keyDef2.setMessage(_T("다음점"));			
		keyDef2.setBasePt(pt1);
		stat = keyDef2.getCorner();
		if (stat != rxCmdPrompt::kOk)
			return;

		pt2 = keyDef2.value();

		ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE);  

		//if (DeleteInWindow(pt1, pt2))
		JointOtherWall(pt1, pt2);

		ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);  
	}
}


BOOL
DeleteInWindow(const AcGePoint3d pt1, const AcGePoint3d pt2)
{
	rxSelSet ssGrp;
	rxSelSet::SelSetStatus stat;

//	modify by iknow
	CStringArray ConLayer;
	TCHAR onCode[9][5]={_T("C02"), _T("C03"), _T("C04"), _T("C05"), _T("C06"), _T("C07"), _T("C08"), _T("C09"), _T("C12")};  
	TCHAR buf[256];  
	for (int i=0;i<9;i++)
	{
		Check_Layer(onCode[i], buf);
		ConLayer.Add(buf);
	}
//	CString wallayer, widlayer, finlayer, collayer;
//	finlayer.Format("%s", Check_Layer("C12"));
//	wallayer.Format("%s", Check_Layer("C05"));
//	widlayer.Format("%s", Check_Layer("C08"));
//	collayer.Format("%s", Check_Layer("C04"));

	stat = ssGrp.windowSelect(pt1, pt2);
	if (stat == rxSelSet::kSelected) {
		rxSelSetIterator ssIter(ssGrp);
		AcDbEntity* pEnt;

		for(ssIter.atFirst();!ssIter.done();ssIter.next()) {
			pEnt = ssIter.openEntity();

//	modify by iknow...
			bool eraseIt = false;
			for (int i=0;i<ConLayer.GetSize();i++)		
			{			
				if(_tcsicmp(ConLayer[i], pEnt->layer())==0)  
				{
					eraseIt = true;
					break;
				}
			}
			if(eraseIt)
			{
				pEnt->upgradeOpen();
				pEnt->erase();		
			}
//			if (widlayer.CompareNoCase(pEnt->layer()) == 0 || 
//				finlayer.CompareNoCase(pEnt->layer()) == 0 ||
//				collayer.CompareNoCase(pEnt->layer()) == 0 || 
//				wallayer.CompareNoCase(pEnt->layer()) == 0) {
//				pEnt->upgradeOpen();
//				pEnt->erase();
//			}
			pEnt->close();
		}
		
		return TRUE;
	}
	else 
		return FALSE;
}

void
JointOtherWall(const AcGePoint3d pt1, const AcGePoint3d pt2)
{
	AcGePoint3d pt3, pt4;

	pt3.x = pt1.x; pt3.y = pt2.y;
	pt4.x = pt2.x; pt4.y = pt1.y;

	AcGePoint3dArray ptArr;

	ptArr.append(pt1);
	ptArr.append(pt3);
	ptArr.append(pt2);
	ptArr.append(pt4);

	AcDbObjectIdArray objIdArr1, objIdArr2;
	AcGeDoubleArray distArr1, distArr2;

	rxSelSet ssGrp1, ssGrp2, ssGrp3, ssGrp4;
	rxSelSet::SelSetStatus stat1, stat2, stat3, stat4;
	resbuf* filter=NULL;


//	modify by iknow
	CStringArray ConLayer;
	TCHAR onCode[9][5]={_T("C02"), _T("C03"), _T("C04"), _T("C05"), _T("C06"), _T("C07"), _T("C08"), _T("C09"), _T("C12")};  
	TCHAR buf[256];  
	for (int k=0;k<9;k++)
	{
		Check_Layer(onCode[k], buf);
		ConLayer.Add(buf);
	}
//	char collayer[256], finlayer[256], wallayer[256], widlayer[256];
//	sprintf(collayer, "%s", Check_Layer("C04"));
//	sprintf(finlayer, "%s", Check_Layer("C12"));
//	sprintf(wallayer, "%s", Check_Layer("C05"));
//	sprintf(widlayer, "%s", Check_Layer("C08"));

//	modify by iknow
	filter = ads_buildlist(
		-4, _T("<or"),  
			-4, _T("<and"),  
				RTDXF0, _T("LINE"),  
				8, ConLayer[0],
			-4, _T("and>"),  
			-4, _T("<and"),  
				RTDXF0, _T("LINE"),  
				8, ConLayer[1],
			-4, _T("and>"),  
			-4, _T("<and"),  
				RTDXF0, _T("LINE"),  
				8, ConLayer[2],
			-4, _T("and>"),  
			-4, _T("<and"),  
				RTDXF0, _T("LINE"),  
				8, ConLayer[3],
			-4, _T("and>"),  
			-4, _T("<and"),  
				RTDXF0, _T("LINE"),  
				8, ConLayer[4],
			-4, _T("and>"),  
			-4, _T("<and"),  
				RTDXF0, _T("LINE"),  
				8, ConLayer[8],
			-4, _T("and>"),  
		-4, _T("or>"),  
		RTNONE);

//	filter = ads_buildlist(
//		-4, "<or",
//			-4, "<and",
//				RTDXF0, "LINE",
//				8, collayer,
//			-4, "and>",
//			-4, "<and",
//				RTDXF0, "LINE",
//				8, finlayer,
//			-4, "and>",
//			-4, "<and",
//				RTDXF0, "LINE",
//				8, wallayer,
//			-4, "and>",
//		-4, "or>",
//		RTNONE);

	stat1 = ssGrp1.crossingSelect(pt1, pt3, filter);
	stat2 = ssGrp2.crossingSelect(pt2, pt4, filter);
	
	stat3 = ssGrp3.crossingSelect(pt1, pt4, filter);
	stat4 = ssGrp4.crossingSelect(pt2, pt3, filter);

	ads_relrb(filter);

	int i, j;
	double dist1, dist2;
	AcDbEntity *pEnt1, *pEnt2;
	AcGePoint3d spt1, ept1, spt2, ept2;

	// Case 1 
	// (pt1~pt3) - (pt2~pt4)에 의해 선택된 ObjectID 저장	
	if (stat1 == rxSelSet::kSelected && stat2 == rxSelSet::kSelected && stat3 == rxSelSet::kNone && stat4 == rxSelSet::kNone) {
		rxSelSetIterator ssIter1(ssGrp1);
		rxSelSetIterator ssIter2(ssGrp2);
		AcDbEntity* pEnt;
		AcDbObjectId objId;

		// pt1 ~ pt3에 의해 선택된 엔티티의 ObjectID 저장
		for(ssIter1.atFirst();!ssIter1.done();ssIter1.next()) {
			pEnt = ssIter1.openEntity();
			if(pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;


//	modify by iknow...
				bool addIt = false;
				for (int i=0;i<ConLayer.GetSize();i++)
				{			
					if(_tcsicmp(ConLayer[i], pLine->layer())==0)  
					{
						addIt = true;
						break;
					}
				}
				if(addIt)
				{
					ssIter1.objId(objId);
					objIdArr1.append(objId);
				}
//				if (strcmpi(pLine->layer(), widlayer) == 0 || 
//					strcmpi(pLine->layer(), collayer) == 0 ||
//					strcmpi(pLine->layer(), finlayer) == 0 || 
//					strcmpi(pLine->layer(), wallayer) == 0) {
//					ssIter1.objId(objId);
//					objIdArr1.append(objId);
//				}
				pLine->close();
			}
			else {
				ads_printf(_T("\n<*ERROR*> 정확하게 벽체만을 선택하세요."));  
				pEnt->close();
				return;
			}

			pEnt->close();
		}

		// pt2 ~ pt4에 의해 선택된 엔티티의 ObjectID 저장		
		for(ssIter2.atFirst();!ssIter2.done();ssIter2.next()) {
			pEnt = ssIter2.openEntity();
			if(pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;


//	modify by iknow...
				bool addIt = false;
				for (int i=0;i<ConLayer.GetSize();i++)
				{			
					if(_tcsicmp(ConLayer[i], pLine->layer())==0)   
					{
						addIt = true;
						break;
					}
				}
				if(addIt)
				{
					ssIter2.objId(objId);
					objIdArr2.append(objId);
				}
//				if (strcmpi(pLine->layer(), widlayer) == 0 || 
//					strcmpi(pLine->layer(), collayer) == 0 ||
//					strcmpi(pLine->layer(), finlayer) == 0 || 
//					strcmpi(pLine->layer(), wallayer) == 0) {
//					ssIter2.objId(objId);
//					objIdArr2.append(objId);
//				}
				pLine->close();
			}
			else {
				ads_printf(_T("\n<*ERROR*> 정확하게 벽체만을 선택하세요."));  
				pEnt->close();
				return;
			}

			pEnt->close();			
		}

		int len = objIdArr1.length();
		AcGePoint3d ipt;
		for(i = 0;i < len;i++) {
			acdbOpenAcDbEntity(pEnt1, objIdArr1[i], AcDb::kForRead);
			if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt1;
				spt1 = pLine->startPoint();
				ept1 = pLine->endPoint();
				rxGeo::intersPt(pt1, pt3, spt1, ept1, ipt);
				dist1 = pt1.distanceTo(ipt);
				distArr1.append(dist1);
				pLine->close();
			}
			pEnt1->close();
		}

		for(i = 0;i < len-1;i++) {
			for(j = len-1;j > i;j--) {
				if (distArr1[i] > distArr1[j]) {
					distArr1.swap(i, j);
					objIdArr1.swap(i, j);
				}
			}
		}

		len = objIdArr2.length();
		for(i = 0;i < len;i++) {
			acdbOpenAcDbEntity(pEnt2, objIdArr2[i], AcDb::kForRead);
			if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt2;
				spt2 = pLine->startPoint();
				ept2 = pLine->endPoint();
				rxGeo::intersPt(pt2, pt4, spt2, ept2, ipt);
				dist2 = pt2.distanceTo(ipt);
				distArr2.append(dist2);
				pLine->close();
			}
			pEnt2->close();
		}

		for(i = 0;i < len-1;i++) {
			for(j = len-1;j > i;j--) {
				if (distArr2[i] < distArr2[j]) {
					distArr2.swap(i, j);
					objIdArr2.swap(i, j);
				}
			}
		}
	}

	// Case 2
	// (pt1~pt4) - (pt2~pt3)에 의해 선택된 ObjectID 저장
	if (stat1 == rxSelSet::kNone && stat2 == rxSelSet::kNone && stat3 == rxSelSet::kSelected && stat4 == rxSelSet::kSelected) {
		rxSelSetIterator ssIter1(ssGrp3);
		rxSelSetIterator ssIter2(ssGrp4);
		AcDbEntity* pEnt;
		AcDbObjectId objId;

		// pt1 ~ pt4에 의해 선택된 엔티티의 ObjectID 저장
		for(ssIter1.atFirst();!ssIter1.done();ssIter1.next()) {
			pEnt = ssIter1.openEntity();
			if(pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;
//	modify by iknow...
				bool addIt = false;
				for (int i=0;i<ConLayer.GetSize();i++)
				{			
					if(_tcsicmp(ConLayer[i], pLine->layer())==0)  
					{
						addIt = true;
						break;
					}
				}
				if(addIt)
				{
					ssIter1.objId(objId);
					objIdArr1.append(objId);
				}
//				if (strcmpi(pLine->layer(), widlayer) == 0 || 
//					strcmpi(pLine->layer(), collayer) == 0 ||
//					strcmpi(pLine->layer(), finlayer) == 0 || 
//					strcmpi(pLine->layer(), wallayer) == 0) {
//					ssIter1.objId(objId);
//					objIdArr1.append(objId);
//				}

				pLine->close();
			}
			else {
				ads_printf(_T("\n<*ERROR*> 정확하게 벽체만을 선택하세요."));  
				pEnt->close();
				return;
			}

			pEnt->close();
		}

		// pt2 ~ pt3에 의해 선택된 엔티티의 ObjectID 저장		
		for(ssIter2.atFirst();!ssIter2.done();ssIter2.next()) {
			pEnt = ssIter2.openEntity();
			if(pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt;
//	modify by iknow...
				bool addIt = false;
				for (int i=0;i<ConLayer.GetSize();i++)
				{			
					if(_tcsicmp(ConLayer[i], pLine->layer())==0)  
					{
						addIt = true;
						break;
					}
				}
				if(addIt)
				{
					ssIter2.objId(objId);
					objIdArr2.append(objId);
				}
//				if (strcmpi(pLine->layer(), widlayer) == 0 || 
//					strcmpi(pLine->layer(), collayer) == 0 ||
//					strcmpi(pLine->layer(), finlayer) == 0 || 
//					strcmpi(pLine->layer(), wallayer) == 0) {
//					ssIter2.objId(objId);
//					objIdArr2.append(objId);
//				}

				pLine->close();
			}
			else {
				ads_printf(_T("\n<*ERROR*> 정확하게 벽체만을 선택하세요."));  
				pEnt->close();
				return;
			}

			pEnt->close();			
		}			

		int len = objIdArr1.length();
		AcGePoint3d ipt;
		for(i = 0;i < len;i++) {
			acdbOpenAcDbEntity(pEnt1, objIdArr1[i], AcDb::kForRead);
			if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt1;
				spt1 = pLine->startPoint();
				ept1 = pLine->endPoint();
				rxGeo::intersPt(pt1, pt4, spt1, ept1, ipt);
				dist1 = pt1.distanceTo(ipt);
				distArr1.append(dist1);
				pLine->close();
			}
			pEnt1->close();
		}

		for(i = 0;i < len-1;i++) {
			for(j = len-1;j > i;j--) {
				if (distArr1[i] > distArr1[j]) {
					distArr1.swap(i, j);
					objIdArr1.swap(i, j);		
				}
			}
		}

		len = objIdArr2.length();
		for(i = 0;i < len;i++) {
			acdbOpenAcDbEntity(pEnt2, objIdArr2[i], AcDb::kForRead);
			if (pEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
				AcDbLine* pLine = (AcDbLine*)pEnt2;
				spt2 = pLine->startPoint();
				ept2 = pLine->endPoint();
				rxGeo::intersPt(pt2, pt3, spt2, ept2, ipt);
				dist2 = pt2.distanceTo(ipt);
				distArr2.append(dist2);
				pLine->close();
			}
			pEnt2->close();
		}

		for(i = 0;i < len-1;i++) {
			for(j = len-1;j > i;j--) {
				if (distArr2[i] < distArr2[j]) {
					distArr2.swap(i, j);
					objIdArr2.swap(i, j);
				}
			}
		}
	}

	if (objIdArr1.length() <= 0 || objIdArr2.length() <= 0) {
		ads_printf(_T("\n<*ERROR*> 복구하려는 벽체선을 정확히 선택하세요."));  
		return;
	}

	if (objIdArr1.length() != objIdArr2.length()) {
		ads_printf(_T("\n<*ERROR*> 벽체선이 정확하게 선택되지 않았습니다."));  
		return;
	}

	DeleteInWindow(pt1, pt2);

	Acad::ErrorStatus es1, es2;
	for(i = 0;i < objIdArr1.length();i++) {
		es1 = acdbOpenAcDbEntity(pEnt1, objIdArr1[i], AcDb::kForRead);
		es2 = acdbOpenAcDbEntity(pEnt2, objIdArr2[i], AcDb::kForRead);
		if (es1 != Acad::eOk || es2 != Acad::eOk)
			continue;

		if (pEnt1->isKindOf(AcDbLine::desc()) == Adesk::kTrue &&
			pEnt2->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
			AcDbLine* pLine1 = (AcDbLine*)pEnt1;
			AcDbLine* pLine2 = (AcDbLine*)pEnt2;

			spt1 = pLine1->startPoint();
			ept1 = pLine1->endPoint();

			spt2 = pLine2->startPoint();
			ept2 = pLine2->endPoint();

			// 첫번째 벽체의 끝점이 포함되는 경우
			if (rxGeo::isInner(ptArr, ept1) == Adesk::kTrue) {	
				pLine1->upgradeOpen();
				pLine1->erase();

				if (rxGeo::isInner(ptArr, spt2) == Adesk::kTrue) {
					pLine2->upgradeOpen();
					pLine2->erase();
					rxEntity::createLine(spt1, ept2, pLine1->layer(), pLine1->colorIndex());
				}
				else if (rxGeo::isInner(ptArr, ept2) == Adesk::kTrue) {
					pLine2->upgradeOpen();
					pLine2->erase();
					rxEntity::createLine(spt1, spt2, pLine1->layer(), pLine1->colorIndex());
				}
			}
			// 첫번째 벽체의 시작점이 포함되는 경우
			else if (rxGeo::isInner(ptArr, spt1) == Adesk::kTrue) {
				pLine1->upgradeOpen();
				pLine1->erase();

				if (rxGeo::isInner(ptArr, spt2) == Adesk::kTrue) {
					pLine2->upgradeOpen();
					pLine2->erase();
					rxEntity::createLine(ept1, ept2, pLine1->layer(), pLine1->colorIndex());
				}
				else if (rxGeo::isInner(ptArr, ept2) == Adesk::kTrue) {
					pLine2->upgradeOpen();
					pLine2->erase();
					rxEntity::createLine(ept1, spt2, pLine1->layer(), pLine1->colorIndex());
				}
			}
			pLine1->close();
			pLine2->close();
		}

		pEnt1->close();
		pEnt2->close();
	}
}

