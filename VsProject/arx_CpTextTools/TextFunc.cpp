// made by lado

#include "stdafx.h"
#include "TextFunc.h"
#include "TextUtil.h"
#include "TextStyleDlg.h"
#include "OpenSymbolDlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include <math.h>
//#include "swLock.h"
//#include "CVar.h"
//#include "CpMacro.h"


#include "dbgroup.h"
//#include "postToDb.h"
#include "TJMFunc.h"
#include "DlgCT.h"



static COpenSymbolDlg Dlg(CWnd::FromHandle(adsw_acadMainWnd()));

BOOL CheckFunction()		//-- by iknow... 2004.02.17 --//
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return FALSE;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return FALSE;
	}

	return TRUE;
}

// This is command 'CHANGE_STYLE'
void ChangeStyle()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 유형 바꾸기(Change Text Style)... ")); 

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	AcDbObject* pObj;				//-- by iknow... 2004.01.09 --// 
	AcDbObjectId idRef;

	ads_name ssname, refname, ename;
	ads_point pt;
	AcDbObjectId tStyleId = AcDbObjectId::kNull;
	long length;
	
	ads_printf(_T("\n바꿀 문자 선택..")); 
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	rc = EntSel(_T("\n유형 목록에서 선택(Enter)/<기준 유형 문자 선택>: "), refname, pt); 

	switch (rc) {
	case RTCAN:
		ads_ssfree(ssname);
		return;
	case RTNORM:
//-- by iknow... 2004.01.09 --// <기준 유형 문자 선택> 에서.. 문자이외의 선택의 경우. 다운되던 문제...
		acdbGetObjectId(idRef, refname);
		if (acdbOpenObject(pObj, idRef, AcDb::kForRead)!=Acad::eOk) {
			ads_printf(_T("\n[ERROR] 기준 TEXT 객체가 바르지 않습니다.")); 
			ads_ssfree(ssname);
			return;
		}
		if(!pObj->isKindOf(AcDbText::desc())) {
			ads_printf(_T("\n[ERROR] TEXT 객체를 선택 하세요!")); 
			ads_ssfree(ssname);
			pObj->close();
			return;
		}
		pObj->close();
//
		tStyleId = getTextStyleId(refname);
		if (tStyleId==AcDbObjectId::kNull) { ads_ssfree(ssname); return; }
		break;
	default:
		{
			CAcModuleResourceOverride temporaryResourceOverride;
			CTextStyleDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
			if (dlg.DoModal()==IDOK) tStyleId = getTextStyleId(dlg.result());
		}
		if (tStyleId==AcDbObjectId::kNull) { ads_ssfree(ssname); return; }
	}
	
	ads_sslength(ssname, (Adesk::Int32*)&length);
	Acad::ErrorStatus es;
	AcDbObjectId eId;
	
	for (int i=0; i<length; i++) 
	{
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		if (es != Acad::eOk) 
		{
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1); 
			continue;
		}

		es = acdbOpenObject(pObj, eId, AcDb::kForWrite);
		if (es != Acad::eOk)
		{
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1); 
			continue;
		}

		if (pObj->isKindOf(AcDbText::desc())) 
		{
			AcDbText* pText = AcDbText::cast(pObj);
			pText->setTextStyle(tStyleId);	
		} 
		else
		{
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1); 
			pObj->close();
			continue;
		}
		
		pObj->close();
	}

	ads_ssfree(ssname);
}


//-- by iknow... 2006.9.5 --// TC 명령으로 통합...
void ChangeText()
{
	ads_printf(_T("\n>> TC (TextChange) 명령으로 통합 되었습니다...!"));
	
	TextChange();
}


//-- by iknow... 2005.12.7 --// 명령행 기반 이전 명령. 추후 삭제 예정...
void ChangeText_()
{
	ads_printf(_T("\n>> 문자 내용 바꾸기(Change Text)... ")); 
	ads_printf(_T("\n선택된 문자의 내용을 사용자가 지정한 내용으로 변경합니다!")); 

	if (!CheckFunction())	return;

	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbText::desc(),
						   AcDbMText::desc(),
						   NULL };

	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)		return;

	ads_name ename, boxname;
	ads_point pt;
	long len = idArray.length();
	for (long i=0; i<len;i++) {
		AcDbObjectId idBox = MakeTextBox(idArray.at(i), 1);
		acdbGetAdsName(boxname, idBox);

		ads_initget(RSG_OTHER, _T(" ")); 
		int ret = EntSel(_T("\n기준 문자선택 또는 [직접 입력(Enter)] : "), ename, pt); 

		CString strCnt;		
		TCHAR szBuf[256] = _T("\0"); 
		if		(ret==RTCAN) {	
			ads_entdel(boxname);
			return;
		}else if (ret==RTNORM) {
			AcDbObjectId idText;
			acdbGetObjectId(idText, ename);
			GetTextString(idText, strCnt);
		}else {
			ret = ads_getstring(1, _T("\n변경할 문자 내용을 입력하세요 : "), szBuf); 
			if (ret!=RTNORM) {				
				ads_entdel(boxname);
				break;
			}
			strCnt = szBuf;
		}
		if (strCnt.IsEmpty()) {
			ads_entdel(boxname);
			break;
		}
		SetTextString(idArray.at(i), strCnt);		
		ads_entdel(boxname);
	}
}


// This is command 'CHANGE_HEIGHT'
void ChangeHeight()
{
	TextSizeModify2();
}


