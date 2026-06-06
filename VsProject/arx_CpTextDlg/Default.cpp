// Default.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>
#include "adslib.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <AcExtensionModule.h>
#include "textdlg.h"
#include <afxcoll.h>
#include "textdlgopt.h"
//#include "extDxfLib.h"
#include "textentmake.h"
//#include "swlock.h"
//#include "isActiveCmd.h"
#include "acDocman.h"

#ifndef GMRADIAN
#define GMRADIAN 0.017453288888889
#endif

CTextDlg TextDlg(CWnd::FromHandle(adsw_acadMainWnd()));
void TextMakeProcess();
int TextInfoCompare(CTextInfo *TI1, CTextInfo *TI2);
void TextListSort();

AcDbObjectId GetTextStyleId(CString textstyle)
{
	Acad::ErrorStatus      es;
	AcDbTextStyleTable *pTable;
	AcDbTextStyleTableIterator *pIter;
	AcDbTextStyleTableRecord *pRecord;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return NULL;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return NULL;	
	}
	TCHAR *str=NULL; 
	AcDbObjectId objId = NULL;
	for( ; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return NULL;
		}
		pRecord->getName(str);
		
		if (!textstyle.CompareNoCase(str)) {
			delete pIter;
			objId = pRecord->objectId();
			pRecord->close();
			pTable->close();
			return objId;
		}
		pRecord->close();
	}
	delete pIter;
	pTable->close();
	return NULL;
}

