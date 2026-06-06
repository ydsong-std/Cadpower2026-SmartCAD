#include "stdafx.h"
#include <math.h>


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "rxLib.h"
//#include "common.h"
//#include "CpMacro.h"
//#include "cvar.h"


#include "cod.h"
#include "ColumnCFG.h"

extern CColumnCFG* m_pColumnCFG;
int autoscale_xdata(TCHAR *asc_str);			//added by iknow... 2003/01/07        

//-- by iknow... 2007.4.4 --// CommonArx.lib 사용..
//struct resbuf *lastrb(struct resbuf *rb);





void COD_Main()
{
	// column type
	switch(m_pColumnCFG->getType()) {
	case CColumnCFG::kColumnType1:
		// icon number
		IconNum = 0;
		// column type 
		ColType = 0;
		// H-Stl option
		HSif = 0;
		break;
	case CColumnCFG::kColumnType2:
		// icon number
		IconNum = 1;
		// column type 
		ColType = 0;
		// H-Stl option
		HSif = 1;
		break;
	case CColumnCFG::kColumnType3:
		// icon number
		IconNum = 3;
		// column type 
		ColType = 1;
		// H-Stl option
		HSif = 0;		
		break;
	case CColumnCFG::kColumnType4:		
		// icon number
		IconNum = 4;
		// column type 
		ColType = 1;
		// H-Stl option
		HSif = 1;
		break;
	case CColumnCFG::kColumnType5:		
		// icon number
		IconNum = 2;
		// column type 
		ColType = 2;
		// H-Stl option
		HSif = 1;
		break;
	}
	// column color code
	ColColor = m_pColumnCFG->getColColor();				
	// finish color code
	ColFColor = m_pColumnCFG->getFinColor();			 
	// hatch color code
	ColHColor = m_pColumnCFG->getHatColor();
	// column layer name & color
	_stprintf(ColLayer, _T("%s\0"), (LPCTSTR)m_pColumnCFG->getColLayer()); 
	ColColor = (short)m_pColumnCFG->getColColor();
	// finish layer name & color
	_stprintf(ColFLayer, _T("%s\0"), (LPCTSTR)m_pColumnCFG->getFinLayer()); 
	ColFColor = (short)m_pColumnCFG->getFinColor();
	// hatch layer name & color
	_stprintf(ColHLayer, _T("%s\0"), (LPCTSTR)m_pColumnCFG->getHatLayer()); 
	ColHColor = (short)m_pColumnCFG->getHatColor();
	// steel layer name & color
	_stprintf(ColSLayer, _T("%s\0"), (LPCTSTR)m_pColumnCFG->getStlLayer()); 
	ColSColor = (short)m_pColumnCFG->getStlColor();
	// "repeat" option
	ColR = 1;
	// "box cut" option
	if (m_pColumnCFG->isAutoBreak())
		ColB = 1;
	else
		ColB = 0;
	// "hatch draw" option
	if (m_pColumnCFG->isHatch())
		ColH = 1;
	else
		ColH = 0;
	// "finish line" option
	if (m_pColumnCFG->isFinish())
		ColF = 1;
	else 
		ColF = 0;
	// point or select method
	if (m_pColumnCFG->getMethod() == CColumnCFG::kColumnMethod1)
		PsDrawif = _T('P'); 
	else if (m_pColumnCFG->getMethod() == CColumnCFG::kColumnMethod2)
		PsDrawif = _T('S'); 
	// column width
	clX = (ads_real)m_pColumnCFG->getHorSize();
	// column length
	clY = (ads_real)m_pColumnCFG->getVerSize();
	// H-Stl width
	clXs = (ads_real)m_pColumnCFG->getStlWidth();
	// H-Stl length
	clYs = (ads_real)m_pColumnCFG->getStlHeight();
	// column angle
	entAng = (ads_real)m_pColumnCFG->getColRotate();
	// H-Stl angle
	clAng = (ads_real)m_pColumnCFG->getStlRotate();
	// finish line space
	FlLength = (ads_real)m_pColumnCFG->getFinish();
	// hatch space
	HatSpace = (ads_real)m_pColumnCFG->getHatch();
	// x coordinate
	clW = (ads_real)m_pColumnCFG->getHorPos();
	// y coordinate
	clH = (ads_real)m_pColumnCFG->getVerPos();

	// Main draw procedure
	if (m_pColumnCFG->getType() == CColumnCFG::kColumnType5) {
		clX = clY = 0;
	}

	col_main_draw();
}