//-- by iknow... 2006.9.6 --//
void TextStrMod()
{
	ads_printf(_T("\n>> 문자 부분 바꾸기(Text String Modify)... ")); 

	if(!CheckFunction())	return;

	ads_name ssname;
	int status;
	struct resbuf *filter;

	ads_printf(_T("\n>> Text Change.."));  
	filter = ads_buildlist(-4, _T("<or"), 
		RTDXF0, _T("TEXT"), 
		RTDXF0, _T("MTEXT"), 
		-4, _T("or>"), 
		NULL);
	if (!filter)
	{
		ads_printf(_T("\n필터 초기화 실패...")); 
		return;
	}
	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);

	long count;
	if ( status != RTNORM || ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM )
	{
		ads_ssfree(ssname);
		return;
	}
	if (count == 0) 
	{
		ads_printf(_T("\n선택된 문자 객체가 없습니다..."));
		return;
	}

	VarSetShort(_T("CMDECHO"), 0);

	DlgCT dlg;
	dlg.SetSSname(ssname);
	dlg.DoModal();

	VarSetShort(_T("CMDECHO"), 1); 

	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
}

//-- by iknow... 2005.12.7 --// 명령행 기반 이전 명령. 추후 삭제 예정...
void TextStrMod_()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 부분 치환하기(Text String Modify)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname, ename;
	TCHAR String1[133], String2[133]; 
	AcDbObjectId eId;
	AcDbObject *pObj;
	AcDbText *pText;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	rc = ads_getstring(1, _T("\n이전 문자열: "), String1); 
	if(rc!=RTNORM) {ads_ssfree(ssname); return;}
	rc = ads_getstring(1, _T("\n새 문자열: "), String2); 
	if(rc!=RTNORM) {ads_ssfree(ssname); return;}

	long length;
	ads_sslength(ssname, (Adesk::Int32*)&length);
	Acad::ErrorStatus es;
	CString temp;
	for(int i=0; i<length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		acdbOpenObject(pObj, eId, AcDb::kForWrite);
		pText = AcDbText::cast(pObj);
		if(pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1); 
			pObj->close();
			continue;
		}
		TCHAR* buf = pText->textString(); temp = buf; free(buf); 
		//temp.Replace(String1, String2);
		//pText->setTextString(temp);
		int pos = temp.Find(String1);
		if (pos==-1) { pText->close(); continue; }
//-- by iknow... 2004.02.17 --//
		CString strCnt = temp.Left(pos) + String2 + temp.Mid(pos+_tcslen(String1)); 
		pText->setTextString(strCnt);
		pText->close();
	}
	ads_ssfree(ssname);
}


// This is command 'SMALL_NUMBER_TEXT'
void SmallNumberText()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 소숫점 아래 윗첨자로 쓰기(Small Number Text Draw)... ")); 

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	int rc = ads_ssget(_T("I"), NULL, NULL, NULL, ssname), rc2; 
	ads_real tsize;
	ads_point pt;
	TCHAR szBuf[133];	//-- by iknow... 2004.02.17 --//    
	CString temp;

	switch(rc) {
	case RTNORM:
		break;
	case RTERROR:
		ads_initget(0, NULL);
		rc2 = ads_getstring(0, _T("\n숫자 선택(Enter)/<숫자 입력>: "), szBuf); 
		if(_tcscmp(szBuf, _T(""))==0) {				//-- by iknow... 2004.02.17 --//   
			int rc3 = ads_ssget(NULL, NULL, NULL, NULL, ssname);
			if(rc3!=RTNORM) {ads_ssfree(ssname); return;}
			break;
		}
		if(rc2!=RTNORM) {
			ads_printf(_T("\n입력 숫자가 올바르지 않습니다."));  
			ads_ssfree(ssname); 
			return;
		}
		struct resbuf rb;
		ads_getvar(_T("textsize"), &rb); 
		do {
			if(_tcscmp(szBuf, _T(""))==0) {ads_ssfree(ssname); return;}	//-- by iknow... 2004.02.17 --//    
			tsize = rb.resval.rreal;
			ads_printf(_T("\n문자 크기 <%.2lf>: "), tsize);  
			rc2 = ads_getreal(NULL, &tsize);
			if(rc2==RTCAN) {ads_ssfree(ssname); return;}
			rc2 = GetPoint(NULL, _T("\n위치: "), pt); 
			if(rc2!=RTNORM) {ads_ssfree(ssname); return;}

	//		CString temp;
			temp =  szBuf; // x64...
	//szBuf? 이게 뭐냐고? temp.GetBuffer()로 해서 입력 받으면 그 담부터 CString이 안먹는다.
	//		while(temp.Right(1)=="0") temp.Delete(temp.GetLength()-1);
			AcDbText * pText1 = new AcDbText(asPnt3d(pt), temp.Left(temp.Find(_T("."))+1),   
				AcDbObjectId::kNull, tsize);
			pText1->setHorizontalMode(AcDb::kTextRight);
			pText1->setAlignmentPoint(pText1->position());
			AcDbObjectId textId1;
			postToDb(pText1, textId1);
			pText1->close();

// 이처럼 pText1을 닫았다 열어야만 그의 새로운 position을 연산하여 갱신하게 된다.
			AcDbObject *pObj;
			acdbOpenObject(pObj, textId1, AcDb::kForWrite);
			AcDbText *pText3 = AcDbText::cast(pObj);
			if(pText3==NULL) {ads_ssfree(ssname); pObj->close(); return;}
			AcGePoint3d newPt(pt[X]+(pText3->alignmentPoint()).x-(pText3->position()).x, 
				pt[Y], pt[Z]);
			pText3->setAlignmentPoint(newPt);
			pText3->close();

			AcGePoint3d pt1(newPt.x+0.1*tsize, newPt.y+0.5*tsize, newPt.z);
			AcDbText * pText2 = new AcDbText(pt1, temp.Mid(temp.Find(_T("."))+1),   
				AcDbObjectId::kNull, 0.5*tsize);
			postToDb(pText2);
			pText2->close();
			
			rb.resval.rreal = tsize;
		} while(ads_getstring(0, _T("\n숫자 입력: "), szBuf)==RTNORM);  
		ads_setvar(_T("textsize"), &rb);  
	default: 
		ads_ssfree(ssname); 
		return;
	}

	long Length;
	ads_name ename;
	AcDbObjectId eId;
	AcDbObject *pObj;