extern "C" void TextEdit()
{
	ads_printf(_T("\n>> 문자 쓰기 및 수정")); 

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
 // When resource from this ARX app is needed, just
 // instantiate a local CTemporaryResourceOverride
	CAcModuleResourceOverride thisResource;

	///Text & MText 개체들 받아오기.../////////////////////////////////////////
	int status;
	int option=0;
	status = ads_initget(0, _T("C M"));
	if (status!=RTNORM) {
		ads_fail(_T(" ads_initget fail.\n")); 
		return;
	}
	TCHAR result[20]; 
//-- by iknow... 2005.12.15 --//	기본값을 수정 모드로 변경...
	status = ads_getkword(_T("\n생성(C)/수정(M) <M> : "), result);	//status = ads_getkword("\n<생성(C)>/수정(M): ", result); 
//
	if (status == RTNONE) {
		_tcscpy(result, _T("M"));	//-- by iknow... 2005.12.15 --// strcpy(result, "C"); 
		status = RTNORM;
	}
	if (status != RTNORM) return;
	ads_name ssname;
	if (!_tcscmp(result, _T("M"))) { //수정 모드 
		struct resbuf *filter;

		filter = ads_buildlist(-4, _T("<or"), 
								RTDXF0, _T("TEXT"), 
								RTDXF0, _T("MTEXT"), 
								-4, _T("or>"), 
								NULL);
		if (!filter) {
			ads_fail(_T(" Create to filter.\n")); 
			return;
		}
		status = ads_ssget(NULL, NULL, NULL, filter, ssname);
		ads_relrb(filter);
		long count;
		switch (status) {
		case RTNORM :
			if (ads_name_nil(ssname)) break;
			if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) {
				//ads_fail(" 선택 오류.\n");
				return;
			}
			ads_name_set(ssname, _TDO.m_ssname); //ssname -> _TDO.m_ssname
			TextListSort();
			
			switch (count) {
			case 0 : option = 0; break; //새로운 추가기능.
			case 1 : option = 2; break; //한줄 수정 및 추가기능
			default : option = 1; break;//여러줄 수정 및 추가불가기능.
			}
			break;
		case RTERROR : option = 0; break;
		case RTCAN : return;
		default :
			ads_fail(_T(" 선택 오류.\n"));  
			return;
		}
	}
	//////////////////////////////////////////////////////////////////////////////
	
	/////////////////////////////////////////////////////
	//Style의 폭과 높이 가져오기.
	ads_name ename;
	struct resbuf *buf, *rb, *ls;
	struct resbuf scale;
	ads_getvar(_T("LTSCALE"), &scale); 
	if (option) { //선택한 개체가 있다면.. 선택 개체로부터 스타일과 값 유도..
		ads_ssname(ssname, 0, ename);
		rb = ads_entget(ename);
		if (rb) {
			ls = dxf(rb, 7);
//-- by iknow... 2007.5.4 --// 할당 및 해제 방법 변경..
			if (_TDO.m_style) 
			{
				free(_TDO.m_style); 
				_TDO.m_style = _tcsdup(ls->resval.rstring); 
			}
			//if (_TDO.m_style) delete _TDO.m_style; _TDO.m_style = _tcsdup(ls->resval.rstring); 
			ls = dxf(rb, 40);
			_TDO.m_height = ls->resval.rreal / scale.resval.rreal;
			ls = dxf(rb, 0);
			if (_tcsicmp(_T("MTEXT"), ls->resval.rstring)) {//Text   
				ls = dxf(rb, 72);
				_TDO.m_hjustify = ls->resval.rint; 
				ls = dxf(rb, 41);
				_TDO.m_width = ls->resval.rreal;
			} else { //MText
				_TDO.m_width = 1;
				ls = dxf(rb, 71);
				if (ls->resval.rint < 4)  //위쪽
					_TDO.m_hjustify = ls->resval.rint - 1;
				else if (ls->resval.rint < 7) //중간
					_TDO.m_hjustify = ls->resval.rint - 4;
				else _TDO.m_hjustify = ls->resval.rint - 7; //아래
			}
			//ls = dxf(rb, 73);
			//_TDO.m_vjustify = ls->resval.rint; 
			//if (_TDO.m_vjustify != 0) _TDO.m_vjustify --;
			ls = dxf(rb, 50); //angle
			_TDO.m_angle = ls->resval.rreal / GMRADIAN;
			ls = dxf(rb, 8); //layer
			//strcpy(_TDO.m_layer, ls->resval.rstring);
			if (_TDO.m_layer) delete _TDO.m_layer; _TDO.m_layer = _tcsdup(ls->resval.rstring); // modified by lado   
			ls = dxf(rb, 62); //color
			if (ls) _TDO.m_color = ls->resval.rint;
			else _TDO.m_color = 256;
		} else goto DEFAULT;
		ads_relrb(rb);
	} 
	else {
DEFAULT:
		_TDO.m_color = -1; //bylayer
		buf = ads_tblsearch(_T("STYLE"), _TDO.m_style, 0);  
		if (buf) {
			ls = dxf(buf, 40);
			if (_TDO.m_height <= 0)
				_TDO.m_height = ls->resval.rreal;
			if (_TDO.m_height == 0) _TDO.m_height = 3;
			ls = dxf(buf, 41);
			if (_TDO.m_width <= 0)
				_TDO.m_width = ls->resval.rreal;
			ads_relrb(buf);
		}
	}

	TextDlg.m_style = _TDO.m_style;
	TextDlg.m_layer = _TDO.m_layer;
	TextDlg.m_linespace = _TDO.m_linespace;
	TextDlg.m_angle = _TDO.m_angle;
	TextDlg.m_height = _TDO.m_height;
	TextDlg.m_width = _TDO.m_width;
	TextDlg.m_winheight = _TDO.m_winheight;
	TextDlg.m_winwidth = _TDO.m_winwidth;
	TextDlg.m_set_space = _TDO.m_set_space;
	TextDlg.m_hjustify = _TDO.m_hjustify;
	//TextDlg.m_vjustify = _TDO.m_vjustify;
	TextDlg.m_color = _TDO.m_color;
	TextDlg.SetOption(option);
	if (TextDlg.DoModal() == IDOK) {
		if (!option && !_TDO.GetTextCount()) {
			ads_ssfree(_TDO.m_ssname);
			return;
		}
		acDocManager->lockDocument(acDocManager->mdiActiveDocument());
		TextMakeProcess();
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
	} else ads_ssfree(_TDO.m_ssname);
	_TDO.RemoveAllText(); //Text Infomation Clear
	_TDO.m_TextList.RemoveAll();
}

