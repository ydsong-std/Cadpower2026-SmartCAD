/////////////////////////////////////////////////////////////////////
// New CADPower 9.0
/////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <math.h>

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadStdafx.h" // added by lado
//#include "CpMacro.h"
//#include "common.h"
//#include "Cvar.h"       
//#include "rxLib.h"


#include "StairCFG.h"
/*----- Header file define -----*/
//#include "header.h"

//#include "80.h"
#include "std.h"

extern CStairCFG* m_pStairCFG;
extern int autoscale_xdata(TCHAR *asc_str);			//added by iknow... 2003/01/07         

//////////////////////////////////////////////////////////////////
// TextStyle & TextHeight가 적용이 되지 않는 형태 수정
// 1999/09/02 안창근
TCHAR _stdTextStyle[255];       
int _stdTextHeight;
//////////////////////////////////////////////////////////////////
// #include "hcom.h"


// 정점의 개수가 가변적인 PLINE 작성(2015-06-16, gs)
//--------------------------------------------------------------------
void makePLine(const AcGePoint3dArray& points, bool close=false)
{
   struct resbuf* rb = NULL;
   struct resbuf* tmp;
   struct resbuf* lastInList;
   lastInList = acutBuildList(RTSTR,_T("_.pline"),0);
   rb = lastInList;
   for(int i= 0;i<points.length();i++)
   {   
       tmp = acutNewRb(RTPOINT);
	   tmp->resval.rpoint[0]=points[i].x;
	   tmp->resval.rpoint[1]=points[i].y;
	   tmp->resval.rpoint[2]=0;
       tmp->rbnext = NULL;
       lastInList->rbnext = tmp;
       lastInList = tmp;
   }
   if(close) tmp = acutBuildList(RTSTR,_T("c"),0); // 닫힌PLINE으로 종료
   else tmp = acutBuildList(RTSTR,_T(""),0); // 종료
   lastInList->rbnext = tmp;
   lastInList = tmp;
   if( acedCmdS(rb)  != RTNORM ) ads_printf(_T("makePLine()함수에서 오류!")); 
}



/*--- Stair Main Draw --------------------------------------------------------*/
void st_main_draw()
{
	/////////////////////////////////////////////////////////////////////
	// Setting dialog value.
	/////////////////////////////////////////////////////////////////////

	// Detail Plan/Simple Plan/Elevation/Section
	st_Type = m_pStairCFG->getStairCategory();

	// Stair Type
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:		
		st_Sld1 = m_pStairCFG->getStairType();
		break;
	case CStairCFG::Simple:
		st_Sld2 = m_pStairCFG->getStairType();
		break;
	case CStairCFG::Elevation:
		st_Sld3 = m_pStairCFG->getStairType();
		break;
	case CStairCFG::Section:
		st_Sld4 = m_pStairCFG->getStairType();
		break;
	}

	// UP / DN
	dn_up = m_pStairCFG->getDirection();

	// Landing Type
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
	case CStairCFG::Simple:
		st_Land_Type1 = m_pStairCFG->getLandingType();
		break;
	case CStairCFG::Elevation:
		st_Land_Type2 = m_pStairCFG->getLandingType();
		break;
	case CStairCFG::Section:
		st_Land_Type3 = m_pStairCFG->getLandingType();
		break;
	}

	// HandRail
	st_Hand_Rail = (int)m_pStairCFG->getHandRail();
	st_HandRail_Type = m_pStairCFG->getHandRailType();

	// NonSlip
	st_Non_Slip = (int)m_pStairCFG->getNonSlip();
	st_NonSlip_Type = m_pStairCFG->getNonSlipType();

	// Stair Layer/Color
	_stprintf(st_Layer, _T("%s"), (LPCTSTR)m_pStairCFG->getStairLayer());           
	st_Color = (int)m_pStairCFG->getStairColor();
	// Symbol Layer/Color
	_stprintf(st_symLayer, _T("%s"), (LPCTSTR)m_pStairCFG->getSymbolLayer());  
	st_symColor = (int)m_pStairCFG->getSymbolColor();
	// Text Layer/Color
	_stprintf(st_txtLayer, _T("%s"), (LPCTSTR)m_pStairCFG->getTextLayer()); 
	st_txtColor = (int)m_pStairCFG->getTextColor();

	_stprintf(_stdTextStyle, _T("%s"), m_pStairCFG->getTextStyle()); 
	_stdTextHeight = m_pStairCFG->getTextHeight();

	// Landing Width
	st_Land_W = (ads_real)m_pStairCFG->getLandingWidth();

	// Tread Width
	st_Tread_W = (ads_real)m_pStairCFG->getTreadWidth();

	// Tread Number
	st_Tread_N = m_pStairCFG->getTreadNumber();

	// Slab Thick
	st_Slab_T = (ads_real)m_pStairCFG->getSlabThick();

	// Finish Thk1
	st_Fin_T = (ads_real)m_pStairCFG->getFinishThk1();

	// Finish Thk2
	st_Fin_T1 = (ads_real)m_pStairCFG->getFinishThk2();

	// Gap Width / Tread Gap
	st_Gap_W = (ads_real)m_pStairCFG->getGapWidth();
	st_Tread_G = (ads_real)m_pStairCFG->getTreadGap();

	/////////////////////////////////////////////////////////////////////

	st_CS = cu_ltscl.resval.rreal;
	switch(st_Type) {
    case 1:
    case 2: 
		st_plan_draw(); 
		break;
    case 3:
    case 4: 
		st_elev_draw(); 
		break;
	}
}

/*--- Stair Plan Draw --------------------------------------------------------*/
void st_plan_draw()
{
  ads_point pt1, pt2, pt3;  //, tpt, ipt; ----- R14 BY HAN
  ads_real dang;
  int type;

  Make_Clayer(st_Layer);
//  ads_command(RTSTR, "orthomode", RTSTR, "1", 0);
	set_var_int(_T("orthomode"), 1);  
  // ads_command(RTSTR, "osnap", RTSTR, "int", 0);
  set_var_int(_T("OSMODE"),33);  
  //_MSGTable(858);
  //ads_prompt(MsgBUF);/*"\n> Pick first corner of stairway [1.P] <*INT*> : "*/
  //if (ads_getpoint(NULL, NULL, pt1) != RTNORM) return;
  if (GetPoint(NULL, _T("\n시작점: "), pt1) != RTNORM) return;  
  ads_command(RTSTR, _T("osnap"), RTSTR, _T("per"), 0);  
  
  //_MSGTable(859);
  //ads_prompt(MsgBUF);/*"\n>> Pick opposite of stair wall [2.P] <*PER*> : "*/
  //if (ads_getpoint(pt1, NULL, pt2) != RTNORM) return;
  if (GetPoint(pt1, _T("\n다음점: "), pt2) != RTNORM) return;  
  
  ads_command(RTSTR, _T("osnap"), RTSTR, _T("nea"), 0);  
  //_MSGTable(860);
  //ads_prompt(MsgBUF);/*"\n>> Direction of the stairs [3.P] <*NEA*> : "*/
  //if (ads_getpoint(pt2, NULL, pt3) != RTNORM) return;
  if (GetPoint(pt2, _T("\n방향: "), pt3) != RTNORM) return;  
  // ads_command(RTSTR, "osnap", RTSTR, "none", 0);
  set_var_int(_T("OSMODE"),0);  

  /*---- R14 BY HAN
  ads_polar(pt3, ads_angle(pt1, pt2)+DTR(90), 1000, tpt);
  ads_inters(pt3, tpt, pt1, pt2, 0, ipt);
  ads_polar(pt2, ads_angle(ipt, pt3), 1000, pt3);
  ----*/

  //if (check_angle(pt1, pt2, pt3) == 0)
  //{
  //  Cpoint(tpt, pt1);
  //  Cpoint(pt1, pt2);
  //  Cpoint(pt2, tpt);
  //  ads_polar(pt3, ads_angle(pt1,pt2), ads_distance(pt1,pt2), pt3);
  //}
  dang = ads_angle(pt2, pt3);
  switch(st_Type)
  {
    case 1: type = st_Sld1; break;
    case 2: type = st_Sld2; break;
    default: return;
  }
  switch(type)
  {
    case 1:
    case 2:
    case 3: st_plan_draw1(pt1, pt2, dang); break;
    case 4:
    case 5:
    case 6: st_plan_draw2(pt1, pt2, dang); break;
  }
}