//	AcDbText *pText1;
	Acad::ErrorStatus es;
	ads_sslength(ssname, (Adesk::Int32*)&Length);
	for(int i=0; i<Length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		es = acdbOpenObject(pObj, eId, AcDb::kForWrite);
		AcDbText *pText1 = AcDbText::cast(pObj);
		if(pText1==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);   
			pObj->close();
			continue;
		}
		TCHAR* buf = pText1->textString(); temp = buf; free(buf);  
		pText1->setTextString(temp.Left(temp.Find(_T("."))+1));  
		AcGePoint3d posPt = pText1->position();
//		AcDb::TextHorzMode oldMode = pText1->horizontalMode();
		pText1->setHorizontalMode(AcDb::kTextRight);
		pText1->setAlignmentPoint(posPt);
		pText1->close();

// 이처럼 pText1을 닫았다 열어야만 그의 새로운 position을 연산하여 갱신하게 된다.
		es = acdbOpenObject(pObj, eId, AcDb::kForWrite);//Object Id는 각 객체당 유일하다.
		AcDbText *pText3 = AcDbText::cast(pObj);
		if(pText3==NULL) {ads_ssfree(ssname); pObj->close(); return;}
		AcGePoint3d newPt(posPt.x + (pText3->alignmentPoint()).x - (pText3->position()).x, 
			posPt.y, posPt.z);
		pText3->setAlignmentPoint(newPt);

		AcGePoint3d insPt(newPt.x+0.1*pText3->height(), posPt.y+0.5*pText3->height(), posPt.z);
		AcDbText * pText2 = new AcDbText(insPt, temp.Mid(temp.Find(_T("."))+1),   
			AcDbObjectId::kNull, pText3->height()/2.0);
		postToDb(pText2);
		pText2->close();

		pText3->close();
	}

	ads_ssfree(ssname);
}

// This is command 'SELECT_TEXT_STYLE'
void SelectTextStyle()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 현재 문자 유형으로 설정(Select Text Style)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	TCHAR * temp;  
	ads_name ename;
	ads_point pt;
	AcDbObjectId tStyleId;
	AcDbObject * pObj;

	int rc = EntSel(_T("\n문자 선택 : "), ename, pt);  
	if(rc!=RTNORM) return;
//-- by iknow... 2003.12.03 --// <문자 선택> 에서.. 문자이외의 선택의 경우. 에러 문제 수정
	AcDbObjectId idRef;
	acdbGetObjectId(idRef, ename);
	if (acdbOpenObject(pObj, idRef, AcDb::kForRead)!=Acad::eOk) {
		ads_printf(_T("\n[ERROR] 기준 TEXT 객체가 바르지 않습니다."));   
		return;
	}
	if(!pObj->isKindOf(AcDbText::desc())) {
		ads_printf(_T("\n[ERROR] TEXT 객체를 선택 하세요!"));  
		pObj->close();
		return;
	}
	pObj->close();
//
	tStyleId = getTextStyleId(ename);
	acdbOpenObject(pObj, tStyleId, AcDb::kForRead);
	AcDbTextStyleTableRecord *pRecord = AcDbTextStyleTableRecord::cast(pObj);
	if(pRecord==NULL) {pObj->close(); return;}
	pRecord->getName(temp);
	pRecord->close();

	struct resbuf * pRb = ads_buildlist(RTSTR, temp, RTNONE);
	ads_setvar(_T("textstyle"), pRb);  
	ads_relrb(pRb);
	free(temp);
}

// This is command 'TEXT_CUT_MERGE'
int TextCut(ads_name ssname);
int TextMerge(ads_name ssname);

void TextCutMerge()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 자르기, 붙이기(Text Cut & Merge)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	TCHAR temp[132];  
	int rc = ads_ssget(_T("I"), NULL, NULL, NULL, ssname), rc2, rc3;  
	switch(rc) {
	case RTNORM:
		ads_initget(1, _T("C M"));  
		rc2 = ads_getkword(_T("\n자르기(C)/붙이기(M): "), temp);  
		if(rc2==RTNORM && _tcsicmp(temp, _T("C"))==0) {  
			rc3 = TextCut(ssname);
			if(rc3!=RTNORM) {ads_ssfree(ssname); return;}
		}
		else if(rc2==RTNORM && _tcsicmp(temp, _T("M"))==0) {  
			rc3 = TextMerge(ssname);
			if(rc3!=RTNORM) {ads_ssfree(ssname); return;}
		}
		else {ads_ssfree(ssname); return;}
		break;
	case RTERROR:
		ads_initget(1, _T("C M"));  
		rc2 = ads_getkword(_T("\n자르기(C)/붙이기(M): "), temp);  
		if(rc2==RTNORM && _tcsicmp(temp, _T("C"))==0) {  
			rc3 = ads_ssget(NULL, NULL, NULL, NULL, ssname);
			if(rc3!=RTNORM) {ads_ssfree(ssname); return;}
			rc3 = TextCut(ssname);
			if(rc3!=RTNORM) {ads_ssfree(ssname); return;}
		}
		else if(rc2==RTNORM && _tcsicmp(temp, _T("M"))==0) {  
			rc3 = ads_ssget(NULL, NULL, NULL, NULL, ssname);
			if(rc3!=RTNORM) {ads_ssfree(ssname); return;}
			rc3 = TextMerge(ssname);
			if(rc3!=RTNORM) {ads_ssfree(ssname); return;}
		}
		else {ads_ssfree(ssname); return;}
		break;
	}
	ads_ssfree(ssname);
}

