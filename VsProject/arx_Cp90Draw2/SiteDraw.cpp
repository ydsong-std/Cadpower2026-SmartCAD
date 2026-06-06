#include "stdafx.h"
#include <math.h>

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <adslib.h>

#include "SiteDrawCFG.h"
#include "SiteDraw.h"
#include "Utility.h"


#define ON  1
#define OFF 0
#define NONE      0
#define OUTSIDE   1
#define INSIDE    2
#define BOTH      3




/////////////////////////////////////////////////////////////////////////
// CADPower 8.0 Plus
/////////////////////////////////////////////////////////////////////////
//#include "header.h" // blocked by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "common.h"

extern CSiteDrawCFG* m_pSiteDrawCFG;

extern struct resbuf*
assoc(struct resbuf *rchain, short gcode);

void SITE_GetPolyVertex(ads_name ename,SITE_PT *pa,short *n);
void SITE_GetLwPolyVertex(ads_name ename,SITE_PT *pa,short *n);

void SiteDrawRun(void)
{
	SITE_PT spt[200];
	short num, j;
	double sum, scale;
	TCHAR str[100];  
   
	if (m_pSiteDrawCFG->getMethod() == CSiteDrawCFG::SelectObject) {
		if (!SITE_SelObject(spt, &num, 1)) {
			 ads_retvoid();
			 return;
		}  
	}
	else if (m_pSiteDrawCFG->getMethod() == CSiteDrawCFG::InternalPoint){
		if (!SITE_IntPoint(spt, &num, 1)) {
			ads_retvoid();
			return;
		}
	}

	if (!SITE_CheckVertex(spt, num)) {
		//ads_printf("\n>> The selected object is crossed.\n");
		ads_printf(_T("\n<*ERROR*> 선택한 객체가 닫혀있지 않습니다."));  
		ads_retvoid();
		return;
	}
	
	VarOsMode(OS_NONE);

	if (m_pSiteDrawCFG->getRevision()) 
	{
		SITE_DivideArea(spt, num, 0);
		sum = SITE_GetSum();

		if (m_pSiteDrawCFG->getUnit() == CSiteDrawCFG::AreaM2) {
			StrFtos(sum/1000000, (short)m_pSiteDrawCFG->getPrecision(), str);
			//ads_printf("\n>> Area = %s(M2)\n",str);
			ads_printf(_T("\n면적 = %s(M2)\n"),str);  
		}
		else if (m_pSiteDrawCFG->getUnit() == CSiteDrawCFG::AreaPyung) {
			StrFtos(MTP(sum/1000000), (short)m_pSiteDrawCFG->getPrecision(), str);
			//ads_printf("\n>> Area = %s(PY)\n",str);
			ads_printf(_T("\n면적 = %s(PY)\n"),str);  
		}

		if (m_pSiteDrawCFG->getUnit() == CSiteDrawCFG::AreaPyung)
			scale = sqrt(PTM(m_pSiteDrawCFG->getArea()) * 1000000 / sum);
		else if (m_pSiteDrawCFG->getUnit() == CSiteDrawCFG::AreaM2)
			scale = sqrt(m_pSiteDrawCFG->getArea() * 1000000 / sum);

		if (m_pSiteDrawCFG->getMethod() == CSiteDrawCFG::SelectObject){
			if (scale > 0.0) // added by lado
			ads_command(RTSTR,_T("SCALE"),  
						RTPICKS, siteOBJ, RTSTR, _T(""), RTPOINT, spt[0].pt,  
						RTREAL, scale, RTNONE);
			if (!SITE_SelObject(spt, &num, 0)) {
				ads_retvoid();
				return;
			}
		}
		else if (m_pSiteDrawCFG->getMethod() == CSiteDrawCFG::InternalPoint){
			if (scale > 0.0) {// added by lado
			ads_command(RTSTR,_T("SCALE"),  
						RTSTR,_T("F"), RTNONE);  
			for(j = 0;j < num;j++)
				ads_command(RTPOINT, spt[j].pt, RTNONE);
			ads_command(RTSTR, _T(""), RTSTR, _T(""), RTPOINT, spt[0].pt, RTREAL, scale, RTNONE);   
			}

			if (!SITE_IntPoint(spt, &num, 0)) {
				ads_retvoid();
				return;
			}
		}
		siteANUM = 0;
	}
	
	SITE_DivideArea(spt,num,ON);
	SITE_DrawTable();
   
	ads_retvoid();
	return;
}

short SITE_IntPoint(SITE_PT *pa,short *num,short mode)
{
   struct resbuf *ent=NULL,*res=NULL,*ebuf=NULL,*rbb=NULL;
   short code=0,n=0;
   ads_name ename;

   ads_entlast(ename);

   if (mode){
      VarOsMode(OS_NONE);
      //if(ads_getpoint(NULL,"\n>> Select internal point : ",siteIPT)!=RTNORM) 
	  if(GetPoint(NULL,_T("\n내부점: "),siteIPT)!=RTNORM)   
		  return 0;
	  ent=ads_buildlist(RTSTR,_T("C:BPOLY"),RTPOINT,siteIPT,RTNONE);  
   }
   else{
	   ent=ads_buildlist(RTSTR,_T("C:BPOLY"),RTPOINT,siteIPT,RTNONE);  
   }
 
   ads_command(RTSTR,_T("-BOUNDARY"),RTPOINT,siteIPT,RTSTR,_T(""),0);  

   ads_entlast(siteOBJ);

   if (ads_name_equal(ename, siteOBJ)) {
	   ads_printf(_T("\n<*ERROR*> 경계를 찾을 수가 없습니다."));  
	   return 0;
   }

   SITE_GetPolyVertex(siteOBJ,pa,&n);
   *num=n;

   return 1;
}

