//Dimension Type 확인시 AcDbRotatedDimension인지 부터 확인한다....//
#include "stdafx.h"
#include "string.h"
#include "afxtempl.h"
#include "adslib.h"
#include "geassign.h"
#include "dbxutil.h"




/* - blocked by iknow
#include "extDxfLib.h"
#include "DimMainDlg.h"
#include "cvar.h"
#include "dimsetdlg.h"
#include "stdlib.h"
#include "math.h"
#include "afxtempl.h"
#include "layer.h"
#include "dimblk.h"
#include "dimmake.h"
*/


//struct _NameBuf {
//	ads_name ename;
//	double dist;
//};
//
//struct _NumBuf {
//	int type; //0 : 숫자   1 : 연산자
//	double data;
//};
//


CList<_NumBuf *, _NumBuf *> DimNumList;

bool dimBlockSet(ads_name& ename, TCHAR blk1[], TCHAR blk2[], int mode);	
	
extern _TCHAR* BLOCKNAME[4];
extern CDimMainDlg _DimMainDlg;



//////////////////////////DIMBLKCHANGE///////////////////////////
void DimBlkChangeFunc()
{
	ads_name sset;
	int success;
	struct resbuf *filter;
	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T("\n <*ERROR*> 필터를 생성하지 못하였습니다!\n"));	
		return;
	}
	ads_printf(_T("\n 반영할 치수선들을 선택하세요."));	
	success = ads_ssget(NULL, NULL, NULL, filter, sset);
	ads_relrb(filter);
	if(success!=RTNORM)	return;

	long length;
	if (ads_sslength(sset, (Adesk::Int32*)&length)!=RTNORM) {
		ads_fail(_T("\n <*ERROR*> 선택에서 오류가 발생하였습니다!\n"));	
		return;
	}

	AcDbObjectId dimId;
	AcDbObjectIdArray dimList;
	ads_name ename;
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<length; i++) {
		ads_ssname(sset, i, ename);
		acdbGetObjectId(dimId, ename);
		dimList.append(dimId);
	}

//	now. setDimblock.
	AcDbDimension* pDim;
	int len = dimList.length();
	for (i=0;i<len;i++) {
		if(acdbOpenObject(pDim, dimList.at(i), AcDb::kForWrite) == Acad::eOk)
		{
			if (_DimMainDlg.m_strArrow1==_T("ClosedFilled"))	
				_DimMainDlg.m_strArrow1 = _T(".");	
			if (_DimMainDlg.m_strArrow2==_T("ClosedFilled"))	
				_DimMainDlg.m_strArrow2 = _T(".");	
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_
			AcDbEntity* pEnt = AcDbEntity::cast(pDim);
			if(_DimMainDlg.m_bSameArrow) {
				setDimvar(pEnt, 173, 0, 0.0, NULL);		//-- by iknow... 2003.07.01 --//
				setDimvar(pEnt, 5, 0, 0.0, _DimMainDlg.m_strArrow1);
			} else {
				setDimvar(pEnt, 173, 1, 0.0, NULL);		//-- by iknow... 2003.07.01 --//
				setDimvar(pEnt, 6, 0, 0.0, _DimMainDlg.m_strArrow1);
				setDimvar(pEnt, 7, 0, 0.0, _DimMainDlg.m_strArrow2);
			}
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
			if(_DimMainDlg.m_bSameArrow) {				
				pDim->setDimsah(0);						//-- by iknow... 2003.07.01 --//
				pDim->setDimblk(_DimMainDlg.m_strArrow1);
			} else {
				pDim->setDimsah(1);						//-- by iknow... 2003.07.01 --//
				pDim->setDimblk1(_DimMainDlg.m_strArrow1);
				pDim->setDimblk2(_DimMainDlg.m_strArrow2);
			}
#endif
			pDim->close();
		}
	}
	ads_ssfree(sset);
}
//////////////////////////END DIMBLKCHANGE///////////////////////////

/*
// 이전 내용.
void DimBlkChange()
{	
	struct resbuf *filter;
	struct resbuf *rb, *ls, *block;
	ads_name ssname;
	int success;

	filter = ads_buildlist(RTDXF0, "DIMENSION", NULL);
	if (!filter) {
		ads_fail(" Create to filter.\n");
		return;
	}
	VarSetShort("OSMODE", 0);
	if (code) 
		success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	else success = ads_ssget("X", NULL, NULL, filter, ssname);
	ads_relrb(filter);
	if (success == RTCAN) return;
	
	long count;
	int dimindex;
	ads_name ename;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) 
		return;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);

		rb = ads_entget(ename);
		if (!rb) continue;
		ls = dxf(rb, 2); //get dimension block name
		if (!ls) {
			ads_relrb(rb);
			continue;
		}
		block = ads_tblsearch("BLOCK", ls->resval.rstring, 0);
		if (!block) {
			ads_relrb(rb);
			continue;
		}
		block = dxf(block, -2); 
		if (!ls) {
			ads_relrb(rb);
			continue;
		}
		ls = dxf(block, -2);  // get sub entity name 
		
		ads_name subname;
		ads_name_set(ls->resval.rlname, subname);
		struct resbuf *sbuf;
		dimindex = 1;
		do {
			sbuf = ads_entget(subname);
		    ls = dxf(sbuf, 0);  // get sub entity type 
			if (!_tcsicmp(ls->resval.rstring, _T("INSERT"))) { //dim block found	
				ls = dxf(sbuf, 2); //get dimdot block name
				_tcscpy(ls->resval.rstring, BLOCKNAME[_DimMainDlg.GetDimBlk(dimindex)]);	
				ads_entmod(sbuf);
				dimindex++;
			}
			ads_relrb(sbuf);
			if (dimindex > 2) break; //dim block change ok....
		} while (ads_entnext(subname, subname) == RTNORM);
		ads_relrb(rb);
		ads_entupd(ename);
	}
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
}
void DimBlkSelChange()
{
	dimblkchanging(1);  
}
void DimBlkAllChange()
{
	dimblkchanging(0);
}
void DimBlkChange()
{
	DimBlkSelChange();
}
*/

//////////////////////////DIMTEXTHOME///////////////////////////////
void dimtexthome(int code)
{
	struct resbuf *filter;
	ads_name ssname;
	int success;

	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return;
	}
	VarSetShort(_T("OSMODE"), 0);	
	if (code) 
		success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	else success = ads_ssget(_T("X"), NULL, NULL, filter, ssname);	
	ads_relrb(filter);
	if (success == RTCAN) return;
	
	long count;
	ads_name ename;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) 
		return;

	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbDimension *pDim;

	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			if (!ads_name_nil(ssname)) ads_ssfree(ssname);
			return;
		}
		if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
			if (!ads_name_nil(ssname)) ads_ssfree(ssname);
			return;
		}
		pDim = (AcDbDimension *)AcDbEntity::cast(pObj);

		if (pDim)	//문자만 이동 불가능하게 만든다 // added by iknow
		{
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_	
			pDim->useDefaultTextPosition();
			pDim->setTextRotation(0);
			setDimvar(pObj, 287, 3, 0.0, NULL);
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
			pDim->useDefaultTextPosition();
			pDim->setTextRotation(0);
			pDim->setDimtmove(0);
#endif
			pDim->close();
		}		
	}
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
}

void DimTextAll()
{
	dimtexthome(0);
}

void DimTextObject()
{
	dimtexthome(1);
}

void DimTextHomeFunc()
{
	//char ans[10], prompt[80];
    //int success;

    ads_printf(_T("\n>> Dimension Text Home..."));	

    //strcpy(ans, "Object");

    /*strcpy(prompt,"\n>> Select <O>bject/<A>ll ? <O> :");
    ads_initget(RSG_OTHER, "Object All");
    success = ads_getkword(prompt, ans);
    switch(success) {
        case RTCAN  : return;
        case RTNORM : break;
        default     : strcpy(ans, "Object"); break;
    }
    if (strcmpi(ans,"All") == 0) 
		DimTextAll();
	else*/ 

	DimTextObject();
}
//////////////////////////END DIMTEXTHOME///////////////////////////////

///////////////DIMUNION/////////////////////////////////////////////////
BOOL DimLineCount(AcDbObjectId objID, int &count)
{
	AcDbBlockTableRecord* pBTR=NULL;
	if (acdbOpenObject(pBTR, objID, AcDb::kForRead) != Acad::eOk) 
		return FALSE;
	AcDbBlockTableRecordIterator* pBI;
	pBTR->newIterator(pBI);
	for (count=0;!pBI->done(); pBI->step(Adesk::kTrue, Adesk::kTrue)) {
		AcDbEntity *pEnt;
		pBI->getEntity(pEnt, AcDb::kForRead, Adesk::kTrue);
		if (pEnt->isKindOf(AcDbLine::desc())) count++;
		pEnt->close();
	}
	delete pBI;
	if (pBTR->close() != Acad::eOk) return FALSE;
	return TRUE;
}

