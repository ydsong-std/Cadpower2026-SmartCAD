//--------------------------------------------------------------------------------------------//
//							'Glass Wall Draw' Command													  //
//								- This command is about glass wall drawing  		By Kim E.J		  //
//																			96. 11. .		  //
//--------------------------------------------------------------------------------------------//
#include "stdafx.h"
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "CpMacro.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "common.h"


//#include "CADPAPP.STR"
//#include "CADPAPP.FUN"
//#include "CADPAPP.CAB"
#include "gwd.h"
//#include "getAppPath.h" // blocked by lado






int WALL_DCLID, WALL_STATUS;
ads_hdlg WALL_HDLG;
TCHAR FinishLineLayer[20];  
struct SP_EP *SP_EP_HEAD ;




void GWD()		//Glass Wall Draw
{
    ads_printf(_T("\n>> Glass Wall Draw..."));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	cpads_init();

    CmdEchoOnOff(OFF);

	GWD_Dlg();
	if(WALL_STATUS)
	{
		GWD_Draw();
	}
	PickBoxSet(4);
	cpads_reco();
	ads_retvoid(); 
}
void GWD_Dlg()
{
	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("wall.dcl"), str);  
	if (ads_load_dialog(str, &WALL_DCLID) == RTNORM) 		// modify by iknow - 2003/01/07	
//	if (ads_load_dialog(SearchDCLPath("wall.dcl"), &WALL_DCLID) == RTNORM)
    {
        if (ads_new_dialog(_T("gwall_data"), WALL_DCLID, (CLIENTFUNC)0, &WALL_HDLG) != RTNORM)   
		{
			//_MSGTable(212);
			//ads_printf(MsgBUF, "WALL.DCL");	  //"\n>> WALL.DCL file open failed."
			ads_printf(_T("\n>> WALL.DCL file open failed.")); // modified by lado   
			cpads_reco(); ads_retvoid(); 
			return;
		}
		GWD_INIT_DCL();
        GWD_ACTION_TILE();
        ads_start_dialog(WALL_HDLG, &WALL_STATUS);
    }
    else
	{
        //_MSGTable(211);
		//ads_printf(MsgBUF, "WALL.DCL");	  //"\n>> WALL.DCL file open failed."
		ads_printf(_T("\n>> WALL.DCL file open failed.")); // modified by lado    
		return;
	}
    ads_unload_dialog(WALL_DCLID);

}
void GWD_INIT_DCL()
{
	TCHAR tmp[10];   

	switch(Len_Num)
	{
	case 0:
				ads_set_tile(WALL_HDLG, _T("l1"), _T("1"));  
				break;
	case 1:
				ads_set_tile(WALL_HDLG, _T("n1"), _T("1"));  
				break;
	default:	break;
	}
	_itot(GW_Len, tmp, 10);  
	ads_set_tile(WALL_HDLG, _T("len"), tmp);  
	_itot(Frame_Hgt, tmp, 10);  
	ads_set_tile(WALL_HDLG, _T("hgt"), tmp);  
	_itot(Frame_Wid, tmp, 10);  
	ads_set_tile(WALL_HDLG, _T("wid"), tmp);  	 
	switch(Justify)
	{
	case 0:
				ads_set_tile(WALL_HDLG, _T("l"), _T("1"));  
				break;
	case 1:
				ads_set_tile(WALL_HDLG, _T("c"), _T("1")); 
				break;
	case 2:
				ads_set_tile(WALL_HDLG, _T("r"), _T("1")); 
				break;
	default:	break;
	}
	switch(Location)
	{
	case 0:
				ads_set_tile(WALL_HDLG, _T("o"), _T("1")); 
				break;
	case 1:
				ads_set_tile(WALL_HDLG, _T("n"), _T("1")); 
				break;
	case 2:
				ads_set_tile(WALL_HDLG, _T("i"), _T("1")); 
				break;
	default:	break;
	}
}
void GWD_ACTION_TILE()
{
	ads_action_tile(WALL_HDLG, _T("l1"), GWD_Len_Num); 
	ads_action_tile(WALL_HDLG, _T("n1"), GWD_Len_Num); 

	ads_action_tile(WALL_HDLG, _T("len"), GWD_Length); 
	ads_action_tile(WALL_HDLG, _T("wid"), GWD_Width); 
	ads_action_tile(WALL_HDLG, _T("hgt"), GWD_Height); 

	ads_action_tile(WALL_HDLG, _T("l"), GWD_Justify); 
	ads_action_tile(WALL_HDLG, _T("c"), GWD_Justify); 
	ads_action_tile(WALL_HDLG, _T("r"), GWD_Justify); 

	ads_action_tile(WALL_HDLG, _T("o"), GWD_Location); 
	ads_action_tile(WALL_HDLG, _T("n"), GWD_Location); 
	ads_action_tile(WALL_HDLG, _T("i"), GWD_Location); 

	ads_action_tile(WALL_HDLG, _T("accept"), GWD_accept_OK); 
	ads_action_tile(WALL_HDLG, _T("cancel"), GWD_accept_CANCEL); 
}
void CALLB GWD_Len_Num(ads_callback_packet *cpkt)
{
    TCHAR newtile[TILE_STR_LIMIT], tmp[5]=_T("\0");; 

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	if (_tcsicmp(newtile, _T("l1")) == 0) 
    {
        Len_Num = 0;
		GW_Len = 1500;
		_itot(GW_Len, tmp, 10); 
		ads_set_tile(WALL_HDLG, _T("len"), tmp); 
    }
	else if (_tcsicmp(newtile, _T("n1")) == 0) 
    {
        Len_Num = 1;
		GW_Len = 4;
		_itot(GW_Len, tmp, 10); 
		ads_set_tile(WALL_HDLG, _T("len"), tmp); 
    }
}
void CALLB GWD_Length(ads_callback_packet *cpkt)
{
	GW_Len = _ttoi(cpkt->value); 
}
void CALLB GWD_Width(ads_callback_packet *cpkt)
{
/*	if(strcmpi(cpkt->value, "0") == 0)
	{
		ads_alert("Input frame width again.\nThis value need nonzero.");
		Frame_Wid = atoi(cpkt->value);
	}
	else*/
	{
		Frame_Wid = _ttoi(cpkt->value); 
	}
}
void CALLB GWD_Height(ads_callback_packet *cpkt)
{
/*	if(strcmpi(cpkt->value, "0") == 0)
	{
		ads_alert("Input frame height again.\nThis value need nonzero.");
		Frame_Wid = atoi(cpkt->value);
	}
	else*/
	{
		Frame_Hgt = _ttoi(cpkt->value); 
	}
}
void CALLB GWD_Justify(ads_callback_packet *cpkt)
{
    TCHAR newtile[TILE_STR_LIMIT]; 

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	if (_tcsicmp(newtile, _T("l")) == 0) 
    {
        Justify = 0;
    }
	else if (_tcsicmp(newtile, _T("c")) == 0) 
    {
        Justify = 1;
    }
	else if (_tcsicmp(newtile, _T("r")) == 0) 
    {
        Justify = 2;
    }
}
void CALLB GWD_Location(ads_callback_packet *cpkt)
{
    TCHAR newtile[TILE_STR_LIMIT]; 

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	if (_tcsicmp(newtile, _T("o")) == 0) 
    {
        Location = 0;
    }
	else if (_tcsicmp(newtile, _T("n")) == 0) 
    {
        Location = 1;
    }
	else if (_tcsicmp(newtile, _T("i")) == 0) 
    {
        Location = 2;
    }
}
void CALLB GWD_accept_OK(ads_callback_packet *cpkt)
{
	if(Frame_Wid == 0 || Frame_Hgt == 0)
	{
		ads_alert(_T("Input frame width or height again.\nThis value need nonzero.")); 
	}
	else
	{
		ads_done_dialog(cpkt->dialog,1);
	}
}
void CALLB GWD_accept_CANCEL(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog,0);
}