short SITE_SelObject(SITE_PT *pa,short *num,short mode)
{
   struct resbuf *ebuf,*tbuf,*rbb,*e10,*e11;
   short code,n=0;
   Adesk::Int32 sellen; long i = 0;
   ads_name entity,tent;
   ads_point spt[100],ept[100];

   if (mode){
      if(ads_ssget(NULL,NULL,NULL,NULL,siteOBJ) != RTNORM){
         return 0;
      }
   }
   ads_ssname(siteOBJ,0,entity);
   ebuf=ads_entget(entity);
   if(ebuf==NULL) return 0;

   switch(EntGetType(ebuf)){
      case ENT_LINE:
           ads_sslength(siteOBJ,&sellen);
           for(i=0;i<sellen;i++){
              ads_ssname(siteOBJ,i,entity);
              ebuf=ads_entget(entity);
			  e10=assoc(ebuf,10);
			  e11=assoc(ebuf,11);
              ads_point_set(e10->resval.rpoint,spt[i]);
              ads_point_set(e11->resval.rpoint,ept[i]);
           }
           if(!SITE_GetVertex(spt,ept,sellen,pa,&n)) return 0;
           break;
      case ENT_POLYLINE:
		  tbuf=assoc(ebuf,70);
           if(!(tbuf->resval.rint & 0x00000001)){
              //ads_printf("\n>> The selected object is not closed.\n");
			   ads_printf(_T("\n<*ERROR*> 선택된 객체가 닫혀 있지 않습니다."));  
              return 0;
           }
           ads_entnext(entity,tent);
           ebuf=ads_entget(tent);
           while((code=EntGetType(ebuf)) != ENT_SEQEND){
              if(code==ENT_VERTEX){
				  rbb=assoc(ebuf,10);
                 ads_point_set(rbb->resval.rpoint,pa[n].pt);
                 pa[n].flag=1;
                 n++;
              }
              ads_entnext(tent,tent);
              ebuf=ads_entget(tent);
           }
           break;
      case ENT_LWPOLYLINE:
		  SITE_GetLwPolyVertex(entity,pa,&n);
           break;
      default : return 0;
   }

   *num=n;
   ads_relrb(ebuf);

   return 1;
}

void SITE_GetPolyVertex(ads_name ename,SITE_PT *pa,short *n)
{
    struct resbuf *ebuf,*rb;
    short nn=0;

    ebuf=ads_entget(ename);
    rb=ebuf;
    
    while(rb!=NULL){
        switch(rb->restype){
            case 10: ads_point_set(rb->resval.rpoint,pa[nn].pt); 
                     pa[nn].flag=1;
                     nn++;
                     break;
        }
        rb=rb->rbnext;
    } 
    ads_relrb(ebuf);
    *n=nn;
}

void SITE_GetLwPolyVertex(ads_name ename,SITE_PT *pa,short *n)
{
	AcDbObjectId objId;
	acdbGetObjectId(objId, ename);
	
	AcDbEntity* pEnt;
	acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead);

	AcDbPolyline* pPoly = AcDbPolyline::cast(pEnt);

	short nn=0;
	unsigned int i, nNum = pPoly->numVerts();
	for(i = 0;i < nNum;i++) {
		AcGePoint3d pt;
		pPoly->getPointAt(i, pt);

		ads_point_set(asDblArray(pt), pa[nn].pt);
		pa[nn].flag = 1;
		nn++;
	}
	*n = nn;

	pEnt->close();
}

short SITE_GetVertex(ads_point *spt,ads_point *ept,long en,SITE_PT *pa,short *n)
{
   short pan=0,k,check=1;
   long i,j=0;
   ads_point cpt;

   ads_point_set(spt[0],pa[0].pt);
   ads_point_set(ept[0],pa[1].pt);
   pan=2;
   ads_point_set(ept[0],cpt);

   while(j!=en){
      for(i=0;i<en;i++){
         if(SITE_CompPoint(cpt,spt[i])){
            for(k=0;k<pan;k++){
               if(SITE_CompPoint(ept[i],pa[k].pt)){
                  check=0;
                  break;
               }
            }
            if(check){
               ads_point_set(ept[i],pa[pan].pt);
               pan++;
               ads_point_set(ept[i],cpt);
            }
            check=1;
            break;
         }
      }
      j++;
   }

   if(en!=pan){
      //ads_printf("\n>> The selected object is not closed.\n");
	  ads_printf(_T("\n<*ERROR*> 선택된 객체가 닫혀 있지 않습니다."));  
      return 0;
   }

   *n=pan;
   for(j=0;j<pan;j++)
      pa[j].flag=1;

   return 1;
}

