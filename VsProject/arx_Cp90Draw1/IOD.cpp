#include "stdafx.h" 

///////////////////////////////////////////////////////////////////////
//  IOD.C(Insulation, Open Mark Draw)
//  My_Work; //ARX; & //Hadez
///////////////////////////////////////////////////////////////////////
//#include "header.h"
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "common.h"
//#include "cvar.h"
//#include "CpMacro.h"
//#include "swlock.h"
//#include "geassign.h"


#include "iod.h"                  
#include "math.h" // added by lado
#include "Insulation.h" // added by lado

void iod_start()
{
    ads_printf(_T("\n>> Insulation/Open Mark Draw"));          

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CpOsMode::GetPtr()->initialize();	//-- by iknow... 2005.11.23 --//
	cpads_init();
    
    m_CurSca = cu_ltscl.resval.rreal;

	iod_getDCL();
	if(dbstatus == 1)
	{	
	  switch(RA_Flag)
	  {
		//[20120817]JGKang_IOD 명령 0번 ~ 4번 패턴 다중 블럭 삽입형태에서 폴리선 1개로 그리도록 리뉴얼
		case 0: IODPatternDraw(0);/*insertblock(_T("insul1.dwg"), 0.4);*/
				break;
		case 1: IODPatternDraw(1);/*insertblock(_T("insul2.dwg"), 0.32);*/
				break;
		case 2: IODPatternDraw(2);/*insertblock(_T("insul3.dwg"), 0.6);*/
				break;
		case 3: IODPatternDraw(3);/*insertblock(_T("insul4.dwg"), 0.9);*/
				break;
		case 4: IODPatternDraw(4);/*insertblock(_T("insul5.dwg"), 1.3);*/
				break;
		case 5: 
				// Eun code --------------------- 98.2.2
				// iod hatch pattern을 ansi37로 고정하였다.
				//ads_getvar("HPNAME",&hpname);
				//sprintf(hatch_name,"%s\0",strupr(hpname.resval.rstring));
				//strcpy(hatch_name,"ANSI37\0");
			    box_hatch();
				break;
		case 6: openMark_leftV();			
				break;
		case 7: openMark_underV();
				break;
		case 8: openMark_cross();
				break;
		default:break;
	  }
   }

	cpads_reco();
	CpOsMode::GetPtr()->restore();	//-- by iknow... 2005.11.23 --//

	ads_retvoid();
}

void iod_getDCL()
{
	int dcl_id;
	ads_hdlg dbopenmark;

	TCHAR path[_MAX_PATH]; // added by lado    
	SearchDCLPath(_T("insul.dcl"), path); // added by lado      
	//ads_load_dialog("insul.dcl", &dcl_id);
	if (ads_load_dialog (path, &dcl_id) != RTNORM) // modified by lado
    {
        ads_fail(_T("\nUnable to load dialog box.")); //_MSGTable(817)        
        return;
    }

	if ( ads_new_dialog(_T("insul"), dcl_id, NULLCB, &dbopenmark) != RTNORM)   
	{
		ads_fail(_T("Unable to initialize dialogue box called  insul.dcl\n"));  
		return;
	}
	// set dcl
	ads_set_tile(dbopenmark, _T("exp_ins"), RA_Explode);  
	ads_set_tile(dbopenmark, _T("insul_lay_txt"), RA_Layer);  

	// slide 
	c_sld_image(dbopenmark, _T("ins0"), _T("CADP2(INS0)"));	 
	c_sld_image(dbopenmark, _T("ins1"), _T("CADP2(INS1)"));	 
	c_sld_image(dbopenmark, _T("ins2"), _T("CADP2(INS2)"));	 
	c_sld_image(dbopenmark, _T("ins3"), _T("CADP2(INS3)"));	 
   	c_sld_image(dbopenmark, _T("ins4"), _T("CADP2(INS4)"));	 
   	c_sld_image(dbopenmark, _T("ins5"), _T("CADP2(INS5)"));	 
	c_sld_image(dbopenmark, _T("ins6"), _T("CADP2(INS6)"));	 
	c_sld_image(dbopenmark, _T("ins7"), _T("CADP2(INS7)"));	 
	c_sld_image(dbopenmark, _T("ins8"), _T("CADP2(INS8)"));	 

	ads_mode_tile(dbopenmark, iod_Key_Name[SLD_Flag], 4);

	ads_action_tile(dbopenmark, _T("ins0"), dcl_insertblock_0); 
	ads_action_tile(dbopenmark, _T("ins1"), dcl_insertblock_1); 
	ads_action_tile(dbopenmark, _T("ins2"), dcl_insertblock_2); 
	ads_action_tile(dbopenmark, _T("ins3"), dcl_insertblock_3); 
	ads_action_tile(dbopenmark, _T("ins4"), dcl_insertblock_4); 
	ads_action_tile(dbopenmark, _T("ins5"), dcl_box_hatch); 
	ads_action_tile(dbopenmark, _T("ins6"), dcl_openMark_leftV); 
	ads_action_tile(dbopenmark, _T("ins7"), dcl_openMark_underV); 
	ads_action_tile(dbopenmark, _T("ins8"), dcl_openMark_cross); 
	ads_action_tile(dbopenmark, _T("exp_ins"), dcl_expande); 
	ads_action_tile(dbopenmark, _T("insul_lay"), iod_dcl_getLayer); 
	ads_start_dialog(dbopenmark, &dbstatus);
	ads_unload_dialog(dcl_id);
	return;
}

// dcl common fucntion
static void CALLB dcl_insertblock_0(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) {
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins0"), 4); 
	
	RA_Flag = 0;
	SLD_Flag = 0; 
	SLD_Flag1 = SLD_Flag;

}	

