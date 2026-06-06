#ifndef _WD_H
#define _WD_H

int WD(void);

int _wdVar(TCHAR input[10]);	


int wdd_DIM_draw(long sn, TCHAR ans[4], ads_real ang);	
void ReSetPoints(ads_real radian, ads_point pt);
bool LayerDlg(ads_name& sname, long& count);
bool arrayPointWD(ads_point& pt1, ads_name& sname, long& count, double& angle, TCHAR ans[]);	
bool extractfuncWD(ads_name& sname, long& count, TCHAR ans[]);	


#endif