/*------------------------------------------------------------------------*/
int col_main_draw()
{
    int retcode;
    long i=0,j=0; Adesk::Int32 sellen=0;
    ads_name selobj,enti,entj;
    ads_point cpt,spti,epti,sptj,eptj;
    struct resbuf *ebufi=NULL,*ebufj=NULL,*entbufi=NULL,*entbufj=NULL,*sptbufi=NULL,
           *sptbufj=NULL,*eptbufi=NULL,*eptbufj=NULL;

    while(1){
       if(PsDrawif==_T('P')){ 
          set_var_int(_T("OSMODE"),32); 
          //_MSGTable(642);
		  //if((retcode=ads_getpoint(NULL,"\n>>  Column   draw  point  [1.P] <*INT*> : ",cpt)) < 0)
		  if((retcode=GetPoint(NULL,_T("\n기준점 : "),cpt)) < 0) 
		  {
             if(retcode==RTCAN) break;
             return RTERROR;
          }
          if(retcode==RTNONE) break;

          if(ColType==0 || ColType==2)	
			  draw_rec_col(cpt);
		  else							
			  draw_cir_col(cpt);

          if(ColR==0) break;
       }
       else{   
          //_MSGTable(963);
		  //ads_printf("\n>> Select of center line : ");
		   ads_printf(_T("\n중심선 선택: ")); 
          if((retcode=ads_ssget(NULL,NULL,NULL,NULL,selobj)) < 0)
             return RTERROR;
          if(ads_sslength(selobj,&sellen) != RTNORM) return RTERROR;
          i = 0;
          while(i<sellen-1){
             ads_ssname(selobj,i,enti);
             ebufi=ads_entget(enti);
             entbufi=assoc(ebufi,ENTTYPE_GC);
             if(!_tcsicmp(entbufi->resval.rstring,_T("LINE"))){ 
                sptbufi=assoc(ebufi,STARTPTS_GC);
                eptbufi=assoc(ebufi,OTHERPTS_GC);
                Cpoint(spti,sptbufi->resval.rpoint);
                Cpoint(epti,eptbufi->resval.rpoint)

                j=i;
                while(j++<sellen-1){
                   ads_ssname(selobj,j,entj);
                   ebufj=ads_entget(entj);
                   entbufj=assoc(ebufi,ENTTYPE_GC);
                   if(!_tcsicmp(entbufj->resval.rstring,_T("LINE"))){ 
                      sptbufj=assoc(ebufj,STARTPTS_GC);
                      eptbufj=assoc(ebufj,OTHERPTS_GC);
                      Cpoint(sptj,sptbufj->resval.rpoint);
                      Cpoint(eptj,eptbufj->resval.rpoint);

                      if(ads_inters(spti,epti,sptj,eptj,1,cpt) == RTNORM)
					  {
						  if(ColType==0 || ColType==2)	
							  draw_rec_col(cpt);
						  else							
							  draw_cir_col(cpt);
					  }

                   } /* end if */
                }    /* end while */
             }       /* end if */
             i++;
             j=0;
          }          /* end while */
          if(ColR==0) break;
       }
    }
    return RTNORM;
}