bool isIntersect(AcGePoint3d pt1, AcGePoint3d pt2,
				 AcGePoint3d dimpt, AcGePoint3d pt3, AcGePoint3d pt4)
{
	double radian1, radian2;
	//치수보조선의 각도를 구한다.
	radian1 = ads_angle(asDblArray(pt2), asDblArray(dimpt));
	radian2 = ads_angle(asDblArray(pt1), asDblArray(pt2));
	double dist = pt1.distanceTo(pt2);
	ads_point mpt1, mpt2, intpt;
	ads_polar(asDblArray(pt1), radian2, dist/2, mpt1);
	ads_polar(mpt1, radian1, dist*100, mpt2);
	//치수선이 위에 있는것이라면 아래로도 좌표가 진행이 되어야..
	radian1 = RTD(radian1) - 180;
	if (radian1 < 0) radian1+=360;
	radian1 = DTR(radian1);
	ads_polar(mpt1, radian1, dist*100, mpt1);
	
	int success = ads_inters(mpt1, mpt2, asDblArray(pt3), asDblArray(pt4),
		1/*선상의 교점을 구하는 옵션*/, intpt);
	if (success == RTNORM) return true;
	return false;
}

void DimUnionFunc()
{
	struct resbuf *filter;
	ads_name ssname;
	int success;

	ads_printf(_T("\n>> Dimension Union..."));	
	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return;
	}
	VarSetShort(_T("OSMODE"), 0);	
	success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	if (success == RTCAN) return;

	long count;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) 
		return;

	if (count == 1) return;

	//변화가 없을때까지 Dimension Union을 실행한다.
	//Dimension 하나를 추출하고 이 개체를 제외한 다른 개체와
	//비교하여 하나라도 점이 일치하면 Union을 실행하고
	//다시 초기화하여 첨부터 돌린다.
	BOOL change;
	int nCode;
	AcDbObjectId objId1, objId2;
	AcDbEntity *pObj1, *pObj2;
	AcDbRotatedDimension *pRoDim1, *pRoDim2;
	AcDbAlignedDimension *pAliDim1, *pAliDim2;
	int i, j;
	ads_name ename1, ename2;
	AcGePoint3d spt, ept, pt1, pt2;

	do {
		change = FALSE;
		for (i=0; i<count; i++) {
			ads_ssname(ssname, i, ename1);
			if (acdbGetObjectId(objId1, ename1) != Acad::eOk) {
				if (!ads_name_nil(ssname)) ads_ssfree(ssname);
				return;
			}
			if (acdbOpenObject(pObj1, objId1, AcDb::kForWrite) != Acad::eOk) {
				if (!ads_name_nil(ssname)) ads_ssfree(ssname);
				return;
			}
			//Rotated, Horizontal, or vertical
			if (pObj1->isKindOf(AcDbRotatedDimension::desc())) nCode = 0; 
			else if (pObj1->isKindOf(AcDbAlignedDimension::desc())) nCode = 1; //Align
			else { //Not line type
				ads_ssdel(ename1, ssname); //선택 개체들로부터 제외
				count--;
				i--;
				pObj1->close();
				continue;
			}
			//////////////////////////////////////////
			for (j=0; j<count; j++) {
				ads_ssname(ssname, j, ename2);
				if (acdbGetObjectId(objId2, ename2) != Acad::eOk) {
					if (!ads_name_nil(ssname)) ads_ssfree(ssname);
					pObj1->close();
					return;
				}
				if (objId1 == objId2) continue;
				if (acdbOpenObject(pObj2, objId2, AcDb::kForWrite) != Acad::eOk) {
					if (!ads_name_nil(ssname)) ads_ssfree(ssname);
					pObj1->close();
					return;
				}
				//Rotated, Horizontal, or vertical
				if (pObj1->isKindOf(AcDbRotatedDimension::desc())) {
					if (nCode != 0) {
						pObj2->close();
						continue; //Type not equal
					}
				} else if (pObj1->isKindOf(AcDbAlignedDimension::desc())) {
					if (nCode != 1) {
						pObj2->close();
						continue; //Align.. Type Not equal
					}
				} else { //Not line type
					ads_ssdel(ename2, ssname); //선택 개체들로부터 제외
					count--;
					j--;
					pObj2->close();
					continue;
				}
				/////////////////////Dimension Information Change////////////////////
				if (nCode) { //Align Dimension//////////////////////////
					pAliDim1 = (AcDbAlignedDimension *)AcDbEntity::cast(pObj1);
					pAliDim2 = (AcDbAlignedDimension *)AcDbEntity::cast(pObj2);
					//일치하는 점이 없다면..
					if (pAliDim1->xLine1Point() != pAliDim2->xLine1Point() &&
						pAliDim1->xLine1Point() != pAliDim2->xLine2Point() &&
						pAliDim1->xLine2Point() != pAliDim2->xLine1Point() &&
						pAliDim1->xLine2Point() != pAliDim2->xLine2Point()) {
						pObj2->close();
						continue;
					}
					//한쪽 치수선에서 치수선 중앙을 관통하는 직교선을 구해서
					//이 선이 다른 치수선의 양 point가 이루는 선상에 교점을
					//가진다면 중첩된 치수선으로 간주하고 합치지 않는다.
					bool exist1 = isIntersect(pAliDim1->xLine1Point(), 
						pAliDim1->xLine2Point(), pAliDim1->dimLinePoint(),
						pAliDim2->xLine1Point(), pAliDim2->xLine2Point());
					bool exist2 = isIntersect(pAliDim2->xLine1Point(), 
						pAliDim2->xLine2Point(), pAliDim2->dimLinePoint(),
						pAliDim1->xLine1Point(), pAliDim1->xLine2Point());
					if (exist1 || exist2) { //중첩된 치수선으로 확인되면...
						pObj2->close();
						continue;
					}
					/////////////////////////////////////////////////////////////////////

					//새로운 시작점과 끝점을 추출
					if (pAliDim1->xLine1Point() == pAliDim2->xLine1Point()) {
						spt = pAliDim1->xLine2Point();
						ept = pAliDim2->xLine2Point();
					} else if (pAliDim1->xLine1Point() == pAliDim2->xLine2Point()) {
						spt = pAliDim1->xLine2Point();
						ept = pAliDim2->xLine1Point();
					} else if (pAliDim1->xLine2Point() == pAliDim2->xLine1Point()) {
						spt = pAliDim1->xLine1Point();
						ept = pAliDim2->xLine2Point();
					} else if (pAliDim1->xLine2Point() == pAliDim2->xLine2Point()) {
						spt = pAliDim1->xLine1Point();
						ept = pAliDim2->xLine1Point();
					}

					//Block의 치수선들의 Line 수를 카운트 하여
					//많은 Line을 가진 치수선을 남긴다.
					//이유 : 그렇지 않을 경우 치수 합기능 후에 한쪽 보조선이 없을수 있다.cdb
					//새로운 좌표로 셋팅한다.
					int count1, count2;
					if (DimLineCount(pRoDim1->dimBlockId(), count1) == FALSE) {
						if (!ads_name_nil(ssname)) ads_ssfree(ssname);
						pObj1->close();
						pObj2->close();
						return;
					}
					if (DimLineCount(pRoDim2->dimBlockId(), count2) == FALSE) {
						if (!ads_name_nil(ssname)) ads_ssfree(ssname);
						pObj1->close();
						pObj2->close();
						return;
					}
					AcGePoint3d tmppd;
					ads_name tmpname;
					if (count1 < count2) { //pObj1과 pObj2를 서로 바꾼다.
						pObj1->close();
						pObj2->close();
						//3d point change
						tmppd.set(spt.x, spt.y, spt.z);
						spt.set(ept.x, ept.y, ept.z);
						ept.set(tmppd.x, tmppd.y, tmppd.z);
						//Name var change
						ads_name_set(ename1, tmpname); 
						ads_name_set(ename2, ename1);
						ads_name_set(tmpname, ename2);
						//reopen
						acdbGetObjectId(objId1, ename1);
						acdbOpenObject(pObj1, objId1, AcDb::kForWrite);
						acdbGetObjectId(objId2, ename2);
						acdbOpenObject(pObj2, objId2, AcDb::kForWrite);
	
						pAliDim1 = (AcDbAlignedDimension *)AcDbEntity::cast(pObj1);
						pAliDim2 = (AcDbAlignedDimension *)AcDbEntity::cast(pObj2);
					}
					///////////////////////////////////////////////////////////

					//새로운 좌표로 셋팅한다.
					pAliDim1->setXLine1Point(spt);
					pAliDim1->setXLine2Point(ept);
					pAliDim1->setDimensionText(_T("")); //문자가 들어있다면 제거.	
					pAliDim1->useDefaultTextPosition();
					ads_ssdel(ename2, ssname); //합쳐진 개체 선택집합에서 삭제
					if (pObj2->erase() != Acad::eOk) {
						if (!ads_name_nil(ssname)) ads_ssfree(ssname);
						pObj1->close();
						pObj2->close();
						return;
					}
					change = TRUE; //변화 발생
					count--;
					j--;
				} else { //Rotated, Horizontal, or Vertical Dimension////////////////
					pRoDim1 = (AcDbRotatedDimension *)AcDbEntity::cast(pObj1);
					pRoDim2 = (AcDbRotatedDimension *)AcDbEntity::cast(pObj2);
					//일치하는 점이 없다면..
					if (pRoDim1->xLine1Point() != pRoDim2->xLine1Point() &&
						pRoDim1->xLine1Point() != pRoDim2->xLine2Point() &&
						pRoDim1->xLine2Point() != pRoDim2->xLine1Point() &&
						pRoDim1->xLine2Point() != pRoDim2->xLine2Point()) {
						pObj2->close();
						continue;
					}
					//한쪽 치수선에서 치수선 중앙을 관통하는 직교선을 구해서
					//이 선이 다른 치수선의 양 point가 이루는 선상에 교점을
					//가진다면 중첩된 치수선으로 간주하고 합치지 않는다.
					bool exist1 = isIntersect(pRoDim1->xLine1Point(), 
						pRoDim1->xLine2Point(), pRoDim1->dimLinePoint(),
						pRoDim2->xLine1Point(), pRoDim2->xLine2Point());
					bool exist2 = isIntersect(pRoDim2->xLine1Point(), 
						pRoDim2->xLine2Point(), pRoDim2->dimLinePoint(),
						pRoDim1->xLine1Point(), pRoDim1->xLine2Point());
					if (exist1 || exist2) { //중첩된 치수선으로 확인되면...
						pObj2->close();
						continue;
					}
					/////////////////////////////////////////////////////////////////////
					
					//새로운 시작점과 끝점을 추출
					if (pRoDim1->xLine1Point() == pRoDim2->xLine1Point()) {
						spt = pRoDim1->xLine2Point();
						ept = pRoDim2->xLine2Point();
					} else if (pRoDim1->xLine1Point() == pRoDim2->xLine2Point()) {
						spt = pRoDim1->xLine2Point();
						ept = pRoDim2->xLine1Point();
					} else if (pRoDim1->xLine2Point() == pRoDim2->xLine1Point()) {
						spt = pRoDim1->xLine1Point();
						ept = pRoDim2->xLine2Point();
					} else if (pRoDim1->xLine2Point() == pRoDim2->xLine2Point()) {
						spt = pRoDim1->xLine1Point();
						ept = pRoDim2->xLine1Point();
					}
					//Block의 치수선들의 Line 수를 카운트 하여
					//많은 Line을 가진 치수선을 남긴다.
					//이유 : 그렇지 않을 경우 치수 합기능 후에 한쪽 보조선이 없을수 있다.
					//새로운 좌표로 셋팅한다.
					int count1, count2;
					if (DimLineCount(pRoDim1->dimBlockId(), count1) == FALSE) {
						if (!ads_name_nil(ssname)) ads_ssfree(ssname);
						pObj1->close();
						pObj2->close();
						return;
					}
					if (DimLineCount(pRoDim2->dimBlockId(), count2) == FALSE) {
						if (!ads_name_nil(ssname)) ads_ssfree(ssname);
						pObj1->close();
						pObj2->close();
						return;
					}
					AcGePoint3d tmppd;
					ads_name tmpname;
					if (count1 < count2) { //pObj1과 pObj2를 서로 바꾼다.
						pObj1->close();
						pObj2->close();
						//3d point change
						tmppd.set(spt.x, spt.y, spt.z);
						spt.set(ept.x, ept.y, ept.z);
						ept.set(tmppd.x, tmppd.y, tmppd.z);
						//Name var change
						ads_name_set(ename1, tmpname); 
						ads_name_set(ename2, ename1);
						ads_name_set(tmpname, ename2);
						//reopen
						acdbGetObjectId(objId1, ename1);
						acdbOpenObject(pObj1, objId1, AcDb::kForWrite);
						acdbGetObjectId(objId2, ename2);
						acdbOpenObject(pObj2, objId2, AcDb::kForWrite);

						pRoDim1 = (AcDbRotatedDimension *)AcDbEntity::cast(pObj1);
						pRoDim2 = (AcDbRotatedDimension *)AcDbEntity::cast(pObj2);
					}
					///////////////////////////////////////////////////////////

					pRoDim1->setXLine1Point(spt);
					pRoDim1->setXLine2Point(ept);
					pRoDim1->setDimensionText(_T("")); //문자가 들어있다면 제거.	
					pRoDim1->useDefaultTextPosition();
					ads_ssdel(ename2, ssname); //합쳐진 개체 선택집합에서 삭제
					if (pObj2->erase() != Acad::eOk) {
						if (!ads_name_nil(ssname)) ads_ssfree(ssname);
						pObj1->close();
						pObj2->close();
						return;
					}
					change = TRUE; //변화 발생
					count--;
					j--;
				}
				/////////////////////End Dimension Information Change////////////////////
				if (pObj2) pObj2->close();
			}
			pObj1->close();
		}
	} while (change);
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
}
///////////////END DIMUNION/////////////////////////////////////////////////