static void CALLB dcl_insertblock_1(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins1"), 4); 
	
	RA_Flag = 1;
	SLD_Flag = 1; 
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_insertblock_2(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins2"), 4); 
	
	RA_Flag = 2;
	SLD_Flag = 2;
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_insertblock_3(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins3"), 4); 

	RA_Flag = 3;
	SLD_Flag = 3;
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_insertblock_4(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins4"), 4); 

	RA_Flag = 4;
	SLD_Flag = 4;
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_box_hatch(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins5"), 4); 

	RA_Flag = 5;
	SLD_Flag = 5;
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_openMark_leftV(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins6"), 4); 

	RA_Flag = 6;
	SLD_Flag = 6;
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_openMark_underV(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins7"), 4); 

	RA_Flag = 7;
	SLD_Flag = 7;
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_openMark_cross(ads_callback_packet *cpkt)
{
	if (SLD_Flag != -1 ) 
	{
		ads_mode_tile(cpkt->dialog, iod_Key_Name[SLD_Flag], 4);
	}
	ads_mode_tile(cpkt->dialog, _T("ins8"), 4); 

	RA_Flag = 8;
	SLD_Flag = 8;
	SLD_Flag1 = SLD_Flag;
}	

static void CALLB dcl_expande(ads_callback_packet *cpkt)
{
	if ( _tcsicmp(RA_Explode,_T("1")) == 0 )  
	{
		_tcscpy(RA_Explode,_T("0")); 
		ads_set_tile(cpkt->dialog, _T("exp_ins"), RA_Explode); 
	}
	else if ( _tcsicmp(RA_Explode,_T("0")) == 0 ) 
	{
		_tcscpy(RA_Explode,_T("1")); 
		ads_set_tile(cpkt->dialog, _T("exp_ins"), RA_Explode); 
	}
}

static void CALLB iod_dcl_getLayer(ads_callback_packet* cpkt)
{
	get_layer(_T("Layer"), RA_Layer, _T("S")); 
	_tcscpy(RA_Layer, CommonTable[GetLayerPos].List); 
	ads_set_tile(cpkt->dialog, _T("insul_lay_txt"), RA_Layer); 
}

///////////////////////////////////////////////////////////////////////////////
// case 0 ~ 4
void insertblock(TCHAR *name, double figure) 
{
	int rc, moder, son, son1;
	TCHAR File[_MAX_PATH], tmp[50];  
	//Hadez
	TCHAR set_lay[10]=_T("\0"); 
    ads_point ptmp1,ptmp2,pint;
	
	ads_point Prev_start = {0,0}, Prev_end = {0,0}, int_pt = {0,0}, tmp_pt = {0,0};
	ads_point start = {0,0}, end = {0,0};
	ads_point p_s1,p_s2,p_e1,p_e2; 
	ads_real dist, angle, Prev_angle;

	//sprintf(tmp, "\n>> Enter insulation thickness < %d > :", (int)iod_thick);
	_stprintf(tmp, _T("\n단열재 두께 <%d >: "), (int)iod_thick);    
	ads_printf(tmp);
	rc = ads_getint(NULL, &iod_thick);
	if(rc == RTNONE)
	{
		rc = RTNORM;
	}
	else if(rc == RTCAN || rc == RTERROR)
	{
		return;
	}

	// change layer 
    //setlayer("C13");
	set_var_char(_T("CLAYER"), RA_Layer); 


//-- by iknow... 2005.11.23 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	set_var_int("OSMODE", 33);	

	while(1) {
		//rc = ads_getpoint(NULL, "\n>> Start point [1,P] <*END*> :", start);
		rc = GetPoint(NULL, _T("\n시작점: "), start);  
		if (rc == RTNORM )	{	break;	}
		else if (rc == RTNONE || rc == RTCAN ) {	return; }
	}
	// user input
	while(1)  {
//-- by iknow... 2005.11.23 --//
		CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	set_var_int("OSMODE", 33);	

		while(1)  {
			//rc = ads_getpoint(start, "\n>> Next point [2,P] <*END*> :", end);
			rc = GetPoint(start, _T("\n다음점: "), end);  
			if ( rc == RTNORM )  {	break; }
		    else if ( rc == RTNONE || rc == RTCAN ) { 	return; }
		}

		// calculate 
		angle = ads_angle(start, end);
		//--------
		IntersPoint(Prev_start, Prev_end, start, end, 1, int_pt);//ads_inters
		if(Compare_Point_Empty(int_pt) != 0)
		{
            ads_polar(Prev_start,Prev_angle+DTR(90),iod_thick,p_s1);
            ads_polar(Prev_end,  Prev_angle+DTR(90),iod_thick,p_e1);
            ads_polar(start,angle+DTR(90),iod_thick,p_s2);
            ads_polar(end,  angle+DTR(90),iod_thick,p_e2);
		    if (ads_inters(p_s1, p_e1, p_s2, p_e2, 1, ptmp1)!=RTNORM){
		       if (ads_inters(p_s1, p_e1, p_s2, p_e2, 0, ptmp1)==RTNORM){
                  ads_polar(ptmp1,angle+DTR(90),10,ptmp2);
		          if (ads_inters(start, end, ptmp1, ptmp2, 0, pint)==RTNORM)
                     Cpoint(start, pint);
                  }
               }
		}//-------
		dist = ads_distance(start, end);
		moder = (int)(dist/(iod_thick*figure));  
		if (moder == 0)  moder = 1;
		son = (int)(iod_thick*figure);		
		son1 = (int)(-(iod_thick*figure));		
			
		// alternative source file	   
		//sprintf(File, "%s\\libr\\symb\\", acpxLocation());
		_stprintf(File, _T("%s\\symb\\"), acpxDataLocation(8)); // modified by lado        
		_tcscat(File, name);  

		// check toggle - expande
		if (_tcsicmp(RA_Explode, _T("1")) == 0)   
		{  // explode option on
//-- by iknow... 2005.11.23 --//
			CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//			set_var_int("OSMODE", 0);

			set_var_int(_T("PICKBOX"), 0);   

			com_rtstart(0, 0, 0, iod_thick, ((angle*180.0)/PI), 0);
		    ads_command(RTSTR, _T("insert"), RTSTR,File,  RTPOINT,start,     
			            RTSTR_R,s4,     RTSTR,_T(""),     
		    	        RTSTR_R,s5,     RTNONE); 
            com_rtsend();
		   if (moder != 1 )
		   {
			    com_rtstart(0, 0, 0, ((angle*180.0)/PI), 0, 0);
				ads_command(RTSTR,_T("snap"), RTSTR,_T("r"),  RTSTR,_T(""),    
					        RTSTR_R,s4,   RTNONE); 
				com_rtsend();

				if(((90 >= RTD(angle)) && (RTD(angle) >= 0)) || ((360 >= RTD(angle)) && (RTD(angle) > 270))) 
				{
					com_rtstart(moder, son, 0, 0, 0, 0); 
					ads_command(RTSTR,_T("array"), RTSTR,_T("l"), RTSTR,_T(""), RTSTR,_T("r"), RTSTR,_T("1"), //row    
   		       	      			RTSTR_S,s1 , RTSTR_S,s2, RTNONE);//colums
					com_rtsend();
				}
				else
				{
					com_rtstart(moder, son1, 0, 0, 0, 0);
					ads_command(RTSTR,_T("array"), RTSTR,_T("l"), RTSTR,_T(""), RTSTR,_T("r"), RTSTR,_T("1"), //row    
								RTSTR_S,s1, RTSTR_S,s2, RTNONE);//colums
					com_rtsend();
				}
				ads_command(RTSTR,_T("snap"), RTSTR,_T("r"), RTSTR,_T(""), RTSTR,_T("0"), RTNONE);    
				set_var_int(_T("PICKBOX"), 0);   
		  }
		}		   
		else if (_tcsicmp(RA_Explode, _T("0")) == 0)    
		{  // explode option off
//-- by iknow... 2005.11.23 --//
			CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//			set_var_int("OSMODE", 0);
			set_var_int(_T("PICKBOX"), 0);  


			if (acprIsLT())	//-- by iknow... 2005.5.17 --// refactoring...
				ladoMInsert(File, asPnt3d(start), iod_thick, angle, 1, 0, moder, son); // added by lado
			else
			{
				com_rtstart(moder, son, 0, iod_thick, ((angle*180.0)/PI), 0);
				ads_command(RTSTR,_T("minsert"),  RTSTR,File,   RTPOINT,start,    
					RTSTR_R,s4,       RTSTR,_T("") ,    RTSTR_R,s5/*angle*/,  
					RTSTR,_T("")/*row*//*colums*/,      RTSTR_S,s1/*row distance*/, 
					RTSTR_S,s2/*colums distance*/,  RTNONE);
				com_rtsend();
			}

			set_var_int(_T("PICKBOX"), 4);  
		}
		Cpoint(Prev_start, start);
		Cpoint(Prev_end, end);
		Cpoint(start, end);
		Prev_angle = angle;
	}
}

///////////////////////////////////////////////////////////////////////////////
// case 5
void box_hatch()
{
	int rc,chk=1;
	TCHAR hname[20]=_T("\0");  
	TCHAR set_lay[10]=_T("\0"), tmp[50];  
	ads_name ename;
	ads_point tspt,tept,prev_spt,prev_ept,tpt;
	//struct resbuf hpname;
	
	int tscale=50,tangle=0,tthick=0;
	ads_real ang;
	ads_point Prev_start = {0,0}, Prev_end = {0,0}, int_pt = {0,0}, tmp_pt = {0,0};
	ads_point start = {0,0}, end = {0,0};

//-- by iknow... 2005.11.23 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	set_var_int("OSMODE", 33);	

	// change layer
	//setlayer("C13");
	set_var_char(_T("CLAYER"), RA_Layer);  

    // user input
	//sprintf(tmp,"\n>> Wall thickness <%d> : ",(int)iod_thick);
	_stprintf(tmp,_T("\n벽 두께 <%d>: "),(int)iod_thick);  
	rc=ads_getint(tmp,&tthick);
	if(rc==RTNORM)
		iod_thick=tthick;
	else if(rc==RTCAN)
		return;

	//sprintf(tmp,"\n>> Enter hatch pattern name <%s> : ",hatch_name);
	_stprintf(tmp,_T("\n해치 패턴명 <%s>: "),hatch_name);  
	rc=ads_getstring(0,tmp,hname);
	if(rc==RTNORM && _tcscmp(hname,_T(""))!=0) 
		_tcscpy(hatch_name,_tcsupr(hname));  
	else if(rc==RTCAN)
		return;

	//sprintf(tmp,"\n>> Enter scale for pattern <%d> : ",scale);
	_stprintf(tmp,_T("\n해치 패턴 축척 <%d>: "),scale);  
	rc=ads_getint(tmp,&tscale);
	if(rc==RTNORM)
		scale=tscale;
	else if(rc==RTCAN)
		return;

	//sprintf(tmp,"\n>> Enter angle for pattern <%d> :",angle);
	_stprintf(tmp,_T("\n해치 패턴 각도 <%d>: "),angle);   
	rc=ads_getint(tmp,&tangle);
	if(rc==RTNORM)
		angle=tangle;
	else if(rc==RTCAN)
		return;

	//rc=ads_getpoint(NULL,"\n>> Start point [1,P] <*END*> :",start);
	rc=GetPoint(NULL,_T("\n시작점: "),start);   
	if(rc!=RTNORM)
		return;

	while (1)  {
//-- by iknow... 2005.11.23 --//
		CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//		set_var_int("OSMODE", 33);	

		//rc=ads_getpoint(start,"\n>> Next point [2.P] <*END*> :",end);
		rc=GetPoint(start,_T("\n다음점: "),end);   
		if(rc!=RTNORM)
			return;
	
	 	ang=ads_angle(start,end);

		if(chk){			
			ads_polar(start,ang+DTR(90),iod_thick,tspt);
			ads_polar(end,ang+DTR(90),iod_thick,tept);
			chk=0;
		}
		else{				
			switch(ComCheckSide(prev_spt,prev_ept,end)){
			case LSIDE:
				ads_polar(start,ang,iod_thick,tpt);
				ads_point_set(tpt,start);
				break;
			case RSIDE:
				ads_polar(start,ang+DTR(180),iod_thick,tpt);
				ads_point_set(tpt,start);
				break;
			}		
			ads_polar(start,ang+DTR(90),iod_thick,tspt);
			ads_polar(end,ang+DTR(90),iod_thick,tept);
		}

		ads_point_set(start,prev_spt);
		ads_point_set(end,prev_ept);

//-- by iknow... 2005.11.23 --//
		CpOsMode::GetPtr()->subMask(CpOsMode::kBITALL);
//		set_var_int("OSMODE",0);

		ads_command(RTSTR,_T("_.pline"),   
					RTPOINT,start,RTPOINT,end,RTPOINT,tept,RTPOINT,tspt,RTSTR,_T("_c"),RTNONE);   
		ads_entlast(ename);

		//com_rtstart(0, 0, 0, scale, angle, 0);
		//ads_command(RTSTR,"_.hatch",
		//			RTSTR,hatch_name,RTSTR_S,s4,RTSTR_S,s5,RTENAME,ename,RTSTR,"",RTNONE);
		//com_rtsend();
	
		// Eun code -------------------------------------------- 98.1.21
		// hatch의 scale,angle값이 오류...그래서 string 값으로 바꿨음...
		{
			TCHAR buf[10], buf1[10];  
		
			_itot(scale, buf, 10);  
			_itot(angle, buf1, 10);  

			ads_command(RTSTR,_T("_.hatch"),   
	//					RTSTR,hatch_name,RTSHORT,scale,RTSHORT,angle,RTENAME,ename,RTSTR,"",RTNONE);
						RTSTR,hatch_name,RTSTR,buf,RTSTR,buf1,RTENAME,ename,RTSTR,_T(""),RTNONE);  
		}
		ads_entdel(ename);
		// Eun code  ---------------------- 98.2.10
		// for R12
		ads_redraw(NULL, 0);

		ads_point_set(end,start);
	}	
}
 
///////////////////////////////////////////////////////////////////////////////
// ComCheckSide
short ComCheckSide(ads_point spt,ads_point ept,ads_point bpt)
{
	short ret;
	ads_real slope,dx,dy,yval;

	if(ComOneLine(spt,ept,bpt)) 
		return NOSIDE;

	dx=ept[X]-spt[X];
	dy=ept[Y]-spt[Y];
	slope=dy/dx;

	yval=slope*(bpt[X]-spt[X])+spt[Y];

	if(dx>0){
		if(yval>bpt[Y]) ret=RSIDE;
		else if(yval<bpt[Y]) ret=LSIDE;
		else ret=NOSIDE;
	}
	else if(dx<0){
		if(yval>bpt[Y]) ret=LSIDE;
		else if(yval<bpt[Y]) ret=RSIDE;
		else ret=NOSIDE;
	}
	else{
		if(dy>0){
			if(spt[X]>bpt[X]) ret=LSIDE;
			else if(spt[X]<bpt[X]) ret=RSIDE;
			else ret=NOSIDE;
		}
		else if(dy<0){
			if(spt[X]>bpt[X]) ret=RSIDE;
			else if(spt[X]<bpt[X]) ret=LSIDE;
			else ret=NOSIDE;
		}
		else
			ret=NOSIDE;
	}

	return ret;
}

///////////////////////////////////////////////////////////////////////////////
// ComOneLine
short ComOneLine(ads_point pt1,ads_point pt2,ads_point pt3)
{
	ads_real xx,yy,mu,delta;

	if(fabs(pt1[2]-pt2[2])<ERROR_LIMIT){
		if(fabs(pt1[2]-pt3[2])<ERROR_LIMIT){
			delta=(pt2[1]-pt1[1])/(pt2[0]-pt1[0]);
			yy=delta*(pt3[0]-pt1[0])+pt1[1];
			if(fabs(pt3[1]-yy)<ERROR_LIMIT) return 1;
			return 0;
		}
		else
			return 0;
	}
	else{
		mu=(pt1[2]-pt3[2])/(pt1[2]-pt2[2]);
		xx=pt1[0]-mu*(pt1[0]-pt2[0]);
		yy=pt1[1]-mu*(pt1[1]-pt2[1]);

		if((fabs(xx-pt3[0])<ERROR_LIMIT) && (fabs(yy-pt3[1])<ERROR_LIMIT))
			return 1;
		else
			return 0;
	}
}

///////////////////////////////////////////////////////////////////////////////
// case 6
// draw line left V
void openMark_leftV()
{
	int rc;
	//struct resbuf m_RALay;
    ads_point start, end, start1, end1, delta;	

//-- by iknow... 2005.11.23 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	set_var_int("OSMODE", 33);
	while(1)
	{
		//rc = ads_getpoint(NULL, "\n>> Pick hinge side conner [1,P]<*INT*> :", start);
		rc = GetPoint(NULL, _T("\nHinge 기준점: "), start);  
		if (rc != RTNORM)  {	return; }
		set_var_int(_T("ORTHOMODE"),0);  
		//rc = ads_getpoint(start, "\n>> Pick other side conner [2,P]<*INT*> :", end);
		rc = GetPoint(start, _T("\n다음점: "), end);  
		if (rc != RTNORM)  {	return; }
		set_var_int(_T("ORTHOMODE"),1);	  

		// change layer
		set_var_char(_T("CLAYER"), RA_Layer);//setlayer("C13");         

		// calculate point
		delta[0] = end[0] - start[0];
		delta[1] = end[1] - start[1];	

		start1[0] = start[0];
		start1[1] = start[1] + delta[1]/2;

		end1[0] = start[0] + delta[0];
		end1[1] = start[1];

//-- by iknow... 2005.11.23 --//
		//set_var_int("OSMODE", 0);
		//ads_command(RTSTR, "line", RTPOINT, start1, RTPOINT, end, RTSTR, "", 0);
		//ads_command(RTSTR, "line", RTPOINT, start1, RTPOINT, end1, RTSTR, "", 0);
		CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);
		ads_command(RTSTR, _T("line"), RTPOINT, start1, RTPOINT, end, RTSTR, _T(""), 0);  
		ads_command(RTSTR, _T("line"), RTPOINT, start1, RTPOINT, end1, RTSTR, _T(""), 0);  
		CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);
//
	}
}
	
///////////////////////////////////////////////////////////////////////////////
// case 7
// draw line under V
void openMark_underV()
{
	int rc;
    ads_point start, end, start1, end1, delta;	

//-- by iknow... 2005.11.23 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	set_var_int("OSMODE", 33);
	while(1)
	{	
		
		//rc = ads_getpoint(NULL, "\n>> Pick hinge side conner [1,P] <*INT*> : ", start);
		rc = GetPoint(NULL, _T("\nHinge 기준점: "), start);  
		if ( rc != RTNORM )
		{
			return; 
		}
		set_var_int(_T("ORTHOMODE"),0);  
        //rc = ads_getpoint(start, "\n>> Pick other side conner [2,P] <*INT*> : ", end);
		rc = GetPoint(start, _T("\n다음점: "), end);  
		if ( rc != RTNORM )
		{
			return; 
		}
		set_var_int(_T("ORTHOMODE"),1);	  

		// change layer
		set_var_char(_T("CLAYER"), RA_Layer);//setlayer("C13");           
	
		// calculate point
		delta[0] = end[0] - start[0];
		delta[1] = end[1] - start[1];	

		start1[0] = start[0] + delta[0]/2;
		start1[1] = start[1];

		end1[0] = start[0];
		end1[1] = end[1];

//-- by iknow... 2005.11.23 --//
		//set_var_int("OSMODE", 0);
		//ads_command(RTSTR, "line", RTPOINT, start1, RTPOINT, end, RTSTR, "", 0);
		//ads_command(RTSTR, "line", RTPOINT, start1, RTPOINT, end1, RTSTR, "", 0);
		CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);
		ads_command(RTSTR, _T("line"), RTPOINT, start1, RTPOINT, end, RTSTR, _T(""), 0);  
		ads_command(RTSTR, _T("line"), RTPOINT, start1, RTPOINT, end1, RTSTR, _T(""), 0);  
		CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);
//
  	}
}

///////////////////////////////////////////////////////////////////////////////
// case 8
// draw line cross
void openMark_cross()
{
	
	int rc;
    ads_point start, end, start1, end1, delta;	

//-- by iknow... 2005.11.23 --//
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
//	set_var_int("OSMODE", 33);	
	while(1)
	{
		//rc = ads_getpoint(NULL, "\n>> Pick hinge side conner [1,P] <*INT*> : ", start);
		rc = GetPoint(NULL, _T("\nHinge 기준점: "), start);  
		if ( rc != RTNORM )
		{
			return; 
		}
		set_var_int(_T("ORTHOMODE"),0);  
        //rc = ads_getpoint(start, "\n>> Pick other side conner [2,P] <*INT*> : ", end);
		rc = GetPoint(start, _T("\n다음점: "), end);  
		if ( rc != RTNORM )
		{
			return; 
		}
		set_var_int(_T("ORTHOMODE"),1);  

		// change layer
		set_var_char(_T("CLAYER"), RA_Layer);//setlayer("C13");   

		// calculate point
		delta[0] = end[0] - start[0];
		delta[1] = end[1] - start[1];	

		start1[0] = start[0] + delta[0];
		start1[1] = start[1];

		end1[0] = start[0];
		end1[1] = end[1];

//-- by iknow... 2005.11.23 --//
		//set_var_int("OSMODE", 0);
		//ads_command(RTSTR, "line", RTPOINT, start,  RTPOINT, end,  RTSTR, "", 0);
		//ads_command(RTSTR, "line", RTPOINT, start1, RTPOINT, end1, RTSTR, "", 0);
		CpOsMode::GetPtr()->addMask(CpOsMode::kMODEOFF);
		ads_command(RTSTR, _T("line"), RTPOINT, start,  RTPOINT, end,  RTSTR, _T(""), 0);  
		ads_command(RTSTR, _T("line"), RTPOINT, start1, RTPOINT, end1, RTSTR, _T(""), 0);  
		CpOsMode::GetPtr()->subMask(CpOsMode::kMODEOFF);
//
	}
}

int Compare_Point_Empty(ads_point pt)
{
	if(pt[0] <= 0.0 && pt[1] <= 0.0 && pt[2] <= 0.0 )
	{		return 0;	}
	else	{	return 1;	}
}

void IODPatternDraw(int nPattern)
{
	int nOptionCode = 0;
	int nResult = 0;
	TCHAR kwd[131] = {'\0',};
	TCHAR message[50] = _T("");


	CRegistry reg;
	CString strRegPath=acpxProductKey() + _T("\\IOD");	
	if(reg.VerifyKey(HKEY_CURRENT_USER, strRegPath)){
		reg.Open(HKEY_CURRENT_USER, strRegPath);		
	}else{
		reg.CreateKey(HKEY_CURRENT_USER, strRegPath);	
		reg.WriteValue(_T("OptionCode"), nOptionCode);
	}

	CString strMsg;
	CStringArray strOpt;
	strOpt.Add(_T("중간"));
	strOpt.Add(_T("하단"));
	strOpt.Add(_T("상단"));	
	acedInitGet(NULL, _T("Lower Middle Upper")); 
	// 패턴 그리기 옵션 입력받음
	while(true)
	{
		reg.ReadValue(_T("OptionCode"), nOptionCode);
		strMsg.Format(_T("\n작도 기준 선택 [하단(L)/중간(M)/상단(U)]<%s>: "), strOpt[nOptionCode]);
		nResult = acedGetKword(strMsg, kwd);
		if (nResult == RTCAN || nResult == RTERROR)	return;
		if (nResult == RTNONE) 
		{
			//nOptionCode = 0;
			break;
		}
		else
		{
			if( _tcscmp(kwd, _T("Lower")) == 0 )
			{
				nOptionCode = 1;
				break;
			}
			else if( _tcsicmp(kwd, _T("Upper")) == 0 )
			{
				nOptionCode = 2;
				break;
			}
			else if( _tcsicmp(kwd, _T("Middle")) == 0 )
			{
				nOptionCode = 0;
				break;
			}
			else
				acutPrintf(_T("\n* 지원되지 않는 옵션입니다 *"));
		}
	}
	
	reg.WriteValue(_T("OptionCode"), nOptionCode);
	
	_stprintf(message, _T("\n단열재 두께 <%d>: "), (int)iod_thick);    
	acutPrintf(message);

	nResult = acedGetInt(NULL, &iod_thick);

	if (nResult == RTNONE )	
		nResult = RTNORM;
	else if (nResult == RTCAN || nResult == RTERROR )
		return;

	set_var_char(_T("CLAYER"), RA_Layer); 
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);

	ads_point startPT = {0,0};
	ads_point endPT   = {0,0};
	// 최초 시작점을 하나 입력받는다
	while(true) 
	{
		nResult = GetPoint(NULL, _T("\n시작점: "), startPT);  
		if (nResult == RTNORM )	
			break;
		else if (nResult == RTNONE || nResult == RTCAN )
			return;
	}
	// 다음점들을 반복적으로 이어서 받는다
	while(true)
	{
		CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);

		while(true)
		{
			nResult = GetPoint(startPT, _T("\n다음점: "), endPT);

			if ( nResult == RTNORM )
				break;
			else if ( nResult == RTNONE || nResult == RTCAN ) 
				return;
		}
		// 패턴 번호에 따라 적당한 모양을 그려준다
		switch(nPattern)
		{
		case 0:
			DrawPattern1(nOptionCode, startPT, endPT, iod_thick);
			break;
		case 1:
			DrawPattern2(nOptionCode, startPT, endPT, iod_thick);
			break;
		case 2:
			DrawPattern3(nOptionCode, startPT, endPT, iod_thick);
			break;
		case 3:
			DrawPattern4(nOptionCode, startPT, endPT, iod_thick);
			break;
		case 4:
			DrawPattern5(nOptionCode, startPT, endPT, iod_thick);
			break;
		default:
			return;
		}
		// 다음 그리기를 위해 시작점을 끝점으로 바꿔준다
		ads_point_set(endPT,startPT);
	}
}
//[20120816]JGKang_IOD 1번 패턴 작도 함수 / 50 -> 48.35
void DrawPattern1(int nOption, ads_point startPT, ads_point endPT, int nThick)
{
	double  dBulge     = 1.34;
	double  dFigure    = 0.38;
	double  dAngle     = acutAngle(startPT, endPT);
	double  dLen       = acutDistance(startPT, endPT);
		
	double  dPatWidth  = CalcPatternWidth(dLen, nThick, dFigure);
	ads_point ptRes    = {0,0,0};
	AcGePoint2d   rPT;
	AcGePoint2d   sPT  = asPnt2d(startPT); 
	AcGePoint2d   ePT  = asPnt2d(endPT);
	AcDbPolyline* patternLine = new AcDbPolyline();

	double dfrontMargin = 0.00754850746 * (double)nThick;
	
	if( nOption == 0 )
	{	
		acutPolar(startPT, dAngle+DTR(270), ((double)nThick * 0.2655), ptRes);
	}
	else if( nOption == 1 )
	{
		acutPolar(startPT, dAngle+DTR(270), ((double)nThick * 0.7655), ptRes);
	}
	else if( nOption == 2 )
	{
		acutPolar(startPT, dAngle+DTR(90), (double)nThick * 0.2345, ptRes);
	}
	else
	{
		patternLine->close();
		delete patternLine;
		return;
	}



	// 패턴 반복 횟수 계산
	int nPatternCount = CalcPatternCount(dLen, nThick, dFigure);
	//double dLine = ((0.52 * 0.531) / 0.4981) * (double)nThick;

	double dLine = ((5200.0 * 5310.0) / 4980.7) * (double)(nThick);
	dLine = dLine / 10000;

	// 반복 횟수 x 정점 갯수
	for(int i=0; i < nPatternCount*5; i+=5)
	{
		// dFrontMargin 만큼 StartPT 에서 이동해서 시작
		if (i == 0) acutPolar(ptRes, dAngle, dfrontMargin, ptRes);

		if (PatternBroker(patternLine, i, ptRes, 0, 0, dBulge, ptRes, startPT, dLen) == 0)	break;
		if (PatternBroker(patternLine, i+1, ptRes, 0.35 * nThick, dAngle, 0, ptRes, startPT, dLen) == 0)	break;
		if (PatternBroker(patternLine, i+2, ptRes, dLine, dAngle+DTR(106.70), -dBulge, ptRes, startPT, dLen) == 0)	break;
		if (PatternBroker(patternLine, i+3, ptRes, 0.35 * nThick, dAngle, 0, ptRes, startPT, dLen) == 0)	break;
		if (PatternBroker(patternLine, i+4, ptRes, dLine, dAngle+DTR(253.30), 0, ptRes, startPT, dLen) == 0)	break;



		/*PatternBroker(patternLine, i + 1, ptRes, 0.35 * nThick, dAngle, 0, ptRes);
		PatternBroker(patternLine, i + 2, ptRes, 0.52 * nThick, dAngle + DTR(106.70), -dBulge, ptRes);
		PatternBroker(patternLine, i + 3, ptRes, 0.35 * nThick, dAngle, 0, ptRes);
		PatternBroker(patternLine, i + 4, ptRes, 0.52 * nThick, dAngle + DTR(253.30), 0, ptRes);*/
	}

	postToDb(patternLine);
	patternLine->close();
}
//[20120816]JGKang_IOD 1번 패턴 작도 함수	/ 50 -> 49.5
void DrawPattern2(int nOption, ads_point startPT, ads_point endPT, int nThick)
{
	double  dBulge1    = 1.1728;
	double  dBulge2    = 0.9956;
	double  dFigure    = 0.32;
	double  dAngle     = acutAngle(startPT, endPT);
	double  dLen       = acutDistance(startPT, endPT);
	double  dPatWidth  = CalcPatternWidth(dLen, nThick, dFigure);
	ads_point ptRes    = {0,0,0};
	AcGePoint2d   rPT;
	AcGePoint2d   sPT  = asPnt2d(startPT);
	AcGePoint2d   ePT  = asPnt2d(endPT);
	AcDbPolyline* patternLine = new AcDbPolyline();

	if( nOption == 0 )
	{
		//ptRes[0] = startPT[0];
		//ptRes[1] = startPT[1];
		//ptRes[2] = startPT[2];
		acutPolar(startPT, dAngle+DTR(270), (double)nThick * 0.324820464405, ptRes);
	}
	else if( nOption == 1 )
	{
		acutPolar(startPT, dAngle+DTR(270), (double)nThick * 0.80996396356, ptRes);
	}
	else if( nOption == 2 )
	{
		acutPolar(startPT, dAngle+DTR(90), (double)nThick * 0.17506524145, ptRes);
	}
	else
	{
		patternLine->close();
		delete patternLine;
		return;
	}

	double dfrontMargin = 0.07997131456 * (double)nThick;


	// 패턴 반복 횟수 계산
	int nPatternCount = CalcPatternCount(dLen, nThick, dFigure);
	// 반복 횟수 x 정점 갯수
	for(int i=0; i < nPatternCount*5; i+=5)
	{
		// 시작 지점에서 벡터 각도로 20 떨어진 지점을 시작점으로 지정함
		if (i == 0)	acutPolar(ptRes, dAngle, dfrontMargin, ptRes);
		PatternBroker(patternLine, i, ptRes, 0, 0, 0, ptRes, startPT, dLen);
		PatternBroker(patternLine, i+1, ptRes, 0.6929 * nThick, dAngle+(DTR(69.73)), dBulge1, ptRes, startPT, dLen);
		PatternBroker(patternLine, i+2, ptRes, 0.3160 * nThick, dAngle+(DTR(189.09)), 0, ptRes, startPT, dLen);
		PatternBroker(patternLine, i+3, ptRes, 0.6342 * nThick, dAngle+(DTR(276.52)), dBulge2, ptRes, startPT, dLen);
		PatternBroker(patternLine, i+4, ptRes, 0.3214 * nThick, dAngle+(DTR(5.36)), 0, ptRes, startPT, dLen);
	}
	postToDb(patternLine);
	patternLine->close();
}
//[20120817]JGKang_IOD 3번 패턴 작도 함수
void DrawPattern3(int nOption, ads_point startPT, ads_point endPT, int nThick)
{
	double  dBulge     = 0.7144;
	double  dFigure    = 0.6;
	double  dAngle     = acutAngle(startPT, endPT);
	double  dLen       = acutDistance(startPT, endPT);
	double  dPatWidth  = CalcPatternWidth(dLen, nThick, dFigure);
	ads_point ptRes    = {0,0,0};
	AcGePoint2d   rPT;
	AcGePoint2d   sPT  = asPnt2d(startPT);
	AcGePoint2d   ePT  = asPnt2d(endPT);
	AcDbPolyline* patternLine = new AcDbPolyline();

	if( nOption == 0 )
	{
		acutPolar(startPT, dAngle+DTR(270), nThick * 0.5, ptRes);
	}
	else if( nOption == 1 )
	{
		acutPolar(startPT, dAngle+DTR(270), nThick, ptRes);
	}
	else if( nOption == 2 )
	{
		ptRes[0] = startPT[0];
		ptRes[1] = startPT[1];
		ptRes[2] = startPT[2];
	}
	else
	{
		patternLine->close();
		delete patternLine;
		return;
	}
	// 패턴 반복 횟수 계산
	int nPatternCount = CalcPatternCount(dLen, nThick, dFigure);
	// 반복 횟수 x 정점 갯수
	for(int i=0; i < nPatternCount*5; i+=5)
	{
		PatternBroker(patternLine, i, ptRes, 0, 0, dBulge, ptRes);
		PatternBroker(patternLine, i+1, ptRes, 0.5220 * nThick, dAngle+(DTR(73.30)), -dBulge, ptRes);
		PatternBroker(patternLine, i+2, ptRes, 0.5220 * nThick, dAngle+(DTR(73.30)), -dBulge, ptRes);
		PatternBroker(patternLine, i+3, ptRes, 0.5220 * nThick, dAngle+(DTR(286.70)), dBulge, ptRes);
		PatternBroker(patternLine, i+4, ptRes, 0.5220 * nThick, dAngle+(DTR(286.70)), 0, ptRes);
	}
	postToDb(patternLine);
	patternLine->close();
}
//[20120817]JGKang_IOD 4번 패턴 작도 함수
void DrawPattern4(int nOption, ads_point startPT, ads_point endPT, int nThick)
{
	double  dBulge1    = 0.64575131;
	double  dBulge2    = 2.15;
	double  dFigure    = 0.9;
	double  dAngle     = acutAngle(startPT, endPT);
	double  dLen       = acutDistance(startPT, endPT);
	double  dPatWidth  = CalcPatternWidth(dLen, nThick, dFigure);
	ads_point ptRes    = {0,0,0};
	AcGePoint2d   rPT;
	AcGePoint2d   sPT  = asPnt2d(startPT);
	AcGePoint2d   ePT  = asPnt2d(endPT);
	AcDbPolyline* patternLine = new AcDbPolyline();

	if( nOption == 0 )
	{
		acutPolar(startPT, dAngle+DTR(270), nThick * 0.5, ptRes);
	}
	else if( nOption == 1 )
	{
		acutPolar(startPT, dAngle+DTR(270), nThick, ptRes);
	}
	else if( nOption == 2 )
	{
		ptRes[0] = startPT[0];
		ptRes[1] = startPT[1];
		ptRes[2] = startPT[2];
	}
	else
	{
		patternLine->close();
		delete patternLine;
		return;
	}
	// 패턴 반복 횟수 계산
	int nPatternCount = CalcPatternCount(dLen, nThick, dFigure);
	// 반복 횟수 x 정점 갯수
	for(int i=0; i < nPatternCount*4; i+=4)
	{
		PatternBroker(patternLine, i, ptRes, 0, 0, dBulge1, ptRes);
		PatternBroker(patternLine, i+1, ptRes, 0.55238656 * nThick, dAngle+(DTR(65.70)), -dBulge2, ptRes);
		//PatternBroker(patternLine, i+2, ptRes, 0.44545455 * nThick, dAngle, dBulge1, ptRes);
		//PatternBroker(patternLine, i + 2, ptRes, 0.46189990 * nThick, dAngle, dBulge1, ptRes);
		PatternBroker(patternLine, i + 2, ptRes, 0.461909841152 * nThick, dAngle, dBulge1, ptRes);
		PatternBroker(patternLine, i+3, ptRes, 0.55238656 * nThick, dAngle+(DTR(294.30)), 0, ptRes);
	}
	postToDb(patternLine);
	patternLine->close();
}
//[20120817]JGKang_IOD 5번 패턴 작도 함수
void DrawPattern5(int nOption, ads_point startPT, ads_point endPT, int nThick)
{
	double  dBulge1    = 0.5405;
	double  dBulge2    = 1.5494;
	double  dFigure    = 1.3;
	double  dAngle     = acutAngle(startPT, endPT);
	double  dLen       = acutDistance(startPT, endPT);
	double  dPatWidth  = CalcPatternWidth(dLen, nThick, dFigure);
	ads_point ptRes    = {0,0,0};
	AcGePoint2d   rPT;
	AcGePoint2d   sPT  = asPnt2d(startPT);
	AcGePoint2d   ePT  = asPnt2d(endPT);
	AcDbPolyline* patternLine = new AcDbPolyline();

	if( nOption == 0 )
	{
		acutPolar(startPT, dAngle+DTR(270), nThick * 0.5, ptRes);
	}
	else if( nOption == 1 )
	{
		acutPolar(startPT, dAngle+DTR(270), nThick, ptRes);
	}
	else if( nOption == 2 )
	{
		ptRes[0] = startPT[0];
		ptRes[1] = startPT[1];
		ptRes[2] = startPT[2];
	}
	else
	{
		patternLine->close();
		delete patternLine;
		return;
	}
	// 패턴 반복 횟수 계산
	int nPatternCount = CalcPatternCount(dLen, nThick, dFigure);
	// 반복 횟수 x 정점 갯수
	for(int i=0; i < nPatternCount*4; i+=4)
	{
		PatternBroker(patternLine, i, ptRes, 0, 0, dBulge1, ptRes);
		PatternBroker(patternLine, i+1, ptRes, 0.5975 * nThick, dAngle+(DTR(56.78)), -dBulge2, ptRes);
		PatternBroker(patternLine, i+2, ptRes, 0.6452 * nThick, dAngle, dBulge1, ptRes);
		PatternBroker(patternLine, i+3, ptRes, 0.5975 * nThick, dAngle+(DTR(303.22)), 0, ptRes);
	}
	postToDb(patternLine);
	patternLine->close();
}
//[20120816]JGKnag_IOD 패턴의 반복횟수를 구해준다
int CalcPatternCount(double dLineLen, double nThick, double dFigure)
{
	return static_cast<int>(dLineLen/(nThick * dFigure));
}
//[20120816]JGKang_IOD 패턴 하나의 넓이를 구해주는 함수 (공통)
int CalcPatternWidth(double dLineLen, double nThick, double dFigure)
{
	return static_cast<int>(nThick * dFigure);
}
//[20120816]JGKang_IOD 패턴 PLINE 정점을 추가할 때 사용하는 함수 (공통)
int PatternBroker(AcDbPolyline* pLine, int vertextNum, ads_point startPT, 
	               ads_real dist, ads_real angle, ads_real dBulge, ads_point lastPT, ads_point beginPT, ads_real dLen)
{
	ads_point   ptRes = {0,0,0};
	AcGePoint2d rPT;
	// 길이가 0으로 전달되면 패턴 시작점으로 간주한다
	if( dist == 0 )
	{
		pLine->addVertexAt(vertextNum, asPnt2d(startPT), dBulge);
		rPT.x = startPT[0];
		rPT.y = startPT[1];
	}
	else
	{
		acutPolar(startPT, angle, dist, ptRes);
		
		if (beginPT != NULL)
		{
			ads_real tmpDist = acutDistance(beginPT, ptRes);
			if (tmpDist > dLen)
				return 0;
		}

		rPT = asPnt2d(ptRes);
		pLine->addVertexAt(vertextNum, rPT, dBulge);
	}

	if( lastPT != NULL )
	{
		lastPT[0] = rPT.x;
		lastPT[1] = rPT.y;
		lastPT[2] = 0;
	}

	return 1;
}