/*------------------------------------------------------------------------*/
int draw_rec_col(ads_point cpt)
{
    ads_name ssname,enti,ssname1,enti1;
    ads_point spt,ept,rpt;
    ads_point s1pt1,s1pt2,s2pt1,s2pt2,s3pt1,s3pt2,s4pt1,s4pt2,
                     ss1pt1,ss1pt2,ss2pt1,ss2pt2,ss3pt1,ss3pt2,ss4pt1,ss4pt2;
    Adesk::Int32 entlen=0, entlen1=0; long i=0;
    short s1=0,s2=0,s3=0,s4=0,
          ss1=0,ss2=0,ss3=0,ss4=0;
    TCHAR lname[10],tmp_cen[10],tmp_fin[10],tmp_col[10];
    struct resbuf *ebuf=NULL,*ebuf1=NULL,*sptbuf=NULL,*eptbuf=NULL;
    struct resbuf RB1;
    TCHAR Layer1[20] = _T("\0"); 
    ads_name NAME;

    set_var_int(_T("OSMODE"),0); 
	
	//strcpy(tmp_cen, Check_Layer("C01"));
	Check_Layer(_T("C01"), tmp_cen); // modified by lado       
	_tcscpy(tmp_fin, ColFLayer); 
	_tcscpy(tmp_col, ColLayer); 

    if(IconNum !=2) {
		draw_col(cpt);
	}
    if(IconNum !=2 && ColF==1) {
		draw_fin_line(cpt);
	}
    if(IconNum !=2 && ColH==1) {
		draw_hatch();
	}

	// WAL Layer select for erase ---------------------------------------
	RB1.restype = 8;
	_tcscpy(Layer1, ColSLayer); 
	RB1.resval.rstring = Layer1;
	RB1.rbnext = NULL;
	ads_name_clear(NAME);

	if (ads_ssget(_T("W"), Spt1, Spt3, &RB1, NAME) == RTNORM) { 
		if(ads_sslength(NAME,&entlen)==RTNORM) {
			ads_command(RTSTR, _T("erase"), RTPICKS, NAME, RTSTR, _T(""), 0); 
		}
	}
	// ---------------------------------------------------------------------

    if(IconNum!=2 && ColB==1){
	   ads_ssget(_T("C"),Spt1,Spt3,NULL,ssname); 
       ads_sslength(ssname,&entlen);
       ads_command(RTSTR,_T("TRIM"),RTENAME,Cent1,RTENAME,Cent2, 
                   RTENAME,Cent3,RTENAME,Cent4,RTSTR,_T(""),0); 

       for(i=0;i<entlen;i++){
          ads_ssname(ssname,i,enti);
          ebuf=ads_entget(enti);
          ebuf1=assoc(ebuf,LAYERNAME_GC);
          _stprintf(lname,_T("%s"),ebuf1->resval.rstring); 

          if(!_tcsicmp(lname,tmp_cen)) continue; 
          if(ColF==1)
             if(!_tcsicmp(lname,tmp_fin)) continue; 

          ads_command(RTLB,RTENAME,enti,RTPOINT,cpt,RTLE,0);
       }
       ads_command(RTSTR,_T(""),RTNONE); 
       ads_ssfree(ssname);

       if(ColF==1){
          ads_ssget(_T("C"),Fpt1,Fpt3,NULL,ssname1); 
          ads_sslength(ssname1,&entlen1);

          ads_command(RTSTR,_T("TRIM"),RTENAME,Fent1,RTENAME,Fent2, 
                      RTENAME,Fent3,RTENAME,Fent4,RTSTR,_T(""),0); 

          for(i=0;i<entlen1;i++){
             ads_ssname(ssname1,i,enti1);
             ebuf=ads_entget(enti1);
             ebuf1=assoc(ebuf,LAYERNAME_GC);
             _stprintf(lname,_T("%s"),ebuf1->resval.rstring); 

			 if (ads_name_equal(Fent1, enti1) || ads_name_equal(Fent2, enti1) ||
				 ads_name_equal(Fent3, enti1) || ads_name_equal(Fent4, enti1))
				 continue;

			 if(_tcsicmp(lname,tmp_fin) && _tcsicmp(lname,tmp_col)) continue; 

             if(check_same_ent(enti1)) continue;
             sptbuf=assoc(ebuf,STARTPTS_GC);
             eptbuf=assoc(ebuf,OTHERPTS_GC);

             Cpoint(spt,sptbuf->resval.rpoint);
             Cpoint(ept,eptbuf->resval.rpoint);

             if(ads_inters(Fpt1,Fpt2,spt,ept,1,rpt) == RTNORM) {
                if(!_tcsicmp(lname,tmp_fin)){ 
                   if(s1==0){
                      Cpoint(s1pt1,rpt);
                      s1++;
                   }
                   else{
                      Cpoint(s1pt2,rpt);
                      s1++;
                   }
                }
                else{
                   if(ss1==0){
                      Cpoint(ss1pt1,rpt);
                      ss1++;
                   }
                   else{
                      Cpoint(ss1pt2,rpt);
                      ss1++;
                   }
                }
             }
             if(ads_inters(Fpt2,Fpt3,spt,ept,1,rpt) == RTNORM){
                if(!_tcsicmp(lname,tmp_fin)){ 
                   if(s2==0){
                      Cpoint(s2pt1,rpt);
                      s2++;
                   }
                   else{
                      Cpoint(s2pt2,rpt);
                      s2++;
                   }
                }
                else{
                   if(ss2==0){
                      Cpoint(ss2pt1,rpt);
                      ss2++;
                   }
                   else{
                      Cpoint(ss2pt2,rpt);
                      ss2++;
                   }
                }
             }
             if(ads_inters(Fpt3,Fpt4,spt,ept,1,rpt) == RTNORM){
                if(!_tcsicmp(lname,tmp_fin)){ 
                   if(s3==0){
                      Cpoint(s3pt1,rpt);
                      s3++;
                   }
                   else{
                      Cpoint(s3pt2,rpt);
                      s3++;
                   }
                }
                else{
                   if(ss3==0){
                      Cpoint(ss3pt1,rpt);
                      ss3++;
                   }
                   else{
                      Cpoint(ss3pt2,rpt);
                      ss3++;
                   }
                }
             }
             if(ads_inters(Fpt4,Fpt1,spt,ept,1,rpt) == RTNORM){
                if(!_tcsicmp(lname,tmp_fin)){ 
                   if(s4==0){
                      Cpoint(s4pt1,rpt);
                      s4++;
                   }
                   else{
                      Cpoint(s4pt2,rpt);
                      s4++;
                   }
                }
                else{
                   if(ss4==0){
                      Cpoint(ss4pt1,rpt);
                      ss4++;
                   }
                   else{
                      Cpoint(ss4pt2,rpt);
                      ss4++;
                   }
                }
             }
             if(!_tcsicmp(lname,tmp_fin)) 
                ads_command(RTLB,RTENAME,enti1,RTPOINT,cpt,RTLE,0);
          }
          ads_command(RTSTR,_T(""),RTNONE); 
          ads_ssfree(ssname);

		  AcDbObjectId objId, objId1, objId2;
          if(ss1!=0) {
			  //break_line(Fent1,Fpt1,Fpt2,s1pt1,s1pt2,ss1pt1,ss1pt2,s1);
			  acdbGetObjectId(objId, Fent1);
//-- by iknow... 2003.05.02 --// 벽체에 마감선이 없을경우 교차하는 기둥의 마감선이 사라지는 문제수정
			  if(s1==ss1)
				  rxEntity::breakLine(objId, asPnt3d(s1pt1), asPnt3d(s1pt2), objId1, objId2);
			  else if(s1==0)
				  rxEntity::breakLine(objId, asPnt3d(ss1pt1), asPnt3d(ss1pt2), objId1, objId2);
//			  rxEntity::breakLine(objId, asPnt3d(s1pt1), asPnt3d(s1pt2), objId1, objId2);
		  }
          if(ss2!=0) {
			  //break_line(Fent2,Fpt2,Fpt3,s2pt1,s2pt2,ss2pt1,ss2pt2,s2);
			  acdbGetObjectId(objId, Fent2);
//-- by iknow... 2003.05.02 --//
			  if(s2==ss2)
				  rxEntity::breakLine(objId, asPnt3d(s2pt1), asPnt3d(s2pt2), objId1, objId2);
			  else if(s2==0)
				  rxEntity::breakLine(objId, asPnt3d(ss2pt1), asPnt3d(ss2pt2), objId1, objId2);
//			  rxEntity::breakLine(objId, asPnt3d(s2pt1), asPnt3d(s2pt2), objId1, objId2);
		  }
          if(ss3!=0) {
			  //break_line(Fent3,Fpt3,Fpt4,s3pt1,s3pt2,ss3pt1,ss3pt2,s3);
			  acdbGetObjectId(objId, Fent3);
//-- by iknow... 2003.05.02 --//
			  if(s3==ss3)
				  rxEntity::breakLine(objId, asPnt3d(s3pt1), asPnt3d(s3pt2), objId1, objId2);
			  else if(s3==0)
				  rxEntity::breakLine(objId, asPnt3d(ss3pt1), asPnt3d(ss3pt2), objId1, objId2);
//			  rxEntity::breakLine(objId, asPnt3d(s3pt1), asPnt3d(s3pt2), objId1, objId2);
		  }
          if(ss4!=0) {
			  //break_line(Fent4,Fpt4,Fpt1,s4pt1,s4pt2,ss4pt1,ss4pt2,s4);
			  acdbGetObjectId(objId, Fent4);
//-- by iknow... 2003.05.02 --//
			  if(s4==ss4)
				  rxEntity::breakLine(objId, asPnt3d(s4pt1), asPnt3d(s4pt2), objId1, objId2);
			  else if(s4==0)
				  rxEntity::breakLine(objId, asPnt3d(ss4pt1), asPnt3d(ss4pt2), objId1, objId2);
//			  rxEntity::breakLine(objId, asPnt3d(s4pt1), asPnt3d(s4pt2), objId1, objId2);
		  }
       }
    }

    if(HSif==1) draw_Hstl(cpt);

    return RTNORM;
}