BOOL StrParsing(TCHAR * str, double &data, CList<_NumBuf*, _NumBuf*> &DL)	
{
	TCHAR word[16]=_T("\0");	//modified by iknow	
//	char* word="\0";	
	int index;
	_NumBuf *NB = NULL;
	double bufdata;
	bool mul;

	DL.RemoveAll();
	//숫자 및 수식 추출 작업
	index = 0;
	while (*str) {
		if ((*str >= _T('0') && *str <= _T('9')) || *str == _T('.')) { // 숫자일경우???	
			*(word+index) = *str;
			index++;
		}
		else {
			*(word+index) = _T('\0');	
			index = 0;
			if (*word) {
				NB = new(_NumBuf);
				NB->type = 0;
				NB->data = _tstof(word);
				DL.AddTail(NB);
			}
			if (*str == _T('*')) {	
				NB = new(_NumBuf);
				NB->type = 1;
				DL.AddTail(NB);
			}
		}
		str++;
	}

	*(word+index) = _T('\0');	
	if (*word) { //Last Data
		NB = new(_NumBuf);
		NB->type = 0;
		NB->data = _tstof(word);
		DL.AddTail(NB);
	}

	//합산 작업
	data = 0;
	if (!DL.GetCount()) return true;
	POSITION pos=DL.GetHeadPosition();
	mul = false;
	bufdata = -1;
	while (pos) {
		NB = (_NumBuf *)DL.GetNext(pos);
		if (NB->type == 1) {
			if (mul) 
				return false; //연산자 중복
			mul = true; //연산자 등장
			if (bufdata == -1) 
				return false; //앞에 숫자 없음. 수식 오류
		} else if (bufdata != -1) {
			if (mul) {
				data += bufdata*NB->data;
				bufdata = -1;
				mul = false;
			} else {
				data += bufdata;
				bufdata = NB->data;
			}
		} else bufdata = NB->data;
	}
	if (bufdata != -1) {
		if (mul) return false; //수식이 끝나지 않았음.
		data += bufdata;
	}
	return true;
}

void DimDivideFunc()
{
	ads_name ename;
	int success;
	ads_point pt;
	TCHAR result[150];
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbRotatedDimension *pRoDim=NULL;
	AcDbAlignedDimension *pAliDim=NULL;
	int kind;
	
	ads_printf(_T("\n>> Dimension Divide..."));	
	VarSetShort(_T("OSMODE"), 0);	
	while(1) {
		success = EntSel(NULL, ename, pt);
		if (success != RTNORM) return;
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("<*ERROR*> retrieving object id.\n"));	
			return;
		}
		if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("<*ERROR*> opening object for write.\n"));	
			return;
		}
		if (pObj->isKindOf(AcDbRotatedDimension::desc())) {
			kind = 0;
			break;
		}
		if (pObj->isKindOf(AcDbAlignedDimension::desc())) {
			kind = 1;
			break;
		}
		ads_printf(_T("\n<*ERROR*> Select linear dimension."));	
		pObj->close();
	}
	if (kind) 
		pAliDim = AcDbAlignedDimension::cast(pObj);
	else 
		pRoDim = AcDbRotatedDimension::cast(pObj);

	if (pRoDim == NULL && pAliDim == NULL) { //둘중의 하나라도 캐스팅이 안되었다면.
		ads_printf(_T("\n<*ERROR*> Casting..."));	
		pObj->close();
		return;
	}
	CString str;
	//save original text data whether text is null or not

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_	// 14용 일때.
	if (kind) 
		str =  pAliDim->dimensionText();	
	else 
		str =  pRoDim->dimensionText();	

	if (!str.IsEmpty()) {
		ads_printf(_T("\n<*ERROR*> Not numeric dimension..."));	
		pObj->close();
		return;
	}

	double dist;	//	modified by iknow
	ads_point tpt1, tpt2, ipt;

	if (kind)
	{
		dist = ads_distance(asDblArray(pAliDim->xLine1Point()),
							asDblArray(pAliDim->xLine2Point()));
	}
	else
	{
		AcGePoint3d p1 = pRoDim->xLine1Point();
		AcGePoint3d p2 = pRoDim->xLine2Point();		
		ads_polar(asDblArray(pRoDim->xLine1Point()), pRoDim->rotation(), 1, tpt1);
		ads_polar(asDblArray(pRoDim->xLine2Point()), pRoDim->rotation() + DTR(90), 1, tpt2);
		ads_inters(asDblArray(pRoDim->xLine1Point()), tpt1, 
			asDblArray(pRoDim->xLine2Point()), tpt2, 0, ipt);
		dist = ads_distance(asDblArray(pRoDim->xLine1Point()), ipt);
	}