int TextCut(ads_name ssname)
{
	TCHAR temp[133];  
	long Length;
	ads_name ename;
	AcDbObjectId eId;
	AcDbObject *pObj;
	Acad::ErrorStatus es;

	int rc = ads_getstring(0, _T("\n자를 부분의 뒷 문자 입력: "), temp);  
	if(rc!=RTNORM || _tcscmp(temp, _T(""))==0) return RTERROR;  
	ads_sslength(ssname, (Adesk::Int32*)&Length);
	for(int i=0; i<Length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		es = acdbOpenObject(pObj, eId, AcDb::kForWrite);
		AcDbText *pText = AcDbText::cast(pObj);
		if(pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);   
			pObj->close();
			continue;
		}
		TCHAR* buf = pText->textString();  
		CString text = buf; free(buf);
		int pos = text.Find(temp);
		if(pos<0) {
			ads_printf(_T("\n선택한 객체 중 %d번째 문자에는 입력하신 문자가 없거나 대/소문자 구분이 잘못 되었습니다."), i+1);  
			pText->close(); 
			continue;
		}
		pText->setTextString(text.Left(pos));
		AcGePoint3d insPt((pText->position()).x, 
			(pText->position()).y - 1.5*pText->height(), (pText->position()).z);
		AcDbText *pText2 = new AcDbText(insPt, text.Mid(pos), pText->textStyle(), 
			pText->height());
		pText2->setDatabaseDefaults();
		pText2->setLayer(pText->layerId());
		pText2->setColorIndex(pText->colorIndex());
		postToDb(pText2);
		pText->close();
		pText2->close();
	}
	return RTNORM;
}

int TextMerge(ads_name ssname)
{
	long Length;
	ads_name ename;
	AcDbObjectId eId, firstId;
	AcDbObject *pObj;
	Acad::ErrorStatus es;
	CString text = _T("");  

	ads_sslength(ssname, (Adesk::Int32*)&Length);
	for(int i=0; i<Length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		es = acdbOpenObject(pObj, eId, AcDb::kForRead);
		AcDbText *pText = AcDbText::cast(pObj);
		if(pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);   
			pObj->close();
			continue;
		}
		TCHAR* buf = pText->textString();  
		text += buf; free(buf);
		pText->close();
		if(i==0) firstId = eId;
		else ads_command(RTSTR, _T("erase"), RTENAME, ename, RTNONE);  
	}

	es = acdbOpenObject(pObj, firstId, AcDb::kForWrite);
	AcDbText *pText2 = AcDbText::cast(pObj);
	if(pText2==NULL) return RTERROR;
	pText2->setTextString(text);
	pText2->close();
	return RTNORM;
}

//-- by iknow... 2005.12.7 --//	대화상자 기반 새명령..
void TextJustifyModify()
{
	TJMFunc func;
	func.go();
}

//-- by iknow... 2005.12.7 --// 명령행 기반 이전 명령. 추후 삭제 예정...
void TextJustifyModify_()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 정렬 방식 바꾸기(Text Justification Modify)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	TCHAR temp[132];  
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if(rc!=RTNORM) {ads_ssfree(ssname); return;}
	ads_initget(0, _T("Align Fit Left Center Middle Right TL TC TR ML MC MR BL BC BR"));  
	rc = ads_getkword(_T("옵션 입력\n[정렬(A)/맞춤(F)/왼쪽(L)/중심(C)/중간(M)/오른쪽(R)/TL/TC/TR/ML/MC/MR/BL/BC/BR]<Left>: "), temp);  
	if(rc!=RTNORM) {ads_ssfree(ssname); return;}

	long Length;
	ads_name ename;
	ads_real height;
	ads_point pt1, pt2;
	AcDbObjectId eId;
	AcDbObject *pObj;
	AcGePoint3d tempPt;
	Acad::ErrorStatus es;
	ads_sslength(ssname, (Adesk::Int32*)&Length);
	for(int i=0; i<Length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		es = acdbOpenObject(pObj, eId, AcDb::kForRead);
		AcDbText *pText = AcDbText::cast(pObj);
		if(pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);   
			pObj->close();
			continue;
		}
		if(!_tcsicmp(temp, _T("Align"))) {  
			GetPoint(NULL, _T("\n정렬할 선분의 시작점: "), pt1);   
			GetPoint(pt1, _T("\n끝점: "), pt2);  
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextAlign); 
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(asPnt3d(pt1)); 
			pText->setAlignmentPoint(asPnt3d(pt2));
		}
		else if(!_tcsicmp(temp, _T("Fit"))) {  
			ads_getreal(_T("\n문자 크기 입력: "), &height);   
			GetPoint(NULL, _T("\n정렬할 선분의 시작점: "), pt1);   
			GetPoint(pt1, _T("\n끝점: "), pt2);  
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextFit); 
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setHeight(height);
			pText->setPosition(asPnt3d(pt1)); 
			pText->setAlignmentPoint(asPnt3d(pt2));
		}	
		else if(!_tcsicmp(temp, _T("Center"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextCenter); 
			pText->setVerticalMode(AcDb::kTextBase); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("Middle"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextMid); 
			pText->setVerticalMode(AcDb::kTextBase); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("Right"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextRight); 
			pText->setVerticalMode(AcDb::kTextBase); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("TL"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextLeft); 
			pText->setVerticalMode(AcDb::kTextTop); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("TC"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextCenter); 
			pText->setVerticalMode(AcDb::kTextTop); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("TR"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextRight); 
			pText->setVerticalMode(AcDb::kTextTop); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("ML"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextLeft); 
			pText->setVerticalMode(AcDb::kTextVertMid); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("MC"))) { 
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextCenter); 
			pText->setVerticalMode(AcDb::kTextVertMid); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("MR"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextRight); 
			pText->setVerticalMode(AcDb::kTextVertMid); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("BL"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextLeft); 
			pText->setVerticalMode(AcDb::kTextBottom); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("BC"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextCenter); 
			pText->setVerticalMode(AcDb::kTextBottom); 
			pText->setAlignmentPoint(tempPt);
		}
		else if(!_tcsicmp(temp, _T("BR"))) {  
			if(pText->isDefaultAlignment()==Adesk::kTrue) tempPt = pText->position();
			else tempPt = pText->alignmentPoint();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextRight); 
			pText->setVerticalMode(AcDb::kTextBottom); 
			pText->setAlignmentPoint(tempPt);
		}
		else {
			if(pText->isDefaultAlignment()!=Adesk::kTrue) tempPt = pText->alignmentPoint();
			else tempPt = pText->position();
			pObj->upgradeOpen();
			pText->setHorizontalMode(AcDb::kTextLeft); 
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(tempPt);
		}
		pText->close();
	}
	ads_ssfree(ssname);
}