void GWD_Draw()
{
	ads_point Start_Pt, Next_Pt, s, n; //, tmp_pt
	TCHAR option[10]; 
	ads_real ang, dist, offset=0;
	int retCode;
	struct SP_EP *pTemp = NULL, *pPos = NULL;
	
	ads_point Pt1, Pt3, Pt4;
    TCHAR Layer1[20] = _T("\0"); 
    ads_name NAME;
    struct resbuf *PointList = NULL, RB1; 
	ads_point Start_Pt1, Next_Pt1, Start_Pt2, Next_Pt2;
	ads_point result_Pt;
//	ads_point erase_Pt1, erase_Pt2;

//	ads_point prev_spt, prev_ept;
	short rst=0;

	//setting
	//ads_command(RTSTR, "undo", RTSTR, "group", RTNONE);
    LayerOFF(_T("HAT")); 
    LayerOFF(_T("TIT")); 

	if (_tcsicmp(FinishLineLayer, _T("")) == 0) 
        //strcpy(FinishLineLayer, setlayer("C12"));
		setlayer(_T("C12"), FinishLineLayer); // modified by lado   
		setlayer(_T("C12"), FinishLineLayer); // modified by lado   

	OsModeSet(33);
	PickBoxSet(0);
	mod_flag = 0;
	SP_EP_HEAD = NULL;


	//
	if(Location == 0)
	{
		//sprintf(MsgBUF, "\n>> Outside Offset size, First point / Offset size <%d>",	(int)COD_offset);
		_stprintf(MsgBUF, _T("\n외부 변위값/<시작점> <%d>: "), (int)COD_offset); 
	}
	if(Location == 2)
	{
		//sprintf(MsgBUF, "\n>> Inside Offset size, First point / Offset size <%d>",	(int)COD_offset);
		_stprintf(MsgBUF, _T("\n내부 변위값/<시작점> <%d>: "), (int)COD_offset); 
	}
	if(Location == 0 || Location == 2)
	{
		ads_initget(RSG_OTHER, NULL);	  
		OsModeSet(32);
		if((retCode = GetPoint(NULL, MsgBUF, s)) != RTNORM)
		{
			if (retCode == RTCAN || retCode == RTERROR)
			{
				LayerON(_T("HAT")); LayerON(_T("TIT")); 
				OsModeSet(0);
				return;
			}
			if (retCode == RTNONE)
			{
				offset = COD_offset; //atoi(option);
			}
			if (retCode == -5005)
			{
				ads_getinput(option);	offset = _ttoi(option); 
			}
		}
		else
		{
			OsModeSet(150);
			//if((retCode = ads_getpoint(s, "\n>> Offset size, Second point <*PER*>", n)) != RTNORM)
			if((retCode = GetPoint(s, _T("\n변위값/<다음점>: "), n)) != RTNORM) 
			{
				LayerON(_T("HAT")); LayerON(_T("TIT")); 
				OsModeSet(0);
				return;
			}
			else	{	offset = ads_distance(s, n);	}
			OsModeSet(33);
		}
		COD_offset = offset;
	}


	Prev_Pt[0] = 0.0; Prev_Pt[1] = 0.0; Prev_Pt[2] = 0.0;
	//_MSGTable(782);
	//if(ads_getpoint(NULL, MsgBUF, Start_Pt) != RTNORM)//"\n>> Start Point [1.P] : "
	if(GetPoint(NULL, _T("\n시작점: "), Start_Pt) != RTNORM) 
	{
		LayerON(_T("HAT")); LayerON(_T("TIT")); 
		OsModeSet(0);
		return;
	}

	while(1)
	{
		OsModeSet(33);	PickBoxSet(4);
		ads_initget(RSG_OTHER, _T("C U"));	   
		//_MSGTable(533);
		//while((retCode = ads_getpoint(Start_Pt, "\n>> Close/Undo/<Next Point> : ", Next_Pt)) != RTNORM)//"\n>> Next Point [1.P] : "
		while((retCode = GetPoint(Start_Pt, _T("\n닫기(C)/취소(U)/<다음점>: "), Next_Pt)) != RTNORM) 
		{
			if (retCode == RTCAN)
			{
				LayerON(_T("HAT")); LayerON(_T("TIT")); 
				OsModeSet(0);
				return;
			}
			else if (retCode == RTKWORD && ads_getinput(option) == RTNORM)
			{
				if (_tcsicmp(_tcsupr(option), _T("C")) == 0) // close 
				{
					ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE); 
					OsModeSet(0);
					
					// erase
					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(s, pPos->SP_PT);
					Cpoint(n, pPos->EP_PT);

					ang = ads_angle(s, n);
					dist = ads_distance(s, n);
					
/*					if(side_chk == 2)
					{
					ads_polar(s, ang+DTR(270), (Frame_Hgt/2)+1, Pt1); 
					ads_polar(s, ang-DTR(270), (Frame_Hgt/2)+1, Pt3); 
					ads_polar(Pt3, ang+DTR(180), dist, Pt4); 
					}
					else if(side_chk == 3 || side_chk == 0)
					{
*/					ads_polar(s, ang+DTR(90), (Frame_Hgt/2)+1, Pt1); 
					ads_polar(s, ang-DTR(90), (Frame_Hgt/2)+1, Pt3); 
					ads_polar(Pt3, ang, dist, Pt4); 
//					}
					
					// WAL Layer select for erase ---------------------------------------
					RB1.restype = 8;
					//strcpy(Layer1, setlayer("C05"));
					setlayer(_T("C05"), Layer1); // modified by lado  
					RB1.resval.rstring = Layer1;
					RB1.rbnext = NULL;
					PointList = ads_buildlist(RTPOINT, Pt1, RTPOINT, Pt4, RTNONE);
					ads_name_clear(NAME);

					if (retCode = ads_ssget(_T("W"), Pt1, Pt4, &RB1, NAME) != RTNORM) 
					{
						ads_relrb(PointList);
						LayerON(_T("HAT")); LayerON(_T("TIT")); ads_retvoid(); return; 
					}
					ads_relrb(PointList);
  					ads_command(RTSTR, _T("erase"), RTPICKS, NAME, RTSTR, _T(""), 0); 
					// ---------------------------------------------------------------------


					// Modify
					result_Pt[0] = 0.0;	result_Pt[1] = 0.0;	result_Pt[2] = 0.0;
					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(Start_Pt1, pPos->SP_PT);
					Cpoint(Next_Pt1, pPos->EP_PT);

					//ang = ads_angle(pPos->SP_PT, pPos->EP_PT);
					Cpoint(Start_Pt2, Next_Pt1);
					pPos = SP_EP_HEAD;
					Cpoint(Next_Pt2, pPos->SP_PT);

					// inside & outside offset compute ---------
					if(Location == 0 || Location == 2)
					{
						ang = ads_angle(Start_Pt2, Next_Pt2);
						dist = ads_distance(Start_Pt2, Next_Pt2);
					}
					if(Location == 0)
					{
						ads_polar(Start_Pt2, ang+DTR(90), offset+(Frame_Hgt/2), Start_Pt2); 
						ads_polar(Next_Pt2, ang+DTR(90), offset+(Frame_Hgt/2), Next_Pt2); 
					}
					else if(Location == 2)
					{
						ads_polar(Start_Pt2, ang-DTR(90), offset+(Frame_Hgt/2), Start_Pt2); 
						ads_polar(Next_Pt2, ang-DTR(90), offset+(Frame_Hgt/2), Next_Pt2); 
					}
					//-------------------------------------------

					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)	{	pPos = pPos->next;	}
					pTemp = (struct SP_EP *) malloc(sizeof(struct SP_EP));
					Cpoint(pTemp->SP_PT, Start_Pt2);
					Cpoint(pTemp->EP_PT, Next_Pt2);
					pTemp->next = NULL;
					pPos->next = pTemp;

					ads_inters(Start_Pt1, Next_Pt1, Start_Pt2, Next_Pt2, 0, result_Pt);
					if(result_Pt[0] == 0.0 && result_Pt[1] == 0.0 && result_Pt[2] == 0.0)
					{	return;	}

					ang = ads_angle(Start_Pt2, Next_Pt2);
					dist = ads_distance(Start_Pt2, Next_Pt2);

/*					if(side_chk == 2)
					{
						ads_polar(result_Pt, ang, Frame_Hgt/2, result_Pt); 
					}
					else if(side_chk == 3 || side_chk == 0)
					{
*/						ads_polar(result_Pt, ang+DTR(180), Frame_Hgt/2, result_Pt); 
//					}

					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)	{	pPos = pPos->next;	}
					
					Cpoint(pPos->SP_PT, result_Pt);	 // <---

					ang = ads_angle(Start_Pt1, Next_Pt1);
					dist = ads_distance(Start_Pt1, Next_Pt1);
/*					if(rst == 2)
					{
					ads_polar(result_Pt, ang, Frame_Hgt/2, result_Pt); 
					ads_polar(result_Pt, ang-DTR(270), Frame_Hgt/2, result_Pt); 
					}
					else if(rst == 3)
					{
*/					ads_polar(result_Pt, ang-DTR(180), Frame_Hgt/2, result_Pt); 
					ads_polar(result_Pt, ang-DTR(90), Frame_Hgt/2, result_Pt); 
//					}
					pPos = SP_EP_HEAD;
					while(pPos->next->next != NULL)		{	pPos = pPos->next;	}
					
					Cpoint(pPos->EP_PT, result_Pt);	 // <--- last point

					// 1'st glass wall -------------------------------------------------------
					pPos = SP_EP_HEAD;
					while(pPos->next->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(s, pPos->SP_PT);
					Cpoint(n, pPos->EP_PT);
					// EUN JOUNG 97.11.6  <-------- 시계 반대방향을 고치는 주요 코드!!!!!
					if(side_chk == 2)  
					{
					//	ads_polar(s, global_ang+DTR(90), Frame_Wid/2, s);
						ads_polar(n, global_ang+DTR(90), Frame_Hgt, n);
						//Cpoint(pPos->SP_PT, s);
					}
					GWD_Glass_Draw(s, n);


					// 2'nd glass wall
					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(s, pPos->SP_PT);
					Cpoint(n, pPos->EP_PT);
					GWD_Glass_Draw(s, n);
					//-------------------------------------------------------------------------


					//-------------------------------------------------------------------------
					// erase
					pPos = SP_EP_HEAD;
					//while(pPos->next->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(s, pPos->SP_PT);
					Cpoint(n, pPos->EP_PT);
					ang = ads_angle(s, n);
					dist = ads_distance(s, n);
					ads_polar(s, ang+DTR(90), (Frame_Hgt/2)+1, Pt1); 
					ads_polar(s, ang-DTR(90), (Frame_Hgt/2)+1, Pt3); 
					ads_polar(Pt3, ang, dist, Pt4); 
					
					// WAL Layer select for erase ------------------------------------------------
					RB1.restype = 8;
					//strcpy(Layer1, setlayer("C05"));
					setlayer(_T("C05"), Layer1); // modified by lado   
					RB1.resval.rstring = Layer1;
					RB1.rbnext = NULL;
					PointList = ads_buildlist(RTPOINT, Pt1, RTPOINT, Pt4, RTNONE);
					ads_name_clear(NAME);
					if (retCode = ads_ssget(_T("W"), Pt1, Pt4, &RB1, NAME) != RTNORM)   
					{
						ads_relrb(PointList);
						LayerON(_T("HAT")); LayerON(_T("TIT")); ads_retvoid(); return;  
					}
					ads_relrb(PointList);
  					ads_command(RTSTR, _T("erase"), RTPICKS, NAME, RTSTR, _T(""), 0); 
					// ---------------------------------------------------------------------------

					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)	{	pPos = pPos->next;	}
					Cpoint(s, pPos->SP_PT);
					Cpoint(n, pPos->EP_PT);

					ang = ads_angle(s, n);
					dist = ads_distance(s, n);
					ads_polar(s, ang+DTR(90), (Frame_Hgt/2)+1, Pt1); 
					ads_polar(s, ang-DTR(90), (Frame_Hgt/2)+1, Pt3); 
					ads_polar(Pt3, ang, dist, Pt4); 
					
					// WAL Layer select for erase ----------------------------------------------
					RB1.restype = 8;
					//strcpy(Layer1, setlayer("C05"));
					setlayer(_T("C05"), Layer1); // modified by lado        
					RB1.resval.rstring = Layer1;
					RB1.rbnext = NULL;
					PointList = ads_buildlist(RTPOINT, Pt1, RTPOINT, Pt4, RTNONE);
					ads_name_clear(NAME);
					if (retCode = ads_ssget(_T("W"), Pt1, Pt4, &RB1, NAME) != RTNORM) 
					{
						ads_relrb(PointList);
						LayerON(_T("HAT")); LayerON(_T("TIT")); ads_retvoid(); return;
					}
					ads_relrb(PointList);
  					ads_command(RTSTR, _T("erase"), RTPICKS, NAME, RTSTR, _T(""), 0); 
					// --------------------------------------------------------------------------

					// Modify
					result_Pt[0] = 0.0;	result_Pt[1] = 0.0;	result_Pt[2] = 0.0;
					pPos = SP_EP_HEAD;
					Cpoint(Start_Pt1, pPos->SP_PT);
					Cpoint(Next_Pt1, pPos->EP_PT);
					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(Start_Pt2, pPos->SP_PT);
					Cpoint(Next_Pt2, pPos->EP_PT);

					ads_inters(Start_Pt1, Next_Pt1, Start_Pt2, Next_Pt2, 0, result_Pt);
					if(result_Pt[0] == 0.0 && result_Pt[1] == 0.0 && result_Pt[2] == 0.0)
					{	return;	}
					ang = ads_angle(Start_Pt2, Next_Pt2);
					dist = ads_distance(Start_Pt2, Next_Pt2);
					ads_polar(result_Pt, ang+DTR(180), Frame_Hgt/2, result_Pt); 
					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)	{	pPos = pPos->next;	}
					
					Cpoint(pPos->EP_PT, result_Pt);	 // <---  last point

					ang = ads_angle(Start_Pt1, Next_Pt1);
					dist = ads_distance(Start_Pt1, Next_Pt1);
					ads_polar(result_Pt, ang-DTR(180), Frame_Hgt/2, result_Pt); 
					ads_polar(result_Pt, ang+DTR(90), Frame_Hgt/2, result_Pt); 
					pPos = SP_EP_HEAD;
					//while(pPos->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(pPos->SP_PT, result_Pt);	 // <---  first	point

					// 1'st glass wall ----------------------------------------------------------
					pPos = SP_EP_HEAD;
					Cpoint(s, pPos->SP_PT);
					Cpoint(n, pPos->EP_PT);
					// EUN JOUNG 97.11.6  <-------- 시계 반대방향을 고치는 주요 코드!!!!!
					if(side_chk == 2)  
					{
						ads_polar(s, global_ang+DTR(90), Frame_Hgt, s);
					}
					GWD_Glass_Draw(s, n);


					// 2'nd glass wall
					pPos = SP_EP_HEAD;
					while(pPos->next != NULL)		{	pPos = pPos->next;	}
					Cpoint(s, pPos->SP_PT);
					Cpoint(n, pPos->EP_PT);

					GWD_Glass_Draw(s, n);	 // last closing wall
					// ----------------------------------------------------------------------------
					
					ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE); 
					LayerON(_T("HAT")); LayerON(_T("TIT")); 
					OsModeSet(0);
					return;
				}
				else if (_tcsicmp(_tcsupr(option), _T("U")) == 0) 
				{   
					if (ads_command(RTSTR, _T("undo"), RTSTR, _T("1"), RTNONE) != RTNORM)	return;   
					Cpoint(Start_Pt, Prev_Pt);
					pPos = SP_EP_HEAD;
					if (pPos->next != NULL) { // added by lado
						while(pPos->next->next != NULL)		{	pPos = pPos->next;	}
						pPos->next = NULL;
					}
					else {
						free(SP_EP_HEAD);
						SP_EP_HEAD = NULL;
					}
				}
				else if (_tcsicmp(option , _T("")) == 0) 
				{
					LayerON(_T("HAT")); LayerON(_T("TIT")); 
					OsModeSet(0);
					ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE); 
					return;
				}
			}
			else
			{
				LayerON(_T("HAT")); LayerON(_T("TIT"));  
				OsModeSet(0);
				ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);  
				return;
			}
			ads_initget(RSG_OTHER, _T("C U"));  
			OsModeSet(33);	PickBoxSet(4);
		} // while
		ads_initget(RSG_NONULL, NULL);

		/////////////////////////////////////////////////////////////////////////////////
		ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE);  

		Cpoint(Prev_Pt, Start_Pt);

		if(Location == 0)
		{
			ang = ads_angle(Start_Pt, Next_Pt);		  
			ads_polar(Start_Pt, ang+DTR(90), offset+(Frame_Hgt/2), s);
			ads_polar(Next_Pt, ang+DTR(90), offset+(Frame_Hgt/2), n);
		}
		if(Location == 2)
		{
			ang = ads_angle(Start_Pt, Next_Pt);		  
			ads_polar(Start_Pt, ang-DTR(90), offset+(Frame_Hgt/2), s);
			ads_polar(Next_Pt, ang-DTR(90), offset+(Frame_Hgt/2), n);
		}
		if(Location == 1)
		{
			Cpoint(s, Start_Pt);
			Cpoint(n, Next_Pt);
		}

		//------------------------------------------------------------------------------------//
		// point를 구조체에 저장한다.
		if(SP_EP_HEAD == NULL)
		{
			SP_EP_HEAD = (struct SP_EP *) malloc(sizeof(struct SP_EP));
			Cpoint(SP_EP_HEAD->SP_PT, s);
			Cpoint(SP_EP_HEAD->EP_PT, n);
			SP_EP_HEAD->next = NULL;
			//SP_EP_HEAD = pTemp;
			mod_flag = 0;
		}
		else
		{
			pPos = SP_EP_HEAD;
			while(pPos->next != NULL)
			{
				pPos = pPos->next;
			}
			pTemp = (struct SP_EP *) malloc(sizeof(struct SP_EP));
			Cpoint(pTemp->SP_PT, s);
			Cpoint(pTemp->EP_PT, n);
			pTemp->next = NULL;
			pPos->next = pTemp;
			mod_flag = 1;

			global_ang = ads_angle(s, n);		// 그려지는 각도<---------GLOBAL
		}

		// 전 벽은 지우고 지금 벽을 그린다.
		if(mod_flag)
		{
			GWD_Modify();
			OsModeSet(0);

			pPos = SP_EP_HEAD;
			while(pPos->next->next != NULL)		{	pPos = pPos->next;	}
			Cpoint(s, pPos->SP_PT);
			Cpoint(n, pPos->EP_PT);

			// 방향 체크 <---------GLOBAL
			side_chk = ComCheckSide(s, n, Next_Pt);
			//


			ang = ads_angle(s, n);
			dist = ads_distance(s, n);

			// 지울 공간 계산.
			if(side_chk == 2)
			{
				ads_polar(s, ang+DTR(270), (Frame_Hgt/2)+1, Pt1);

				ads_polar(Pt1, ang+DTR(180), 1, Pt1);
				ads_polar(s, ang+DTR(90), (Frame_Hgt/2)+1, Pt3); 

				ads_polar(Pt3, ang, dist+(Frame_Wid/2), Pt4); 
			}
			else if(side_chk == 3 || side_chk == 0)
			{
				ads_polar(s, ang+DTR(90), (Frame_Hgt/2)+1, Pt1);

				ads_polar(Pt1, ang+DTR(180), 1, Pt1);
				ads_polar(s, ang+DTR(270), (Frame_Hgt/2)+1, Pt3); 

				ads_polar(Pt3, ang, dist+(Frame_Wid/2), Pt4); 
			}

			// WAL Layer select	for erase -------------------------------------------------
			RB1.restype = 8;
			//strcpy(Layer1, setlayer("C05"));
			setlayer(_T("C05"), Layer1); // modified by lado   
			RB1.resval.rstring = Layer1;
			RB1.rbnext = NULL;
		
			ads_name_clear(NAME);
			if (retCode = ads_ssget(_T("W"), Pt1, Pt4, &RB1, NAME) != RTNORM)  
			{
				ads_relrb(PointList);
				LayerON(_T("HAT")); LayerON(_T("TIT")); ads_retvoid(); return;   
			}
			ads_relrb(PointList);
  			ads_command(RTSTR, _T("erase"), RTPICKS, NAME, RTSTR, _T(""), 0);  
		  	// -------------------------------------------------------------------------------


		  	// -------------------------------------------------------------------------------
			// Grass wall drawing
			// 1'st glass wall 
			pPos = SP_EP_HEAD;
			while(pPos->next->next != NULL)		{	pPos = pPos->next;	}
			Cpoint(s, pPos->SP_PT);
			Cpoint(n, pPos->EP_PT);
			GWD_Glass_Draw(s, n);

			// 2'nd glass wall
			pPos = SP_EP_HEAD;
			while(pPos->next != NULL)		{	pPos = pPos->next;	}
			Cpoint(s, pPos->SP_PT);
			Cpoint(n, pPos->EP_PT);

			// EUN JOUNG 97.11.6  <-------- 시계 반대방향을 고치는 주요 코드!!!!!
			if(side_chk == 2)  
			{
				ads_polar(s, global_ang-DTR(90), Frame_Hgt, s);
				Cpoint(pPos->SP_PT, s);
			}
			// -------------------------------------------------------------------------------
 		}
		//------------------------------------------------------------------------------------//
		// Drawing Glass Wall
		GWD_Glass_Draw(s, n);
        ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE); 

		Cpoint(Start_Pt, Next_Pt);
  }
	LayerON(_T("HAT")); LayerON(_T("TIT")); 
	OsModeSet(0);
}