//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_

	double dist;
	if (kind) 
		pAliDim->measurement(dist);
	else
		pRoDim->measurement(dist);

#endif

/*
	AcDbObjectId blockId;
	AcDbBlockTableRecord* pBTR=NULL;

	if (kind)
		blockId = pAliDim->dimBlockId();
	else blockId = pRoDim->dimBlockId();
	if (acdbOpenObject(pBTR, blockId, AcDb::kForRead) != Acad::eOk) {
		pObj->close();
		return;
	}
	AcDbBlockTableRecordIterator* pBI;
	pBTR->newIterator(pBI);
	char *text=NULL;
	for (;!pBI->done(); pBI->step(Adesk::kTrue, Adesk::kTrue)) {
		AcDbEntity *pEnt;
		pBI->getEntity(pEnt, AcDb::kForRead, Adesk::kTrue);
		if (pEnt->isKindOf(AcDbMText::desc())) {
			AcDbMText *pMText;
			pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
			text = pMText->contents(); //please free [text] var
			pEnt->close();
			break;
		}
		pEnt->close();
	}
	delete pBI;
	pBTR->close();
	//////////////////////////////////////////////////////////////
	//다음 루틴은 R15에서 삭제됨... 내용이 없어졌음.
	//for (int i=0; i<4; i++) //  [   \A1;  ] 값을 걸러낸다.
	//	*(text+i) = ' ';
	int i;
	for (i=0; i<4; i++) // added by iknow	.. 뭐가 삭제 됐지???
		*(text+i) = ' ';
	int length = strlen(text);
	for (i=0; i<length; i++) {
		if (*(text+i) == ',') {
			for (int j=i; j<length-1; j++)
				*(text+j) = *(text+j+1);
			*(text+length-1) = '\0';
			length--;
		}
	}
	double dist = atof(text); //Dimension 의 길이값
	delete text;
*/
	CString prompt;
	prompt.Format(_T("\n분할 치수 입력 [ex)500*4,200,300] <길이 %.4lf>: "), dist);	

	//0 : blank = enter
	success = ads_getstring(0, prompt, result);
	if (success != RTNORM) {
		pObj->close();
		return;
	}

	if (_tcslen(result) == 0) {	
		pObj->close();
		return;
	}
	//가져온 문자열들을 분석한다.
	double sum, orgdist=dist;
	if (!StrParsing(result, sum, DimNumList)) {
		ads_printf(_T("\n<*ERROR*> 잘못 입력 하였습니다."));	
		pObj->close();
		return;
	}

	dist = dist-sum;
	if (dist > 0.0001) { //입력값이 원래보다 작으면 나머지 자동 처리..
		_NumBuf *NB = new(_NumBuf);
		NB->type = 0;
		NB->data = dist;
		DimNumList.AddTail(NB);	
	} else if (dist != 0) { //입력값이 원래보다 크다...
		CString msg;
		msg.Format(_T("\n<*ERROR*> 입력값 합이 기존보다 많습니다.(%lf)"), sum);	
		ads_printf(msg.GetBuffer(msg.GetLength()));
		pObj->close();
		return;
	}

	///////////////Create Divide Dimension/////////////////////////////////
	AcGePoint3d spt, ept, dimpt, basept;
	double rotate;
	
	if (kind) {
		spt = pAliDim->xLine1Point();
		ept = pAliDim->xLine2Point();
		dimpt = pAliDim->dimLinePoint();
//		pAliDim->erase();	//-- by iknow... 2003.06.30 --// 생성된 객체에 속성 복사후 삭제.
		pAliDim->close();
	} else {
		spt = pRoDim->xLine1Point();
		ept = pRoDim->xLine2Point();
		dimpt = pRoDim->dimLinePoint();
		rotate = pRoDim->rotation();
//		pRoDim->erase();	//-- by iknow... 2003.06.30 --// 생성된 객체에 속성 복사후 삭제.
		pRoDim->close();
	}
	//두 점이 이루는 각을 구한다. 
	double angle = ads_angle(asDblArray(spt), asDblArray(ept)); 
	//치수선이 이루는 각을 구한다.
	//치수선의 dimpoint는 2번째 점과 직교를 이룬다. 
	double dimlineangle;
	if (ept == dimpt) dimlineangle = 0;
	else {
		dimlineangle = ads_angle(asDblArray(ept), asDblArray(dimpt));
		dimlineangle = RTD(dimlineangle) - 90;
		if (dimlineangle < 0) dimlineangle += 360;
		dimlineangle = DTR(dimlineangle);
	}
	////////////////////////////////////////////////

	_NumBuf *NB = NULL;
	POSITION pos = DimNumList.GetHeadPosition();
	int count = 1;
	double data;
	basept.set(spt.x, spt.y, spt.z);
	sum = 0;
	AcDbObjectId idTmp;	//-- by iknow... 2003.05.20 --//
	while (pos) {
		NB = DimNumList.GetNext(pos);
		if (!NB->type)
		{ 
			data = NB->data;
			sum += data;
			if (kind)	//Aligned
			{
				if (orgdist == sum) 
					idTmp = DimensionMake(basept, ept, dimpt, dimlineangle);//-- by iknow... 2003.05.20 --//
//					DimensionMake(basept, ept, dimpt, dimlineangle);
				else
					idTmp = DimensionMake(basept, angle, data, dimpt, dimlineangle);//-- by iknow... 2003.05.20 --//
//					DimensionMake(basept, angle, data, dimpt, dimlineangle);
			} 
			else
			{
				if (orgdist == sum)
					idTmp = DimensionMake(basept, ept, dimpt, dimlineangle);//-- by iknow... 2003.05.20 --//
//					DimensionMake(basept, ept, dimpt, dimlineangle);
				else
					idTmp = DimensionMake(basept, angle, data, dimpt, rotate, dimlineangle);//-- by iknow... 2003.05.20 --//
//					DimensionMake(basept, angle, data, dimpt, rotate, dimlineangle);
			}
			//-- by iknow... 2003.07.04 --//	생성된 객체마다 속성 복사.
			copyDimensionVar(idTmp, objId);
		}
		else
		{
			NB = DimNumList.GetNext(pos);
			count = (int)NB->data;
			for (int i=0; i<count-1; i++) {
				sum += data;
				if (kind)	//Aligned
				{
					if (orgdist == sum)
						idTmp = DimensionMake(basept, ept, dimpt, dimlineangle);//-- by iknow... 2003.05.20 --//
//						DimensionMake(basept, ept, dimpt, dimlineangle);
					else
						idTmp = DimensionMake(basept, angle, data, dimpt, dimlineangle);//-- by iknow... 2003.05.20 --//
//						DimensionMake(basept, angle, data, dimpt, dimlineangle);
				}
				else
				{
					if (orgdist == sum)
						idTmp = DimensionMake(basept, ept, dimpt, dimlineangle);//-- by iknow... 2003.05.20 --//
//						DimensionMake(basept, ept, dimpt, dimlineangle);
					else
						idTmp = DimensionMake(basept, angle, data, dimpt, rotate, dimlineangle);//-- by iknow... 2003.05.20 --//
//						DimensionMake(basept, angle, data, dimpt, rotate, dimlineangle);
				}
				//-- by iknow... 2003.07.04 --// for loop 위치착오로.. 버그 수정.
				copyDimensionVar(idTmp, objId);
			}
		}
	}
//-- by iknow... 2003.06.30 --//	나눠지기 전 객체 삭제...
	if (acdbOpenObject(pObj, objId, AcDb::kForWrite)==Acad::eOk)	{
		pObj->erase();
		pObj->close();
	}
	////////////////////////////////////////////////////////////////
}
///////////////END DIMDIVIDE//////////////////////////////////////////////////