/*------------------------------------------------------------------------*/
int check_same_ent(ads_name ent)
{
   if(ent[0]==Fent1[0] && ent[1]==Fent1[1]) return 1;
   if(ent[0]==Fent2[0] && ent[1]==Fent2[1]) return 1;
   if(ent[0]==Fent3[0] && ent[1]==Fent3[1]) return 1;
   if(ent[0]==Fent4[0] && ent[1]==Fent4[1]) return 1;

   return 0;
}

/*------------------------------------------------------------------------*/
/*void break_line(ads_name ent,ads_point pt1,ads_point pt2,ads_point pt3,ads_point pt4,ads_point pt5,ads_point pt6,short num)
{
    ads_real dis1,dis2;
    ads_point spt,ept,pt;

    Cpoint(spt,pt1);
    Cpoint(ept,pt2);

    if(num==0){
       Cpoint(spt,pt5);
       Cpoint(ept,pt6);
    }
    if(num==1){
       if(pt3[0]==0 && pt3[1]==0){
            Cpoint(pt,pt4);
       }
       else{
           Cpoint(pt,pt3);
       }

       dis1=ads_distance(pt5,pt);
       dis2=ads_distance(pt6,pt);

       if(dis1>=dis2){
          Cpoint(spt,pt5);
       }
       else{
          Cpoint(spt,pt6);
       }
       Cpoint(ept,pt);
    }
    if(num==2){
       Cpoint(spt,pt3);
       Cpoint(ept,pt4);
    }

    ads_command(RTSTR,"break",RTENAME,ent,RTPOINT,spt,RTPOINT,ept,RTNONE);
}
*/ // blocked by lado
/*------------------------------------------------------------------------*/
void draw_col(ads_point pt1)
{
    ads_point tpt;
    ads_real anglept,dispoint;

    ads_polar(pt1, DTR(90), clY-clH,tpt);
    ads_polar(tpt, DTR(0),  clX-clW,Spt1);
    ads_polar(Spt1,DTR(180),clX,Spt2);
    ads_polar(Spt2,DTR(270),clY,Spt3);
    ads_polar(Spt3,DTR(0),  clX,Spt4);

	anglept = ads_angle(pt1,Spt1);
    dispoint = ads_distance(pt1,Spt1);
    ads_polar(pt1,anglept+DTR(entAng),dispoint,Spt1);
    anglept = ads_angle(pt1,Spt2);
    dispoint = ads_distance(pt1,Spt2);
    ads_polar(pt1,anglept+DTR(entAng),dispoint,Spt2);
    anglept = ads_angle(pt1,Spt3);
    dispoint = ads_distance(pt1,Spt3);
    ads_polar(pt1,anglept+DTR(entAng),dispoint,Spt3);
    anglept = ads_angle(pt1,Spt4);
    dispoint = ads_distance(pt1,Spt4);
    ads_polar(pt1,anglept+DTR(entAng),dispoint,Spt4);

    draw_rect(Spt1,Spt2,Spt3,Spt4,ColLayer,ColColor,1);
}


/*------------------------------------------------------------------------*/
void draw_fin_line(ads_point pt1)
{
	ads_point tpt;
	double ang = ads_angle(Spt1, Spt2);

	ads_polar(Spt1, ang - DTR(90), m_pColumnCFG->getFinish(), tpt);
	ads_polar(tpt, ang - DTR(180), m_pColumnCFG->getFinish(), Fpt1);
	ads_polar(Fpt1, ang, m_pColumnCFG->getHorSize() + m_pColumnCFG->getFinish()*2, Fpt2);
	ads_polar(Fpt2, ang + DTR(90), m_pColumnCFG->getVerSize() + m_pColumnCFG->getFinish()*2, Fpt3);
	ads_polar(Fpt3, ang + DTR(180), m_pColumnCFG->getHorSize() + m_pColumnCFG->getFinish()*2, Fpt4);

    draw_rect(Fpt1,Fpt2,Fpt3,Fpt4,ColFLayer,ColFColor,0);
}