//두개의 정보를 비교해서 값을 돌려준다.
// 0 : 일치   1 : TI1    -1 : TI2
//기준 Y > X > Z순으로... 단 Y는 큰것이지만 나머지는 작은것을 중점으로 함.
int TextInfoCompare(CTextInfo *TI1, CTextInfo *TI2)
{
	if (TI1->ip[Y] > TI2->ip[Y]) 
		return 1;
	if (TI1->ip[Y] < TI2->ip[Y]) 
		return -1;
	
	//Y값 동일
	if (TI1->ip[X] < TI2->ip[X]) 
		return 1;
	if (TI1->ip[X] > TI2->ip[X]) 
		return -1;
	
	//X값 동일
	if (TI1->ip[Z] < TI2->ip[Z]) 
		return 1;
	if (TI1->ip[Z] > TI2->ip[Z]) 
		return -1;
	
	//Z값 동일
	return 0; //일치
}

//순차적으로 RichEdit에 올리기 위해서 좌표값을 비교하여 선택한 개체들을
//정렬하는 루틴이다.
void TextListSort()
{
	CTextInfo *CTI=NULL, *nCTI;
	ads_name ename, rname;
	ads_point ip;
	struct resbuf *rb, *ls;
	POSITION pos;
	CString str;
	BOOL MTEXT;
	long count, index, length;
	int status;

	if (ads_sslength(_TDO.m_ssname, (int32_t*)&count)!=RTNORM) 
		return;
	_TDO.m_TextList.RemoveAll();
	for (int i=0; i<count; i++) {
		ads_ssname(_TDO.m_ssname, i, ename);

		rb = ads_entget(ename);
		str.Empty();
		MTEXT = FALSE;
		if (rb) {
			ls = dxf(rb, 0);
			if (!_tcscmp(ls->resval.rstring, _T("MTEXT"))) MTEXT = TRUE;  
			ls = dxf(rb, 1);
			if (ls) 
				str =  ls->resval.rstring;  // x64...
			//MTEXT상에서 New Line코드로써 '\\P'코드가 들어가 있음.
			if (MTEXT) { // '\\P' Code 없애기...
				CString tmp1, tmp2;
				do {
					length = str.GetLength();
					tmp1.Empty();
					tmp2.Empty();
					index = str.Find(_T("\\P"));
					if (index != -1) {
						if (index+2 < length) {
							tmp1 = str.Left(index);
							tmp2 = str.Right(length-index-2);
							if (!tmp1.IsEmpty())
								str = tmp1 + _T(" ") + tmp2 + _T("\0");	   
							else str = tmp2 + _T("\0");   
						} else {
							tmp1 = str.Left(index);
							tmp1 += _T("\0");  
							str = tmp1;
						}
					}
				} while (index != -1);
			}
			////////////////////////////////////////////////////
			ls = dxf(rb, -1);
			ads_name_set(ls->resval.rlname, rname);
			ls = dxf(rb, 10);
			ip[X] = ls->resval.rpoint[X];
			ip[Y] = ls->resval.rpoint[Y];
			ip[Z] = ls->resval.rpoint[Z];
		}
		//개체 생성.
		if (!str.IsEmpty()) {
			CTI = new(CTextInfo);
			ads_name_set(rname, CTI->en);
			CTI->ip[X] = ip[X];
			CTI->ip[Y] = ip[Y];
			CTI->ip[Z] = ip[Z];
			CTI->text = str;

			///////////Insert Sorting....///////////////////////////
			if (_TDO.m_TextList.IsEmpty()) 
				_TDO.m_TextList.AddHead(CTI);
			else {
				pos = _TDO.m_TextList.GetHeadPosition();
				nCTI = (CTextInfo *)_TDO.m_TextList.GetAt(pos);
				status = TextInfoCompare(CTI, nCTI);
				switch (status) {
				case 0 : case 1 : _TDO.m_TextList.AddHead(CTI); //Head와 비교
					break;
				case -1 : 
						while (pos) { //다음 노드들과 비교
							_TDO.m_TextList.GetNext(pos);
							if (pos == NULL) _TDO.m_TextList.AddTail(CTI);
							else {
								nCTI = (CTextInfo *)_TDO.m_TextList.GetAt(pos);
								status = TextInfoCompare(CTI, nCTI);
								if (status != -1) { //크거나 같으면 현노드 앞에 삽입
									_TDO.m_TextList.InsertBefore(pos, CTI);
									break;
								} //end if
							} //end else
						} //end while
					break;
				} //end switch
			} //end else
			///////////End Insert Sorting/////////////////////////////////
		} //end if
		/////////////////////////////

		ads_relrb(rb);
	}
}

