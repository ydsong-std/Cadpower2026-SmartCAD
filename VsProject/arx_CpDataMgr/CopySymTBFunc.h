#ifndef _COPY_SYM_TB_FUNC_
#define _COPY_SYM_TB_FUNC_

// 이 함수를 호출하기 전에 pTarget이 이미 DB에 상주하는 상태여야 한다.
extern "C" Acad::ErrorStatus 
copySymbolTableRecord(AcDbSymbolTableRecord* pTarget, AcDbSymbolTableRecord* pSource);

extern "C" Acad::ErrorStatus 
dealDimStyleStuff(AcDbDatabase* pSourceDB,
				AcDbDimStyleTableRecord* pSourceRcd,
				AcDbDatabase* pTargetDB,
				bool bOverwrite);

#endif // _COPY_SYM_TB_FUNC_