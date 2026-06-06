#ifndef _IMPORT_FUNC_H_
#define _IMPORT_FUNC_H_

bool GetBlockXRecord(const TCHAR* pszFile, TCHAR* pszResult);	
bool GetBlockAttDef(const TCHAR* pszFile, TCHAR* pszResult);	

int CallWallOpenDlg(int nWidth, bool bPlan);
int Wot4Export(int Wid_Wot_Flag
			   , int * angle_check
			   , double * wall_width
			   , double * wall_thick
			   , double * bkin_angle
			   , double * bkin_point
			   , double * lm_base_point
			   );
int CallWOT(bool bPlan
			, int * angle_check
			, double * wall_width
			, double * wall_thick
			, int * draw_sill
			, double * bkin_angle
			, double * bkin_point
			, double * lm_base_point
			);

int ColorSelect(UINT& ColorIndex, BOOL LogicalColor, UINT LayerColor, UINT BlockColor);

bool InsertIntoAoWall(AcDbObjectId idBlkDef
					, AcGePoint3d ptInsert
					, double dScaleX
					, double dScaleY
					, double dWidth
					, bool bDrawSill
					, TCHAR* pszLayer	
					, int nColor
					);

bool RegisterForm(long lObjId);
bool SetFormBTRwDWGProps(long lObjId);

int CallAttrDlg(LONG_PTR lObjId);	//-- by iknow... 2007.4.30 --// x64 Migration  long -> LONG_PTR

#endif // _IMPORT_FUNC_H_