/*------------------------------------------------------------------------*/
void draw_Hstl(ads_point pt)
{
    ads_real col_hangh,col_hangv;
    ads_point tpt,shp1,shp2,shp3,shp4,shp5,shp6,shp7,
              shp8,shp9,shp10,shp11,shp12;
    TCHAR tmp[10]=_T("\0"); 
	ads_real ang = 0.0;

	ang = (ads_real)m_pColumnCFG->getStlRotate();

    col_hangh=DTR(ang)+DTR(entAng);
    col_hangv=DTR(ang)+DTR(entAng)+DTR(90);

    ads_polar(pt, DTR(180), clX/2-clW, pt);
    ads_polar(pt, DTR(270), clY/2-clH, pt);

	ads_real web, flange;
	web = (ads_real)m_pColumnCFG->getStlWeb();
	flange = (ads_real)m_pColumnCFG->getStlFlange();

    ads_polar(pt,col_hangv,clYs/2,tpt);
    ads_polar(tpt,col_hangh,clXs/2,shp1);
	ads_polar(shp1,PI+col_hangv,flange,shp2);
	ads_polar(shp2, PI+col_hangh,clXs/2-web/2,shp3);
//-- by iknow... 2003.05.01 --// 수식잘못됨. 웨브 -> 플랜지 로 수정.
	ads_polar(shp3,PI+col_hangv,clYs-flange*2,shp4);
//	ads_polar(shp3,PI+col_hangv,clYs-web*2,shp4);
	ads_polar(shp4,col_hangh,clXs/2-web/2,shp5);
	ads_polar(shp5,PI+col_hangv,flange,shp6);
    ads_polar(shp6,PI+col_hangh,clXs,shp7);
	ads_polar(shp7,col_hangv,flange,shp8);
	ads_polar(shp8,col_hangh,clXs/2-web/2,shp9);
//-- by iknow... 2003.05.01 --//
	ads_polar(shp9,col_hangv,clYs-flange*2,shp10); 
//	ads_polar(shp9,col_hangv,clYs-web*2,shp10);
	ads_polar(shp10,PI+col_hangh,clXs/2-web/2,shp11);
	ads_polar(shp11,col_hangv,flange,shp12);


	Make_Clayer(ColSLayer);
    set_color(ColSColor);

    ads_command(RTSTR,_T("pline"),RTPOINT,shp1,RTPOINT,shp2,RTPOINT,shp3, 
                RTPOINT,shp4,RTPOINT,shp5,RTPOINT,shp6,RTPOINT,shp7,
                RTPOINT,shp8,RTPOINT,shp9,RTPOINT,shp10,RTPOINT,shp11,
                RTPOINT,shp12,RTSTR,_T("c"),RTNONE); 
}

/*------------------------------------------------------------------------*/
void draw_hatch()
{
    double len;
    ads_point hpt1,hpt2,hpt3,hpt4;

    len=sqrt(2*HatSpace*HatSpace);

    ads_polar(Spt1,DTR((180+entAng)),len,hpt1);
    ads_polar(Spt3,DTR((90+entAng)), len,hpt2);
    ads_polar(Spt1,DTR((270+entAng)),len,hpt3);
    ads_polar(Spt3,DTR((0+entAng)),  len,hpt4);

    Make_Clayer(ColHLayer);
    set_color(ColHColor);

    ads_command(RTSTR,_T("line"),RTPOINT,hpt1,RTPOINT,hpt2,RTSTR,_T(""),RTNONE); 
    ads_command(RTSTR,_T("line"),RTPOINT,Spt1,RTPOINT,Spt3,RTSTR,_T(""),RTNONE); 
    ads_command(RTSTR,_T("line"),RTPOINT,hpt3,RTPOINT,hpt4,RTSTR,_T(""),RTNONE); 

}

/*------------------------------------------------------------------------*/
void draw_rect(ads_point p1,ads_point p2,ads_point p3,ads_point p4,TCHAR *layer,short color,short mode) 
{
    Make_Clayer(layer);
    set_color(color);

	CString finlayer;

	//finlayer.Format("%s", Check_Layer("C12"));
	Check_Layer(_T("C12"), finlayer.GetBuffer(100)); // modified by lado      

   ads_command(RTSTR,_T("line"),RTPOINT,p1,RTPOINT,p2,RTSTR,_T(""),RTNONE); 
   if (finlayer.CompareNoCase(layer) == 0) autoscale_xdata(_T("ASC_FINISH")); 
   (mode==0) ? ads_entlast(Fent1) : ads_entlast(Cent1);

   ads_command(RTSTR,_T("line"),RTPOINT,p2,RTPOINT,p3,RTSTR,_T(""),RTNONE); 
   if (finlayer.CompareNoCase(layer) == 0) autoscale_xdata(_T("ASC_FINISH")); 
   (mode==0) ? ads_entlast(Fent2) : ads_entlast(Cent2);

   ads_command(RTSTR,_T("line"),RTPOINT,p3,RTPOINT,p4,RTSTR,_T(""),RTNONE); 
   if (finlayer.CompareNoCase(layer) == 0) autoscale_xdata(_T("ASC_FINISH")); 
   (mode==0) ? ads_entlast(Fent3) : ads_entlast(Cent3);

   ads_command(RTSTR,_T("line"),RTPOINT,p4,RTPOINT,p1,RTSTR,_T(""),RTNONE); 
   if (finlayer.CompareNoCase(layer) == 0) autoscale_xdata(_T("ASC_FINISH")); 
   (mode==0) ? ads_entlast(Fent4) : ads_entlast(Cent4);
}