void st_plan_draw1(ads_point pt1, ads_point pt2, ads_real dang)
{
  ads_real ang, add, dist, distm;
  ads_point spt1, spt2, spt3, spt4, spt5, spt6,
            tpt1, tpt2, cpt1, cpt2, ipt,
            mpt1, mpt2, npt1, npt2;
  int i, type, flag1 = 0, flag2 = 0;
  TCHAR DNUP[10]=_T("\0"); 
  int angdir;

  if(dn_up) {
  	_tcscpy(DNUP, _T("UP")); 
    //angdir=-1;
	angdir = 0; // modified by lado - 2002/03/31
    }
  else	{
  	_tcscpy(DNUP, _T("DN")); 
    angdir=1;
    }

  dist = ads_distance(pt1, pt2);
  ang = ads_angle(pt1, pt2);
  add = DTR(180);
  ads_polar(pt1, dang, st_Land_W, tpt1);
  ads_polar(tpt1, ang, dist, tpt2);
  distm = st_Tread_W*(st_Tread_N-1);

  switch(st_Type)
  {
    case 1: type = st_Sld1; break;
    case 2: type = st_Sld2; break;
  }
  ads_polar(tpt1, ang, dist/2, mpt1);
  ads_polar(mpt1, dang, distm, mpt2);
  switch(st_Tread_N%2)
  {
    case 0: ads_polar(mpt1, dang, distm/2, npt1); break;
    case 1: ads_polar(mpt1, dang, distm/2+st_CS, npt1); break;
  }
  ads_polar(npt1, dang, st_CS*2, npt2);
  ads_polar(mpt1, dang+add, st_CS*5, cpt1);
  AcCmColor CMC;
  
  switch(type)
  {
    case 1:
        Make_Clayer(st_symLayer);//setlayer("C20");

        com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
        ads_command(RTSTR,_T("circle"), RTPOINT,mpt1, RTSTR_R,s4,  0); 
		ads_command(RTSTR,_T("line"),   RTPOINT,mpt1, RTPOINT,mpt2, RTSTR,_T(""),0); 
		st_arrow_draw(mpt2,dang);
		
		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
		set_var_char(_T("TEXTSTYLE"), _stdTextStyle); 
        ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("m"),  RTPOINT,cpt1, 
                    RTSTR_R,s5,     RTSTR,_T("0"), RTSTR,DNUP, 0); 
		com_rtsend();
		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);

		break;
    case 2:
        Make_Clayer(st_symLayer);//setlayer("C20");

        com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
        ads_command(RTSTR,_T("circle"), RTPOINT,mpt1, RTSTR_R,s4, 0); 
        ads_command(RTSTR,_T("line"),   RTPOINT,mpt1, RTPOINT,npt1, RTSTR,_T(""),0); 
        st_arrow_draw(npt1,dang);

		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
		set_var_char(_T("TEXTSTYLE"), _stdTextStyle); 
        ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("m"), RTPOINT,cpt1, 
                    RTSTR_R,s5,     RTSTR,_T("0"), RTSTR,_T("DN"), 0); 
		com_rtsend();

		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);
        st_Ndraw(npt1, ang, dang, dist);
        Make_Clayer(st_symLayer);//setlayer("C20");
        ads_polar(mpt2, dang, st_CS*5, cpt2);

        com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
        ads_command(RTSTR,_T("circle"),RTPOINT,mpt2,RTSTR_R,s4,0); 
        ads_command(RTSTR,_T("line"),  RTPOINT,mpt2,RTPOINT,npt2,RTSTR,_T(""),0); 
        st_arrow_draw(npt2,dang+add);
		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
        ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("m"),RTPOINT,cpt2, 
                    RTSTR_R,s5,     RTSTR,_T("0"), RTSTR,_T("UP"),0); 
		com_rtsend();

		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);
		st_Ndraw(npt2, ang+add, dang+add, dist);
        break;
    case 3:
        Make_Clayer(st_symLayer);//setlayer("C20");

		com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
        ads_command(RTSTR,_T("circle"), RTPOINT,mpt1,  RTSTR_R,s4,  0); 
		ads_command(RTSTR,_T("line"),   RTPOINT,mpt1,  RTPOINT,npt1,  RTSTR,_T(""),0); 
        st_arrow_draw(npt1,dang);
		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
		set_var_char(_T("TEXTSTYLE"), _stdTextStyle); 
        ads_command(RTSTR,_T("text"),  RTSTR,_T("j"),  RTSTR,_T("m"),  RTPOINT,cpt1, 
                    RTSTR_R,s5,      RTSTR,_T("0"),  RTSTR,DNUP,  0);
		com_rtsend();

		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);
        st_Ndraw(npt1, ang, dang, dist);
        break;
  }

  Make_Clayer(st_Layer);
  for(i=0; i<st_Tread_N; i++)
  {
    switch(type)
    {
      case 1:
      case 2:
          ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                      RTPOINT,tpt2,RTSTR,_T(""),0); 
          break;
      case 3:
          switch(flag1)
          {
            case 0:
                if (ads_inters(st_Ipt1,st_Ipt4,tpt1,tpt2,1,ipt) == RTNORM)
                {
                  ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                              RTPOINT,ipt,RTSTR,_T(""),0); 
                  flag1 = 1;
                }
                else
                {
					if(RTD(dang) == 0)	{if(st_Ipt4[0] < tpt2[0]){flag1 = 1; break;}}//i = st_Tread_N;
					if(RTD(dang) == 90)	{if(st_Ipt4[1] < tpt2[1]){flag1 = 1; break;}}//i = st_Tread_N;
					if(RTD(dang) == 180){if(st_Ipt4[0] > tpt2[0]){flag1 = 1; break;}}//i = st_Tread_N;
					if(RTD(dang) == 270){if(st_Ipt4[1] > tpt2[1]){flag1 = 1; break;}}//i = st_Tread_N;
					ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                              RTPOINT,tpt2,RTSTR,_T(""),0); 
                }
				break;
            case 1:
                if (ads_inters(st_Ipt1,st_Ipt4,tpt1,tpt2,1,ipt) == RTNORM)
                  ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                              RTPOINT,ipt,RTSTR,_T(""),0); 
                else
                {
                  flag1 = 2; break;
                }
            case 2: break;
          }
          
		  break;
    } // end switch 

    if (st_Non_Slip == 1){
      if (type==2) angdir=1;
      ads_polar(tpt1, ang, 100, spt1);
      //ads_polar(spt1, angdir*(dang+add), 30, spt2);
	  ads_polar(spt1, dang+angdir*add, 30, spt2); // modified by lado - 2002/03/31
      ads_polar(tpt2, ang+add, 100, spt4);
      //ads_polar(spt4, angdir*(dang+add), 30, spt3);
	  ads_polar(spt4, dang+angdir*add, 30, spt3); // modified by lado - 2002/03/31
      //ads_polar(spt2, dang, 15, spt5);
	  ads_polar(spt1, dang+angdir*add, 15, spt5); // modified by lado - 2002/03/31
      //ads_polar(spt3, dang, 15, spt6);
	  ads_polar(spt4, dang+angdir*add, 15, spt6); // modified by lado - 2002/03/31

      switch(type)
      {
        case 1:
        case 2:
            switch(st_NonSlip_Type)
            {
              case 1: ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                  RTPOINT,spt3,RTPOINT,spt4,RTSTR,_T(""),0); 
                      autoscale_xdata(_T("ASC_NSLIP")); 
                      break;
              case 2: ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                  RTPOINT,spt3,RTPOINT,spt4,RTSTR,_T(""),0); 
                      autoscale_xdata(_T("ASC_NSLIP")); 
                      ads_command(RTSTR,_T("pline"),RTPOINT,spt5,RTPOINT,spt6, 
                                  RTSTR,_T(""),0); 
                      autoscale_xdata(_T("ASC_NSLIP")); 
                      break;
            }
            break;
        case 3:
            ads_polar(tpt1, ang, 100, spt1);
            //ads_polar(spt1, angdir*(dang+add), 30, spt2);
			ads_polar(spt1, dang+angdir*add, 30, spt2); // modified by lado - 2002/03/31
            ads_polar(tpt2, ang+add, 100, spt4);
            //ads_polar(spt4, angdir*(dang+add), 30, spt3);
			ads_polar(spt4, dang+angdir*add, 30, spt3); // modified by lado - 2002/03/31
            //ads_polar(spt2, dang, 15, spt5);
			ads_polar(spt1, dang+angdir*add, 15, spt5); // modified by lado - 2002/03/31
            //ads_polar(spt3, angdir*(dang+add), 15, spt6);
			ads_polar(spt4, dang+angdir*add, 15, spt6); // modified by lado - 2002/03/31
            switch(flag2)
            {
              case 0:
                  if (ads_inters(st_Ipt1,st_Ipt4,spt2,spt3,1,ipt) == RTNORM)
                  {
                    ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                RTPOINT,ipt,RTSTR,_T(""),0); 
                    autoscale_xdata(_T("ASC_NSLIP")); 
                    flag2 = 1;
                  }
                  else
                  {
                      if(flag1 == 1)	{	flag2 = 1;	break;	}
					  if(i >= st_Tread_N/2)	{	i = st_Tread_N;	}
					  ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                RTPOINT,spt3,RTPOINT,spt4,RTSTR,_T(""),0); 
                    autoscale_xdata(_T("ASC_NSLIP")); 
                  }
                  break;
              case 1:
                  if (ads_inters(st_Ipt1,st_Ipt4,spt2,spt3,1,ipt) == RTNORM)
                  {
                    ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                RTPOINT,ipt,RTSTR,_T(""),0); 
                    autoscale_xdata(_T("ASC_NSLIP")); 
                  }
                  else return;
                  break;
            }
            break;
      }
    }
    ads_polar(tpt1, dang, st_Tread_W, tpt1);
    ads_polar(tpt2, dang, st_Tread_W, tpt2);
  }
}