void TextEntityModify(CTextInfo *TI, CString text)
{
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	AcDbText *pText=NULL;
	AcDbMText *pMText=NULL;
	double scale;
	struct resbuf sc;

	acdbGetObjectId(objId, TI->en);
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)!=Acad::eOk) return;
	if (pEnt->isKindOf(AcDbText::desc())) {
		pText = AcDbText::cast(pEnt);
		pText->setTextString(text.GetBuffer(0));
		//해당 적용 여부에 따른 데이타 변경 작업
		ads_getvar(_T("LTSCALE"), &sc);  
		scale = sc.resval.rreal;
		if (_TDO.m_stylechk) 
			pText->setTextStyle(GetTextStyleId(_TDO.m_style));
		if (_TDO.m_anglechk) 
			pText->setRotation(_TDO.m_angle * GMRADIAN);
		if (_TDO.m_heightchk) 
			pText->setHeight(_TDO.m_height * scale);
		if (_TDO.m_widthchk) 
			pText->setWidthFactor(_TDO.m_width);
		if (_TDO.m_horchk) {
			if (pText->horizontalMode() != 0) 
				pText->setPosition(pText->alignmentPoint());
			switch (_TDO.m_hjustify) {
			case 0 : pText->setHorizontalMode(AcDb::kTextLeft); break;
			case 1 : pText->setHorizontalMode(AcDb::kTextCenter); break;
			case 2 : pText->setHorizontalMode(AcDb::kTextRight); break;
			}
			AcGePoint3d pt10;
			pt10 = pText->position();
			pText->setAlignmentPoint(pt10);
		}
	} else {
		pMText = AcDbMText::cast(pEnt);
		pMText->setContents(text.GetBuffer(0));
		//해당 적용 여부에 따른 데이타 변경 작업
		ads_getvar(_T("LTSCALE"), &sc);  
		scale = sc.resval.rreal;
		if (_TDO.m_stylechk) 
			pMText->setTextStyle(GetTextStyleId(_TDO.m_style));
		if (_TDO.m_anglechk) 
			pMText->setRotation(_TDO.m_angle * GMRADIAN);
		if (_TDO.m_heightchk) 
			pMText->setTextHeight(_TDO.m_height * scale);
		if (_TDO.m_horchk) {
			/*if (pMText->horizontalMode() != 0) 
				pMText->setLocation(pMText->alignmentPoint());
			switch (_TDO.m_hjustify) {
			case 0 : pMText->setHorizontalMode(AcDb::kTextLeft); break;
			case 1 : pMText->setHorizontalMode(AcDb::kTextCenter); break;
			case 2 : pMText->setHorizontalMode(AcDb::kTextRight); break;
			}
			AcGePoint3d pt10;
			pt10 = pMText->location();
			pMText->setAlignmentPoint(pt10);
			*/
			switch (_TDO.m_hjustify) {
			case 0:
				if (pMText->attachment() >= 1 && pMText->attachment() <= 3)
					pMText->setAttachmentMovingLocation(AcDbMText::kTopLeft);
				else if (pMText->attachment() >= 4 && pMText->attachment() <= 6)
					pMText->setAttachmentMovingLocation(AcDbMText::kMiddleLeft);
				else if (pMText->attachment() >= 7 && pMText->attachment() <= 9)
					pMText->setAttachmentMovingLocation(AcDbMText::kBottomLeft);
				break;
			case 1:
				if (pMText->attachment() >= 1 && pMText->attachment() <= 3)
					pMText->setAttachmentMovingLocation(AcDbMText::kTopCenter);
				else if (pMText->attachment() >= 4 && pMText->attachment() <= 6)
					pMText->setAttachmentMovingLocation(AcDbMText::kMiddleCenter);
				else if (pMText->attachment() >= 7 && pMText->attachment() <= 9)
					pMText->setAttachmentMovingLocation(AcDbMText::kBottomCenter);
				break;
			case 2:
				if (pMText->attachment() >= 1 && pMText->attachment() <= 3)
					pMText->setAttachmentMovingLocation(AcDbMText::kTopRight);
				else if (pMText->attachment() >= 4 && pMText->attachment() <= 6)
					pMText->setAttachmentMovingLocation(AcDbMText::kMiddleRight);
				else if (pMText->attachment() >= 7 && pMText->attachment() <= 9)
					pMText->setAttachmentMovingLocation(AcDbMText::kBottomRight);
				break;
			} // modified by lado
		}
	}
	if (_TDO.m_layerchk) 
		pEnt->setLayer(_TDO.m_layer);
	if (_TDO.m_colorchk) 
		pEnt->setColorIndex(_TDO.m_color);
	pEnt->close();
}

