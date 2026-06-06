#ifndef _DIMSTYLE_FUNC_H_
#define _DIMSTYLE_FUNC_H_

#include "stdafx.h"

//===========================================================================================
//
//  FILE:       DimstyleFunc.h
//
//  PROJECT:    LeaderUi
//
//  AUTHOR:     iknow
//
//  DATE:       2003.03.06
//
//  COMMENTS:   치수 관련 함수.
//              심볼 테이블 레코드에 대입연산자가 없는관계로...   ㅠㅠ
//				하나 하나 직접 입력하거나. 데이터 베이스를 사용하는 트릭으로 구성.
//
//===========================================================================================

// Includes

bool IsOverride(AcDbDatabase* pDb, AcDbObjectId dimId);
bool IsOverride(AcDbDatabase* pDb, AcDbDimStyleTableRecord* pRec);

Acad::ErrorStatus 
addDimstyle(const TCHAR *strRef, const TCHAR *strAdd); 

Acad::ErrorStatus																		
copyDimstyleData(AcDbDimStyleTableRecord* source, AcDbDimStyleTableRecord* target);	

Acad::ErrorStatus
copyDimstyle(AcDbDimStyleTableRecord* source, AcDbDimStyleTableRecord* target);


#endif//_DIMSTYLE_FUNC_H_