short SITE_CompPoint(ads_point p1,ads_point p2)
{
   if(fabs(p1[0]-p2[0])<0.000001 && fabs(p1[1]-p2[1])<0.000001) return 1;
   return 0;
}

void SITE_DivideArea(SITE_PT *pta,short num,short mode)
{
   short oktri,tnum;
   short i=0,p1,p2,p3,pass=0;
   double tempang1=0.0, tempang2=0.0;

   siteANUM=0;

   //--> ryu code 2008-1-3
   //--> 정사각, 직사각형 일때는 삼각형으로 쪼개지 않개 하기 위해 추가
   if(num==4){ 
      tempang1 = RoundUp(rtd(SITE_GetAngle(pta[0].pt,pta[1].pt,pta[2].pt)), 5);
	  tempang2 = RoundUp(rtd(SITE_GetAngle(pta[2].pt,pta[3].pt,pta[0].pt)), 5);
	  if(tempang1==tempang2){
		  SITE_CalRectangleArea(pta[0].pt, pta[1].pt, pta[2].pt, pta[3].pt);
		  siteANUM++;
		  return;
	  }
   }
   //--> ryu code 2008-1-3

   SITE_GetOutAngle(pta,num,&oktri);

   tnum=num;
   for(;;){
      if(tnum<3) break;
      if(pass>30) break;

      while(!pta[i%num].flag) i++;
      p1=(short)(i%num);
      i++;
      while(!pta[i%num].flag) i++;
      p2=(short)(i%num);
      i++;
      while(!pta[i%num].flag) i++;
      p3=(short)(i%num);

      if((GeoCheckSide(pta[p1].pt,pta[p2].pt,pta[p3].pt)==oktri) &&
         !SITE_CheckCross(pta,num,p1,p3)){
         if(num==3)
            SITE_GetTriArea(pta[p1].pt,pta[p2].pt,pta[p3].pt,0,mode);
         else{
            SITE_GetTriArea(pta[p1].pt,pta[p2].pt,pta[p3].pt,1,mode);
         }

         siteANUM++;
         pta[p2].flag=0;
         i=p3;
         tnum--;
         pass=0;
         continue;
      }
      else pass++;
      i=p2;
   }
}

//void SITE_DivideArea(SITE_PT *pta,short num,short mode)
//{
//   short oktri,tnum;
//   short i=0,p1,p2,p3,pass=0;
//   double tempang1=0.0, tempang2=0.0;
//
//   siteANUM=0;
//
//   //--> ryu code 2008-1-3
//   //--> 정사각, 직사각형 일때는 삼각형으로 쪼개지 않개 하기 위해 추가
//   if(num==4){ 
//      tempang1 = RoundUp(rtd(SITE_GetAngle(pta[0].pt,pta[1].pt,pta[2].pt)), 5);
//	  tempang2 = RoundUp(rtd(SITE_GetAngle(pta[2].pt,pta[3].pt,pta[0].pt)), 5);
//	  if(tempang1==tempang2){
//		  SITE_CalRectangleArea(pta[0].pt, pta[1].pt, pta[2].pt, pta[3].pt);
//		  siteANUM++;
//		  return;
//	  }
//   }
//   //--> ryu code 2008-1-3
//
//   SITE_GetOutAngle(pta,num,&oktri);
//
//   tnum=num;
//   for(;;){
//      if(tnum<3) break;
//      if(pass>30) break;
//
//      while(!pta[i%num].flag) i++;
//      p1=(short)(i%num);
//      i++;
//      while(!pta[i%num].flag) i++;
//      p2=(short)(i%num);
//      i++;
//      while(!pta[i%num].flag) i++;
//      p3=(short)(i%num);
//
//      if((GeoCheckSide(pta[p1].pt,pta[p2].pt,pta[p3].pt)==oktri) &&
//         !SITE_CheckCross(pta,num,p1,p3)){
//         if(num==3)
//            SITE_GetTriArea(pta[p1].pt,pta[p2].pt,pta[p3].pt,0,mode);
//         else{
//            SITE_GetTriArea(pta[p1].pt,pta[p2].pt,pta[p3].pt,1,mode);
//         }
//
//         siteANUM++;
//         pta[p2].flag=0;
//         i=p3;
//         tnum--;
//         pass=0;
//         continue;
//      }
//      else pass++;
//      i=p2;
//   }
//}


void SITE_GetOutAngle(SITE_PT *pa,short num,short *out)
{
   short i,ret,right=0,left=0;
   double angR=0, angL=0, ang1=0, ang2=0;
  
   for(i=0;i<num;i++)
   {
	   ads_point sp, ep, dp;
	   ads_point_set(pa[i].pt, sp);
	   ads_point_set(pa[(i+1)%num].pt, ep);
	   ads_point_set(pa[(i+2)%num].pt, dp);
	
	   ang1 = acutAngle(sp, ep);
	   ang2 = acutAngle(ep, dp);

	   ret=GeoCheckSide(sp, ep, dp);
	   if(ret==RSIDE) 
	   {
		   angR += fabs(ang2-ang1);
		   //right++;
	   }
	   if(ret==LSIDE)  
	   {
		   angL += fabs(ang2-ang1);
		   //left++;
	   }
   }

   *out = (angR>angL) ? RSIDE : LSIDE;
}