//Multi Text 수정
void TextMultiModify()
{
	if (!_TDO.GetTextCount()) { //RichEdit에 아이템이 없음
		//선택한 아이템을 삭제하기.
		ads_command(RTSTR, _T("_ERASE"), RTPICKS, _TDO.m_ssname, RTSTR, _T(""), 0);  
		ads_name_clear(_TDO.m_ssname);
		return; 
	}
	long count;
	if (ads_sslength(_TDO.m_ssname, (int32_t*)&count)!=RTNORM) {
		ads_fail(_T(" 선택 오류.\n"));  
		return;
	}

	POSITION pos = _TDO.GetTextHeadPosition(); //Text Position 초기화
	POSITION listpos = _TDO.m_TextList.GetHeadPosition();
	CTextInfo *TI=NULL;
	CString text;
	TCHAR *nulltest=NULL;  
	BOOL NULL_TEXT;
	
	while (listpos) {
		TI = (CTextInfo *)_TDO.m_TextList.GetNext(listpos);
		
		if (pos) { //개체 수정
			text = _TDO.GetNextText(pos);
			if (text.IsEmpty()) {
				//ads_command(RTSTR, "_ERASE", RTENAME, TI->en, RTSTR, "", 0);	
				ads_entdel(TI->en);
				continue;
			}
			//아무 내용이 없고 빈 공백만 있다면.
			NULL_TEXT = TRUE;
			nulltest = text.GetBuffer(text.GetLength());
			while (*nulltest) {
				if (*nulltest != _T(' ')) NULL_TEXT = FALSE;  
				nulltest++;
			}
			if (NULL_TEXT) {
				ads_entdel(TI->en); //삭제하고 다음으로 넘어간다.
				continue;
			}
			
			TextEntityModify(TI, text);
		} else { //개체 삭제
			ads_entdel(TI->en);
		}
	}
}