ads_real oldAngle = 0.0;
// This is command 'TEXT_ROTATE'
void TextRotate()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 회전하기(Text Rotate)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	ads_real angle;
	TCHAR temp[100] = {0};
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if(rc!=RTNORM) {ads_ssfree(ssname); return;}
	ads_angtos(oldAngle, -1, -1, temp);
	ads_printf(_T("\n회전 각도 입력 <%s Deg>:"), temp);  

	//-- by iknow... 2007.3.22 --// GetAngle... CommonArx.lib 수정...
	rc = GetAngle(NULL, NULL, &angle);
	if(rc==RTCAN) {ads_ssfree(ssname); return;}
	if(rc!=RTNORM) angle = oldAngle;

	long Length;
	ads_name ename;
	AcDbObjectId eId;
	AcDbObject *pObj;
	Acad::ErrorStatus es;
	ads_sslength(ssname, (Adesk::Int32*)&Length);
	for(int i=0; i<Length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		es = acdbOpenObject(pObj, eId, AcDb::kForWrite);
		AcDbText *pText = AcDbText::cast(pObj);
		if(pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);   
			pObj->close();
			continue;
		}
		pText->setRotation(angle);
		pText->close();
	}
	oldAngle = angle;
	ads_ssfree(ssname);
}



ads_real oldHeight = 0.0;
// This is command 'TEXT_SIZE_MODIFY'
void TextSizeModify2()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 크기 바꾸기 2(Text Size Modify 2)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname, ename;
	ads_real height;
	AcDbObjectId eId;
	ads_point pt;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if(rc!=RTNORM) {ads_ssfree(ssname); return;}

	ads_initget(0, _T(" "));  
	rc = EntSel(_T("\n기준 문자 선택: "), ename, pt);  
	switch(rc) {
	case RTCAN:
	case RTERROR:
		return;
	case RTKWORD:
		struct resbuf rb;
		ads_getvar(_T("textsize"), &rb);  
		if(oldHeight==0.0) oldHeight = rb.resval.rreal;
		ads_printf(_T("\n문자 크기 입력 <%.2lf>:"), oldHeight);  
		rc = ads_getreal(NULL, &height);
		if(rc==RTCAN) {ads_ssfree(ssname); return;}
		if(rc!=RTNORM) height = oldHeight;
		break;
	case RTNORM:
		AcDbText *pText;
		if(acdbGetObjectId(eId, ename)!=Acad::eOk) return;
		if(acdbOpenObject(pText, eId, AcDb::kForRead)!=Acad::eOk) return;
		height = pText->height();
		pText->close();
	}

	long Length;
	AcDbObject *pObj;
	Acad::ErrorStatus es;
	ads_sslength(ssname, (Adesk::Int32*)&Length);
	for(int i=0; i<Length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		es = acdbOpenObject(pObj, eId, AcDb::kForWrite);
		AcDbText *pText = AcDbText::cast(pObj);
		if(pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);   
			pObj->close();
			continue;
		}
		pText->setHeight(height);
		pText->close();
	}
	oldHeight = height;
	ads_ssfree(ssname);
}

// This is command 'TEXT_STYLE_MODIFY'
void TextStyleModify()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 유형 바꾸기 (Text Style Modify)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	AcDbObject* pObj;				//-- by iknow... 2004.01.09 --// 
	AcDbObjectId idRef;

	ads_name ssname, refname, ename;
	ads_point pt;
	AcDbObjectId tStyleId = AcDbObjectId::kNull;
	long length;

	ads_printf(_T("\n바꿀 문자 선택.."));  
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (rc != RTNORM) return;

	rc = EntSel(_T("\n유형 목록에서 선택(Enter)/<기준 유형 문자 선택>: "), refname, pt);  

	switch (rc) {
	case RTCAN:
		ads_ssfree(ssname);
		return;
	case RTNORM:
//-- by iknow... 2004.01.09 --// <기준 유형 문자 선택> 에서.. 문자이외의 선택의 경우. 다운되던 문제...
		acdbGetObjectId(idRef, refname);
		if (acdbOpenObject(pObj, idRef, AcDb::kForRead)!=Acad::eOk) {
			ads_printf(_T("\n[ERROR] 기준 TEXT 객체가 바르지 않습니다."));  
			ads_ssfree(ssname);
			return;
		}
		if(!pObj->isKindOf(AcDbText::desc())) {
			ads_printf(_T("\n[ERROR] TEXT 객체를 선택 하세요!"));  
			ads_ssfree(ssname);
			pObj->close();
			return;
		}
		pObj->close();
//
		tStyleId = getTextStyleId(refname);
		if (tStyleId==AcDbObjectId::kNull) { ads_ssfree(ssname); return; }
		break;
	default:
		{
			CAcModuleResourceOverride temporaryResourceOverride;
			CTextStyleDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
			if (dlg.DoModal()==IDOK) tStyleId = getTextStyleId(dlg.result());
		}
		if (tStyleId==AcDbObjectId::kNull) { ads_ssfree(ssname); return; }
	}
	
	ads_sslength(ssname, (Adesk::Int32*)&length);
	Acad::ErrorStatus es;
	AcDbObjectId eId;
