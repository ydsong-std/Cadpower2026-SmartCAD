#ifndef _EXPORT_FUNC_H_
#define _EXPORT_FUNC_H_

extern "C" int CallWallOpenDlg(int nWidth, bool bPlan); // added by lado
extern "C" int Wot4Export(int Wid_Wot_Flag
						  , int * angle_check
						  , double * wall_width
						  , double * wall_thick
						  , int * draw_sill
						  , double * bkin_angle
						  , double * bkin_point
						  , double * lm_base_point
						  ); // added by lado
extern "C" bool WallOpenTrimEx(ads_point ptBase, ads_real angDist, struct WallOpenTrim* pWOT); // added by lado

#endif // _EXPORT_FUNC_H_