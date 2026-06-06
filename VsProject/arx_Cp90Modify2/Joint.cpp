/*----- Header file define -----*/
//#include "header.h"
#include "stdafx.h" // added by lado
#include "Joint.h"
#include "adsdlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"


#include "math.h" // fabs();

/*----------------------------------------------------------------------------*/
//int MJ(void)
void MultiJointProc(void)
{
	short k,l;
	long i,j,chk[200];
	Adesk::Int32 sslen;
	TCHAR buf[20];  
	ads_real maxdt,d[6];
	ads_name ssgrp,ent1,ent2;
	struct resbuf eb,*rb1,*rb2,*a10,*a11,*b10,*b11;

	eb.restype=0;
	_tcscpy(buf,_T("LINE"));  
	eb.resval.rstring=buf;
	eb.rbnext=NULL;

	if (ads_ssget(NULL,NULL,NULL,&eb,ssgrp)!=RTNORM)
		return;	

	ads_sslength(ssgrp,&sslen);

	for(i=0;i<sslen;i++) 
		chk[i]=0;

	for(i=0;i<sslen-1;i++){
		if (chk[i]==1) 
			continue;
		ads_ssname(ssgrp,i,ent1);
		rb1=ads_entget(ent1);
		a10=UtilAssoc(rb1,10); 
		a11=UtilAssoc(rb1,11);
		for(j=i+1;j<sslen;j++){
			if (chk[j]==1) 
				continue;
			ads_ssname(ssgrp,j,ent2);
			rb2=ads_entget(ent2);
			b10=UtilAssoc(rb2,10); 
			b11=UtilAssoc(rb2,11);
			if (fabs(GeoModAngle(ads_angle(a10->resval.rpoint,a11->resval.rpoint))-GeoModAngle(ads_angle(b10->resval.rpoint,b11->resval.rpoint)))<0.00000001||
				fabs(GeoModAngle(ads_angle(a10->resval.rpoint,a11->resval.rpoint))-GeoModAngle(ads_angle(b11->resval.rpoint,b10->resval.rpoint)))<0.00000001){
				if (fabs(GeoModAngle(ads_angle(a10->resval.rpoint,b10->resval.rpoint))-GeoModAngle(ads_angle(a10->resval.rpoint,b11->resval.rpoint)))<0.00000001){
					ads_entdel(ent2);
					chk[i]=1;chk[j]=1;
					d[0]=ads_distance(a10->resval.rpoint,a11->resval.rpoint);
					d[1]=ads_distance(a10->resval.rpoint,b10->resval.rpoint);
					d[2]=ads_distance(a10->resval.rpoint,b11->resval.rpoint);
					d[3]=ads_distance(a11->resval.rpoint,b10->resval.rpoint);
					d[4]=ads_distance(a11->resval.rpoint,b11->resval.rpoint);
					d[5]=ads_distance(b10->resval.rpoint,b11->resval.rpoint);
					maxdt=0.0;
					for(k=0;k<5;k++){
						for(l=k;l<6;l++){
							if(d[k]>=d[l]) if(d[k]>=maxdt) maxdt=d[k];
							else if(d[l]>=maxdt) maxdt=d[l];
						}
					}
					if(fabs(d[0]-maxdt)<0.00000001);
					else if(fabs(d[1]-maxdt)<0.00000001)
						ads_point_set(b10->resval.rpoint,a11->resval.rpoint);
					else if(fabs(d[2]-maxdt)<0.00000001)
						ads_point_set(b11->resval.rpoint,a11->resval.rpoint);
					else if(fabs(d[3]-maxdt)<0.00000001)
						ads_point_set(b10->resval.rpoint,a10->resval.rpoint);
					else if(fabs(d[4]-maxdt)<0.00000001)
						ads_point_set(b11->resval.rpoint,a10->resval.rpoint);
					else if(fabs(d[5]-maxdt)<0.00000001){
						ads_point_set(b10->resval.rpoint,a10->resval.rpoint);
						ads_point_set(b11->resval.rpoint,a11->resval.rpoint);
					}
					ads_entmod(rb1);
				}
			}
			ads_relrb(rb2);
		}
		ads_relrb(rb1);
	}
	
	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
//int MJC(void)
void MultiJointCenterProc(void)
{
	short k,l;
	TCHAR buf1[20],buf2[20];  
	long i,j,chk[200];
	Adesk::Int32 sslen;
	ads_real maxdt,d[6];
	ads_name ssgrp,ent1,ent2;
	struct resbuf eb1,eb2,*rb1,*rb2,*a10,*a11,*b10,*b11;

	eb1.restype=0;
	_tcscpy(buf1,_T("LINE"));  
	eb1.resval.rstring=buf1;
	eb1.rbnext=&eb2;

	eb2.restype=8;
	//strcpy(buf2, setlayer("C01"));
	setlayer(_T("C01"), buf2);  
	eb2.resval.rstring=buf2;
	eb2.rbnext=NULL;

	if(ads_ssget(NULL,NULL,NULL,&eb1,ssgrp)!=RTNORM)
		return;

	ads_sslength(ssgrp,&sslen);

	for(i=0;i<sslen;i++) chk[i]=0;

	for(i=0;i<sslen-1;i++){
		if(chk[i]==1) continue;
		ads_ssname(ssgrp,i,ent1);
		rb1=ads_entget(ent1);
		a10=UtilAssoc(rb1,10); a11=UtilAssoc(rb1,11);
		for(j=i+1;j<sslen;j++){
			if(chk[j]==1) continue;
			ads_ssname(ssgrp,j,ent2);
			rb2=ads_entget(ent2);
			b10=UtilAssoc(rb2,10); b11=UtilAssoc(rb2,11);
			if(fabs(GeoModAngle(ads_angle(a10->resval.rpoint,a11->resval.rpoint))-GeoModAngle(ads_angle(b10->resval.rpoint,b11->resval.rpoint)))<0.00000001||
				fabs(GeoModAngle(ads_angle(a10->resval.rpoint,a11->resval.rpoint))-GeoModAngle(ads_angle(b11->resval.rpoint,b10->resval.rpoint)))<0.00000001){
				if(fabs(GeoModAngle(ads_angle(a10->resval.rpoint,b10->resval.rpoint))-GeoModAngle(ads_angle(a10->resval.rpoint,b11->resval.rpoint)))<0.00000001){
					ads_entdel(ent2);
					chk[i]=1;chk[j]=1;
					d[0]=ads_distance(a10->resval.rpoint,a11->resval.rpoint);
					d[1]=ads_distance(a10->resval.rpoint,b10->resval.rpoint);
					d[2]=ads_distance(a10->resval.rpoint,b11->resval.rpoint);
					d[3]=ads_distance(a11->resval.rpoint,b10->resval.rpoint);
					d[4]=ads_distance(a11->resval.rpoint,b11->resval.rpoint);
					d[5]=ads_distance(b10->resval.rpoint,b11->resval.rpoint);
					maxdt=0.0;
					for(k=0;k<5;k++){
						for(l=k;l<6;l++){
							if(d[k]>=d[l]) if(d[k]>=maxdt) maxdt=d[k];
							else if(d[l]>=maxdt) maxdt=d[l];
						}
					}
					if(fabs(d[0]-maxdt)<0.00000001);
					else if(fabs(d[1]-maxdt)<0.00000001)
						ads_point_set(b10->resval.rpoint,a11->resval.rpoint);
					else if(fabs(d[2]-maxdt)<0.00000001)
						ads_point_set(b11->resval.rpoint,a11->resval.rpoint);
					else if(fabs(d[3]-maxdt)<0.00000001)
						ads_point_set(b10->resval.rpoint,a10->resval.rpoint);
					else if(fabs(d[4]-maxdt)<0.00000001)
						ads_point_set(b11->resval.rpoint,a10->resval.rpoint);
					else if(fabs(d[5]-maxdt)<0.00000001){
						ads_point_set(b10->resval.rpoint,a10->resval.rpoint);
						ads_point_set(b11->resval.rpoint,a11->resval.rpoint);
					}
					ads_entmod(rb1);
				}
			}
			ads_relrb(rb2);
		}
		ads_relrb(rb1);
	}

	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
//int MJL(void)
void MultiJointLayerProc(void)
{
	short k,l;
	TCHAR buf[20];  
	long i,j,chk[200];
	Adesk::Int32 sslen;
	ads_real maxdt,d[6];
	ads_name ssgrp,ent1,ent2;
	struct resbuf eb,*rb1,*rb2,*a10,*a11,*b10,*b11,*la1,*la2;

	eb.restype=0;
	_tcscpy(buf,_T("LINE"));  
	eb.resval.rstring=buf;
	eb.rbnext=NULL;

	if(ads_ssget(NULL,NULL,NULL,NULL,ssgrp)!=RTNORM)
		return;

	ads_sslength(ssgrp,&sslen);

	for(i=0;i<sslen;i++) chk[i]=0;

	for(i=0;i<sslen-1;i++){
		if(chk[i]==1) continue;
		ads_ssname(ssgrp,i,ent1);
		rb1=ads_entget(ent1);
		la1=UtilAssoc(rb1,8);
		a10=UtilAssoc(rb1,10); a11=UtilAssoc(rb1,11);
		for(j=i+1;j<sslen;j++){
			if(chk[j]==1) continue;
			ads_ssname(ssgrp,j,ent2);
			rb2=ads_entget(ent2);
			la2=UtilAssoc(rb2,8);
			b10=UtilAssoc(rb2,10); b11=UtilAssoc(rb2,11);

			if(_tcscmp(la1->resval.rstring,la2->resval.rstring)!=0) continue;   

			if(fabs(GeoModAngle(ads_angle(a10->resval.rpoint,a11->resval.rpoint))-GeoModAngle(ads_angle(b10->resval.rpoint,b11->resval.rpoint)))<0.00000001||
				fabs(GeoModAngle(ads_angle(a10->resval.rpoint,a11->resval.rpoint))-GeoModAngle(ads_angle(b11->resval.rpoint,b10->resval.rpoint)))<0.00000001){
				if(fabs(GeoModAngle(ads_angle(a10->resval.rpoint,b10->resval.rpoint))-GeoModAngle(ads_angle(a10->resval.rpoint,b11->resval.rpoint)))<0.00000001){
					ads_entdel(ent2);
					chk[i]=1;chk[j]=1;					
					d[0]=ads_distance(a10->resval.rpoint,a11->resval.rpoint);
					d[1]=ads_distance(a10->resval.rpoint,b10->resval.rpoint);
					d[2]=ads_distance(a10->resval.rpoint,b11->resval.rpoint);
					d[3]=ads_distance(a11->resval.rpoint,b10->resval.rpoint);
					d[4]=ads_distance(a11->resval.rpoint,b11->resval.rpoint);
					d[5]=ads_distance(b10->resval.rpoint,b11->resval.rpoint);
					maxdt=0.0;
					for(k=0;k<5;k++){
						for(l=k;l<6;l++){
							if(d[k]>=d[l]) if(d[k]>=maxdt) maxdt=d[k];
							else if(d[l]>=maxdt) maxdt=d[l];
						}
					}
					if(fabs(d[0]-maxdt)<0.00000001);
					else if(fabs(d[1]-maxdt)<0.00000001)
						ads_point_set(b10->resval.rpoint,a11->resval.rpoint);
					else if(fabs(d[2]-maxdt)<0.00000001)
						ads_point_set(b11->resval.rpoint,a11->resval.rpoint);
					else if(fabs(d[3]-maxdt)<0.00000001)
						ads_point_set(b10->resval.rpoint,a10->resval.rpoint);
					else if(fabs(d[4]-maxdt)<0.00000001)
						ads_point_set(b11->resval.rpoint,a10->resval.rpoint);
					else if(fabs(d[5]-maxdt)<0.00000001){
						ads_point_set(b10->resval.rpoint,a10->resval.rpoint);
						ads_point_set(b11->resval.rpoint,a11->resval.rpoint);
					}
					ads_entmod(rb1);
				}
			}
			ads_relrb(rb2);
		}	
		ads_relrb(rb1);
	}

	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
//int ATC(void)
void ArcJointProc(void)
{
	TCHAR layer[10];  
	long i; Adesk::Int32 sslen;
	ads_real radius;
	ads_name ssgrp,ssname;
	ads_point cpt;
	struct resbuf *ebuf,*rb;

	if(ads_ssget(NULL,NULL,NULL,NULL,ssgrp)!=RTNORM)
		return;

	ads_sslength(ssgrp,&sslen);
	for(i=0L;i<sslen;i++){
		ads_ssname(ssgrp,i,ssname);
		ebuf=ads_entget(ssname);
		rb=UtilAssoc(ebuf,0);
		if(_tcscmp(rb->resval.rstring,_T("ARC"))==0){  
			rb=UtilAssoc(ebuf,8);
			_stprintf(layer,_T("%s"),rb->resval.rstring);  
			rb=UtilAssoc(ebuf,10);
			ads_point_set(rb->resval.rpoint,cpt);
			rb=UtilAssoc(ebuf,40);
			radius=rb->resval.rreal;

			ads_entdel(ssname);

			VarSetString(_T("CLAYER"), layer);  
			EntCircle(cpt, radius);
		}
		ads_relrb(ebuf);
	}

	ads_ssfree(ssgrp);
}

/*----------------------------------------------------------------------------*/
struct resbuf *UtilAssoc(struct resbuf *rchain,short code)
{
    while ((rchain != NULL) && (rchain->restype != code))
        rchain = rchain->rbnext;
    return rchain;
}

/*----------------------------------------------------------------------------*/
double GeoModAngle(double ang)
{
   short num;
   double ang1;

   num=(short)(ang/(2*PI));
   ang1=ang-num*2*PI;

   return ang1;
}


/*----------------------------------------------------------------------------*/
void EntCircle(ads_point cpt,double radius)
{
   struct resbuf *newent;

   newent = ads_buildlist(RTDXF0, _T("CIRCLE"),10, cpt, 40, radius, 0);  
   if(ads_entmake(newent) != RTNORM) 
	   return;
   ads_relrb(newent);

   return;
}


//-- by iknow... 2006.5.23 --// cvar ∑Œ ¥Î√º...
//void VarSetString(TCHAR *sym,TCHAR *str)
//{
//   struct resbuf rbb;
//
//   rbb.restype = RTSTR;
//   rbb.resval.rstring = str;
//   if(ads_setvar(sym,&rbb) != RTNORM) 
//	   return;
//   return;
//}