//	AcDbObject *pObj;	//-- by iknow... 2003.12.03 --//
	AcDbText *pText;
	for (int i=0; i<length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		acdbOpenObject(pObj, eId, AcDb::kForWrite);
		pText = AcDbText::cast(pObj);
		if (pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);   
			pObj->close();
			continue;
		}
		pText->setTextStyle(tStyleId);
		pText->close();
	}
	ads_ssfree(ssname);
}

// This is command 'TEXT_SELECT_DRAW'
void TextSelectDraw()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 유형 선택하여 문자 쓰기(Text Select Draw)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	AcDbObject* pObj;				//-- by iknow... 2004.01.09 --// 
	AcDbObjectId idRef;

	ads_name refname;
	ads_point pt, pt2;
	AcDbObjectId tStyleId = AcDbObjectId::kNull;

	int rc = EntSel(_T("\n유형 목록에서 선택(Enter)/<원하는 유형의 문자 선택>: "), refname, pt);  

	switch (rc) {
	case RTCAN:
		return;
	case RTNORM:
//-- by iknow... 2004.01.09 --// <기준 유형 문자 선택> 에서.. 문자이외의 선택의 경우. 다운되던 문제...
		acdbGetObjectId(idRef, refname);
		if (acdbOpenObject(pObj, idRef, AcDb::kForRead)!=Acad::eOk) {
			ads_printf(_T("\n[ERROR] 기준 TEXT 객체가 바르지 않습니다."));  
			return;
		}
		if(!pObj->isKindOf(AcDbText::desc())) {
			ads_printf(_T("\n[ERROR] TEXT 객체를 선택 하세요!"));  
			pObj->close();
			return;
		}
		pObj->close();
//
		tStyleId = getTextStyleId(refname);
		if (tStyleId==AcDbObjectId::kNull) return;
		break;
	default:
		{
			CAcModuleResourceOverride temporaryResourceOverride;
			CTextStyleDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
			if (dlg.DoModal()==IDOK) tStyleId = getTextStyleId(dlg.result());
		}
		if (tStyleId==AcDbObjectId::kNull) return;
	}
	
	TCHAR temp[133] = _T("");  
	struct resbuf rb;
	ads_getvar(_T("textsize"), &rb);  
	ads_real height = rb.resval.rreal;
	while (1) {
		ads_printf(_T("\n문자 크기 <%.2lf>:"), height);  
		rc = ads_getreal(NULL, &height);
		if (rc==RTCAN) break;
		rc = GetPoint(NULL, _T("\n기준점: "), pt2);  
		if (rc!=RTNORM) break;
		rc = ads_getstring(1, _T("\n문자 입력: "), temp);  
		if (rc!=RTNORM || !_tcscmp(temp, _T(""))) break;  

		AcDbText *pText = new AcDbText(asPnt3d(pt2), temp, tStyleId, height);
		postToDb(pText);
		pText->close();
	}

	if (rb.resval.rreal!=height) rb.resval.rreal = height;
	ads_setvar(_T("textsize"), &rb); 
}

ads_real oldWidth = 1.0;
// This is command 'TEXT_WIDTH_FACTOR'
void TextWidthFactor()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 문자 폭 요인 바꾸기(Text Width Factor)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	ads_real width;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if(rc!=RTNORM) {ads_ssfree(ssname); return;}
	ads_printf(_T("\n문자 폭 요인 입력 <%.2lf>:"), oldWidth);  
	rc = ads_getreal(NULL, &width);
	if(rc==RTCAN) {ads_ssfree(ssname); return;}
	if(rc!=RTNORM) width = oldWidth;

	long Length;
	ads_name ename;
	AcDbObjectId eId;
	AcDbObject *pObj;
	Acad::ErrorStatus es;
	ads_sslength(ssname, (Adesk::Int32*)&Length);
	for(int i=0; i<Length; i++) {
		ads_ssname(ssname, i, ename);
		es = acdbGetObjectId(eId, ename);
		es = acdbOpenObject(pObj, eId, AcDb::kForWrite);

		AcDbText *pText = AcDbText::cast(pObj);
		if(pText==NULL) {
			ads_printf(_T("\n선택한 객체 중 %d번째는 문자 객체가 아닙니다."), i+1);    
			pObj->close();
			continue;
		}
		pText->setWidthFactor(width);
		pText->close();
	}
	oldWidth = width;
	ads_ssfree(ssname);
}

ads_real oldLineGap = 0.0;
// This is command 'LINE_TEXT_DRAW'
void LineTextDraw()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 다열 문자 쓰기(Line Text Draw)... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	TCHAR temp[133]; 
	struct resbuf rb;
	ads_getvar(_T("textsize"), &rb);  
	ads_real height = rb.resval.rreal;
	ads_real lineGap = oldLineGap;
	ads_point pt;

	ads_printf(_T("\n문자 크기 <%.2lf>: "), height);  
	int rc = ads_getreal(NULL, &height);
	if(rc==RTCAN) return;
	ads_printf(_T("\n줄 간격 <%.2lf>: "), lineGap);  
	rc = ads_getreal(NULL, &lineGap);
	if(rc==RTCAN) return;
	rc = GetPoint(NULL, _T("\n기준점: "), pt);  
	if(rc!=RTNORM) return;

	while(1) {
		rc = ads_getstring(1, _T("\n문자 입력: "), temp);  
		if(rc!=RTNORM || !_tcscmp(temp, _T(""))) break;  

		AcDbText *pText = new AcDbText(asPnt3d(pt), temp, AcDbObjectId::kNull, height);
		postToDb(pText);
		pText->close();
		pt[Y] -= lineGap;
	}

	if(rb.resval.rreal!=height) rb.resval.rreal = height;
	ads_setvar(_T("textsize"), &rb);  
	if(lineGap!=oldLineGap) oldLineGap = lineGap;
}