//Text 수정 및 추가
//MText를 기준으로 선택하면 현재 중복될수가 있다.
//AcDbMText::actualHeight() 함수를 이용하여 이를 보정해야 한다.
//그런 경우가 없다고 가정하고 수정하지 않는다.
void TextSingleModifyPlus()
{
	long count;
	if (ads_sslength(_TDO.m_ssname, (int32_t*)&count)!=RTNORM) {
		ads_fail(_T(" 선택 오류.\n"));  
		return;
	}

	POSITION pos = _TDO.GetTextHeadPosition(); //Text Position 초기화
	POSITION listpos = _TDO.m_TextList.GetHeadPosition();
	CTextInfo *TI=NULL;
	CString text;
	struct resbuf sc, *rb=NULL, *ls=NULL;
	double scale;
	ads_point p, p1;
	BOOL NULL_TEXT;
	TCHAR *nulltest=NULL;  
	
	ads_getvar(_T("LTSCALE"), &sc);  
	scale = sc.resval.rreal;
	
	if (listpos) {
		TI = (CTextInfo *)_TDO.m_TextList.GetNext(listpos);
		
		if (pos) { //개체 수정
			text = _TDO.GetNextText(pos);
			rb = ads_entget(TI->en);
			if (rb) { //위치 가져오기
				ls = dxf(rb, 10);
				if (ls) {
					p[X] = ls->resval.rpoint[X];
					p[Y] = ls->resval.rpoint[Y];
					p[Z] = ls->resval.rpoint[Z];
				}
			}
			if (text.IsEmpty()) {
				ads_entdel(TI->en);
			} else {
				//아무 내용이 없고 빈 공백만 있다면.
				NULL_TEXT = TRUE;
				nulltest = text.GetBuffer(text.GetLength());
				while (*nulltest) {
					if (*nulltest != _T(' ')) NULL_TEXT = FALSE;  
					nulltest++;
				}
				if (NULL_TEXT) {
					ads_entdel(TI->en); //삭제하고 다음으로 넘어간다.
				} else TextEntityModify(TI, text);
			}		
		} else { //개체 삭제
			ads_entdel(TI->en);
		}
	}
	
	if (!pos) return;
	//두번째 개체부터는 삽입
	TCHAR *newtext=_T("");  
	double dist, angle, textangle;
	double height;
	CString str;

	if (_TDO.m_height == 0) _TDO.m_height = 0.2;
	height = _TDO.m_height * scale;
	//찍을 위치 계산
	count = _TDO.GetTextCount(); 
	if (_TDO.m_set_space == 0) {
		//dist = _TDO.m_linespace;
		dist = _TDO.m_linespace * scale; // modified by lado - 줄간격 또한 현재 scale을 적용시킨다.
	} else dist = (_TDO.m_winheight) / (double)(count+1);
	//dist = _TDO.m_linespace;
	count = 1;
	//Offset Angle 계산
	angle = _TDO.m_angle - 90;
	if (angle < 0) angle += 360;
	//alignment
	angle = angle * GMRADIAN;
	textangle = _TDO.m_angle * GMRADIAN;

	if (dist == 0) dist = height + height*0.5;

	while (pos) {
		str = _TDO.GetNextText(pos);
		newtext = str.GetBuffer(str.GetLength());
		NULL_TEXT = TRUE;
		nulltest = newtext;
		while (*nulltest) {
			if (*nulltest != _T(' ')) NULL_TEXT = FALSE;  
			nulltest++;
		}
		if (!NULL_TEXT) {
			ads_polar(p, angle, dist*count, p1);
			TextEntMake(newtext, p1, _TDO.m_hjustify, _TDO.m_vjustify, height, 
				_TDO.m_width, textangle, _TDO.m_style, _TDO.m_layer, _TDO.m_color);
		}
		count++;
	}
}