/*------------------------------------------------------------------------*/
int draw_cir_col(ads_point cpt)
{
    ads_name ssname,enti,ssname1,enti1,pent;
    ads_point spt,spt1,spt2,spt3,spt4,spt5,spt6,spt7,
              spt8,ept,fpt1,fpt2,fpt3,fpt4,rpt;
    ads_real ang;
    Adesk::Int32 entlen=0, entlen1=0; long i=0, len=0;
    TCHAR lname[10],tmp_fin[10],tmp_col[10],tmp_cen[10]; 
    struct resbuf *ebuf=NULL,*ebuf1=NULL,*pointlist=NULL;

    short f1=0,f2=0,f3=0,f4=0,c1=0,c2=0,c3=0,c4=0,chk=0;
    ENT_DATA fin1[3],fin2[3],fin3[3],fin4[3],
             col1[3],col2[3],col3[3],col4[3];

    set_var_int(_T("OSMODE"),0); 
    
	//strcpy(tmp_cen, Check_Layer("C01"));	
	Check_Layer(_T("C01"), tmp_cen); // modified by lado    
	_tcscpy(tmp_fin, ColFLayer); 	
	_tcscpy(tmp_col, ColLayer);	 

    if(ColH==1) 
		draw_cir_hatch(cpt);	
    draw_cir(cpt);
    if(ColF==1) 
		draw_fin_circle(cpt);	

    if(ColB==1){
       if(ColF==1){
           ads_polar(cpt,DTR(0),  clX/2+FlLength,spt1);
           ads_polar(cpt,DTR(45), clX/2+FlLength,spt2);
           ads_polar(cpt,DTR(90), clX/2+FlLength,spt3);
           ads_polar(cpt,DTR(135),clX/2+FlLength,spt4);
           ads_polar(cpt,DTR(180),clX/2+FlLength,spt5);
           ads_polar(cpt,DTR(225),clX/2+FlLength,spt6);
           ads_polar(cpt,DTR(270),clX/2+FlLength,spt7);
           ads_polar(cpt,DTR(315),clX/2+FlLength,spt8);

           pointlist=ads_buildlist(RTPOINT,spt1,RTPOINT,spt2,RTPOINT,spt3,RTPOINT,spt4,
                                   RTPOINT,spt5,RTPOINT,spt6,RTPOINT,spt7,RTPOINT,spt8, 0);

           ads_ssget(_T("CP"),pointlist,NULL,NULL,ssname1); 
           ads_sslength(ssname1,&entlen1);
           ads_command(RTSTR,_T("TRIM"),RTENAME,Cfent,RTSTR,_T(""),0); 

           for(i=0;i<entlen1;i++){
              ads_ssname(ssname1,i,enti1);
              ebuf=ads_entget(enti1);
              ebuf1=assoc(ebuf,LAYERNAME_GC);
              _stprintf(lname,_T("%s"),ebuf1->resval.rstring); 

              if(Cfent[0]==enti1[0] && Cfent[1]==enti1[1]) continue;
              if(Ccent[0]==enti1[0] && Ccent[1]==enti1[1]) continue;
              if(_tcsicmp(lname,tmp_fin)) continue;  
              ads_command(RTLB,RTENAME,enti1,RTPOINT,cpt,RTLE,0);
           }
           ads_command(RTSTR,_T(""),RTNONE); 

           ads_polar(cpt,DTR(45), (clX/2+FlLength)*sqrt(2.0)+10,fpt1);
           ads_polar(cpt,DTR(135),(clX/2+FlLength)*sqrt(2.0)+10,fpt2);
           ads_polar(cpt,DTR(225),(clX/2+FlLength)*sqrt(2.0)+10,fpt3);
           ads_polar(cpt,DTR(315),(clX/2+FlLength)*sqrt(2.0)+10,fpt4);

           pointlist=ads_buildlist(RTPOINT,fpt1,RTPOINT,fpt2,
                                   RTPOINT,fpt3,RTPOINT,fpt4,0);

           ads_ssget(_T("CP"),pointlist,NULL,NULL,ssname1); 
           ads_sslength(ssname1,&entlen1);
		 
           for(i=0;i<entlen1;i++)
		   {
              ads_ssname(ssname1,i,enti1);
              ebuf=ads_entget(enti1);
             
			  // kim.......S
			  ebuf1=assoc(ebuf,0);
			  if(_tcsicmp(ebuf1->resval.rstring,_T("LINE")) == 0) 
			  {
			  // kim.......E

			  ebuf1=assoc(ebuf,LAYERNAME_GC);
              _stprintf(lname,_T("%s"),ebuf1->resval.rstring); 

              ebuf1=assoc(ebuf,STARTPTS_GC);
              Cpoint(spt,ebuf1->resval.rpoint);

              ebuf1=assoc(ebuf,OTHERPTS_GC);
              
			  if(ebuf1 == NULL)
			  {
				  return 0;
			  }
			  Cpoint(ept,ebuf1->resval.rpoint);
              
			  ang=ads_angle(spt,ept);
              if(Cfent[0]==enti1[0] && Cfent[1]==enti1[1]) continue;
              if(Ccent[0]==enti1[0] && Ccent[1]==enti1[1]) continue;

              if(_tcsicmp(lname,tmp_fin) && _tcsicmp(lname,tmp_col) && 
                 _tcsicmp(lname,tmp_cen)) continue; 

              if(ads_inters(fpt1,fpt2,spt,ept,1,rpt)==RTNORM){
                 if(!_tcsicmp(lname,tmp_fin)){ 
                    if(f1==0){
                       fin1[f1].entname[0]=enti1[0];
                       fin1[f1].entname[1]=enti1[1];
                       Cpoint(fin1[f1].espt,spt);
                       Cpoint(fin1[f1].eept,ept);
                       f1++;
                    }
                    else{
                       fin1[f1].entname[0]=enti1[0];
                       fin1[f1].entname[1]=enti1[1];
                       Cpoint(fin1[f1].espt,spt);
                       Cpoint(fin1[f1].eept,ept);
                       f1++;
                    }
                 }
                 if(!_tcsicmp(lname,tmp_col)){ 
                    if(c1==0){
                       col1[c1].entname[0]=enti1[0];
                       col1[c1].entname[1]=enti1[1];
                       Cpoint(col1[c1].espt,spt);
                       Cpoint(col1[c1].eept,ept);
                       c1++;
                    }
                    else{
                       col1[c1].entname[0]=enti1[0];
                       col1[c1].entname[1]=enti1[1];
                       Cpoint(col1[c1].espt,spt);
                       Cpoint(col1[c1].eept,ept);
                       c1++;
                    }
                 }
              }
              if(ads_inters(fpt2,fpt3,spt,ept,1,rpt)==RTNORM){
                 if(!_tcsicmp(lname,tmp_fin)){ 
                    if(f2==0){
                       fin2[f2].entname[0]=enti1[0];
                       fin2[f2].entname[1]=enti1[1];
                       Cpoint(fin2[f2].espt,spt);
                       Cpoint(fin2[f2].eept,ept);
                       f2++;
                    }
                    else{
                       fin2[f2].entname[0]=enti1[0];
                       fin2[f2].entname[1]=enti1[1];
                       Cpoint(fin2[f2].espt,spt);
                       Cpoint(fin2[f2].eept,ept);
                       f2++;
                    }
                 }
                 if(!_tcsicmp(lname,tmp_col)){ 
                    if(c2==0){
                       col2[c2].entname[0]=enti1[0];
                       col2[c2].entname[1]=enti1[1];
                       Cpoint(col2[c2].espt,spt);
                       Cpoint(col2[c2].eept,ept);
                       c2++;
                    }
                    else{
                       col2[c2].entname[0]=enti1[0];
                       col2[c2].entname[1]=enti1[1];
                       Cpoint(col2[c2].espt,spt);
                       Cpoint(col2[c2].eept,ept);
                       c2++;
                    }
                 }
              }
              if(ads_inters(fpt3,fpt4,spt,ept,1,rpt)==RTNORM){
                 if(!_tcsicmp(lname,tmp_fin)){ 
                    if(f3==0){
                       fin3[f3].entname[0]=enti1[0];
                       fin3[f3].entname[1]=enti1[1];
                       Cpoint(fin3[f3].espt,spt);
                       Cpoint(fin3[f3].eept,ept);
                       f3++;
                    }
                    else{
                       fin3[f3].entname[0]=enti1[0];
                       fin3[f3].entname[1]=enti1[1];
                       Cpoint(fin3[f3].espt,spt);
                       Cpoint(fin3[f3].eept,ept);
                       f3++;
                    }
                 }
                 if(!_tcsicmp(lname,tmp_col)){ 
                    if(c3==0){
                       col3[c3].entname[0]=enti1[0];
                       col3[c3].entname[1]=enti1[1];
                       Cpoint(col3[c3].espt,spt);
                       Cpoint(col3[c3].eept,ept);
                       c3++;
                    }
                    else{
                       col3[c3].entname[0]=enti1[0];
                       col3[c3].entname[1]=enti1[1];
                       Cpoint(col3[c3].espt,spt);
                       Cpoint(col3[c3].eept,ept);
                       c3++;
                    }
                 }
              }
              if(ads_inters(fpt4,fpt1,spt,ept,1,rpt)==RTNORM){
                 if(!_tcsicmp(lname,tmp_fin)){ 
                    if(f4==0){
                       fin4[f4].entname[0]=enti1[0];
                       fin4[f4].entname[1]=enti1[1];
                       Cpoint(fin4[f4].espt,spt);
                       Cpoint(fin4[f4].eept,ept);
                       f4++;
                    }
                    else{
                       fin4[f4].entname[0]=enti1[0];
                       fin4[f4].entname[1]=enti1[1];
                       Cpoint(fin4[f4].espt,spt);
                       Cpoint(fin4[f4].eept,ept);
                       f4++;
                    }
                 }
                 if(!_tcsicmp(lname,tmp_col)){ 
                    if(c4==0){
                       col4[c4].entname[0]=enti1[0];
                       col4[c4].entname[1]=enti1[1];
                       Cpoint(col4[c4].espt,spt);
                       Cpoint(col4[c4].eept,ept);
                       c4++;
                    }
                    else{
                       col4[c4].entname[0]=enti1[0];
                       col4[c4].entname[1]=enti1[1];
                       Cpoint(col4[c4].espt,spt);
                       Cpoint(col4[c4].eept,ept);
                       c4++;
                    }
                 }
              }
			  
			  // kim.......S
			  }
			  // kim.......E

           }
           if(c1!=0){
              ang=ads_angle(fpt1,fpt2);
              len=(long)ads_distance(fpt1,fpt2);
              ads_polar(fpt1,ang,len/2,rpt);
              break_circle(Cfent,fin1,col1,f1,rpt);
              chk++;
           }
           if(c2!=0){
              ang=ads_angle(fpt2,fpt3);
              len=(long)ads_distance(fpt2,fpt3);
              ads_polar(fpt2,ang,len/2,rpt);
              break_circle(Cfent,fin2,col2,f2,rpt);
              ads_entlast(pent);
              chk++;
           }
           if(c3!=0){
              ang=ads_angle(fpt3,fpt4);
              len=(long)ads_distance(fpt3,fpt4);
              ads_polar(fpt3,ang,len/2,rpt);
              if(chk>=2) break_circle(pent,fin3,col3,f3,rpt);
              else       break_circle(Cfent,fin3,col3,f3,rpt);
              ads_entlast(pent);
              chk++;
           }
           if(c4!=0){
              ang=ads_angle(fpt4,fpt1);
              len=(long)ads_distance(fpt4,fpt1);
              ads_polar(fpt4,ang,len/2,rpt);
              if(chk>=2) break_circle(pent,fin4,col4,f4,rpt);
              else       break_circle(Cfent,fin4,col4,f4,rpt);
           }

           ads_ssfree(ssname);
           ads_relrb(pointlist);
       }
       ads_polar(cpt,DTR(45), clX/2,spt1);
       ads_polar(cpt,DTR(225),clX/2,spt2);

       ads_ssget(_T("C"),spt1,spt2,NULL,ssname); 
       ads_sslength(ssname,&entlen);
       ads_command(RTSTR,_T("TRIM"),RTENAME,Ccent,RTSTR,_T(""),0); 

       for(i=0;i<entlen;i++){
          ads_ssname(ssname,i,enti);
          ebuf=ads_entget(enti);
          ebuf1=assoc(ebuf,LAYERNAME_GC);
          _stprintf(lname,_T("%s"),ebuf1->resval.rstring); 
          if(!_tcsicmp(lname,tmp_cen)) continue; 
          ads_command(RTLB,RTENAME,enti,RTPOINT,cpt,RTLE,0);
       }
       ads_command(RTSTR,_T(""),RTNONE); 
       ads_ssfree(ssname);
    }

	ads_point tpt;
	ads_polar(cpt, DTR(0), clX/2 - clW, tpt);
	ads_polar(tpt, DTR(90), clX/2-clH, cpt);

    if(HSif==1) draw_Hstl(cpt);

    return RTNORM;

}