// This is command 'WINDOW_SYMBOL_TEXT'
void WindowSymbolText()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 개구부 부호 그리기... "));  

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	CAcModuleResourceOverride temporaryResourceOverride;
//-- by iknow... 2003.05.23 --//	static 으로 이전.
//	COpenSymbolDlg Dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if(Dlg.DoModal()!=IDOK) return;

	int rc;
	ads_point pt;
	CString temp;
	AcGeVector3d vt(0.0, 0.0, 1.0);
	while(1) {
		rc = GetPoint(NULL, _T("\n위치: "), pt);  
		if(rc!=RTNORM) return;
		AcDbObjectId styleId = getTextStyleId(Dlg.m_sTextStyle);
		AcDbCircle *pCircle = new AcDbCircle(asPnt3d(pt), vt, 0.5*Dlg.m_dSymSize);
		AcGePoint3d startPt(pt[X]-0.5*Dlg.m_dSymSize, pt[Y], pt[Z]);
		AcGePoint3d endPt(pt[X]+0.5*Dlg.m_dSymSize, pt[Y], pt[Z]);
		AcDbLine *pLine = new AcDbLine(startPt, endPt);
		temp.Format(_T("%d"), Dlg.m_nSymNum);  
		AcGePoint3d numPt(pt[X], pt[Y]+0.25*Dlg.m_dSymSize, pt[Z]);
		AcGePoint3d symPt(pt[X], pt[Y]-0.25*Dlg.m_dSymSize, pt[Z]);
		AcDbText *pNum = new AcDbText(asPnt3d(pt), temp, 
			styleId, Dlg.m_dTextSize);
		pNum->setHorizontalMode(AcDb::kTextMid);
		pNum->setAlignmentPoint(numPt);
		AcDbText *pSym = new AcDbText(asPnt3d(pt), Dlg.m_sSymText,
			styleId, Dlg.m_dTextSize);
		pSym->setHorizontalMode(AcDb::kTextMid);
		pSym->setAlignmentPoint(symPt);

		pCircle->setLayer(Dlg.m_sSymLayer); 
		pCircle->setColorIndex(Dlg.m_SymColorIndex);
		pLine->setLayer(Dlg.m_sSymLayer); 
		pLine->setColorIndex(Dlg.m_SymColorIndex);
		pNum->setLayer(Dlg.m_sTextLayer); 
		pNum->setColorIndex(Dlg.m_TextColorIndex);
		pSym->setLayer(Dlg.m_sTextLayer); 
		pSym->setColorIndex(Dlg.m_TextColorIndex);
		
		postToDb(pCircle);
		postToDb(pLine);
		postToDb(pNum);
		postToDb(pSym);
		pCircle->close();
		pLine->close();
		pNum->close();
		pSym->close();
	}
}

void removeFromAnyGroup(const AcDbObjectId& idEnt);
bool GetCurViewExtents(AcDbExtents& extents);
double GetPixelUnit();

