#include "stdafx.h"
#include "charchange.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "swlock.h"

#include "TextFunc.h" // added by lado

void _changeMTextStr(TCHAR *text, int ch) 
{
	bool isfirst;
	TCHAR *str; 
	bool slash;
	bool defineFont;

	str = text;
	slash = false;
	defineFont = false;
	isfirst = false;
	while (*str) {
		if (*str == _T('\\') && !defineFont) { 
			slash = true;
		} else {
			if (slash && (*str == _T('F') || *str == _T('f'))) { 
				defineFont = true;
			} else if (slash && *str == _T('L')); //start underline code    
			else if (slash && *str == _T('l')); //end underline code   
			else if (slash && (*str == _T('P') || *str == _T('p'))) isfirst = false; //new line code   
			else {
				if (defineFont) {
					if (*str == _T(';')) defineFont = false;  
				} else {
					switch (ch) {
					case 0 : //대문자로
						if (*str >= _T('a') && *str <= _T('z')) 
							*str = _toupper(*str);
						break;
					case 1 : //소문자로
						if (*str >= _T('A') && *str <= _T('Z')) 
							*str = _tolower(*str);
						break;
					default : //첫문자만 대문자로..
						if (*str >= _T('a') && *str <= _T('z') && !isfirst) { 
							*str = _toupper(*str);
							isfirst = true;
						} else if (*str >= _T('A') && *str <= _T('Z')) { 
							if (!isfirst) isfirst = true;
							else *str = _tolower(*str);
						} else if (*str == _T(' ')) isfirst = false;	 			
					} //end switch 
				} //end if
			} //end else
			slash = false;
		}
		str++;
	}//end while
}

void _changeTextStr(TCHAR *text, int ch)  
{
	bool isfirst;
	TCHAR *str;  
	bool Per1, Per2;
	switch (ch) {
	case 0 :
		text = _tcsupr(text);  
		break;
	case 1 :
		text = _tcslwr(text);  
		break;
	case 2 :
		isfirst = false;
		Per1 = Per2 = false;
		str = text;
		while (*str) {
			if (*str == _T('%')) {  
				if (!Per1) Per1 = true;
				else if (!Per2) Per2 = true;
				isfirst = false;
			} else if (Per1 && Per2) {
				switch (*str) {
				case _T('U') : case _T('u') :  
				case _T('O') : case _T('o') : 
				case _T('D') : case _T('d') : 
				case _T('P') : case _T('p') : 
				case _T('C') : case _T('c') : 
				case _T('%') : break; //special code Skip   
				}
				Per1 = Per2 = false;
			} else if (*str >= _T('a') && *str <= _T('z') && !isfirst) {  
				*str = _toupper(*str);
				isfirst = true;
			} else if (*str >= _T('A') && *str <= _T('Z')) {  
				if (!isfirst) isfirst = true;
				else *str = _tolower(*str);
			} else if (*str == _T(' ')) isfirst = false;  
			str++;
		}
		break;
	}
}

//TEXT와 MTEXT가 기능이 다르다...
void CharChangeProcess(ads_name& ssname, long count, int ch)
{
	ads_name ename;
	AcDbText *pText=NULL;
	AcDbMText *pMText = NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	BOOL ISMTEXT;
	TCHAR *str;  
	
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);

		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : ObjectID를 획득하지 못했습니다."));   
			return;
		}
		if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : Entity를 획득하지 못했습니다."));   
			return;
		}
		if (pEnt->isKindOf(AcDbText::desc())) ISMTEXT = FALSE;
		else ISMTEXT = TRUE;

		if (ISMTEXT) {
			pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
			if (pMText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail."));  
				return;
			}
			str = pMText->contents();
			_changeMTextStr(str, ch);
			pMText->setContents(str);
			free(str);
		} else {
			pText = (AcDbText *)AcDbEntity::cast(pEnt);
			if (pText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail."));  
				return;
			}
			str = pText->textString();
			_changeTextStr(str, ch);
			pText->setTextString(str);
			free(str);
		}
		
		pEnt->close();
	}
	ads_printf(_T("............OK!!!\n"));  
}

/*void CharChangeProcess(ads_name& ssname, long count, int ch)
{
	struct resbuf *rb, *trb;
	ads_name ename;
	char *str;
	bool isfirst;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		
		rb = ads_entget(ename);

		trb = dxf(rb, 1); //문자열 가져오기
		switch (ch) {
		case 0 :
			trb->resval.rstring = _strupr(trb->resval.rstring);
			break;
		case 1 :
			trb->resval.rstring = _strlwr(trb->resval.rstring);
			break;
		case 2 :
			isfirst = false;
			str = trb->resval.rstring;
			while (*str) {
				if (*str >= 'a' && *str <= 'z' && !isfirst) {
					*str = _toupper(*str);
					isfirst = true;
				} else if (*str >= 'A' && *str <= 'Z') {
					if (!isfirst) isfirst = true;
					else *str = _tolower(*str);
				} else if (*str == ' ') isfirst = false;
				str++;
			}
			break;
		}
		ads_entmod(rb);
		ads_relrb(rb);
	}
	ads_printf("............OK!!!\n");
}*/

void CharChange()
{
	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	static struct resbuf rb_appname = {NULL, RTSTR};
	ads_name ssname;
	TCHAR ch;  

	int status;
	status = ads_initget(0, _T("U L F"));
	if (status!=RTNORM) {
		ads_fail(_T(" ads_initget fail.\n"));  
		return;
	}
	TCHAR result[20];  
	status = ads_getkword(_T("\nText를 대문자(U)/소문자(L)/첫자대문자(F) ? <U> : "), result);  
	if (status == RTCAN) return;
	if (status == RTNONE) {
		_tcscpy(result, _T("U"));  
		status = RTNORM;
	}
	if (!_tcscmp(result, _T("U"))) ch = 0;  
	else if (!_tcscmp(result, _T("L"))) ch = 1;  
	else if (!_tcscmp(result, _T("F"))) ch = 2;  
 
	switch (ch) {
	case 0 :
		ads_printf(_T("\n대문자로 바꿀 Text를 선택..\n"));  
		break;
	case 1 :
		ads_printf(_T("\n소문자로 바꿀 Text를 선택..\n"));  
		break;
	case 2 :
		ads_printf(_T("\n영문첫자만 대문자로 바꿀 Text를 선택..\n"));  
		break;
	}

	struct resbuf *filter;

	filter = ads_buildlist(-4, _T("<or"), 
							RTDXF0, _T("TEXT"), 
							RTDXF0, _T("MTEXT"), 
							-4, _T("or>"), 
							NULL);
	if (!filter) {
		ads_fail(_T(" 필터 초기화 실패...\n")); 
		return;
	}
	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	long count;
	if (status == RTNORM) {
		if (ads_name_nil(ssname)) {
			ads_ssfree(ssname);
			return;
		}
		if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) {
			ads_ssfree(ssname);
			return;
		}
		CharChangeProcess(ssname, count, ch);
	}
	ads_ssfree(ssname);
}
