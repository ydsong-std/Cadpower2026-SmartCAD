#ifndef _JOINT_H_INCLUDED
#define _JOINT_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <adslib.h>
#include <ads.h>

void
MultiJointProc(void);

void
MultiJointCenterProc(void);

void
MultiJointLayerProc(void);

void
ArcJointProc(void);

void
ErasePurgeProc(void); // added by lado

struct resbuf* 
UtilAssoc(struct resbuf *rchain,short code);

double 
GeoModAngle(double ang);

void 
EntCircle(ads_point cpt,double radius);

//-- by iknow... 2006.5.23 --// cvar ∑Œ ¥Î√º..
//void 
//VarSetString(TCHAR *sym,TCHAR *str);

#endif // _JOINT_H_INCLUDED