void st_plan_draw2(ads_point pt1,ads_point pt2,ads_real dang)
{
  ads_point tpt1, tpt2, tpt3, tpt4, mpt1, mpt2, mpt3, mpt4,
            spt1, spt2, spt3, spt4, spt5, spt6,
            npt1, npt2, cpt1, cpt2, ipt;
  ads_real add, ang, dist, ddist;
  int i, type, flag1 = 0, flag2 = 0, flag3 = 0;
  TCHAR DNUP[10]=_T("\0"); 
  int angdir;

  add = DTR(180);
  dist = ads_distance(pt1, pt2);
  ddist = (st_Tread_N-1)*st_Tread_W;
  ang = ads_angle(pt1, pt2);
  ads_polar(pt1, dang, st_Land_W, tpt1);
  ads_polar(tpt1, ang, (dist-st_Gap_W-100)/2, tpt2);
  ads_polar(tpt2, ang, 50, tpt3);
  ads_polar(tpt3, ang, 50, tpt4);
  ads_polar(tpt1, ang, (dist-st_Gap_W-100)/4, mpt2);
  ads_polar(mpt2, dang+add, st_Land_W/2, mpt2);
  ads_polar(mpt2, dang, ddist+st_Land_W/2, mpt1);
  ads_polar(mpt2, ang, dist-(dist-st_Gap_W-100)/2, mpt3);
  ads_polar(mpt1, ang, dist-(dist-st_Gap_W-100)/2, mpt4);
  switch(st_Tread_N%2)
  {
    case 0: ads_polar(mpt3, dang, ddist/2+st_Tread_W, npt1); break;
    case 1: ads_polar(mpt3, dang, ddist/2+st_Tread_W+st_CS, npt1); break;
  }
  ads_polar(npt1, dang, st_CS*2, npt2);
  ads_polar(mpt1, dang, st_CS*5, cpt1);
  ads_polar(mpt4, dang, st_CS*5, cpt2);
  if (st_Hand_Rail == 1) st_handr_draw(tpt1, ang, dang, dist);
  switch(st_Type)
  {
    case 1: type = st_Sld1; break;
    case 2: type = st_Sld2; break;
  }

  if (dn_up) {
  	  _tcscpy(DNUP, _T("UP")); 
      angdir=+1;
      }
  else	{
  	  _tcscpy(DNUP, _T("DN")); 
      //angdir=-1;
	  angdir = 0; // modified by lado
      }
  if (type==5) 
	  //angdir = -1;
	  angdir = 0; // modified by lado

  AcCmColor CMC;
  switch(type)
  {
    case 4:
        Make_Clayer(st_symLayer);//setlayer("C20");

		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
		com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
        ads_command(RTSTR,_T("circle"), RTPOINT,mpt1, RTSTR_R,s4,0); 
        ads_command(RTSTR,_T("pline"),  RTPOINT,mpt1, RTPOINT,mpt2, 
                    RTPOINT,mpt3,RTPOINT,mpt4,RTSTR,_T(""),0);
        st_arrow_draw(mpt4,dang);
		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
		set_var_char(_T("TEXTSTYLE"), _stdTextStyle);
        ads_command(RTSTR,_T("text"), RTSTR,_T("j"), RTSTR,_T("m"),RTPOINT,cpt1,
                    RTSTR_R,s5,     RTSTR,_T("0"), RTSTR,DNUP,0);
		com_rtsend();
		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);

        break;
    case 5:
        Make_Clayer(st_symLayer);//setlayer("C20");

		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
		com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
        ads_command(RTSTR,_T("circle"), RTPOINT,mpt1,RTSTR_R,s4,0); 
        ads_command(RTSTR,_T("pline"),  RTPOINT,mpt1,RTPOINT,mpt2, 
                    RTPOINT,mpt3,   RTPOINT,npt1,RTSTR,_T(""),0); 
        st_arrow_draw(npt1,dang);
		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
		set_var_char(_T("TEXTSTYLE"), _stdTextStyle); 
        ads_command(RTSTR,_T("text"), RTSTR,_T("j"),RTSTR,_T("m"),RTPOINT,cpt1, 
                    RTSTR_R,s5,    RTSTR,_T("0"),RTSTR,_T("DN"),0); 
		com_rtsend();

		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);
        st_Ndraw(npt1, ang, dang, (dist-st_Gap_W-200)/2);

		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
		com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
        ads_command(RTSTR,_T("circle"),RTPOINT,mpt4,RTSTR_R, s4,0); 
        ads_command(RTSTR,_T("line"),RTPOINT,mpt4,RTPOINT,npt2,RTSTR,_T(""),0); 
        st_arrow_draw(npt2,dang+add);
		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
        ads_command(RTSTR,_T("text"),RTSTR,_T("j"),RTSTR,_T("m"),RTPOINT,cpt2, 
                    RTSTR_R,s5, RTSTR,_T("0"),RTSTR,_T("UP"),0); 
		com_rtsend();
		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);

        break;
    case 6:
        Make_Clayer(st_symLayer);//setlayer("C20");

		com_rtstart(0, 0, 0, st_CS, st_CS*_stdTextHeight, 0);
		CMC.setColorIndex(st_symColor);
		acdbCurDwg()->setCecolor(CMC);
        ads_command(RTSTR,_T("circle"), RTPOINT,mpt1, RTSTR_R,s4, 0); 
        ads_command(RTSTR,_T("pline"),  RTPOINT,mpt1, RTPOINT,mpt2, 
                    RTPOINT,mpt3,   RTPOINT,npt1, RTSTR,_T(""),0); 
        st_arrow_draw(npt1,dang);
		CMC.setColorIndex(st_txtColor);
		acdbCurDwg()->setCecolor(CMC);
		set_var_char(_T("TEXTSTYLE"), _stdTextStyle); 
        ads_command(RTSTR,_T("text"), RTSTR,_T("j"),RTSTR,_T("m"),RTPOINT,cpt1, 
                    RTSTR_R,s5,     RTSTR,_T("0"),RTSTR,DNUP,0); 
		com_rtsend();

		CMC.setColorIndex(st_Color);
		acdbCurDwg()->setCecolor(CMC);
        st_Ndraw(npt1, ang, dang, (dist-st_Gap_W-200)/2);
        break;
  }
  Make_Clayer(st_Layer);
  for(i=0; i<st_Tread_N; i++)
  { 
    ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                RTPOINT,tpt2,RTSTR,_T(""),0); 
    ads_command(RTSTR,_T("line"),RTPOINT,tpt3, 
                RTPOINT,tpt4,RTSTR,_T(""),0); 
    switch(st_Non_Slip)
    {
      case 0: break;
      case 1:
        if(type == 6)
        {
          ads_polar(tpt1, ang, 100, spt1);
          //ads_polar(spt1, angdir*(dang+add), 30, spt2);
		  ads_polar(spt1, dang+angdir*add, 30, spt2); // modified by lado - 2002/03/31
          ads_polar(tpt2, ang+add, 100, spt4);
          //ads_polar(spt4, angdir*(dang+add), 30, spt3);
		  ads_polar(spt4, dang+angdir*add, 30, spt3); // modified by lado - 2002/03/31
          //ads_polar(spt2, dang, 15, spt5);
		  ads_polar(spt1, dang+angdir*add, 15, spt5); // modified by lado - 2002/03/31
          //ads_polar(spt3, dang, 15, spt6);
		  ads_polar(spt4, dang+angdir*add, 15, spt6); // modified by lado - 2002/03/31
        }
        else
        {
          ads_polar(tpt1, ang, 100, spt1);
          //ads_polar(spt1, angdir*(dang+add), 30, spt2);
		  ads_polar(spt1, dang+angdir*add, 30, spt2); // modified by lado - 2002/03/31
          ads_polar(tpt2, ang+add, 100, spt4);
          //ads_polar(spt4, angdir*(dang+add), 30, spt3);
		  ads_polar(spt4, dang+angdir*add, 30, spt3); // modified by lado - 2002/03/31
          //ads_polar(spt2, dang, 15, spt5);
		  ads_polar(spt1, dang+angdir*add, 15, spt5); // modified by lado - 2002/03/31
          //ads_polar(spt3, dang, 15, spt6);
		  ads_polar(spt4, dang+angdir*add, 15, spt6); // modified by lado - 2002/03/31
        }
          ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                      RTPOINT,spt3,RTPOINT,spt4,RTSTR,_T(""),0); 
          autoscale_xdata(_T("ASC_NSLIP")); 
          switch(st_NonSlip_Type)
          {
            case 1: break;
            case 2:
                //ads_polar(spt2, angdir*(dang+add), 15, spt5); // blocked by lado - 2002/03/31
                //ads_polar(spt3, angdir*(dang+add), 15, spt6); // blocked by lado - 2002/03/31
                ads_command(RTSTR,_T("line"),RTPOINT,spt5,RTPOINT,spt6,RTSTR,_T(""),0);  
                autoscale_xdata(_T("ASC_NSLIP"));  
                break;
          }
          break;
    }
    ads_polar(tpt1, dang, st_Tread_W, tpt1);
    ads_polar(tpt2, dang, st_Tread_W, tpt2);
    ads_polar(tpt2, ang, 50, tpt3);
    ads_polar(tpt3, ang, 50, tpt4);
  }

  ads_polar(pt2, dang, st_Land_W, tpt4);
  ads_polar(tpt4, ang+add, (dist-st_Gap_W-100)/2, tpt3);
  ads_polar(tpt3, ang+add, 50, tpt2);
  ads_polar(tpt2, ang+add, 50, tpt1);
  for(i=0; i<st_Tread_N; i++)
  {
    switch(type)
    {
      case 4:
      case 5:
          ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                      RTPOINT,tpt2,RTSTR,_T(""),0); 
          ads_command(RTSTR,_T("line"),RTPOINT,tpt3,
                      RTPOINT,tpt4,RTSTR,_T(""),0); 
          switch(st_Non_Slip)
          {
            case 0: break;
            case 1:
                ads_polar(tpt3, ang, 100, spt1);
                //ads_polar(spt1, -angdir*(dang+add), 30, spt2);
				ads_polar(spt1, dang+(angdir-1)*add, 30, spt2); // modified by lado - 2002/03/31
                ads_polar(tpt4, ang+add, 100, spt4);
                //ads_polar(spt4, -angdir*(dang+add), 30, spt3);
				ads_polar(spt4, dang+(angdir-1)*add, 30, spt3); // modified by lado - 2002/03/31
                //ads_polar(spt2, dang, 15, spt5);
				ads_polar(spt1, dang+(angdir-1)*add, 15, spt5); // modified by lado - 2002/03/31
                //ads_polar(spt3, dang, 15, spt6);
				ads_polar(spt4, dang+(angdir-1)*add, 15, spt6); // modified by lado - 2002/03/31
                ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                            RTPOINT,spt3,RTPOINT,spt4,RTSTR,_T(""),0); 
                autoscale_xdata(_T("ASC_NSLIP")); 
                switch(st_NonSlip_Type)
                {
                  case 1: break;
                  case 2:
                      ads_command(RTSTR,_T("line"),RTPOINT,spt5, 
                                  RTPOINT,spt6,RTSTR,_T(""),0); 
                      autoscale_xdata(_T("ASC_NSLIP")); 
                      break;
                }
                break;
          }
          break;
      case 6:
          switch(flag1)
          {
            case 0:
                if (ads_inters(st_Ipt1,st_Ipt4,tpt3,tpt4,1,ipt) == RTNORM)
                {
                  ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                              RTPOINT,tpt2,RTSTR,_T(""),0); 
                  ads_command(RTSTR,_T("line"),RTPOINT,tpt3, 
                              RTPOINT,ipt,RTSTR,_T(""),0);
                  flag1 = 1;
                }
                else
                {
					if(RTD(dang) == 0)	{if(st_Ipt4[0] < tpt2[0]){flag1 = 1; break;}}//i = st_Tread_N;
					if(RTD(dang) == 90)	{if(st_Ipt4[1] < tpt2[1]){flag1 = 1; break;}}//i = st_Tread_N;
					if(RTD(dang) == 180){if(st_Ipt4[0] > tpt2[0]){flag1 = 1; break;}}//i = st_Tread_N;
					if(RTD(dang) == 270){if(st_Ipt4[1] > tpt2[1]){flag1 = 1; break;}}//i = st_Tread_N;
					if(i >= st_Tread_N/2)	{	i = st_Tread_N;	}
					ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
					          RTPOINT,tpt2,RTSTR,_T(""),0); 
					ads_command(RTSTR,_T("line"),RTPOINT,tpt3, 
                              RTPOINT,tpt4,RTSTR,_T(""),0); 
                }
				break;
            case 1:
                if (ads_inters(st_Ipt1,st_Ipt4,tpt3,tpt4,1,ipt) == RTNORM)
                {
                  ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                              RTPOINT,tpt2,RTSTR,_T(""),0); 
                  ads_command(RTSTR,_T("line"),RTPOINT,tpt3, 
                              RTPOINT,ipt,RTSTR,_T(""),0); 
                }
                else flag1 = 2;
                break;
            case 2: break;
          }
          switch(st_Non_Slip)
          {
            case 0: break;
            case 1:
                ads_polar(tpt3, ang, 100, spt1);
                //ads_polar(spt1, -angdir*(dang+add), 30, spt2);
				ads_polar(spt1, dang+(angdir-1)*add, 30, spt2); // modified by lado - 2002/03/31
                ads_polar(tpt4, ang+add, 100, spt4);
                //ads_polar(spt4, -angdir*(dang+add), 30, spt3);
				ads_polar(spt4, dang+(angdir-1)*add, 30, spt3); // modified by lado - 2002/03/31
                //ads_polar(spt2, -angdir*(dang+add), 15, spt5);
				ads_polar(spt1, dang+(angdir-1)*add, 15, spt5); // modified by lado - 2002/03/31
                //ads_polar(spt3, -angdir*(dang+add), 15, spt6);
				ads_polar(spt4, dang+(angdir-1)*add, 15, spt6); // modified by lado - 2002/03/31
                switch(flag2)
                {
                  case 0:
                      if (ads_inters(st_Ipt1,st_Ipt4,spt2,spt3,1,ipt) == RTNORM)
                      {
                        ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                    RTPOINT,ipt,RTSTR,_T(""),0); 
                        autoscale_xdata(_T("ASC_NSLIP")); 
                        flag2 = 1;
                      }
                      else
                      {
                        if(flag1 == 1)	{	flag2 = 1;	break;	}
						if(i >= st_Tread_N/2)	{	i = st_Tread_N;	}
						ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                    RTPOINT,spt3,RTPOINT,spt4,RTSTR,_T(""),0); 
                        autoscale_xdata(_T("ASC_NSLIP")); 
                      }
                      break;
                  case 1:
                      if (ads_inters(st_Ipt1,st_Ipt4,spt2,spt3,1,ipt) == RTNORM)
                      {
                        ads_command(RTSTR,_T("pline"),RTPOINT,spt1,RTPOINT,spt2, 
                                    RTPOINT,ipt,RTSTR,_T(""),0); 
                        autoscale_xdata(_T("ASC_NSLIP")); 
                        flag2 = 1;
                      }
                      else flag2 = 2;
                      break;
                  case 2: break;
                }
                switch(st_NonSlip_Type)
                {
                  case 1: break;
                  case 2:
                      switch(flag3)
                      {
                        case 0:
                            if (ads_inters(st_Ipt1,st_Ipt4,spt5,spt6,1,ipt) == RTNORM)
                            {
                              ads_command(RTSTR,_T("line"),RTPOINT,spt5, 
                                          RTPOINT,ipt,RTSTR,_T(""),0); 
                              autoscale_xdata(_T("ASC_NSLIP")); 
                              flag3 = 1;
                            }
                            else
                            {
								if(flag1 == 1)	{	flag3 = 1;	break;	}
								if(i >= st_Tread_N/2)	{	i = st_Tread_N;	}
                              ads_command(RTSTR,_T("line"),RTPOINT,spt5, 
                                          RTPOINT,spt6,RTSTR,_T(""),0); 
                              autoscale_xdata(_T("ASC_NSLIP")); 
                            }
                            break;
                        case 1:
                            if (ads_inters(st_Ipt1,st_Ipt4,spt5,spt6,1,ipt) == RTNORM)
                            {
                              // Unicode: Leaving as char type
                              ads_command(RTSTR,_T("line"),RTPOINT,spt5, 
                                          RTPOINT,ipt,RTSTR,_T(""),0); 
                              autoscale_xdata(_T("ASC_NSLIP")); 
                            }
                            else flag3 = 2;
                            break;
                        case 2: break;
                      }
                      break;
                }
                break;
          }
    }
    ads_polar(tpt4, dang, st_Tread_W, tpt4);
    ads_polar(tpt3, dang, st_Tread_W, tpt3);
    ads_polar(tpt2, dang, st_Tread_W, tpt2);
    ads_polar(tpt1, dang, st_Tread_W, tpt1);
  }
}

