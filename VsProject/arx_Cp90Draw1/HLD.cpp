#include "stdafx.h"
//#include "rxLib.h" // blocked by lado
//--------------------------------------------------------------------------------//
// 
// 	HLD(Hidden Line Draw)			96. 7. 16
// 
// -------------------------------------------------------------------------------//

//#include "header.h" // blocked by lado
#include "aced.h" // added by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpCoVariable.h" // added by lado
//#include "CpVersion.h" //added by lado
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "swlock.h"

#include "hld.h"


void hld()
{
	ads_printf(_T("\n>> Hidden Line Draw")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	int ret;

	//cpads_init();
	set_var_int(_T("CMDECHO"),0); // modified by lado  

    ret = hld_getDCL();
    if(ret)
	{
		// begin-lado
		CpCoVariable varLIN(_T("StartUp\\LineTypeFile")); 
		TCHAR path[_MAX_PATH]; 
		_stprintf(path, _T("%s\\%s"), acpxDataLocation(4), (const TCHAR*)varLIN); 

		Acad::ErrorStatus es;
		es = acdbCurDwg()->loadLineTypeFile(_T("HID"), path); 
		if (es != Acad::eOk && es != Acad::eDuplicateRecordName) { // 이미 등록되 있는 라인타입..eDuplicateRecordName
			ads_printf(_T("\n<*ERROR*> 선유형 파일 이름이 유효하지 않습니다")); 
			ads_retvoid();
			return;
		}
		// end-lado

		switch(HLD_Flag)
		{
			case 0: hline1();
					break;
			case 1: hline2();
					break;
			case 2: hline3();
					break;
			case 3: hline4();
					break;
			case 4: hline5();
					break;
			case 5: hline6();
					break;
			default:break;
		}
	}
//	cpads_reco(); // blocked by lado
    ads_retvoid();
}

int hld_getDCL()
{
    int dcl_id;
    ads_hdlg dbopenmark;

	TCHAR str[_MAX_PATH]; 
	SearchDCLPath(_T("hline.dcl"), str); 
	if (ads_load_dialog(str, &dcl_id) != RTNORM) 		// modify by iknow - 2003/01/07	
//	if(ads_load_dialog(SearchDCLPath("hline.dcl"), &dcl_id) != RTNORM)	
		return 0;	
    
	if ( ads_new_dialog(_T("hline"), dcl_id, NULLCB, &dbopenmark) != RTNORM) 
    {
		ads_unload_dialog(dcl_id);
        ads_fail(_T("Unable to initialize dialogue box called  openmark.dcl\n"));
        return 0;
    }

    //ads_rtos(cu_ltscl.resval.rreal,2,0,hld_LtScale);
	_tcscpy(Tmp_LtScale, hld_LtScale);         
	
	_stprintf(Tmp_LtScale, _T("%s"), hld_LtScale);

    if(_tcsicmp(hld_layer,_T("\0")) == 0)
      //strcpy(hld_layer,cu_ola.resval.rstring);
	{// begin-lado
		struct resbuf rb;
		if (ads_getvar(_T("CLAYER"), &rb) == RTNORM) { 
			_tcscpy(hld_layer, rb.resval.rstring); 
			free(rb.resval.rstring);
		}
	}// end-lado

    // slide 
    c_sld_image(dbopenmark, _T("hline1"), _T("CADP1(hline1)")); 
    c_sld_image(dbopenmark, _T("hline2"), _T("CADP1(hline2)")); 
    c_sld_image(dbopenmark, _T("hline3"), _T("CADP1(hline3)")); 
    c_sld_image(dbopenmark, _T("hline4"), _T("CADP1(hline4)")); 
    c_sld_image(dbopenmark, _T("hline5"), _T("CADP1(hline5)")); 
    c_sld_image(dbopenmark, _T("hline6"), _T("CADP1(hline6)")); 

    ads_set_tile(dbopenmark, _T("ll"), hld_LtScale);
    ads_set_tile(dbopenmark, _T("ss_txt"), hld_layer);

    //if(HLD_Flag1!=-1)
    //{
        ads_mode_tile(dbopenmark, Key_Name[HLD_Flag], 4);
        HLD_Flag1 = HLD_Flag;
    //}
	//else
    //    ads_mode_tile(dbopenmark, Key_Name[0], 4);

    ads_action_tile(dbopenmark, _T("ll"), dcl_edit);    // ltscale editbox
    ads_action_tile(dbopenmark, _T("hline1"), dcl_hline1);
    ads_action_tile(dbopenmark, _T("hline2"), dcl_hline2);
    ads_action_tile(dbopenmark, _T("hline3"), dcl_hline3);
    ads_action_tile(dbopenmark, _T("hline4"), dcl_hline4);
    ads_action_tile(dbopenmark, _T("hline5"), dcl_hline5);
    ads_action_tile(dbopenmark, _T("hline6"), dcl_hline6);
    ads_action_tile(dbopenmark, _T("ss"), dcl_layer);

    ads_action_tile(dbopenmark, _T("accept"), accept_OK);
    ads_action_tile(dbopenmark, _T("cancel"), hld_CANCEL);
    ads_start_dialog(dbopenmark, &dbstatus);
    ads_unload_dialog(dcl_id);
    return dbstatus;
}
static void CALLB accept_OK(ads_callback_packet* cpkt)
{
	/*if(atoi(Tmp_LtScale) <= 0)
	{
		ads_alert("\n Linetype scale value is zero and less.");
		return;
	}*/
    _tcscpy(hld_LtScale, Tmp_LtScale);
    HLD_Flag = HLD_Flag1;
    ads_done_dialog(cpkt->dialog, DLGOK);
}
static void CALLB hld_CANCEL(ads_callback_packet* cpkt)
{
    _tcscpy(Tmp_LtScale, hld_LtScale);
	HLD_Flag1 = HLD_Flag;
    ads_done_dialog(cpkt->dialog, 0);
}


static void CALLB dcl_hline1(ads_callback_packet *cpkt)
{
    if(HLD_Flag1!=-1)     ads_mode_tile(cpkt->dialog, Key_Name[HLD_Flag1], 4);
    ads_mode_tile(cpkt->dialog, _T("hline1"), 4);   
 
        HLD_Flag1 = 0;  //HLD_Flag1 = HLD_Flag;
}   
static void CALLB dcl_hline2(ads_callback_packet *cpkt)
{
    if(HLD_Flag1!=-1)     ads_mode_tile(cpkt->dialog, Key_Name[HLD_Flag1], 4);
    ads_mode_tile(cpkt->dialog, _T("hline2"), 4);   

	HLD_Flag1 = 1;   //HLD_Flag1 = HLD_Flag;
}   
static void CALLB dcl_hline3(ads_callback_packet *cpkt)
{
    if(HLD_Flag1!=-1)     ads_mode_tile(cpkt->dialog, Key_Name[HLD_Flag1], 4);
    ads_mode_tile(cpkt->dialog, _T("hline3"), 4);   

	HLD_Flag1 = 2;   //HLD_Flag1 = HLD_Flag;
}   
static void CALLB dcl_hline4(ads_callback_packet *cpkt)
{
    if(HLD_Flag1!=-1)     ads_mode_tile(cpkt->dialog, Key_Name[HLD_Flag1], 4);
    ads_mode_tile(cpkt->dialog, _T("hline4"), 4);   

	HLD_Flag1 = 3;   //HLD_Flag1 = HLD_Flag;
}   
static void CALLB dcl_hline5(ads_callback_packet *cpkt)
{
    if(HLD_Flag1!=-1)     ads_mode_tile(cpkt->dialog, Key_Name[HLD_Flag1], 4);
    ads_mode_tile(cpkt->dialog, _T("hline5"), 4);   

	HLD_Flag1 = 4;   //HLD_Flag1 = HLD_Flag;
}   
static void CALLB dcl_hline6(ads_callback_packet *cpkt)
{
    if(HLD_Flag1!=-1)     ads_mode_tile(cpkt->dialog, Key_Name[HLD_Flag1], 4);
    ads_mode_tile(cpkt->dialog, _T("hline6"), 4);   

	HLD_Flag1 = 5;   //HLD_Flag1 = HLD_Flag;
}   
static void CALLB dcl_edit(ads_callback_packet *cpkt)
{
	_tcscpy(Tmp_LtScale,cpkt->value);
    ads_set_tile(cpkt->dialog, _T("ll"), Tmp_LtScale);
}

static void CALLB dcl_layer(ads_callback_packet *cpkt)
{
    get_layer(_T("LAYER"), hld_layer,_T("S"));
    _tcscpy(hld_layer, CommonTable[GetLayerPos].List);
    ads_set_tile(cpkt->dialog,_T("ss_txt"),hld_layer);
}

void hline1()
{
//	char *temp;
	TCHAR temp[50];	// modified by iknow.     

    ads_point start, end;
    int ck;

    //_MSGTable(778);
	//ck = ads_getpoint(NULL, MsgBUF, start);   //"\n>> Start fence point [1,P] :"
	ck = GetPoint(NULL, _T("\n시작점: "), start);   
    if(ck == RTNONE)
    {
        hld();
        return;
    }
    if(ck != RTNORM)   return;
    
    while(1)
    {
        //_MSGTable(529);
		//ck = ads_getpoint(start, MsgBUF, end);   //"\n>> Next point [2,P] :"
		ck = GetPoint(start, _T("\n다음점: "), end); 
        if(ck != RTNORM)     return;
    
        // draw line
//		temp = Get_Current_LayerName();		// modified by iknow.
		VarGetString(_T("CLAYER"), temp);
        set_var_char(_T("CLAYER"), hld_layer);

		int nMode;
		get_var_int(_T("OSMODE"), nMode); // added by lado  
        set_var_int(_T("OSMODE"), 0);

        ads_command(RTSTR, _T("line"), RTPOINT, start, RTPOINT, end, RTSTR, _T(""), 0);		
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();

        set_var_char(_T("CLAYER"), temp);
		set_var_int(_T("OSMODE"), nMode); // added by lado   

        Cpoint(start, end);
    }
}

void hline2()
{
    ads_point start, hor, ver;  
    ads_point Pt1, Pt2, Pt3, Pt4;
    int ck;
//	char *temp;
	TCHAR temp[50];		// modified by iknow.     
    
    while(1)
    {
        //_MSGTable(429);
		//ck = ads_getpoint(NULL, MsgBUF, start);  //"\n>> First point of pbox [1,P] :"
		ck = GetPoint(NULL, _T("\n시작점: "), start);
        if(ck==RTNONE)
        {
            hld();
            return;
        }
        if(ck!=RTNORM)    return;

        //_MSGTable(444);
		//ck = ads_getpoint(start, MsgBUF, hor);  //"\n>> Horizontal distance [2,P] :"
		ck = GetPoint(start, _T("\n수평거리: "), hor);
        if(ck!=RTNORM)    return;

        //_MSGTable(831);
		//ck = ads_getpoint(start, MsgBUF, ver);   //"\n>> Vertical distance [2,P] :"
		ck = GetPoint(start, _T("\n수직거리: "), ver);
        if(ck!=RTNORM)    return;

        Pt1[0] = start[0];
        Pt1[1] = start[1];
        Pt2[0]  = hor[0];
        Pt2[1]  = hor[1];
        Pt4[0] = ver[0];
        Pt4[1] = ver[1];
        Pt3[0] = hor[0];
        Pt3[1] = ver[1];


//		temp = Get_Current_LayerName();		// modified by iknow.
		VarGetString(_T("CLAYER"), temp);

        set_var_char(_T("CLAYER"), hld_layer);

        // draw pLine
        ads_command(RTSTR,_T("pline"),RTPOINT,Pt1,RTPOINT,Pt2,RTPOINT,Pt3,RTPOINT,Pt4,RTSTR,_T("C"),RTNONE);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
        
        set_var_char(_T("CLAYER"), temp);
    }
}

void hline3()
{
    ads_point start, second;    
    ads_point Pt1, Pt2, Pt3, Pt4;
//	char *temp;		// modified by iknow.
	TCHAR temp[50];	

    int ck;
    while(1)
    {
        //_MSGTable(421);
		//ck = ads_getpoint(NULL, MsgBUF, start); // "\n>> First corner of rectangle [1,P] :"
		ck = GetPoint(NULL, _T("\n시작점: "), start);
        if(ck == RTNONE)
        {
            hld();
            return;
        }
        if(ck != RTNORM)    return;

        ads_command(RTSTR, _T("ortho"), RTSTR,_T("off"),RTNONE);
        
		//_MSGTable(669);
		//ck = ads_getcorner(start, MsgBUF, second); // "\n>> Second corner of rectangle [2,P] :"
		ck = GetCorner(start, _T("\n다음점: "), second);
        if(ck != RTNORM)
        {
            ads_command(RTSTR, _T("ortho"), RTSTR,_T("on"),RTNONE);
            return;
        }
        ads_command(RTSTR, _T("ortho"), RTSTR,_T("on"),RTNONE);


        Cpoint(Pt1, start);
        Cpoint(Pt3, second);
        Pt2[0] = second[0];
        Pt2[1] = start[1];
        Pt4[0] = start[0];
        Pt4[1] = second[1];

        // draw pLine
//		temp = Get_Current_LayerName();		// modified by iknow.
		VarGetString(_T("CLAYER"), temp);
        set_var_char(_T("CLAYER"), hld_layer);

		int nMode;
		get_var_int(_T("OSMODE"), nMode); // added by lado  
        set_var_int(_T("OSMODE"), 0);

        ads_command(RTSTR, _T("line"), RTPOINT, Pt1, RTPOINT, Pt2, RTSTR, _T(""), 0);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
        ads_command(RTSTR, _T("line"), RTPOINT, Pt2, RTPOINT, Pt3, RTSTR, _T(""), 0);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
        ads_command(RTSTR, _T("line"), RTPOINT, Pt3, RTPOINT, Pt4, RTSTR, _T(""), 0);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
        ads_command(RTSTR, _T("line"), RTPOINT, Pt4, RTPOINT, Pt1, RTSTR, _T(""), 0);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();

        set_var_char(_T("CLAYER"), temp); 
		set_var_int(_T("OSMODE"), nMode); // added by lado     
    }
}

void hline4()
{
    int rc,ret;
    ads_point start, second, pint;    
    int ck;
    int fillet = 0;
//	char *temp;
    TCHAR temp[50];		// modified by iknow.       


	ads_real ang,angp,angm;
	ads_point Pt1, Pt2, Pt3, Pt4;
    ads_point Pt11, Pt12, Pt13, Pt14;
    double wid;
    TCHAR stmp[80]; 
    int itmp;

    //sprintf(stmp, "\n>> Width of double line <%d>",(int)hld_width);  
	_stprintf(stmp, _T("\n이중선의 폭 <%d>: "),(int)hld_width);  
    rc = ads_getint(stmp, &itmp);
	if (rc==RTCAN) return;
    if(rc==RTNONE)
       itmp = (int)hld_width;

    hld_width = (double)itmp;  /*----- BY HAN -----*/
	        
    //_MSGTable(780);
    //ck = ads_getpoint(0, MsgBUF, start);         //"\n>> Start point [1,P] :"
	ck = GetPoint(0,_T("\n시작점: "), start);
    if(ck != RTNORM)   return;

	wid = hld_width/2;

    //_MSGTable(532);
    //ck = ads_getpoint(start, MsgBUF, second);    //"\n>> Next point [N,P] :"
	ck = GetPoint(start, _T("\n다음점: "), second);
    if(ck != RTNORM)   return;

    while(1)
    {
        ang = ads_angle(start, second); 
		angp = ang+DTR(90);
		angm = ang-DTR(90);

        ads_polar(start,angp,wid,Pt1);
        ads_polar(start,angm,wid,Pt2);
        ads_polar(second,angp,wid,Pt3);
        ads_polar(second,angm,wid,Pt4);

        // draw pLine    
//		temp = Get_Current_LayerName();		// modified by iknow.
		VarGetString(_T("CLAYER"), temp);
        set_var_char(_T("CLAYER"), hld_layer);

		int nMode;
		get_var_int(_T("OSMODE"), nMode); // added by lado           
        set_var_int(_T("OSMODE"), 0);

        if( fillet > 0 ) { 
		   ads_polar(Pt13,ads_angle(Pt11,Pt13),wid,Pt13);
		   ads_polar(Pt1,ads_angle(Pt3,Pt1),wid,Pt1);
           ret=ads_inters(Pt11,Pt13,Pt1,Pt3,0,pint);
		   if(ret==RTNORM){
		   		Cpoint(Pt13,pint);
				Cpoint(Pt1,pint);
           }		   
		   ads_polar(Pt14,ads_angle(Pt12,Pt14),wid,Pt14);
		   ads_polar(Pt2,ads_angle(Pt4,Pt2),wid,Pt2);
           ret=ads_inters(Pt12,Pt14,Pt2,Pt4,0,pint);
		   if(ret==RTNORM){
				Cpoint(Pt14,pint);
				Cpoint(Pt2,pint);
           }
           ads_command(RTSTR, _T("_.ERASE"), RTSTR, _T("l"), RTSTR, _T(""), 0);
           ads_command(RTSTR, _T("_.ERASE"), RTSTR, _T("l"), RTSTR, _T(""), 0);
           ads_command(RTSTR, _T("line"), RTPOINT, Pt11, RTPOINT, Pt13, RTSTR, _T(""), 0);
           ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		   ChangeLinetypeScale();
           ads_command(RTSTR, _T("line"), RTPOINT, Pt12, RTPOINT, Pt14, RTSTR, _T(""), 0);
           ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		   ChangeLinetypeScale();
        }

        ads_command(RTSTR, _T("line"), RTPOINT, Pt1, RTPOINT, Pt3, RTSTR, _T(""), 0);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
        ads_command(RTSTR, _T("line"), RTPOINT, Pt2, RTPOINT, Pt4, RTSTR, _T(""), 0);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
           
        set_var_char(_T("CLAYER"), temp);
		set_var_int(_T("OSMODE"), nMode); // added by lado    

		ads_point_set(second,start);
        
		//_MSGTable(532);
        //ck = ads_getpoint(start, MsgBUF, second);  //"\n>> Next point [N,P] :" 
		ck = GetPoint(start, _T("\n다음점: "), second);
        if(ck != RTNORM)   return;
        
        fillet++;
		ads_point_set(Pt1, Pt11);
		ads_point_set(Pt2, Pt12);
		ads_point_set(Pt3, Pt13);
		ads_point_set(Pt4, Pt14);
    }
}


void hline5()
{
    //ads_point wid1,wid2; // blocked by lado
    ads_point start, second;    
    int rc;
    ads_real angp,angm;
    double wid; 
//	char *temp;
	TCHAR temp[50];

    //ads_printf("\n>> Width of double line <%d>",(int)hld_width); 
	ads_printf(_T("\n이중선의 폭 <%d>: "),(int)hld_width); 
    rc = ads_getreal(NULL, &wid);
	switch (rc) {
	case RTNORM : hld_width = wid; break;
	case RTCAN : return;
	}

    while(1)
    {   
        ads_real ang;
        ads_point Pt1, Pt2, Pt3, Pt4;

        //ads_command(RTSTR,"osmode",RTSTR,"0",0);
        ads_command(RTSTR,_T("osmode"),RTSTR,_T("32"),0);      

        //_MSGTable(782);
		//rc = ads_getpoint(NULL, MsgBUF, start);  //"\n>> Start point [1,P] <*INT*>:"	
		rc = GetPoint(NULL, _T("\n시작점: "), start);       
        if(rc != RTNORM)
        {
            ads_command(RTSTR,_T("osmode"),RTSTR,_T("0"),0);
            return;
        }
        //_MSGTable(344);
		//rc = ads_getpoint(start, MsgBUF, second); //"\n>> End point [2,P] <*INT*>:"
		rc = GetPoint(start, _T("\n다음점: "), second);
        if(rc != RTNORM)
        {
            ads_command(RTSTR,_T("osmode"),RTSTR,_T("0"),0);
            return;
        }

        ang = ads_angle(start, second); 
        angp = ang+3.14/2;
        angm = ang-3.14/2;

        wid = hld_width/2;
        ads_polar(start,angp,wid,Pt1);
        ads_polar(start,angm,wid,Pt2);
        ads_polar(second,angp,wid,Pt3);
        ads_polar(second,angm,wid,Pt4);
    
        // draw pLine
//		temp = Get_Current_LayerName();		// modified by iknow.
		VarGetString(_T("CLAYER"), temp);
        set_var_char(_T("CLAYER"), hld_layer);

		int nMode;
		get_var_int(_T("OSMODE"), nMode); // added by lado   
        set_var_int(_T("OSMODE"), 0); 

        ads_command(RTSTR, _T("line"), RTPOINT, Pt1, RTPOINT, Pt3, RTSTR, _T(""), 0);
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
        ads_command(RTSTR, _T("line"), RTPOINT, Pt2, RTPOINT, Pt4, RTSTR, _T(""), 0); 
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);
		ChangeLinetypeScale();
        
        set_var_char(_T("CLAYER"), temp); 

        //ads_command(RTSTR,"osmode",RTSTR,"0",0);
		set_var_int(_T("OSMODE"), nMode); // modified by lado 
    }
}