void SITE_GetTriArea(ads_point ap,ads_point bp,ads_point cp,short flag,short mode)
{
   double aang,bang,cang;

   if(flag){
	   if (mode)
	       rxEntity::createLine(asPnt3d(ap), asPnt3d(cp), 
								m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   }

   aang=SITE_GetAngle(cp,ap,bp);
   bang=SITE_GetAngle(ap,bp,cp);
   cang=SITE_GetAngle(bp,cp,ap);

   if(aang>=bang){
      if(aang>=cang) SITE_CalArea(cp,ap,bp,mode);
      else           SITE_CalArea(bp,cp,ap,mode);
   }
   else{
      if(bang>=cang) SITE_CalArea(ap,bp,cp,mode);
      else           SITE_CalArea(bp,cp,ap,mode);
   }

}


void SITE_CalArea(ads_point ap,ads_point p,ads_point bp,short mode)
{
   double pang,tang,wid,ang;
   double len,len1,len2,ab,temp;
   ads_point tp,rp,p1,p2,p3;
   TCHAR chn[5];  

   ang=ads_angle(ap,bp);
   ads_polar(p,ang+PI/2,100.0,tp);

   ads_inters(ap,bp,p,tp,0,rp);

   if(mode){
	   rxEntity::createLine(asPnt3d(p), asPnt3d(rp), 
							m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   }

   tang=ads_angle(ap,bp);
   pang=ads_angle(rp,p);

   len=ads_distance(rp,p);
   ab=ads_distance(ap,bp);
   double scale;
   getSysVar(_T("LTSCALE"), scale);  
   wid=(double)(m_pSiteDrawCFG->getTextHeight() * scale);	   

   ads_polar(rp,pang,wid,p1);
   ads_polar(p1,tang,wid,p2);
   ads_polar(rp,tang,wid,p3);

   if(mode){
	   rxEntity::createLine(asPnt3d(p1), asPnt3d(p2),
							m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
	   rxEntity::createLine(asPnt3d(p2), asPnt3d(p3),
							m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   }
   len1=ads_distance(rp,ap);
   len2=ads_distance(rp,bp);

   if(len1>len2) tang=ads_angle(rp,ap);
   else          tang=ads_angle(rp,bp);

   ads_polar(rp,pang,len/2,p1);
   temp=(double)(2 * m_pSiteDrawCFG->getTextHeight() * scale);
   ads_polar(p1,tang,temp,p2);

   temp=m_pSiteDrawCFG->getTextHeight() * scale;
   if(mode) 
	   rxEntity::createCircle(asPnt3d(p2), temp,
							  m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());

   if(mode){
	  double scale;
	  getSysVar(_T("LTSCALE"), scale);  
      _stprintf(chn,_T("%d"),siteANUM+1);  
	  rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), chn, asPnt3d(p2),
		  m_pSiteDrawCFG->getTextHeight() * scale, 0.0, rxDefs::kMiddleCenter,
		  m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
   }
   
   siteAREA[siteANUM].shape=0;
   siteAREA[siteANUM].base=ab;
   siteAREA[siteANUM].height=len;
   siteAREA[siteANUM].area=ab*len/2;
}

//--> ryu code 2008-1-3
//--> 정사각 직사각형 일때 영역 계산 함수 추가
void SITE_CalRectangleArea(ads_point p1,ads_point p2,ads_point p3,ads_point p4)
{
   TCHAR chn[5];  
   double scale, ang;
   double ab,len;
   ads_point pt;

   ads_polar(p1,ads_angle(p1,p3),ads_distance(p1,p3)/2.,pt);

   len=ads_distance(p1, p2);
   ab=ads_distance(p2, p3);
   
   getSysVar(_T("LTSCALE"), scale);  
   
   rxEntity::createCircle(asPnt3d(pt), m_pSiteDrawCFG->getTextHeight() * scale,
						  m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());

	getSysVar(_T("LTSCALE"), scale);  
    _stprintf(chn,_T("%d"),siteANUM+1);  
	rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), chn, asPnt3d(pt),
						 m_pSiteDrawCFG->getTextHeight() * scale, 0.0, rxDefs::kMiddleCenter,
						 m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());


   siteAREA[siteANUM].shape=1;	
   siteAREA[siteANUM].base=ab;
   siteAREA[siteANUM].height=len;
   siteAREA[siteANUM].area=ab*len;
}

double SITE_GetAngle(ads_point ap,ads_point bp,ads_point cp)
{
   double a,b,c;

   a=ads_distance(bp,cp);
   b=ads_distance(ap,cp);
   c=ads_distance(ap,bp);

   return acos((a*a+c*c-b*b)/(2*a*c));
}

short SITE_CheckCross(SITE_PT *pa,short num,short s,short e)
{
   int ret;
   short i;
   ads_point rpt;

   i=e;
   for(;;){
      if((i%num)==s) break;
      if((i%num)==s || (i%num)==e || (i+1)%num==s){
         i++;
         continue;
      }
      ret=ads_inters(pa[s].pt,pa[e].pt,pa[i%num].pt,pa[(i+1)%num].pt,1,rpt);
      if((ret==RTNORM)) return 1;
      i++;
   }

   return 0;
}

short SITE_CheckVertex(SITE_PT *pa,short num)
{
   short i;

   for(i=0;i<num;i++){
      if(i==num-1){
        if(SITE_CheckCross(pa,num,i,0)) return 0;
      }else{
        if(SITE_CheckCross(pa,num,i,(short)(i+1))) return 0;
      }
   }
   return 1;
}


void SITE_DrawTable(void)
{
   TBL_DATA table;
   ads_point bpt,spt,tpt;
   double temp;
   short n;
   ads_name entname,getname;

   VarOsMode(OS_NONE);
   //if(ads_getpoint(NULL,"\n>> Select base point : ",__rxBasePt)!=RTNORM) return;
   if(GetPoint(NULL,_T("\n기준점: "),__rxBasePt)!=RTNORM) return;  
   ads_point_set(__rxBasePt,bpt);

   double scale;
   getSysVar(_T("LTSCALE"), scale);  
   temp=(double)(m_pSiteDrawCFG->getTextHeight() * scale * 2.5);
   ads_polar(bpt,3*PI/2,temp,spt);
   SITE_GetTableData(spt,&table);

   ads_name_clear(entname);
   ads_name_clear(getname);
   ads_name_clear(siteENT);

   ads_ssadd(NULL, NULL, siteENT);

   rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), _T("대지 구적표"), asPnt3d(bpt),  
						table.width * 1.8, 0.0, rxDefs::kTopLeft,
						m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
   ads_entlast(entname);
   ads_ssname(getname,0L,entname);
   ads_ssadd(entname, siteENT, siteENT);

   switch(m_pSiteDrawCFG->getTableType()) {
   case CSiteDrawCFG::OneColumn:
		  SITE_DisTable(table,(short)(siteANUM+1));
		  SITE_DrawResult(table,1,siteANUM);
		  SITE_AreaSum(table,siteANUM);
		  break;
   case CSiteDrawCFG::TwoColumn:
		  n=(short)CROUND((siteANUM+1)/2.0);
		  SITE_DisTable(table,n);
		  SITE_DrawResult(table,1,n);

		  ads_polar(table.cpt4,0.0,(double)(table.width/4),tpt);
		  SITE_GetTableData(tpt,&table);
		  SITE_DisTable(table,n);
		  SITE_DrawResult(table,(short)(n+1),siteANUM);
		  SITE_AreaSum(table,(short)(siteANUM-n+1));
		  break;
   }

   AcGePoint3d basePt, nextPt;
   basePt = nextPt = asPnt3d(bpt);
   rxUtils::drag(siteENT, rxDefs::kNormalCursor, rxDefs::kDragMove, basePt, nextPt); 

   ads_ssfree(siteENT);
}