void st_handr_draw(ads_point tpt1, ads_real ang, ads_real dang, ads_real dist)
{
  ads_point hpt1, hpt2, hpt3, hpt4, hpt5, hpt6,
            hpt7, hpt8, hpt9, hpt10, hpt11, hpt12,
            ipt1, ipt2, mpt, mpt0, pt1, pt2;
  ads_real add, dist1;

  Make_Clayer(st_Layer);
	AcCmColor CMC;
	CMC.setColorIndex(st_Color);
	acdbCurDwg()->setCecolor(CMC);
  add = DTR(180);
  dist1 = (st_Tread_N-1) * st_Tread_W;

  ads_polar(tpt1, ang, dist/2, mpt);
  ads_polar(tpt1, dang+add, st_Land_W, pt1);
  ads_polar(pt1, ang, dist, pt2);
  ads_polar(mpt, dang+add, st_Land_W, mpt0);
  ads_polar(tpt1, ang, (dist-st_Gap_W-100)/2, hpt1);
  ads_polar(hpt1, ang, 50, hpt2);
  ads_polar(hpt1, ang, st_Gap_W, hpt3);
  ads_polar(hpt2, dang+add, 100, hpt2);
  ads_polar(hpt2, ang, st_Gap_W, hpt5);
  ads_polar(hpt1, dang+add, 150, hpt1);
  ads_polar(hpt1, ang, st_Gap_W+100, hpt6);
  ads_polar(hpt3, ang+add, st_Gap_W-100, hpt4);
  ads_polar(hpt1, dang, dist1+300, hpt7);
  ads_polar(hpt2, dang, dist1+200, hpt8);
  ads_polar(hpt3, dang, dist1, hpt9);
  ads_polar(hpt4, dang, dist1, hpt10);
  ads_polar(hpt5, dang, dist1+200, hpt11);
  ads_polar(hpt6, dang, dist1+300, hpt12);

  switch(st_HandRail_Type)
  {
    case 1:
        ads_command(RTSTR,_T("pline"),RTPOINT,hpt1,RTPOINT,hpt6, 
                    RTPOINT,hpt12,RTPOINT,hpt7,RTSTR,_T("c"),0); 
        autoscale_xdata(_T("ASC_NSLIP")); 
        ads_command(RTSTR,_T("pline"),RTPOINT,hpt2,RTPOINT,hpt5, 
                    RTPOINT,hpt11,RTPOINT,hpt8,RTSTR,_T("c"),0); 
        ads_command(RTSTR,_T("pline"),RTPOINT,hpt3,RTPOINT,hpt4,RTPOINT,hpt10, 
                    RTPOINT,hpt9,RTSTR,_T("c"),0); 
        break;
    case 2:
        ads_polar(hpt1, dang, 100, hpt1);
        ads_polar(hpt7, dang+add, 100, hpt7);
        ads_polar(hpt6, dang, 100, hpt6);
        ads_polar(hpt12, dang+add, 100, hpt12);
        ads_polar(hpt2, dang, 50, hpt2);
        ads_polar(hpt8, dang+add, 50, hpt8);
        ads_polar(hpt5, dang, 50, hpt5);
        ads_polar(hpt11, dang+add, 50, hpt11);
        ads_command(RTSTR,_T("pline"),RTPOINT,hpt7,RTPOINT,hpt1, 
                    RTSTR,_T("a"),RTPOINT,hpt6,RTSTR,_T("l"),RTPOINT,hpt12, 
                    RTSTR,_T("a"),RTPOINT,hpt7,RTSTR,_T("l"),RTSTR,_T("c"),0); 
        autoscale_xdata(_T("ASC_NSLIP")); 
        ads_command(RTSTR,_T("pline"),RTPOINT,hpt8,RTPOINT,hpt2, 
                    RTSTR,_T("a"),RTPOINT,hpt5,RTSTR,_T("l"),RTPOINT,hpt11, 
                    RTSTR,_T("a"),RTPOINT,hpt8,RTSTR,_T("l"),RTSTR,_T("c"),0); 
        ads_command(RTSTR,_T("pline"),RTPOINT,hpt3,RTPOINT,hpt4,RTPOINT,hpt10, 
                    RTPOINT,hpt9,RTSTR,_T("c"),0); 
        break;
  }

  switch(st_Land_Type1)
  {
    case 1: break;
    case 2:
    case 3:
    case 4:
        if (st_Land_Type1 != 2)
        {
          switch(st_HandRail_Type)
          {
            case 1:
                if(ads_inters(mpt,pt1,hpt2,hpt5,1,ipt1) != RTNORM)
                    ads_inters(mpt,pt1,hpt2,hpt8,1,ipt1);
                if(ads_inters(mpt,pt1,hpt1,hpt6,1,ipt2) != RTNORM)
                    ads_inters(mpt,pt1,hpt1,hpt7,1,ipt2);
                ads_command(RTSTR,_T("line"),RTPOINT,mpt,RTPOINT,ipt1,RTSTR,_T(""),0);  
                ads_command(RTSTR,_T("line"),RTPOINT,ipt2,RTPOINT,pt1,RTSTR,_T(""),0); 
                if(ads_inters(mpt,pt2,hpt2,hpt5,1,ipt1) != RTNORM)
                    ads_inters(mpt,pt2,hpt5,hpt11,1,ipt1);
                if(ads_inters(mpt,pt2,hpt1,hpt6,1,ipt2) != RTNORM)
                    ads_inters(mpt,pt2,hpt6,hpt12,1,ipt2);
                ads_command(RTSTR,_T("line"),RTPOINT,mpt,RTPOINT,ipt1,RTSTR,_T(""),0); 
                ads_command(RTSTR,_T("line"),RTPOINT,ipt2,RTPOINT,pt2,RTSTR,_T(""),0); 
                break;
            case 2:
                ads_polar(mpt, ads_angle(mpt,pt1), st_Gap_W/2, ipt1);
                ads_polar(mpt, ads_angle(mpt,pt1), (st_Gap_W+100)/2, ipt2);
                ads_command(RTSTR,_T("line"),RTPOINT,mpt,RTPOINT,ipt1,RTSTR,_T(""),0); 
                ads_command(RTSTR,_T("line"),RTPOINT,ipt2,RTPOINT,pt1,RTSTR,_T(""),0); 
                ads_polar(mpt, ads_angle(mpt,pt2), st_Gap_W/2, ipt1);
                ads_polar(mpt, ads_angle(mpt,pt2), (st_Gap_W+100)/2, ipt2);
                ads_command(RTSTR,_T("line"),RTPOINT,mpt,RTPOINT,ipt1,RTSTR,_T(""),0); 
                ads_command(RTSTR,_T("line"),RTPOINT,ipt2,RTPOINT,pt2,RTSTR,_T(""),0); 
                break;
          }
        }
        if (st_Land_Type1 != 3)
        {
          switch(st_HandRail_Type)
          {
            case 1:
                ads_polar(mpt, dang+add, 50, ipt1);
                ads_polar(mpt, dang+add, 100, ipt2);
                ads_command(RTSTR,_T("line"),RTPOINT,mpt,RTPOINT,ipt1,RTSTR,_T(""),0); 
                ads_command(RTSTR,_T("line"),RTPOINT,ipt2,RTPOINT,mpt0,RTSTR,_T(""),0); 
                break;
            case 2:
                ads_polar(mpt, dang+add, st_Gap_W/2, ipt1);
                ads_polar(mpt, dang+add, (st_Gap_W+100)/2, ipt2);
                ads_command(RTSTR,_T("line"),RTPOINT,mpt,RTPOINT,ipt1,RTSTR,_T(""),0); 
                ads_command(RTSTR,_T("line"),RTPOINT,ipt2,RTPOINT,mpt0,RTSTR,_T(""),0); 
                break;
          }
        }
        break;
  }
}