void hline6()
{
    TCHAR key[20];  
    int rc, ck, num, pcs_1, pcs_2, pcs_3;
    int len = 0,bet = 0;
    struct resbuf *start=NULL,  *end=NULL;
    ads_real dist, ang, nu, ang1;
    ads_name selName;
    ads_point selPt;
    ads_point temppt,temp1;
    ads_point startpt, endpt, Pt1, Pt2; 
//	char* temp;			//modified by iknow...
    TCHAR temp[50]; 

    //ads_printf("\n >> Dashed line make program");

    ads_initget(0,_T("\n>> D C S")); 
    //rc = ads_getkword("\n>> <D>raw/<C>ontinuous/<S>elect [S]:", key);
	rc = ads_getkword(_T("\n그리기(D)/연속(C)/<선택(S)>: "), key); 
    if(rc == RTNONE)
    {
        _tcscpy(key, _T("s")); 
        rc = RTNORM;
    }
    if(rc == RTNORM)
    if(_tcsicmp(key,_T("S"))==0) 
    {
        //_MSGTable(725);
		//ads_printf(MsgBUF); //"\n >> Select make dashed line :"
		ads_printf(_T("\nDashed Line 선택: ")); 
        
        ck = EntSel(NULL, selName, selPt);
        if(ck != RTNORM)  return;

        //_MSGTable(299);
		//ck = ads_getint(MsgBUF,&len);  //"\n >> Dashed line length :"
		ck = ads_getint(_T("\nDashed Line 길이: "),&len); 

//-- by iknow... 2003.09.16 --//
        if(ck!=RTNORM || len==0)      return;			
//        if(ck==RTNONE)
//        {
//            //ads_printf("\n>> Requires numeric distance, two points, or option keyword.");
//            return;
//        }
//        if(ck!=RTNORM)      return;

        //_MSGTable(298);
		//ck = ads_getint(MsgBUF,&bet);      //"\n >> Dashed line between :"
		ck = ads_getint(_T("\nDashed Line 간격: "),&bet); 

//-- by iknow... 2003.09.16 --//
        if(ck!=RTNORM || bet==0)      return;			
//        if(ck==RTNONE)
//        {
//            //ads_printf("\n>> Requires numeric distance, two points, or option keyword.");
//            return;
//        }
//        if(ck!=RTNORM)      return;

        start = assoc(ads_entget(selName), 10);
        end = assoc(ads_entget(selName), 11);
        dist = ads_distance(start->resval.rpoint, end->resval.rpoint);
        ang = ads_angle(start->resval.rpoint, end->resval.rpoint); 
        // HID line 갯수.
        num = (int)(dist/(len+bet));

        Cpoint(temppt, start->resval.rpoint);
        
        for(pcs_1 = 0; pcs_1 < num; pcs_1++)
        {
            ads_polar(temppt, ang, len, temppt);
            ads_polar(temppt, ang, bet, temp1);
            ads_command(RTSTR, _T("break"), RTPOINT, temppt, RTPOINT, temp1, 0); 
            Cpoint(temppt, temp1);
        }
    } // if loop
    if(_tcsicmp(key,_T("D"))==0) 
    {   
        //_MSGTable(780);
		//ads_getpoint(NULL, MsgBUF, startpt); //"\n>> Start point [1,P]:"
		GetPoint(NULL, _T("\n시작점: "), startpt); 
        //_MSGTable(342);
		//ads_getpoint(startpt, MsgBUF, endpt);   //"\n>> End point [2,P]:"
		GetPoint(startpt, _T("\n다음점: "), endpt); 
        
        //_MSGTable(299);
		//ads_getint(MsgBUF,&len); //"\n >> Dashed line length :"	
		ck = ads_getint(_T("\nDashed Line 길이: "),&len); 

		if(ck!=RTNORM || len==0)	return;							//-- by iknow... 2003.09.16 --//

        //_MSGTable(298);
		//ads_getint(MsgBUF,&bet); //"\n >> Dashed line between :"
		ck = ads_getint(_T("\nDashed Line 간격: "),&bet); 

        if(ck!=RTNORM || bet==0)	return;							//-- by iknow... 2003.09.16 --//

        ang = ads_angle(startpt, endpt); 
        dist = ads_distance(startpt, endpt); 
        
        // HID line 갯수.
        nu = dist/(len+bet);

        ads_polar(startpt,ang,len,Pt1);

        // draw pLine
//		temp = Get_Current_LayerName();		// modified by iknow.
		VarGetString(_T("CLAYER"), temp); 
        set_var_char(_T("CLAYER"), hld_layer); 

		int nMode;
		get_var_int(_T("OSMODE"), nMode); // added by lado        
        set_var_int(_T("OSMODE"), 0); 

        ads_command(RTSTR, _T("line"), RTPOINT, startpt, RTPOINT, Pt1, RTSTR, _T(""), 0); 
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0); 
		ChangeLinetypeScale();
        //hld_Line(P1,P2);

        for(pcs_2 = 0; pcs_2<(nu-2) ; pcs_2++)
        {
            ads_polar(Pt1,ang,bet,Pt2);
            ads_polar(Pt2,ang,len,Pt1); 

            // draw pLine
            ads_command(RTSTR, _T("line"), RTPOINT, Pt1, RTPOINT, Pt2, RTSTR, _T(""), 0); 
            ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0); 
			ChangeLinetypeScale();
        }

        set_var_char(_T("CLAYER"), temp); 
		set_var_int(_T("OSMODE"), nMode); // added by lado          
    }//if loop

    if(_tcsicmp(key,_T("C"))==0)
    {
        ads_point start, end, Pt1, Pt2, Pt3, Pt4;   
    
        //_MSGTable(780);
		//ads_getpoint(NULL, MsgBUF, start);  //"\n>> Start point [1,P]:"
		GetPoint(NULL, _T("\n시작점: "), start); 
        //_MSGTable(342);
		//ads_getpoint(start, MsgBUF, end);   //"\n>> End point [2,P]:"
		GetPoint(start, _T("\n다음점: "), end);
        
        //_MSGTable(299);
		//ads_getint(MsgBUF, &len);    //"\n >> Dashed line length :"

		ck = ads_getint(_T("\nDashed Line 길이: "), &len); 
        if(ck!=RTNORM || len==0)	return;							//-- by iknow... 2003.09.16 --//

        //_MSGTable(298);
		//ads_getint(MsgBUF,&bet);    //"\n >> Dashed line between :" 
		ck = ads_getint(_T("\nDashed Line 간격: "),&bet);   

        if(ck!=RTNORM || bet==0)	return;							//-- by iknow... 2003.09.16 --//
             
        ang = ads_angle(start, end); 
        dist = ads_distance(start, end); 
        
        // HID line 갯수.
        nu = dist/(len+bet);
        
        ang1 = ang-DTR(180);
        ads_polar(start,ang,len/2,Pt3);
        ads_polar(end,ang1,len/2,Pt4);
        
        // draw pLine
//		temp = Get_Current_LayerName();		// modified by iknow.
		VarGetString(_T("CLAYER"), temp);  
        set_var_char(_T("CLAYER"), hld_layer);  

		int nMode;
		get_var_int(_T("OSMODE"), nMode); // added by lado   
        set_var_int(_T("OSMODE"), 0);  

        ads_command(RTSTR, _T("line"), RTPOINT, start, RTPOINT, Pt3, RTSTR, _T(""), 0);  
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);  
		ChangeLinetypeScale();
        ads_command(RTSTR, _T("line"), RTPOINT, end, RTPOINT, Pt4, RTSTR, _T(""), 0);  
        ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);  
		ChangeLinetypeScale();
        
        ads_polar(Pt3,ang,bet,Pt1);
        ads_polar(Pt1,ang,len,Pt2);
        
        for(pcs_3 = 0 ; pcs_3<(nu-2) ; pcs_3++)
        {
            // draw pLine
            ads_command(RTSTR, _T("line"), RTPOINT, Pt1, RTPOINT, Pt2, RTSTR, _T(""), 0);  
            ads_command(RTSTR,_T("change"),RTSTR,_T("l"),RTSTR,_T(""),RTSTR,_T("p"),RTSTR,_T("lt"),RTSTR,_T("HID"),RTSTR,_T(""),0);  
			ChangeLinetypeScale();

            ads_polar(Pt2,ang,bet,Pt1);
            ads_polar(Pt1,ang,len,Pt2);
        }

        set_var_char(_T("CLAYER"), temp);   
		set_var_int(_T("OSMODE"), nMode); // added by lado  
    }// if loop
}

void
ChangeLinetypeScale(void)
{
	ads_name ename;

	if (ads_entlast(ename) == RTNORM) {
		AcDbObjectId objId;
		acdbGetObjectId(objId, ename);

		AcDbEntity* pEnt;
		acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite);
		if (pEnt == NULL)
			return;
		double ltScale = (double)_tstof(hld_LtScale);
		//pEnt->upgradeOpen();
		pEnt->setLinetypeScale(ltScale);
		pEnt->close();
	}
}