void SITE_GetTableData(ads_point spt,TBL_DATA *table)
{
   double sum;
   ads_point cpt1,cpt2,cpt3,cpt4;

   double scale;
   getSysVar(_T("LTSCALE"), scale);  

   table->width = m_pSiteDrawCFG->getTextHeight() * scale;
   table->height = m_pSiteDrawCFG->getTextHeight() * scale * 3;

   sum=SITE_GetSum();

   if (m_pSiteDrawCFG->getUnit() == CSiteDrawCFG::AreaM2)
      table->digit=SITE_GetDigit((short)(sum/1000000));
   if (m_pSiteDrawCFG->getUnit() == CSiteDrawCFG::AreaPyung)
      table->digit=SITE_GetDigit((short)MTP(sum/1000000));

   ads_point_set(spt,cpt1);

   ads_polar(spt, 0.0,(double)(table->width*5),cpt2);
   ads_polar(cpt2,0.0,(double)(table->width*((table->digit+m_pSiteDrawCFG->getPrecision()+1)*2+5)),cpt3);

   if((table->digit+m_pSiteDrawCFG->getPrecision()+3)>8)
	  ads_polar(cpt3,0.0,(double)(table->width*(table->digit+m_pSiteDrawCFG->getPrecision()+3)),cpt4);
   else
      ads_polar(cpt3,0.0,(double)(table->width*8),cpt4);

   ads_point_set(cpt1,table->cpt1);
   ads_point_set(cpt2,table->cpt2);
   ads_point_set(cpt3,table->cpt3);
   ads_point_set(cpt4,table->cpt4);

   table->len1=ads_distance(cpt1,cpt2);
   table->len2=ads_distance(cpt2,cpt3);
   table->len3=ads_distance(cpt3,cpt4);
}