///////////////DIMTEXTMODIFY//////////////////////////////////////////////////
void DimTextModify()
{
	ads_name ename;
	int success;
	ads_point pt;
	_TCHAR result[150];
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbDimension *pDim;
	
	ads_printf(_T("\n>> Dimension Text Modify..."));	
	VarSetShort(_T("OSMODE"), 0);	
	while(1) {
		success = EntSel(NULL, ename, pt);
		if (success != RTNORM) return;
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("Error retrieving object id.\n"));	
			return;
		}
		if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("Error opening object for write.\n"));	
			return;
		}
		if (pObj->isKindOf(AcDbDimension::desc()))
			break;
		ads_printf(_T("\n<*ERROR*> 치수선을 선택하십시요."));	
		pObj->close();
	}
	
	pDim = (AcDbDimension *)AcDbEntity::cast(pObj);
	if (pDim == NULL) {
		ads_printf(_T("\n<*ERROR*> fail to cast..."));	
		pObj->close();
		return;
	}

	TCHAR input[3];	

	ads_initget(0, _T("N R"));	
	success = ads_getkword(_T("\n치수선 복구(R)/<새 글(N)>: "), input);		
	if(success == RTCAN) {
		pObj->close();
		return;
	}
	if(success != RTNORM) 
		_tcscpy(input, _T("N"));	
	if (_tcsicmp(input, _T("N"))==0) { //New Text	
		success = ads_getstring(1, _T("\n글자 입력: "), result);	
		if (success != RTNORM) {
			pObj->close();
			return;
		}
		pDim->setDimensionText(result);
	} else { //Restore dimension
		pDim->setDimensionText(_T(""));	
	}
	pDim->close();
}
///////////////END DIMTEXTMODIFY//////////////////////////////////////////////////

void DimTextChangeFunc()
{
	ads_name ename, ssname;
	int success;
	TCHAR input[3], result[130];	
	
	ads_printf(_T("\n>> Dimension Text Modify..."));	

	struct resbuf *filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return;
	}
	VarSetShort(_T("OSMODE"), 0);	
	success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	if (success == RTCAN || success == RTERROR) return;

	ads_initget(0, _T("N R"));	
	success = ads_getkword(_T("\n치수선 복구(R)/<새 글(N)>: "), input);		
	if (success == RTCAN || success == RTERROR) return;
	else if (success != RTNORM) _tcscpy(input, _T("N"));	

	if (_tcsicmp(input, _T("N"))==0) { // New Text	
		success = ads_getstring(1, _T("\n글자 입력: "), result);	
		if (success != RTNORM) return;
	}
	else _tcscpy(result, _T("")); // Retrieve Default Text	

	int i=0;
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbDimension *pDim;

	while (ads_ssname(ssname, i++, ename) == RTNORM) {
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("Error retrieving %d th object id.\n"), i);	
			continue;
		}
		if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("Error opening %d th object for write.\n"), i);	
			continue;
		}
		pDim = (AcDbDimension *)AcDbEntity::cast(pObj);
		if (pDim == NULL) {
			ads_printf(_T("\n<*ERROR*> fail to cast %d th entity"), i);	
			pObj->close();
			continue;
		}

		pDim->setDimensionText(result);

		pDim->close();
	}

	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
}
// made by lado - 2002/03/21

///////////////DIMTEXTMOVE//////////////////////////////////////////////////
void DimTextMoveFunc()
{
//----- iknow 수정버전 -----//
	ads_printf(_T("\n>> Dimension Text Move..."));	
	VarSetShort(_T("OSMODE"), 0);	

	ads_name ename;
	int success;
	ads_point pt;
	AcDbObjectId objId;
	AcDbEntity *pObj;

	while(1) // ryu code -> 연속 수정이 가능하게 하기 위해 추가
	{
		while(1) {
			success = EntSel(NULL, ename, pt);
			if (success != RTNORM) return;
			if (acdbGetObjectId(objId, ename) != Acad::eOk) {
				ads_printf(_T("<*ERROR*> retrieving object id.\n"));	
				return;
			}
			if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) {
				ads_printf(_T("<*ERROR*> opening object for write.\n"));	
				return;
			}
			if (pObj->isKindOf(AcDbDimension::desc()))
				break;
			ads_printf(_T("\n<*WARNING*> 치수선을 선택하십시요."));	
			pObj->close();
		}

	//-- by iknow... 2004.12.13 --//	refactoring...
	#ifdef _ACR14
	//#if _R14_
		setDimvar(pObj, 287, 5, 0.0, NULL);

	//-- by iknow... 2004.12.13 --//	refactoring...
	#else
	//#elif _R15_
		AcDbDimension *pDim = AcDbDimension::cast(pObj);
		if (pDim == NULL) {
			ads_printf(_T("\n<*ERROR*> fail to cast.."));	
			pObj->close();
			return;
		}
		pDim->setDimtmove(2);	//!!! 2000 이상에서만
	#endif
		pObj->close();

	//-- by iknow... 2007.5.3 --//
		ads_command(RTSTR, _T("DIMTEDIT"), RTENAME, ename, RTSTR, _T("\\"), RTNONE);	
	}

	//ads_name ename;
	//int success;
	//ads_point pt;
	//AcDbObjectId objId;
	//AcDbEntity *pObj;
	//AcDbDimension *pDim;

//	ads_printf("\n>> Dimension Text Move...");
//	VarSetShort("OSMODE", 0);



	//////////////Dimension 가져오기/////////////////////////
	//다음의 JIG를 이용한 함수는 Ortho나 OSnap이 먹지 않는다.
	//해서 DimTEdit명령어로 대치한다.
	/*AcDbObjectId blockId;
	AcDbBlockTableRecord* pBTR=NULL;

	blockId = pDim->dimBlockId();
	if (acdbOpenObject(pBTR, blockId, AcDb::kForRead) != Acad::eOk) {
		pObj->close();
		return;
	}
	pDim->close();	

	AcDbBlockTableRecordIterator* pBI;
	pBTR->newIterator(pBI);
	AcGePoint3d textpt;
	bool endloop = true;
	for (;!pBI->done(); pBI->step(Adesk::kTrue, Adesk::kTrue)) {
		AcDbEntity *pEnt;
		pBI->getEntity(pEnt, AcDb::kForWrite, Adesk::kTrue);
		if (pEnt->isKindOf(AcDbMText::desc())) {
			DimTextMoveJig *TextMove;
			TextMove = new DimTextMoveJig((AcDbMText *)AcDbEntity::cast(pEnt));
			TextMove->doIt();
			textpt = TextMove->getPoint();
			delete TextMove;
			pEnt->close();
			endloop = false;
			break;
		}
		pEnt->close();
	}
	delete pBI;
	pBTR->close();
	if (endloop) {
		ads_printf("\n<*ERROR*> fail to find text entity in block table.");
		return;
	}
	//////////////////////////////////////////////////////////////
	acdbGetObjectId(objId, ename);
	acdbOpenObject(pObj, objId, AcDb::kForWrite);
	pDim = (AcDbDimension *)AcDbEntity::cast(pObj);
	pDim->setTextPosition(textpt);
	pDim->close();*/
	//ads_command(RTSTR, "DIMTEDIT", RTENAME, ename, 0);

}
///////////////END DIMTEXTMOVE//////////////////////////////////////////////////