/*------------------------------------------------------------------------*/
void break_circle(ads_name ent,ENT_DATA fd[],ENT_DATA cd[],short f,ads_point pt)
{
   ads_real dis1,dis2;
   switch(f){
       case 0: ads_command(RTSTR,_T("TRIM"),RTENAME,cd[0].entname,RTENAME,cd[1].entname, 
                           RTSTR,_T(""), RTLB,RTENAME,ent,RTPOINT,pt,RTLE,RTSTR,_T(""),RTNONE); 
               break;

       case 1: dis1=ads_distance(fd[0].espt,cd[0].espt);
               dis2=ads_distance(fd[0].espt,cd[1].espt);
               if(dis1>dis2){
                  ads_command(RTSTR,_T("TRIM"),RTENAME,fd[0].entname,RTENAME,cd[0].entname, 
                              RTSTR,_T(""), RTLB,RTENAME,ent,RTPOINT,pt,RTLE,RTSTR,_T(""),RTNONE); 
               }
               else{
                  ads_command(RTSTR,_T("TRIM"),RTENAME,fd[0].entname,RTENAME,cd[1].entname, 
                              RTSTR,_T(""), RTLB,RTENAME,ent,RTPOINT,pt,RTLE,RTSTR,_T(""),RTNONE); 
               }
               break;

       case 2: ads_command(RTSTR,_T("TRIM"),RTENAME,fd[0].entname,RTENAME,fd[1].entname, 
                           RTSTR,_T(""), RTLB,RTENAME,ent,RTPOINT,pt,RTLE,RTSTR,_T(""),RTNONE); 
   }
}