void SITE_DisTable(TBL_DATA table,short n)
{
   short j;
   ads_point tpt1,tpt2;
   ads_name lname;

   ads_point_set(table.cpt1,tpt1);
   ads_point_set(table.cpt4,tpt2);

   for(j=0;j<n+1;j++){
	  rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
						   m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
      ads_entlast(lname);
      ads_ssadd(lname,siteENT,siteENT);
      if(j==1){
         ads_polar(tpt1,3*PI/2,(double)(table.width/4),tpt1);
         ads_polar(tpt2,3*PI/2,(double)(table.width/4),tpt2);
		 rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
						      m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
         ads_entlast(lname);
         ads_ssadd(lname,siteENT,siteENT);
      }
      ads_polar(tpt1,3*PI/2,table.height,tpt1);
      ads_polar(tpt2,3*PI/2,table.height,tpt2);
   }
   rxEntity::createLine(asPnt3d(tpt1), asPnt3d(tpt2),
						m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   rxEntity::createLine(asPnt3d(table.cpt1), asPnt3d(tpt1),
						m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   rxEntity::createLine(asPnt3d(table.cpt4), asPnt3d(tpt2),
						m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   ads_polar(tpt1,0.0,table.len1,tpt2);

   rxEntity::createLine(asPnt3d(table.cpt2), asPnt3d(tpt2),
						m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   ads_polar(tpt2,0.0,table.len2,tpt1);

   rxEntity::createLine(asPnt3d(table.cpt3), asPnt3d(tpt1),
						m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   ads_polar(table.cpt1,0.0,table.len1/2,tpt1);
   ads_polar(tpt1,3*PI/2,table.height/2,tpt2);

   rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), _T("번호"), asPnt3d(tpt2),  
	   table.width, 0.0, rxDefs::kMiddleCenter,
	   m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());

   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   ads_polar(table.cpt2,0.0,table.len2/2,tpt1);
   ads_polar(tpt1,3*PI/2,table.height/2,tpt2);

   rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), _T("산  식"), asPnt3d(tpt2),  
	   table.width, 0.0, rxDefs::kMiddleCenter,
	   m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   ads_polar(table.cpt3,0.0,table.len3/2,tpt1);
   ads_polar(tpt1,3*PI/2,table.height/2,tpt2);

   rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), _T("면적(M2)"), asPnt3d(tpt2),  
	   table.width, 0.0, rxDefs::kMiddleCenter,
	   m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);
}

void SITE_DrawResult(TBL_DATA table,short s,short e)
{
   short j;
   ads_point tpt1,tpt2,tpt3;
   double tarea;
   ads_name lname;
   TCHAR str[100],str1[50],str2[50];  

   ads_polar(table.cpt1,0.0,table.len1/2,tpt1);
   ads_polar(tpt1,3*PI/2,table.height/2,tpt1);

   ads_polar(table.cpt2,0.0,table.len2/2,tpt2);
   ads_polar(tpt2,3*PI/2,table.height/2,tpt2);

   ads_polar(table.cpt3,0.0,(table.len3+(table.digit+m_pSiteDrawCFG->getPrecision())*table.width)/2,tpt3);
   ads_polar(tpt3,3*PI/2,table.height/2,tpt3);

   ads_polar(tpt1,3*PI/2,table.height+table.width/4,tpt1);
   ads_polar(tpt2,3*PI/2,table.height+table.width/4,tpt2);
   ads_polar(tpt3,3*PI/2,table.height+table.width/4,tpt3);

   for(j=s;j<=e;j++){
	  rxEntity::createCircle(asPnt3d(tpt1), table.width,
		  m_pSiteDrawCFG->getSitLayer(), m_pSiteDrawCFG->getSitColor());
      ads_entlast(lname);
      ads_ssadd(lname,siteENT,siteENT);

      _stprintf(str,_T("%d"),j);  
	  rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), str, asPnt3d(tpt1),
		  table.width, 0.0, rxDefs::kMiddleCenter,
		  m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
      ads_entlast(lname);
      ads_ssadd(lname,siteENT,siteENT);

	  StrFtos(siteAREA[j-1].base/1000,(short)m_pSiteDrawCFG->getPrecision(),str1);
	  StrFtos(siteAREA[j-1].height/1000,(short)m_pSiteDrawCFG->getPrecision(),str2);

	  //--> ryu code 2008-1-3
	  //--> 대지 구적표에서 정사각, 직사각 일때는 계산식을 다르게 하기위해 추가
	  if(siteAREA[j-1].shape == 1)
		_stprintf(str,_T("%s x %s"),str1,str2);        
	  else
		_stprintf(str,_T("%s x %s / 2"),str1,str2);        
	  
	  rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), str, asPnt3d(tpt2),
		  table.width, 0.0, rxDefs::kMiddleCenter,
		  m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
      ads_entlast(lname);
      ads_ssadd(lname,siteENT,siteENT);

	  //--> ryu code 2008-1-3
	  //--> 대지 구적표에서 정사각, 직사각 일때는 면적값을 다르게 하기위해 추가
	  if(siteAREA[j-1].shape == 1)
		tarea=CROUNDN(siteAREA[j-1].base/1000*siteAREA[j-1].height/1000,m_pSiteDrawCFG->getPrecision());
	  else
		tarea=CROUNDN(siteAREA[j-1].base/1000*siteAREA[j-1].height/1000*0.5,m_pSiteDrawCFG->getPrecision());
	  StrFtos(tarea,(short)m_pSiteDrawCFG->getPrecision(),str);
	  rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), str, asPnt3d(tpt3),
		  table.width, 0.0, rxDefs::kMiddleRight,
		  m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
      ads_entlast(lname);
      ads_ssadd(lname,siteENT,siteENT);

      ads_polar(tpt1,3*PI/2,table.height,tpt1);
      ads_polar(tpt2,3*PI/2,table.height,tpt2);
      ads_polar(tpt3,3*PI/2,table.height,tpt3);
   }
}