/*	- blocked by iknow

///////////////DIMENTITYRESET//////////////////////////////////////////////////
//Dim Text Height, Dot Block Size, Dim Line Space(위의 치수선과의 간격 조정.)
bool dimrecreate(ads_name& ssname, long count, int option)
{
	AcDbObjectId objId, makeId;
	AcDbEntity *pObj;
	AcDbRotatedDimension *pRoDim;
	AcDbAlignedDimension *pAliDim;
	AcDb2LineAngularDimension *p2LADim;
	AcDb3PointAngularDimension *p3PADim;
	AcDbDiametricDimension *pDiaDim;
	AcDbRadialDimension *pRadDim;
	AcDbOrdinateDimension *pOrdDim;
	int i;
	ads_name ename, makename;
	AcGePoint3d spt, ept, pt1, pt2;
	char blk1[100], blk2[100];

	//지우고 새로이 생성한다.
	for (i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		blk2[0] = blk1[0] = '\0'; 
		if (!dimBlockSet(ename, blk1, blk2, 0)) continue;//get dimblock name
		if (acdbGetObjectId(objId, ename) != Acad::eOk) 
			return false;
		if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) 
			return false;
		if (pObj->isKindOf(AcDbRotatedDimension::desc())) {
			pRoDim = (AcDbRotatedDimension *)AcDbEntity::cast(pObj);
			makeId = DimensionMake(pRoDim->xLine1Point(), pRoDim->xLine2Point(),
				pRoDim->dimLinePoint(), pRoDim->rotation());
			DimensionInfoCopy((AcDbDimension *)pRoDim, makeId, true);
		} else if (pObj->isKindOf(AcDbAlignedDimension::desc())) {
			pAliDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
			makeId = DimensionMake(pAliDim->xLine1Point(), pAliDim->xLine2Point(),
				pAliDim->dimLinePoint());
			DimensionInfoCopy((AcDbDimension *)pAliDim, makeId, true);
		} else if (pObj->isKindOf(AcDb2LineAngularDimension::desc())) {
			p2LADim = (AcDb2LineAngularDimension *)AcDbEntity::cast(pObj);
			makeId = DimensionMake2L(p2LADim->arcPoint(), p2LADim->xLine1Start(),
				p2LADim->xLine1End(), p2LADim->xLine2Start(), p2LADim->xLine2End());
			DimensionInfoCopy((AcDbDimension *)p2LADim, makeId, false);
		} else if (pObj->isKindOf(AcDb3PointAngularDimension::desc())) {
			p3PADim = (AcDb3PointAngularDimension *)AcDbEntity::cast(pObj);
			makeId = DimensionMake3P(p3PADim->arcPoint(), p3PADim->centerPoint(),
				p3PADim->xLine1Point(), p3PADim->xLine2Point());
			DimensionInfoCopy((AcDbDimension *)p3PADim, makeId, false);
		} else if (pObj->isKindOf(AcDbDiametricDimension::desc())) {
			pDiaDim = (AcDbDiametricDimension *)AcDbEntity::cast(pObj);
			makeId = DimensionMakeDia(pDiaDim->chordPoint(), pDiaDim->farChordPoint(),
							pDiaDim->leaderLength());
			DimensionInfoCopy((AcDbDimension *)pDiaDim, makeId, false);
		} else if (pObj->isKindOf(AcDbRadialDimension::desc())) {
			pRadDim = (AcDbRadialDimension *)AcDbEntity::cast(pObj);
			makeId = DimensionMakeRad(pRadDim->center(), pRadDim->chordPoint(),
							pRadDim->leaderLength());
			DimensionInfoCopy((AcDbDimension *)pRadDim, makeId, false);
		} else if (pObj->isKindOf(AcDbOrdinateDimension::desc())) {
			pOrdDim = (AcDbOrdinateDimension *)AcDbEntity::cast(pObj);
			makeId = DimensionMakeOrd(pOrdDim->definingPoint(), pOrdDim->isUsingXAxis(),
				pOrdDim->isUsingYAxis(), pOrdDim->leaderEndPoint(),
				pOrdDim->origin());
			DimensionInfoCopy((AcDbDimension *)pOrdDim, makeId, false);
		}
		if (option) {
			if (acdbGetAdsName(makename, makeId) == Acad::eOk) {
				dimBlockSet(makename, blk1, blk2, 1);//change dimblock name
			}
		}
		pObj->erase();
		pObj->close();
	}
	return true;
}

//선형 치수선만 남기고 다른건 nsel에 넣는다.
void dimpurify2(ads_name& ssname, long& count, ads_name& nsel)
{
	AcDbObjectId objId, makeId;
	AcDbEntity *pObj;
	int i;
	ads_name ename;

	ads_ssadd(NULL, NULL, nsel);
	for (i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) return;
		if (acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk) 
			return;
		if (!pObj->isKindOf(AcDbRotatedDimension::desc()) &&
			!pObj->isKindOf(AcDbAlignedDimension::desc())) {
			ads_ssdel(ename, ssname);
			ads_ssadd(ename, nsel, nsel);
			count--;
			i--;
		} 
		pObj->close();
	}
}
*/

//선형 치수선만 남기고 나머지는 버린다.
bool dimpurify1(ads_name& ssname, long& count)
{
	AcDbObjectId objId, makeId;
	AcDbEntity *pObj;
	int i;
	ads_name ename;

	for (i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) return false;
		if (acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk) 
			return false;
		if (!pObj->isKindOf(AcDbRotatedDimension::desc()) &&
			!pObj->isKindOf(AcDbAlignedDimension::desc())) {
			ads_ssdel(ename, ssname);
			count--;
			i--;
		} 
		pObj->close();
	}
	return true;
}


