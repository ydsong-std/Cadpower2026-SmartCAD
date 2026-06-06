#include "stdafx.h"


/*
#include "dbid.h"
#include "dbmain.h"
#include "dbents.h"
#include "geassign.h"
*/
#include "dbid.h"
#include "dbmain.h"
#include "dbents.h"
#include "geassign.h"
#include "gepnt3d.h"


/*----- Header file define -----*/
#include "header.h"
//#include "commonvar.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "IsActiveCmd.h"


#include "ret.h"



extern "C"
void RecoverEntityTools()
{
    ads_printf(_T("\n>> Recover Entity Tool"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

	RET();
}
/*----------------------------------------------------------------------------*/
//					RET - 'Recover Entity Tool'
//													    By  Hadez, 96/12/18
/*----------------------------------------------------------------------------*/
int RET()
{
    cpads_init();

    rent_dft();    
	cpads_reco();
    ads_retvoid();
    return RTNORM;
}

/*----------------------------------------------------------------------------*/
void rent_dft(void)
{
    int wh_next=0;

    set_var_int(_T("OSMODE"),0);  

	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("RENT.DCL"), str);  
	if (ads_load_dialog(str, &dclID) == RTNORM)	// modify by iknow - 2003/01/07
//	if (ads_load_dialog(SearchDCLPath("RENT.DCL"), &dclID) == RTNORM)
    {
        if (ads_new_dialog(_T("rent"), dclID, (CLIENTFUNC)0, &hdlg) == RTNORM)  
        {
            ads_set_tile(hdlg,_T("cen_lay"),cen_lay);  
            if(_tcsicmp(rent_key, _T("\0")) == 0) _tcscpy(rent_key,_T("rci"));  
            ads_mode_tile(hdlg,rent_key,MODE_SETFOCUS);

            c_sld_image(hdlg, _T("rci"), _T("CADP3(rci)"));  
            c_sld_image(hdlg, _T("lj"), _T("CADP3(lj)"));  
            c_sld_image(hdlg, _T("rli"), _T("CADP3(rli)"));  

            ads_action_tile(hdlg, _T("cen_lay"), (CLIENTFUNC)ret_cen_lay);             
          
            ads_action_tile(hdlg, _T("rci"), (CLIENTFUNC)ret_icon);   //circle   
            ads_action_tile(hdlg, _T("lj"), (CLIENTFUNC)ret_icon);    //line  
            ads_action_tile(hdlg, _T("rli"),     (CLIENTFUNC)ret_icon);  
            ads_action_tile(hdlg, _T("help"), (CLIENTFUNC)ret_help);  

            ads_start_dialog(hdlg, &wh_next);
            ads_unload_dialog(dclID);

            switch(wh_next)
            {
              case 0: return;
              case 1: ads_ret_main();
                      break;
            }
        }
        else
        {
            //_MSGTable(815);
			//ads_printf(MsgBUF/*"\nUnable to initialize dialog box."*/);
			ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다."));  
            ads_unload_dialog(dclID);
        }
    }
    else
	{
        //_MSGTable(817);
		//ads_printf(MsgBUF/*"\nmUnable to load dialog box."*/);
		ads_printf(_T("\n<*ERROR*> 대화상자를 올릴 수 없습니다."));  
	}
}

void CALLB ret_help()
{
    int i;
    /*----------------------- RET -------------------------*/
    TCHAR *ret_sld_name[2] = {_T("CADPH(ret)"),_T("CADPH(ret1)")};  
    TCHAR *ret_sld_text[2] = {_T("        Before        "),  
                             _T("        After         ")};  
	sld_NUM=2;

    for(i=0;i<SLD_NUM;i++)
    {
      _stprintf(sld_NAME[i],_T("\0"));  
      _stprintf(sld_TEXT[i],_T("\0"));  
    }
    for(i=0;i<sld_NUM;i++){
        _stprintf(sld_NAME[i],_T("%s"),ret_sld_name[i]);  
        _stprintf(sld_TEXT[i],_T("%s"),ret_sld_text[i]);  
    }

//	cadp_help("RET",1);		// ???
}

/*---------------  VOID ADS_RET_MAIN() ----------------------------*/
/*-------------  real execution routine ---------------------------*/
void ads_ret_main()
{
   if (!_tcsicmp(rent_key,_T("rci")))          
	   ads_rci_function();
   else if (!_tcsicmp(rent_key,_T("lj")))     
	   ads_lj_function();
   else                               
	   ads_rli_function();	
}

/*-----------  VOID ADS_RCI_FUNCTION()  --------------------------*/
void ads_rci_function()
{
   ads_point cp;
   ads_point pt4;
   ads_real ra;
   TCHAR la[10]=_T("\0"),ret_cen[10]=_T("\0");  
   struct resbuf *pt1,*pt2;
   struct resbuf *e_list;
   ads_name sel;
   short ret_c;
   
   // By Hadez 
   struct resbuf *get_Lt;
   TCHAR lt_Sel[10];  
   //...
   
   //strcpy(ret_cen,setlayer("C01"));
   setlayer(_T("C01"), ret_cen);	//modified by lado    

   //la = (char *)malloc(sizeof(10));
   
   while(!ads_usrbrk()) {
	   //if(ads_entsel("\n>> Select arc : ",sel,pt4) == RTNORM) {
	   if (EntSel(_T("\n호 선택: "),sel,pt4) == RTNORM) {    
		   e_list = ads_entget(sel);
		   //Hadez  
		   get_Lt = assoc(e_list, 6);     //6->Line Type name(fixed)/
		   if (get_Lt == NULL)  
			   _tcscpy(lt_Sel, _T("bylayer"));   
		   else  
			   _tcscpy(lt_Sel, get_Lt->resval.rstring);  
		   
		   //..
		   pt1 = assoc(e_list,8);     //8->Layer Name
		   _tcscpy(la, pt1->resval.rstring);  
		   // ads_alert(la);
		   if (_tcsicmp(cen_lay, _T("0")) == 0) {   
			   pt2 = assoc(e_list,62);
			   if (pt2 == NULL)		 
				   ret_c = 256;
			   else  
				   ret_c = pt2->resval.rint;
		   }
		   
		   if (_tcsicmp(cen_lay, _T("1")) == 0)   
			   if (_tcsicmp(la,ret_cen) == 0) return;   
		   pt1 = assoc(e_list,0);
		   if ((_tcsicmp(pt1->resval.rstring,_T("ARC")) == 0) || (_tcsicmp(pt1->resval.rstring,_T("CIRCLE")) == 0)) {  
			   pt1 = assoc(e_list,10);
			   Cpoint(cp,pt1->resval.rpoint);
			   pt1 = assoc(e_list,40);
			   ra = pt1->resval.rreal;
			   ads_entdel(sel);
			   Make_Clayer(la);
			   if (_tcsicmp(cen_lay, _T("0")) == 0)  {   
				   if (ret_c < 255)
					   set_color(ret_c);
			   }
			   
			   //Hadez
			   ads_command(RTSTR,_T("-linetype"), RTSTR,_T("S"), RTSTR,lt_Sel, RTSTR,_T(""), 0);   

			   com_rtstart(0, 0, 0, ra, 0, 0);
			   ads_command(RTSTR,_T("circle"), RTPOINT,cp, RTSTR_R,s4, 0);  
			   com_rtsend();
			   
			   ads_relrb(e_list);
		   }
		   else {
			   //_MSGTable(401);
			   //ads_printf(MsgBUF);//"\n>>Error : Select ARC or CIRCLE..."
			   ads_printf(_T("\n<*ERROR*> 호나 원을 선택하세요."));  
		   }
	   } // if loop
	   else 
		   return;
   } // while loop
}

//--------------  VOID ADS_RLI_FUNCTION() ---------------------------
void ads_rli_function()
{
  ads_point sp1, ep1, pt1, pt2, sp2, ep2, result, np1, np2;
  ads_name sel1, sel2;
  struct resbuf *e_type,*e_list,*ret_color;
  TCHAR ret_a[5]=_T("\0"),ret_b[5]=_T("\0"),ret_c[5]=_T("\0"),ret_d[5]=_T("\0"),ret_cen[10]=_T("\0");  
  ads_real sp1_sp2;
  ads_real sp1_ep2;
  ads_real ep1_sp2;
  ads_real ep1_ep2;
  TCHAR lay[10]=_T("\0");  
  int  inp = 1;
  short  retc;
  //Hadez 
  struct resbuf *get_Cr, *get_Lt;
  short cr_Sel1;     //.. get color 
  int check;
  TCHAR lt_Sel1[10];  
  //...

  ////sprintf(ret_cen, "%s\0", setlayer("C01"));
  //strcpy(ret_cen,setlayer("C01"));
  setlayer(_T("C01"), ret_cen);	// modified by lado    


  set_var_int(_T("ORTHOMODE"),0);  

  while(!ads_usrbrk()) {
	  //sel2[0] = sel2[1] = sel1[0] = sel1[1] = 0;
	  ads_name_clear(sel1); 
	  ads_name_clear(sel2);

	  //_MSGTable(716);
	  //if(ads_entsel(MsgBUF,sel1,pt1) != RTNORM)//"\n>>Select first line : "
	  if(EntSel(_T("\n첫번째 선 선택: "),sel1,pt1) != RTNORM)//"\n>>Select first line : "    	
		  return;   	
	  else {
       e_list = ads_entget(sel1);

       //Hadez
	   get_Cr = assoc(e_list, 62);    //62->color
	   if (get_Cr == NULL)	
		   cr_Sel1 = 256;
	   else	 
		   cr_Sel1 = get_Cr->resval.rint;   //first line color

	   get_Lt = assoc(e_list, 6);     //6->Line Type name(fixed)/
	   if (get_Lt == NULL)  
		   _tcscpy(lt_Sel1, _T("bylayer"));  
	   else  
		   _tcscpy(lt_Sel1, get_Lt->resval.rstring);  

       //...
	   e_type = assoc(e_list,8);    // 8: layer name
       //strcpy(lay, e_type->resval.rstring);
       _stprintf(lay, _T("%s\0"), e_type->resval.rstring);  

       if (_tcsicmp(cen_lay, _T("0")) == 0)   {//cen_lay : Except Center Layer_Check Button     
		   ret_color = assoc(e_list,62);  //62: color number    
		   //retc = ret_color->resval.rint;
		   retc=256;
       }

       if (_tcsicmp(cen_lay, _T("1")) == 0) {  
           if (_tcsicmp(lay,ret_cen) == 0) {  
			   ads_relrb(e_list);
               return;
           }
        }
		
        e_type = assoc(e_list,0);
        if (!_tcsicmp(e_type->resval.rstring,_T("LINE"))) {   
		   e_type = assoc(e_list,10);            //10:start Point
           Cpoint(sp1,e_type->resval.rpoint);
           e_type = assoc(e_list,11);             //11:end point 
           Cpoint(ep1,e_type->resval.rpoint);

           while(!sel2[0]) {
               //if(check=ads_entsel("\n>> Select second line : ",sel2,pt2) != RTNORM)
			   if ((check=EntSel(_T("\n두번째 선 선택: "),sel2,pt2)) != RTNORM) {   
				   //Hadez 
				    if (check == RTCAN) 
						return;

					break;
			   }
			   else {
                   if (sel2[0]) {
                       e_list = ads_entget(sel2);
					   e_type = assoc(e_list,8);
                       _tcscpy(lay,e_type->resval.rstring);  
                       if (_tcsicmp(cen_lay, _T("1")) == 0) {  
						   if (_tcsicmp(lay,ret_cen) == 0) {  
							   ads_relrb(e_list);
							   return;
						   }
					   }
					   e_type = assoc (e_list,0);
                       if(_tcsicmp(e_type->resval.rstring,_T("LINE"))) {  
						   //_MSGTable(404);
						   //ads_printf(MsgBUF);//"\n>>Error  : Select  LINE  only ... Try again"
						   ads_printf(_T("\n<*ERROR*> 선만 선택하세요."));  
					   }
                   }
				}
           }
           e_type = assoc(e_list,10);
           Cpoint(sp2,e_type->resval.rpoint);
           e_type = assoc(e_list,11);
           Cpoint(ep2,e_type->resval.rpoint);

           if(ads_inters(sp1,ep1,sp2,ep2,inp,result) != RTNORM){
             sp1_sp2 = ads_angle(sp1,sp2);
             sp1_ep2 = ads_angle(sp1,ep2);
             ep1_sp2 = ads_angle(ep1,sp2);
             ep1_ep2 = ads_angle(ep1,ep2);

             ads_angtos(sp1_sp2,0,0,ret_a);
             ads_angtos(sp1_ep2,0,0,ret_b);
             ads_angtos(ep1_sp2,0,0,ret_c);
             ads_angtos(ep1_ep2,0,0,ret_d);
             if((_tcsicmp(ret_a,ret_b) == 0) &&  
                (_tcsicmp(ret_a,ret_c) == 0) &&  
                (_tcsicmp(ret_a,ret_d) == 0))  
             {
               if(ads_distance(pt1,ep2)<ads_distance(pt1,sp2))
               {
                  Cpoint(np2,sp2);
               }
               else
               {
                  Cpoint(np2,ep2);
               }
               if(ads_distance(pt2,ep1)<ads_distance(pt2,sp1))
               {
                  Cpoint(np1,sp1);
               }
               else
               {
                  Cpoint(np1,ep1);
               }
               
               ads_entdel(sel1);
               ads_entdel(sel2);
               Make_Clayer(lay);
               if (_tcsicmp(cen_lay, _T("0")) == 0)  
               {
                  if(retc < 255)
                        set_color(retc);
               }
			   //Hadez
			   set_color(cr_Sel1);
			   ads_command(RTSTR,_T("-linetype"), RTSTR,_T("S"), RTSTR,lt_Sel1, RTSTR,_T(""), 0);  
			   ads_command(RTSTR,_T("line"),RTPOINT,np1,RTPOINT,np2,RTSTR,_T(""),0);  //line Draw  
			   //..
             }
             else
			 {
               //_MSGTable(541);
			   //ads_printf(MsgBUF);//"\n>> No match ...."
				 ads_printf(_T("\n<*ERROR*> 일치하는 것이 없습니다."));  
			 }
           }
           else
		   {
			  //_MSGTable(393);
			  //ads_printf(MsgBUF);//"\n>> Error : I can't join ..."
			   ads_printf(_T("\n<*ERROR*> 연결할 수 없습니다."));  
		   }
        }
       else
	   {
         //_MSGTable(404);
		 //ads_printf(MsgBUF);//"\n>> Error : Select LINE only ..."
		 ads_printf(_T("\n<*ERROR*> 선만 선택하세요."));  
	   }
		
	}
    //ads_relrb(e_list);
  } //while
} 
/*----------------------------------------------------------------------------*/
void CALLB ret_icon(ads_callback_packet *cpkt)

{
   ads_get_attr_string(cpkt->tile,_T("key"),rent_key,4);  

   if (_tcsicmp(rent_key,_T("rci")) == 0) ret_key = 1;  
   else if (_tcsicmp(rent_key,_T("lj")) == 0) ret_key = 2;  
   else ret_key = 3;

   //if (cpkt->reason == CBR_DOUBLE_CLICK) ads_done_dialog(cpkt->dialog, 1);
}
/*----------------------------------------------------------------------------*/
void CALLB ret_cen_lay(ads_callback_packet *cpkt)

{
    _stprintf(cen_lay,_T("%s\0"),cpkt->value);  
    //strcpy(cen_lay,cpkt->value);
}

/*------------  VOID ADS_LJ_FUNCTION() --------------------------*/
//1.Step 영역 획득..
//2.Step 영역 내부에 완전 포함된 선개체 삭제..
//3.Step 영역 내부에 한점이라도 포함이 안되면 제외..
//4.Step 선하나에 대한 나머지 선들의 동일선상 검색후 수정..
void ads_lj_function()
{
	CString sCEN;
//	sCEN.Format("%s", setlayer("C01"));
	TCHAR settmp[12];  
	setlayer(_T("C01"), settmp);  
	sCEN.Format(settmp);

	ads_point pt1, pt2;
	ads_name ssname, ename, en1;
	struct resbuf *filter = NULL;
	Adesk::Int32 count;
	AcDbObjectId objId, objId1;
	AcDbEntity *pEnt=NULL, *pEnt1=NULL;
	AcDbLine *pLine=NULL, *pLine1=NULL;
	AcGePoint3d spt, ept, spt1, ept1;
	double x1, y1, x2, y2;
	while(1) {
		//1.Step 영역 획득..		
		if (GetPoint(NULL, _T("\n시작점: "), pt1) != RTNORM) return;  
		if (GetCorner(pt1, _T("\n다음점: "), pt2) != RTNORM) return;     
		if (pt1[X] > pt2[X]) {
			x1 = pt2[X];
			x2 = pt1[X];
		} else {
			x1 = pt1[X];
			x2 = pt2[X];
		}
		if (pt1[Y] > pt2[Y]) {
			y1 = pt2[Y];
			y2 = pt1[Y];
		} else {
			y1 = pt1[Y];
			y2 = pt2[Y];
		}
		//2.Step 영역 내부에 완전 포함된 선개체 삭제..
		filter = ads_buildlist(RTDXF0, _T("LINE"), 0);	  	
		if (ads_ssget(_T("w"), pt1, pt2, filter, ssname) == RTNORM)  
			ads_command(RTSTR, _T("erase"), RTPICKS, ssname, RTSTR, _T(""), 0);  
		//영역 내부의 개체 획득 및 길이 설정.
		if (ads_ssget(_T("c"), pt1, pt2, filter, ssname) != RTNORM) {  
			ads_relrb(filter);
			return;
		}
		ads_relrb(filter);
		if (ads_sslength(ssname, (Adesk::Int32*)&count) != RTNORM) {
			ads_ssfree(ssname);
			return;
		}
		//3.Step 영역 내부에 한점이라도 포함이 안되면 제외..
		int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for (i=0; i<count; i++) {
			ads_ssname(ssname, i, ename);
			acdbGetObjectId(objId, ename);
			acdbOpenObject(pEnt, objId, AcDb::kForWrite);
			if (!pEnt) {
				ads_printf(_T("<*ERROR*> fail to get object."));  
				ads_ssfree(ssname);
				return;
			}

			if (_tcsicmp(cen_lay, _T("1")) == 0)   {  // added by iknow 2002.03.12    

				if (!sCEN.CompareNoCase(pEnt->layer())) { //Center Layer 제외.
					pEnt->close();
					ads_ssdel(ename, ssname);
					i--;
					count--;
					continue;
				}
			}

			pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
			if (!pLine) {
				ads_printf(_T("\n<*ERROR*> Casting failure..."));  
				pEnt->close();
				ads_ssfree(ssname);
				return;
			}
			spt = pLine->startPoint();
			ept = pLine->endPoint();
			pEnt->close();
			if ((spt.x < x1 || spt.x > x2 || spt.y < y1 || spt.y > y2)
				&& (ept.x < x1 || ept.x > x2 || ept.y < y1 && ept.y > y2)) {
				ads_ssdel(ename, ssname);
				i--;
				count--;
			}
		}
		if (count < 2) continue;		
		//4.Step 선하나에 대한 나머지 선들의 동일선상 검색후 수정..
		for (i=0; i<count; i++) {
			ads_ssname(ssname, i, ename);
			acdbGetObjectId(objId, ename);
			acdbOpenObject(pEnt, objId, AcDb::kForWrite);
			pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
			if (!pLine) {
				ads_printf(_T("\n<*ERROR*> Casting failure..."));   
				pEnt->close();
				ads_ssfree(ssname);
				return;
			}
			spt = pLine->startPoint();
			ept = pLine->endPoint();
			int j;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
			for (j=i+1; j<count; j++) {
				ads_ssname(ssname, j, en1);
				acdbGetObjectId(objId1, en1);
				acdbOpenObject(pEnt1, objId1, AcDb::kForWrite);
				pLine1 = (AcDbLine *)AcDbEntity::cast(pEnt1);
				if (!pLine1) {
					ads_printf(_T("\n<*ERROR*> Casting failure..."));  
					pLine->close();
					pEnt->close();
					ads_ssfree(ssname);
					return;
				}
				spt1 = pLine1->startPoint();
				ept1 = pLine1->endPoint();
				
				double sp1_sp2, sp1_ep2, ep1_sp2, ep1_ep2;
				TCHAR ret_a[5]=_T("\0"),ret_b[5]=_T("\0"),ret_c[5]=_T("\0"),ret_d[5]=_T("\0");  
				sp1_sp2 = ads_angle(asDblArray(spt), asDblArray(spt1));
				sp1_ep2 = ads_angle(asDblArray(spt), asDblArray(ept1));
				ep1_sp2 = ads_angle(asDblArray(ept), asDblArray(spt1));
				ep1_ep2 = ads_angle(asDblArray(ept), asDblArray(ept1));
				ads_angtos(sp1_sp2,0,0,ret_a);
				ads_angtos(sp1_ep2,0,0,ret_b);
				ads_angtos(ep1_sp2,0,0,ret_c);
				ads_angtos(ep1_ep2,0,0,ret_d);
				if((_tcsicmp(ret_a,ret_b) == 0) &&  
					(_tcsicmp(ret_a,ret_c) == 0) &&  
					(_tcsicmp(ret_a,ret_d) == 0)) break; //동일 선상..    
				pLine1->close();
			}
			if (j == count) { //일치하는 개체가 없다면 
				pLine->close();
				continue;
			}
			ads_ssdel(en1, ssname);
			count--;
			//두개체가 일치하므로 pLine1은 삭제하고 pLine이 pLine1을 흡수..
			AcGePoint3d nSpt, nEpt;
			double dist1, dist2;
			dist1 = spt.distanceTo(spt1);
			dist2 = spt.distanceTo(ept1);
			nSpt.set(spt.x, spt.y, spt.z);
			if (dist1 < dist2) { 
				dist1 = dist2; //dist1이 큰값을 가지게 유지
				nEpt.set(ept1.x, ept1.y, ept1.z);
			} else nEpt.set(spt1.x, spt1.y, spt1.z);
			dist2 = ept.distanceTo(spt1);
			if (dist1 < dist2) {
				dist1 = dist2;
				nSpt.set(ept.x, ept.y, ept.z);
				nEpt.set(spt1.x, spt1.y, spt1.z);
			}
			dist2 = ept.distanceTo(ept1);
			if (dist1 < dist2) {
				nSpt.set(ept.x, ept.y, ept.z);
				nEpt.set(ept1.x, ept1.y, ept1.z);
			}
			pLine1->erase();
			pLine1->close();
			pLine->setStartPoint(nSpt);
			pLine->setEndPoint(nEpt);
			pLine->close();
		}
	}
}

int colin(ads_point p1, ads_point p2, ads_point p3)
{
   ads_real ang1,ang2;
   ang1 = ads_angle(p2,p1)-ads_angle(p3,p1);

   if (ang1 < 0) ang1 = ang1*-1;

   ang2=ang1-PI;
   if (ang2 < 0) ang2 = ang2*-1;

   if (ang1 < 0.000001 )
      return 1;
   else if (ang2 < 0.000001 )
      return 1;
   else
      return 0;
}