void st_Ndraw(ads_point mpt3, ads_real pang, ads_real dang, ads_real dist)
{
  ads_point npt1, npt2, npt3, npt4;
  ads_point mpt, ipt1, ipt2, ipt3, ipt4;
  ads_real dist1;

  Make_Clayer(st_symLayer);//setlayer("C20");
  dist = dist + 50;
  ads_command(RTSTR,_T("plinewid"),RTSTR,_T("0"),0); 
  ads_polar(mpt3, pang, st_CS, npt1);
  ads_polar(npt1, dang, 2*st_CS, npt2);
  ads_polar(mpt3, pang+DTR(180), st_CS, npt3);
  ads_polar(npt3, dang, 2*st_CS, npt4);
  ads_polar(mpt3, dang, st_CS, mpt);

  ads_polar(mpt, pang, st_CS, ipt1);
  dist1 = st_CS * tan(DTR(20));
  ads_polar(ipt1, dang+DTR(180), dist1, ipt1);
  dist1 = dist/2 - st_CS;
  ads_polar(ipt1, pang, dist1, ipt2);
  dist1 = (dist/2 - st_CS) * tan(DTR(20));
  ads_polar(ipt2, dang+DTR(180), dist1, ipt2);

  ads_polar(mpt, pang+DTR(180), st_CS, ipt3);
  dist1 = st_CS * tan(DTR(20));
  ads_polar(ipt3, dang, dist1, ipt3);
  dist1 = dist/2 - st_CS;
  ads_polar(ipt3, pang+DTR(180), dist1, ipt4);
  dist1 = (dist/2 - st_CS) * tan(DTR(20));
  ads_polar(ipt4, dang, dist1, ipt4);

  ads_command(RTSTR,_T("pline"),RTPOINT,npt1,RTPOINT,npt2,RTPOINT,npt3, 
              RTPOINT,npt4,RTSTR,_T(""),0); 
//sline_draw(ipt4, ipt3); sline_draw(ipt1, ipt2);
  ads_command(RTSTR, _T("line"), RTPOINT, ipt4, RTPOINT, ipt3, RTSTR, _T(""), 0); 
  ads_command(RTSTR, _T("line"), RTPOINT, ipt1, RTPOINT, ipt2, RTSTR, _T(""), 0); 

  Cpoint(st_Ipt1, ipt4);
  Cpoint(st_Ipt4, ipt2);
}

void st_arrow_draw(ads_point mpt2, ads_real dang)
{
  ads_point spt1, spt2, spt3, spt4, spt5;

  Make_Clayer(st_symLayer);//setlayer("C20");
  ads_command(RTSTR,_T("plinewid"),RTSTR,_T("0"),0); 
  ads_polar(mpt2,dang+DTR(120),st_CS*3.46,spt1);
  ads_polar(spt1,dang+DTR(210),st_CS*0.86,spt2);
  ads_polar(spt2,dang+DTR(300),st_CS*2.97,spt3);
  ads_polar(spt3,dang+DTR(240),st_CS*2.97,spt4);
  ads_polar(spt4,dang+DTR(330),st_CS*0.86,spt5);
  ads_command(RTSTR,_T("pline"),RTPOINT,mpt2,RTPOINT,spt1,RTPOINT,spt2, 
              RTPOINT,spt3,RTPOINT,spt4,RTPOINT,spt5,RTSTR,_T("c"),0); 
  Make_Clayer(st_txtLayer);//setlayer("C17");
}
/**/
void st_elev_draw()
{
  int sld_type;

  switch(st_Type)
  {
    case 3: sld_type = st_Sld3; break;
    case 4: sld_type = st_Sld4; break;
  }
  switch(sld_type)
  {
    case 1:
    case 2: st_elev_draw1(sld_type); break;
    case 3: st_elev_draw2(sld_type); break;
    case 4: st_elev_draw3(sld_type); break;
  }
}

void st_elev_draw1(int sld_type)
{
  ads_point cpt1, cpt2, lpt, tpt;
  ads_real add, ang, disth, distv, hang;

  add = DTR(90);

  set_var_int(_T("OSMODE"),33); 
  // ads_command(RTSTR,"osnap",RTSTR,"int,end",0);
  
  //_MSGTable(419);ads_prompt(MsgBUF);/*"\n>> First corner <*END*> : "*/
  //if (ads_getpoint(NULL,NULL,cpt1) != RTNORM) return;
  if (GetPoint(NULL,_T("\n시작점: "),cpt1) != RTNORM) return;  
  
  //_MSGTable(668);ads_prompt(MsgBUF);/*"\n>> Second corner <*END*> : "*/
  //if (ads_getcorner(cpt1,NULL,cpt2) != RTNORM) return;
  if (GetCorner(cpt1,_T("\n다음점: "),cpt2) != RTNORM) return; 
  // ads_command(RTSTR,"osnap",RTSTR,"none",0);
  set_var_int(_T("OSMODE"),0); 

  //disth = (cpt2[0] - cpt1[0]) / (st_Tread_N - 1);
  // begin-lado
  if (st_Tread_N == 1) disth = cpt2[0] - cpt1[0];
  else disth = (cpt2[0] - cpt1[0]) / (st_Tread_N - 1);
  // end-lado - modified by lado
  if (disth < 0) disth = -disth;

  distv = (cpt2[1] - cpt1[1]) / st_Tread_N;
  if (distv < 0) distv = -distv;

  ads_polar(cpt2, 3*add, distv, tpt);
  ang = ads_angle(cpt1, tpt);

  if (ang < add) hang = 0;
  else hang = 2*add;

  if (sld_type == 2)
    st_elev_handr_draw1(lpt, cpt1, cpt2, hang, disth, distv);

  st_elev_tread_draw1(lpt, cpt1, add, distv, disth, hang);
}

void st_elev_draw2(int sld_type)
{
  ads_point cpt1, cpt2, lpt, tpt;
  ads_real add, ang, disth, distv, hang;

  add = DTR(90);

  // ads_command(RTSTR,"osnap",RTSTR,"int,end",0);
  set_var_int(_T("OSMODE"),33); 
  
  //_MSGTable(428); 
  //ads_prompt(MsgBUF);/*"\n>> First point <*END*> : "*/
  //if (ads_getpoint(NULL,NULL,cpt1) != RTNORM) return;
  if (GetPoint(NULL,_T("\n시작점: "),cpt1) != RTNORM) return;  
  
  //_MSGTable(676);
  //ads_prompt(MsgBUF);/*"\n>> Second point <*END*> : "*/
  //if (ads_getcorner(cpt1,NULL,cpt2) != RTNORM) return;
  if (GetCorner(cpt1,_T("\n두번째 점: "),cpt2) != RTNORM) return;  
  
  //_MSGTable(861);
  //ads_prompt(MsgBUF);/*"\n>> Third point <*INT,END*> : "*/
  //if (ads_getpoint(cpt2,NULL,lpt) != RTNORM) return;
  if (GetPoint(cpt2,_T("\n세번째 점: "),lpt) != RTNORM) return;  

  // ads_command(RTSTR,"osnap",RTSTR,"none",0);
  set_var_int(_T("OSMODE"),0); 

  //disth = (cpt2[0] - cpt1[0]) / (st_Tread_N - 1);
  // begin-lado
  if (st_Tread_N == 1) disth = cpt2[0] - cpt1[0];
  else disth = (cpt2[0] - cpt1[0]) / (st_Tread_N - 1);
  // end-lado - modified by lado
  if (disth < 0) disth = -disth;

  distv = (cpt2[1] - cpt1[1]) / st_Tread_N;
  if (distv < 0) distv = -distv;

  ads_polar(cpt2, 3*add, distv, tpt);
  ang = ads_angle(cpt1, tpt);

  if (ang < add) hang = 0;
  else hang = 2*add;

  st_elev_handr_draw1(lpt, cpt1, cpt2, hang, disth, distv);
  st_elev_tread_draw1(lpt, cpt1, add, distv, disth, hang);
  st_elev_slab_draw2(cpt1, cpt2, lpt, hang, disth, distv, sld_type);
}

void st_elev_draw3(int sld_type)
{
  ads_point cpt1, cpt2, lpt, tpt;
  ads_real add, ang, disth, distv, hang;


  add = DTR(90);

  ads_command(RTSTR,_T("osnap"),RTSTR,_T("int,end"),0); 
  
  //_MSGTable(428);
  //ads_prompt(MsgBUF);//"\n>> First point <*END*> : "
  //if (ads_getpoint(NULL,NULL,lpt) != RTNORM) return;
  if (GetPoint(NULL,_T("\n시작점: "),lpt) != RTNORM) return;  
  
  //_MSGTable(676);
  //ads_prompt(MsgBUF);//"\n>> Second point <*END*> : "
  //if (ads_getpoint(lpt,NULL,cpt1) != RTNORM) return;
  if (GetPoint(lpt,_T("\n두번째 점: "),cpt1) != RTNORM) return;  
  
  //_MSGTable(861);
  //ads_prompt(MsgBUF);//"\n>> Third point <*INT,END*> : "
  //if (ads_getcorner(cpt1,NULL,cpt2) != RTNORM) return;
  if (GetCorner(cpt1,_T("\n세번째 점: "),cpt2) != RTNORM) return;  

  ads_command(RTSTR,_T("osnap"),RTSTR,_T("none"),0);  

  //disth = (cpt2[0] - cpt1[0]) / (st_Tread_N - 1);
  // begin-lado
  if (st_Tread_N == 1) disth = cpt2[0] - cpt1[0];
  else disth = (cpt2[0] - cpt1[0]) / (st_Tread_N - 1);
  // end-lado - modified by lado
  if (disth < 0) disth = -disth;

  distv = (cpt2[1] - cpt1[1]) / st_Tread_N;
  if (distv < 0) distv = -distv;

  ads_polar(cpt2, 3*add, distv, tpt);
  ang = ads_angle(cpt1, tpt);

  if (ang < add) hang = 0;
  else hang = 2*add;

  st_elev_handr_draw1(lpt, cpt1, cpt2, hang, disth, distv);
  st_elev_tread_draw1(lpt, cpt1, add, distv, disth, hang);
  st_elev_slab_draw2(cpt1, cpt2, lpt, hang, disth, distv, sld_type);
}