/*	- blocked by iknow

//Fense를 만들어서 걸리는 치수선들을 가져온다.(98년)
//(99년)------>화면에 보이지 않을경우 걸리지 않음....
//해결책 : 모든 치수선을 획득하여
//			지정된 절차를 거치게 한후,
//			프로그램적으로 Fense기능을 가동하여 (교점구하기)
//			처리하도록 하면 보이지 않는 곳도 자동으로 해결됨
long getlinedim(ads_name& ename, ads_name& nsel, ads_point& mpt1, ads_point& mpt2)
{
	//치수선 간격을 얻어온다//////////
	double DLI, SCALE;
	VarGetReal("DIMDLI", DLI);
	//VarGetReal("LTSCALE", SCALE);
	VarGetReal("DIMSCALE", SCALE); // modified by lado
	DLI = DLI * SCALE * 100;
	//////////////////////////////////
	
	//해당 치수선의 기본 점 정보를 얻어온다////
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pAliDim;

	if (acdbGetObjectId(objId, ename) != Acad::eOk) return 0;
	if (acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk) return 0;
	pAliDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
	AcGePoint3d pt1, pt2, dimpt;
	pt1 = pAliDim->xLine1Point();
	pt2 = pAliDim->xLine2Point();
	dimpt = pAliDim->dimLinePoint();
	pObj->close();
	//////////////////////////////////////////

	//치수선들을 잡을 Fense Line 포인터를 잡는다.
	double radian1, radian2;
	//치수선의 각도를 구한다.
	radian1 = RTD(ads_angle(asDblArray(pt2), asDblArray(dimpt))) - 90;
	if (radian1 < 360) radian1 -= 360;
	if (radian1 < 0) radian1 += 360;
	radian2 = RTD(ads_angle(asDblArray(pt1), asDblArray(pt2)));
	//치수선의 진행 각도와 구해진 DimLine 각도가 예각이 아니면 DimLine각도가 
	//반대 방향이므로 이를 수정하여 원래의 방향으로 치수선이 생기도록 보정한다.
	if (fabs(radian2-radian1) > 90 && fabs(radian2-radian1) < 270) {
		radian1 = radian1 + 180;
		if (radian1 > 360) radian1 -= 360;
	}
	radian1 = DTR(radian1);
	radian2 = DTR(radian2);
	double dist = pt1.distanceTo(pt2);
	ads_polar(asDblArray(pt1), radian2, dist/2, mpt1);
	//치수선상의 점을 구한다.
	perpendicular(asDblArray(dimpt), mpt1, radian1, 2);
	//치수보조선의 각도를 구한다.
	radian1 = ads_angle(asDblArray(pt2), asDblArray(dimpt));
	//치수선상에서 치수선의 생성방향으로 가상점을 잡는다.
	ads_polar(mpt1, radian1, DLI, mpt2);
	radian1 = RTD(radian1);
	///////////////////////////////////////////////////////////////
	struct resbuf *filter, *ptfilter;
	int success;

	//99.02.23 ==> zoom all로 해결
	//ads_command(RTSTR, "zoom", RTSTR, "a", 0);

	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) return 0;
	ptfilter = ads_buildlist(RTPOINT, mpt1, RTPOINT, mpt2, 0);
	if (!ptfilter) {
		ads_relrb(filter);
		return 0;
	}
	VarSetShort(_T("OSMODE"), 0);	
	//success = ads_ssget("F", ptfilter, NULL, filter, nsel);
	success = ads_ssget(_T("X"), NULL, NULL, filter, nsel);	
	ads_relrb(ptfilter);
	ads_relrb(filter);
	if (success != RTNORM) return 0;
	long count=0;
	if (ads_sslength(nsel, &count)!=RTNORM) return 0;
	return count;
}

//Fense로 선택된 개체중에서 현재 기준선택개체에 없는 것들은 빼버린다.
void dimextract(ads_name& ssname, ads_name& ename, 
				ads_name& nsel, long &ncount)
{
	int j;
	ads_name ename1;
	if (ads_ssmemb(ename, nsel) == RTNORM) //기준 치수선은 제외
		ads_ssdel(ename, nsel);
	if (ads_sslength(nsel, &ncount) != RTNORM) {
		ncount = 0;
		return;
	}
	for (j=0; j<ncount; j++) {
		ads_ssname(nsel, j, ename1);
		if (ads_ssmemb(ename1, ssname) != RTNORM) { //선택 개체에 없는 것이 선택이 되면.
			ads_ssdel(ename1, nsel);
			//ads_entdel(ename1);
			j--;
			ncount--;
		}
	}
}

//한점이라도 같은 점을 공유하는 치수선들만 남긴다.
void dimhassamepoint(ads_name& ename, ads_name& nsel, long& count)
{
	//해당 치수선의 기본 점 정보를 얻어온다////
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pAliDim;

	acdbGetObjectId(objId, ename);
	acdbOpenObject(pObj, objId, AcDb::kForRead);
	pAliDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
	AcGePoint3d pt1, pt2, pt3, pt4;
	pt1 = pAliDim->xLine1Point();
	pt2 = pAliDim->xLine2Point();
	pObj->close();
	//////////////////////////////////////////
	ads_name en;
	for (int i=0; i<count; i++) {
		ads_ssname(nsel, i, en);
		acdbGetObjectId(objId, en);
		acdbOpenObject(pObj, objId, AcDb::kForRead);
		pAliDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
		pt3 = pAliDim->xLine1Point();
		pt4 = pAliDim->xLine2Point();
		pObj->close();
		if (pt1 != pt3 && pt1 != pt4 && pt2 != pt3 && pt2 != pt4) {
			ads_ssdel(en, nsel);
			i--;
			count--;
		}
	}
}

//99.02.23
//프로그램적으로 Fense기능을 구현
//주어진 선과 교점이 주어진선상에서 안생기면 제외
void collectupperdim(ads_name& nsel, long& count, ads_point& mpt1, ads_point& mpt2)
{
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pAliDim;
	AcGePoint3d spt, ept, dimpt;
	ads_point pt1, pt2;
	double radian, linerad;
	int success;

	ads_name en;
	for (int i=0; i<count; i++) {
		ads_ssname(nsel, i, en);
		acdbGetObjectId(objId, en);
		acdbOpenObject(pObj, objId, AcDb::kForRead);
		pAliDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
		spt = pAliDim->xLine1Point();
		ept = pAliDim->xLine2Point();
		dimpt = pAliDim->dimLinePoint();
		pObj->close();
		///
		radian = ads_angle(asDblArray(ept), asDblArray(dimpt));
		
		linerad = RTD(radian) - 90;
		if (linerad < 360) linerad -= 360;
		if (linerad < 0) linerad += 360;
		radian = RTD(ads_angle(asDblArray(spt), asDblArray(ept)));
		//치수선의 진행 각도와 구해진 DimLine 각도가 예각이 아니면 DimLine각도가 
		//반대 방향이므로 이를 수정하여 원래의 방향으로 치수선이 생기도록 보정한다.
		if (fabs(linerad-radian) > 90 && fabs(linerad-radian) < 270) {
			linerad = linerad + 180;
			if (linerad > 360) linerad -= 360;
			
		}
		linerad = DTR(linerad);
		//spt와 치수선이 만나는 점을 구한다.
		pt1[X] = dimpt.x; pt1[Y] = dimpt.y; pt1[Z] = dimpt.z;
		pt2[X] = spt.x; pt2[Y] = spt.y; pt2[Z] = spt.z;
		perpendicular(pt1, pt2, linerad, 2); 
		success = ads_inters(mpt1, mpt2, asDblArray(dimpt), pt2, 1, pt1);
		if (success != RTNORM) { //교점이 없다면...
			ads_ssdel(en, nsel);
			i--;
			count--;
		}
	}
}


//치수선들을 정렬한다.
bool dimjustify(ads_point mpt1, ads_point mpt2, ads_name& sel, long& count,
				CList<_NameBuf*, _NameBuf*>& NameList)
{
	int i;
	double baserad, radian, linerad;
	ads_name ename;
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pDim;
	int success;

	baserad = ads_angle(mpt1, mpt2);
	AcGePoint3d spt, ept, dimpt;
	ads_point pt1, pt2;
	_NameBuf *NB=NULL;
	//방향성 검사...
	for (i=0; i<count; i++){
		ads_ssname(sel, i, ename);	
		if (acdbGetObjectId(objId, ename) != Acad::eOk) return false;
		if (acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk) return false;
		pDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
		spt = pDim->xLine1Point();
		ept = pDim->xLine2Point();
		dimpt = pDim->dimLinePoint();
		radian = ads_angle(asDblArray(ept), asDblArray(dimpt));
		pObj->close();
		if (fabs(baserad - radian) > 0.0001) { //생성 방향이 일치 하지 않는다면..
			ads_ssdel(ename, sel);
			i--;
			count--;
			continue;
		}
		
		linerad = RTD(baserad) - 90;
		if (linerad < 360) linerad -= 360;
		if (linerad < 0) linerad += 360;
		radian = RTD(ads_angle(asDblArray(spt), asDblArray(ept)));
		//치수선의 진행 각도와 구해진 DimLine 각도가 예각이 아니면 DimLine각도가 
		//반대 방향이므로 이를 수정하여 원래의 방향으로 치수선이 생기도록 보정한다.
		if (fabs(linerad-radian) > 90 && fabs(linerad-radian) < 270) {
			linerad = linerad + 180;
			if (linerad > 360) linerad -= 360;
			
		}
		linerad = DTR(linerad);
		//spt와 치수선이 만나는 점을 구한다.
		pt1[X] = dimpt.x; pt1[Y] = dimpt.y; pt1[Z] = dimpt.z;
		pt2[X] = spt.x; pt2[Y] = spt.y; pt2[Z] = spt.z;
		perpendicular(pt1, pt2, linerad, 2); 
		success = ads_inters(pt1, pt2, asDblArray(spt), asDblArray(ept), 1, pt2);
		if (success == RTNORM) { //교점이 있다면 치수선의 방향 설정이 정확하지 않다.
			ads_ssdel(ename, sel);
			i--;
			count--;
		}
		perpendicular(mpt1, pt1, baserad, 2); //치수선과 직교선이 만나는 점을 구한다.
		//기본 정보들을 리스트에 넣는다.
		NB = new _NameBuf;
		ads_name_set(ename, NB->ename);
		NB->dist = ads_distance(mpt1, pt1);//치수선 사이의 거리...
		NameList.AddTail(NB);
	}
	//거리를 기준으로 정렬.
	POSITION pos1 = NameList.GetHeadPosition(), pos2, minpos, setpos1, setpos2;
	_NameBuf *NB1=NULL;
	double min;
	while (pos1) {
		setpos1 = pos1;
		NB = NameList.GetNext(pos1);
		min = NB->dist;
		minpos = setpos1;
		pos2 = pos1;
		while (pos2) {
			setpos2 = pos2;
			NB1 = NameList.GetNext(pos2);
			if(min > NB1->dist) {
				min = NB1->dist;
				minpos = setpos2;
			}
		}
		if (setpos1 == minpos) continue;
		//SWAP
		setpos2 = minpos;
		NB1 = NameList.GetNext(minpos);
		NameList.SetAt(setpos1, NB1);
		NameList.SetAt(setpos2, NB);
    }
	return true;
}



//치수선들의 간격을 재조정한다.
void dimrearray(ads_name& ename, CList<_NameBuf*, _NameBuf*>& NameList)
{
	//치수선 간격을 얻어온다//////////
	double DLI, SCALE;
	VarGetReal(_T("DIMDLI"), DLI);	
	//VarGetReal("LTSCALE", SCALE);
	VarGetReal(_T("DIMSCALE"), SCALE); // modified by lado	
	DLI = DLI * SCALE;
	//////////////////////////////////
	POSITION pos = NameList.GetHeadPosition();
	_NameBuf *NB=NULL;
	int count=0;
	double dist, radian, olddist;
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pAliDim;
	ads_point pt;
	AcGePoint3d ept, dimpt;
	
	acdbGetObjectId(objId, ename);
	acdbOpenObject(pObj, objId, AcDb::kForRead);
	pAliDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
	ept = pAliDim->xLine2Point();
	dimpt = pAliDim->dimLinePoint();
	radian = ads_angle(asDblArray(ept), asDblArray(dimpt)); //치수 보조선의 방향..
	pObj->close();
	while (pos) {
		NB = NameList.GetNext(pos);
		if (!count) {
			count++;
			olddist = NB->dist;
		} else if (olddist < NB->dist) {
			count++; //치수선이 더 멀어지면..
			olddist = NB->dist;
		}
		dist = count * DLI; //떨어질 거리
		//수정일때는 Rotated와 Aligned를 구분할 필요가 없다.
		acdbGetObjectId(objId, NB->ename);
		acdbOpenObject(pObj, objId, AcDb::kForWrite);
		pAliDim = (AcDbAlignedDimension*)AcDbEntity::cast(pObj);
		ads_polar(asDblArray(dimpt), radian, dist, pt);
		pAliDim->upgradeOpen();
		pAliDim->setDimLinePoint(asPnt3d(pt));
		pAliDim->useDefaultTextPosition();
		pObj->close();
	}
}


void _DimEntityResetAuto(int option)
{
	struct resbuf *filter;
	ads_name ssname, nsel, ename;
	int success;

	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return;
	}
	VarSetShort(_T("OSMODE"), 0);	
	success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	if (success == RTCAN) return;
	int i;
	long count, ncount;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) 
		return;
	//1. 치수선중 선형 치수선만 남기고 나머지 치수선들을 nsel에 담아온다.
	dimpurify2(ssname, count, nsel);
	if (ads_sslength(nsel, &ncount) == RTNORM)
		dimrecreate(nsel, ncount, option);
	if (!ads_name_nil(nsel)) ads_ssfree(nsel);

//	1. 선택한 치수선들에 대해서 Aligned와 Rotated가 아닌 것들은 제외를 시킨다.
//	2. 치수선상에서 치수선의 중심을 지나는 직교선을 만들어서
//	   그 선과 연결되는 새로운 선택개체들을 가져온다.
//	3. 새로운 선택개체들중 현재의 선택개체들 속에 없는것들은 제외한다.
//	4. 치수보조선의 방향이 같다면 치수선의 간격을 조정한다.

	ads_point mpt1, mpt2;//치수선상부터 생긴 직교선.
	CList <_NameBuf*, _NameBuf*> NameList;
	for (i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		//2. 직교선을 만들어서 그 직교선에 걸리는 치수선들을 모으고,
		//   선형 치수선만을 추출한다.
		ncount = getlinedim(ename, nsel, mpt1, mpt2);
		if (ncount == 0) continue;
		//3. 선형 치수선을 제외하고 나머지 치수선은 추출.
		dimpurify1(nsel, ncount);
		if (ncount == 0) {
			if (!ads_name_nil(nsel)) ads_ssfree(nsel);
			continue;
		}
		//4. 새로이 선택된 개체들 중 현재 기준 선택 개체들에 없는것들은 제외.
		dimextract(ssname, ename, nsel, ncount);
		if (ncount == 0) {
			if (!ads_name_nil(nsel)) ads_ssfree(nsel);
			continue;
		}
		//5. 일치하는 점이 하나라도 없으면 제외
		dimhassamepoint(ename, nsel, ncount);
		//99.02.23 프로그램상으로 Fense 구현
		collectupperdim(nsel, ncount, mpt1, mpt2);
		//6. 생성 방향이 일치하는 개체들만 남기고, 현 치수선을 기준으로
		//   거리가 짧은것부터 앞으로 나오게 재 정렬한다.
		NameList.RemoveAll();
		if (!dimjustify(mpt1, mpt2, nsel, ncount, NameList)) break;
		if (ncount == 0) {
			if (!ads_name_nil(nsel)) ads_ssfree(nsel);
			continue;
		}
		//7. 정렬된 리스트를 기준으로 치수선의 높이를 정리한다.
		dimrearray(ename, NameList);
		if (!ads_name_nil(nsel)) ads_ssfree(nsel);
	}
	if (!ads_name_nil(nsel)) ads_ssfree(nsel);
	//8. 지우고 새로이 생성한다. ==> 치수선의 색깔, 글자 색깔 등이 바뀐다.
	if (!dimrecreate(ssname, count, option)) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return;
	}
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
	NameList.RemoveAll();
}


void _DimEntityResetManual(int option)
{
	struct resbuf *filter;
	ads_name ssname, enamebase;
	int success;
	long count;
	ads_point pt;
	CList <_NameBuf*, _NameBuf*> NameList;

	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return;
	}
	VarSetShort(_T("OSMODE"), 0);	
	success = ads_entsel(_T("\n기준 치수선 선택: "), enamebase, pt);	
	if (success != RTNORM) return;
	ads_printf(_T("\n수정할 치수선들을 선택."));	
	success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	if (success == RTCAN) return;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) 
		return;
	if (count == 0) return;
	if (ads_ssmemb(enamebase, ssname) == RTNORM) {
		count--;
		ads_ssdel(enamebase, ssname);
	}
	if (count==0) return;
	//1. 선형 치수선을 제외하고 나머지 치수선은 추출.
	dimpurify1(ssname, count);
	/// 다음 작업을 위한 점들의 정보를 가져온다.
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pAliDim;
	AcGePoint3d ept, dimpt;
	
	if (acdbGetObjectId(objId, enamebase) != Acad::eOk) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return;
	}
	if (acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return;
	}
	pAliDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
	ept = pAliDim->xLine2Point();
	dimpt = pAliDim->dimLinePoint();
	pAliDim->close();
	//2. 생성 방향이 일치하는 개체들만 남기고, 현 치수선을 기준으로
	//   거리가 짧은것부터 앞으로 나오게 재 정렬한다.
	NameList.RemoveAll();
	if (!dimjustify(asDblArray(ept), asDblArray(dimpt), ssname, count, NameList)) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return;
	}
	if (count == 0) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return;
	}
	//3. 정렬된 리스트를 기준으로 치수선의 높이를 정리한다.
	dimrearray(enamebase, NameList);
	//4. 지우고 새로이 생성한다. ==> 치수선의 색깔, 글자 색깔 등이 바뀐다.
	if (!dimrecreate(ssname, count, option)) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return;
	}
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
	NameList.RemoveAll();
}
*/