/*------------------------------------------------------------------------*/
void draw_cir(ads_point cpt)
{
   ads_real radius;

   radius=clX/2;
   draw_circle(cpt,radius,ColLayer,ColColor,0);
}

/*------------------------------------------------------------------------*/
void draw_fin_circle(ads_point cpt)
{
    ads_real radius;

    radius=clX/2+FlLength;
    draw_circle(cpt,radius,ColFLayer,ColFColor,1);
}

/*------------------------------------------------------------------------*/
void draw_cir_hatch(ads_point cpt)
{
    ads_point hpt1,hpt2;
    ads_real ang;

    Make_Clayer(ColHLayer);
    set_color(ColHColor);

	ads_point tpt;
	ads_polar(cpt, DTR(180), clX/2 - clW, tpt);
	ads_polar(tpt, DTR(-90), clX/2-clH, cpt);

    ads_polar(cpt,DTR(45), clX/2,hpt1);
    ads_polar(cpt,DTR(225),clX/2,hpt2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,hpt1,RTPOINT,hpt2,RTSTR,_T(""),RTNONE); 

    ang=sinh(HatSpace/(clX/2));
    ads_polar(cpt,DTR(45)+ang, clX/2,hpt1);
    ads_polar(cpt,DTR(225)-ang,clX/2,hpt2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,hpt1,RTPOINT,hpt2,RTSTR,_T(""),RTNONE); 

    ads_polar(cpt,DTR(45)-ang, clX/2,hpt1);
    ads_polar(cpt,DTR(225)+ang,clX/2,hpt2);
    ads_command(RTSTR,_T("LINE"),RTPOINT,hpt1,RTPOINT,hpt2,RTSTR,_T(""),RTNONE); 
}
/*------------------------------------------------------------------------*/
void draw_circle(ads_point cpt,ads_real rad,TCHAR *layer,short color,short mode) 
{
    Make_Clayer(layer);
    set_color(color);

	com_rtstart(0, 0, 0, rad, 0, 0);
    ads_command(RTSTR,_T("CIRCLE"), RTPOINT,cpt, RTSTR_R,s4, RTNONE); 
	com_rtsend();

	CString finlayer;
	//finlayer.Format("%s", Check_Layer("C12"));
	Check_Layer(_T("C12"), finlayer.GetBuffer(100)); // modified by lado    

	if (finlayer.CompareNoCase(layer) == 0) autoscale_xdata(_T("ASC_FINISH"));  
   if(mode==0) ads_entlast(Ccent);
   else        ads_entlast(Cfent);
}


int autoscale_xdata(TCHAR *asc_str) 
{
    ads_name ssGet, ssName;
    struct resbuf *rbList = NULL, *rbtail = NULL, *xdata = NULL;
 
    if (ads_ssget(_T("L"), NULL, NULL, NULL, ssGet) != RTNORM) 
        return FALSE;
    ads_ssname(ssGet, 0L, ssName);
    if ((rbList = ads_entget(ssName)) != NULL)
    {
        if (ads_tblsearch(_T("APPID"), asc_str, 0) == NULL) 
            ads_regapp(asc_str);

        xdata = ads_buildlist(-3,1001,asc_str,1000,_T("AUTOSCALE"),0); 
        rbtail = lastrb(rbList);
        rbtail->rbnext = xdata;

        if (ads_entmod(rbList) != RTNORM)
        {
            ads_relrb(xdata);
            ads_relrb(rbList);
            ads_ssfree(ssGet);
            return FALSE;
        }
    }
    ads_ssfree(ssGet);
    return TRUE;
}


//-- by iknow... 2007.4.4 --// CommonArx.lib 사용..
//struct resbuf *lastrb(struct resbuf *rb)
//{
//    while (rb->rbnext != NULL)
//        rb = rb->rbnext;
//    return rb;
//}