void st_elev_tread_draw1(ads_point lpt, ads_point cpt1, ads_real add, ads_real distv, ads_real disth, ads_real hang)
{
	
  ads_point spt, ept, tpt1, tpt2, tpt3, tpt4,
            sp1, sp2, tpt;
  int i, type, sld_type;
  AcGePoint3dArray pts1;

  CString szTemp;
  AcCmColor CMC;

  switch(st_Type)
  {
    case 3: //setlayer("C15");
			Make_Clayer(st_Layer);
			CMC.setColorIndex(st_Color);
			acdbCurDwg()->setCecolor(CMC);
            type = st_Land_Type2;
            break;			
    case 4: setlayer(_T("C03")); 
            type = st_Land_Type3;
            break;
  }
  
  switch(st_Type)
  {
    case 3: sld_type = st_Sld3; 
		break;
    case 4: sld_type = st_Sld4; 
		break;
  }

  switch(type)
  {
    case 1:
    case 3: ads_polar(cpt1, add, distv, spt);
            ads_polar(spt, hang, disth, ept);
            break;
    case 2:
    case 4: ads_polar(cpt1, add, distv, spt);
            ads_polar(spt, hang+2*add, st_Tread_G, spt);
            ads_polar(spt, hang, disth+st_Tread_G, ept);
            break;
  }

  switch(st_Type)
  {
    case 3: 
    case 4:
		if (!((type == 1) || (type == 2))) 
			break;

		// Elevation Type4 실행
		// Section Type4 실행
        if (sld_type == 4)
        {
          Cpoint(sp1, lpt);
          Cpoint(sp2, cpt1);
		 
          //ads_command(RTSTR,_T("pline"),  RTPOINT,sp1, RTPOINT,sp2, RTPOINT,spt, RTPOINT,ept,0);
		  pts1.append(asPnt3d(sp1));
		  pts1.append(asPnt3d(sp2));
		  pts1.append(asPnt3d(spt));
		  pts1.append(asPnt3d(ept));		
        }
		// Elevation Type1 & Type2 & Type3 실행
		// Section Type1 & Type2 & Type3 실행
        else {
          //ads_command(RTSTR,_T("pline"), RTPOINT,cpt1, RTPOINT,spt, RTPOINT,ept,0);
		  pts1.append(asPnt3d(cpt1));
		  pts1.append(asPnt3d(spt));
		  pts1.append(asPnt3d(ept));		
		}
        for(i=1; i<st_Tread_N; i++)
        {
          switch(type)
          {
            case 1:
            case 3: ads_polar(ept, add, distv, spt);
                    ads_polar(spt, hang, disth, ept);
                    break;
            case 2:
            case 4: ads_polar(ept, add, distv, spt);
                    ads_polar(spt, hang+2*add, st_Tread_G, spt);
                    ads_polar(spt, hang, disth+st_Tread_G, ept);
                    break;
          }
          if (st_Tread_N-1 > i){
           
			  //ads_command(RTPOINT,spt,RTPOINT,ept,0);
			  pts1.append(asPnt3d(spt));
			  pts1.append(asPnt3d(ept));
		  }
        }
        if (sld_type == 3)
        {
          Cpoint(sp1, spt);
          Cpoint(sp2, lpt);
          //ads_command(RTPOINT,spt,RTPOINT,lpt,0);
		  pts1.append(asPnt3d(spt));
	      pts1.append(asPnt3d(lpt));
        }
        else{
          //ads_command(RTPOINT,spt,RTPOINT,ept,0);
		  pts1.append(asPnt3d(spt));
		  pts1.append(asPnt3d(ept));
		}
        //ads_command(RTSTR,_T(""),0); 
		makePLine(pts1);
		pts1.removeAll();
        break;
  }

  if ((sld_type == 1) || (sld_type == 2)) {
    st_elev_slab_draw1(cpt1, ept, hang, disth, distv);
  }

  // Elevation & Section type에서는 해당되는 경우 없음.
  switch(type) // Tread Type...
  {
    case 3: 
		    //setlayer("C15"); //Tread Type 3...
			Make_Clayer(st_Layer);
			CMC.setColorIndex(st_Color);
			acdbCurDwg()->setCecolor(CMC);
            ads_polar(cpt1, hang+2*add, st_Fin_T, tpt);
            ads_polar(tpt, add, st_Fin_T, tpt);
            ads_polar(tpt, hang+2*add, 20, tpt);
            ads_polar(tpt, add, st_Fin_T, tpt);
            ads_polar(tpt, add, distv-st_Fin_T, tpt1);
            ads_polar(tpt1, hang+2*add, 10, tpt2);
            ads_polar(tpt2, add, st_Fin_T, tpt3);
            if (st_Type == 4) //Section Stair Draw...
              ads_polar(tpt3, hang, disth+st_Fin_T, tpt4);
            else              //Elevation Satir Draw...
              ads_polar(tpt3, hang, disth+10, tpt4);

            if (sld_type == 4) //Stair Type...4
            {
              ads_polar(lpt, add, 60, sp1);
              ads_command(RTSTR,_T("line"),RTPOINT,sp1, 
                                       RTPOINT,tpt,
                                       RTSTR,_T(""),0); 
            }		

            for(i=1; i<st_Tread_N; i++)
            {
              ads_command(RTSTR,_T("line"),RTPOINT,tpt, 
                                       RTPOINT,tpt1,
                                       RTSTR,_T(""),0); 
              if (st_Type == 4)
                ads_polar(tpt1, hang, 20, tpt1);

              ads_command(RTSTR,_T("pline"),RTPOINT,tpt1, 
                                        RTPOINT,tpt2,
                                        RTPOINT,tpt3,
                                        RTPOINT,tpt4,
                                        RTSTR,_T(""),0); 
              
			  if (st_Type == 4)
                ads_polar(tpt4, hang+2*add, 20, tpt);
              else
                Cpoint(tpt, tpt4);

              ads_polar(tpt, add, distv-st_Fin_T, tpt1);
              ads_polar(tpt1, hang+2*add, 10, tpt2);
              ads_polar(tpt2, add, st_Fin_T, tpt3);

              if (st_Type == 4)
                ads_polar(tpt3, hang, disth+st_Fin_T, tpt4);
              else
                ads_polar(tpt3, hang, disth+10, tpt4);
            }			

            if (sld_type == 3)
            {
              ads_command(RTSTR,_T("line"),RTPOINT,tpt, 
                                       RTPOINT,tpt1,
                                       RTSTR,_T(""),0); 
              ads_polar(lpt, add, 60, sp2);
              if (st_Type == 4) ads_polar(tpt1,hang,20,tpt1);
              ads_command(RTSTR,_T("pline"),RTPOINT,tpt1, 
                                        RTPOINT,tpt2,
                                        RTPOINT,tpt3,
                                        RTPOINT,sp2,
                                        RTSTR,_T(""),0); 
            }
            else
            {
              ads_command(RTSTR,_T("line"),RTPOINT,tpt, 
                                       RTPOINT,tpt1,
                                       RTSTR,_T(""),0); 

              if (st_Type == 4) ads_polar(tpt1,hang,20,tpt1);

              ads_command(RTSTR,_T("pline"),RTPOINT,tpt1, 
                                        RTPOINT,tpt2,
                                        RTPOINT,tpt3,
                                        RTPOINT,tpt4,
                                        RTSTR,_T(""),0); 
            }
            break;
    case 4: 
		    switch(st_Type)
            {
              case 3:
                  //setlayer("C15");
				  Make_Clayer(st_Layer);
					CMC.setColorIndex(st_Color);
					acdbCurDwg()->setCecolor(CMC);
                  ads_polar(cpt1, hang+2*add, st_Tread_G, tpt);
                  ads_polar(tpt, add, st_Tread_G, tpt);
                  Cpoint(spt,tpt);
                  ads_polar(tpt, add, distv, tpt);
                  ads_polar(tpt, hang+2*add, st_Tread_G, tpt1);
                  Cpoint(ept, tpt1);
                  ads_polar(tpt1, hang+2*add, 7, tpt2);
                  ads_polar(tpt2, add, st_Fin_T, tpt3);
                  ads_polar(tpt3, hang, disth+st_Tread_G+7, tpt4);

                  if (sld_type == 4) //Stair Type...4
                  {
                    ads_polar(lpt, add, 60, sp1);
                    ads_polar(sp1, hang, 1000, sp2);
                    // ads_inters(sp1, sp2, spt, ept, 0, sp2);
                    IntersPoint(sp1, sp2, spt, ept, 0, sp2);
                    ads_command(RTSTR,_T("line"),RTPOINT,sp1, 
                                             RTPOINT,sp2,
                                             RTPOINT,ept, 0);
                  }
                  else
                    ads_command(RTSTR,_T("pline"),RTPOINT,spt, 
                                              RTPOINT,ept,
                                              0);
                  for(i=0; i<st_Tread_N-1; i++)
                  {
                    ads_command(RTPOINT,tpt2,
                                RTPOINT,tpt3,
                                RTPOINT,tpt4, 0);
                    ads_polar(spt, hang, disth, spt);
                    ads_polar(spt, add, distv, spt);
                    ads_polar(ept, hang, disth, ept);
                    ads_polar(ept, add, distv, ept);
                    // ads_inters(spt, ept, tpt3, tpt4, 0, spt);
                    IntersPoint(spt, ept, tpt3, tpt4, 0, spt);

                    ads_polar(tpt, hang, disth, tpt);
                    ads_polar(tpt, add, distv, tpt);
                    ads_polar(tpt, hang+2*add, st_Tread_G, tpt1);
                    ads_polar(tpt1, hang+2*add, 7, tpt2);
                    ads_polar(tpt2, add, st_Fin_T, tpt3);
                    ads_polar(tpt3, hang, disth+st_Tread_G, tpt4);
                  }
                  if (sld_type == 3)
                  {
                    ads_polar(lpt,add,60,sp2);
                    ads_command(RTPOINT,tpt2,
                                RTPOINT,tpt3,
                                RTPOINT,sp2,
                                RTSTR,_T(""),0); 
                  }
                  else
                    ads_command(RTPOINT,tpt2,
                                RTPOINT,tpt3,
                                RTPOINT,tpt4,
                                RTSTR,_T(""),0); 
                  break;
              case 4:
                  //setlayer("C15");
				  Make_Clayer(st_Layer);
					CMC.setColorIndex(st_Color);
					acdbCurDwg()->setCecolor(CMC);
                  ads_polar(cpt1, hang+2*add, st_Tread_G, tpt);
                  ads_polar(tpt, add, st_Tread_G, tpt);
                  ads_polar(tpt, add, distv, tpt);
                  ads_polar(tpt, hang+2*add, st_Tread_G, tpt1);
                  ads_polar(tpt1, hang+2*add, 7, tpt2);
                  ads_polar(tpt2, add, st_Fin_T, tpt3);
                  ads_polar(tpt3, hang, disth+st_Tread_G+7, tpt4);
                  for(i=0; i<st_Tread_N-1; i++)
                  {
                    ads_command(RTSTR,_T("pline"),RTPOINT,tpt1, 
                                              RTPOINT,tpt2,
                                              RTPOINT,tpt3,
                                              RTPOINT,tpt4,
                                              RTSTR,_T(""),0); 
                    ads_polar(tpt, hang, disth, tpt);
                    ads_polar(tpt, add, distv, tpt);
                    ads_polar(tpt, hang+2*add, st_Tread_G, tpt1);
                    ads_polar(tpt1, hang+2*add, 7, tpt2);
                    ads_polar(tpt2, add, st_Fin_T, tpt3);
                    ads_polar(tpt3, hang, disth+st_Tread_G, tpt4);
                  }
                  if (sld_type == 3)
                  {
                    ads_polar(lpt, add, 60, tpt4);
                    ads_command(RTSTR,_T("pline"),RTPOINT,tpt1,
                                              RTPOINT,tpt2,
                                              RTPOINT,tpt3,
                                              RTPOINT,tpt4,
                                              RTSTR,_T(""),0);
                  }
                  else
                  {
                    ads_command(RTSTR,_T("pline"),RTPOINT,tpt1,
                                              RTPOINT,tpt2,
                                              RTPOINT,tpt3,
                                              RTPOINT,tpt4,
                                              RTSTR,_T(""),0);
                  }
                  break;
            }
            break;
  }
  if (st_Type == 3) return;

  //setlayer("C15");
  Make_Clayer(st_Layer);
	CMC.setColorIndex(st_Color);
	acdbCurDwg()->setCecolor(CMC);
  switch(type)
  {
    case 1:
    case 3: ads_polar(cpt1, hang+2*add, st_Fin_T, tpt);
            ads_polar(tpt, add, st_Fin_T, tpt);
            ads_polar(tpt, add, distv, spt);
            ads_polar(spt, hang, disth, ept);
            break;
    case 2:
    case 4: ads_polar(cpt1, hang+2*add, st_Tread_G, tpt);
            ads_polar(tpt, add, st_Tread_G, tpt);
            ads_polar(tpt, add, distv, spt);
            ads_polar(spt, hang+2*add, st_Tread_G, spt);
            ads_polar(spt, hang, disth+st_Tread_G, ept);
            break;
  }


  AcGePoint3dArray pts4;
  if (sld_type == 4)
  {
    ads_polar(lpt, add, st_Fin_T, sp1);
    ads_polar(sp1, hang, 1000, sp2);
    // ads_inters(sp1, sp2,tpt,spt,0,sp2);
    IntersPoint(sp1, sp2,tpt,spt,0,sp2);
    //ads_command(RTSTR,_T("pline"),RTPOINT,sp1,
    //                          RTPOINT,sp2,
    //                          RTPOINT,spt,
    //                          RTPOINT,ept,0);
	pts4.append(asPnt3d(sp1));
	pts4.append(asPnt3d(sp2));
	pts4.append(asPnt3d(spt));
	pts4.append(asPnt3d(ept));
	
  }
  else{

    //ads_command(RTSTR,_T("pline"),RTPOINT,tpt,
    //                          RTPOINT,spt,
    //                          RTPOINT,ept,0);
    pts4.append(asPnt3d(tpt));
	pts4.append(asPnt3d(spt));
	pts4.append(asPnt3d(ept));
  }

  for(i=1; i<st_Tread_N-1; i++)
  {
    switch(type)
    {
      case 1:
      case 3: ads_polar(ept, add, distv, spt);
              ads_polar(spt, hang, disth, ept);
              break;
      case 2:
      case 4: ads_polar(ept, add, distv, spt);
              ads_polar(spt, hang+2*add, st_Tread_G, spt);
              ads_polar(spt, hang, disth+st_Tread_G, ept);
              break;
    }
    //ads_command(RTPOINT,spt,RTPOINT,ept,0);
	pts4.append(asPnt3d(spt));
	pts4.append(asPnt3d(ept));
  }
  if (sld_type == 3)
  {
    switch(type)
    {
      case 1:
      case 3: ads_polar(ept, add, distv, spt);
              ads_polar(spt, hang, disth, ept);
              break;
      case 2:
      case 4: ads_polar(ept, add, distv, spt);
              ads_polar(spt, hang+2*add, st_Tread_G, spt);
              ads_polar(spt, hang, disth+st_Tread_G, ept);
              break;
    }
    ads_polar(lpt,add,st_Fin_T,sp2);
    //ads_command(RTPOINT,spt,RTPOINT,sp2,0);
	pts4.append(asPnt3d(spt));
	pts4.append(asPnt3d(sp2));
  }
  else
  {
    switch(type)
    {
      case 1:
      case 3: ads_polar(ept, add, distv, spt);
              ads_polar(spt, hang, disth, ept);
              break;
      case 2:
      case 4: ads_polar(ept, add, distv, spt);
              ads_polar(spt, hang+2*add, st_Tread_G, spt);
              ads_polar(spt, hang, disth+st_Tread_G, ept);
              break;
    }
    //ads_command(RTPOINT,spt,RTPOINT,ept,0);
	pts4.append(asPnt3d(spt));
	pts4.append(asPnt3d(ept));
	
  }
  //ads_command(RTSTR,_T(""),0);
  makePLine(pts4);
}