// 선택된 객체와 동일한 값으로.....
void DimEntityReset2Func()
{
	ads_point pt;
	ads_name esel;
	int status = EntSel(_T("\n 기준 치수선을 선택하세요!: "), esel, pt);	
	if (status != RTNORM)	return;

	ads_name ssname;
	struct resbuf *filter;
	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T("\n<*ERROR*> 필터를 생성하지 못하였습니다!\n"));	
		return;
	}

	ads_printf(_T("\n 적용할 치수선들을 선택하세요."));	
	ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_ssdel(esel, ssname);
	ads_relrb(filter);

	AcDbObjectId idFrom, idTo;	//-- by iknow... 2003.06.23 --//
	acdbGetObjectId(idFrom, esel);
	long count;	
	if (ads_sslength(ssname, (Adesk::Int32*)&count)==RTNORM) {
		ads_name ename;
		for (int i=0; i<count; i++) {
			ads_ssname(ssname, i, ename);
			acdbGetObjectId(idTo, ename);
			copyDimensionVar(idTo, idFrom);
		}
	}

	ads_ssfree(ssname);
}

// 현재 그려지는 치수 값으로...
void DimEntityResetFunc()
{
	ads_name ssname;
	struct resbuf *filter;
	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T("\n<*ERROR*> 필터를 생성하지 못하였습니다!\n"));	
		return;
	}
	ads_printf(_T("\n 현재의 치수로 적용시킬 치수선들을 선택하세요."));	
	ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);

	long count;	
	if (ads_sslength(ssname, (Adesk::Int32*)&count)==RTNORM) {
		double dScale = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale;//-- by iknow... 2003.08.04 --//
		AcDbObjectId idStyle = _DimMainDlg.GetSelDimstyleId();

		ads_name ename;
		AcDbObjectId idDim;
		for (int i=0; i<count; i++) {
			ads_ssname(ssname, i, ename);
			acdbGetObjectId(idDim, ename);
			setDimensionVar(idDim, idStyle, dScale);
		}
	}
	ads_ssfree(ssname);

/*
	char kwd[10];
	int success, option;

	ads_printf("\n>> Dimension Reset...");
	
	ads_initget(0, "Y N");
	success = ads_getkword("\n화살표 모양 유지 ? <예(Y)>/아니오(N): ", kwd);
	switch (success) {
	case RTCAN : return;
	case RTNORM : break;
	default : strcpy(kwd, "Y"); break;
	}
	if (strcmpi(kwd, "Y")==0) option = 1;
	else option = 0;
	ads_initget(0, "Auto Manual");
	success = ads_getkword("\n수동(M)/<자동(A)>: ", kwd);
	switch (success) {
	case RTCAN : return;
	case RTNORM : break;
	default : strcpy(kwd, "Auto"); break;
	}
	if (strcmpi(kwd, "Auto") == 0) _DimEntityResetAuto(option);
	else if (strcmpi(kwd, "Manual") == 0) _DimEntityResetManual(option);
*/
}


//치수선을 갱신할때, 블록 화살표의 모양은 유지하고 싶은 경우가 빈번하다.
//그에 따라 다음 함수를 사용하여 그런 경우 블록 화살표는 유지토록 한다.
//15버전에서는 멤버함수로서 쉽게 수정 가능하다.
//mode : 1 --> change block name
//       0 --> get block name
bool dimBlockSet(ads_name& ename, TCHAR blk1[], TCHAR blk2[], int mode)	
{
	int dimindex;
	struct resbuf *rb=NULL, *ls=NULL, *block=NULL;

	rb = ads_entget(ename);
	if (!rb) return false;
	ls = dxf(rb, 2); //get dimension block name
	if (!ls) {
		ads_relrb(rb);
		return false;
	}
	block = ads_tblsearch(_T("BLOCK"), ls->resval.rstring, 0);	
	if (!block) {
		ads_relrb(rb);
		return false;
	}
	block = dxf(block, -2); 
	if (!ls) {
		ads_relrb(rb);
		return false;
	}
	ls = dxf(block, -2);  // get sub entity name 

	ads_name subname;
	ads_name_set(ls->resval.rlname, subname);
	struct resbuf *sbuf;
	dimindex = 1;
	do {
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 0);  // get sub entity type 
		if (!_tcsicmp(ls->resval.rstring, _T("INSERT"))) { //dim block found	
			ls = dxf(sbuf, 2); //get dimdot block name
			if (dimindex == 1) {
				if (mode) _tcscpy(ls->resval.rstring, blk1);	
				else _tcscpy(blk1, ls->resval.rstring);	
			} else {
				if (mode) _tcscpy(ls->resval.rstring, blk2);	
				else _tcscpy(blk2, ls->resval.rstring);	
			}
			if (mode) ads_entmod(sbuf);
			dimindex++;
		}
		ads_relrb(sbuf);
		if (dimindex > 2) break; //dim block change ok....
	} while (ads_entnext(subname, subname) == RTNORM);
	ads_relrb(rb);
	if (mode) ads_entupd(ename);
	return true;
}
///////////////END DIMENTITYRESET//////////////////////////////////////////////////