void SITE_AreaSum(TBL_DATA table,short n)
{
   short j;
   TCHAR str[100];  
   double sum=0;
   ads_point tpt1,tpt2;
   ads_name lname;

   ads_polar(table.cpt1,0.0,table.len1/2,tpt1);
   ads_polar(tpt1,3*PI/2,table.height/2,tpt1);

   ads_polar(table.cpt3,0.0,table.len3/2,tpt2);
   ads_polar(tpt2,3*PI/2,table.height/2,tpt2);

   ads_polar(tpt1,3*PI/2,table.height+table.width/4,tpt1);
   ads_polar(tpt2,3*PI/2,table.height+table.width/4,tpt2);
   
   if (m_pSiteDrawCFG->getTableType() == CSiteDrawCFG::OneColumn) {
      for(j=0;j<n;j++){
        ads_polar(tpt1,3*PI/2,table.height,tpt1);
        ads_polar(tpt2,3*PI/2,table.height,tpt2);
      }
   }
   else if (m_pSiteDrawCFG->getTableType() == CSiteDrawCFG::TwoColumn) {
      for(j=0;j<n-1;j++){
        ads_polar(tpt1,3*PI/2,table.height,tpt1);
        ads_polar(tpt2,3*PI/2,table.height,tpt2);
      }
   }
   
   sum=SITE_GetTotal();

   StrFtos(sum,(short)m_pSiteDrawCFG->getPrecision(),str);

   rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), _T("합계"), asPnt3d(tpt1),  
		  table.width, 0.0, rxDefs::kMiddleCenter,
		  m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);

   rxEntity::createText(m_pSiteDrawCFG->getTextStyle(), str, asPnt3d(tpt2),
		  table.width, 0.0, rxDefs::kMiddleCenter,
		  m_pSiteDrawCFG->getTexLayer(), m_pSiteDrawCFG->getTexColor());
   ads_entlast(lname);
   ads_ssadd(lname,siteENT,siteENT);
}

double SITE_GetSum(void)
{
   short j;
   double sum=0;

   for(j=0;j<siteANUM;j++)
      sum+=siteAREA[j].area;

   return sum;
}

double SITE_GetTotal(void)
{
   short j;
   double sum=0,tarea;

//-- by iknow... 2005.11.25 --// 
// 반올림후 합산한 면적 산정 방식이 실제 전체 면적과 오차가 커서.
// 최종 합산 면적에서 반올림 실행..
   for(j=0;j<siteANUM;j++)
   {
	   //--> ryu code 2008-1-3
	  //--> 대지 구적표에서 정사각, 직사각 일때는 면적합계값을 다르게 하기위해 추가
	   if(siteAREA[j].shape == 1)
		  tarea=CROUNDN(siteAREA[j].base/1000*siteAREA[j].height/1000, m_pSiteDrawCFG->getPrecision());	
	   else
		  tarea=CROUNDN(siteAREA[j].base/1000*siteAREA[j].height/1000*0.5, m_pSiteDrawCFG->getPrecision());	
	   sum+=tarea;
   }
  
   //for(j=0;j<siteANUM;j++){
   //   tarea=CROUNDN(siteAREA[j].base/1000,m_pSiteDrawCFG->getPrecision())*
   //         CROUNDN(siteAREA[j].height/1000,m_pSiteDrawCFG->getPrecision())/2;
   //tarea=CROUNDN(tarea,m_pSiteDrawCFG->getPrecision());
   //   sum+=tarea;
   //}
//
   return sum;
}

short SITE_GetDigit(short a)
{
   short digit=0;

   while(a){
      a=(short)(a/10);
      digit++;
   }
   return digit;
}

/*----------------------------------------------------------------------------*/
void StrFtos(double value,short ndigit,TCHAR *str)  
{ 
   int mok,dec,i;
   TCHAR temp[50];  

   mok=(int)value;
   _stprintf(temp,_T("%d"),mok);  
   dec=_tcslen(temp);  

   _stprintf(temp,_T("%f"),CROUNDN(value,ndigit));  
   temp[dec+ndigit+1]=_T('\0');  

   if(value>0) _stprintf(str,_T("%s"),temp);  
   else{
      str[0]=_T('-');  
      for(i=0;i<(int)_tcslen(temp);i++) str[i+1]=temp[i];
      str[i+1]=_T('\0');  
   }
}