void st_elev_slab_draw1(ads_point cpt1, ads_point ept, ads_real hang, ads_real disth, ads_real distv)
{
  ads_point spt1, spt2;
  ads_real add, ang;
  int type;
  AcCmColor CMC;

  add = DTR(90);
  ang = ads_angle(cpt1, ept);

  switch(st_Type)
  {
    case 3: type = st_Land_Type2; break;
    case 4: type = st_Land_Type3; break;
  }
  //if (st_Type == 3)
  if (st_Type == 3 || st_Type == 4) // modified by lado - 2002/11/28
  {
    switch(type)
    {
      case 3:
      case 4: ads_polar(ept, hang, disth*(st_Tread_N-1), ept);
              ads_polar(ept, add, distv*(st_Tread_N-1), ept); break;
    }
  }
  switch(st_Type)
  {
    case 3: //setlayer("C15"); break;
			Make_Clayer(st_Layer);
			CMC.setColorIndex(st_Color);
			acdbCurDwg()->setCecolor(CMC);
			break;
    case 4: setlayer(_T("C03")); break;
  }
  if (hang == 0.0)
  {
    ads_polar(cpt1, ang+3*add, st_Slab_T, spt1);
    ads_polar(ept, ang+3*add, st_Slab_T, spt2);
  }
  else
  {
    ads_polar(cpt1, ang+add, st_Slab_T, spt1);
    ads_polar(ept, ang+add, st_Slab_T, spt2);
  }
  if (st_Type == 4)
    ads_command(RTSTR,_T("line"),RTPOINT,spt1,
                             RTPOINT,spt2,
                             RTSTR,_T(""),0);

  //setlayer("C15");
  Make_Clayer(st_Layer);
	CMC.setColorIndex(st_Color);
	acdbCurDwg()->setCecolor(CMC);
  if (hang == 0.0)
  {
    ads_polar(spt1, ang+3*add, st_Fin_T1, spt1);
    ads_polar(spt2, ang+3*add, st_Fin_T1, spt2);
  }
  else
  {
    ads_polar(spt1, ang+add, st_Fin_T1, spt1);
    ads_polar(spt2, ang+add, st_Fin_T1, spt2);
  }
  ads_command(RTSTR,_T("line"),RTPOINT,spt1,  RTPOINT,spt2,  RTSTR,_T(""),0); 

}

void st_elev_slab_draw2(ads_point cpt1, ads_point cpt2, ads_point lpt, ads_real hang, ads_real disth, ads_real distv, int sld_type)
{
  ads_point sp1, sp2, sp3, sp4,
            sp5, sp6, tpt, tpt1;
  ads_real add, ang, ang1;
  AcCmColor CMC;
  
  add = DTR(90);
  ads_polar(cpt1, hang, disth, tpt);
  ads_polar(tpt, add, distv, tpt);
  ang = ads_angle(cpt1, tpt);

  if (hang == 0.0)
    ang1 = ang+3*add;
  else
    ang1 = ang+add;
  switch(sld_type)
  {
    case 3:
        ads_polar(cpt1, ang1, st_Slab_T, sp1);
        ads_polar(sp1, ang, 1000, tpt);
        ads_polar(lpt, 3*add, st_Slab_T, sp3);
        ads_polar(sp3, hang+2*add, 1000, tpt1);
        // ads_inters(sp1,tpt,sp3,tpt1,0,sp2);
        IntersPoint(sp1,tpt,sp3,tpt1,0,sp2);

        ads_polar(sp1, ang1, 20, sp4);
        ads_polar(sp4, ang, 1000, tpt);
        ads_polar(sp3, 3*add, 20, sp6);
        ads_polar(sp6, hang+2*add, 1000, tpt1);
        // ads_inters(sp4,tpt,sp6,tpt1,0,sp5);
        IntersPoint(sp4,tpt,sp6,tpt1,0,sp5);
        break;
    case 4:
        ads_polar(cpt2, hang, disth, tpt);
        ads_polar(tpt, ang1, st_Slab_T, sp3);
        ads_polar(sp3, ang+2*add, 1000, tpt);
        ads_polar(lpt, 3*add, st_Slab_T, sp1);
        ads_polar(sp1, hang, 1000, tpt1);
        // ads_inters(sp1,tpt1,sp3,tpt,0,sp2);
        IntersPoint(sp1,tpt1,sp3,tpt,0,sp2);

        ads_polar(sp1, 3*add, st_Fin_T1, sp4);
        ads_polar(sp4, hang, 1000, tpt);
        ads_polar(sp3, ang1, st_Fin_T1, sp6);
        ads_polar(sp6, ang+2*add, 1000, tpt1);
        // ads_inters(sp4,tpt,sp6,tpt1,0,sp5);
        IntersPoint(sp4,tpt,sp6,tpt1,0,sp5);
        break;
  }

  switch(st_Type)
  {
    case 3: //setlayer("C15"); break;
			Make_Clayer(st_Layer);
			CMC.setColorIndex(st_Color);
			acdbCurDwg()->setCecolor(CMC);
			break;
    case 4: setlayer(_T("C03")); break; 
  }
  if (st_Type == 4) ads_command(RTSTR,_T("pline"),RTPOINT,sp1, 
                                              RTPOINT,sp2,
                                              RTPOINT,sp3,
                                              RTSTR,_T(""),0); 
  //setlayer("C15");
  Make_Clayer(st_Layer);
	CMC.setColorIndex(st_Color);
	acdbCurDwg()->setCecolor(CMC);

  ads_command(RTSTR,_T("pline"),RTPOINT,sp4, 
                           RTPOINT,sp5,
                           RTPOINT,sp6,
                           RTSTR,_T(""),0); 
}