void TextExplode()
{
	ads_printf(_T("\n>> 문자 분해(Text Explode)... "));  

	if (!CheckFunction()) return;	//-- by iknow... 2004.02.17 --//

	ads_point ptDir;
	VarGetPoint(_T("VIEWDIR"), ptDir);  
	AcGeVector3d vecDir = asVec3d(ptDir);
	vecDir.normalize();
	if (vecDir.isEqualTo(AcGeVector3d(0.0, 0.0, 1.0)) != Adesk::kTrue) {
		ads_printf(_T("\n이 명령은 Plan View (0, 0, 1)에서만 가능합니다."));  
		return;
	}

	int nOsMode, nMirrText;
	VarGetShort(_T("OSMODE"), nOsMode);  
	VarGetShort(_T("MIRRTEXT"), nMirrText);  

	VarSetShort(_T("OSMODE"), 0);  
	VarSetShort(_T("MIRRTEXT"), 1);  
	CmdEchoOnOff(0);

	ads_name ssname;
	struct resbuf *pRbFilter = ads_buildlist(
									-4, _T("<AND"),  
									-4, _T("<OR"), RTDXF0, _T("MTEXT"), RTDXF0, _T("TEXT"), -4, _T("OR>"),   
									-4, _T("<NOT"), 102, _T("{ACAD_REACTORS"), -4, _T("NOT>"),   
									-4, _T("AND>"),  
									RTNONE);
	ads_printf(_T("\n분해할 문자 선택.."));  
	int rc = ads_ssget(NULL, NULL, NULL, pRbFilter, ssname);
	ads_relrb(pRbFilter);
	if (rc != RTNORM) { 
		VarSetShort(_T("OSMODE"), nOsMode);  
		VarSetShort(_T("MIRRTEXT"), nMirrText);  
		return;
	}

	ads_command(RTSTR, _T("_.undo"), RTSTR, _T("begin"), RTNONE);  

	long lCount;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);
	ads_printf(_T("\n%ld개 찾음."), lCount);  

	for (long i=0l; i<lCount; i++) {
		ads_name ename;
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		AcDbObjectId idText;
		if (acdbGetObjectId(idText, ename) != Acad::eOk) continue;

		// 객체가 Group의 일원이면 그 Group에서 빼내야 한다..
		removeFromAnyGroup(idText);

		// 화면 안에 있지 않은 객체가 있으면 zoom을 조절하여 보이도록 해야 한다..
	}

	ads_point ptCen, ptTemp;
	ads_real dViewSize;
	VarGetPoint(_T("VIEWCTR"), ptCen);  
	VarGetReal(_T("VIEWSIZE"), dViewSize);  
	ads_point_set(ptCen, ptTemp);
	ptTemp[1] = ptCen[1] + 0.5*dViewSize;
	ads_command(RTSTR, _T("_.mirror"), RTPICKS, ssname, RTSTR, _T(""),  
				RTPOINT, ptCen, RTPOINT, ptTemp, RTSTR, _T("y"), RTNONE);  

	AcDbExtents extView;
	GetCurViewExtents(extView);
	ads_point ptBase;
	ptBase[0] = extView.minPoint().x;
	ptBase[1] = extView.maxPoint().y;
	ptBase[2] = extView.minPoint().z;
	TCHAR temp[_MAX_PATH];  
	VarGetString(_T("TEMPPREFIX"), temp);  
	_tcscat(temp, _T("ladotext.wmf"));  
	ads_command(RTSTR, _T("_.wmfout"), RTSTR, temp, RTPICKS, ssname, RTSTR, _T(""), RTNONE);  
	ads_command(RTSTR, _T("_.erase"), RTPICKS, ssname, RTSTR, _T(""), RTNONE);  

	ads_ssfree(ssname);

	ads_command(RTSTR, _T("_.wmfin"), RTSTR, temp, RTPOINT, ptBase, RTSTR, _T("2"), RTSTR, _T(""), RTSTR, _T(""), RTNONE); 
	ads_name ename;
	ads_entlast(ename);
	ads_command(RTSTR, _T("_.mirror"), RTENAME, ename, RTSTR, _T(""),  
				RTPOINT, ptCen, RTPOINT, ptTemp, RTSTR, _T("y"), RTNONE); 
	ads_command(RTSTR, _T("_.explode"), RTENAME, ename, RTNONE); 

	ads_point pt1, pt2;
	ads_point_set(asDblArray(extView.minPoint()), pt1);
	ads_point_set(asDblArray(extView.maxPoint()), pt2);
	ads_real dMargin = GetPixelUnit();
	pt1[0] += dMargin; pt1[1] += dMargin;
	pt2[0] -= dMargin; pt2[1] -= dMargin;
	ads_command(RTSTR, _T("_.erase"), RTSTR, _T("p"), RTSTR, _T("r"), RTSTR, _T("w"), 
				RTPOINT, pt1, RTPOINT, pt2, RTSTR, _T(""), RTNONE); 

	ads_printf(_T("\n")); 
	ads_command(RTSTR, _T("_.purge"), RTSTR, _T("b"), RTSTR, _T("*"), RTSTR, _T("n"), RTNONE); // 싫으면 막고...  

	ads_command(RTSTR, _T("_.undo"), RTSTR, _T("end"), RTNONE);  

	VarSetShort(_T("OSMODE"), nOsMode);  
	VarSetShort(_T("MIRRTEXT"), nMirrText);  
}

void removeFromAnyGroup(const AcDbObjectId& idEnt)
{
	AcDbDictionary *pGroupDict = NULL;
	if (acdbCurDwg()->getGroupDictionary(pGroupDict, AcDb::kForRead) != Acad::eOk) 
		return;
//-- by iknow... 2006.5.25 --//
	AcDbDictionaryIterator* pIter = pGroupDict->newIterator();
	//AcDbDictionaryIterator* pIter = pGroupDict->newIterator(AcRx::kDictCollated);
//
	if (!pIter) { pGroupDict->close(); return; }

	do {
		AcDbGroup* pGroup;
		if (pIter->getObject((AcDbObject*&)pGroup, AcDb::kForRead) != Acad::eOk) continue;

		Adesk::UInt32 nIndex;
		if (pGroup->getIndex(idEnt, nIndex) == Acad::eOk) {
			pGroup->upgradeOpen();
			pGroup->remove(idEnt);
		}
	} while (pIter->next());

	delete pIter;
	pGroupDict->close();
}

bool GetCurViewExtents(AcDbExtents& extents)
{
	struct resbuf rb1, rb2;
	ads_getvar(_T("VSMIN"), &rb1); 
	ads_getvar(_T("VSMAX"), &rb2); 
	ads_real dAngle = ads_angle(rb1.resval.rpoint, rb2.resval.rpoint);

	struct resbuf rb;
	ads_getvar(_T("VIEWSIZE"), &rb); 
	ads_real dHeight = rb.resval.rreal;
	ads_real dWidth = dHeight / tan(dAngle);

	ads_point ptCen;
	ads_getvar(_T("VIEWCTR"), &rb1); 
	ads_point_set(rb1.resval.rpoint, ptCen);

	ads_point ptMin;
	ads_polar(ptCen, 1.5*PI, 0.5*dHeight, ptMin);
	ads_polar(ptMin, PI, 0.5*dWidth, ptMin);
	ads_point ptMax;
	ads_polar(ptCen, 0.5*PI, 0.5*dHeight, ptMax);
	ads_polar(ptMax, 0, 0.5*dWidth, ptMax);

	extents.set(asPnt3d(ptMin), asPnt3d(ptMax));

	return true;
}

double GetPixelUnit()
{
	struct resbuf rb;
	ads_getvar(_T("VIEWSIZE"), &rb); 
	ads_real dHeight = rb.resval.rreal;

	struct resbuf rb1;
	ads_getvar(_T("SCREENSIZE"), &rb1); 
	ads_real dSizeX = rb1.resval.rpoint[0];
	ads_real dSizeY = rb1.resval.rpoint[1];
	ads_real dWidth = dHeight * (dSizeX / dSizeY);

	return max(fabs(dWidth/dSizeX), fabs(dHeight/dSizeY));
}