/*----------------------------------------------------------------------------*/
BOOL VarOsMode(short mode)
{
	BOOL bRet;
	bRet = VarSetShort(_T("OSMODE"),mode);  
	return bRet;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetReal(TCHAR *sym,ads_real r)  
{
	struct resbuf rbb;

	rbb.restype=RTREAL;
	rbb.resval.rreal=r;
	if (ads_setvar(sym,&rbb)!=RTNORM) 
		return FALSE;
	return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetPoint(TCHAR *sym,ads_point pt)  
{
	struct resbuf rbb;

	rbb.restype=RTPOINT;
	ads_point_set(pt,rbb.resval.rpoint);
	if (ads_setvar(sym,&rbb)!=RTNORM) 
		return FALSE;
	return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetShort(TCHAR *sym,short s)  
{
	struct resbuf rbb;

	rbb.restype=RTSHORT;
	rbb.resval.rint=s;
	if(ads_setvar(sym,&rbb)!=RTNORM) 
		return FALSE;
	return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetString(TCHAR *sym,TCHAR *str)  
{
   struct resbuf rbb;

   rbb.restype=RTSTR;
   rbb.resval.rstring=str;
   if(ads_setvar(sym,&rbb)!=RTNORM) 
	   return FALSE;
   return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetLong(TCHAR *sym,long l)  
{
   struct resbuf rbb;

   rbb.restype=RTLONG;
   rbb.resval.rlong=l;
   if(ads_setvar(sym,&rbb)!=RTNORM) 
	   return FALSE;
   return TRUE;
}

/*----------------------------------------------------------------------------*/
BOOL VarSetName(TCHAR *sym,ads_name name)  
{
   struct resbuf rbb;

   rbb.restype=RTENAME;
   rbb.resval.rlname[0]=name[0];
   rbb.resval.rlname[1]=name[1];
   if(ads_setvar(sym,&rbb)!=RTNORM) 
	   return FALSE;
   return TRUE;
}

/*----------------------------------------------------------------------------*/
short EntGetType(struct resbuf *rb)
{
    struct resbuf *tb;

    tb=rb;
    while(tb!=NULL){
        if(tb->restype==ENTITY_TYPE)
           return getcode(tb->resval.rstring);
        tb=tb->rbnext;
    }
    return 0;
}

/*----------------------------------------------------------------------------*/
short getcode(TCHAR *str)  
{
   short i;
   TCHAR *etype[18]={ _T("3DFACE"),    _T("ATTDEF"), _T("ATTRIB"), _T("ARC"),   _T("CIRCLE"), 
                     _T("DIMENSION"), _T("INSERT"), _T("LINE"),   _T("POINT"), _T("POLYLINE"), 
                     _T("SEQEND"),    _T("SHAPE"),  _T("SOLID"),  _T("TEXT"),  _T("TRACE"), 
                     _T("VERTEX"),    _T("VIEWPORT"), _T("LWPOLYLINE") } ; 

   for(i=0;i<18;i++)
      if(!_tcscmp(_tcsupr(str),etype[i])) return (short)(i+1);  

   return 0;
}

/*----------------------------------------------------------------------------*/
short GeoCheckSide(ads_point spt,ads_point ept,ads_point pt)
{
   double slope,dx,dy;
   double yval;
   short ret;

   if(GeoOneLine(spt,ept,pt)==kTrue) return NSIDE;

   dx=ept[0]-spt[0];
   dy=ept[1]-spt[1];
   slope=dy/dx;

   yval=slope*(pt[0]-spt[0])+spt[1];

   if(dx>0){
      if(yval>pt[1]) ret=RSIDE;
      else if(yval<pt[1]) ret=LSIDE;
      else  ret=NSIDE;
   }
   else if(dx<0){
      if(yval>pt[1]) ret=LSIDE;
      else if(yval<pt[1]) ret=RSIDE;
      else ret=NSIDE;
   }
   else{
      if(dy>0){
         if(spt[0]>pt[0]) ret=LSIDE;
         else if(spt[0]<pt[0]) ret=RSIDE;
         else ret=NSIDE;
      }
      else if(dy<0){
         if(spt[0]>pt[0]) ret=RSIDE;
         else if(spt[0]<pt[0]) ret=LSIDE;
         else ret=NSIDE;
      }
      else ret=NSIDE;
   }

   return ret;
}

/*----------------------------------------------------------------------------*/
BOOL GeoOneLine(ads_point p1,ads_point p2,ads_point p3)
{
   double xx,yy,mu,delta;

   if(fabs(p1[2]-p2[2])<ERROR_LIMIT){
      if(fabs(p1[2]-p3[2])<ERROR_LIMIT){
         delta=(p2[1]-p1[1])/(p2[0]-p1[0]);
         yy=delta*(p3[0]-p1[0])+p1[1];
         if(fabs(p3[1]-yy)<ERROR_LIMIT) 
			 return TRUE;
         return FALSE;
      }
      else 
		  return FALSE;
   }
   else{
      mu=(p1[2]-p3[2])/(p1[2]-p2[2]);
      xx=p1[0]-mu*(p1[0]-p2[0]);
      yy=p1[1]-mu*(p1[1]-p2[1]);

      if((fabs(xx-p3[0])<ERROR_LIMIT) && (fabs(yy-p3[1])<ERROR_LIMIT)) 
		  return TRUE;
      else 
		  return FALSE;
   }
}