void st_elev_handr_draw1(ads_point lpt, ads_point cpt1, ads_point cpt2, ads_real hang, ads_real disth, ads_real distv)
{
  ads_point hpt1, hpt2, hpt3, hpt4,
            hpt5, hpt6, hpt7, hpt8,
            tpt1, tpt2, tpt3, tpt4,
            spt1, spt2, spt3, spt4,
            mpt1, mpt2, tpt, pp1, pp2;
  ads_real add, ang, dist1;
  int i, type, sld_type;
  AcCmColor CMC;
  
  add = DTR(90);
  //setlayer("C15");
  Make_Clayer(st_Layer);
	CMC.setColorIndex(st_Color);
	acdbCurDwg()->setCecolor(CMC);
  switch(st_Type)
  {
    case 3: sld_type = st_Sld3;
            type = st_Land_Type2;
            break;
    case 4: sld_type = st_Sld4;
            type = st_Land_Type3;
            break;
  }
  switch(type)
  {
    case 1:
    case 2: if (st_Type == 4)
            {
              ads_polar(cpt1, hang+2*add, st_Fin_T, pp1);
              ads_polar(pp1, add, st_Fin_T, pp1);
              ads_polar(cpt2, hang+2*add, st_Fin_T, pp2);
              ads_polar(pp2, add, st_Fin_T, pp2);
            }
            else
            {
              Cpoint(pp1, cpt1);
              Cpoint(pp2, cpt2);
            }
            break;
    case 3:
    case 4: ads_polar(cpt1, hang+2*add, 50, pp1);
            ads_polar(pp1, add, 60, pp1);
            ads_polar(cpt2, hang+2*add, 50, pp2);
            ads_polar(pp2, add, 60, pp2);
            break;
  }
  ads_polar(pp1, hang+2*add, disth/2-15, tpt3);
  ads_polar(tpt3, add, st_HandR_H, tpt4);
  ads_polar(tpt3, hang+2*add, 30, tpt1);
  ads_polar(tpt1, add, st_HandR_H, tpt2);
  Cpoint(hpt2, tpt4);
  ads_polar(hpt2, hang+2*add, 150, hpt1);
  if (sld_type == 4)
  {
    dist1 = ads_distance(cpt1, lpt);
    ads_polar(hpt1, hang+2*add,
                    dist1-disth*2/3-60,
                    hpt1);
  }
  ads_polar(hpt1, add, 75, hpt8);
  //ads_polar(pp2, hang, disth/2-15, tpt);
  // begin-lado
  if (st_Tread_N == 1) ads_polar(pp2, hang+2*add, disth/2-15, tpt);
  else ads_polar(pp2, hang, disth/2-15, tpt);
  // end-lado - modified by lado - 2002/03/19
  ads_polar(tpt, add, st_HandR_H, hpt3);
  ads_polar(hpt3, hang, 150, hpt4);
  if (sld_type == 3)
  {
    dist1 = ads_distance(cpt2, lpt);
    ads_polar(hpt4, hang,
                    dist1-disth*2/3-60,
                    hpt4);
  }
  ads_polar(hpt4, add, 75, hpt5);
  ang = ads_angle(hpt2, hpt3);
  if (DTR(hang) == 0)
  {
    ads_polar(hpt2, ang+add, 75, mpt1);
    ads_polar(hpt3, ang+add, 75, mpt2);
  }
  else
  {
    ads_polar(hpt2, ang+3*add, 75, mpt1);
    ads_polar(hpt3, ang+3*add, 75, mpt2);
  }
  ads_polar(hpt5, hang+2*hang, 1000, tpt);


  // ads_inters(mpt1,mpt2,tpt,hpt5,0,hpt6);
  IntersPoint(mpt1,mpt2,tpt,hpt5,0,hpt6);
  ads_polar(hpt8, hang, 1000, tpt);
  // ads_inters(mpt1,mpt2,tpt,hpt8,0,hpt7);
  IntersPoint(mpt1,mpt2,tpt,hpt8,0,hpt7);

  ads_command(RTSTR,_T("pline"),RTPOINT,hpt1, 
                            RTPOINT,hpt2,
                            RTPOINT,hpt3,
                            RTPOINT,hpt4,
                            RTPOINT,hpt5,
                            RTPOINT,hpt6,
                            RTPOINT,hpt7,
                            RTPOINT,hpt8,
                            RTSTR,_T("c"),0); 

  ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                           RTPOINT,tpt2,
                           RTSTR,_T(""),0); 
  ads_command(RTSTR,_T("line"),RTPOINT,tpt3, 
                           RTPOINT,tpt4,
                           RTSTR,_T(""),0); 
  if (sld_type == 4)
  {
    ads_polar(tpt1, hang+2*add, disth, spt1);
    ads_polar(spt1, add, st_HandR_H, spt2);
    ads_polar(spt1, hang, 30, spt3);
    ads_polar(spt2, hang, 30, spt4);
    while (dist1 > disth*2)
    {
      ads_command(RTSTR,_T("line"),RTPOINT,spt1, 
                               RTPOINT,spt2,
                               RTSTR,_T(""),0); 
      ads_command(RTSTR,_T("line"),RTPOINT,spt3, 
                               RTPOINT,spt4,
                               RTSTR,_T(""),0); 
      ads_polar(spt1, hang+2*add, disth, spt1);
      ads_polar(spt1, add, st_HandR_H, spt2);
      ads_polar(spt1, hang, 30, spt3);
      ads_polar(spt3, add, st_HandR_H, spt4);
      dist1 = dist1 - disth;
    }
    ads_polar(hpt1, hang, 75, spt2);
    ads_polar(spt2, 3*add, st_HandR_H, spt1);
    ads_polar(spt1, hang, 30, spt3);
    ads_polar(spt2, hang, 30, spt4);
    ads_command(RTSTR,_T("line"),RTPOINT,spt1,
                             RTPOINT,spt2,
                             RTSTR,_T(""),0); 
    ads_command(RTSTR,_T("line"),RTPOINT,spt3, 
                             RTPOINT,spt4,
                             RTSTR,_T(""),0); 
  }
  ads_polar(tpt1, hang, disth, tpt1);
  ads_polar(tpt1, add, distv, tpt1);
  ads_polar(tpt1, add, 1000, tpt);
  // ads_inters(hpt2, hpt3, tpt1, tpt, 0, tpt2);
  IntersPoint(hpt2, hpt3, tpt1, tpt, 0, tpt2);
  ads_polar(tpt1, hang, 30, tpt3);
  ads_polar(tpt3, add, st_HandR_H, tpt4);

  for(i=0; i<st_Tread_N-1; i++)
  {
    ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                             RTPOINT,tpt2,
                             RTSTR,_T(""),0); 
    ads_command(RTSTR,_T("line"),RTPOINT,tpt3, 
                             RTPOINT,tpt4,
                             RTSTR,_T(""),0); 
    ads_polar(tpt1, hang, disth, tpt1);
    ads_polar(tpt1, add, distv, tpt1);
    ads_polar(tpt1, add, 1000, tpt);
    // ads_inters(hpt2,hpt3,tpt,tpt1,0,tpt2);
    IntersPoint(hpt2,hpt3,tpt,tpt1,0,tpt2);
    ads_polar(tpt1, hang, 30, tpt3);
    ads_polar(tpt3, add, 1000, tpt);
    // ads_inters(hpt2,hpt3,tpt,tpt3,0,tpt4);
    IntersPoint(hpt2,hpt3,tpt,tpt3,0,tpt4);
  }
  Cpoint(tpt2, hpt3);
  ads_polar(tpt2, hang, 30, tpt4);
  ads_polar(tpt2, 3*add, st_HandR_H, tpt1);
  ads_polar(tpt1, hang, 30, tpt3);
  ads_command(RTSTR,_T("line"),RTPOINT,tpt1, 
                           RTPOINT,tpt2,
                           RTSTR,_T(""),0); 
  ads_command(RTSTR,_T("line"),RTPOINT,tpt3, 
                           RTPOINT,tpt4,
                           RTSTR,_T(""),0); 
  if (sld_type == 3)
  {
    ads_polar(tpt1, hang, disth, spt1);
    ads_polar(spt1, add, st_HandR_H, spt2);
    ads_polar(spt1, hang, 30, spt3);
    ads_polar(spt2, hang, 30, spt4);
    while (dist1 > disth*2)
    {
      ads_command(RTSTR,_T("line"),RTPOINT,spt1, 
                               RTPOINT,spt2,
                               RTSTR,_T(""),0); 
      ads_command(RTSTR,_T("line"),RTPOINT,spt3, 
                               RTPOINT,spt4,
                               RTSTR,_T(""),0); 
      ads_polar(spt1, hang, disth, spt1);
      ads_polar(spt1, add, st_HandR_H, spt2);
      ads_polar(spt1, hang, 30, spt3);
      ads_polar(spt3, add, st_HandR_H, spt4);
      dist1 = dist1 - disth;
    }
    ads_polar(hpt4, hang+2*add, 75, spt4);
    ads_polar(spt4, 3*add, st_HandR_H, spt3);
    ads_polar(spt3, hang+2*add, 30, spt1);
    ads_polar(spt4, hang+2*add, 30, spt2);
    ads_command(RTSTR,_T("line"),RTPOINT,spt1, 
                             RTPOINT,spt2,
                             RTSTR,_T(""),0); 
    ads_command(RTSTR,_T("line"),RTPOINT,spt3, 
                             RTPOINT,spt4,
                             RTSTR,_T(""),0); 
  }
  
}
/*
int check_angle(ads_point pt1, ads_point pt2, ads_point pt3)
{
  ads_real ang;
  ads_command(RTSTR,"ucs",RTSTR,"o",RTPOINT,pt2,0);
  ads_command(RTSTR,"ucs",RTSTR,"z",RTPOINT,pt2,RTPOINT,pt3,0);
  ang = ads_angle(pt2, pt1);
  ads_command(RTSTR,"ucs",RTSTR,"p",0);
  ads_command(RTSTR,"ucs",RTSTR,"p",0);
  if (ang < DTR(180)) return 0;
  else return 1;
}*/ // blocked by lado