void GWD_Modify()
{
	struct SP_EP *pTemp = NULL, *pPos = NULL;
	ads_point Start_Pt1, Next_Pt1, Start_Pt2, Next_Pt2;
	ads_point result_Pt;
	ads_real ang, dist;

	result_Pt[0] = 0.0;	result_Pt[1] = 0.0;	result_Pt[2] = 0.0;
	pPos = SP_EP_HEAD;
	while(pPos->next->next != NULL)	{	pPos = pPos->next;	}
	Cpoint(Start_Pt1, pPos->SP_PT);
	Cpoint(Next_Pt1, pPos->EP_PT);
	pPos = SP_EP_HEAD;
	while(pPos->next != NULL)		{	pPos = pPos->next;	}
	Cpoint(Start_Pt2, pPos->SP_PT);
	Cpoint(Next_Pt2, pPos->EP_PT);
	
	ads_inters(Start_Pt1, Next_Pt1, Start_Pt2, Next_Pt2, 0, result_Pt);
	if(result_Pt[0] == 0.0 && result_Pt[1] == 0.0 && result_Pt[2] == 0.0)
	{	return;	}
	ang = ads_angle(Start_Pt1, Next_Pt1);
	dist = ads_distance(Start_Pt1, Next_Pt1);
	ads_polar(result_Pt, ang+DTR(180), Frame_Hgt/2, result_Pt); 
	pPos = SP_EP_HEAD;
	while(pPos->next->next != NULL)	{	pPos = pPos->next;	}
	Cpoint(pPos->EP_PT, result_Pt);	 // <---

	ang = ads_angle(Start_Pt2, Next_Pt2);
	dist = ads_distance(Start_Pt2, Next_Pt2);
	ads_polar(result_Pt, ang-DTR(180), Frame_Hgt/2, result_Pt); 
	ads_polar(result_Pt, ang+DTR(90), Frame_Hgt/2, result_Pt); 
	pPos = SP_EP_HEAD;
	while(pPos->next != NULL)		{	pPos = pPos->next;	}
	Cpoint(pPos->SP_PT, result_Pt);	 // <---
}
void GWD_Glass_Draw(ads_point Start_Pt, ads_point Next_Pt)
{
    TCHAR Layer1[20] = {0};  // 2007.1 x64 Migration
    ads_name FIN_SelectGroup, NAME;
    struct resbuf *PointList = NULL, RB1;
    struct resbuf *ENT = NULL, *Entity = NULL;
	
	Adesk::Int32 FIN_Length=0;
	//ads_point Pt1, Pt2, Pt3, Pt4;
	//ads_real ang, dist;
	int retCode;

    // FIN Layer
    RB1.restype = 8;
    _tcscpy(Layer1, FinishLineLayer); 
    RB1.resval.rstring = Layer1;
    RB1.rbnext = NULL;
    PointList = ads_buildlist(RTPOINT, Start_Pt, RTPOINT, Next_Pt, RTNONE);
	ads_name_clear(FIN_SelectGroup);
    if (retCode = ads_ssget(_T("F"), PointList, NULL, &RB1, FIN_SelectGroup) != RTNORM) 
    {
		if(retCode == 1)
		{
			if(FIN_SelectGroup[0] == 0 && FIN_SelectGroup[1] == 0)
				{	FIN_Length = 0;	}
			Glass_Draw(Start_Pt, Next_Pt, FIN_SelectGroup, FIN_Length);
			return;
		}
		ads_relrb(PointList);
        LayerON(_T("HAT")); LayerON(_T("TIT")); ads_retvoid(); return; 
    }
    ads_relrb(PointList);
    OsModeSet(0);
	//
	FIN_Length=0;
	ads_sslength(FIN_SelectGroup, &FIN_Length);

    // Line & Circle Compare Routine
    ads_name_clear(NAME);
    ads_ssname(FIN_SelectGroup, 0L, NAME);
    ENT = ads_entget(NAME);
    Entity = assoc(ENT, 0);
    if (_tcsicmp(Entity->resval.rstring, _T("LINE")) == 0) 
    {
		Glass_Draw(Start_Pt, Next_Pt, FIN_SelectGroup, FIN_Length);
        ads_ssfree(FIN_SelectGroup);
        ads_relrb(ENT);
    } // Line Process				  
	/*
    else if (strcmpi(Entity->resval.rstring, "CIRCLE") == 0)
    {
        WCD_CircleStore2(FIN_SelectGroup, FIN_Length, Start_Pt);
        WCD_CircleSort2(FIN_Length);
        //WCD_Draw2(COL_Length, "N");	//YesNo
        ads_relrb(ENT);
    } // Circle Process
	*/
}
void Glass_Draw(ads_point Start_Pt, ads_point Next_Pt, ads_name FIN_SelectGroup, long FIN_Length)
{
    ads_name NAME;	//, ssGet
	//long FIN_Length;
	int i, j, num = 0, num1 = 0, len = 0;
	TCHAR m_buf1[30]=_T("\0"), m_buf2[30]=_T("\0"), m_buf3[30]=_T("\0"), m_buf4[30]=_T("\0"), m_buf5[30]=_T("\0");  
	struct resbuf *ENT = NULL, *RSP = NULL, *REP = NULL;
	TCHAR insertFile[_MAX_PATH]; 
	ads_point Pt1, Pt2, Pt3, Pt4;//, tp_pt
	ads_point result_Pt1[30], result_Pt2[30]; //tmp_Pt1[30], tmp_Pt2[30], 
	ads_real ang, ang1, dist, dist1;  //, inc_ang

	//sprintf(insertFile, "%s\\Libr\\Symb\\gwd_frm.dwg", acpxLocation());
	_stprintf(insertFile, _T("%s\\Symb\\gwd_frm.dwg"), acpxDataLocation(8)); // modified by lado     

    setlayer(_T("C05"));  

	ang = ads_angle(Start_Pt, Next_Pt);
	dist = ads_distance(Start_Pt, Next_Pt);

	ads_polar(Start_Pt, ang+DTR(90), Frame_Hgt/2, Pt1); 
	ads_polar(Start_Pt, ang-DTR(90), Frame_Hgt/2, Pt3); 
	ads_polar(Pt1, ang, dist, Pt2); 
	ads_polar(Pt3, ang, dist, Pt4); 
	
	OsModeSet(0);
	//ads_sslength(FIN_SelectGroup, &FIN_Length);

	// initialize
	for(i=0;i<30;i++)
	{
		result_Pt1[i][0] = 0.0;	result_Pt1[i][1] = 0.0;	result_Pt1[i][2] = 0.0;
		result_Pt2[i][0] = 0.0;	result_Pt2[i][1] = 0.0;	result_Pt2[i][2] = 0.0;
	}
	// seek intersaction point
	for(i=0;i<FIN_Length;i++)
	{
		ads_ssname(FIN_SelectGroup, i, NAME);
		ENT = ads_entget(NAME);
		RSP = assoc(ENT, 10);	REP = assoc(ENT, 11);
		ads_inters(Pt1, Pt2, RSP->resval.rpoint, REP->resval.rpoint, 0, result_Pt1[i]);
		ads_inters(Pt3, Pt4, RSP->resval.rpoint, REP->resval.rpoint, 0, result_Pt2[i]);
		ads_entmod(ENT);
	}

	// sort -------------------------------------------------------------------------------
	{
		ads_real dist[50], tmp_dist;
		ads_point tmp_pt;
	
		for(i=0;i<50;i++)	dist[i] = 0.0;
		for(i=0;i<FIN_Length;i++)
		{
			dist[i] = ads_distance(Start_Pt, result_Pt1[i]);
		}
		for(i=0;i<FIN_Length-1;i++)
		{
			for(j=i+1;j<FIN_Length;j++)
			{
				if(dist[i] > dist[j])
				{
					tmp_dist = dist[i];
					dist[i]  = dist[j];
					dist[j]  = tmp_dist;

					ads_point_set(result_Pt1[i], tmp_pt);
					ads_point_set(result_Pt1[j], result_Pt1[i]);
					ads_point_set(tmp_pt, result_Pt1[j]);
					ads_point_set(result_Pt2[i], tmp_pt);
					ads_point_set(result_Pt2[j], result_Pt2[i]);
					ads_point_set(tmp_pt, result_Pt2[j]);				
				}
			}
		}
	}
	// sort end-------------------------------------------------------------------------------
	

	// for line no have intersaction
	if(FIN_Length <= 0)
	{
		FIN_Length = 2;

		Cpoint(result_Pt1[0], Pt1);	 Cpoint(result_Pt1[1], Pt2);
		Cpoint(result_Pt2[0], Pt3);	 Cpoint(result_Pt2[1], Pt4);
	}

	// drawing frame & glass wall
	for(i=0;i<FIN_Length/2;i++)
	{
		ang = ads_angle(result_Pt1[i*2], result_Pt1[(i*2)+1]);
		dist = ads_distance(result_Pt1[i*2], result_Pt1[(i*2)+1]);
		dist = dist - Frame_Wid;
		if(Len_Num == 1)
		{
			while((int)(dist / GW_Len) < Frame_Wid)
			{
				ads_alert(_T("Input frame number again.\nIt's too large."));  
				GWD_Dlg();
			}
		}
		//
		ads_command(RTSTR, _T("line"), RTPOINT, result_Pt1[i*2], RTPOINT, result_Pt1[(i*2)+1], RTSTR,_T(""),0);  
		ads_command(RTSTR, _T("line"), RTPOINT, result_Pt2[i*2], RTPOINT, result_Pt2[(i*2)+1], RTSTR,_T(""),0); 


		// Frame insert !!!!!!!!!
		// frame의 갯수 길이 결정 eun code -------98.1.20
		switch(Len_Num)
		{
		case 0:	// Length
			num = (int)(dist / GW_Len);
			num++;
			len = GW_Len;
			break;
		case 1: // Number
			len = (int)(dist / GW_Len);
			num = GW_Len;
			break;
		default:	break;
		}

		// Start point
		ang1 = ads_angle(result_Pt1[i*2], result_Pt2[i*2]);
		ads_polar(result_Pt1[i*2], ang1, Frame_Hgt/2, Pt1); 
		ads_polar(Pt1, ang, Frame_Wid/2, Pt1); 
		// End point
		ang1 = ads_angle(result_Pt1[(i*2)+1], result_Pt2[(i*2)+1]);
		ads_polar(result_Pt1[(i*2)+1], ang1, Frame_Hgt/2, Pt2); 
		ads_polar(Pt2, ang, -(Frame_Wid/2), Pt2); 

		ads_point ptTemp; // added by lado
		switch(Justify)
		{
		case 0:	// Left
		/*	if(num == 1)
			{
				itoa((int)Frame_Wid,m_buf1,10);	
				itoa((int)Frame_Hgt,m_buf2,10);	 
				itoa((int)RTD(ang),m_buf3,10);
				itoa(num, m_buf4,10);

				ads_command(RTSTR,"minsert", RTSTR, insertFile, RTPOINT,Pt1, 
				    	    RTSTR,m_buf1,
    	    				RTSTR,m_buf2,
				            RTSTR,m_buf3, RTSTR,"", 
							RTSTR,m_buf4, 0);
			}
			else  if(num > 1)
			{
				itoa((int)Frame_Wid,m_buf1,10);
				itoa((int)Frame_Hgt,m_buf2,10);
				itoa((int)RTD(ang),m_buf3,10);
				itoa(num,m_buf4, 10);
				itoa(len,m_buf5,10);
				ads_command(RTSTR,"minsert", RTSTR, insertFile, RTPOINT, Pt1,
					        RTSTR,m_buf1, 
							RTSTR,m_buf2, 
							RTSTR,m_buf3,  RTSTR, "",
					        RTSTR,m_buf4, 
							RTSTR,m_buf5,  0);
			}
			itoa((int)Frame_Wid,m_buf1,10);
			itoa((int)Frame_Hgt,m_buf2,10);
			itoa((int)RTD(ang),m_buf3,10);
			ads_command(RTSTR,"insert", RTSTR, insertFile, RTPOINT,Pt2,
				        RTSTR,m_buf1, 
						RTSTR,m_buf2,
						RTSTR,m_buf3,  0);
			break;*/
			// begin-lado
			_itot((int)Frame_Wid,m_buf1,10); 
			_itot((int)Frame_Hgt,m_buf2,10); 
			_itot((int)RTD(ang),m_buf3,10); 
			ads_command(RTSTR,_T("insert"), RTSTR, insertFile, RTPOINT, Pt1, 
				        RTSTR,m_buf1,
						RTSTR,m_buf2, 
						RTSTR,m_buf3, 0);
			ads_command(RTSTR,_T("insert"), RTSTR, insertFile, RTPOINT, Pt2, 
				        RTSTR,m_buf1, 
						RTSTR,m_buf2, 
						RTSTR,m_buf3, 0);
			
			Cpoint(ptTemp, Pt1);
			for (j=0; j<num-1; j++) {
				ads_polar(ptTemp, ang, len, ptTemp);
				ads_command(RTSTR,_T("insert"), RTSTR, insertFile, RTPOINT, ptTemp, 
							RTSTR,m_buf1,
							RTSTR,m_buf2, 
							RTSTR,m_buf3, 0);
			}
			break;
			// end-lado
		case 1:	// Center
			_itot((int)Frame_Wid,m_buf1,10); 
			_itot((int)Frame_Hgt,m_buf2,10);
			_itot((int)RTD(ang),m_buf3,10); 

			ads_command(RTSTR,_T("insert"), RTSTR,insertFile, RTPOINT,Pt1, 
				        RTSTR,m_buf1,
						RTSTR,m_buf2, 
						RTSTR,m_buf3, 0);
			_itot((int)Frame_Wid,m_buf1,10); 
			_itot((int)Frame_Hgt,m_buf2,10); 
			_itot((int)RTD(ang),m_buf3,10); 
			ads_command(RTSTR,_T("insert"), RTSTR, insertFile, RTPOINT, Pt2,
				        RTSTR,m_buf1, 
						RTSTR,m_buf2, 
						RTSTR,m_buf3, 0);
			
			if(num >= 2)
			{
				dist1 = dist/2;
				ads_polar(Pt1, ang, dist1, Pt1); 
				Cpoint(Pt2, Pt1);
				
				num1 = num / 2;
				//if(num % 2 > 0)	{	num1++;	}
				if(Len_Num)
				{	dist1 = dist/num;	} // Number
				else
				{	dist1 = GW_Len;		} // Length
				if(num % 2 == 0)
				{
					_itot((int)Frame_Wid,m_buf1,10);
					_itot((int)Frame_Hgt,m_buf2,10);
					_itot((int)RTD(ang),m_buf3,10);
					ads_command(RTSTR, _T("insert"), RTSTR, insertFile, RTPOINT, Pt1, 
						        RTSTR,m_buf1, 
							    RTSTR,m_buf2, 
							    RTSTR,m_buf3, 0);
				}
				else
				{
					ads_polar(Pt1, ang, dist1/2, Pt1);
					ads_polar(Pt2, ang, -dist1/2, Pt2);
					_itot((int)Frame_Wid,m_buf1,10);
					_itot((int)Frame_Hgt,m_buf2,10);
					_itot((int)RTD(ang),m_buf3,10);
					ads_command(RTSTR,_T("insert"), RTSTR,insertFile, RTPOINT,Pt1, 
						        RTSTR,m_buf1,
								RTSTR,m_buf2, 
								RTSTR,m_buf3, 0);
					_itot((int)Frame_Wid,m_buf1,10);
					_itot((int)Frame_Hgt,m_buf2,10);
					_itot((int)RTD(ang),m_buf3,10);
					ads_command(RTSTR,_T("insert"), RTSTR,insertFile, RTPOINT,Pt2,
						        RTSTR,m_buf1, 
								RTSTR,m_buf2, 
								RTSTR,m_buf3, 0);
				}
				if(num >= 3)
				{
					for(j=0;j<num1-1;j++)
					{
						ads_polar(Pt1, ang, dist1, Pt1);
						ads_polar(Pt2, ang, -dist1, Pt2);
						_itot((int)Frame_Wid,m_buf1,10);
						_itot((int)Frame_Hgt,m_buf2,10);
						_itot((int)RTD(ang),m_buf3,10);
						ads_command(RTSTR,_T("insert"), RTSTR,insertFile, RTPOINT,Pt1, 
							        RTSTR,m_buf1,  
									RTSTR,m_buf2,  
									RTSTR,m_buf3,  0);
						_itot((int)Frame_Wid,m_buf1,10);
						_itot((int)Frame_Hgt,m_buf2,10);
						_itot((int)RTD(ang),m_buf3,10);
						ads_command(RTSTR,_T("insert"), RTSTR,insertFile, RTPOINT,Pt2, 
							        RTSTR,m_buf1,  
									RTSTR,m_buf2,  
									RTSTR,m_buf3,  0);
					}
				}
			} //if
			break;
		case 2:	// Right
		/*	if(num == 1)
			{
				itoa((int)Frame_Wid,m_buf1,10);
				itoa((int)Frame_Hgt,m_buf2,10);
				itoa((int)RTD(ang-DTR(180)),m_buf3,10);
				itoa(num,m_buf4,10);

				ads_command(RTSTR,"minsert", RTSTR,insertFile, RTPOINT,Pt2,	
					        RTSTR,m_buf1,
					        RTSTR,m_buf2, 
							RTSTR,m_buf3, RTSTR, "", 
							RTSTR,m_buf4, 0);
			}
			else  if(num > 1)
			{
				itoa((int)Frame_Wid,m_buf1,10);	 
				itoa((int)Frame_Hgt,m_buf2,10); 
				itoa((int)RTD(ang-DTR(180)),m_buf3,10);
				itoa(num,m_buf4,10);
				itoa(len,m_buf5,10);
				ads_command(RTSTR,"minsert", RTSTR,insertFile, RTPOINT,Pt2,
              				RTSTR,m_buf1, 
							RTSTR,m_buf2, 
							RTSTR,m_buf3,RTSTR, "", 
							RTSTR,m_buf4, 
							RTSTR,m_buf5, 0);
			}
			itoa((int)Frame_Wid,m_buf1,10);
			itoa((int)Frame_Hgt,m_buf2,10);
			itoa((int)RTD(ang),m_buf3,10);
			ads_command(RTSTR,"insert", RTSTR,insertFile, RTPOINT,Pt1,
				        RTSTR,m_buf1,
						RTSTR,m_buf2, 
						RTSTR,m_buf3, 0);
			break;*/
			// begin-lado
			_itot((int)Frame_Wid,m_buf1,10);
			_itot((int)Frame_Hgt,m_buf2,10);
			_itot((int)RTD(ang),m_buf3,10);
			ads_command(RTSTR,_T("insert"), RTSTR, insertFile, RTPOINT, Pt1,
				        RTSTR,m_buf1,
						RTSTR,m_buf2, 
						RTSTR,m_buf3, 0);
			ads_command(RTSTR,_T("insert"), RTSTR, insertFile, RTPOINT, Pt2,
				        RTSTR,m_buf1, 
						RTSTR,m_buf2, 
						RTSTR,m_buf3, 0);

			Cpoint(ptTemp, Pt2);
			for (j=0; j<num-1; j++) {
				ads_polar(ptTemp, ang+PI, len, ptTemp);
				ads_command(RTSTR,_T("insert"), RTSTR, insertFile, RTPOINT, ptTemp,  
							RTSTR,m_buf1,
							RTSTR,m_buf2, 
							RTSTR,m_buf3, 0);
			}
			break;
			// end-lado
		default:	break;
		}
		
	} //for
}