void TextCreate()
{
	int count;

	if (!(count = _TDO.GetTextCount())) return; //아이템이 없음
	POSITION pos = _TDO.GetTextHeadPosition(); //Text Position 초기화

	ads_point p, p1;
	TCHAR *text=_T("");  
	int status;
	double dist, angle, textangle;
	double height;

	status = GetPoint(NULL, _T("\n시작점 : "), p);  

	if (status!=RTNORM)	{
		ads_printf(_T("\nCancel.."));  
		return;
	}
	struct resbuf sc;
	ads_getvar(_T("DIMSCALE"), &sc);  
	double scale = sc.resval.rreal;

	if (_TDO.m_height == 0) _TDO.m_height = 0.2;

	height = _TDO.m_height * scale;
	//찍을 위치 계산
	if (_TDO.m_set_space == 0) {
		//dist = _TDO.m_linespace;
		dist = _TDO.m_linespace * scale; // modified by lado - 줄간격 또한 현재 scale을 적용시킨다.
		count = 0;
	} else {
		//Alignment 고려. 글자 두께 고려. 
		dist = (_TDO.m_winheight) / (double)(count+1);
		switch (_TDO.m_hjustify) {
		case 1 : p[X] += _TDO.m_winwidth / 2; break; //center
		case 2 : p[X] += _TDO.m_winwidth; break; //right
		}
		p[Y] -= height/2;
		count = 1;
	}
	if (dist == 0) dist = height + height*0.5;
	//Offset Angle 계산
	angle = _TDO.m_angle - 90;
	if (angle < 0) angle += 360;
	
	BOOL NULL_TEXT;
	
	TCHAR *nulltest=NULL;  
	CString str;
	angle = angle * GMRADIAN;
	textangle = _TDO.m_angle * GMRADIAN;
	
	while (pos) {
		str = _TDO.GetNextText(pos);
		//strcpy(text, str.GetBuffer(str.GetLength()));
		text = str.GetBuffer(str.GetLength());
		//text = (char *)MTextBuf.GetNext(pos);
		NULL_TEXT = TRUE;
		nulltest = text;
		while (*nulltest) {
			if (*nulltest != _T(' ')) NULL_TEXT = FALSE;  
			nulltest++;
		}
		if (!NULL_TEXT) {
			ads_polar(p, angle, dist*count, p1);
			TextEntMake(text, p1, _TDO.m_hjustify, _TDO.m_vjustify, height, 
				_TDO.m_width, textangle, _TDO.m_style, _TDO.m_layer, _TDO.m_color);
		}
		count++;
	}
}

void TextMakeProcess()
{
	int option;

	_TDO.m_linespace = TextDlg.m_linespace;
	_TDO.m_angle = TextDlg.m_angle;
	_TDO.m_height = TextDlg.m_height;
	_TDO.m_width = TextDlg.m_width;
	_TDO.m_winheight = TextDlg.m_winheight;
	_TDO.m_winwidth = TextDlg.m_winwidth;
	_TDO.m_set_space = TextDlg.m_set_space;
	_TDO.m_hjustify = TextDlg.m_hjustify;
	//_TDO.m_vjustify = TextDlg.m_vjustify;
	_TDO.m_colorchk = TextDlg.m_colorchk;
	_TDO.m_stylechk = TextDlg.m_stylechk;
	_TDO.m_layerchk = TextDlg.m_layerchk;
	_TDO.m_verchk = TextDlg.m_verchk;
	_TDO.m_horchk = TextDlg.m_horchk;
	_TDO.m_heightchk = TextDlg.m_heightchk;
	_TDO.m_widthchk = TextDlg.m_widthchk;
	_TDO.m_anglechk = TextDlg.m_anglechk;
	_TDO.m_color = TextDlg.m_color;
//-- by iknow... 2007.5.4 --//  비스타 오류로 할당 방식 변경..
	_TDO.m_layer = _tcsdup(TextDlg.m_layer);
	_TDO.m_style = _tcsdup(TextDlg.m_style);
	//_TDO.m_layer = TextDlg.m_layer.GetBuffer(TextDlg.m_layer.GetLength()+1);
	//_TDO.m_style = TextDlg.m_style.GetBuffer(TextDlg.m_style.GetLength()+1);
//
	option = TextDlg.m_option;

	switch (option) {
	case 0 : TextCreate(); break;
	case 1 : TextMultiModify(); break;
	case 2 : TextSingleModifyPlus(); break;
	}
	ads_ssfree(_TDO.m_ssname);	
}
