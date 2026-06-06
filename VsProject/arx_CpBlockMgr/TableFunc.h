#ifndef _TABLE_FUNC_H_
#define _TABLE_FUNC_H_

//-- by iknow... 2007.5.2 --// CpMacro.h »ç¿ë..
//#define PI 3.14159265358979323846
//#define RTD(x) (((x) * 180.0) / 3.14159265358979323846)
//#define DTR(x) (3.14159265358979323846 * ((x) / 180.0))


void DrawLightSymbolLegend(int& Language, BOOL& Comment, 
		TCHAR TextStyle[256], TCHAR TextLayer[256], double& TextHeight, int& TextColor, 
		TCHAR TitleStyle[256], TCHAR TitleLayer[256], double& TitleHeight, int& TitleColor, 
		TCHAR WorkPath[_MAX_PATH]); 

bool DrawBlockLegend(const AcDbObjectIdArray& idarrBlkDef
					, AcDbObjectId idTextStyle
					, const TCHAR* strTextLayer 
					, double dTextHeight
					, int nTextColor
					, const TCHAR* strLineLayer 
					, int nLineColor
					, bool bNested
					);

#endif // _TABLE_FUNC_H_