#include "stdafx.h"
/************************************************************************
*																	  	*
*        				Library Working !!        					  	*
*																		*
*						- WALL Main Command	-			  				*
*														  				*
*														  				*
*				    		By Kim Eun Joung 	96 / 7 / 16	  	  	 	*
*																		*
************************************************************************/

/*----- Header file define -----*/
#include "header.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "common.h"
//#include "IsActiveCmd.h"
//#include "swlock.h"


#include "wall.h"

extern int cadp_help(TCHAR *cmd_name,short sld_exist);	//added by iknow...   


extern "C"
void WallHatchDraw()
{
    ads_printf(_T("\n>> Wall Hatch Draw")); 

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

	WHD();
}
 

//blocked by iknow
/*
void WALL_Main()
{
	int retCode, i;
    char option[2];
	//int Flag = TRUE, INIT = TRUE;

	//Data_Pos = 0;
    //End_Pos = -1;
	//Next_pos = -1;
	//List_pos = 0;
	CADP_LOCK();
	cpads_init();

    ads_printf("\n WFD - Wall Draw...");

 	WALL = 1;		   // Wall command flag
	Next_Cnt_tot = -1;
	Tot_data = 0;
	for (i=0;i<8;i++) {
	   	 ads_name_clear(h_name[i]);
	     }

	if (strcmp(FinishLineLayer, "") == 0)
        strcpy(FinishLineLayer, setlayer("C12"));
    if (strcmp(WallLineLayer, "") == 0)
        strcpy(WallLineLayer, setlayer("C02"));
    if (strcmp(FreeWallLayer, "") == 0)
        strcpy(FreeWallLayer, setlayer("C05"));

    CmdEchoOnOff(OFF);
    
  	StandardWallType = USER_WallType;		//--------------> After Delete

	if(WFD_RunStatus == 0)
	{
		WFD();
		switch(WALL_STATUS)
		{
			case 0 :	
						WFD_RunStatus = 0;	break;
			case 1 :	
						//if(Tot_data != -1)
						if (pCUR != NULL) WRUN();
						    
						cpads_reco();   WALL = 0;	ads_retvoid();	return;
			default:	
						cpads_reco();   WALL = 0;	ads_retvoid();	return;
		}
	}
	else {
		while (TRUE) {
			// ads_printf("\n>> Press [D]Setting DCL, [S]Standard Wall, [W]Wall Drawing Method ....");
			// retCode = ads_getstring(0, NULL, option);
	        ads_initget(0, _T("D S W "));   
			_stprintf(MsgBUF, _T("\n>> Press [D]Setting DCL, [S]Standard Wall, [W]Wall Drawing Method ...."));       
			retCode = ads_getkword(MsgBUF, option);     //---- BY HAN

			if (retCode == RTCAN) {
				cpads_reco(); ads_retvoid(); WALL = 0; return;
			    }
			if (retCode == RTNORM || retCode == RTNONE){
				if (_tcscmp(_tcsupr(option), _T("D")) == 0) WSET();        
				else if (_tcscmp(_tcsupr(option), _T("S")) == 0) {       
					WallStatus = 1; WFD();

					switch(WALL_STATUS) {
						case 0 :	
									//if(Tot_data != -1)
									if(pCUR != NULL) WRUN();
									cpads_reco();	WALL = 0;	ads_retvoid();	return;
						case 1 :
									//if(Tot_data != -1)
									if(pCUR != NULL) WRUN();
									cpads_reco();   WALL = 0;	ads_retvoid();	return;
						default:	
									cpads_reco();   WALL = 0;	ads_retvoid();	return;
					    }
				    }
				else if (_tcscmp(_tcsupr(option), _T("W")) == 0) {   
					WallStatus = 1; WRUN();
					cpads_reco(); ads_retvoid(); WALL = 0; return;
				    }
				else if (_tcscmp(_tcsupr(option), _T("X")) == 0) {   
					cpads_reco(); ads_retvoid(); WALL = 0; return;
				    }
				else if (_tcscmp(option , _T("")) == 0) {   
					if(pCUR != NULL) {
						switch(WallDrawMethod) {
							case 0 : case 1 :  break;
							case 1000 : WPD(); break;
							case 1001 : WCL(); break;
							case 1002 : WPL(); break;
							case 1003 : WBD(); break;
							case 1004 : WLD(); break;
							case 1005 : WOD(); break;
							case 1006 : WCD(); break;
						    }
					    }
					break;
				    }
			    } // if loop
		} // while loop
	}
	cpads_reco();
    WALL = 0;
	ads_retvoid();
}
*/


//blocked by iknow
/*
void WFD()
{
	int Flag = TRUE, INIT = TRUE;
	p_HEAD = NULL;

	StandardWallType = USER_WallType;
	WFD_RunStatus = 1; // Wall Dialog count Flag
	
	if ( !FileOpenMakeList("wall.dfs", "CADP90") ) // Read from Wall.drs, Save structure WallDataList
	{
		return;
	}

    //UserWallMethod = 1;
	if (ads_load_dialog(SearchDCLPath("wall.dcl"), &WALL_DCLID) == RTNORM)
    {
        while(Flag)
        {
            ads_new_dialog("fwall_data", WALL_DCLID, (CLIENTFUNC)0, &WALL_HDLG);
            if (INIT)
            {
               WALL_INIT_DCL();
                //WFD_INIT(WTSEL);
            }
            WALL_ACTION_TILE();
            ads_start_dialog(WALL_HDLG, &WALL_STATUS);
            
			switch(WALL_STATUS)
            {
                case 0 : Flag = FALSE; break;
                case 1 : Flag = FALSE;
                         WALL_RunStatus = TRUE;
                         //if (WallStatus == 0) WRUN();
                         //else
                         //    WallStatus = 0;
                         break;
            }
        }
        INIT = FALSE;
    }
    else
	{
//      _MSGTable(211);
//		ads_printf(MsgBUF, "WALL.DCL");	  //"\n>> WALL.DCL file open failed."
		ads_printf("WALL.DCL file open failed.");	  
	}
    ads_unload_dialog(WALL_DCLID);
}

void  WALL_INIT_DCL(void)	 //_cdecl
{
	int i, loop;
	struct WallDataList *p_POS = NULL;
	
	if(p_HEAD == NULL)
	{
		ads_mode_tile(WALL_HDLG, _T("home"), 1);  
		ads_mode_tile(WALL_HDLG, _T("prev"), 1); 
		ads_mode_tile(WALL_HDLG, _T("next"), 1); 
		ads_mode_tile(WALL_HDLG, _T("end"), 1); 
		ads_mode_tile(WALL_HDLG, _T("modify"), 1); 
		ads_mode_tile(WALL_HDLG, _T("delete"), 1); 

		Data_Pos = 0, End_Pos = -1, Next_Cnt_tot = -1, Next_pos = -1, Tot_data = -1, List_pos = 0;	
		return;
	}
	else
	{
		WallTypeList();

		p_POS = p_HEAD;

		if(i == Tot_data/9) 	{	End_Pos = 9;   }
		else				{	End_Pos = Tot_data % 9;	 }
  
		if(Next_pos > 0)
		{
			for(i=0;i<(End_Pos*Next_pos);i++)
			{
				p_POS = p_POS->next;
			}  

			if(Next_Cnt_tot > Next_pos)
			{  End_Pos = 9;	}
			else
			{	End_Pos = (Tot_data % 9);	}		// + 1
		}
		if(End_Pos == 9)	loop = 9;
		else				loop = End_Pos + 1;
		for(i=0;i<loop;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
			VectorImageDraw(WALL_HDLG, p_POS, 0);
			p_POS = p_POS->next;
		}					
		if(Next_pos == -1)	{	Next_pos++;	}
		ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);

		UserWall_Setting();

		if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
		else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);}  
		else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
	}

}
void UserWall_Setting()
{
	int i;
	struct WallDataList *p_POS = NULL;
	
	if(p_HEAD == NULL)	{UserWallMethod = 0;	return;		}
	p_POS = p_HEAD;
	for(i=0;i<List_pos-1;i++)
	{
		p_POS = p_POS->next;
	}
	UserWallMethod = (unsigned short)(_ttoi(p_POS->ins_type)+1);  
}
void WallTypeList()
{
	struct WallDataList *p_TEMP;
	TCHAR cTemp[50];   

	ads_start_list(WALL_HDLG, _T("list1"), LIST_NEW, 0);  
	p_TEMP = p_HEAD;
	while ( p_TEMP != NULL )
	{
		_stprintf(cTemp, _T("%s\t%s"),p_TEMP->wallname, p_TEMP->total_thick);  
		ads_add_list(cTemp);
		p_TEMP = p_TEMP->next;
	}
	ads_end_list();
	_itot(List_pos, cTemp, 10);  
	ads_set_tile(WALL_HDLG, _T("list1"), cTemp);  
}


void WALL_ACTION_TILE(void)
{
	ads_action_tile(WALL_HDLG, _T("sw1"), (CLIENTFUNC)WALL_Slide1_click); 
    ads_action_tile(WALL_HDLG, _T("sw2"), (CLIENTFUNC)WALL_Slide2_click); 
    ads_action_tile(WALL_HDLG, _T("sw3"), (CLIENTFUNC)WALL_Slide3_click); 
    ads_action_tile(WALL_HDLG, _T("sw4"), (CLIENTFUNC)WALL_Slide4_click); 
    ads_action_tile(WALL_HDLG, _T("sw5"), (CLIENTFUNC)WALL_Slide5_click); 
    ads_action_tile(WALL_HDLG, _T("sw6"), (CLIENTFUNC)WALL_Slide6_click); 
    ads_action_tile(WALL_HDLG, _T("sw7"), (CLIENTFUNC)WALL_Slide7_click); 
    ads_action_tile(WALL_HDLG, _T("sw8"), (CLIENTFUNC)WALL_Slide8_click); 
	ads_action_tile(WALL_HDLG, _T("sw9"), (CLIENTFUNC)WALL_Slide9_click); 
    //ads_action_tile(WALL_HDLG, "f1",  (CLIENTFUNC)WALL_RadioButtonSelect);
    //ads_action_tile(WALL_HDLG, "f2",  (CLIENTFUNC)WALL_RadioButtonSelect);
    //ads_action_tile(WALL_HDLG, "f3",  (CLIENTFUNC)WALL_RadioButtonSelect);
    //ads_action_tile(WALL_HDLG, "f4",  (CLIENTFUNC)WALL_RadioButtonSelect);
    //ads_action_tile(WALL_HDLG, "ctm1", (CLIENTFUNC)WALL_CornerMethod);
    //ads_action_tile(WALL_HDLG, "ctm2", (CLIENTFUNC)WALL_CornerMethod);
    //ads_action_tile(WALL_HDLG, "ctm3", (CLIENTFUNC)WALL_CornerMethod);
    //ads_action_tile(WALL_HDLG, "ctm4", (CLIENTFUNC)WALL_CornerMethod);

	
    ads_action_tile(WALL_HDLG, _T("home"), (CLIENTFUNC)WALL_Home); 
    ads_action_tile(WALL_HDLG, _T("prev"), (CLIENTFUNC)WALL_Prev); 
    ads_action_tile(WALL_HDLG, _T("next"), (CLIENTFUNC)WALL_Next);
    ads_action_tile(WALL_HDLG, _T("end"),  (CLIENTFUNC)WALL_End); 
    ads_action_tile(WALL_HDLG, _T("append"), (CLIENTFUNC)WALL_Append); 
	ads_action_tile(WALL_HDLG, _T("modify"), (CLIENTFUNC)WALL_Modify); 
	ads_action_tile(WALL_HDLG, _T("delete"), (CLIENTFUNC)WALL_Delete); 

	ads_action_tile(WALL_HDLG, _T("list1"), (CLIENTFUNC)WALL_Listbox);

	ads_action_tile(WALL_HDLG, _T("accept"), WALL_accept_OK);
	ads_action_tile(WALL_HDLG, _T("cancel"), WALL_accept_CANCEL);

}
void CALLB WALL_accept_OK(ads_callback_packet *cpkt)
{
	int i;

	//end_type = 1;
	
	pCUR = p_HEAD;
	for(i=0;i<List_pos;i++)	   pCUR = pCUR->next;
	
	ads_done_dialog(cpkt->dialog,1);
}
void CALLB WALL_accept_CANCEL(ads_callback_packet *cpkt)
{
	//end_type = 0;
	ads_done_dialog(cpkt->dialog,0);
}

void CALLB WALL_Slide1_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 0;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
}
void CALLB WALL_Slide2_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 1;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
}
void CALLB WALL_Slide3_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 2;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
}
void CALLB WALL_Slide4_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 3;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
}
void CALLB WALL_Slide5_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 4;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
}
void CALLB WALL_Slide6_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 5;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
}

void CALLB WALL_Slide7_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 6;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);}  
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
}

void CALLB WALL_Slide8_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 7;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);}  
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
}
void CALLB WALL_Slide9_click(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int tmp;
	tmp = Data_Pos;
	Data_Pos = 8;

	//if(0 > End_Pos)		return;
	if((Data_Pos + (9*Next_pos)) > Tot_data)	{	 Data_Pos = tmp; return;	}
	
	ads_mode_tile(WALL_HDLG, Wall_Slide[tmp], 4);
	ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
	if(Next_pos>0)	List_pos = Data_Pos + (9*Next_pos);
	else			List_pos = Data_Pos;
	WallTypeList();
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);}  
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);}  
}
void CALLB WALL_Listbox(ads_callback_packet *cpkt)
{
	struct WallDataList *p_POS = NULL;
	short n_Height, n_Width;
    int i, pos = 0;;

	List_pos = _ttoi(cpkt->value);  
	ads_set_tile(WALL_HDLG, _T("list1"), cpkt->value);  
	
	pos = List_pos/9;

	p_POS = p_HEAD;
	if(pos != Next_pos )//&& Next_pos > 0)
	{
		for(i=0;i<9*(pos);i++)	   p_POS = p_POS->next;
		if(pos < Next_Cnt_tot)	   End_Pos = 9;
		else 					   End_Pos = (Tot_data%9)+1;
		for(i=0;i<End_Pos;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
			VectorImageDraw(WALL_HDLG, p_POS, 0);
			p_POS = p_POS->next;
		}					
		for(i=End_Pos;i<9;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], _T("")); 
			ads_dimensions_tile(WALL_HDLG, Wall_Slide[i], &n_Width, &n_Height);
			ads_start_image(WALL_HDLG, Wall_Slide[i]);
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();
		}
		Data_Pos = List_pos%9;
		ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
		Next_pos = pos;		
	}
	
	ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
	Data_Pos = List_pos%9;
	ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
	UserWall_Setting();

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
}

void CALLB WALL_Home(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

	int i;
	struct WallDataList *p_POS = NULL;
	short n_Height, n_Width;

	ads_mode_tile(WALL_HDLG, _T("prev"), 1); 
	ads_mode_tile(WALL_HDLG, _T("next"), 0); 

	if(Next_Cnt_tot == 0)
	{
		End_Pos =  Tot_data % 9;
		if(file_acess_type != 2)	{	End_Pos--;	}
	}
	else	End_Pos = 9;

	if(Next_pos > 0 || file_acess_type == 2) // delete
	{
		//Slide_Open();
		//End_Pos = Slide_Read();
		//fclose(Wall_fp);
		p_POS = p_HEAD;
		for(i=0;i<End_Pos;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
			VectorImageDraw(WALL_HDLG, p_POS, 0);
			p_POS = p_POS->next;
		}
		for(i=End_Pos+1;i<9;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], _T(""));  
			ads_dimensions_tile(WALL_HDLG, Wall_Slide[i], &n_Width, &n_Height);
			ads_start_image(WALL_HDLG, Wall_Slide[i]);
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();
		}
		//ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
		if(Tot_data != -1) // when there is nothing 
		{
			ads_mode_tile(WALL_HDLG, Wall_Slide[0], 4);
			Next_pos = 0;
			Data_Pos = 0;	 List_pos = 0;
			ads_set_tile(WALL_HDLG, _T("list1"), _T("0"));  
			UserWall_Setting();
		}
		return;
	}
	if(Data_Pos > 0)
	{
		ads_mode_tile(WALL_HDLG, Wall_Slide[Data_Pos], 4);
		ads_mode_tile(WALL_HDLG, Wall_Slide[0], 4);
		Data_Pos = 0;
	}
	ads_set_tile(WALL_HDLG, _T("list1"), _T("0"));//List_pos  
	UserWall_Setting();
}



void CALLB WALL_Prev(ads_callback_packet *cpkt)
{
	int i;
	struct WallDataList *p_POS = NULL;
	//short n_Height, n_Width;
	TCHAR buf[5];  

	if(Data_Pos == 0 && Next_pos == 0)	return;
	if(Data_Pos == 0 && Next_pos > 0)
	{
		//Slide_Open();
		//for(i=0;i<WallType_Cnt;i++)
		//{
		//	End_Pos = Slide_Read();
		//}
		//fclose(Wall_fp);
		p_POS = p_HEAD;
		for(i=0;i<(9*(Next_pos-1));i++)	   p_POS = p_POS->next;
		for(i=0;i<9;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
			VectorImageDraw(WALL_HDLG, p_POS, 0);
			p_POS = p_POS->next;
		}					
		Next_pos--;
		
		//ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
		ads_mode_tile(cpkt->dialog, Wall_Slide[8], 4);
		Data_Pos = 8;
		List_pos = Data_Pos + (9*Next_pos);
		_itot(List_pos,buf,10);  
		ads_set_tile(WALL_HDLG, _T("list1"), buf);	    
		
		return;
	}
	//if(Data_Pos > 0 && Next_pos > 0)
	{
		ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos--], 4);
		ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
	}
	List_pos = Data_Pos + (9*Next_pos);
	_itot(List_pos,buf,10);  
	ads_set_tile(WALL_HDLG, _T("list1"), buf);  
	
	if(List_pos == Tot_data){	ads_mode_tile(WALL_HDLG, _T("prev"), 0);ads_mode_tile(WALL_HDLG, _T("next"), 1);	} 
	else if(List_pos == 0)	{	ads_mode_tile(WALL_HDLG, _T("prev"), 1);ads_mode_tile(WALL_HDLG, _T("next"), 0);	} 
	else					{	ads_mode_tile(WALL_HDLG, _T("prev"), 0);ads_mode_tile(WALL_HDLG, _T("next"), 0);	} 
	UserWall_Setting();
}


void CALLB WALL_Next(ads_callback_packet *cpkt)
{
	int i;
	struct WallDataList *p_POS = NULL;
	short n_Height, n_Width;
	TCHAR buf[5];  

	End_Pos = 0;

	if((Next_Cnt_tot-1 == Next_pos && Data_Pos == 8)||(Next_Cnt_tot == Next_pos))
	{
		End_Pos =  Tot_data % 9; 
		//End_Pos--;
	}
	else	End_Pos = 8;

	if(Data_Pos == 8)
	{
		//Slide_Open();
		//for(i=0;i<=WallType_Cnt+1;i++)
		//{
		//	End_Pos = Slide_Read();
		//}
		//fclose(Wall_fp);
		p_POS = p_HEAD;
		for(i=0;i<(9*(Next_pos+1));i++)	   p_POS = p_POS->next;
		for(i=0;i<End_Pos+1;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
		    VectorImageDraw(WALL_HDLG, p_POS, 0);
			p_POS = p_POS->next;
		}		
		for(i=End_Pos+1;i<9;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], _T(""));  
			ads_dimensions_tile(WALL_HDLG, Wall_Slide[i], &n_Width, &n_Height);
			ads_start_image(WALL_HDLG, Wall_Slide[i]);
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();
		}	
		
		// Eun code ----------------- 98.1.15
		// next button의 마지막 한계를 못찾고 계속 도는 오류.
		if(End_Pos > -1)		{		Next_pos++;		}

		//ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
		ads_mode_tile(cpkt->dialog, Wall_Slide[0], 4);
		Data_Pos = 0;
		List_pos = Data_Pos + (9*Next_pos);
		_itot(List_pos,buf,10);  
		ads_set_tile(WALL_HDLG, _T("list1"), buf);  

		return;
	}		  
	if(End_Pos	> Data_Pos)
	{
		ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos++], 4);
		ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
	}
	List_pos = Data_Pos + (9*Next_pos);
	_itot(List_pos,buf,10);  
	ads_set_tile(WALL_HDLG, _T("list1"), buf);  

	if(List_pos == Tot_data){	ads_mode_tile(WALL_HDLG, _T("prev"), 0);ads_mode_tile(WALL_HDLG, _T("next"), 1);	} 
	else if(List_pos == 0)	{	ads_mode_tile(WALL_HDLG, _T("prev"), 1);ads_mode_tile(WALL_HDLG, _T("next"), 0);	} 
	else					{	ads_mode_tile(WALL_HDLG, _T("prev"), 0);ads_mode_tile(WALL_HDLG, _T("next"), 0);	} 

	UserWall_Setting();
}


void CALLB WALL_End(ads_callback_packet *cpkt)
{
	int i;
	struct WallDataList *p_POS = NULL;
	short n_Height, n_Width;
    TCHAR buf[5]; 

	End_Pos =  Tot_data % 9;
	ads_mode_tile(WALL_HDLG, _T("prev"), 0); 
	ads_mode_tile(WALL_HDLG, _T("next"), 1); 
//End_Pos--;
	//WallType_Cnt = 0;
//
//	Slide_Open();
//	while(1)
//	{
//		if((End_Pos = Slide_Read()) == -1 || End_Pos < 9)	break;
//		WallType_Cnt++;
//	}
//	fclose(Wall_fp);

	p_POS = p_HEAD;
	for(i=0;i<(9*Next_Cnt_tot);i++)	   p_POS = p_POS->next;
	for(i=0;i<End_Pos+1;i++)
	{
		ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
		VectorImageDraw(WALL_HDLG, p_POS, 0);
		p_POS = p_POS->next;
	}	
	for(i=End_Pos+1;i<9;i++)
	{
		ads_set_tile(WALL_HDLG, Wall_Desc[i], _T("")); 
		ads_dimensions_tile(WALL_HDLG, Wall_Slide[i], &n_Width, &n_Height);
	    ads_start_image(WALL_HDLG, Wall_Slide[i]);
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();
	}				
	if((Next_Cnt_tot == Next_pos) && (file_acess_type != 0))  // not append
		ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
	ads_mode_tile(cpkt->dialog, Wall_Slide[End_Pos], 4);
	
	Data_Pos = End_Pos;
	Next_pos = Next_Cnt_tot;
	List_pos = Data_Pos + (9*Next_pos);
	_itot(List_pos,buf,10); 
	ads_set_tile(WALL_HDLG, _T("list1"), buf); 
	UserWall_Setting();
}

void CALLB WALL_Delete(ads_callback_packet *cpkt)
{
	struct WallDataList *pTEMP = NULL, *p_POS = NULL;
	int i, cnt=0;
	short n_Height, n_Width;

	if(End_Pos == -1 && Next_pos == 0)	{	return;	}
	file_acess_type = 2;
	
	// structure update (for delete)
	pTEMP = p_HEAD;
	if(List_pos == Tot_data)
	{
		if(List_pos == 0)	{	p_HEAD = NULL;	}
		for(i=0;i<Tot_data-1;i++)
		{
			pTEMP = pTEMP->next;
			cnt++;
		}
		pTEMP->next = NULL;	 // for delete
	}
	else
	{
		if(List_pos == 0)	{	p_HEAD = p_HEAD->next;	}
		for(i=0;i<List_pos-1;i++)
		{
			pTEMP = pTEMP->next;
			cnt++;
		}
		pTEMP->next = pTEMP->next->next; // for delete
	}

	// position setting
	if(Tot_data > 0) Tot_data--;
	if(List_pos > 0) List_pos--;
	if(Data_Pos == 0 && Next_pos != 0)
	{
		End_Pos = Data_Pos = 8;
		Next_pos--;
	}
	else
	{	
		Data_Pos--;				
		if(Next_pos == Next_Cnt_tot)	End_Pos--;		 
	}
	if((Next_pos != Next_Cnt_tot) && End_Pos == 8)
	{
		Next_Cnt_tot = Tot_data / 9;
	}
//	if(Next_pos	> 0) 
	
	// Data index update!!!!!!!
	if(p_HEAD != NULL)
	{
		pTEMP = p_HEAD;
		for(i=0;i<Tot_data+1;i++)
		{
			pTEMP->index = i;
			pTEMP = pTEMP->next;
		}
	}

	// file update
	Wall_Info_Write();  
	
	// display vector image
	if(p_HEAD == NULL)
	{
		for(i=0;i<9;i++)
		{
			ads_set_tile(WALL_HDLG, Wall_Desc[i], _T("")); 
			ads_dimensions_tile(WALL_HDLG, Wall_Slide[i], &n_Width, &n_Height);
			ads_start_image(WALL_HDLG, Wall_Slide[i]);
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();
		}
	}
	else
	{
		if(Next_pos != Next_Cnt_tot)
		{
			//if(Data_Pos == End_Pos)  // 중간 page로 넘어갈땐 모든 slide를 뿌린다.
			//{
				p_POS = p_HEAD;
				for(i=0;i<(9*Next_pos);i++)	   p_POS = p_POS->next;

				for(i=0;i<9;i++)
				{
					ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
					VectorImageDraw(WALL_HDLG, p_POS, 0);
					p_POS = p_POS->next;
				}
			//}
		}
		else  // 마지막 page에서 지울때
		{
			
			if(Tot_data != List_pos || (Data_Pos == 8)) 
				// 중간 slide를 지울땐 마지막 slide위치까지 뿌리고 지워진 slide위치는 reset!!
				//그러나 1번째 slide를 지울땐 다시뿌려주기만 한다..
			{
			//ads_printf("\n마지막page에서 중간 slide를 지울때");
				p_POS = p_HEAD;
				for(i=0;i<(9*Next_pos);i++)	   p_POS = p_POS->next;

				for(i=0;i<End_Pos+1;i++)
				{
					ads_set_tile(WALL_HDLG, Wall_Desc[i], p_POS->wallname);
					VectorImageDraw(WALL_HDLG, p_POS, 0);
					p_POS = p_POS->next;
				}
			}

			// 지워진 slide위치 reset!!
			// 마지막 slide를 지웠다면 이 부분만 실행.(단, 1번째 slide를 지울땐 제외)
			//
			if(Data_Pos != 8)
			{
				//ads_printf("\n마지막page에서 마지막 slide를 지울때");
				ads_set_tile(WALL_HDLG, Wall_Desc[End_Pos+1], _T("")); 
				ads_dimensions_tile(WALL_HDLG, Wall_Slide[End_Pos+1], &n_Width, &n_Height);
				ads_start_image(WALL_HDLG, Wall_Slide[End_Pos+1			]);
				ads_fill_image(0, 0, n_Width, n_Height, 0);
				ads_end_image();
			}
		}
	}

	if(p_HEAD != NULL)
	{
		if(WUD_STATUS == 1)
		{
			if(Next_pos != 0 && List_pos != 9)
			{
				ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
			}
			ads_mode_tile(cpkt->dialog, Wall_Slide[List_pos], 4);
		}

		if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
		else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
		else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	}
	else
	{
		//ads_mode_tile(cpkt->dialog, Wall_Slide[List_pos], 4);
		ads_mode_tile(WALL_HDLG, _T("next"), 1); 
		ads_mode_tile(WALL_HDLG, _T("prev"), 1); 
		ads_mode_tile(WALL_HDLG, _T("modify"), 1); 
		ads_mode_tile(WALL_HDLG, _T("delete"), 1); 
	}
	// update Listbox
	WallTypeList();	 
   	
	UserWall_Setting();

	if(p_HEAD == NULL)
	{
		Data_Pos = 0, End_Pos = -1, Next_Cnt_tot = -1, Next_pos = -1, Tot_data = -1, List_pos = 0;	
	}
    ads_retvoid();

}


void CALLB WALL_Append(ads_callback_packet *cpkt)
{
	int idx = 0, flag = TRUE;

	file_acess_type = 0;
    if (ads_load_dialog(SearchDCLPath(_T("wall.dcl")), &WUD_DCLID) == RTNORM) 
    {
       ads_new_dialog(_T("wall_edit"), WUD_DCLID, (CLIENTFUNC)0, &WUD_HDLG); 
	   
	   UserwallInitialize( WUD_HDLG, 0);

	   Edit_DCL_ACTION_TILE();
	   
	   ads_start_dialog(WUD_HDLG, &WUD_STATUS);
    } // if loop
    ads_unload_dialog(WUD_DCLID);

  	if(WUD_STATUS)
	{
		if(p_HEAD != NULL)
		{
			ads_mode_tile(WALL_HDLG, _T("home"), 0); 
			ads_mode_tile(WALL_HDLG, _T("end"), 0); 
			ads_mode_tile(WALL_HDLG, _T("modify"), 0); 
			ads_mode_tile(WALL_HDLG, _T("delete"), 0); 
			ads_mode_tile(WALL_HDLG, _T("prev"), 0); 
			if(Next_Cnt_tot != 0)
			{	ads_mode_tile(WALL_HDLG, _T("next"), 0);	}  
		}
	}

	WallTypeList();	 // update Listbox
	WALL_End(cpkt);  // slide update
	//WallTypeList();	   // update Listbox
	UserWall_Setting();

    ads_retvoid();
}


void CALLB WALL_Modify(ads_callback_packet *cpkt)
{
	int idx = 0, flag = TRUE;
	
	file_acess_type = 1;
    if (ads_load_dialog(SearchDCLPath(_T("wall.dcl")), &WUD_DCLID) == RTNORM)  
    {
       ads_new_dialog(_T("wall_edit"), WUD_DCLID, (CLIENTFUNC)0, &WUD_HDLG);  
	   
	   //idx = Data_Pos * (Next_pos + 1);

	   UserwallInitialize( WUD_HDLG, List_pos);

	   Edit_DCL_ACTION_TILE();
	   ads_start_dialog(WUD_HDLG, &WUD_STATUS);
       
    } // if loop
    ads_unload_dialog(WUD_DCLID);

	if(WUD_STATUS == 1)
	{
		if(Next_pos != 0 && List_pos != 9) 	ads_mode_tile(cpkt->dialog, Wall_Slide[Data_Pos], 4);
		ads_mode_tile(cpkt->dialog, Wall_Slide[List_pos], 4);
	}

	if(List_pos >= Tot_data){	ads_mode_tile(WALL_HDLG, _T("next"), 1);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 
	else if(List_pos <= 0)	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 1);} 
	else	{	ads_mode_tile(WALL_HDLG, _T("next"), 0);ads_mode_tile(WALL_HDLG, _T("prev"), 0);} 

	WallTypeList();	 // update Listbox
   	UserWall_Setting();
    ads_retvoid();
}


int UserwallInitialize(ads_hdlg dbuserwall, int index)
{
	struct WallDataList *p_TEMP;
	TCHAR slidename[20]; 
	//insulation slide
	c_sld_image(dbuserwall, Ins_Slide[0], _T("CADP0(ctm1)")); 
    c_sld_image(dbuserwall, Ins_Slide[1], _T("CADP0(ctm2)")); 
    c_sld_image(dbuserwall, Ins_Slide[2], _T("CADP0(ctm3)")); 
    c_sld_image(dbuserwall, Ins_Slide[3], _T("CADP0(ctm4)")); 
	
	if(file_acess_type == 0)	// append key
	{
		p_TEMP = (struct WallDataList *) malloc(sizeof(struct WallDataList));

		p_TEMP->index = Tot_data + 1;				
		// initailization	
		_tcscpy(p_TEMP->ins_type, _T("0")); 
		_tcscpy(p_TEMP->wallname, _T("")); 
		_tcscpy(p_TEMP->wall_line1_Layer, _T("0")); 
		_tcscpy(p_TEMP->wall_Thick1, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch1, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch_ang1, _T("")); 
		_tcscpy(p_TEMP->wall_line2_Layer, _T("")); 
		_tcscpy(p_TEMP->wall_Thick2, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch2, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch_ang2, _T("")); 
		_tcscpy(p_TEMP->wall_line3_Layer, _T("")); 
		_tcscpy(p_TEMP->wall_Thick3, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch3, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch_ang3, _T("")); 
		_tcscpy(p_TEMP->wall_line4_Layer, _T("")); 
		_tcscpy(p_TEMP->wall_Thick4, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch4, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch_ang4, _T("")); 
		_tcscpy(p_TEMP->wall_line5_Layer, _T("")); 
		_tcscpy(p_TEMP->wall_Thick5, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch5, _T("")); 
		_tcscpy(p_TEMP->wall_Hatch_ang5, _T("")); 
		_tcscpy(p_TEMP->wall_line6_Layer, _T("")); 
		_tcscpy(p_TEMP->wall_line1_chk, _T("0")); 
		_tcscpy(p_TEMP->wall_line2_chk, _T("0")); 
		_tcscpy(p_TEMP->wall_line3_chk, _T("0")); 
		_tcscpy(p_TEMP->wall_line4_chk, _T("0")); 
		_tcscpy(p_TEMP->wall_line5_chk, _T("0")); 
		_tcscpy(p_TEMP->wall_line6_chk, _T("0")); 
		_tcscpy(p_TEMP->cen_Offset, _T("0")); 
		p_TEMP->next = NULL;

		pCUR = (struct WallDataList *) malloc(sizeof(struct WallDataList));
		pCUR = p_TEMP;
	}
	else if(file_acess_type == 1)  // modify key
	{
		p_TEMP = p_HEAD;

		// searching structure and pointing p_TEMP structure
		p_TEMP = StructureIndex(p_HEAD, index);

		pCUR = p_TEMP;
	}
	
	// Wall's info. setting
	ads_set_tile(dbuserwall, _T("wn"), p_TEMP->wallname); 
	
	// toggle switch setting			
	if(_tcscmp(p_TEMP->wall_line1_chk, _T("0")) == 0) 
	{		
		ads_set_tile(dbuserwall, _T("chk1"), _T("0")); 
		ads_mode_tile(dbuserwall, _T("lay1_1"), 1); 
		ads_mode_tile(dbuserwall, _T("lay1_2"), 1); 
	}
	else
	{
		ads_set_tile(dbuserwall, _T("chk1"), _T("1")); 
		ads_mode_tile(dbuserwall, _T("lay1_1"), 0); 
		ads_mode_tile(dbuserwall, _T("lay1_2"), 0); 

		if(_tcscmp(p_TEMP->wall_line1_Layer, _T("0")) == 0) 
			ads_set_tile(dbuserwall, _T("lay1_1"), _T("1")); 
		else
			ads_set_tile(dbuserwall, _T("lay1_2"), _T("1")); 
	}

	if(_tcscmp(p_TEMP->wall_line2_chk, _T("0")) == 0) 
	{
		ads_set_tile(dbuserwall, _T("chk2"), _T("0")); 
		ads_mode_tile(dbuserwall, _T("thick1"), 1); 
		ads_mode_tile(dbuserwall, _T("0"), 1); 
		ads_mode_tile(dbuserwall, _T("hat1"), 1); 
		ads_mode_tile(dbuserwall, _T("lay2_1"), 1); 
		ads_mode_tile(dbuserwall, _T("lay2_2"), 1); 
	}
	else	
	{
		ads_set_tile(dbuserwall, _T("chk2"), _T("1")); 
		ads_mode_tile(dbuserwall, _T("thick1"), 0); 
		ads_mode_tile(dbuserwall, _T("0"), 0); 
		//ads_mode_tile(dbuserwall, "hat1", 0);
		ads_mode_tile(dbuserwall, _T("lay2_1"), 0); 
		ads_mode_tile(dbuserwall, _T("lay2_2"), 0); 

		if(_tcscmp(p_TEMP->wall_line2_Layer, _T("0")) == 0) 
			ads_set_tile(dbuserwall, _T("lay2_1"), _T("1")); 
		else
			ads_set_tile(dbuserwall, _T("lay2_2"), _T("1")); 
		ads_set_tile(dbuserwall, _T("thick1"), p_TEMP->wall_Thick1); 
		ads_set_tile(dbuserwall, _T("hat1"), p_TEMP->wall_Hatch_ang1); 

		_stprintf(slidename, _T("acad(%s)"), p_TEMP->wall_Hatch1); 
		c_sld_image(dbuserwall, _T("0"), slidename); 
	}
	if(_tcscmp(p_TEMP->wall_line3_chk, _T("0")) == 0) 
	{
		ads_set_tile(dbuserwall, _T("chk3"), _T("0")); 
		ads_mode_tile(dbuserwall, _T("thick2"), 1); 
		ads_mode_tile(dbuserwall, _T("1"), 1); 
		ads_mode_tile(dbuserwall, _T("hat2"), 1); 
		ads_mode_tile(dbuserwall, _T("lay3_1"), 1); 
		ads_mode_tile(dbuserwall, _T("lay3_2"), 1); 
	}
	else	
	{
		ads_set_tile(dbuserwall, _T("chk3"), _T("1")); 
		ads_mode_tile(dbuserwall, _T("thick2"), 0); 
		ads_mode_tile(dbuserwall, _T("1"), 0); 
		//ads_mode_tile(dbuserwall, "hat2", 0);
		ads_mode_tile(dbuserwall, _T("lay3_1"), 0); 
		ads_mode_tile(dbuserwall, _T("lay3_2"), 0); 

		if(_tcscmp(p_TEMP->wall_line3_Layer, _T("0")) == 0) 
			ads_set_tile(dbuserwall, _T("lay3_1"), _T("1")); 
		else
			ads_set_tile(dbuserwall, _T("lay3_2"), _T("1")); 

		ads_set_tile(dbuserwall, _T("thick2"), p_TEMP->wall_Thick2); 
		ads_set_tile(dbuserwall, _T("hat2"), p_TEMP->wall_Hatch_ang2); 

		_stprintf(slidename, _T("acad(%s)"), p_TEMP->wall_Hatch2); 
		c_sld_image(dbuserwall, _T("1"), slidename); 
	}
	if(_tcscmp(p_TEMP->wall_line4_chk, _T("0")) == 0) 
	{
		ads_set_tile(dbuserwall, _T("chk4"), _T("0")); 
		ads_mode_tile(dbuserwall, _T("thick3"), 1); 
		ads_mode_tile(dbuserwall, _T("2"), 1); 
		ads_mode_tile(dbuserwall, _T("hat3"), 1); 
		ads_mode_tile(dbuserwall, _T("lay4_1"), 1); 
		ads_mode_tile(dbuserwall, _T("lay4_2"), 1); 
	}
	else	
	{
		ads_set_tile(dbuserwall, _T("chk4"), _T("1")); 
		ads_mode_tile(dbuserwall, _T("thick3"), 0); 
		ads_mode_tile(dbuserwall, _T("2"), 0); 
		//ads_mode_tile(dbuserwall, "hat3", 0);
		ads_mode_tile(dbuserwall, _T("lay4_1"), 0); 
		ads_mode_tile(dbuserwall, _T("lay4_2"), 0); 

		if(_tcscmp(p_TEMP->wall_line4_Layer, _T("0")) == 0) 
			ads_set_tile(dbuserwall, _T("lay4_1"), _T("1")); 
		else
			ads_set_tile(dbuserwall, _T("lay4_2"), _T("1")); 

		ads_set_tile(dbuserwall, _T("thick3"), p_TEMP->wall_Thick3); 
		ads_set_tile(dbuserwall, _T("hat3"), p_TEMP->wall_Hatch_ang3); 

		_stprintf(slidename, _T("acad(%s)"), p_TEMP->wall_Hatch3); 
		c_sld_image(dbuserwall, _T("2"), slidename); 
	}
	if(_tcscmp(p_TEMP->wall_line5_chk, _T("0")) == 0) 
	{
		ads_set_tile(dbuserwall, _T("chk5"), _T("0")); 
		ads_mode_tile(dbuserwall, _T("thick4"), 1); 
		ads_mode_tile(dbuserwall, _T("3"), 1); 
		ads_mode_tile(dbuserwall, _T("hat4"), 1); 
		ads_mode_tile(dbuserwall, _T("lay5_1"), 1); 
		ads_mode_tile(dbuserwall, _T("lay5_2"), 1); 
	}
	else	
	{
		ads_set_tile(dbuserwall, _T("chk5"), _T("1")); 
		ads_mode_tile(dbuserwall, _T("thick4"), 0); 
		ads_mode_tile(dbuserwall, _T("3"), 0); 
		//ads_mode_tile(dbuserwall, "hat4", 0);
		ads_mode_tile(dbuserwall, _T("lay5_1"), 0); 
		ads_mode_tile(dbuserwall, _T("lay5_2"), 0); 

		if(_tcscmp(p_TEMP->wall_line5_Layer, _T("0")) == 0) 
			ads_set_tile(dbuserwall, _T("lay5_1"), _T("1")); 
		else
			ads_set_tile(dbuserwall, _T("lay5_2"), _T("1")); 

		ads_set_tile(dbuserwall, _T("thick4"), p_TEMP->wall_Thick4); 
		ads_set_tile(dbuserwall, _T("hat4"), p_TEMP->wall_Hatch_ang4); 

		_stprintf(slidename, _T("acad(%s)"), p_TEMP->wall_Hatch4); 
		c_sld_image(dbuserwall, _T("3"), slidename); 
	}
	if(_tcscmp(p_TEMP->wall_line6_chk, _T("0")) == 0) 
	{
		ads_set_tile(dbuserwall, _T("chk6"), _T("0")); 
		ads_mode_tile(dbuserwall, _T("thick5"), 1); 
		ads_mode_tile(dbuserwall, _T("4"), 1); 
		ads_mode_tile(dbuserwall, _T("hat5"), 1); 
		ads_mode_tile(dbuserwall, _T("lay6_1"), 1); 
		ads_mode_tile(dbuserwall, _T("lay6_2"), 1); 
	}
	else	
	{
		ads_set_tile(dbuserwall, _T("chk6"), _T("1")); 
		ads_mode_tile(dbuserwall, _T("thick5"), 0); 
		ads_mode_tile(dbuserwall, _T("4"), 0); 
		//ads_mode_tile(dbuserwall, "hat5", 0);
		ads_mode_tile(dbuserwall, _T("lay5_1"), 0); 
		ads_mode_tile(dbuserwall, _T("lay5_2"), 0); 

		if(_tcscmp(p_TEMP->wall_line6_Layer, _T("0")) == 0) 
			ads_set_tile(dbuserwall, _T("lay6_1"), _T("1")); 
		else
			ads_set_tile(dbuserwall, _T("lay6_2"), _T("1")); 

		ads_set_tile(dbuserwall, _T("thick5"), p_TEMP->wall_Thick5); 
		ads_set_tile(dbuserwall, _T("hat5"), p_TEMP->wall_Hatch_ang5); 

		_stprintf(slidename, _T("acad(%s)"), p_TEMP->wall_Hatch5); 
		c_sld_image(dbuserwall, _T("4"), slidename); 
	}
	
	// Insulation setting
	ads_mode_tile(dbuserwall, Ins_Slide[_ttoi(p_TEMP->ins_type)], 4); 
	//Insulation distance
	//ads_set_tile(dbuserwall, "id", p_TEMP->cap_dist);
	// Center line offset
	ads_set_tile(dbuserwall, _T("os"), p_TEMP->cen_Offset); 

	VectorImageDraw(dbuserwall, p_TEMP, 9);
	return TRUE;
}


void Edit_DCL_ACTION_TILE()
{
	ads_action_tile(WALL_HDLG, _T("ctm1"), Edit_slide); 
	ads_action_tile(WALL_HDLG, _T("ctm2"), Edit_slide); 
	ads_action_tile(WALL_HDLG, _T("ctm3"), Edit_slide); 
	ads_action_tile(WALL_HDLG, _T("ctm4"), Edit_slide); 
	ads_action_tile(WALL_HDLG, _T("wn"), Edit_wallname); 
	ads_action_tile(WALL_HDLG, _T("lay1_1"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("lay1_2"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("thick1"), Edit_thick1); 
	ads_action_tile(WALL_HDLG, _T("0"), Edit_hatch1); 
	ads_action_tile(WALL_HDLG, _T("hat1"), Edit_hatch_ang1); 
	ads_action_tile(WALL_HDLG, _T("lay2_1"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("lay2_2"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("thick2"), Edit_thick1); 
	ads_action_tile(WALL_HDLG, _T("1"), Edit_hatch1); 
	ads_action_tile(WALL_HDLG, _T("hat2"), Edit_hatch_ang1); 
	ads_action_tile(WALL_HDLG, _T("lay3_1"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("lay3_2"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("thick3"), Edit_thick1); 
	ads_action_tile(WALL_HDLG, _T("2"), Edit_hatch1); 
	ads_action_tile(WALL_HDLG, _T("hat3"), Edit_hatch_ang1); 
	ads_action_tile(WALL_HDLG, _T("lay4_1"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("lay4_2"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("thick4"), Edit_thick1); 
	ads_action_tile(WALL_HDLG, _T("3"), Edit_hatch1); 
	ads_action_tile(WALL_HDLG, _T("hat4"), Edit_hatch_ang1); 
	ads_action_tile(WALL_HDLG, _T("lay5_1"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("lay5_2"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("thick5"), Edit_thick1); 
	ads_action_tile(WALL_HDLG, _T("4"), Edit_hatch1); 
	ads_action_tile(WALL_HDLG, _T("hat5"), Edit_hatch_ang1); 
	ads_action_tile(WALL_HDLG, _T("lay6_1"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("lay6_2"), Edit_layer1); 
	ads_action_tile(WALL_HDLG, _T("os"), Edit_offset); 
	ads_action_tile(WALL_HDLG, _T("chk1"), Edit_chk1); 
	ads_action_tile(WALL_HDLG, _T("chk2"), Edit_chk1); 
	ads_action_tile(WALL_HDLG, _T("chk3"), Edit_chk1); 
	ads_action_tile(WALL_HDLG, _T("chk4"), Edit_chk1); 
	ads_action_tile(WALL_HDLG, _T("chk5"), Edit_chk1); 
	ads_action_tile(WALL_HDLG, _T("chk6"), Edit_chk1); 

	ads_action_tile(WALL_HDLG, _T("accept"), Edit_accept_OK); 
	ads_action_tile(WALL_HDLG, _T("cancel"), Edit_accept_CANCEL); 
}


void CALLB Edit_slide(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT], Buf[2]; 
	
	ads_mode_tile(WUD_HDLG, Ins_Slide[_ttoi(pCUR->ins_type)], 4);	//cpkt->dialog  

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 

	if (_tcscmp(newtile, _T("ctm1")) == 0)  
    {
        UserWallMethod = 1;
    }
    else if (_tcscmp(newtile, _T("ctm2")) == 0)  
    {
        UserWallMethod = 2;
    }
    else if (_tcscmp(newtile, _T("ctm3")) == 0)  
    {
        UserWallMethod = 3;
    }
    else if (_tcscmp(newtile, _T("ctm4")) == 0)  
    {
        UserWallMethod = 4;
    }
	_itot(UserWallMethod-1, Buf, 10);  
	_tcscpy(pCUR->ins_type, Buf);  

	ads_mode_tile(WUD_HDLG, Ins_Slide[UserWallMethod-1], 4);

	VectorImageDraw(WUD_HDLG, pCUR, 9);
}
void CALLB Edit_wallname(ads_callback_packet *cpkt)
{
	struct WallDataList *pTemp = NULL;
//	char wallname[20]="\0";
	int i;

	_tcscpy(wallname, cpkt->value); 

	if(p_HEAD == NULL)
	{
		p_HEAD = (struct WallDataList *) malloc(sizeof(struct WallDataList));
		_tcscpy(pCUR->wallname, cpkt->value); 
		pCUR->next = NULL;
		p_HEAD = pCUR;	 
	}
	else
	{
		pTemp = p_HEAD;
		
		for(i=0;i<Tot_data+1;i++)
		{
			if(pCUR->index == i)	{	pTemp = pTemp->next;	continue;	}
			if(_tcscmp(wallname, pTemp->wallname) == 0)  
			{
				ads_alert(_T("Already exist name. \nInput Different name."));  
				return;
			}
			pTemp = pTemp->next;
		}
		_tcscpy(pCUR->wallname, cpkt->value);  
	}
}
void CALLB Edit_thick1(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT], tmp[10];  
	int idx = 0;
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT);  
	idx = _ttoi(newtile+5);  

	switch(idx)
	{
	case 1:	_tcscpy(pCUR->wall_Thick1, cpkt->value);  
			break;
	case 2:	_tcscpy(pCUR->wall_Thick2, cpkt->value);  
			break;
	case 3:	_tcscpy(pCUR->wall_Thick3, cpkt->value);  
			break;  
	case 4:	_tcscpy(pCUR->wall_Thick4, cpkt->value);  
			break;
	case 5:	_tcscpy(pCUR->wall_Thick5, cpkt->value);  
			break;
	default: break;
	} 

	Wall_total_thick();

	// automation align center offset 	 
	_itot(_ttoi(pCUR->total_thick)/2, tmp, 10); 
	_tcscpy(pCUR->cen_Offset, tmp); 
	ads_set_tile(cpkt->dialog, _T("os"), pCUR->cen_Offset); 

	VectorImageDraw(cpkt->dialog, pCUR, 9);
}



void CALLB Edit_hatch1(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
    TCHAR slidename[20];	 									
	TCHAR slide_key[7][7] = { _T("0"), _T("1"), _T("2"), _T("3"), _T("4"), _T("5"), _T("6") }; 
	TCHAR text_key[7][7] = { _T("hat1"), _T("hat2"), _T("hat3"), _T("hat4"), _T("hat5"), _T("hat6"), _T("hat7") }; 
	TCHAR wall_hatch[4][7] = { _T("ansi31"), _T("ansi37"), _T("rconc"), _T("none") }; 
	int idx = 0, ck = 0;
    short n_Height, n_Width;
    int dbstatus,i;
    ads_hdlg hdlg;
    TCHAR *KeyArray[]={ _T("0"), _T("1"), _T("2"), _T("3") }; 
    TCHAR key1[5],sldname[15]; 

	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	idx = _ttoi(newtile); 
	
   if(ads_load_dialog(SearchDCLPath(_T("hatch.dcl")),&dclID)!=RTNORM){ 

	   ads_printf(_T("\nCan't find 'hatch.dcl' file!")); 
       return ;
       //ads_exit(1);
   }

   if(ads_new_dialog(_T("wall_hatch"),dclID,NULLCB,&hdlg) != RTNORM){ 

		ads_printf(_T("\nUnable to initialize dialogue box called")); 
		ads_unload_dialog(dclID);
		return ;
		//ads_exit(1);
   }

	// Eun code ---------------- start
   for(i=0;i<4;i++){
	  if(i == 3)
	  {
		  ads_dimensions_tile(hdlg, KeyArray[3], &n_Width, &n_Height);
		  ads_start_image(hdlg, KeyArray[3]);
		  ads_fill_image(0, 0, n_Width, n_Height, 0);
		  ads_end_image();
		  ads_set_tile(hdlg,_T("il3"),wall_hatch[3]); 
	  }
	  else
	  {
		  _stprintf(key1,_T("il%d"),i);  
		  _stprintf(sldname,_T("acad(%s)"),wall_hatch[start+i]);  
		  c_sld_image(hdlg,KeyArray[i],sldname);
		  ads_set_tile(hdlg,key1,wall_hatch[start+i]);
	  }
      ads_action_tile(hdlg,KeyArray[i], (CLIENTFUNC)wall_hat_pat);
   }
	// Eun code ---------------- end

   ads_start_dialog(hdlg,&dbstatus);
   ads_unload_dialog(dclID);

   if(dbstatus != 1)	return;
   if(dbstatus == 1)
   {
		switch(acadhattype)
		{
		case 0:	_stprintf(slidename, _T("acad(%s)"), hatname);  
				break;
		case 1:	_stprintf(slidename, _T("acad(%s)"), hatname);  
				break; 
		case 2:	_stprintf(slidename, _T("acad(%s)"), hatname);  
				break;
		case 3:	
				ads_dimensions_tile(cpkt->dialog, slide_key[idx], &n_Width, &n_Height);
				ads_start_image(cpkt->dialog, slide_key[idx]);
				ads_fill_image(0, 0, n_Width, n_Height, 0);
				ads_end_image();
	    		ads_mode_tile(cpkt->dialog, text_key[idx], 0);
				break;
		default: break;
		} 
   }
   if(acadhattype != 3)
   {
		c_sld_image(cpkt->dialog, slide_key[idx], slidename);
		ads_mode_tile(cpkt->dialog, text_key[idx], 0);
   }
	switch(idx)
	{
	case 0:	_tcscpy(pCUR->wall_Hatch1, hatname); 
			break;
	case 1:	_tcscpy(pCUR->wall_Hatch2, hatname); 
			break;
	case 2:	_tcscpy(pCUR->wall_Hatch3, hatname); 
			break; 
	case 3:	_tcscpy(pCUR->wall_Hatch4, hatname); 
			break;
	case 4:	_tcscpy(pCUR->wall_Hatch2, hatname); 
			break;
	case 5:	_tcscpy(pCUR->wall_Hatch3, hatname); 
			break;
	default: break;
	} 
}



void CALLB wall_hat_pat(ads_callback_packet *cpkt)
{
    TCHAR h_i[TILE_STR_LIMIT]; 
    ads_get_attr_string(cpkt->tile, _T("key"), h_i, TILE_STR_LIMIT); 
    acadhattype = _ttoi(h_i); 
	switch(acadhattype)
	{
	case 0:	_tcscpy(hatname, _T("ansi31")); 
			break;
	case 1:	_tcscpy(hatname, _T("ansi37")); 
			break;
	case 2:	_tcscpy(hatname, _T("rconc")); 
			break;
	case 3:	_tcscpy(hatname, _T("")); 
			break;
	default: break;
	} 
    //ads_done_dialog(cpkt->dialog,DLGOK);
}

void CALLB Edit_hatch_ang1(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
	int idx = 0;

	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT);  
	idx = _ttoi(newtile+3);  

	switch(idx)
	{
	case 1:	_tcscpy(pCUR->wall_Hatch_ang1, cpkt->value); 
			break;
	case 2:	_tcscpy(pCUR->wall_Hatch_ang2, cpkt->value); 
			break;
	case 3:	_tcscpy(pCUR->wall_Hatch_ang3, cpkt->value); 
			break;
	case 4:	_tcscpy(pCUR->wall_Hatch_ang4, cpkt->value); 
			break;
	case 5:	_tcscpy(pCUR->wall_Hatch_ang5, cpkt->value); 
			break;
	default: break;
	} 
}  
void CALLB Edit_chk1(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 

	if(_tcsicmp(cpkt->value,_T("1")) == 0) 
	{
		if(_tcsicmp(newtile,_T("chk1")) == 0) 
		{
			ads_mode_tile(cpkt->dialog, _T("lay1_1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay1_2"), 0); 

			_tcscpy(pCUR->wall_line1_chk, _T("1")); 
		}
		if(_tcsicmp(newtile,_T("chk2")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line1_chk, _T("0")) == 0) 
			{
				ads_set_tile(cpkt->dialog, _T("chk2"), _T("0")); 
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick1"), 0);  
			ads_mode_tile(cpkt->dialog, _T("0"), 0);  
			ads_mode_tile(cpkt->dialog, _T("hat1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay2_1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay2_2"), 0); 
	
			ads_dimensions_tile(cpkt->dialog, _T("0"), &n_Width, &n_Height); 
			ads_start_image(cpkt->dialog, _T("0")); 
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();

			_tcscpy(pCUR->wall_line2_chk, _T("1")); 
		}
		if(_tcsicmp(newtile,_T("chk3")) == 0)  
		{
			if(_tcscmp(pCUR->wall_line2_chk, _T("0")) == 0)  
			{
				ads_set_tile(cpkt->dialog, _T("chk3"), _T("0"));  
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick2"), 0); 
			ads_mode_tile(cpkt->dialog, _T("1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("hat2"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay3_1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay3_2"), 0); 
	
			ads_dimensions_tile(cpkt->dialog, _T("1"), &n_Width, &n_Height); 
			ads_start_image(cpkt->dialog, _T("1")); 
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();

			_tcscpy(pCUR->wall_line3_chk, _T("1")); 
		}
		if(_tcsicmp(newtile,_T("chk4")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line3_chk, _T("0")) == 0) 
			{
				ads_set_tile(cpkt->dialog, _T("chk4"), _T("0")); 
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick3"), 0); 
			ads_mode_tile(cpkt->dialog, _T("2"), 0); 
			ads_mode_tile(cpkt->dialog, _T("hat3"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay4_1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay4_2"), 0); 
	
			ads_dimensions_tile(cpkt->dialog, _T("2"), &n_Width, &n_Height); 
			ads_start_image(cpkt->dialog, _T("2")); 
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();

			_tcscpy(pCUR->wall_line4_chk, _T("1")); 
		}
		if(_tcsicmp(newtile,_T("chk5")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line4_chk, _T("0")) == 0) 
			{
				ads_set_tile(cpkt->dialog, _T("chk5"), _T("0")); 
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick4"), 0); 
			ads_mode_tile(cpkt->dialog, _T("3"), 0); 
			ads_mode_tile(cpkt->dialog, _T("hat4"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay5_1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay5_2"), 0); 
	
			ads_dimensions_tile(cpkt->dialog, _T("3"), &n_Width, &n_Height); 
			ads_start_image(cpkt->dialog, _T("3")); 
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();

			_tcscpy(pCUR->wall_line5_chk, _T("1")); 
		}
		if(_tcsicmp(newtile,_T("chk6")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line5_chk, _T("0")) == 0) 
			{
				ads_set_tile(cpkt->dialog, _T("chk6"), _T("0")); 
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick5"), 0); 
			ads_mode_tile(cpkt->dialog, _T("4"), 0); 
			ads_mode_tile(cpkt->dialog, _T("hat5"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay6_1"), 0); 
			ads_mode_tile(cpkt->dialog, _T("lay6_2"), 0); 
	
			ads_dimensions_tile(cpkt->dialog, _T("4"), &n_Width, &n_Height); 
			ads_start_image(cpkt->dialog, _T("4")); 
			ads_fill_image(0, 0, n_Width, n_Height, 0);
			ads_end_image();

			_tcscpy(pCUR->wall_line6_chk, _T("1")); 
		}
		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
	else   // check box is off.
	{
		if(_tcsicmp(newtile,_T("chk1")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line2_chk, _T("0")) != 0) 
			{
				Edit_enable(0);
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("lay1_1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay1_2"), 1); 

			_tcscpy(pCUR->wall_line1_chk, _T("0")); 

			_tcscpy(pCUR->wall_line1_Layer, _T("")); 
		}
		if(_tcsicmp(newtile,_T("chk2")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line3_chk, _T("0")) != 0) 
			{
				Edit_enable(1);
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("0"), 1); 
			ads_mode_tile(cpkt->dialog, _T("hat1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay2_1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay2_2"), 1); 

			_tcscpy(pCUR->wall_line2_chk, _T("0")); 

			_tcscpy(pCUR->wall_Thick1, _T("0")); 		
			ads_set_tile(cpkt->dialog, _T("thick1"), pCUR->wall_Thick1);  
			_tcscpy(pCUR->wall_line2_Layer, _T(""));  
		}
		if(_tcsicmp(newtile,_T("chk3")) == 0)  
		{
			if(_tcscmp(pCUR->wall_line4_chk, _T("0")) != 0)  
			{
				Edit_enable(2);
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick2"), 1); 
			ads_mode_tile(cpkt->dialog, _T("1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("hat2"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay3_1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay3_2"), 1); 

			_tcscpy(pCUR->wall_line3_chk, _T("0")); 
			_tcscpy(pCUR->wall_Thick2, _T("0")); 		
			ads_set_tile(cpkt->dialog, _T("thick2"), pCUR->wall_Thick2); 
			_tcscpy(pCUR->wall_line3_Layer, _T("")); 
		}
		if(_tcsicmp(newtile,_T("chk4")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line5_chk, _T("0")) != 0) 
			{
				Edit_enable(3);
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick3"), 1); 
			ads_mode_tile(cpkt->dialog, _T("2"), 1); 
			ads_mode_tile(cpkt->dialog, _T("hat3"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay4_1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay4_2"), 1); 

			_tcscpy(pCUR->wall_line4_chk, _T("0")); 
			_tcscpy(pCUR->wall_Thick3, _T("0")); 		
			ads_set_tile(cpkt->dialog, _T("thick3"), pCUR->wall_Thick3); 
			_tcscpy(pCUR->wall_line4_Layer, _T("")); 
		}
		if(_tcsicmp(newtile,_T("chk5")) == 0) 
		{
			if(_tcscmp(pCUR->wall_line6_chk, _T("0")) != 0) 
			{
				Edit_enable(4);
				return;
			}
			ads_mode_tile(cpkt->dialog, _T("thick4"), 1); 
			ads_mode_tile(cpkt->dialog, _T("3"), 1); 
			ads_mode_tile(cpkt->dialog, _T("hat4"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay5_1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay5_2"), 1); 

			_tcscpy(pCUR->wall_line5_chk, _T("0")); 
			_tcscpy(pCUR->wall_Thick4, _T("0")); 		
			ads_set_tile(cpkt->dialog, _T("thick4"), pCUR->wall_Thick4); 
			_tcscpy(pCUR->wall_line5_Layer, _T("")); 
		}
		if(_tcsicmp(newtile,_T("chk6")) == 0) 
		{
			ads_mode_tile(cpkt->dialog, _T("thick5"), 1); 
			ads_mode_tile(cpkt->dialog, _T("4"), 1); 
			ads_mode_tile(cpkt->dialog, _T("hat5"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay6_1"), 1); 
			ads_mode_tile(cpkt->dialog, _T("lay6_2"), 1); 

			_tcscpy(pCUR->wall_line6_chk, _T("0")); 
			_tcscpy(pCUR->wall_Thick5, _T("0")); 		
			ads_set_tile(cpkt->dialog, _T("thick5"), pCUR->wall_Thick5); 
			_tcscpy(pCUR->wall_line6_Layer, _T("")); 
		}

		// Eun code --------------------- 98.2.12
		// Wall 을 modify에서 수정할때 바로 data를 update한다.
		Wall_total_thick();
		{
			TCHAR tmp[20]; 
		// automation align center offset 	 
		_itot(_ttoi(pCUR->total_thick)/2, tmp, 10); 
		_tcscpy(pCUR->cen_Offset, tmp); 
		ads_set_tile(cpkt->dialog, _T("os"), pCUR->cen_Offset); 
		}
		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
}


void Edit_enable(int Index)
{
	TCHAR thick[5][7] = { _T("thick1"), _T("thick2"), _T("thick3"), _T("thick4"), _T("thick5")}; 
	TCHAR hatch[5][2] = { _T("1"), _T("2"), _T("3"), _T("4"), _T("5") }; 
	TCHAR hat[5][7] = { _T("hat1"), _T("hat2"), _T("hat3"), _T("hat4"), _T("hat5") }; 
	TCHAR layer1[6][7] = { _T("lay1_1"), _T("lay2_1"), _T("lay3_1"), _T("lay4_1"), _T("lay5_1"), _T("lay6_1") }; 
	TCHAR layer2[6][7] = { _T("lay1_2"), _T("lay2_2"), _T("lay3_2"), _T("lay4_2"), _T("lay5_2"), _T("lay6_2") }; 
	TCHAR check[6][7] = { _T("chk2"), _T("chk3"), _T("chk4"), _T("chk5"), _T("chk6") }; 
    short n_Height, n_Width;
	int i;

	ads_mode_tile(WUD_HDLG, layer1[Index], 1);
	ads_mode_tile(WUD_HDLG, layer2[Index], 1);

	for(i=Index;i<5;i++)
	{
		ads_mode_tile(WUD_HDLG, thick[i], 1);
		ads_mode_tile(WUD_HDLG, hatch[i], 1);
		ads_mode_tile(WUD_HDLG, hat[i], 1);
		ads_mode_tile(WUD_HDLG, layer1[i+1], 1);
		ads_mode_tile(WUD_HDLG, layer2[i+1], 1);
		ads_set_tile(WUD_HDLG, check[i], _T("0")); 

		ads_dimensions_tile(WUD_HDLG, hatch[i], &n_Width, &n_Height);
		ads_start_image(WUD_HDLG, hatch[i]);
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();
	}
	
	if(Index == 0 || Index == 1 || Index == 2 || Index == 3 || Index == 4)
		_tcscpy(pCUR->wall_line5_chk, _T("0")); 
	if(Index == 0 || Index == 1 || Index == 2 || Index == 3)
		_tcscpy(pCUR->wall_line4_chk, _T("0")); 
	if(Index == 0 || Index == 1 || Index == 2)
		_tcscpy(pCUR->wall_line3_chk, _T("0")); 
	if(Index == 0 || Index == 1)
		_tcscpy(pCUR->wall_line2_chk, _T("0")); 
 	if(Index == 0)
		_tcscpy(pCUR->wall_line1_chk, _T("0")); 

}


void CALLB Edit_layer1(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 

	if(_tcscmp(newtile,_T("lay1_1")) == 0) 
	{
		_tcscpy(pCUR->wall_line1_Layer, _T("0")); 
	}
	if(_tcscmp(newtile,_T("lay1_2")) == 0) 
	{
		_tcscpy(pCUR->wall_line1_Layer, _T("1")); 
	}
	if(_tcscmp(newtile,_T("lay2_1")) == 0) 
	{
		_tcscpy(pCUR->wall_line2_Layer, _T("0")); 
	}
	if(_tcscmp(newtile,_T("lay2_2")) == 0) 
	{
		_tcscpy(pCUR->wall_line2_Layer, _T("1")); 
	}
	if(_tcscmp(newtile,_T("lay3_1")) == 0) 
	{
		_tcscpy(pCUR->wall_line3_Layer, _T("0")); 
	}
	if(_tcscmp(newtile,_T("lay3_2")) == 0) 
	{
		_tcscpy(pCUR->wall_line3_Layer, _T("1")); 
	}
	if(_tcscmp(newtile,_T("lay4_1")) == 0) 
	{
		_tcscpy(pCUR->wall_line4_Layer, _T("0")); 
	}
	if(_tcscmp(newtile,_T("lay4_2")) == 0) 
	{
		_tcscpy(pCUR->wall_line4_Layer, _T("1")); 
	}
	if(_tcscmp(newtile,_T("lay5_1")) == 0) 
	{
		_tcscpy(pCUR->wall_line5_Layer, _T("0")); 
	}
	if(_tcscmp(newtile,_T("lay5_2")) == 0) 
	{
		_tcscpy(pCUR->wall_line5_Layer, _T("1")); 
	}
	if(_tcscmp(newtile,_T("lay6_1")) == 0) 
	{
		_tcscpy(pCUR->wall_line6_Layer, _T("0")); 
	}
	if(_tcscmp(newtile,_T("lay6_2")) == 0) 
	{
		_tcscpy(pCUR->wall_line6_Layer, _T("1")); 
	}
	VectorImageDraw(cpkt->dialog, pCUR, 9); 
}


void CALLB Edit_layer2(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	
	if(_tcscmp(newtile,_T("lay2")) == 0) 
	{
		if(_tcscmp(pCUR->wall_line3_Layer, _T("")) != 0) 
		{
			ads_set_tile(cpkt->dialog, _T("lay2"), pCUR->wall_line2_Layer); 
			return;
		}
	}
	if(_tcscmp(pCUR->wall_line1_Layer, _T("")) == 0)	return;  
	if(_tcscmp(cpkt->value,_T("")) == 0)	    
	{
		_tcscpy(pCUR->wall_line2_Layer,_T("")); 
		ads_mode_tile(cpkt->dialog, _T("thick1"), 1); 
		ads_mode_tile(cpkt->dialog, _T("0"), 1); 
		ads_mode_tile(cpkt->dialog, _T("hat1"), 1); 
		ads_mode_tile(cpkt->dialog, _T("lay2"), 1); 
	
		_tcscpy(pCUR->wall_Thick1, _T("")); 
		ads_set_tile(cpkt->dialog, _T("thick1"), pCUR->wall_Thick1); 
		Wall_total_thick();
		ads_dimensions_tile(cpkt->dialog, _T("0"), &n_Width, &n_Height); 
		ads_start_image(cpkt->dialog, _T("0")); 
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();

		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}	
	if(_tcscmp(newtile,_T("lay2")) == 0) 
	{
		_tcscpy(pCUR->wall_line2_Layer, cpkt->value); 
		return;
	}

	get_layer(_T("LAYER"),pCUR->wall_line2_Layer,_T("S")); 
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	} 
	_tcscpy(pCUR->wall_line2_Layer, CommonTable[GetLayerPos].List); 
	if(_tcscmp(CommonTable[GetLayerPos].List,_T("")) == 0)		return;   
	ads_set_tile(cpkt->dialog, _T("lay2"), pCUR->wall_line2_Layer); 

	ads_mode_tile(cpkt->dialog, _T("thick1"), 0); 
	ads_mode_tile(cpkt->dialog, _T("0"), 0); 
	ads_mode_tile(cpkt->dialog, _T("hat1"), 0); 
	ads_mode_tile(cpkt->dialog, _T("lay2"), 0); 
	Wall_total_thick();

	VectorImageDraw(cpkt->dialog, pCUR, 9);
}
void CALLB Edit_layer3(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	
	if(_tcscmp(newtile,_T("lay3")) == 0)  
	{
		if(_tcscmp(pCUR->wall_line4_Layer, _T("")) != 0)  
		{
			ads_set_tile(cpkt->dialog, _T("lay3"), pCUR->wall_line3_Layer);  
			return;
		}
	}
	if(_tcscmp(pCUR->wall_line2_Layer, _T("")) == 0)	return;  
	if(_tcscmp(cpkt->value,_T("")) == 0)  	   
	{
		_tcscpy(pCUR->wall_line3_Layer,_T(""));  
		ads_mode_tile(cpkt->dialog, _T("thick2"), 1);  
		ads_mode_tile(cpkt->dialog, _T("1"), 1);  
		ads_mode_tile(cpkt->dialog, _T("hat2"), 1);  
		ads_mode_tile(cpkt->dialog, _T("lay3"), 1);  

		_tcscpy(pCUR->wall_Thick2, _T(""));  
		ads_set_tile(cpkt->dialog, _T("thick2"), pCUR->wall_Thick2);  
		Wall_total_thick();
		ads_dimensions_tile(cpkt->dialog, _T("1"), &n_Width, &n_Height);  
		ads_start_image(cpkt->dialog, _T("1"));  
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();

		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
	if(_tcscmp(newtile,_T("lay3")) == 0) 
	{
		_tcscpy(pCUR->wall_line3_Layer, cpkt->value); 
		return;
	}

	get_layer(_T("LAYER"),pCUR->wall_line3_Layer,_T("S")); 
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	}  
	_tcscpy(pCUR->wall_line3_Layer, CommonTable[GetLayerPos].List); 
	if(_tcscmp(CommonTable[GetLayerPos].List,_T("")) == 0)		return;  
	ads_set_tile(cpkt->dialog, _T("lay3"), pCUR->wall_line3_Layer);  

	ads_mode_tile(cpkt->dialog, _T("thick2"), 0); 
	ads_mode_tile(cpkt->dialog, _T("1"), 0); 
	ads_mode_tile(cpkt->dialog, _T("hat2"), 0); 
	ads_mode_tile(cpkt->dialog, _T("lay3"), 0); 
	Wall_total_thick();

	VectorImageDraw(cpkt->dialog, pCUR, 9);
}
void CALLB Edit_layer4(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	
	if(_tcscmp(newtile,_T("lay4")) == 0)  
	{
		if(_tcscmp(pCUR->wall_line5_Layer, _T("")) != 0)   
		{
			ads_set_tile(cpkt->dialog, _T("lay4"), pCUR->wall_line4_Layer); 
			return;
		}
	}
	if(_tcscmp(pCUR->wall_line3_Layer, _T("")) == 0)	return; 
	if(_tcscmp(cpkt->value,_T("")) == 0)	   
	{
		_tcscpy(pCUR->wall_line4_Layer,_T("")); 
		ads_mode_tile(cpkt->dialog, _T("thick3"), 1); 
		ads_mode_tile(cpkt->dialog, _T("2"), 1); 
		ads_mode_tile(cpkt->dialog, _T("hat3"), 1); 
		ads_mode_tile(cpkt->dialog, _T("lay4"), 1); 

		_tcscpy(pCUR->wall_Thick3, _T("")); 
		ads_set_tile(cpkt->dialog, _T("thick3"), pCUR->wall_Thick3); 
		Wall_total_thick();
		ads_dimensions_tile(cpkt->dialog, _T("2"), &n_Width, &n_Height); 
		ads_start_image(cpkt->dialog, _T("2")); 
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();

		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
	if(_tcscmp(newtile,_T("lay4")) == 0) 
	{
		_tcscpy(pCUR->wall_line4_Layer, cpkt->value); 
		return;
	}
	get_layer(_T("LAYER"),pCUR->wall_line4_Layer,_T("S")); 
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	}   
	_tcscpy(pCUR->wall_line4_Layer, CommonTable[GetLayerPos].List);  
	if(_tcscmp(CommonTable[GetLayerPos].List,_T("")) == 0)		return;  
	ads_set_tile(cpkt->dialog, _T("lay4"), pCUR->wall_line4_Layer);  

	ads_mode_tile(cpkt->dialog, _T("thick3"), 0); 
	ads_mode_tile(cpkt->dialog, _T("2"), 0); 
	ads_mode_tile(cpkt->dialog, _T("hat3"), 0); 
	ads_mode_tile(cpkt->dialog, _T("lay4"), 0); 
	Wall_total_thick();

	VectorImageDraw(cpkt->dialog, pCUR, 9);
}
*/


//blocked by iknow
/*
void CALLB Edit_layer5(ads_callback_packet *cpkt)
{
	char newtile[TILE_STR_LIMIT];
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, "key", newtile, TILE_STR_LIMIT);
	
	if(strcmp(newtile,"lay5") == 0)
	{
		if(strcmp(pCUR->wall_line6_Layer, "") != 0)
		{
			ads_set_tile(cpkt->dialog, "lay5", pCUR->wall_line5_Layer);
			return;
		}
	}
	if(strcmp(pCUR->wall_line4_Layer, "") == 0)	return;
	if(strcmp(cpkt->value,"") == 0)	  
	{
		strcpy(pCUR->wall_line5_Layer,"");
		ads_mode_tile(cpkt->dialog, "thick4", 1);
		ads_mode_tile(cpkt->dialog, "3", 1);
		ads_mode_tile(cpkt->dialog, "hat4", 1);
		ads_mode_tile(cpkt->dialog, "lay5", 1);

		strcpy(pCUR->wall_Thick4, "");
		ads_set_tile(cpkt->dialog, "thick4", pCUR->wall_Thick4);
		Wall_total_thick();
		ads_dimensions_tile(cpkt->dialog, "3", &n_Width, &n_Height);
		ads_start_image(cpkt->dialog, "3");
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();

		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
	if(strcmp(newtile,"lay5") == 0)	
	{
		strcpy(pCUR->wall_line5_Layer, cpkt->value);
		return;
	}

	get_layer("LAYER",pCUR->wall_line5_Layer,"S");
		if(strcmp(mValue, "-1") == 0)	{	strcpy(mValue, "0");	return;	}
	strcpy(pCUR->wall_line5_Layer, CommonTable[GetLayerPos].List);
	if(strcmp(CommonTable[GetLayerPos].List,"") == 0)		return;
	ads_set_tile(cpkt->dialog, "lay5", pCUR->wall_line5_Layer);

	ads_mode_tile(cpkt->dialog, "thick4", 0);
	ads_mode_tile(cpkt->dialog, "3", 0);
	ads_mode_tile(cpkt->dialog, "hat4", 0);
	ads_mode_tile(cpkt->dialog, "lay5", 0);
	Wall_total_thick();

	VectorImageDraw(cpkt->dialog, pCUR, 9);
}
*/

/*void CALLB Edit_layer6(ads_callback_packet *cpkt)
{
	char newtile[TILE_STR_LIMIT];
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, "key", newtile, TILE_STR_LIMIT);
	
	if(strcmp(newtile,"lay6") == 0)
	{
		if(strcmp(pCUR->wall_line7_Layer, "") != 0)
		{
			ads_set_tile(cpkt->dialog, "lay6", pCUR->wall_line6_Layer);
			return;
		}
	}
	if(strcmp(pCUR->wall_line5_Layer, "") == 0)	return;
	if(strcmp(cpkt->value,"") == 0)	  
	{
		strcpy(pCUR->wall_line6_Layer,"");
		ads_mode_tile(cpkt->dialog, "thick5", 1);
		ads_mode_tile(cpkt->dialog, "4", 1);
		ads_mode_tile(cpkt->dialog, "hat5", 1);
		ads_mode_tile(cpkt->dialog, "lay6", 1);
	
		strcpy(pCUR->wall_Thick5, "");
		ads_set_tile(cpkt->dialog, "thick5", pCUR->wall_Thick5);
		Wall_total_thick();
		ads_dimensions_tile(cpkt->dialog, "4", &n_Width, &n_Height);
		ads_start_image(cpkt->dialog, "4");
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();

		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
	if(strcmp(newtile,"lay6") == 0)
	{
		strcpy(pCUR->wall_line6_Layer, cpkt->value);
		return;
	}

	get_layer("LAYER",pCUR->wall_line6_Layer,"S");
		if(strcmp(mValue, "-1") == 0)	{	strcpy(mValue, "0");	return;	}
	strcpy(pCUR->wall_line6_Layer, CommonTable[GetLayerPos].List);
	if(strcmp(CommonTable[GetLayerPos].List,"") == 0)		return;
	ads_set_tile(cpkt->dialog, "lay6", pCUR->wall_line6_Layer);

	ads_mode_tile(cpkt->dialog, "thick5", 0);
	ads_mode_tile(cpkt->dialog, "4", 0);
	ads_mode_tile(cpkt->dialog, "hat5", 0);
	ads_mode_tile(cpkt->dialog, "lay6", 0);
	Wall_total_thick();

	VectorImageDraw(cpkt->dialog, pCUR, 9);
}
void CALLB Edit_layer7(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT]; 
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
	
	if(_tcscmp(newtile,_T("lay7")) == 0) 
	{
		if(_tcscmp(pCUR->wall_line8_Layer, _T("")) != 0) 
		{
			ads_set_tile(cpkt->dialog, _T("lay7"), pCUR->wall_line7_Layer); 
			return;
		}
	}
	if(_tcscmp(pCUR->wall_line6_Layer, _T("")) == 0)	return;  
	if(_tcscmp(cpkt->value,_T("")) == 0)	    
	{
		_tcscpy(pCUR->wall_line7_Layer,_T("")); 
		ads_mode_tile(cpkt->dialog, _T("thick6"), 1); 
		ads_mode_tile(cpkt->dialog, _T("5"), 1); 
		ads_mode_tile(cpkt->dialog, _T("hat6"), 1); 
		ads_mode_tile(cpkt->dialog, _T("lay7"), 1); 

		_tcscpy(pCUR->wall_Thick6, _T("")); 
		ads_set_tile(cpkt->dialog, _T("thick6"), pCUR->wall_Thick6); 
		Wall_total_thick();
		ads_dimensions_tile(cpkt->dialog, _T("5"), &n_Width, &n_Height); 
		ads_start_image(cpkt->dialog, _T("5")); 
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();

		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
	if(_tcscmp(newtile,_T("lay7")) == 0) 
	{
		_tcscpy(pCUR->wall_line7_Layer, cpkt->value); 
		return;
	}

	get_layer(_T("LAYER"),pCUR->wall_line7_Layer,_T("S")); 
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	} 
	_tcscpy(pCUR->wall_line7_Layer, CommonTable[GetLayerPos].List);  
	if(_tcscmp(CommonTable[GetLayerPos].List,_T("")) == 0)		return;  
	ads_set_tile(cpkt->dialog, _T("lay7"), pCUR->wall_line7_Layer);  

	ads_mode_tile(cpkt->dialog, _T("thick6"), 0); 
	ads_mode_tile(cpkt->dialog, _T("5"), 0); 
	ads_mode_tile(cpkt->dialog, _T("hat6"), 0); 
	ads_mode_tile(cpkt->dialog, _T("lay7"), 0); 
	Wall_total_thick();

	VectorImageDraw(cpkt->dialog, pCUR, 9);
}
void CALLB Edit_layer8(ads_callback_packet *cpkt)
{
	TCHAR newtile[TILE_STR_LIMIT];  
    short n_Height, n_Width;
	
	ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT);  
	
	if(_tcscmp(pCUR->wall_line7_Layer, _T("")) == 0)	return;  
	if(_tcscmp(cpkt->value,_T("")) == 0)	    
	{
		_tcscpy(pCUR->wall_line8_Layer,_T("")); 
		ads_mode_tile(cpkt->dialog, _T("thick7"), 1); 
		ads_mode_tile(cpkt->dialog, _T("6"), 1); 
		ads_mode_tile(cpkt->dialog, _T("hat7"), 1); 
		ads_mode_tile(cpkt->dialog, _T("lay8"), 1); 

		_tcscpy(pCUR->wall_Thick7, _T("")); 
		ads_set_tile(cpkt->dialog, _T("thick7"), pCUR->wall_Thick7); 
		Wall_total_thick();
		ads_dimensions_tile(cpkt->dialog, _T("6"), &n_Width, &n_Height); 
		ads_start_image(cpkt->dialog, _T("6")); 
		ads_fill_image(0, 0, n_Width, n_Height, 0);
		ads_end_image();

		VectorImageDraw(cpkt->dialog, pCUR, 9);
	}
	if(_tcscmp(newtile,_T("lay8")) == 0) 
	{
		_tcscpy(pCUR->wall_line8_Layer, cpkt->value); 
		return;
	}

	get_layer(_T("LAYER"),pCUR->wall_line8_Layer,_T("S")); 
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	} 
	_tcscpy(pCUR->wall_line8_Layer, CommonTable[GetLayerPos].List); 
	if(_tcscmp(CommonTable[GetLayerPos].List,_T("")) == 0)		return; 
	ads_set_tile(cpkt->dialog, _T("lay8"), pCUR->wall_line8_Layer); 

	ads_mode_tile(cpkt->dialog, _T("thick7"), 0); 
	ads_mode_tile(cpkt->dialog, _T("6"), 0); 
	ads_mode_tile(cpkt->dialog, _T("hat7"), 0); 
	ads_mode_tile(cpkt->dialog, _T("lay8"), 0); 
	Wall_total_thick();

	VectorImageDraw(cpkt->dialog, pCUR, 9);
} 
*/

/*void CALLB Edit_capdist(ads_callback_packet *cpkt)
{
	strcpy(pCUR->cap_dist, cpkt->value);

	VectorImageDraw(cpkt->dialog, pCUR, 9);
} */




//blocked by iknow
/*

void CALLB Edit_offset(ads_callback_packet *cpkt)
{
	strcpy(pCUR->cen_Offset, cpkt->value);
	//if(strcmp(pCUR->wall_Thick1, "")  == 0)	
	VectorImageDraw(cpkt->dialog, pCUR, 9);
}
void CALLB Edit_accept_OK(ads_callback_packet *cpkt)
{
	int i;
	struct WallDataList *pTemp = NULL;


	//Eun code ------------ start 97/7/21
	//같은 이름으로 추가되는지 check
	if(file_acess_type == 0)
	{
		if(p_HEAD != NULL)
		{
			pTemp = p_HEAD;
			for(i=0;i<Tot_data+1;i++)
			{
				if(pCUR->index == i)	{	pTemp = pTemp->next;	continue;	}
				if(strcmp(wallname, pTemp->wallname) == 0)
				{
					//ads_alert("Already exist name. \nInput Different name.");
					return;
				}
				pTemp = pTemp->next;
			}
		}
	}
	//Eun code ------------ end 97/7/21

//
//	if((file_acess_type == 0) && (strcmpi(wallname, pCUR->wallname) != 0))
//	{
//		ads_done_dialog(cpkt->dialog,0);
//		return;
//	}
	
	// Check empty name
	if((strcmp(wallname, "") == 0) && (strcmp(pCUR->wallname, "") == 0))
	{								 
		ads_alert ("Please input wall name.");
		return;
	}		

//	// Check same name
//	pTemp = p_HEAD;
//	for(i=0;i<Tot_data+1;i++)
//	{
//		if(pCUR->index == i)	{	pTemp = pTemp->next;	continue;	}
//		pTemp = pTemp->next;
//	} 

	Wall_Info_Write();

	ads_done_dialog(cpkt->dialog,1);
	ads_set_tile(WALL_HDLG, Wall_Desc[pCUR->index], pCUR->wallname);

	VectorImageDraw(WALL_HDLG, pCUR, List_pos);
}

void CALLB Edit_accept_CANCEL(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog,0);
}
void Wall_total_thick()
{
	int total = 0;

	if(file_acess_type != 2)
	{
		total = _ttoi(pCUR->wall_Thick1) + _ttoi(pCUR->wall_Thick2) + _ttoi(pCUR->wall_Thick3) 
						  + _ttoi(pCUR->wall_Thick4) + _ttoi(pCUR->wall_Thick5); 
		_itot(total,pCUR->total_thick,10); 
	}
	//file_acess_type = 0;
}
void Wall_Info_Write()
{											   
	struct WallDataList *pPOS = NULL;
	FILE *fp;
	TCHAR buf[2048]; 
	int i, idx = 0;

	// New Info. append to Structure.
	if(file_acess_type == 0)			   
	{
//		if(p_HEAD == NULL)
//		{
//			p_HEAD = (struct WallDataList *) malloc(sizeof(struct WallDataList));
//			Tot_data = -1;
//			pCUR->index = Tot_data+1;
//			pCUR->next = NULL;
//			p_HEAD = pCUR;	 
//	ads_printf("\n pCUR->index %d", pCUR->index);
//		}
//		else
		if(Tot_data >= 0)
		{
			pCUR->index = Tot_data+1;
			pCUR->next = NULL;
			pPOS = p_HEAD;
			pPOS = StructureIndex(p_HEAD, Tot_data);
			pPOS->next = pCUR;	 
		}
		
		Tot_data++;
		End_Pos = Data_Pos = Tot_data % 9;
		Next_Cnt_tot = Next_pos = Tot_data / 9;
		List_pos = Tot_data;
	}
	


	// Current wall structure Setting
	Wall_total_thick();

	// File Writing
	_stprintf( buf, _T("%s\\wall.dfs"), acpxLocation()); 

	if ((fp = _tfopen(buf, _T("w+"))) == NULL ) 
	{
		ads_printf(_T("\n %s not open."), buf); 
	}	
	if(p_HEAD != NULL)
	{
		pPOS = p_HEAD;
		for(i=0;i<Tot_data+1;i++)		//+1
		{
			//if(i>0)	fprintf(fp, "\n");
			_tcscpy(buf,Buf_save(pPOS)); 
		_ftprintf(fp, buf); 
			pPOS = pPOS->next;
		}
	}
	fclose(fp);
}
*/


//blocked by iknow
/*
char *Buf_save(struct WallDataList *pPOS)
{
	char buf[200];
	char *tmp;

sprintf(buf, 
		"%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,%1s,\n"
		,pPOS->wallname			
		,pPOS->cen_Offset
		,pPOS->ins_type	
		,pPOS->total_thick
		,pPOS->wall_line1_chk
		,pPOS->wall_line1_Layer
		,pPOS->wall_Thick1
		,pPOS->wall_Hatch1
		,pPOS->wall_Hatch_ang1
		,pPOS->wall_line2_chk
		,pPOS->wall_line2_Layer
		,pPOS->wall_Thick2
		,pPOS->wall_Hatch2
		,pPOS->wall_Hatch_ang2
		,pPOS->wall_line3_chk
		,pPOS->wall_line3_Layer
		,pPOS->wall_Thick3
		,pPOS->wall_Hatch3
		,pPOS->wall_Hatch_ang3
		,pPOS->wall_line4_chk
		,pPOS->wall_line4_Layer	
		,pPOS->wall_Thick4
		,pPOS->wall_Hatch4
		,pPOS->wall_Hatch_ang4
		,pPOS->wall_line5_chk
		,pPOS->wall_line5_Layer	
		,pPOS->wall_Thick5
		,pPOS->wall_Hatch5
		,pPOS->wall_Hatch_ang5
		,pPOS->wall_line6_chk
		,pPOS->wall_line6_Layer);
	tmp = buf;
	return tmp;
}
int FileOpenMakeList(char *p_FileName, char *p_Env)
{
	FILE *p_FilePoint;
	char FullPath[_MAX_PATH], TEMP[_MAX_PATH];
    char BUF[200];
    struct WallDataList *p_POS = NULL, *p_TEMP = NULL;
	//char *p_Name, *p_Extension;

	p_Env = NULL;
	_stprintf( FullPath, _T("%s\\%s"), acpxDataLocation(), p_FileName); 

    // file open
	if ( (p_FilePoint = _tfopen(FullPath, _T("rt"))) == NULL ) 
    {
        _stprintf(TEMP, _T("%s %s"), FullPath, _T("File open failed.")); 
		ads_alert(TEMP);
		return FALSE;
    } // if loop

	
	while ( TRUE )
	{
		if ( feof(p_FilePoint) )  break; 
		
		if(_fgetts(BUF, 200, p_FilePoint) == NULL)	break; 
		if(_tcslen(BUF) == 1)	 break; 
		BUF[_tcslen(BUF) - 1] = _T('\0'); 

		if ( p_HEAD == NULL )
		{
			p_TEMP = (struct WallDataList *) malloc(sizeof(struct WallDataList));

			// wall name
			_tcscpy(p_TEMP->wallname, _tcstok(BUF, _T(",")));  
			if(_tcscmp(p_TEMP->wallname, _T(" ")) == 0 || _tcslen(p_TEMP->wallname) == 0 ) _tcscpy(p_TEMP->wallname, _T(""));  

			// offset at center
			_tcscpy(p_TEMP->cen_Offset, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->cen_Offset, _T(" ")) == 0 || _tcslen(p_TEMP->cen_Offset) == 0 ) _tcscpy(p_TEMP->cen_Offset, _T("")); 

			// insulation type
			_tcscpy(p_TEMP->ins_type, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->ins_type, _T(" ")) == 0 || _tcslen(p_TEMP->ins_type) == 0 ) _tcscpy(p_TEMP->ins_type, _T("")); 

			// insulation distance
			//strcpy(p_TEMP->cap_dist, strtok(NULL, ","));
			//if(strcmp(p_TEMP->cap_dist, " ") == 0 || strlen(p_TEMP->cap_dist) == 0 ) strcpy(p_TEMP->cap_dist, "");

			// total wall thickness
			_tcscpy(p_TEMP->total_thick, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->total_thick, _T(" ")) == 0 || _tcslen(p_TEMP->total_thick) == 0 ) _tcscpy(p_TEMP->total_thick, _T("")); 

			// first wall_line check
			_tcscpy(p_TEMP->wall_line1_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line1_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line1_chk) == 0 ) _tcscpy(p_TEMP->wall_line1_chk, _T("")); 

			// first wall_line layer
			_tcscpy(p_TEMP->wall_line1_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line1_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line1_Layer) == 0 ) _tcscpy(p_TEMP->wall_line1_Layer, _T("")); 

			// first wall thickness
			_tcscpy(p_TEMP->wall_Thick1, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick1, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick1) == 0 ) _tcscpy(p_TEMP->wall_Thick1, _T("")); 

			// first wall hatch
			_tcscpy(p_TEMP->wall_Hatch1, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch1, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch1) == 0 ) _tcscpy(p_TEMP->wall_Hatch1, _T("")); 

			// first wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang1, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang1, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang1) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang1, _T("0")); 

			// 2 wall_line check
			_tcscpy(p_TEMP->wall_line2_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line2_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line2_chk) == 0 ) _tcscpy(p_TEMP->wall_line2_chk, _T("")); 

			// 2 wall_line layer
			_tcscpy(p_TEMP->wall_line2_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line2_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line2_Layer) == 0 ) _tcscpy(p_TEMP->wall_line2_Layer, _T("")); 

			// 2 wall thickness
			_tcscpy(p_TEMP->wall_Thick2, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick2, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick2) == 0 ) _tcscpy(p_TEMP->wall_Thick2, _T("")); 

			// 2 wall hatch
			_tcscpy(p_TEMP->wall_Hatch2, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch2, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch2) == 0 ) _tcscpy(p_TEMP->wall_Hatch2, _T("")); 

			// 2 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang2, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang2, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang2) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang2, _T("0")); 
			
			// 3 wall_line check
			_tcscpy(p_TEMP->wall_line3_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line3_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line3_chk) == 0 ) _tcscpy(p_TEMP->wall_line3_chk, _T("")); 
			
			// 3 wall_line layer
			_tcscpy(p_TEMP->wall_line3_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line3_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line3_Layer) == 0 ) _tcscpy(p_TEMP->wall_line3_Layer, _T("")); 

			// 3 wall thickness 
			_tcscpy(p_TEMP->wall_Thick3, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick3, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick3) == 0 ) _tcscpy(p_TEMP->wall_Thick3, _T("")); 

			// 3 wall hatch
			_tcscpy(p_TEMP->wall_Hatch3, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch3, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch3) == 0 ) _tcscpy(p_TEMP->wall_Hatch3, _T("")); 

			// 3 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang3, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang3, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang3) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang3, _T("0")); 

			// 4 wall_line check 
			_tcscpy(p_TEMP->wall_line4_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line4_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line4_chk) == 0 ) _tcscpy(p_TEMP->wall_line4_chk, _T("")); 
			
			// 4 wall_line layer
			_tcscpy(p_TEMP->wall_line4_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line4_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line4_Layer) == 0 ) _tcscpy(p_TEMP->wall_line4_Layer, _T("")); 

			// 4 wall thickness
			_tcscpy(p_TEMP->wall_Thick4, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick4, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick4) == 0 ) _tcscpy(p_TEMP->wall_Thick4, _T("")); 

			// 4 wall hatch
			_tcscpy(p_TEMP->wall_Hatch4, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch4, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch4) == 0 ) _tcscpy(p_TEMP->wall_Hatch4, _T("")); 

			// 4 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang4, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang4, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang4) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang4, _T("0")); 

			// 5 wall_line check
			_tcscpy(p_TEMP->wall_line5_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line5_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line5_chk) == 0 ) _tcscpy(p_TEMP->wall_line5_chk, _T("")); 
			
			// 5 wall_line layer
			_tcscpy(p_TEMP->wall_line5_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line5_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line5_Layer) == 0 ) _tcscpy(p_TEMP->wall_line5_Layer, _T("")); 

			// 5 wall thickness
			_tcscpy(p_TEMP->wall_Thick5, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick5, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick5) == 0 ) _tcscpy(p_TEMP->wall_Thick5, _T("")); 

			// 5 wall hatch
			_tcscpy(p_TEMP->wall_Hatch5, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch5, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch5) == 0 ) _tcscpy(p_TEMP->wall_Hatch5, _T("")); 

			// 5 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang5, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang5, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang5) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang5, _T("0")); 

			// 6 wall_line check
			_tcscpy(p_TEMP->wall_line6_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line6_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line6_chk) == 0 ) _tcscpy(p_TEMP->wall_line3_chk, _T("")); 
			
			// 6 wall_line layer
			_tcscpy(p_TEMP->wall_line6_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line6_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line6_Layer) == 0 ) _tcscpy(p_TEMP->wall_line6_Layer, _T("")); 


			p_TEMP->index = 0;

			p_TEMP->next = NULL;

			p_HEAD = p_TEMP;
		}
		else
		{
			p_POS = StructureIndex(p_HEAD, -1);
			p_TEMP = (struct WallDataList *) malloc(sizeof(struct WallDataList));

			// wall name
			_tcscpy(p_TEMP->wallname, _tcstok(BUF, _T(","))); 
			if(_tcscmp(p_TEMP->wallname, _T(" ")) == 0 || _tcslen(p_TEMP->wallname) == 0 ) _tcscpy(p_TEMP->wallname, _T("")); 

			// offset at center 
			_tcscpy(p_TEMP->cen_Offset, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->cen_Offset, _T(" ")) == 0 || _tcslen(p_TEMP->cen_Offset) == 0 ) _tcscpy(p_TEMP->cen_Offset, _T("")); 

			// insulation type
			_tcscpy(p_TEMP->ins_type, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->ins_type, _T(" ")) == 0 || _tcslen(p_TEMP->ins_type) == 0 ) _tcscpy(p_TEMP->ins_type, _T("")); 

			// insulation distance
			//strcpy(p_TEMP->cap_dist, strtok(NULL, ",")); 
			//if(strcmp(p_TEMP->cap_dist, " ") == 0 || strlen(p_TEMP->cap_dist) == 0 ) strcpy(p_TEMP->cap_dist, ""); 

			// total wall thickness
			_tcscpy(p_TEMP->total_thick, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->total_thick, _T(" ")) == 0 || _tcslen(p_TEMP->total_thick) == 0 ) _tcscpy(p_TEMP->total_thick, _T("")); 

			// first wall_line check
			_tcscpy(p_TEMP->wall_line1_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line1_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line1_chk) == 0 ) _tcscpy(p_TEMP->wall_line1_chk, _T("")); 

			// first wall_line layer
			_tcscpy(p_TEMP->wall_line1_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line1_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line1_Layer) == 0 ) _tcscpy(p_TEMP->wall_line1_Layer, _T("")); 

			// first wall thickness
			_tcscpy(p_TEMP->wall_Thick1, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick1, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick1) == 0 ) _tcscpy(p_TEMP->wall_Thick1, _T("")); 

			// first wall hatch
			_tcscpy(p_TEMP->wall_Hatch1, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch1, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch1) == 0 ) _tcscpy(p_TEMP->wall_Hatch1, _T("")); 

			// first wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang1, _tcstok(NULL, _T(",")));  
			if(_tcscmp(p_TEMP->wall_Hatch_ang1, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang1) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang1, _T("0")); 

			// 2 wall_line check
			_tcscpy(p_TEMP->wall_line2_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line2_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line2_chk) == 0 ) _tcscpy(p_TEMP->wall_line2_chk, _T("")); 

			// 2 wall_line layer
			_tcscpy(p_TEMP->wall_line2_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line2_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line2_Layer) == 0 ) _tcscpy(p_TEMP->wall_line2_Layer, _T("")); 

			// 2 wall thickness
			_tcscpy(p_TEMP->wall_Thick2, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick2, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick2) == 0 ) _tcscpy(p_TEMP->wall_Thick2, _T("")); 

			// 2 wall hatch
			_tcscpy(p_TEMP->wall_Hatch2, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch2, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch2) == 0 ) _tcscpy(p_TEMP->wall_Hatch2, _T("")); 

			// 2 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang2, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang2, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang2) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang2, _T("0")); 
			
			// 3 wall_line check
			_tcscpy(p_TEMP->wall_line3_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line3_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line3_chk) == 0 ) _tcscpy(p_TEMP->wall_line3_chk, _T("")); 
			
			// 3 wall_line layer
			_tcscpy(p_TEMP->wall_line3_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line3_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line3_Layer) == 0 ) _tcscpy(p_TEMP->wall_line3_Layer, _T("")); 

			// 3 wall thickness
			_tcscpy(p_TEMP->wall_Thick3, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick3, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick3) == 0 ) _tcscpy(p_TEMP->wall_Thick3, _T("")); 

			// 3 wall hatch
			_tcscpy(p_TEMP->wall_Hatch3, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch3, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch3) == 0 ) _tcscpy(p_TEMP->wall_Hatch3, _T("")); 

			// 3 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang3, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang3, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang3) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang3, _T("0")); 
 
			// 4 wall_line check
			_tcscpy(p_TEMP->wall_line4_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line4_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line4_chk) == 0 ) _tcscpy(p_TEMP->wall_line4_chk, _T("")); 
			
			// 4 wall_line layer
			_tcscpy(p_TEMP->wall_line4_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line4_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line4_Layer) == 0 ) _tcscpy(p_TEMP->wall_line4_Layer, _T("")); 

			// 4 wall thickness 
			_tcscpy(p_TEMP->wall_Thick4, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick4, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick4) == 0 ) _tcscpy(p_TEMP->wall_Thick4, _T("")); 

			// 4 wall hatch
			_tcscpy(p_TEMP->wall_Hatch4, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch4, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch4) == 0 ) _tcscpy(p_TEMP->wall_Hatch4, _T("")); 

			// 4 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang4, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang4, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang4) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang4, _T("0")); 

			// 5 wall_line check
			_tcscpy(p_TEMP->wall_line5_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line5_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line5_chk) == 0 ) _tcscpy(p_TEMP->wall_line5_chk, _T("")); 
			
			// 5 wall_line layer
			_tcscpy(p_TEMP->wall_line5_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line5_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line5_Layer) == 0 ) _tcscpy(p_TEMP->wall_line5_Layer, _T("")); 

			// 5 wall thickness
			_tcscpy(p_TEMP->wall_Thick5, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Thick5, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Thick5) == 0 ) _tcscpy(p_TEMP->wall_Thick5, _T("")); 

			// 5 wall hatch
			_tcscpy(p_TEMP->wall_Hatch5, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch5, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch5) == 0 ) _tcscpy(p_TEMP->wall_Hatch5, _T("")); 

			// 5 wall hatch	angle
			_tcscpy(p_TEMP->wall_Hatch_ang5, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_Hatch_ang5, _T(" ")) == 0 || _tcslen(p_TEMP->wall_Hatch_ang5) == 0 ) _tcscpy(p_TEMP->wall_Hatch_ang5, _T("0")); 

			// 6 wall_line check
			_tcscpy(p_TEMP->wall_line6_chk, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line6_chk, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line6_chk) == 0 ) _tcscpy(p_TEMP->wall_line3_chk, _T("")); 
			
			// 6 wall_line layer 
			_tcscpy(p_TEMP->wall_line6_Layer, _tcstok(NULL, _T(","))); 
			if(_tcscmp(p_TEMP->wall_line6_Layer, _T(" ")) == 0 || _tcslen(p_TEMP->wall_line6_Layer) == 0 ) _tcscpy(p_TEMP->wall_line6_Layer, _T("")); 

			
			// wall index
			p_TEMP->index = p_POS->index + 1;
			p_TEMP->next = NULL;

			p_POS->next = p_TEMP;
		}
	}
	if(p_HEAD == NULL)		return TRUE;
	Tot_data = p_TEMP->index;
	Next_Cnt_tot = Tot_data / 9;

  //Eun code ------------------98.1.15
  //9의배수+1인 상황일 경우 처리부분. slide display오류.
  //if((p_TEMP->index % 9) <= 0)	Next_Cnt_tot--;
  //ads_printf("\n --------------- 1 Next_Cnt_tot %d", Next_Cnt_tot);    


	fclose(p_FilePoint);

	return TRUE;
}

struct WallDataList *StructureIndex(struct WallDataList *p_HEAD, int index)
{
	int i;
    struct WallDataList *p_TMP = NULL;

	p_TMP = p_HEAD;

	switch ( index )
	{
		case -1 :	while ( p_TMP->next != NULL )
					{
						p_TMP = p_TMP->next;
					}
					break;
		default :	for ( i = 0; i < index; i++ )
					{
						p_TMP = p_TMP->next;
					}
					break;
	}
	return p_TMP;
}




void VectorImageDraw(ads_hdlg dbuserwall, struct WallDataList *p_DATA, int index)
{
    short n_Height, n_Width;
    short cx1, cy1, cy2, cx3, cxc, cyc;
    int total=0, mid=0, off, i;
//	char temp_layer[8][5];
	//char color[15];
	//char *temp_layer[];
	if(index != 9)		index = p_DATA->index % 9;
	ads_dimensions_tile(dbuserwall, Wall_Slide[index], &n_Width, &n_Height);
    ads_start_image(dbuserwall, Wall_Slide[index]);
    ads_fill_image(0, 0, n_Width, n_Height, 0);
    // Center Line Draw
    cx1 = (short)(n_Width / 4);
    cy1 = (short)(n_Height / 3);
    cy2 = (short)(n_Height - 10);
    cx3 = (short)(n_Width  - 10);
    cxc = (short)(cx1 + ((cx3 - cx1) / 2));
    cyc = (short)(cy1 + ((cy2 - cy1) / 2));
	// Center Line Draw
    ads_vector_image(cx1, cy1, cx1, (short)(cyc - 10), 1);
    ads_vector_image(cx1, cy2, cx1, (short)(cyc + 10), 1);//
    ads_vector_image(cx1, cy1, (short)(cxc - 10), cy1, 1);
    ads_vector_image(cx3, cy1, (short)(cxc + 10), cy1, 1);
    ads_vector_image(cx1, (short)(cyc + 2), cx1, (short)(cyc - 2), 1);
    ads_vector_image((short)(cxc - 2), cy1, (short)(cxc + 2), cy1, 1);
    ads_vector_image((short)(cx1 - 3), (short)(cy2 + 3), (short)(cx1 + 3), (short)(cy2 - 3), 1);
    ads_vector_image((short)(cx1 - 3), (short)(cy2 - 3), (short)(cx1 + 3), (short)(cy2 + 3), 1);
    ads_vector_image((short)(cx3 - 3), (short)(cy1 + 3), (short)(cx3 + 3), (short)(cy1 - 3), 1);
    ads_vector_image((short)(cx3 - 3), (short)(cy1 - 3), (short)(cx3 + 3), (short)(cy1 + 3), 1);
	if(p_DATA == NULL)	{	ads_end_image();	return;	}
	layer_setting(p_DATA);

//	strcpy(temp_layer[0], p_DATA->wall_line1_Layer);
//	strcpy(temp_layer[1], p_DATA->wall_line2_Layer);
//	strcpy(temp_layer[2], p_DATA->wall_line3_Layer);
//	strcpy(temp_layer[3], p_DATA->wall_line4_Layer);
//	strcpy(temp_layer[4], p_DATA->wall_line5_Layer);
//	strcpy(temp_layer[5], p_DATA->wall_line6_Layer);
  
	// Wall's Binding
	WallPointProcess_Vector(p_DATA);
	change_chk = -1;
	for(i=0;i<8;i++)
	{
		if(vector_thick[i][0] == _T('\0'))	break; 
		if(vector_thick[i][0] == _T('-')) 
			off = -1;
		else
			off = +1;
		Check_Layer_Name(temp_layer[i]);   
		if(_tcscmp(temp_layer[i], _T("0")) == 0)
			cur_color = 7;
		
		VectorImageDrawLine(off, vector_thick[i]+1, cx1, cy1, cy2, cx3, p_DATA, i);
	}
	ads_end_image();
}

void VectorImageDrawLine
(int Plus_Minus, TCHAR *p_Distance, short cx1, short cy1, short cy2, short cx3, struct WallDataList *p_DATA, int index) 
{
    short Line_X, Line_Y, n_Distance;	//Line_X_1, Line_Y_1,
	int dist=0, dist1=0;
	int temp = 0;

	if(_tcscmp(p_Distance, _T("")) == 0)	return;  
	
	n_Distance = (short)_ttoi(p_Distance); 

	dist = _ttoi(CapDistance)/10;  // cap distance 
	dist1 = wall_thick[index]/10;		 // wall thickness

	switch ( Plus_Minus )
	{
		case -1 :	
			Line_X = (short) (cx1 + (n_Distance / 10));
			Line_Y = (short) (cy1 + (n_Distance / 10));
			
			dist1 = abs(dist1);
			
			if(change_chk == 1)	break;
			if(index == cap_wall[0])	// if 'WAL' layer Both line is inside,
			{
				if(vector_thick[cap_wall[1]][0] == _T('-')) 
				{
					temp = cap_wall[0];
					cap_wall[0] = cap_wall[1];
					cap_wall[1] = temp;

					change_chk = 1;
				}
			}
			if(index == cap_wall[1])	// if 'WAL' layer Both line is inside,
			{
				if(vector_thick[cap_wall[0]][0] == _T('-')) 
				{
					temp = cap_wall[0];
					cap_wall[0] = cap_wall[1];
					cap_wall[1] = temp;

					change_chk = 1;
				}
			}
			break;
		case +1 :	
			Line_X = (short) (cx1 - (n_Distance / 10));
			Line_Y = (short) (cy1 - (n_Distance / 10));
			
			dist1 = abs(dist1);
			break;
	}

	switch ( _ttoi(p_DATA->ins_type) )
	{
	case 0:
		ads_vector_image(Line_X, cy2, Line_X, Line_Y, (short)cur_color);
		ads_vector_image(Line_X, Line_Y, cx3, Line_Y, (short)cur_color);
		break;
	case 1:
		if(index == cap_wall[0])
		{
			ads_vector_image(Line_X, cy2, Line_X, (short)(Line_Y+(dist)), (short)cur_color);
			ads_vector_image((short)(Line_X+(dist)), Line_Y, cx3, Line_Y, (short)cur_color);
			Line_X_1 = (short)(Line_X+dist);
			Line_Y_1 = (short)(Line_Y+dist);
			dist_1 = (short)dist1;
		}
		else if(index == cap_wall[1])
		{
			ads_vector_image(Line_X, cy2, Line_X, Line_Y_1, (short)cur_color);
			ads_vector_image(Line_X_1, Line_Y, cx3, Line_Y, (short)cur_color);

			ads_vector_image(Line_X, Line_Y_1, (short)(Line_X+(dist_1)), Line_Y_1, (short)cur_color);
			ads_vector_image(Line_X_1, Line_Y, Line_X_1, (short)(Line_Y+(dist_1)), (short)cur_color);
		}
		else
		{
			ads_vector_image(Line_X, cy2, Line_X, Line_Y, (short)cur_color);
			ads_vector_image(Line_X, Line_Y, cx3, Line_Y, (short)cur_color);
		}
		break;
	case 2:
		if(index == cap_wall[0])
		{
			ads_vector_image(Line_X, cy2, Line_X, (short)(Line_Y+(dist)), (short)cur_color);
			ads_vector_image((short)(Line_X+(dist)), Line_Y, cx3, Line_Y, (short)cur_color);
			Line_X_1 = (short)(Line_X+dist);
			Line_Y_1 = (short)(Line_Y+dist);
			dist_1 = (short)dist1;
		}
		else if(index == cap_wall[1])
		{
			ads_vector_image(Line_X, cy2, Line_X, Line_Y, (short)cur_color);
			ads_vector_image(Line_X, Line_Y, cx3, Line_Y, (short)cur_color);
			ads_vector_image(Line_X, Line_Y_1, (short)(Line_X+(dist_1)), Line_Y_1, (short)cur_color);
			ads_vector_image(Line_X_1, Line_Y, Line_X_1, (short)(Line_Y+(dist_1)), (short)cur_color);
		}
		else
		{
			ads_vector_image(Line_X, cy2, Line_X, Line_Y, (short)cur_color);
			ads_vector_image(Line_X, Line_Y, cx3, Line_Y, (short)cur_color);
		}
		break;
	case 3:
		if(index == cap_wall[0])
		{
			ads_vector_image(Line_X, cy2, Line_X, Line_Y, (short)cur_color);
			ads_vector_image(Line_X, Line_Y, cx3, Line_Y, (short)cur_color);
			Line_X_1 = (short)(Line_X+dist);
			Line_Y_1 = (short)(Line_Y+dist);
			dist_1 = (short)dist1;
		}
		else if(index == cap_wall[1])
		{
			ads_vector_image(Line_X, cy2, Line_X, Line_Y_1, (short)cur_color);
			ads_vector_image(Line_X_1, Line_Y, cx3, Line_Y, (short)cur_color);
			ads_vector_image(Line_X, Line_Y_1, (short)(Line_X+(dist_1)), Line_Y_1, (short)cur_color);
			ads_vector_image(Line_X_1, Line_Y, Line_X_1, (short)(Line_Y+(dist_1)), (short)cur_color);
		}
		else
		{
			ads_vector_image(Line_X, cy2, Line_X, Line_Y, (short)cur_color);
			ads_vector_image(Line_X, Line_Y, cx3, Line_Y, (short)cur_color);
		}
		break;
	default:	break;
	}
}


void WallPointProcess_Vector(struct WallDataList *pTMP) 
{
	int i = 0, mid = 0, add = 0, cen_wall1 = 0, cen_wall2 = 0;
	int cen_location = 0, cap_cnt = 0, cnt;	 //, wall_thick[7]
	TCHAR buf[10]; //, temp_layer[8][5] 
	
	cap_wall[0] = -1;
	cap_wall[1] = -1;
	wall_thick[0] =  _ttoi(pTMP->wall_Thick1); 
	wall_thick[1] =  _ttoi(pTMP->wall_Thick2); 
	wall_thick[2] =  _ttoi(pTMP->wall_Thick3); 
	wall_thick[3] =  _ttoi(pTMP->wall_Thick4); 
	wall_thick[4] =  _ttoi(pTMP->wall_Thick5); 

//	layer_setting();
   
//	strcpy(temp_layer[0], pTMP->wall_line1_Layer);
//	strcpy(temp_layer[1], pTMP->wall_line2_Layer);
//	strcpy(temp_layer[2], pTMP->wall_line3_Layer);
//	strcpy(temp_layer[3], pTMP->wall_line4_Layer);
//	strcpy(temp_layer[4], pTMP->wall_line5_Layer);
//	strcpy(temp_layer[5], pTMP->wall_line6_Layer);

	_tcscpy(vector_thick[0], _T("")); 
	_tcscpy(vector_thick[1], _T("")); 
	_tcscpy(vector_thick[2], _T("")); 
	_tcscpy(vector_thick[3], _T("")); 
	_tcscpy(vector_thick[4], _T("")); 
	_tcscpy(vector_thick[5], _T("")); 
	_tcscpy(vector_thick[6], _T("")); 
	_tcscpy(vector_thick[7], _T("")); 
	//strcpy(WallLineLayer, setlayer("C05"));

	// Eun Code --------- start
	//if(atoi(pTMP->cen_Offset) != 0)	mid = atoi(pTMP->cen_Offset); 
	//else		mid = atoi(pTMP->total_thick)/2;
	mid = _ttoi(pTMP->total_thick)- _ttoi(pTMP->cen_Offset);
	// Eun Code --------- end

	do{
		add = add + wall_thick[i];
		if(i>=4) break;
		i++;
	}while(mid > add);

	cen_location = i-1;
	cen_wall1 = add - mid;
	cen_wall2 = wall_thick[cen_location] - cen_wall1;

	// compute point 
	add = 0;  cnt = cen_location;
	add = add + cen_wall2;

	for(i=cen_location;i>=0;i--)
	{
		if(_tcscmp(temp_layer[i], FreeWallLayer) == 0) 
		{
			cap_wall[cap_cnt] = i;	
			cap_cnt++;
		}
		//cnt = cnt - 1;
		_itot(add, buf, 10); 
		vector_thick[i][0] = _T('-'); 
		_tcscpy(vector_thick[i]+1, buf);    
		
		add = add + wall_thick[i-1];
	}
	
	add = 0;  cnt = cen_location+1;
	add = add + cen_wall1;
	for(i=cen_location+1;i<8;i++)
	{
		if(_tcscmp(temp_layer[i], FreeWallLayer) == 0) 
		{
			cap_wall[cap_cnt] = i;
			cap_cnt++;
		}
		//cnt = cnt + 1;
		_itot(add, buf, 10); 
		vector_thick[i][0] = _T('+'); 
		_tcscpy(vector_thick[i]+1, buf);  
		
		if(wall_thick[i] == 0)	break;
		add = add + wall_thick[i];
	}
	
}
*/

//--------------------------------------------------------------------------------------------//


//blocked by iknow
/*
// WRUN

void WRUN(void)
{
    CADP_LOCK();
    CmdEchoOnOff(OFF);
    WALL_InitWallSetting();
    if (ads_load_dialog(SearchDCLPath("wall.dcl"), &WALL_DCLID) == RTNORM)
    {
        ads_new_dialog("wrun", WALL_DCLID, (CLIENTFUNC)0, &WALL_HDLG);
        WRUN_DCL_INIT();
        WRUN_ACTION_TILE();
        ads_start_dialog(WALL_HDLG, &WALL_STATUS);
		
		if(WALL_STATUS == 0)
		{
	        ads_unload_dialog(WALL_DCLID);
		    ads_retvoid();
			return;
		}
		else if(WALL_STATUS != 1)
		{
			WallDrawMethod = (unsigned short)WALL_STATUS;
		}
		switch(WallDrawMethod)
        {
            case 0 : case 1 :  break;
            case 1000 : WPD(); break;
            case 1001 : WCL(); break;
            case 1002 : WPL(); break;
            case 1003 : WBD(); break;
            case 1004 : WLD(); break;
            case 1005 : WOD(); break;
            case 1006 : WCD(); break;
        }
        ads_unload_dialog(WALL_DCLID);
    }
    else
	{
//      _MSGTable(211);
//		ads_printf(MsgBUF, "WALL.DCL"); //"\n>> WALL.DCL file open failed."
		ads_printf("WALL.DCL file open failed.");
	}
    ads_retvoid();
}
*/


//blocked by iknow
/*

void WRUN_DCL_INIT(void)
{
    ads_set_tile(WALL_HDLG, "fin_lt", FinishLineLayer);
    ads_set_tile(WALL_HDLG, "col_lt", WallLineLayer);
    ads_set_tile(WALL_HDLG, "wal_lt", FreeWallLayer);
    ads_set_tile(WALL_HDLG, "msg", MessageOX);
    ads_set_tile(WALL_HDLG, "wh", HatchDrawOX);
    ads_set_tile(WALL_HDLG, "ab", AutoBreakOX);
    ads_set_tile(WALL_HDLG, "cap_d", CapDistance);
    WRUN_CheckBoxModeTile();
}


void WRUN_ACTION_TILE(void)
{
    //--- Layer Setting part
    //ads_action_tile(WALL_HDLG, "fin_l", (CLIENTFUNC)FinishLineLayerSelect);
    ads_mode_tile(WALL_HDLG, "fin_l", 1);
	ads_action_tile(WALL_HDLG, "col_l", (CLIENTFUNC)WallLineLayerSelect);
    ads_action_tile(WALL_HDLG, "wal_l", (CLIENTFUNC)FreeWallLayerSelect);

    //--- CheckBox Setting Part
    ads_action_tile(WALL_HDLG, "msg", (CLIENTFUNC)MessageCheck);
    ads_action_tile(WALL_HDLG, "wh", (CLIENTFUNC)HatchDrawCheck);
    ads_action_tile(WALL_HDLG, "ab", (CLIENTFUNC)AutoBreakCheck);

    //--- Wall Draw Method Select Part
      //--- 1. Point Draw Action
    ads_action_tile(WALL_HDLG, "pd", (CLIENTFUNC)done_dialog_1000);
      //--- 2. Center Line Select Draw Action
    ads_action_tile(WALL_HDLG, "clo", (CLIENTFUNC)done_dialog_1001);
      //--- 3. Polyline Select Draw Action
    ads_action_tile(WALL_HDLG, "p_s", (CLIENTFUNC)done_dialog_1002);
      //--- 4. Box Wall Draw Action
    ads_action_tile(WALL_HDLG, "bd", (CLIENTFUNC)done_dialog_1003);
      //--- 5. Two Point Draw Action
    ads_action_tile(WALL_HDLG, "tpd", (CLIENTFUNC)done_dialog_1004);
      //--- 6. Center Line Offset Draw Action
    ads_action_tile(WALL_HDLG, "cld", (CLIENTFUNC)done_dialog_1005);
      //--- 7. Column Wall Draw Action
    ads_action_tile(WALL_HDLG, "cwd", (CLIENTFUNC)done_dialog_1006);

    //--- Cap Distance EditBox Part
    ads_action_tile(WALL_HDLG, "cap_d", (CLIENTFUNC)CapDistanceEdit);

    // WRUN Help Button Action Define
    ads_action_tile(WALL_HDLG, "help", (CLIENTFUNC)WRUN_Help);
    ads_action_tile(WALL_HDLG, "accept", (CLIENTFUNC)WRUN_OK);
}


void CALLB WRUN_OK(ads_callback_packet *cpkt)
{
   if(_tcsicmp(WallLineLayer, FreeWallLayer) == 0) 
   {
		ads_alert(_T("WallLineLayer and FreeWallLayer is Equal.")); 
		return;
   }
    ads_done_dialog(cpkt->dialog, 1);
}


void WRUN_CheckBoxModeTile(void)
{
    if (_tcscmp(AutoBreakOX, _T("1")) == 0) 
    {
        ads_mode_tile(WALL_HDLG, _T("clo"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("p_s"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("bd"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("tpd"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("cld"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("cwd"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("w_cap"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("wc"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("msg"), MODE_ENABLE); 
        _tcscpy(HatchDrawOX, _T("0")); 
        ads_set_tile(WALL_HDLG, _T("wh"), HatchDrawOX); 
        ads_mode_tile(WALL_HDLG, _T("wh"), MODE_DISABLE); 
    }
    else
    {
        ads_mode_tile(WALL_HDLG, _T("clo"), MODE_ENABLE); 
        ads_mode_tile(WALL_HDLG, _T("p_s"), MODE_ENABLE); 
        ads_mode_tile(WALL_HDLG, _T("bd"), MODE_ENABLE); 
        ads_mode_tile(WALL_HDLG, _T("tpd"), MODE_ENABLE); 
        ads_mode_tile(WALL_HDLG, _T("cld"), MODE_ENABLE); 
        ads_mode_tile(WALL_HDLG, _T("cwd"), MODE_ENABLE); 
        ads_mode_tile(WALL_HDLG, _T("w_cap"), MODE_ENABLE); 
        ads_mode_tile(WALL_HDLG, _T("wc"), MODE_ENABLE); 
        _tcscpy(MessageOX, _T("0")); 
        ads_set_tile(WALL_HDLG, _T("msg"), MessageOX); 
        ads_mode_tile(WALL_HDLG, _T("msg"), MODE_DISABLE); 
        ads_mode_tile(WALL_HDLG, _T("wh"), MODE_ENABLE); 
    }
}


void WRUN_Help(void)
{
    int i;
    TCHAR *WRUN_sld_name[7] = { _T("CADPH(wpd)"), _T("CADPH(wcl)"), _T("CADPH(wpl)"), 
                              _T("CADPH(wbd)"), _T("CADPH(wld)"), _T("CADPH(wod)"), 
                              _T("CADPH(wcd)") }; 
    TCHAR *WRUN_sld_text[7] = { _T("Point Draw"), _T("Center Line Select Draw"), 
                               _T("Polyline Select Draw"), _T("Box Wall Draw"), 
                               _T("Two Point Draw"), _T("Center Line Offset Draw"), 
                               _T("Column Wall Draw") }; 

    sld_NUM = 7;
    for(i = 0;i < sld_NUM;i++)
    {
        _stprintf(sld_NAME[i], _T("%s"), WRUN_sld_name[i]); 
        _stprintf(sld_TEXT[i], _T("%s"), WRUN_sld_text[i]); 
    }
    cadp_help(_T("WRUN"), 1); 
}

*/

//blocked by iknow

/*
void CALLB done_dialog_1000(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, DEF_PointDraw);

}


void CALLB done_dialog_1001(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, DEF_CenterLineSelectDraw);
}


void CALLB done_dialog_1002(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, DEF_PolylineSelectDraw);
}


void CALLB done_dialog_1003(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, DEF_BoxDraw);
}


void CALLB done_dialog_1004(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, DEF_TwoPointDraw);
}


void CALLB done_dialog_1005(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, DEF_CenterLineOffsetDraw);
}


void CALLB done_dialog_1006(ads_callback_packet *cpkt)
{
    ads_done_dialog(cpkt->dialog, DEF_ColumnWallDraw);
}



void CALLB FinishLineLayerSelect(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    get_layer("LAYER", FinishLineLayer, "S");
		if(strcmp(mValue, "-1") == 0)	{	strcpy(mValue, "0");	return;	}
    //strcpy(FinishLineLayer, RET_HEAD->name);
    _tcscpy(FinishLineLayer, CommonTable[GetLayerPos].List); 
    ads_set_tile(WALL_HDLG, _T("fin_lt"), FinishLineLayer); 
}


void CALLB WallLineLayerSelect(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    get_layer(_T("LAYER"), WallLineLayer, _T("S")); 
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	} 
    //strcpy(WallLineLayer, RET_HEAD->name);
    _tcscpy(WallLineLayer, CommonTable[GetLayerPos].List); 
    ads_set_tile(WALL_HDLG, _T("col_lt"), WallLineLayer); 
}


void CALLB FreeWallLayerSelect(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    get_layer(_T("LAYER"), FreeWallLayer, _T("S")); 
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	} 
    //strcpy(FreeWallLayer, RET_HEAD->name);
    _tcscpy(FreeWallLayer, CommonTable[GetLayerPos].List); 
    ads_set_tile(WALL_HDLG, _T("wal_lt"), FreeWallLayer); 
}


void CALLB MessageCheck(ads_callback_packet *cpkt)
{
    _tcscpy(MessageOX, cpkt->value); 
}


void CALLB HatchDrawCheck(ads_callback_packet *cpkt)
{
    _tcscpy(HatchDrawOX, cpkt->value); 
}


void CALLB AutoBreakCheck(ads_callback_packet *cpkt)
{
    _tcscpy(AutoBreakOX, cpkt->value); 
    WRUN_CheckBoxModeTile();
}


void CALLB CapDistanceEdit(ads_callback_packet *cpkt)
{
    int result;

    result = STR_CHECK(cpkt->value);
    if (result == TRUE)
        _tcscpy(CapDistance, cpkt->value); 
    else
    {
//      _MSGTable(961);
//		ads_alert(MsgBUF);//"Invalid Cap Distance.\n\nPlease correct Cap Distance.\n"
		ads_alert(_T("Invalid Cap Distance.\n\nPlease correct Cap Distance.\n")); 
        ads_set_tile(cpkt->dialog, _T("cap_d"), CapDistance); 
        ads_mode_tile(cpkt->dialog, _T("cap_d"), MODE_SETFOCUS); 
    }
}
*/

//blocked by iknow
/*
// WSET

void WSET(void)
{
    int Flag = TRUE;

    CADP_LOCK();
    CmdEchoOnOff(OFF);
    WALL_InitWallSetting();
    if (ads_load_dialog(SearchDCLPath("wall.dcl"), &WALL_DCLID) == RTNORM)
    {
        while(Flag)
        {
            ads_new_dialog("wset", WALL_DCLID, (CLIENTFUNC)0, &WALL_HDLG);
            WRUN_DCL_INIT();
            WSET_ACTION_TILE();
            ads_start_dialog(WALL_HDLG, &WALL_STATUS);
            switch(WALL_STATUS)
            {
                case 0 : case 1 : Flag = FALSE; break;
            }
        }
        ads_unload_dialog(WALL_DCLID);
    }
    else
	{
//      _MSGTable(211);
//		ads_printf(MsgBUF, "WALL.DCL");//"\n>> WALL.DCL file open failed."
		ads_printf("\n>> WALL.DCL file open failed.");
	}
    ads_retvoid();
}

void WSET_ACTION_TILE(void)
{
    //--- Layer Setting part
    ads_action_tile(WALL_HDLG, "fin_l", (CLIENTFUNC)FinishLineLayerSelect);
    ads_action_tile(WALL_HDLG, "col_l", (CLIENTFUNC)WallLineLayerSelect);
    ads_action_tile(WALL_HDLG, "wal_l", (CLIENTFUNC)FreeWallLayerSelect);

    //--- CheckBox Setting Part
    ads_action_tile(WALL_HDLG, "msg", (CLIENTFUNC)MessageCheck);
    ads_action_tile(WALL_HDLG, "wh", (CLIENTFUNC)HatchDrawCheck);
    ads_action_tile(WALL_HDLG, "ab", (CLIENTFUNC)AutoBreakCheck);

    //--- Cap Distance EditBox Part
    ads_action_tile(WALL_HDLG, "cap_d", (CLIENTFUNC)CapDistanceEdit);
}
*/

//blocked by iknow
/*
void WFD_INIT_DCL(void)
{
    c_sld_image(WALL_HDLG, "ctm1", "CADP0(ctm1)");
    c_sld_image(WALL_HDLG, "ctm2", "CADP0(ctm2)");
    c_sld_image(WALL_HDLG, "ctm3", "CADP0(ctm3)");
    c_sld_image(WALL_HDLG, "ctm4", "CADP0(ctm4)");

    switch(RadioType)
    {
        case 1 : c_sld_image(WALL_HDLG, "sw1", "CADP0(c350-d)");
                 c_sld_image(WALL_HDLG, "sw2", "CADP0(c250-d)");
                 c_sld_image(WALL_HDLG, "sw3", "CADP0(c250-s)");
                 c_sld_image(WALL_HDLG, "sw4", "CADP0(c200-s)");
                 c_sld_image(WALL_HDLG, "sw5", "CADP0(c180-s)");
                 c_sld_image(WALL_HDLG, "sw6", "CADP0(c150-s)");
                 c_sld_image(WALL_HDLG, "sw7", "CADP0(c120-s)");
                 c_sld_image(WALL_HDLG, "sw8", "CADP0(c100-s)");
                 c_sld_image(WALL_HDLG, "sw9", "CADP0(c080-s)");
                 WFD_RadioButtonCheck(RadioType);
                 break;
        case 2 : c_sld_image(WALL_HDLG, "sw1", "CADP0(c350-dso)");
                 c_sld_image(WALL_HDLG, "sw2", "CADP0(c250-dso)");
                 c_sld_image(WALL_HDLG, "sw3", "CADP0(c250-sso)");
                 c_sld_image(WALL_HDLG, "sw4", "CADP0(c200-sso)");
                 c_sld_image(WALL_HDLG, "sw5", "CADP0(c180-sso)");
                 c_sld_image(WALL_HDLG, "sw6", "CADP0(c150-sso)");
                 c_sld_image(WALL_HDLG, "sw7", "CADP0(c120-sso)");
                 c_sld_image(WALL_HDLG, "sw8", "CADP0(c100-sso)");
                 c_sld_image(WALL_HDLG, "sw9", "CADP0(c080-sso)");
                 WFD_RadioButtonCheck(RadioType);
                 break;
        case 3 : c_sld_image(WALL_HDLG, "sw1", "CADP0(c350-dsf)");
                 c_sld_image(WALL_HDLG, "sw2", "CADP0(c250-dsf)");
                 c_sld_image(WALL_HDLG, "sw3", "CADP0(c250-ssf)");
                 c_sld_image(WALL_HDLG, "sw4", "CADP0(c200-ssf)");
                 c_sld_image(WALL_HDLG, "sw5", "CADP0(c180-ssf)");
                 c_sld_image(WALL_HDLG, "sw6", "CADP0(c150-ssf)");
                 c_sld_image(WALL_HDLG, "sw7", "CADP0(c120-ssf)");
                 c_sld_image(WALL_HDLG, "sw8", "CADP0(c100-ssf)");
                 c_sld_image(WALL_HDLG, "sw9", "CADP0(c080-ssf)");
                 WFD_RadioButtonCheck(RadioType);
                 break;
        case 4 : c_sld_image(WALL_HDLG, "sw1", "CADP0(c350-df)");
                 c_sld_image(WALL_HDLG, "sw2", "CADP0(c250-df)");
                 c_sld_image(WALL_HDLG, "sw3", "CADP0(c250-sf)");
                 c_sld_image(WALL_HDLG, "sw4", "CADP0(c200-sf)");
                 c_sld_image(WALL_HDLG, "sw5", "CADP0(c180-sf)");
                 c_sld_image(WALL_HDLG, "sw6", "CADP0(c150-sf)");
                 c_sld_image(WALL_HDLG, "sw7", "CADP0(c120-sf)");
                 c_sld_image(WALL_HDLG, "sw8", "CADP0(c100-sf)");
                 c_sld_image(WALL_HDLG, _T("sw9"), _T("CADP0(c080-sf)")); 
                 WFD_RadioButtonCheck(RadioType);
                 break;
    }
    ads_set_tile(WALL_HDLG, WTBSEL, ButtonON);
    ads_mode_tile(WALL_HDLG, WTSEL, MODE_SETFOCUS);
    if (_tcscmp(CornerMethod, _T("ctm1")) == 0) 
    {
        currentImage(WALL_HDLG, CornerMethod, 1);
        currentImage(WALL_HDLG, _T("ctm2"), 0); 
        currentImage(WALL_HDLG, _T("ctm3"), 0); 
        currentImage(WALL_HDLG, _T("ctm4"), 0); 
    }
    else if (_tcscmp(CornerMethod, _T("ctm2")) == 0) 
    {
        currentImage(WALL_HDLG, CornerMethod, 1);
        currentImage(WALL_HDLG, _T("ctm1"), 0); 
        currentImage(WALL_HDLG, _T("ctm3"), 0); 
        currentImage(WALL_HDLG, _T("ctm4"), 0); 
    }
    else if (_tcscmp(CornerMethod, _T("ctm3")) == 0) 
    {
        currentImage(WALL_HDLG, CornerMethod, 1);
        currentImage(WALL_HDLG, _T("ctm1"), 0); 
        currentImage(WALL_HDLG, _T("ctm2"), 0); 
        currentImage(WALL_HDLG, _T("ctm4"), 0); 
    }
    else if (_tcscmp(CornerMethod, _T("ctm4")) == 0)  
    {
        currentImage(WALL_HDLG, CornerMethod, 1);
        currentImage(WALL_HDLG, _T("ctm1"), 0); 
        currentImage(WALL_HDLG, _T("ctm2"), 0); 
        currentImage(WALL_HDLG, _T("ctm3"), 0); 
    }
}
*/


//blocked by iknow
/*
void WFD_ACTION_TILE(void)
{
    ads_action_tile(WALL_HDLG, "sw1", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw2", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw3", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw4", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw5", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw6", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw7", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw8", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "sw9", (CLIENTFUNC)WFD_WallTypeSelect);
    ads_action_tile(WALL_HDLG, "f1",  (CLIENTFUNC)WFD_RadioButtonSelect);
    ads_action_tile(WALL_HDLG, "f2",  (CLIENTFUNC)WFD_RadioButtonSelect);
    ads_action_tile(WALL_HDLG, "f3",  (CLIENTFUNC)WFD_RadioButtonSelect);
    ads_action_tile(WALL_HDLG, "f4",  (CLIENTFUNC)WFD_RadioButtonSelect);
    ads_action_tile(WALL_HDLG, "ctm1", (CLIENTFUNC)WFD_CornerMethod);
    ads_action_tile(WALL_HDLG, "ctm2", (CLIENTFUNC)WFD_CornerMethod);
    ads_action_tile(WALL_HDLG, "ctm3", (CLIENTFUNC)WFD_CornerMethod);
    ads_action_tile(WALL_HDLG, "ctm4", (CLIENTFUNC)WFD_CornerMethod);
}

void WFD_INIT(char *newtile)
{
    //---------- NONE Standard Wall Type -----
    if (strcmp(newtile, "sw1") == 0 && RadioType == 1)
    {
        StandardWallType = NONE_WallType_350;
        ads_mode_tile(WALL_HDLG, "sw1", MODE_SETFOCUS);
    }
    else if (strcmp(newtile, "sw2") == 0 && RadioType == 1)
    {
        StandardWallType = NONE_WallType_250_1;
        ads_mode_tile(WALL_HDLG, "sw2", MODE_SETFOCUS);
    }
    else if (strcmp(newtile, "sw3") == 0 && RadioType == 1)
    {
        StandardWallType = NONE_WallType_250_2;
        ads_mode_tile(WALL_HDLG, "sw3", MODE_SETFOCUS);
    }
    else if (strcmp(newtile, "sw4") == 0 && RadioType == 1)
    {
        StandardWallType = NONE_WallType_200;
        ads_mode_tile(WALL_HDLG, "sw4", MODE_SETFOCUS);
    }
    else if (strcmp(newtile, "sw5") == 0 && RadioType == 1)
    {
        StandardWallType = NONE_WallType_180;
        ads_mode_tile(WALL_HDLG, "sw5", MODE_SETFOCUS);
    }
    else if (strcmp(newtile, "sw6") == 0 && RadioType == 1)
    {
        StandardWallType = NONE_WallType_150;
        ads_mode_tile(WALL_HDLG, _T("sw6"), MODE_SETFOCUS); 
    }
    else if (_tcscmp(newtile, _T("sw7")) == 0 && RadioType == 1) 
    {
        StandardWallType = NONE_WallType_120;
        ads_mode_tile(WALL_HDLG, _T("sw7"), MODE_SETFOCUS); 
    }
    else if (_tcscmp(newtile, _T("sw8")) == 0 && RadioType == 1) 
    {
        StandardWallType = NONE_WallType_100;
        ads_mode_tile(WALL_HDLG, _T("sw8"), MODE_SETFOCUS); 
    }
    else if (_tcscmp(newtile, _T("sw9")) == 0 && RadioType == 1) 
    {
        StandardWallType = NONE_WallType_80;
        ads_mode_tile(WALL_HDLG, _T("sw9"), MODE_SETFOCUS); 
    }

    //---------- OUTSIDE Standard Wall Type -----
    else if (_tcscmp(newtile, _T("sw1")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_350;
    else if (_tcscmp(newtile, _T("sw2")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_250_1;
    else if (_tcscmp(newtile, _T("sw3")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_250_2;
    else if (_tcscmp(newtile, _T("sw4")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_200;
    else if (_tcscmp(newtile, _T("sw5")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_180;
    else if (_tcscmp(newtile, _T("sw6")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_150; 
    else if (_tcscmp(newtile, _T("sw7")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_120;
    else if (_tcscmp(newtile, _T("sw8")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_100;
    else if (_tcscmp(newtile, _T("sw9")) == 0 && RadioType == 2) 
        StandardWallType = OUTSIDE_WallType_80;

    //---------- INSIDE Standard Wall Type -----
    else if (_tcscmp(newtile, _T("sw1")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_350;
    else if (_tcscmp(newtile, _T("sw2")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_250_1;
    else if (_tcscmp(newtile, _T("sw3")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_250_2;
    else if (_tcscmp(newtile, _T("sw4")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_200;
    else if (_tcscmp(newtile, _T("sw5")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_180;
    else if (_tcscmp(newtile, _T("sw6")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_150;
    else if (_tcscmp(newtile, _T("sw7")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_120;
    else if (_tcscmp(newtile, _T("sw8")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_100;
    else if (_tcscmp(newtile, _T("sw9")) == 0 && RadioType == 3) 
        StandardWallType = INSIDE_WallType_80;

    //---------- BOTH Standard Wall Type -----
    else if (_tcscmp(newtile, _T("sw1")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_350;
    else if (_tcscmp(newtile, _T("sw2")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_250_1;
    else if (_tcscmp(newtile, _T("sw3")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_250_2;
    else if (_tcscmp(newtile, _T("sw4")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_200;
    else if (_tcscmp(newtile, _T("sw5")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_180;
    else if (_tcscmp(newtile, _T("sw6")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_150;
    else if (_tcscmp(newtile, _T("sw7")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_120;
    else if (_tcscmp(newtile, _T("sw8")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_100;
    else if (_tcscmp(newtile, _T("sw9")) == 0 && RadioType == 4) 
        StandardWallType = BOTH_WallType_80;
}


void CALLB WFD_WallTypeSelect(ads_callback_packet *cpkt)
{
    TCHAR newtile[TILE_STR_LIMIT]; 

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
    _tcscpy(WTSEL, newtile); 
    WFD_INIT(newtile);
}


void CALLB WFD_RadioButtonSelect(ads_callback_packet *cpkt)
{
    TCHAR newtile[TILE_STR_LIMIT]; 

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
    _tcscpy(WTBSEL, newtile); 
    if (_tcscmp(newtile, _T("f1")) == 0) RadioType = 1; 
    else if (_tcscmp(newtile, _T("f2")) == 0) RadioType = 2; 
    else if (_tcscmp(newtile, _T("f3")) == 0) RadioType = 3; 
    else if (_tcscmp(newtile, _T("f4")) == 0) RadioType = 4; 
    WFD_INIT_DCL();
}


void CALLB WFD_CornerMethod(ads_callback_packet *cpkt)
{
    TCHAR newtile[TILE_STR_LIMIT];

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
    if (_tcscmp(newtile, _T("ctm1")) == 0) 
    {
        UserWallMethod = 1;
        _tcscpy(CornerMethod, newtile); 
        currentImage(WALL_HDLG, _T("ctm1"), 1); 
        currentImage(WALL_HDLG, _T("ctm2"), 0); 
        currentImage(WALL_HDLG, _T("ctm3"), 0); 
        currentImage(WALL_HDLG, _T("ctm4"), 0); 
    }
    else if (_tcscmp(newtile, _T("ctm2")) == 0) 
    { 
        UserWallMethod = 2;
        _tcscpy(CornerMethod, newtile); 
        currentImage(WALL_HDLG, _T("ctm1"), 0); 
        currentImage(WALL_HDLG, _T("ctm2"), 1); 
        currentImage(WALL_HDLG, _T("ctm3"), 0); 
        currentImage(WALL_HDLG, _T("ctm4"), 0); 
    }
    else if (_tcscmp(newtile, _T("ctm3")) == 0) 
    {
        UserWallMethod = 3;
        _tcscpy(CornerMethod, newtile); 
        currentImage(WALL_HDLG, _T("ctm1"), 0); 
        currentImage(WALL_HDLG, _T("ctm2"), 0); 
        currentImage(WALL_HDLG, _T("ctm3"), 1); 
        currentImage(WALL_HDLG, _T("ctm4"), 0); 
    }
    else if (_tcscmp(newtile, _T("ctm4")) == 0) 
    {
        UserWallMethod = 4;
        _tcscpy(CornerMethod, newtile); 
        currentImage(WALL_HDLG, _T("ctm1"), 0); 
        currentImage(WALL_HDLG, _T("ctm2"), 0); 
        currentImage(WALL_HDLG, _T("ctm3"), 0); 
        currentImage(WALL_HDLG, _T("ctm4"), 1); 
    }
}

void WFD_RadioButtonCheck(int Type)
{
    switch(Type)
    {
        case 1 :
             if (StandardWallType > NONE_WallType_80)
                 StandardWallType = (unsigned short)(StandardWallType % 9);
             break;
        case 2 :
             if (StandardWallType < OUTSIDE_WallType_350 ||
                 StandardWallType > OUTSIDE_WallType_80)
                 StandardWallType = (unsigned short)((StandardWallType % 9) + 9);
             break;
        case 3 :
             if (StandardWallType < INSIDE_WallType_350 ||
                 StandardWallType > INSIDE_WallType_80)
                 StandardWallType = (unsigned short)((StandardWallType % 9) + 18);
             break;
        case 4 :
             if (StandardWallType < BOTH_WallType_350 ||
                 StandardWallType > BOTH_WallType_80)
                 StandardWallType = (unsigned short)((StandardWallType % 9) + 27);
             break;
    }
}
*/


//blocked by iknow
/*
// WPD

void WPD(void)
{
	int i, retCode, flag, AutoBreak_Chk;
    char optionSelect[50];
    char option[10];
    ads_point TMP_NextPoint;
    struct UndoPoint *TMP = NULL, *PREV = NULL;
    struct UndoSelectGroup *TMP1 = NULL, *PREV1 = NULL;
    struct UndoInters *TMP2 = NULL, *PREV2 = NULL;
    struct resbuf *PList;
    char Choice[10]="";

	CADP_LOCK();

	if(!AutoBreakFlag)
		AutoBreakFlag=1;

    flag = TRUE;
	AutoBreak_Chk = 0;
	ads_printf("\n WPD - Wall Point Draw...");

    if (WALL == 0) {
//		CADP_LOCK();
		cpads_init();
	    }
    else if (WALL==2 || WALL==3 ){
        PList = resbufList;
        // ads_printf("\n");
        // while (PList != NULL){
        //       ads_printf(">> %f,%f\n", (PList->resval.rpoint)[X], (PList->resval.rpoint)[Y]);
        //       PList = PList->rbnext;
        //       }
        // return;
        }

	WallDrawMethod = 1000;

	for(i=0;i<8;i++)
	{
		ads_name_clear(h_name[i]);
	}

	StandardWallType = USER_WallType;  //		BOTH_WallType_350
	
	GRP_HEAD = GRP_1 = GRP_2 = NULL;
    UNDO_HEAD = NULL;
    UNDO_GRP_HEAD = NULL;
    //UserWallMethod = 1;
    PointComp = FALSE;
    AutoBreakStatus = FALSE;
    //optionSelect = (char *) malloc(sizeof(char[10]));
    CmdEchoOnOff(OFF);
    OsModeSet(33);

	WALL_InitWallSetting();
    WALL_IntersClear();

	if(WALL == 0) {
		if (WFD_RunStatus != TRUE) {
			WallStatus = 1; WFD();
			if(WALL_STATUS == 0)
			{	
				WFD_RunStatus = 0;
				//set_var_int("CMDECHO", 1);
				//set_var_int("PICKBOX", 1);
				cpads_reco(); ads_retvoid();
				return;
			}
		}
		
//		_MSGTable(962);
//		ads_printf(MsgBUF);
		ads_printf(_T("Press [D]Setting DCL, [S]Standard Wall ....")); 
	
		ads_initget(RSG_OTHER, _T("D S"));	   
//		_MSGTable(780);
//		while ((retCode = ads_getpoint(NULL, MsgBUF, WALL_StartPoint)) != RTNORM)//"\n>> Start Point [1.P] : "
		while ((retCode = ads_getpoint(NULL, _T("\n>> Start Point [1.P] : "), WALL_StartPoint)) != RTNORM) 
		{
			if (retCode == RTCAN)
			{
				cpads_reco(); ads_retvoid();
				WALL = 0; return;
			}
			else if (retCode == RTKWORD && ads_getinput(option) == RTNORM)
			{
				if (_tcscmp(_tcsupr(option), _T("D")) == 0) WSET(); 
				else if (_tcscmp(_tcsupr(option), _T("S")) == 0) 
				{
					WallStatus = 1; WFD();
				}
				else if (_tcscmp(option , _T("")) == 0) break; 
			}
			else
			{
				cpads_reco(); ads_retvoid(); 
				//set_var_int("CMDECHO", 1);
				//set_var_int("PICKBOX", 1);
				return;
			}
			ads_initget(RSG_OTHER, _T("D S")); 
		}
		ads_initget(RSG_NONULL, NULL);
	    }
	else if(WALL == 1) {
//		_MSGTable(780);	
//		while ((retCode = ads_getpoint(NULL, MsgBUF, WALL_StartPoint)) != RTNORM) { //"\n>> Start Point [1.P] : "
		while ((retCode = ads_getpoint(NULL, _T("\n>> Start Point [1.P] : "), WALL_StartPoint)) != RTNORM) {   
			if (retCode == RTCAN) {
			    cpads_reco(); ads_retvoid();  //free(optionSelect);
				return;
			    }
		    }
		}
	else if(WALL==2 || WALL==3) {
        if (PList==NULL) { cpads_reco(); ads_retvoid(); return; }

		Cpoint(WALL_StartPoint, PList->resval.rpoint);
        PList = PList->rbnext;
        }


	if(WALL==2 || WALL==3) {
        if (PList==NULL) { cpads_reco(); ads_retvoid(); return; }

		Cpoint(TMP_NextPoint, PList->resval.rpoint);
        PList = PList->rbnext;
	    }
	else {
	   while (flag) {
//         _MSGTable(529);
//		   retCode = ads_getpoint(WALL_StartPoint, MsgBUF, TMP_NextPoint);//"\n>> Next Point [2.P] : "
		   retCode = ads_getpoint(WALL_StartPoint, _T("\n>> Next Point [2.P] : "), TMP_NextPoint); 
           if (retCode == RTCAN) {
			   cpads_reco(); ads_retvoid(); //free(optionSelect); 
			   return;
               }
           else if (retCode == RTNORM) {
               flag = FALSE; break;
               }
           else {
			   //free(optionSelect);
			   cpads_reco(); ads_retvoid(); 
			   //set_var_int("CMDECHO", 1);
			   //set_var_int("PICKBOX", 1);
			   return;
               }
           }
        }
    
	OsModeSet(0);
	
	WallAngleProcess(WALL_StartPoint, TMP_NextPoint);
    WallPointProcess(WALL_StartPoint, INTERS_1);
    WallPointProcess(TMP_NextPoint, INTERS_2);
    UndoIntersStore();
    UndoPointStore(WALL_StartPoint);
    ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE); 
    WallLineDrawing(DRAW_TYPE_1);
    ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE); 

    Cpoint(WALL_NextPoint_1, TMP_NextPoint);

	// KYS CAD Laboratory New Source
	if(_tcscmp(AutoBreakOX,_T("1"))==0) 
		AutoBreakRoutine(GRP_HEAD,WALL_StartPoint,TMP_NextPoint);
	
    GRP_1 = GRP_HEAD;
    UndoSelectGroupStore(GRP_1);
    OsModeSet(33);
    Cpoint(WALL_CapPoint, TMP_NextPoint);
    Cpoint(WALL_ClosePoint, TMP_NextPoint);
    
	//Cpoint(WALL_NextPoint_1, TMP_NextPoint);
	
    flag = TRUE;
    ads_initget(RSG_OTHER, _T("CA")); 
   
//////////////////////////////////////////////////////////////////////////////////////////////////		

		
    // { int i; ads_getint("",&i); }
	while (flag)
    {
	    if (WALL==2 || WALL==3) {
           if (PList==NULL){
               return;
               // ads_initget(RSG_OTHER, "Y N");
			   // retCode = ads_getkword("\n> CAP [Y/N]", Choice);

               // if (strcmp(strupr(Choice), "Y") == 0) {
               //     ; //---------
               //     }
               // return;
               }
           else {
		       Cpoint(WALL_NextPoint_2, PList->resval.rpoint);
               PList = PList->rbnext;
               retCode = RTNORM;
               }
           }
        else {
           retCode = ads_getpoint(WALL_NextPoint_1, _T("\n>> CAp/<Next Point> : "), WALL_NextPoint_2);	//    
           }
       if (retCode == RTCAN) {
			if (_tcscmp(HatchDrawOX, _T("1")) == 0) { 
			    //	ads_printf("\n RTCAN -- Hatch_Process(0)");
				Hatch_Process(0);
			    }
			//free(optionSelect);
			cpads_reco();
			ads_retvoid(); 
			return;
            }
        else if (retCode == RTKWORD && ads_getinput(optionSelect) == RTNORM) {
            if (_tcscmp(_tcsupr(optionSelect), _T("CA")) == 0) {  
                OsModeSet(0);
                WALL_IntersClear();
                WallAngleProcess(WALL_StartPoint, TMP_NextPoint);
                WallPointProcess(WALL_StartPoint, INTERS_1);
                WallAngleProcess(WALL_StartPoint, TMP_NextPoint);
                WallPointProcess(TMP_NextPoint, INTERS_4);
                if(StandardWallType != USER_WallType)
                {
					WallCapLineDraw(WALL_ONE);
                    WallCapLineDraw1(WALL_ONE);
                }
                else
				{
                    WallCapLineDraw2(WALL_ONE);
				}

                // Hatch Draw Process
				
				if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(2);	}   
                ads_redraw(NULL, 1);
				
                //free(optionSelect);
				cpads_reco(); ads_retvoid(); 
				//set_var_int("CMDECHO", 1);
				//set_var_int("PICKBOX", 1);
				return;
                }
            }
        else if (retCode == RTNORM) {
            flag = FALSE; break;
            }
        else if (retCode != RTNORM) {
			if (_tcscmp(HatchDrawOX, _T("1")) == 0) {  
				Hatch_Process(0);
			    }
			//free(optionSelect);
			cpads_reco(); ads_retvoid(); 
			//set_var_int("CMDECHO", 1);
			//set_var_int("PICKBOX", 1);
			return;
        }
    }
    ads_initget(RSG_NONULL, NULL);
    OsModeSet(0);
    WallAngleProcess(WALL_NextPoint_1, WALL_NextPoint_2);
    WallPointProcess(WALL_NextPoint_1, INTERS_3);
    WallPointProcess(WALL_NextPoint_2, INTERS_4);
    UndoPointStore(WALL_NextPoint_1);
    UndoPointStore(WALL_NextPoint_2);
    ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE);  
    WallLineDrawing(DRAW_TYPE_2);
    ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);  
    UndoSelectGroupStore(GRP_2);
    WallIntersProcess();

    // Point Compare Process
*/
    /*if (PointComp == FALSE)
    {
        if ((INT2_FINOUT_pt[X] == INT3_FINOUT_pt[X] && INT2_FINOUT_pt[Y] == INT3_FINOUT_pt[Y]) &&
            (INT2_OUTSIDE_1_pt[X] == INT3_OUTSIDE_1_pt[X] && INT2_OUTSIDE_1_pt[Y] == INT3_OUTSIDE_1_pt[Y]) &&
            (INT2_OUTSIDE_2_pt[X] == INT3_OUTSIDE_2_pt[X] && INT2_OUTSIDE_2_pt[Y] == INT3_OUTSIDE_3_pt[Y]) &&
            (INT2_OUTSIDE_3_pt[X] == INT3_OUTSIDE_3_pt[X] && INT2_OUTSIDE_3_pt[Y] == INT3_OUTSIDE_3_pt[Y]) &&
            (INT2_INSIDE_3_pt[X] == INT3_INSIDE_3_pt[X] && INT2_INSIDE_3_pt[Y] == INT3_INSIDE_3_pt[Y]) &&
            (INT2_INSIDE_2_pt[X] == INT3_INSIDE_2_pt[X] && INT2_INSIDE_2_pt[Y] == INT3_INSIDE_2_pt[Y]) &&
            (INT2_INSIDE_1_pt[X] == INT3_INSIDE_1_pt[X] && INT2_INSIDE_1_pt[Y] == INT3_INSIDE_1_pt[Y]) &&
            (INT2_FININ_pt[X] == INT3_FININ_pt[X] && INT2_FININ_pt[Y] == INT3_FININ_pt[Y]))
        {
            Cpoint(INT_FINOUT_pt, INT2_FINOUT_pt);
            Cpoint(INT_OUTSIDE_1_pt, INT2_OUTSIDE_1_pt);
            Cpoint(INT_OUTSIDE_2_pt, INT2_OUTSIDE_2_pt);
            Cpoint(INT_OUTSIDE_3_pt, INT2_OUTSIDE_3_pt);
            Cpoint(INT_INSIDE_3_pt, INT2_INSIDE_3_pt);
            Cpoint(INT_INSIDE_2_pt, INT2_INSIDE_2_pt);
            Cpoint(INT_INSIDE_1_pt, INT2_INSIDE_1_pt);
            Cpoint(INT_FININ_pt, INT2_FININ_pt);
            PointComp = TRUE;
        }
    } */
/*
	

	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		switch(UserWallMethod)
		{
			case 1 : WallEntityModify(GRP_1, EP);
					 WallEntityModify(GRP_2, SP);
					 break;
			case 2 : WUD_WallEntityModify1(GRP_1, EP);
					 WUD_WallEntityModify1(GRP_2, SP);
					 break;
			case 3 : WUD_WallEntityModify2(GRP_1, EP);
					 WUD_WallEntityModify2(GRP_2, SP);
					 break;
			case 4 : WUD_WallEntityModify3(GRP_1, EP);
					 WUD_WallEntityModify3(GRP_2, SP);
					 break;
		} // switch loop
	}
	if (WALL!=2 && WALL!=3) ads_redraw(NULL, 1);

	// KYS CAD Laboratory New Source
	if(strcmp(AutoBreakOX,"1")==0)
		AutoBreakRoutine(GRP_2,WALL_NextPoint_1,WALL_NextPoint_2);
	   
    while (TRUE)
    {
        int wpl_inter=0;
        WALL_IntersClear();
        WallAngleProcess(WALL_NextPoint_1, WALL_NextPoint_2);
        WallPointProcess(WALL_NextPoint_1, INTERS_1);
        WallPointProcess(WALL_NextPoint_2, INTERS_2);
        UndoIntersStore();
        Cpoint(WALL_CapEnd_1, WALL_NextPoint_1);
        Cpoint(WALL_CloseEnd_1, WALL_NextPoint_1);
        Cpoint(WALL_NextPoint_1, WALL_NextPoint_2);
        Cpoint(WALL_CapEnd_2, WALL_NextPoint_2);
        Cpoint(WALL_CloseEnd_2, WALL_NextPoint_2);
        OsModeSet(33);
        ads_initget(RSG_OTHER, "CL CA U");
        while(TRUE)
        {
            if (WALL!=2 && \
                UNDO_HEAD->next == NULL && UNDO_GRP_HEAD->next == NULL && UNDO_INT_HEAD->next == NULL)
            {
                //------- { int i; ads_getint("333333",&i); }
                Cpoint(WALL_StartPoint, UNDO_HEAD->UndoPt);
                GRP_HEAD = GRP_1 = GRP_2 = NULL;
                UNDO_HEAD = NULL;
                UNDO_GRP_HEAD = NULL;
                UNDO_INT_HEAD = NULL;
                PointComp = FALSE;
                AutoBreak_Chk = 0;
                OsModeSet(33);
                WALL_IntersClear();
//              _MSGTable(529);
//				retCode = ads_getpoint(WALL_StartPoint, MsgBUF, TMP_NextPoint);
				retCode = ads_getpoint(WALL_StartPoint, _T("\n다음점: "), TMP_NextPoint);  
				
                if (retCode == RTCAN || retCode != RTNORM)
                {
					//free(optionSelect);
					cpads_reco(); ads_retvoid(); 
					return;
                }
                OsModeSet(0);
                WallAngleProcess(WALL_StartPoint, TMP_NextPoint);
                WallPointProcess(WALL_StartPoint, INTERS_1);
                WallPointProcess(TMP_NextPoint, INTERS_2);
                UndoIntersStore();
                UndoPointStore(WALL_StartPoint);
                ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE);  
                WallLineDrawing(DRAW_TYPE_1);
                ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);  

				// KYS CAD Laboratory New Source
				if(_tcscmp(AutoBreakOX,_T("1"))==0)  
					AutoBreakRoutine(GRP_HEAD,WALL_StartPoint,TMP_NextPoint);

               GRP_1 = GRP_HEAD;
                UndoSelectGroupStore(GRP_1);
                OsModeSet(33);
                Cpoint(WALL_CapPoint, TMP_NextPoint);
                Cpoint(WALL_ClosePoint, TMP_NextPoint);
                Cpoint(WALL_NextPoint_1, TMP_NextPoint);
                ads_initget(RSG_OTHER, _T("CA"));  
                retCode = ads_getpoint(WALL_NextPoint_1, _T("\n>> CAp/<Next Point> : "), WALL_NextPoint_2);  
                if (retCode == RTCAN) {
					// Hatch Draw Process
					if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  
					//free(optionSelect);
					cpads_reco(); ads_retvoid(); 
					return;
                    }
                else if (retCode == RTKWORD && ads_getinput(optionSelect) == RTNORM) {
                    if (_tcscmp(_tcsupr(optionSelect), _T("CA")) == 0) {  
                        OsModeSet(0);
                        WALL_IntersClear();
                        WallAngleProcess(WALL_StartPoint, TMP_NextPoint);
                        WallPointProcess(WALL_StartPoint, INTERS_1);
                        WallAngleProcess(WALL_StartPoint, TMP_NextPoint);
                        WallPointProcess(TMP_NextPoint, INTERS_4);
                       
						if (StandardWallType != USER_WallType)
                        {
                            WallCapLineDraw(WALL_ONE);
                            WallCapLineDraw1(WALL_ONE);
                        }
                        else
						{
                            WallCapLineDraw2(WALL_ONE);
						}
						
						
                        // Hatch Draw Process	
				
						if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(2);	}  
						ads_redraw(NULL, 1);
                        
						//free(optionSelect);
						cpads_reco(); ads_retvoid(); 
						//set_var_int("CMDECHO", 1);
						//set_var_int("PICKBOX", 1);
						return;
                        }
                    }
                else if (retCode != RTNORM) {
					 if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  
                     }
                ads_initget(RSG_NONULL, NULL);
                OsModeSet(0);
                WallAngleProcess(WALL_NextPoint_1, WALL_NextPoint_2);
                WallPointProcess(WALL_NextPoint_1, INTERS_3);
                WallPointProcess(WALL_NextPoint_2, INTERS_4);
                ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE);  
                WallLineDrawing(DRAW_TYPE_2);
                UndoSelectGroupStore(GRP_2);
                WallIntersProcess();

                // Point Compare Process
*/
                /*if (PointComp == FALSE)
                {
                    if ((INT2_FINOUT_pt[X] == INT3_FINOUT_pt[X] && INT2_FINOUT_pt[Y] == INT3_FINOUT_pt[Y]) &&
                        (INT2_OUTSIDE_1_pt[X] == INT3_OUTSIDE_1_pt[X] && INT2_OUTSIDE_1_pt[Y] == INT3_OUTSIDE_1_pt[Y]) &&
                        (INT2_OUTSIDE_2_pt[X] == INT3_OUTSIDE_2_pt[X] && INT2_OUTSIDE_2_pt[Y] == INT3_OUTSIDE_3_pt[Y]) &&
                        (INT2_OUTSIDE_3_pt[X] == INT3_OUTSIDE_3_pt[X] && INT2_OUTSIDE_3_pt[Y] == INT3_OUTSIDE_3_pt[Y]) &&
                        (INT2_INSIDE_3_pt[X] == INT3_INSIDE_3_pt[X] && INT2_INSIDE_3_pt[Y] == INT3_INSIDE_3_pt[Y]) &&
                        (INT2_INSIDE_2_pt[X] == INT3_INSIDE_2_pt[X] && INT2_INSIDE_2_pt[Y] == INT3_INSIDE_2_pt[Y]) &&
                        (INT2_INSIDE_1_pt[X] == INT3_INSIDE_1_pt[X] && INT2_INSIDE_1_pt[Y] == INT3_INSIDE_1_pt[Y]) &&
                        (INT2_FININ_pt[X] == INT3_FININ_pt[X] && INT2_FININ_pt[Y] == INT3_FININ_pt[Y]))
                    {
                        Cpoint(INT_FINOUT_pt, INT2_FINOUT_pt);
                        Cpoint(INT_OUTSIDE_1_pt, INT2_OUTSIDE_1_pt);
                        Cpoint(INT_OUTSIDE_2_pt, INT2_OUTSIDE_2_pt);
                        Cpoint(INT_OUTSIDE_3_pt, INT2_OUTSIDE_3_pt);
                        Cpoint(INT_INSIDE_3_pt, INT2_INSIDE_3_pt);
                        Cpoint(INT_INSIDE_2_pt, INT2_INSIDE_2_pt);
                        Cpoint(INT_INSIDE_1_pt, INT2_INSIDE_1_pt);
                        Cpoint(INT_FININ_pt, INT2_FININ_pt);
                        PointComp = TRUE;
                    }
                }  */
/*		
                if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
				   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
				   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
				   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
				{	;	}
				else
				{
					switch(UserWallMethod)
					{
						case 1 : WallEntityModify(GRP_1, EP);
								 WallEntityModify(GRP_2, SP);
								 break;
						case 2 : WUD_WallEntityModify1(GRP_1, EP);
								 WUD_WallEntityModify1(GRP_2, SP);
								 break;
						case 3 : WUD_WallEntityModify2(GRP_1, EP);
								 WUD_WallEntityModify2(GRP_2, SP);
								 break;
						case 4 : WUD_WallEntityModify3(GRP_1, EP);
								 WUD_WallEntityModify3(GRP_2, SP);
								 break;
					} // switch loop
				}
                ads_redraw(NULL, 1);
				ads_command(RTSTR, "undo", RTSTR, "end", RTNONE);

				// KYS CAD Laboratory New Source
				if(strcmp(AutoBreakOX,"1")==0)
					AutoBreakRoutine(GRP_2,WALL_NextPoint_1,WALL_NextPoint_2);				
		 
                WALL_IntersClear();
                WallAngleProcess(WALL_NextPoint_1, WALL_NextPoint_2);
                WallPointProcess(WALL_NextPoint_1, INTERS_1);
                WallPointProcess(WALL_NextPoint_2, INTERS_2);
                UndoIntersStore();
                Cpoint(WALL_CapEnd_1, WALL_NextPoint_1);
                Cpoint(WALL_CloseEnd_1, WALL_NextPoint_1);
                Cpoint(WALL_NextPoint_1, WALL_NextPoint_2);
                Cpoint(WALL_CapEnd_2, WALL_NextPoint_2);
                Cpoint(WALL_CloseEnd_2, WALL_NextPoint_2);
                OsModeSet(33);
                ads_initget(RSG_OTHER, "CL CA U");
            }

            //----- { int i; ads_getint("222222",&i); }
	        if (WALL==2 || WALL==3) {
               if (PList==NULL){
                   if (WALL==2) {  //---- open polyline
                       ads_initget(RSG_OTHER, "CA CL");
			           retCode = ads_getkword("\n> Cap/CLose ? [CA]p/[CL]ose :", Choice);
			           // ads_printf("\n>>>> %s\n",Choice);
                       if (_tcscmp(_tcsupr(Choice), _T("CL")) == 0) wpl_inter=1;       //--- Close Func  
                       else if (_tcscmp(_tcsupr(Choice), _T("CA")) == 0) wpl_inter=2;  //--- CAp Func    
                       if (wpl_inter==0){
                          ads_redraw(NULL, 1);
                          return;
                          }
                       retCode = RTKWORD;
                       }
                   else {
                       wpl_inter=1;   //---- CLose Func
                       retCode = RTKWORD;
                       }
                   }
               else {
		           Cpoint(WALL_NextPoint_2, PList->resval.rpoint);
                   PList = PList->rbnext;
                   retCode = RTNORM;
                   }
               }
            else {
               retCode = ads_getpoint(WALL_NextPoint_1, _T("\n>> CLose/CAp/Undo/<Next Point> : "), WALL_NextPoint_2);  
               } 

            if (retCode == RTNORM) break;
            if (retCode == RTCAN)
            {
                ads_initget(RSG_NONULL, NULL);

				// Hatch Draw Process
				
				if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  
				//free(optionSelect);
				cpads_reco(); ads_retvoid(); 
				return;
            }
            else if ( wpl_inter != 0 || (retCode == RTKWORD && ads_getinput(optionSelect) == RTNORM))
            {
                if (wpl_inter==1 || _tcscmp(_tcsupr(optionSelect), _T("CL"))==0) {  
                    switch(UserWallMethod)
                    {
                        case 1 : WALL_CloseProcess(); break;
                        case 2 : case 3 : case 4 :
                             WUD_CloseProcess(); break;
                    };

                    // Hatch Draw Process
				
					if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(1);	}  

                    ads_redraw(NULL, 1);
					//free(optionSelect);
					cpads_reco(); ads_retvoid();
					//set_var_int("CMDECHO", 1);
					//set_var_int("PICKBOX", 1);
					return;
                }
                else if (wpl_inter==2 || _tcscmp(_tcsupr(optionSelect), _T("CA"))==0) {  
					switch(UserWallMethod)
                    {
                        case 1 :
							// Eun code 'ca' option 정상 drawing..
                             WUD_CapProcess();   //WALL_CapProcess(WALL_MORE);
                             break;
                        case 2 : case 3 : case 4 :
                             WUD_CapProcess();
                             break;
                    } // switch loop
					
					// Hatch Draw Process
					if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(2);	}  
					ads_redraw(NULL, 1);
					//free(optionSelect);
					cpads_reco(); ads_retvoid();
					//set_var_int("CMDECHO", 1);
					//set_var_int("PICKBOX", 1);
					return;
                }
                else if (_tcscmp(_tcsupr(optionSelect), _T("U")) == 0)  
                {
                    if (ads_command(RTSTR, _T("undo"), RTSTR, _T("1"), RTNONE) == RTNORM)  
                    {
                        TMP = PREV = UNDO_HEAD;
                        while (TRUE)
                        {
                            if (TMP->next == NULL && TMP == UNDO_HEAD)
                            {
                                Cpoint(WALL_NextPoint_1, UNDO_HEAD->UndoPt);
                                break;
                            }
                            TMP = TMP->next;
                            if (TMP->next == NULL)
                            {
                                Cpoint(WALL_NextPoint_1, PREV->UndoPt);
                                Cpoint(WALL_CapEnd_2, PREV->UndoPt);
                                Cpoint(WALL_CloseEnd_2, PREV->UndoPt);
                                PREV->next = NULL;
                                break;
                            }
                            else
                            {
                                Cpoint(WALL_CapEnd_1, PREV->UndoPt);
                                Cpoint(WALL_CloseEnd_1, PREV->UndoPt);
                                PREV = TMP;
                            }
                        } // while loop
                        TMP1 = PREV1 = UNDO_GRP_HEAD;
                        while (TRUE)
                        {
                            if (TMP1->next == NULL && TMP1 == UNDO_GRP_HEAD)
                                break;
                            TMP1 = TMP1->next;
                            if (TMP1->next == NULL)
                            {
                                GRP_2 = PREV1->GROUP;
                                PREV1->next = NULL;
                                break;
                            } // if loop
                            else
                                PREV1 = TMP1;
                        } // while loop
                        TMP2 = PREV2 = UNDO_INT_HEAD;
                        while (TRUE)
                        {
                            if (TMP2->next == NULL && TMP2 == UNDO_INT_HEAD)
                                break;
                            TMP2 = TMP2->next;
                            if (TMP2->next == NULL)
                            {
                                Cpoint(INT1_FINOUT_pt, PREV2->Undo_FINOUT_A);
                                Cpoint(INT1_OUTSIDE_1_pt, PREV2->Undo_OUTSIDE_1_A);
                                Cpoint(INT1_OUTSIDE_2_pt, PREV2->Undo_OUTSIDE_2_A);
                                Cpoint(INT1_OUTSIDE_3_pt, PREV2->Undo_OUTSIDE_3_A);
                                Cpoint(INT1_INSIDE_3_pt, PREV2->Undo_INSIDE_3_A);
                                Cpoint(INT1_INSIDE_2_pt, PREV2->Undo_INSIDE_2_A);
                                Cpoint(INT1_INSIDE_1_pt, PREV2->Undo_INSIDE_1_A);
                                Cpoint(INT1_FININ_pt, PREV2->Undo_FININ_A);
                                Cpoint(INT2_FINOUT_pt, PREV2->Undo_FINOUT_B);
                                Cpoint(INT2_OUTSIDE_1_pt, PREV2->Undo_OUTSIDE_1_B);
                                Cpoint(INT2_OUTSIDE_2_pt, PREV2->Undo_OUTSIDE_2_B);
                                Cpoint(INT2_OUTSIDE_3_pt, PREV2->Undo_OUTSIDE_3_B);
                                Cpoint(INT2_INSIDE_3_pt, PREV2->Undo_INSIDE_3_B);
                                Cpoint(INT2_INSIDE_2_pt, PREV2->Undo_INSIDE_2_B);
                                Cpoint(INT2_INSIDE_1_pt, PREV2->Undo_INSIDE_1_B);
                                Cpoint(INT2_FININ_pt, PREV2->Undo_FININ_B);
                                PREV2->next = NULL;
                                break;
                            }
                            else
                                PREV2 = TMP2;
                        } // while loop
                    } // if loop
                } //else if loop
            }
            else
            {
				if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  
                ads_initget(RSG_NONULL, NULL);
				//free(optionSelect);
				cpads_reco(); ads_retvoid();
				//set_var_int("CMDECHO", 1);
				//set_var_int("PICKBOX", 1);
				return;
            }
            OsModeSet(33);
            ads_initget(RSG_OTHER, _T("CL CA U"));  
        } // while loop
		ads_initget(RSG_NONULL, NULL);

		GRP_1 = GRP_2;
        GRP_2 = NULL;
        OsModeSet(0);
        WallAngleProcess(WALL_NextPoint_1, WALL_NextPoint_2);
        WallPointProcess(WALL_NextPoint_1, INTERS_3);
        WallPointProcess(WALL_NextPoint_2, INTERS_4);
        UndoPointStore(WALL_NextPoint_2);
        ads_command(RTSTR, _T("undo"), RTSTR, _T("group"), RTNONE);  
        WallLineDrawing(DRAW_TYPE_2);
        ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);  
        UndoSelectGroupStore(GRP_2);
        WallIntersProcess();

        if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
		   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
		   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
		   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
		{	;	}
		else
		{
			switch(UserWallMethod)
			{
				case 1 : WallEntityModify(GRP_1, EP);
						 WallEntityModify(GRP_2, SP);
						 break;
				case 2 : WUD_WallEntityModify1(GRP_1, EP);
						 WUD_WallEntityModify1(GRP_2, SP);
						 break;
				case 3 : WUD_WallEntityModify2(GRP_1, EP);
						 WUD_WallEntityModify2(GRP_2, SP);
						 break;
				case 4 : WUD_WallEntityModify3(GRP_1, EP);
						 WUD_WallEntityModify3(GRP_2, SP);
			} // switch loop
		}

		ads_redraw(NULL, 1);
        
		// KYS CAD Laboratory New Source
		if(_tcscmp(AutoBreakOX,_T("1"))==0)  
			AutoBreakRoutine(GRP_2,WALL_NextPoint_1,WALL_NextPoint_2);

    } // while loop
	cpads_reco();
	ads_retvoid();
}
*/

//blocked by iknow
/*
// WCL
void WCL(void)
{
    int i, retCode, count = 0;
    char option[2] ="";
    ads_name ENT_NAME, GRP;
    ads_point ENT_PT, INT, TmpPt, LinePt;
    struct resbuf *HEAD_SP1 = NULL, *HEAD_EP1 = NULL,
                  *NEXT_SP1 = NULL, *NEXT_EP1 = NULL,
                  *NEXT_SP2 = NULL, *NEXT_EP2 = NULL,
                  *CEN_HEAD = NULL, *CEN_NEXT1 = NULL, *CEN_NEXT2 = NULL;
	struct resbuf *etype, *etype1, *etype2; 
    int i_sopt=0, i_dopt=0;

	ads_printf("\n WCL - Wall Center Line Select Draw...");

    if (WALL != 1) {
		CADP_LOCK();
		cpads_init();
	    }

	WallDrawMethod = 1001;

    CmdEchoOnOff(OFF);
    BlipModeOnOff(OFF);
	for(i=0;i<8;i++) {
		ads_name_clear(h_name[i]);
	    }
	
	StandardWallType = USER_WallType;

    WALL_INT_HEAD = NULL;
    SP_EP_HEAD = NULL;
    GRP_HEAD = GRP_1 = GRP_2 = NULL;
    WALL_InitWallSetting();
	
	if(WALL != 1) {
		if (WFD_RunStatus != TRUE) {
			WallStatus = 1; WFD();
			if(WALL_STATUS == 0)	{	WFD_RunStatus = 0;	cpads_reco(); ads_retvoid(); return;	}
		    }
*/
	    /*	------------------
		while (TRUE) {
			_MSGTable(962);
			retCode = ads_getstring(0, MsgBUF, option);
			if (retCode == RTCAN) {
				cpads_reco(); ads_retvoid(); return;
			    }
			if (strcmp(strupr(option), "D") == 0) WSET();
			else if (strcmp(strupr(option), "S") == 0) {
				WallStatus = 1; WFD();
			    }
			else break;
		    }
        -------------------- */
/*
	    }

	ads_ssadd(NULL, NULL, GRP);
	ads_initget(RSG_OTHER,"D S ");
//	_MSGTable(962); ads_printf("%s\n", MsgBUF);
	ads_printf("Press [D]Setting DCL, [S]Standard Wall ....");
	CString cenlayer;
	cenlayer.Format("%s", Check_Layer("C01"));

	while(1) {
	    ads_name_clear(ENT_NAME);
//		_MSGTable(963);
//		if((retCode = ads_entsel(MsgBUF, ENT_NAME, ENT_PT)) != RTNORM)//"\n>> Select Center Line : "
		if((retCode = ads_entsel("\n>> Select Center Line : ", ENT_NAME, ENT_PT)) != RTNORM)

		{
			if (retCode == RTCAN) {
			    unhighGRP(GRP);	cpads_reco(); ads_retvoid(); return;
			    }
		    else if (retCode == RTKWORD && ads_getinput(option) == RTNORM) {
				if (strcmp(strupr(option), "D") == 0){
				    WSET();
                    if (i_dopt==0)  ads_initget(RSG_OTHER,"D S ");
	                i_dopt==1;
	                }
				else if (strcmp(strupr(option), "S") == 0) {
					WallStatus = 1; WFD();
	                if (i_sopt==0) ads_initget(RSG_OTHER,"D S ");
	                i_sopt==1;
				    }
				else if (strcmp(option , "") == 0) {
			        cpads_reco(); ads_retvoid(); return;
			        }
			    }
            else {
//			    _MSGTable(964);
//			    ads_alert(MsgBUF); //"\n No center line entity selected."
			    ads_alert("\n No center line entity selected.");
			    }
		    }
        else {  // check Layer & entity type
		    etype=ads_entget(ENT_NAME);
		    etype1= assoc(etype,0);
		    etype2= assoc(etype,8);
		    if(strcmp(etype1->resval.rstring,"LINE") != 0) {
			    sprintf(MsgBUF, "\'%s\' be selected.", etype1->resval.rstring);
			    ads_alert(MsgBUF);
			    continue;
		        }
		    if(cenlayer.CompareNoCase(etype2->resval.rstring) != 0) {
			    ads_alert(_T("Please select 'Center' layer line."));  
			    continue;
		        }
			ads_ssadd(ENT_NAME, GRP, GRP);
            ads_redraw(ENT_NAME, 3);
			break;
			}
	}


    CEN_HEAD = ads_entget(ENT_NAME);
    WCL_EntHead = CEN_NEXT1 = CEN_HEAD;
    HEAD_SP1 = assoc(CEN_HEAD, 10);
    HEAD_EP1 = assoc(CEN_HEAD, 11);
    ads_polar(ENT_PT, ads_angle(HEAD_SP1->resval.rpoint, HEAD_EP1->resval.rpoint) + DTR(90), 1000, TmpPt);
    ads_inters(HEAD_SP1->resval.rpoint, HEAD_EP1->resval.rpoint, ENT_PT, TmpPt, 0, LinePt);
    StartEndPtStore(HEAD_SP1->resval.rpoint, HEAD_EP1->resval.rpoint, LinePt);
    while (TRUE)
    {
        NEXT_SP1 = assoc(CEN_NEXT1, 10);
        NEXT_EP1 = assoc(CEN_NEXT1, 11);
        ads_name_clear(ENT_NAME);
        
//		_MSGTable(965);
//    	retCode = ads_entsel(MsgBUF, ENT_NAME, ENT_PT);//"\n>> Select Next Center Line : "
    	retCode = ads_entsel(_T("\n>> Select Next Center Line : "), ENT_NAME, ENT_PT);  
        if (retCode == RTCAN)  
		{
            unhighGRP(GRP);  cpads_reco(); ads_retvoid(); return;
        }
		else if (retCode == RTERROR)  
		{
            if (ENT_NAME[0] == 0 && ENT_NAME[1] == 0)  // RTNONE
			{
				if(count == 0)  // 
				{
					WallAngleProcess(NEXT_SP1->resval.rpoint, NEXT_EP1->resval.rpoint);
					WallPointProcess(NEXT_SP1->resval.rpoint, INTERS_1);
					WallPointProcess(NEXT_EP1->resval.rpoint, INTERS_2);
					WallLineDrawing(DRAW_TYPE_1);
					// Hatch process draw
					if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  
                    unhighGRP(GRP);
					cpads_reco();
					ads_retvoid();
					return;
				}
				break;
			}	  
            unhighGRP(GRP);  cpads_reco(); ads_retvoid(); return;
        }
        else if (retCode == RTNORM)
		{		
			count++;

			// check Layer & entity type
			etype=ads_entget(ENT_NAME);
			etype1= assoc(etype,0);
			etype2= assoc(etype,8);
			if(_tcscmp(etype1->resval.rstring,_T("LINE")) != 0)  
			{
				_stprintf(MsgBUF, _T("\'%s\' be selected."), etype1->resval.rstring);  
				ads_alert(MsgBUF);
				cpads_reco();
				continue;
			}
			if(cenlayer.CompareNoCase(etype2->resval.rstring) != 0)
			{
				ads_alert(_T("Please select 'Center' layer line."));  
				cpads_reco();
				continue;
			}

			ads_ssadd(ENT_NAME, GRP, GRP);
			ads_redraw(ENT_NAME, 3);

			WCL_EntLast = CEN_NEXT2 = ads_entget(ENT_NAME);
			NEXT_SP2 = assoc(CEN_NEXT2, 10);
			NEXT_EP2 = assoc(CEN_NEXT2, 11);
			ads_polar(ENT_PT, ads_angle(NEXT_SP2->resval.rpoint, NEXT_EP2->resval.rpoint) + DTR(90), 1000, TmpPt);
			ads_inters(NEXT_SP2->resval.rpoint, NEXT_EP2->resval.rpoint, ENT_PT, TmpPt, 0, LinePt);
			StartEndPtStore(NEXT_SP2->resval.rpoint, NEXT_EP2->resval.rpoint, LinePt);
			ads_inters(NEXT_SP1->resval.rpoint, NEXT_EP1->resval.rpoint,
					   NEXT_SP2->resval.rpoint, NEXT_EP2->resval.rpoint, 0, INT);

			CenterIntersStore(INT);
			CEN_NEXT1 = CEN_NEXT2;
		}
    }
    ads_inters(NEXT_SP2->resval.rpoint, NEXT_EP2->resval.rpoint,
               HEAD_SP1->resval.rpoint, HEAD_EP1->resval.rpoint, 0, INT);
    
	CenterIntersStore(INT);
	
    unhighGRP(GRP);
    WCL_PointDraw();
    
	ads_relrb(CEN_HEAD); ads_relrb(CEN_NEXT2); cpads_reco(); ads_retvoid();
}

// WPL

void WPL(void)
{
    int i, retCode, flag = TRUE;
    TCHAR option[2]=_T("");  
    ads_name ENT_NAME;
    ads_point ENT_PT, Zero;
    struct resbuf *EntityGroup = NULL, *EntityName = NULL, *EntityCloseChk = NULL;

	ads_printf(_T("\n WPL - Wall Poly Line Draw..."));  
    
	if (WALL != 1) {
		CADP_LOCK();
		cpads_init();
	    }
	WallDrawMethod = 1002;

	for(i=0;i<8;i++) {
		ads_name_clear(h_name[i]);
	    }
    CmdEchoOnOff(OFF);
    
	StandardWallType = USER_WallType;
	WALL_InitWallSetting();
    
	if(WALL != 1) {
		if (WFD_RunStatus != TRUE) {
			WallStatus = 1; WFD();
			if(WALL_STATUS == 0)	{	WFD_RunStatus = 0;	cpads_reco(); return;	}
		    }
     	}

    while (flag) {
        Zero[0] = 0.0; Zero[1] = 0.0; Zero[2] = 0.0;
        GRP_HEAD = GRP_1 = GRP_2 = NULL;
	    ads_initget(0, _T("D S "));  

//	    _MSGTable(962); ads_printf("%s\n", MsgBUF);
	    ads_printf(_T("Press [D]Setting DCL, [S]Standard Wall ...."));  
*/
	    /*-------------------------------
		while (TRUE)
		{
			_MSGTable(962);
			// retCode = ads_getstring(0, MsgBUF, option);
			retCode = ads_getkword(MsgBUF, option);     //---- BY HAN

			if (retCode == RTCAN) {
				cpads_reco(); 
				ads_retvoid(); 
				return;
			    }
	        else if(retCode == RTNONE || retCode == RTERROR){
	            break;
                }
			if (retCode == RTNORM) {
				if (strcmp(strupr(option), "D") == 0)	{ WSET();	break;}
				else if (strcmp(strupr(option), "S") == 0) {
					WallStatus = 1; WFD();	break;
				    }
				else if (strcmpi(option , "") == 0) break;
			} // if loop
		}
        --------------------------------*/
/*
        ads_name_clear(ENT_NAME);
        EntityGroup = EntityName = EntityCloseChk = NULL;
        Cpoint(WALL_CapEnd_1, Zero); Cpoint(WALL_CapEnd_2, Zero);
        Cpoint(WALL_CapEnd_3, Zero); Cpoint(WALL_CapEnd_4, Zero);
//		_MSGTable(966);
//		if ((retCode = ads_entsel(MsgBUF, ENT_NAME, ENT_PT))!= RTNORM) {  //"\n>> Select polyline : "
		if ((retCode = ads_entsel("\n>> Select polyline : ", ENT_NAME, ENT_PT))!= RTNORM) {
            if (retCode == RTCAN) {
		        cpads_reco(); ads_retvoid(); break;
                }
	        else if (retCode == RTKWORD && ads_getinput(option) == RTNORM) {
		    	if (strcmp(strupr(option), "D") == 0){
		    	    WSET();
                    ads_initget(RSG_OTHER,"D S ");
	                }
			    else if (strcmp(strupr(option), "S") == 0) {
				    WallStatus = 1; WFD();
	                ads_initget(RSG_OTHER,"D S ");
			        }
			    else if (strcmp(option , "") == 0) {
		            cpads_reco(); ads_retvoid(); return;
		            }
		        }
            else {   // if (retCode == RTNONE || retCode == RTERROR) {
                flag = FALSE;
                // ads_alert("\n>> Nothing selected polyline...");
			    break;
                }
            }
		else {   // if (retCode == RTNORM){
            //-- EntityGroup = ads_entget(ENT_NAME);
            //-- EntityName = assoc(EntityGroup, 0);
            //-- if (strcmp(EntityName->resval.rstring, "LWPOLYLINE") == 0) {

                /* EntityCloseChk = assoc(EntityGroup, 70);
				//ads_printf("\n EntityCloseChk->resval.rint %d", EntityCloseChk->resval.rint);
                switch(EntityCloseChk->resval.rint)
                {
                    case 0 : WPL_OpenProcess(ENT_NAME);
                             break;
                    case 1 : WPL_CloseProcess(ENT_NAME);
                             break;
                } // switch loop    */ 
/*

            int chk = PolyList(ENT_NAME);   //----  make resbufList 
            if (chk>=0){
               if (chk==0)      WALL=2;  // not Close Polyline
               else if(chk==1)  WALL=3;  // Close Polyline
               WPD();
               WALL=0; 
               ads_relrb(resbufList);
               }
            else {
               ads_alert("\n>> Nothing selected polyline...");
               }
            }
    } // while loop
    cpads_reco();
    ads_retvoid();
}
*/


// blocked by iknow
/*
// WBD
void WBD(void)
{
    int i, retCode;
    char option[2] = "\0";
    ads_point FPT, SPT, NPT1, NPT2;

	ads_printf("\n WBD - Wall Box Draw...");
    if(WALL != 1)
	{
		CADP_LOCK();
		cpads_init();
	}

	WallDrawMethod = 1003;

    CmdEchoOnOff(OFF);
    OsModeSet(33);

	for(i=0;i<8;i++)
	{
		ads_name_clear(h_name[i]);
	}

    StandardWallType = USER_WallType;	
	GRP_HEAD = GRP_1 = GRP_2 = NULL;
    
	WALL_InitWallSetting();
	if(WALL != 1)
	{
		if (WFD_RunStatus != TRUE)
		{
			WallStatus = 1; WFD();
			if(WALL_STATUS == 0)	{	WFD_RunStatus = 0;	cpads_reco();	return;	}
		}
		
//		_MSGTable(962);
//		ads_printf(MsgBUF);
		ads_printf("Press [D]Setting DCL, [S]Standard Wall ....");
	
		ads_initget(RSG_OTHER, "D S");	  
//		_MSGTable(422);
//		while ((retCode = ads_getpoint(NULL, MsgBUF, FPT)) != RTNORM)//"\n>> First Corner [1.P] : "
		while ((retCode = ads_getpoint(NULL, "\n>> First Corner [1.P] : ", FPT)) != RTNORM)
		{
			if (retCode == RTCAN)
			{
				WALL = 0; cpads_reco(); ads_retvoid();   return;
			}
			else if (retCode == RTKWORD && ads_getinput(option) == RTNORM)
			{
				if (_tcscmp(_tcsupr(option), _T("D")) == 0) WSET();  
				else if (_tcscmp(_tcsupr(option), _T("S")) == 0)  
				{
					WallStatus = 1; WFD();
				}
				else if (_tcscmp(option , _T("")) == 0) break;  
			}
			else
			{
				cpads_reco(); ads_retvoid(); return;
			}
			ads_initget(RSG_OTHER, _T("D S"));  
		}
		ads_initget(RSG_NONULL, NULL);
	}
	if(WALL == 1)
	{
//		_MSGTable(422);	
//		while ((retCode = ads_getpoint(NULL, MsgBUF, FPT)) != RTNORM) //"\n>> First Corner [1.P] : "
		while ((retCode = ads_getpoint(NULL, _T("\n>> First Corner [1.P] : "), FPT)) != RTNORM)  
		{
			OsModeSet(0); cpads_reco(); ads_retvoid(); return;
		}
    }

//  _MSGTable(670);
//	retCode = ads_getcorner(FPT, MsgBUF, SPT); //"\n>> Second Corner [2.P] : "
	retCode = ads_getcorner(FPT, _T("\n>> Second Corner [2.P] : "), SPT);  
    if (retCode == RTCAN || retCode == RTERROR)
    {
        OsModeSet(0); cpads_reco(); ads_retvoid(); return;
    }
    
    NPT1[0] = SPT[0]; NPT1[1] = FPT[1];	 NPT1[2] = 0.0;
	NPT2[0] = FPT[0]; NPT2[1] = SPT[1];	 NPT2[2] = 0.0;
	
	
	OsModeSet(0);
    WALL_IntersClear();
    WallAngleProcess(FPT, NPT1);
    WallPointProcess(FPT, INTERS_1);
    WallPointProcess(NPT1, INTERS_2);
    WallLineDrawing(DRAW_TYPE_1);

    GRP_1 = GRP_HEAD;
    WallAngleProcess(NPT1,SPT);
    WallPointProcess(NPT1, INTERS_3);
    WallPointProcess(SPT, INTERS_4);
    WallLineDrawing(DRAW_TYPE_2);
    WallIntersProcess();

    if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		switch(UserWallMethod)
		{
			case 1 : WallEntityModify(GRP_1, EP);
					 WallEntityModify(GRP_2, SP);
					 break;
			case 2 : WUD_WallEntityModify1(GRP_1, EP);
					 WUD_WallEntityModify1(GRP_2, SP);
					 break;
			case 3 : WUD_WallEntityModify2(GRP_1, EP);
					 WUD_WallEntityModify2(GRP_2, SP);
					 break;
			case 4 : WUD_WallEntityModify3(GRP_1, EP);
					 WUD_WallEntityModify3(GRP_2, SP);
					 break;
		}
	}
	ads_redraw(NULL, 1);
   
	WALL_IntersClear();
    WallAngleProcess(NPT1, SPT);
    WallPointProcess(SPT, INTERS_1);
    WallPointProcess(NPT1, INTERS_2);
    GRP_1 = GRP_2;
    GRP_2 = NULL;

	WallAngleProcess(SPT, NPT2);
    WallPointProcess(SPT, INTERS_3);
    WallPointProcess(NPT2, INTERS_4);

	WallLineDrawing(DRAW_TYPE_2);
    WallIntersProcess();

	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		switch(UserWallMethod)
		{
			case 1 : WallEntityModify(GRP_1, EP);
					 WallEntityModify(GRP_2, SP);
					 break;
			case 2 : WUD_WallEntityModify1(GRP_1, EP);
					 WUD_WallEntityModify1(GRP_2, SP);
					 break;
			case 3 : WUD_WallEntityModify2(GRP_1, EP);
					 WUD_WallEntityModify2(GRP_2, SP);
					 break;
			case 4 : WUD_WallEntityModify3(GRP_1, EP);
					 WUD_WallEntityModify3(GRP_2, SP);
					 break;
		}
	}
	ads_redraw(NULL, 1);

    Cpoint(WALL_CloseEnd_1, SPT); Cpoint(WALL_CloseEnd_2, NPT2);
    Cpoint(WALL_StartPoint, FPT); Cpoint(WALL_ClosePoint, NPT1);
    
    switch(UserWallMethod)
    {
        case 1 :
             //WALL_CloseProcess();
             WUD_CloseProcess();
            // Hatch Draw Process
             PickBoxSet(0);
				
			 if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(1);	}  
			 ads_redraw(NULL, 1);
             break;
        case 2 : case 3 : case 4 :
             WUD_CloseProcess();
			 PickBoxSet(0);
			 if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(1);	}  
			 break;
    }
    cpads_reco();
    ads_retvoid();
}
*/


// WLD

//blocked by iknow
/*
void WLD(void)
{
    int i, retCode;
    char option[2] = "";
    ads_point First, Second, NPT;

 	ads_printf("\n WLD - Wall Two Point Draw...");
   if(WALL != 1)
	{
		CADP_LOCK();
		cpads_init();
	}

	WallDrawMethod = 1004;
	for(i=0;i<8;i++)
	{
		ads_name_clear(h_name[i]);
	}

    StandardWallType = USER_WallType;
	GRP_HEAD = GRP_1 = GRP_2 = NULL;
    
	CmdEchoOnOff(OFF);
    OsModeSet(33);
    WALL_InitWallSetting();

	if(WALL != 1)
	{
		if (WFD_RunStatus != TRUE)
		{
			WallStatus = 1; WFD();
			if(WALL_STATUS == 0)	{	WFD_RunStatus = 0;	cpads_reco();	return;	}
		}
		
//		_MSGTable(962);
//		ads_printf(MsgBUF);
		ads_printf("Press [D]Setting DCL, [S]Standard Wall ....");
	
		ads_initget(RSG_OTHER, "D S");	  
//		_MSGTable(422);
//		while ((retCode = ads_getpoint(NULL, MsgBUF, First)) != RTNORM)//"\n>> First Corner [1.P] : "
		while ((retCode = ads_getpoint(NULL, "\n>> First Corner [1.P] : ", First)) != RTNORM)
		{
			if (retCode == RTCAN)
			{
				cpads_reco(); ads_retvoid();  WALL = 0; return;
			}
			else if (retCode == RTKWORD && ads_getinput(option) == RTNORM)
			{
				if (strcmp(strupr(option), "D") == 0) WSET();
				else if (_tcscmp(_tcsupr(option), _T("S")) == 0)  
				{
					WallStatus = 1; WFD();
				}
				else if (_tcscmp(option , _T("")) == 0) break;  
			}
			else
			{
				cpads_reco(); ads_retvoid(); return;
			}
			ads_initget(RSG_OTHER, _T("D S"));  
		}
		ads_initget(RSG_NONULL, NULL);
	}
	if(WALL == 1)
	{
//		_MSGTable(422);
//		while ((retCode = ads_getpoint(NULL, MsgBUF, First)) != RTNORM)//"\n>> First Corner [1.P] : "
		while ((retCode = ads_getpoint(NULL, _T("\n>> First Corner [1.P] : "), First)) != RTNORM)  
		{
			OsModeSet(0); cpads_reco(); ads_retvoid(); return;
		}
    }

//  _MSGTable(670);
//	retCode = ads_getcorner(First, MsgBUF, Second);//"\n>> Second Corner [2.P] : "
	retCode = ads_getcorner(First, _T("\n>> Second Corner [2.P] : "), Second);  
    if (retCode == RTCAN)
    {
        OsModeSet(0); cpads_reco(); ads_retvoid(); return;
    }
    NPT[0] = First[0]; NPT[1] = Second[1];
    OsModeSet(0);
    WALL_IntersClear();
    WallAngleProcess(First, NPT);
    WallPointProcess(First, INTERS_1);
    WallPointProcess(NPT, INTERS_2);
    WallLineDrawing(DRAW_TYPE_1);

    GRP_1 = GRP_HEAD;
    WallAngleProcess(NPT,Second);
    WallPointProcess(NPT, INTERS_3);
    WallPointProcess(Second, INTERS_4);
    WallLineDrawing(DRAW_TYPE_2);
    WallIntersProcess();

	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		switch(UserWallMethod)
		{
			case 1 : WallEntityModify(GRP_1, EP);
					 WallEntityModify(GRP_2, SP);
					 break;
			case 2 : WUD_WallEntityModify1(GRP_1, EP);
					 WUD_WallEntityModify1(GRP_2, SP);
					 break;
			case 3 : WUD_WallEntityModify2(GRP_1, EP);
					 WUD_WallEntityModify2(GRP_2, SP);
					 break;
			case 4 : WUD_WallEntityModify3(GRP_1, EP);
					 WUD_WallEntityModify3(GRP_2, SP);
					 break;
		}
	}
	ads_redraw(NULL, 1);

	PickBoxSet(0);
	if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  

    OsModeSet(0);
    cpads_reco();
    ads_retvoid();
}
*/

//blocked by iknow
/*
// WOD
void WOD(void)
{
    int retCode;
    long i=0, EntLength=0;
    char option[2] = "";
    ads_name GRP, NAME;
	ads_point pt;
    struct resbuf *SelGRP = NULL, *EntName = NULL, *SPt = NULL, *EPt = NULL;
    int i_sopt=0, i_dopt=0;
	CString cenlayer;

	cenlayer.Format("%s", Check_Layer("C01"));

	ads_printf("\n WOD - Wall Center Line Offset Draw...");
    if(WALL != 1) {
		CADP_LOCK();
		cpads_init();
	    }

	WallDrawMethod = 1005;

	for(i=0;i<8;i++){
		ads_name_clear(h_name[i]);
	    }

    StandardWallType = USER_WallType;
	GRP_HEAD = GRP_1 = GRP_2 = NULL;
    
	CmdEchoOnOff(OFF);
    WALL_InitWallSetting();

    if(WALL != 1) {
		if (WFD_RunStatus != TRUE) {
			WallStatus = 1; WFD();
			if(WALL_STATUS == 0)	{	WFD_RunStatus = 0;	cpads_reco();	return;	}
		    }
			*/
		    /*
		while (TRUE) {
			_MSGTable(962);
			retCode = ads_getstring(0, MsgBUF, option);
			if (retCode == RTCAN)
			{
				cpads_reco(); ads_retvoid(); return;
			}
			if (strcmp(strupr(option), "D") == 0) WSET();
			else if (strcmp(strupr(option), "S") == 0) {
				WallStatus = 1; WFD();
			    }
			else if (strcmp(option , "") == 0) break;
		    }
		    */
/*
	   }
	
	ads_ssadd(NULL, NULL, GRP);
	ads_initget(RSG_OTHER,"D S ");
//	_MSGTable(962); ads_printf("%s\n", MsgBUF);
	ads_printf("Press [D]Setting DCL, [S]Standard Wall ....");

	while(1)
	{
	    ads_name_clear(NAME);
//		_MSGTable(963);
//		retCode = ads_entsel(MsgBUF, NAME, pt);    //"\n>> Select Center Line : "
		retCode = ads_entsel("\n>> Select Center Line : ", NAME, pt);    
        if (retCode!=RTNORM){
		   if (retCode == RTCAN) {
              unhighGRP(GRP); cpads_reco(); ads_retvoid();	return;
              }
		   else if (retCode == RTKWORD && ads_getinput(option) == RTNORM) {
				if (strcmp(strupr(option), "D") == 0){
				    WSET();
                    if (i_dopt==0)  ads_initget(RSG_OTHER,"D S ");
	                i_dopt==1;
	                }
				else if (strcmp(strupr(option), "S") == 0) {
					WallStatus = 1; WFD();
	                if (i_sopt==0) ads_initget(RSG_OTHER,"D S ");
	                i_sopt==1;
				    }
				else if (strcmp(option , "") == 0) break;
			    }
		   else if (retCode == RTERROR)  {
				if (NAME[0] == 0 && NAME[1] == 0) {
					// _MSGTable(964);
					// ads_alert(MsgBUF); //"\n No center line entity selected."
					// continue;
					break;
				    }
                unhighGRP(GRP); cpads_reco(); ads_retvoid();	return;
			    }
		   }
        else {   // check Layer & entity type
		    SelGRP=ads_entget(NAME);
		    EntName= assoc(SelGRP,0);
		    if(strcmp(EntName->resval.rstring,"LINE") != 0) {
			    sprintf(MsgBUF, "\'%s\' be selected.", EntName->resval.rstring);
			    ads_alert(MsgBUF);
			    continue;
		        }
		    EntName= assoc(SelGRP,8);
		    if(cenlayer.CompareNoCase(EntName->resval.rstring) != 0) {
			    ads_alert(_T("Please select 'Center' layer line."));  
			    continue;
		        }
			ads_ssadd(NAME, GRP, GRP);
			ads_redraw(NAME, 3);
	        }
	}

    ads_sslength(GRP, &EntLength);
    for(i = 0;i < EntLength;i++)
    {
        ads_name_clear(NAME);
        ads_ssname(GRP, i, NAME);
        ads_redraw(NAME, 4);
        SelGRP = ads_entget(NAME);

        SPt = assoc(SelGRP, 10); EPt = assoc(SelGRP, 11);
        WALL_IntersClear();
        WallAngleProcess(SPt->resval.rpoint, EPt->resval.rpoint);
        WallPointProcess(SPt->resval.rpoint, INTERS_1);
        WallPointProcess(EPt->resval.rpoint, INTERS_2);
        WallLineDrawing(DRAW_TYPE_1);
		if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  
    }
    cpads_reco();
    ads_ssfree(GRP);
    unhighGRP(GRP);
    ads_retvoid();
}
*/


//blocked by iknow
/*
// WCD

void WCD(void)
{
    int i, flag = TRUE, retCode;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    char option[2] = "", YesNo[2] = "N", Color[4] = "";
    char Layer1[20] = "", Layer2[20] = "";
    long COL_Length=0, FIN_Length=0;
    ads_point Start, Next;    
    struct resbuf *PointList = NULL, RegenMode, OldColor, CurrColor;
    struct resbuf *ENT = NULL, *Entity = NULL;

 	ads_printf("\n WCD - Column Wall Draw...");
	if(WALL != 1)
	{
		CADP_LOCK();
		cpads_init();
	}

	WallDrawMethod = 1006;

	for(i=0;i<8;i++)
	{
		ads_name_clear(h_name[i]);
	}
    ads_getvar("REGENMODE", &RegenMode);
    ads_getvar("CECOLOR", &OldColor);

    StandardWallType = USER_WallType;
	
	CurrColor.restype = RTSTR;
    strcpy(Color, "256");
    CurrColor.resval.rstring = Color;
    ads_setvar("CECOLOR", &CurrColor);

    ads_command(RTSTR, "regenmode", RTSTR, "0", RTNONE);
	
	ads_command(RTSTR, "-layer", RTSTR, "s", RTSTR, "0", RTSTR, "", RTNONE);
    CmdEchoOnOff(OFF);
    WALL_InitWallSetting();
    OsModeSet(33);
    LayerOFF("HAT");
    LayerOFF("TIT");

	if(WALL != 1)
	{
		if (WFD_RunStatus != TRUE)
		{
			WallStatus = 1; WFD();
			if(WALL_STATUS == 0)
			{
				WFD_RunStatus = 0;	
				ads_setvar(_T("CECOLOR"), &OldColor); LayerON(_T("HAT")); LayerOFF(_T("TIT"));   
				OsModeSet(0); cpads_reco(); ads_retvoid();return;
			}
		}
		
//		_MSGTable(962); ads_printf("%s\n", MsgBUF);
		ads_printf(_T("Press [D]Setting DCL, [S]Standard Wall ....")); 
	
		ads_initget(RSG_OTHER, _T("D S"));	   
//		_MSGTable(782);
//		while ((retCode = ads_getpoint(NULL, MsgBUF, Start)) != RTNORM)//"\n>> Start Point <*INT*> : "
		while ((retCode = ads_getpoint(NULL, _T("\n>> Start Point <*INT*> : "), Start)) != RTNORM) 
		{
			if (retCode == RTCAN)
			{
				ads_setvar(_T("CECOLOR"), &OldColor); LayerON(_T("HAT")); LayerOFF(_T("TIT"));  
				OsModeSet(0); cpads_reco(); ads_retvoid();	return;
			}
			else if (retCode == RTKWORD && ads_getinput(option) == RTNORM)
			{
				if (_tcscmp(_tcsupr(option), _T("D")) == 0) WSET(); 
				else if (_tcscmp(_tcsupr(option), _T("S")) == 0) 
				{
					WallStatus = 1; WFD();
				}
				else if (_tcscmp(option , _T("")) == 0) break; 
			}
			else
			{
				ads_setvar(_T("CECOLOR"), &OldColor); LayerON(_T("HAT")); LayerOFF(_T("TIT"));  
				OsModeSet(0); cpads_reco(); ads_retvoid();	return;
			}
			ads_initget(RSG_OTHER, _T("D S")); 
		}
		ads_initget(RSG_NONULL, NULL);
	}
	for(i = 2;i < 6;i++)
    {
        switch(i)
        {
            case 2 : if (StandardWallDB[StandardWallType][2] != -1) OUT_2_Chk = TRUE;
                     break;
            case 3 : if (StandardWallDB[StandardWallType][3] != -1) OUT_3_Chk = TRUE;
                     break;
            case 4 : if (StandardWallDB[StandardWallType][4] != -1) IN_3_Chk = TRUE;
                     break;
            case 5 : if (StandardWallDB[StandardWallType][5] != -1) IN_2_Chk = TRUE;
                     break;
        }
    }
    if(WALL == 1)
	{
//		_MSGTable(782);	
//		while ((retCode = ads_getpoint(NULL, MsgBUF, Start)) != RTNORM) //"\n>> Start Point <*INT*> : "
		while ((retCode = ads_getpoint(NULL, _T("\n>> Start Point <*INT*> : "), Start)) != RTNORM)  
		{
			ads_setvar(_T("CECOLOR"), &OldColor); LayerON(_T("HAT")); LayerOFF(_T("TIT")); 
			OsModeSet(0); cpads_reco(); ads_retvoid();return;
		}
    }
    if (retCode == RTNORM)
    {
        while (TRUE)
        {
            OsModeSet(33);
//          _MSGTable(533);
//			retCode=ads_getpoint(Start, MsgBUF, Next); //"\n>> Next Point <*INT*> : "
			retCode=ads_getpoint(Start, _T("\n>> Next Point <*INT*> : "), Next);  
            if (retCode == RTCAN) {
                cpads_reco(); ads_retvoid();
                ads_setvar(_T("CECOLOR"), &OldColor); LayerON(_T("HAT")); LayerON(_T("TIT")); return; 
                }
            if (retCode == RTNORM) {
                while(flag) {
                    switch(StandardWallType) {
                        case USER_WallType :
                             if (OUT_2_Chk == FALSE && OUT_3_Chk == FALSE && IN_3_Chk == FALSE && IN_2_Chk == FALSE) {
                                 if (ads_getstring(0, _T("\n>> Column Break <No> ? [Y]es/[N]o : "), YesNo) == RTNORM) { 
                                     if (_tcscmp(_tcsupr(YesNo), _T("Y")) == 0 || _tcscmp(_tcsupr(YesNo), _T("N")) == 0) 
                                         flag = FALSE;
                                     }
                                 }
                             break;
                        case NONE_WallType_250_2 : case OUTSIDE_WallType_250_2 :
                        case INSIDE_WallType_250_2 : case BOTH_WallType_250_2 :
                        case NONE_WallType_200 : case OUTSIDE_WallType_200 :
                        case INSIDE_WallType_200 : case BOTH_WallType_200 :
                        case NONE_WallType_180 : case OUTSIDE_WallType_180 :
                        case INSIDE_WallType_180 : case BOTH_WallType_180 :
                        case NONE_WallType_150 : case OUTSIDE_WallType_150 :
                        case INSIDE_WallType_150 : case BOTH_WallType_150 :
                        case NONE_WallType_120 : case OUTSIDE_WallType_120 :
                        case INSIDE_WallType_120 : case BOTH_WallType_120 :
                        case NONE_WallType_100 : case OUTSIDE_WallType_100 :
                        case INSIDE_WallType_100 : case BOTH_WallType_100 :
                        case NONE_WallType_80 : case OUTSIDE_WallType_80 :
                        case INSIDE_WallType_80 : case BOTH_WallType_80 :
                             if (ads_getstring(0, _T("\n>> Column Break <No> ? [Y]es/[N]o : "), YesNo) == RTNORM) 
                             {
                                 if (_tcscmp(_tcsupr(YesNo), _T("Y")) == 0 || _tcscmp(_tcsupr(YesNo), _T("N")) == 0) 
                                     flag = FALSE;
                             }
                             break;
                    } // switch loop
                    flag = FALSE;
                } // while loop
                OsModeSet(0);

				// KYS CAD Laboratory New Source
				WallColumnDraw(Start,Next);
				
				// GUNCAD Old Source
*/
				/* 
                // COL Layer
                RB1.restype = 8;
                strcpy(Layer1, WallLineLayer);
                RB1.resval.rstring = Layer1;
                RB1.rbnext = NULL;
                PointList = ads_buildlist(RTPOINT, Start, RTPOINT, Next, RTNONE);
                if (ads_ssget("F", PointList, NULL, &RB1, COL_SelectGroup) != RTNORM)
                {
                    ads_setvar("REGENMODE", &RegenMode);
                    ads_relrb(PointList); cpads_reco();
                    ads_setvar("CECOLOR", &OldColor);
                    LayerON("HAT"); LayerON("TIT"); ads_retvoid(); return;
                }
                ads_sslength(COL_SelectGroup, &COL_Length);
                ads_relrb(PointList);

                // FIN Layer
                RB1.restype = 8;
                strcpy(Layer2, FinishLineLayer);
                RB1.resval.rstring = Layer2;
                RB1.rbnext = NULL;
                PointList = ads_buildlist(RTPOINT, Start, RTPOINT, Next, RTNONE);
                ads_ssget("F", PointList, NULL, &RB1, FIN_SelectGroup);
                ads_sslength(FIN_SelectGroup, &FIN_Length);
                ads_relrb(PointList);
                OsModeSet(0);

                // Line & Circle Compare Routine
                ads_name_clear(NAME);
                ads_ssname(COL_SelectGroup, 0L, NAME);
                ENT = ads_entget(NAME);
                Entity = assoc(ENT, 0);
                if (strcmp(Entity->resval.rstring, "LINE") == 0)
                {
                    WCD_IntStore1(Start, Next, COL_SelectGroup, COL_Length);
                    WCD_IntSort1(COL_Length);

                    if(FIN_Length > 0)
					{
						WCD_IntStore2(Start, Next, FIN_SelectGroup, FIN_Length);
						WCD_IntSort2(FIN_Length);
					}
					else
					{
						WCD_IntStore2(Start, Next, COL_SelectGroup, COL_Length);
						WCD_IntSort2(COL_Length);
					}
                    WCD_Draw1(COL_Length);
                    if(FIN_Length > 0)
	                    WCD_FINBreak(COL_Length, CASE1);
                    if (_tcscmp(_tcsupr(YesNo), _T("Y")) == 0) 
                    {
                        switch(StandardWallType)
                        {
                            case USER_WallType :
                                 if (OUT_2_Chk == FALSE && OUT_3_Chk == FALSE && IN_3_Chk == FALSE && IN_2_Chk == FALSE)
                                     WCD_COLBreak(COL_Length);
                                 break;
                            case NONE_WallType_250_2 : case OUTSIDE_WallType_250_2 :
                            case INSIDE_WallType_250_2 : case BOTH_WallType_250_2 :
                            case NONE_WallType_200 : case OUTSIDE_WallType_200 :
                            case INSIDE_WallType_200 : case BOTH_WallType_200 :
                            case NONE_WallType_180 : case OUTSIDE_WallType_180 :
                            case INSIDE_WallType_180 : case BOTH_WallType_180 :
                            case NONE_WallType_150 : case OUTSIDE_WallType_150 :
                            case INSIDE_WallType_150 : case BOTH_WallType_150 :
                            case NONE_WallType_120 : case OUTSIDE_WallType_120 :
                            case INSIDE_WallType_120 : case BOTH_WallType_120 :
                            case NONE_WallType_100 : case OUTSIDE_WallType_100 :
                            case INSIDE_WallType_100 : case BOTH_WallType_100 :
                            case NONE_WallType_80 : case OUTSIDE_WallType_80 :
                            case INSIDE_WallType_80 : case BOTH_WallType_80 :
                                 WCD_COLBreak(COL_Length);
                                 break;
                        } // switch loop
                    } // if loop
                    ads_ssfree(COL_SelectGroup); ads_ssfree(FIN_SelectGroup);
                    ads_relrb(ENT);
					
                } // Line Process
                else if (_tcscmp(Entity->resval.rstring, _T("CIRCLE")) == 0) 
                {
                    WCD_CircleStore1(COL_SelectGroup, COL_Length, Start);
                    WCD_CircleSort1(COL_Length);
                    WCD_CircleStore2(FIN_SelectGroup, FIN_Length, Start);
                    WCD_CircleSort2(FIN_Length);
                    WCD_Draw2(COL_Length, YesNo);
                    ads_relrb(ENT);
                } // Circle Process
				*/
/*
            }
            if (retCode != RTNORM)
            {
                ads_setvar("REGENMODE", &RegenMode);
                cpads_reco(); ads_setvar("CECOLOR", &OldColor);
                LayerON("HAT"); LayerON("TIT"); ads_retvoid(); return;
            }
            Cpoint(Start, Next);
        } // while loop
    } // if loop
}
*/


//blocked by iknow
/*
void WallColumnDraw(ads_point spt,ads_point ept)
{
	short outfin=0,infin=0;	
	long i=0L,collen=0,finlen=0;
	ads_real tang,tdist;
	ads_name sname1,sname2,ename1,ename2;
	ads_point tpt1,tpt2,tpt3,tpt4,tspt,tept,ipt1,ipt2,ipt3,ipt4,tipt1,tipt2;
	struct resbuf *ebuf,*srb,*erb;

	WCD_GetColEnt(spt,ept,&collen);

	WCD_GetFinEnt(spt,ept,&finlen);

	switch(WCD_ColumnCheck()){
	case VERTICAL:				
		while(i<collen){
			GRP_HEAD=NULL;
			WALL_IntersClear();
			WallAngleProcess(WallColGrp[i].ipt,WallColGrp[i+1].ipt);
			WallPointProcess(WallColGrp[i].ipt,INTERS_1);
			WallPointProcess(WallColGrp[i+1].ipt,INTERS_2);
			WallLineDrawing(DRAW_TYPE_1);
			if(finlen>1)
				WCD_WallColumnBreak(WallFinGrp[i].ename,WallFinGrp[i+1].ename);
			i+=2;
		}		
		break;
	case ALIGN:
		ads_name_clear(sname1); ads_name_clear(ename1);
		ads_name_clear(sname2); ads_name_clear(ename2);

		GRP_HEAD=NULL;
		WallAngleProcess(spt,ept);
		WallPointProcess(spt,INTERS_1);
		WallPointProcess(ept,INTERS_2);

		for(i=0L;i<collen;i+=2){
			outfin=infin=0;

			// Out Finish
			if(Compare_Point_Empty(INT1_FINOUT_pt)==1 && Compare_Point_Empty(INT2_FINOUT_pt)==1){
				WCD_GetColEnt(INT1_FINOUT_pt,INT2_FINOUT_pt,&collen);
				Make_Clayer(FinishLineLayer);
				WCD_GetFinEnt(WallColGrp[i].ipt,WallColGrp[i+1].ipt,&finlen);
				ads_point_set(WallColGrp[i].ipt,tspt);
				ads_point_set(WallColGrp[i+1].ipt,tept);
				if(finlen>1){
					outfin=1;
					ads_point_set(WallFinGrp[0].ipt,tspt);
					ads_point_set(WallFinGrp[1].ipt,tept);
					ads_name_set(WallFinGrp[0].ename,sname1);
					ads_name_set(WallFinGrp[1].ename,ename1);
					ads_point_set(WallFinGrp[0].ipt,ipt1);
					ads_point_set(WallFinGrp[1].ipt,ipt3);
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tspt,RTPOINT,tept,RTSTR,_T(""),RTNONE); 
			}
		
			// Outside 1
			if(Compare_Point_Empty(INT1_OUTSIDE_1_pt)==1 && Compare_Point_Empty(INT2_OUTSIDE_1_pt)==1){
				WCD_GetColEnt(INT1_OUTSIDE_1_pt,INT2_OUTSIDE_1_pt,&collen);
				Make_Clayer(WallLineLayer);			
				WCD_GetFinEnt(WallColGrp[i].ipt,WallColGrp[i+1].ipt,&finlen);
				if(finlen>1 && !outfin){
					outfin=1;
					ads_name_set(WallFinGrp[0].ename,sname1);
					ads_name_set(WallFinGrp[1].ename,ename1);
					ads_point_set(WallFinGrp[0].ipt,ipt1);
					ads_point_set(WallFinGrp[1].ipt,ipt3);
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,WallColGrp[i].ipt,RTPOINT,WallColGrp[i+1].ipt,RTSTR,_T(""),RTNONE); 
			}
		
			// Outside 3
			if(Compare_Point_Empty(INT1_OUTSIDE_3_pt)==1 && Compare_Point_Empty(INT2_OUTSIDE_3_pt)==1){
				WCD_GetColEnt(INT1_OUTSIDE_3_pt,INT2_OUTSIDE_3_pt,&collen);
				Make_Clayer(FreeWallLayer);
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,WallColGrp[i].ipt,RTPOINT,WallColGrp[i+1].ipt,RTSTR,_T(""),RTNONE); 
			}

			// Inside 3
			if(Compare_Point_Empty(INT1_INSIDE_3_pt)==1 && Compare_Point_Empty(INT2_INSIDE_3_pt)==1){
				WCD_GetColEnt(INT1_INSIDE_3_pt,INT2_INSIDE_3_pt,&collen);
				Make_Clayer(FreeWallLayer);
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,WallColGrp[i].ipt,RTPOINT,WallColGrp[i+1].ipt,RTSTR,_T(""),RTNONE); 
			}

			// Inside 1
			if(Compare_Point_Empty(INT1_INSIDE_1_pt)==1 && Compare_Point_Empty(INT2_INSIDE_1_pt)==1){
				WCD_GetColEnt(INT1_INSIDE_1_pt,INT2_INSIDE_1_pt,&collen);
				Make_Clayer(WallLineLayer);
				WCD_GetFinEnt(WallColGrp[i].ipt,WallColGrp[i+1].ipt,&finlen);
				if(finlen>1 && !infin){
					infin=1;
					ads_name_set(WallFinGrp[0].ename,sname2);
					ads_name_set(WallFinGrp[1].ename,ename2);
					ads_point_set(WallFinGrp[0].ipt,ipt2);
					ads_point_set(WallFinGrp[1].ipt,ipt4);
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,WallColGrp[i].ipt,RTPOINT,WallColGrp[i+1].ipt,RTSTR,_T(""),RTNONE); 
			}
		
			// In Finish
			if(Compare_Point_Empty(INT1_FININ_pt)==1 && Compare_Point_Empty(INT2_FININ_pt)==1){
				WCD_GetColEnt(INT1_FININ_pt,INT2_FININ_pt,&collen);
				Make_Clayer(FinishLineLayer);
				WCD_GetFinEnt(WallColGrp[i].ipt,WallColGrp[i+1].ipt,&finlen);
				ads_point_set(WallColGrp[i].ipt,tspt);
				ads_point_set(WallColGrp[i+1].ipt,tept);
				if(finlen>1){
					infin=1;
					ads_point_set(WallFinGrp[0].ipt,tspt);
					ads_point_set(WallFinGrp[1].ipt,tept);
					ads_name_set(WallFinGrp[0].ename,sname2);
					ads_name_set(WallFinGrp[1].ename,ename2);
					ads_point_set(WallFinGrp[0].ipt,ipt2);
					ads_point_set(WallFinGrp[1].ipt,ipt4);
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tspt,RTPOINT,tept,RTSTR,_T(""),RTNONE); 
			}
		
			if(ads_name_equal(sname1,sname2) && outfin){
				OsModeSet(0);
				ads_command(RTSTR,_T("_.break"), 
							RTENAME,sname1,RTPOINT,ipt1,RTPOINT,ipt2,RTNONE);
			}
		
			if(ads_name_equal(ename1,ename2) && infin){
				OsModeSet(0);
				ads_command(RTSTR,_T("_.break"), 
							RTENAME,ename1,RTPOINT,ipt3,RTPOINT,ipt4,RTNONE);
			}

			if(!ads_name_equal(sname1,sname2)){
				ebuf=ads_entget(sname1);
				srb=assoc(ebuf,10); erb=assoc(ebuf,11);
				if(ComCheckSide(ipt1,ipt2,srb->resval.rpoint)==RSIDE)
					ads_command(RTSTR,_T("_.break"), 
								RTENAME,sname1,RTPOINT,ipt1,RTPOINT,srb->resval.rpoint,RTNONE);
				else if(ComCheckSide(ipt1,ipt2,erb->resval.rpoint)==RSIDE)			
					ads_command(RTSTR,_T("_.break"), 
								RTENAME,sname1,RTPOINT,ipt1,RTPOINT,erb->resval.rpoint,RTNONE);

				ebuf=ads_entget(sname2);
				srb=assoc(ebuf,10); erb=assoc(ebuf,11);
				if(ComCheckSide(ipt1,ipt2,srb->resval.rpoint)==RSIDE)
					ads_command(RTSTR,_T("_.break"), 
								RTENAME,sname2,RTPOINT,ipt2,RTPOINT,srb->resval.rpoint,RTNONE);
				else if(ComCheckSide(ipt1,ipt2,erb->resval.rpoint)==RSIDE)			
					ads_command(RTSTR,_T("_.break"), 
								RTENAME,sname2,RTPOINT,ipt2,RTPOINT,erb->resval.rpoint,RTNONE);
			}

			if(!ads_name_equal(ename1,ename2)){
				ebuf=ads_entget(ename1);
				srb=assoc(ebuf,10); erb=assoc(ebuf,11);
				if(ComCheckSide(ipt3,ipt4,srb->resval.rpoint)==LSIDE)
					ads_command(RTSTR,_T("_.break"), 
								RTENAME,ename1,RTPOINT,ipt3,RTPOINT,srb->resval.rpoint,RTNONE);
				else if(ComCheckSide(ipt3,ipt4,erb->resval.rpoint)==LSIDE)			
					ads_command(RTSTR,_T("_.break"), 
								RTENAME,ename1,RTPOINT,ipt3,RTPOINT,erb->resval.rpoint,RTNONE);

				ebuf=ads_entget(ename2);
				srb=assoc(ebuf,10); erb=assoc(ebuf,11);
				if(ComCheckSide(ipt3,ipt4,srb->resval.rpoint)==LSIDE)
					ads_command(RTSTR,_T("_.break"),  
								RTENAME,ename2,RTPOINT,ipt4,RTPOINT,srb->resval.rpoint,RTNONE);
				else if(ComCheckSide(ipt3,ipt4,erb->resval.rpoint)==LSIDE)			
					ads_command(RTSTR,_T("_.break"),  
								RTENAME,ename2,RTPOINT,ipt4,RTPOINT,erb->resval.rpoint,RTNONE);
			}
		}
		break;
	case CIRCULAR:		
		ads_name_clear(sname1); ads_name_clear(ename1);
		ads_name_clear(sname2); ads_name_clear(ename2);

		GRP_HEAD=NULL;
		WallAngleProcess(spt,ept);
		WallPointProcess(spt,INTERS_1);
		WallPointProcess(ept,INTERS_2);

		for(i=0L;i<collen-1;i++){
			outfin=infin=0;

			// Out Finish
			if(Compare_Point_Empty(INT1_FINOUT_pt)==1 && Compare_Point_Empty(INT2_FINOUT_pt)==1){			
				Make_Clayer(FinishLineLayer);
				tang=ads_angle(WallColGrp[0].cpt,INT1_FINOUT_pt);
				tdist=ads_distance(WallColGrp[0].cpt,INT1_FINOUT_pt);
				ads_polar(WallColGrp[i].cpt,tang,tdist,tspt);				
				ads_polar(WallColGrp[i+1].cpt,tang,tdist,tept);
				
				if(ComLineArcInt(tspt,tept,WallColGrp[i].cpt,WallColGrp[i].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,ipt1);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,ipt1);
				}
				if(ComLineArcInt(tspt,tept,WallColGrp[i+1].cpt,WallColGrp[i+1].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,ipt3);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,ipt3);
				}
				
				WCD_GetFinEnt(tspt,tept,&finlen);
				if(finlen>1){								
					outfin=1;					
					if(ComLineArcInt(tspt,tept,WallFinGrp[0].cpt,WallFinGrp[0].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt1);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt1);
					}											
					if(ComLineArcInt(tspt,tept,WallFinGrp[1].cpt,WallFinGrp[1].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt3);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt3);
					}
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,ipt1,RTPOINT,ipt3,RTSTR,_T(""),RTNONE); 
				ads_entlast(ename1);
			}			

			// Outside 1
			if(Compare_Point_Empty(INT1_OUTSIDE_1_pt)==1 && Compare_Point_Empty(INT2_OUTSIDE_1_pt)==1){			
				Make_Clayer(WallLineLayer);
				tang=ads_angle(WallColGrp[0].cpt,INT1_OUTSIDE_1_pt);
				tdist=ads_distance(WallColGrp[0].cpt,INT1_OUTSIDE_1_pt);
				ads_polar(WallColGrp[i].cpt,tang,tdist,tspt);				
				ads_polar(WallColGrp[i+1].cpt,tang,tdist,tept);								
			
				if(ComLineArcInt(tspt,tept,WallColGrp[i].cpt,WallColGrp[i].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt1);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt1);
				}
				if(ComLineArcInt(tspt,tept,WallColGrp[i+1].cpt,WallColGrp[i+1].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt3);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt3);
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt1,RTPOINT,tpt3,RTSTR,_T(""),RTNONE);		 		

				WCD_GetFinEnt(tspt,tept,&finlen);
				if(finlen>1 && !outfin){					
					outfin=1;
					if(ComLineArcInt(tspt,tept,WallFinGrp[0].cpt,WallFinGrp[0].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt1);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt1);
					}
					if(ComLineArcInt(tspt,tept,WallFinGrp[1].cpt,WallFinGrp[1].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt3);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt3);
					}
					ads_entlast(ename1);
				}
			}

			// Outside 3
			if(Compare_Point_Empty(INT1_OUTSIDE_3_pt)==1 && Compare_Point_Empty(INT2_OUTSIDE_3_pt)==1){			
				Make_Clayer(FreeWallLayer);
				tang=ads_angle(WallColGrp[0].cpt,INT1_OUTSIDE_3_pt);
				tdist=ads_distance(WallColGrp[0].cpt,INT1_OUTSIDE_3_pt);
				ads_polar(WallColGrp[i].cpt,tang,tdist,tspt);				
				ads_polar(WallColGrp[i+1].cpt,tang,tdist,tept);								

				if(ComLineArcInt(tspt,tept,WallColGrp[i].cpt,WallColGrp[i].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt1);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt1);
				}
				if(ComLineArcInt(tspt,tept,WallColGrp[i+1].cpt,WallColGrp[i+1].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt2);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt2);
				}

				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt1,RTPOINT,tpt2,RTSTR,_T(""),RTNONE); 
			}

			// Inside 3
			if(Compare_Point_Empty(INT1_INSIDE_3_pt)==1 && Compare_Point_Empty(INT2_INSIDE_3_pt)==1){			
				Make_Clayer(FreeWallLayer);
				tang=ads_angle(WallColGrp[0].cpt,INT1_INSIDE_3_pt);
				tdist=ads_distance(WallColGrp[0].cpt,INT1_INSIDE_3_pt);
				ads_polar(WallColGrp[i].cpt,tang,tdist,tspt);				
				ads_polar(WallColGrp[i+1].cpt,tang,tdist,tept);								
				
				if(ComLineArcInt(tspt,tept,WallColGrp[i].cpt,WallColGrp[i].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt1);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt1);
				}
				if(ComLineArcInt(tspt,tept,WallColGrp[i+1].cpt,WallColGrp[i+1].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt2);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt2);
				}

				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt1,RTPOINT,tpt2,RTSTR,_T(""),RTNONE); 
			}

			// Inside 1
			if(Compare_Point_Empty(INT1_INSIDE_1_pt)==1 && Compare_Point_Empty(INT2_INSIDE_1_pt)==1){			
				Make_Clayer(WallLineLayer);
				tang=ads_angle(WallColGrp[0].cpt,INT1_INSIDE_1_pt);
				tdist=ads_distance(WallColGrp[0].cpt,INT1_INSIDE_1_pt);
				ads_polar(WallColGrp[i].cpt,tang,tdist,tspt);				
				ads_polar(WallColGrp[i+1].cpt,tang,tdist,tept);								

				if(ComLineArcInt(tspt,tept,WallColGrp[i].cpt,WallColGrp[i].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt2);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt2);
				}
				if(ComLineArcInt(tspt,tept,WallColGrp[i+1].cpt,WallColGrp[i+1].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,tpt4);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,tpt4);
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,tpt2,RTPOINT,tpt4,RTSTR,_T(""),RTNONE); 
				
				WCD_GetFinEnt(tspt,tept,&finlen);
				if(finlen>1 && !infin){					
					infin=1;
					if(ComLineArcInt(tspt,tept,WallFinGrp[0].cpt,WallFinGrp[0].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt2);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt2);
					}
					if(ComLineArcInt(tspt,tept,WallFinGrp[1].cpt,WallFinGrp[1].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt4);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt4);
					}
					ads_entlast(ename2);
				}
			}

			// In Finish
			if(Compare_Point_Empty(INT1_FININ_pt)==1 && Compare_Point_Empty(INT2_FININ_pt)==1){			
				Make_Clayer(FinishLineLayer);
				tang=ads_angle(WallColGrp[0].cpt,INT1_FININ_pt);
				tdist=ads_distance(WallColGrp[0].cpt,INT1_FININ_pt);
				ads_polar(WallColGrp[i].cpt,tang,tdist,tspt);				
				ads_polar(WallColGrp[i+1].cpt,tang,tdist,tept);								

				if(ComLineArcInt(tspt,tept,WallColGrp[i].cpt,WallColGrp[i].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,ipt2);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,ipt2);
				}
				if(ComLineArcInt(tspt,tept,WallColGrp[i+1].cpt,WallColGrp[i+1].rad,tipt1,tipt2)==TWO_INT){
					if(ComOnLinePt(tspt,tept,tipt1))
						ads_point_set(tipt1,ipt4);
					if(ComOnLinePt(tspt,tept,tipt2))
						ads_point_set(tipt2,ipt4);
				}
				
				WCD_GetFinEnt(tspt,tept,&finlen);
				if(finlen>1){
					infin=1;
					if(ComLineArcInt(tspt,tept,WallFinGrp[0].cpt,WallFinGrp[0].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt2);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt2);
					}
					if(ComLineArcInt(tspt,tept,WallFinGrp[1].cpt,WallFinGrp[1].rad,tipt1,tipt2)==TWO_INT){
						if(ComOnLinePt(tspt,tept,tipt1))
							ads_point_set(tipt1,ipt4);
						if(ComOnLinePt(tspt,tept,tipt2))
							ads_point_set(tipt2,ipt4);
					}
				}
				ads_command(RTSTR,_T("_.line"), 
							RTPOINT,ipt2,RTPOINT,ipt4,RTSTR,_T(""),RTNONE); 
				ads_entlast(ename2);
			}

			OsModeSet(0);
			if(outfin || infin){
				ads_polar(ipt1,ads_angle(ipt1,ipt2),ads_distance(ipt1,ipt2)/2,tpt1);				
				ads_polar(WallFinGrp[0].cpt,ads_angle(WallFinGrp[0].cpt,tpt1),WallFinGrp[0].rad,tpt2);						
				ads_polar(ipt3,ads_angle(ipt3,ipt4),ads_distance(ipt3,ipt4)/2,tpt3);				
				ads_polar(WallFinGrp[1].cpt,ads_angle(WallFinGrp[1].cpt,tpt3),WallFinGrp[1].rad,tpt4);		
				ads_command(RTSTR,_T("_.trim"), 
							RTENAME,ename1,RTENAME,ename2,RTSTR,_T(""), 
							RTLB,RTENAME,WallFinGrp[0].ename,RTPOINT,tpt2,RTLE,RTSTR,_T(""),RTNONE); 
				ads_command(RTSTR,_T("_.trim"), 
							RTENAME,ename1,RTENAME,ename2,RTSTR,_T(""), 
							RTLB,RTENAME,WallFinGrp[1].ename,RTPOINT,tpt4,RTLE,RTSTR,_T(""),RTNONE); 			
			}
		}
		break;
	}
}



void WCD_GetColEnt(ads_point spt,ads_point ept,long *collen)
{
	long i=0,j=0,len=0L;
	ads_real tdist,trad;
	ads_name colgrp,ssname,tname;
	ads_point tspt,tept,ipt,tpt,tcpt;
	struct resbuf *ebuf,*rb,reb,*plist;

	reb.restype=8;
	reb.resval.rstring=(TCHAR *)malloc(10); 
	_tcscpy(reb.resval.rstring,WallLineLayer); 
	reb.rbnext=NULL;

	plist=ads_buildlist(RTPOINT,spt,RTPOINT,ept,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&reb,colgrp); 
	ads_sslength(colgrp,&len);

	*collen=len;

	if(collen==0){
		if(reb.resval.rstring!=NULL) 
			free(reb.resval.rstring);
		if(plist!=NULL)
			ads_relrb(plist);
		return;
	}

	for(i=0L;i<len;i++){
		ads_ssname(colgrp,i,ssname);
		ads_name_set(ssname,WallColGrp[i].ename);

		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,0);
		if(_tcscmp(rb->resval.rstring,_T("LINE"))==0){ 
			rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
			rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
			
			ads_inters(spt,ept,tspt,tept,1,ipt);
			ads_point_set(ipt,WallColGrp[i].ipt);
			WallColGrp[i].dist=ads_distance(spt,ipt);
		}
		else if(_tcscmp(rb->resval.rstring,_T("CIRCLE"))==0 || _tcscmp(rb->resval.rstring,_T("ARC"))==0){ 
			rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,WallColGrp[i].cpt);
			rb=assoc(ebuf,40); WallColGrp[i].rad=rb->resval.rreal;

			WallColGrp[i].dist=ads_distance(spt,WallColGrp[i].cpt);
		}
		ads_relrb(ebuf);
	}

	if(len>1){
		for(i=1L;i<len;i++){
			for(j=i-1;j>=0;j--){
				if(WallColGrp[j].dist > WallColGrp[j+1].dist){
					ads_name_set(WallColGrp[j].ename,tname);
					ads_point_set(WallColGrp[j].ipt,tpt);
					ads_point_set(WallColGrp[j].cpt,tcpt);
					trad=WallColGrp[j].rad;
					tdist=WallColGrp[j].dist;

					ads_name_set(WallColGrp[j+1].ename,WallColGrp[j].ename);
					ads_point_set(WallColGrp[j+1].ipt,WallColGrp[j].ipt);
					ads_point_set(WallColGrp[j+1].cpt,WallColGrp[j].cpt);
					WallColGrp[j].rad=WallColGrp[j+1].rad;
					WallColGrp[j].dist=WallColGrp[j+1].dist;

					ads_name_set(tname,WallColGrp[j+1].ename);
					ads_point_set(tpt,WallColGrp[j+1].ipt);
					ads_point_set(tcpt,WallColGrp[j+1].cpt);
					WallColGrp[j+1].rad=trad;
					WallColGrp[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(reb.resval.rstring!=NULL)
		free(reb.resval.rstring);
	if(plist!=NULL)
		ads_relrb(plist);
	ads_ssfree(colgrp);	
}

void WCD_GetFinEnt(ads_point spt,ads_point ept,long *finlen)
{
	long i=0,j=0,len=0L;
	ads_real tdist,trad;
	ads_name fingrp,ssname,tname;
	ads_point tspt,tept,ipt,tpt,tcpt;
	struct resbuf *ebuf,*rb,reb,*plist;

	reb.restype=8;
	reb.resval.rstring=(TCHAR *)malloc(10);
	_tcscpy(reb.resval.rstring,FinishLineLayer);
	reb.rbnext=NULL;

	plist=ads_buildlist(RTPOINT,spt,RTPOINT,ept,RTNONE);
	ads_ssget(_T("F"),plist,NULL,&reb,fingrp); 
	ads_sslength(fingrp,&len);

	*finlen=len;

	if(finlen==0){
		if(reb.resval.rstring!=NULL) 
			free(reb.resval.rstring);
		if(plist!=NULL)
			ads_relrb(plist);
		return;
	}

	for(i=0L;i<len;i++){
		ads_ssname(fingrp,i,ssname);
		ads_name_set(ssname,WallFinGrp[i].ename);

		ebuf=ads_entget(ssname);
		rb=assoc(ebuf,0);
		if(_tcscmp(rb->resval.rstring,_T("LINE"))==0){ 
			rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt);
			rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept);
		
			ads_inters(spt,ept,tspt,tept,1,ipt);
			ads_point_set(ipt,WallFinGrp[i].ipt);
			WallFinGrp[i].dist=ads_distance(spt,ipt);
		}
		else if(_tcscmp(rb->resval.rstring,_T("CIRCLE"))==0 || _tcscmp(rb->resval.rstring,_T("ARC"))==0){ 
			rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,WallFinGrp[i].cpt);
			rb=assoc(ebuf,40); WallFinGrp[i].rad=rb->resval.rreal;

			WallFinGrp[i].dist=ads_distance(spt,WallFinGrp[i].cpt);
		}
		ads_relrb(ebuf);
	}

	if(len>1){
		for(i=1L;i<len;i++){
			for(j=i-1;j>=0;j--){
				if(WallFinGrp[j].dist > WallFinGrp[j+1].dist){
					ads_name_set(WallFinGrp[j].ename,tname);
					ads_point_set(WallFinGrp[j].ipt,tpt);
					ads_point_set(WallFinGrp[j].cpt,tcpt);
					trad=WallFinGrp[j].rad;
					tdist=WallFinGrp[j].dist;

					ads_name_set(WallFinGrp[j+1].ename,WallFinGrp[j].ename);
					ads_point_set(WallFinGrp[j+1].ipt,WallFinGrp[j].ipt);
					ads_point_set(WallFinGrp[j+1].cpt,WallFinGrp[j].cpt);
					WallFinGrp[j].rad=WallFinGrp[j+1].rad;
					WallFinGrp[j].dist=WallFinGrp[j+1].dist;

					ads_name_set(tname,WallFinGrp[j+1].ename);
					ads_point_set(tpt,WallFinGrp[j+1].ipt);
					ads_point_set(tcpt,WallFinGrp[j+1].cpt);
					WallFinGrp[j+1].rad=trad;
					WallFinGrp[j+1].dist=tdist;
				}
			}
		}
	} // if loop

	if(reb.resval.rstring!=NULL)
		free(reb.resval.rstring);
	if(plist!=NULL)
		ads_relrb(plist);
	ads_ssfree(fingrp);	
}



short ComOnLinePt(ads_point spt,ads_point ept,ads_point bpt)
{
	short ret=0;
	ads_point ipt,tpt1,tpt2;

	ads_polar(bpt,ads_angle(spt,ept)+DTR(90),1,tpt1);
	ads_polar(bpt,ads_angle(spt,ept)-DTR(90),1,tpt2);
	if(ads_inters(spt,ept,tpt1,tpt2,1,ipt)==RTNORM)
		ret=1;

	return ret;
}


short ComLineArcInt(ads_point spt,ads_point ept,ads_point cpt,ads_real radius,ads_point rpt1,ads_point rpt2)
{
	ads_real angle,nang,fang,dist,theta,tdist;
	ads_point tpt,temp,npt;
	short ret;

	angle=ads_angle(spt,ept);
	nang=angle+PI/2.0;

	if(ads_distance(cpt,spt) > ads_distance(cpt,ept))
		fang=ads_angle(ept,spt);

	ads_polar(cpt,angle+PI/2.0,1,tpt);
	ads_inters(spt,ept,cpt,tpt,0,temp);
	nang=ads_angle(cpt,temp);

	dist=ads_distance(cpt,temp);

	if(ROUNDN(radius,4)==ROUNDN(dist,4)){
		ret=ONE_INT;
		ads_point_set(temp,rpt1);		
	}
	else if(radius<dist){
		ret=NO_INT;
		return ret;
	}
	else{
		ret=TWO_INT;
		ads_polar(cpt,fang,radius,npt);
		if(ROUNDN(dist,4)==0.0){
			theta=PI/2.0;
			nang=angle+PI/2.0;
		}
		else{
			tdist=sqrt(fabs(pow(radius,2)-pow(dist,2)));
			theta=fabs(atan(tdist/dist));
		}
		ads_polar(cpt,nang-theta,radius,rpt1);
		ads_polar(cpt,nang+theta,radius,rpt2);
		if(ads_distance(rpt2,npt) < ads_distance(rpt1,npt)){
			ads_point_set(rpt1,temp);
			ads_point_set(rpt2,rpt1);
			ads_point_set(temp,rpt2);
		}
	}
	return ret;
}
*/

//blocked by iknow
/*
short WCD_ColumnCheck(void)
{
	short ret=ALIGN;
	ads_real ang1,ang2;
	ads_point tspt1,tept1,tspt2,tept2;
	struct resbuf *ebuf,*rb;

	ebuf=ads_entget(WallColGrp[0].ename);
	rb=assoc(ebuf,0);
	if(strcmp(rb->resval.rstring,"LINE")==0){
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt1);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept1);
	}
	else if(strcmp(rb->resval.rstring,"CIRCLE")==0){
		ads_relrb(ebuf);
		return CIRCULAR;
	}
	ads_relrb(ebuf);

	ebuf=ads_entget(WallColGrp[1].ename);
	rb=assoc(ebuf,0);
	if(strcmp(rb->resval.rstring,"LINE")==0){
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,tspt2);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,tept2);
	}
	else if(strcmp(rb->resval.rstring,"CIRCLE")==0){
		ads_relrb(ebuf);
		return CIRCULAR;
	}
	ads_relrb(ebuf);

	ang1=ads_angle(tspt1,tept1);
	ang2=ads_angle(tspt2,tept2);

	if(ang1>PI)
		ang1=ang1-PI;

	if(ang2>PI)
		ang2=ang2-PI;

	if(ang1==ang2)
		ret=VERTICAL;

	return ret;
}


void WCD_WallColumnBreak(ads_name ename1,ads_name ename2)
{
	ads_point bspt1,bept1,bspt2,bept2,tspt,tept,ipt1,ipt2,ipt3,ipt4;
	struct resbuf *ebuf,*rb,*sptrb,*eptrb;
	struct SelectGroup *tmp;

	ebuf=ads_entget(ename1);
	rb=assoc(ebuf,0);
	if(_tcscmp(rb->resval.rstring,_T("LINE"))==0){ 
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,bspt1);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,bept1);
	}
	ads_relrb(ebuf);

	ebuf=ads_entget(ename2);
	rb=assoc(ebuf,0);
	if(_tcscmp(rb->resval.rstring,_T("LINE"))==0){ 
		rb=assoc(ebuf,10); ads_point_set(rb->resval.rpoint,bspt2);
		rb=assoc(ebuf,11); ads_point_set(rb->resval.rpoint,bept2);
	}
	ads_relrb(ebuf);

	tmp=GRP_HEAD;
	while(tmp!=NULL){
		switch(tmp->WallType){
		case FINOUT:
			sptrb=assoc(tmp->Entity,10); ads_point_set(sptrb->resval.rpoint,tspt);
			eptrb=assoc(tmp->Entity,11); ads_point_set(eptrb->resval.rpoint,tept);
			ads_inters(bspt1,bept1,tspt,tept,1,ipt1);
			ads_inters(bspt2,bept2,tspt,tept,1,ipt3);

			ads_point_set(ipt1,sptrb->resval.rpoint);
			ads_point_set(ipt3,eptrb->resval.rpoint);
			ads_entmod(tmp->Entity);
			break;
		case OUTSIDE_1:
			rb=assoc(tmp->Entity,10); ads_point_set(rb->resval.rpoint,tspt);
			rb=assoc(tmp->Entity,11); ads_point_set(rb->resval.rpoint,tept);
			ads_inters(bspt1,bept1,tspt,tept,1,ipt1);
			ads_inters(bspt2,bept2,tspt,tept,1,ipt3);
			break;
		case INSIDE_1:
			rb=assoc(tmp->Entity,10); ads_point_set(rb->resval.rpoint,tspt);
			rb=assoc(tmp->Entity,11); ads_point_set(rb->resval.rpoint,tept);
			ads_inters(bspt1,bept1,tspt,tept,1,ipt2);
			ads_inters(bspt2,bept2,tspt,tept,1,ipt4);
			break;
		case FININ:
			sptrb=assoc(tmp->Entity,10); ads_point_set(sptrb->resval.rpoint,tspt);
			eptrb=assoc(tmp->Entity,11); ads_point_set(eptrb->resval.rpoint,tept);
			ads_inters(bspt1,bept1,tspt,tept,1,ipt2);
			ads_inters(bspt2,bept2,tspt,tept,1,ipt4);

			ads_point_set(ipt2,sptrb->resval.rpoint);
			ads_point_set(ipt4,eptrb->resval.rpoint);
			ads_entmod(tmp->Entity);
			break;
		}		
		tmp=tmp->next;
	}

	OsModeSet(0);    
	ads_command(RTSTR,_T("_.break"), 
				RTENAME,ename1,RTPOINT,ipt1,RTPOINT,ipt2,RTNONE);
	ads_command(RTSTR,_T("_.break"), 
				RTENAME,ename2,RTPOINT,ipt3,RTPOINT,ipt4,RTNONE);
}


void WUD(void)
{
	ads_printf(_T("\n Please excute WFD.")); 
	ads_retvoid();
}


// WUD
void WUD(void)
{
    int flag = TRUE;

    StandardWallType = USER_WallType;
	
	WUD_HEAD = NULL;
    WUD_ListPos = 0;
    StandardWallType = USER_WallType;
    UserWallClear();
    if (ads_load_dialog(SearchDCLPath(_T("wall.dcl")), &WUD_DCLID) == RTNORM) 
    {
        if (!WUD_FileOpen())
        {
            ads_unload_dialog(WUD_DCLID);
            ads_retvoid();
            return;
        }
        while (flag)
        {
            ads_new_dialog(_T("wall_data"), WUD_DCLID, (CLIENTFUNC)0, &WUD_HDLG); 
            WUD_Init();
            WUD_ActionTiles();
            ads_start_dialog(WUD_HDLG, &WUD_STATUS);
            switch(WUD_STATUS)
            {
                case 0 : flag = FALSE; break;
                case 1 : flag = FALSE;
                         WallDFSWrite();
                         UserWallReplace();
                         break;
            } // switch loop
        } // while loop
    } // if loop
    ads_unload_dialog(WUD_DCLID);
    free(WUD_HEAD);
    ads_retvoid();
}
void WUD_Init(void)
{
    TCHAR No[4]= _T(""); 
    TCHAR WallName[11] = _T(""); 
    TCHAR Out_1_Pick[4] = _T(""), Out_2_Pick[4] = _T(""), Out_3_Pick[4] = _T(""); 
    TCHAR In_1_Pick[4] = _T(""), In_2_Pick[4] = _T(""), In_3_Pick[4] = _T(""); 
    TCHAR Out_Finish[4] = _T(""), In_Finish[4] = _T(""); 
    struct WUD_DATA *TMP = NULL;

    // List Box Init
    TMP = WUD_HEAD;
    ads_start_list(WUD_HDLG, _T("w_list"), LIST_NEW, 0); 
    while (TMP != NULL)
    {
        ads_add_list(TMP->UserWallList);
        TMP = TMP->next;
    }
    ads_end_list();
    _itot(WUD_ListPos, No, 10); 
    ads_set_tile(WUD_HDLG, _T("w_list"), No); 

    // Edit Box Init
    _tcsncpy(WallName, WUD_HEAD->UserWallList, 10); 
    ads_set_tile(WUD_HDLG, _T("wn"), WallName); 
    _tcscpy(WUD_WallTypeName, WallName); 

    _tcsncpy(Out_1_Pick, WUD_HEAD->UserWallList + 11, 4); 
    ads_set_tile(WUD_HDLG, _T("owt1"), Out_1_Pick); 
    _tcscpy(WUD_Outside_1, Out_1_Pick); 

    _tcsncpy(Out_2_Pick, WUD_HEAD->UserWallList + 15, 4); 
    ads_set_tile(WUD_HDLG, _T("owt2"), Out_2_Pick); 
    _tcscpy(WUD_Outside_2, Out_2_Pick); 

    _tcsncpy(Out_3_Pick, WUD_HEAD->UserWallList + 19, 4); 
    ads_set_tile(WUD_HDLG, _T("owt3"), Out_3_Pick); 
    _tcscpy(WUD_Outside_3, Out_3_Pick); 

    _tcsncpy(In_1_Pick, WUD_HEAD->UserWallList + 23, 4); 
    ads_set_tile(WUD_HDLG, _T("iwt1"), In_1_Pick); 
    _tcscpy(WUD_Inside_1, In_1_Pick); 

    _tcsncpy(In_2_Pick, WUD_HEAD->UserWallList + 27, 4); 
    ads_set_tile(WUD_HDLG, _T("iwt2"), In_2_Pick); 
    _tcscpy(WUD_Inside_2, In_2_Pick); 

    _tcsncpy(In_3_Pick, WUD_HEAD->UserWallList + 31, 4); 
    ads_set_tile(WUD_HDLG, _T("iwt3"), In_3_Pick); 
    _tcscpy(WUD_Inside_3, In_3_Pick); 

    _tcsncpy(Out_Finish, WUD_HEAD->UserWallList + 35, 4); 
    ads_set_tile(WUD_HDLG, _T("oflt"), Out_Finish); 
    _tcscpy(WUD_OutFin, Out_Finish); 

    _tcsncpy(In_Finish, WUD_HEAD->UserWallList + 39, 4); 
    ads_set_tile(WUD_HDLG, _T("iflt"), In_Finish); 
    _tcscpy(WUD_InFin, In_Finish); 

    // Image Box Init
    WUD_DrawImage();

    // Radio Button Init
	switch(	UserWallMethod )
	{
	case 1:	  
			ads_set_tile(WUD_HDLG, _T("m1"), ButtonON);  ads_set_tile(WUD_HDLG, _T("m2"), ButtonOFF); 
    		ads_set_tile(WUD_HDLG, _T("m3"), ButtonOFF); ads_set_tile(WUD_HDLG, _T("m4"), ButtonOFF); 
			break;
	case 2:	  
			ads_set_tile(WUD_HDLG, _T("m1"), ButtonOFF);  ads_set_tile(WUD_HDLG, _T("m2"), ButtonON); 
    		ads_set_tile(WUD_HDLG, _T("m3"), ButtonOFF); ads_set_tile(WUD_HDLG, _T("m4"), ButtonOFF); 
			break;
	case 3:	  
			ads_set_tile(WUD_HDLG, _T("m1"), ButtonOFF);  ads_set_tile(WUD_HDLG, _T("m2"), ButtonOFF); 
    		ads_set_tile(WUD_HDLG, _T("m3"), ButtonON); ads_set_tile(WUD_HDLG, _T("m4"), ButtonOFF); 
			break;
	case 4:	  
			ads_set_tile(WUD_HDLG, _T("m1"), ButtonOFF);  ads_set_tile(WUD_HDLG, _T("m2"), ButtonOFF); 
    		ads_set_tile(WUD_HDLG, _T("m3"), ButtonOFF); ads_set_tile(WUD_HDLG, _T("m4"), ButtonON); 
			break;
	}
}

void WUD_DrawImage(void)
{
    int FreeWall_Chk = 0, i;
    int OUT2_Chk = FALSE, OUT3_Chk = FALSE, IN3_Chk = FALSE, IN2_Chk = FALSE;
    int WallDB[8] = { -1,  -1,  -1,  -1,  -1,  -1,  -1,  -1 };
    short Height, Width;
    short cx1, cy1, cx2, cy2, cx3, cy3, cxc1, cxc2;
    TCHAR Out_1[4] =_T(""), Out_2[4] = _T(""), Out_3[4] = _T(""); 
    TCHAR In_1[4] =_T(""), In_2[4] = _T(""), In_3[4] = _T(""); 
    TCHAR OutFin[4] = _T(""), InFin[4] = _T(""); 
    struct WUD_DATA *TMP = NULL; 

    ads_dimensions_tile(WUD_HDLG, _T("w_image"), &Width, &Height); 
    cx1 = Width / 4;
    cy1 = Height / 4;
    cx2 = cx1;
    cy2 = Height - 10;
    cx3 = Width - 10;
    cy3 = cy1;
    cxc1 = cy1 + ((cy2 - cy1)/2);
    cxc2 = cx1 + ((cx3 - cx1)/2);
    ads_start_image(WUD_HDLG, _T("w_image")); 
    ads_fill_image(0, 0, Width, Height, 0);

    // Center Line Draw
    ads_vector_image(cx2, cy2, cx1, (short)(cxc1 + 10), 1);
    ads_vector_image(cx1, cy1, cx1, (short)(cxc1 - 10), 1);
    ads_vector_image(cx1, cy1, (short)(cxc2 - 10), cy1, 1);
    ads_vector_image(cx3, cy3, (short)(cxc2 + 10), cy3, 1);
    ads_vector_image(cx1, (short)(cxc1 + 5), cx1, (short)(cxc1 - 5), 1);
    ads_vector_image((short)(cxc2 - 5), cy1, (short)(cxc2 + 5), cy3, 1);
    ads_vector_image((short)(cx2 - 5), (short)(cy2 + 5), (short)(cx2 + 5), (short)(cy2 - 5), 1);
    ads_vector_image((short)(cx2 - 5), (short)(cy2 - 5), (short)(cx2 + 5), (short)(cy2 + 5), 1);
    ads_vector_image((short)(cx3 - 5), (short)(cy3 + 5), (short)(cx3 + 5),(short)( cy3 - 5), 1);
    ads_vector_image((short)(cx3 - 5), (short)(cy3 - 5), (short)(cx3 + 5), (short)(cy3 + 5), 1);

    // User Wall Data Store
    if (WUD_ListPos == 0)
        TMP = WUD_HEAD;
    else
    {
        TMP = WUD_HEAD;
        for(i = 0;i < WUD_ListPos;i++)
            TMP = TMP->next;
    }
    _tcsncpy(Out_1, TMP->UserWallList + 11, 3); 
    if (_tcscmp(Out_1, _T("   ")) == 0) WallDB[1] = -1; 
    else WallDB[1] = _ttoi(Out_1); 

    _tcsncpy(Out_2, TMP->UserWallList + 15, 3); 
    if (_tcscmp(Out_2, _T("   ")) == 0) WallDB[2] = -1; 
    else WallDB[2] = _ttoi(Out_2); 

    _tcsncpy(Out_3, TMP->UserWallList + 19, 3); 
    if (_tcscmp(Out_3, _T("   ")) == 0) WallDB[3] = -1; 
    else WallDB[3] = _ttoi(Out_3); 

    _tcsncpy(In_1, TMP->UserWallList + 23, 3);  
    if (_tcscmp(In_1, _T("   ")) == 0) WallDB[6] = -1; 
    else WallDB[6] = _ttoi(In_1); 

    _tcsncpy(In_2, TMP->UserWallList + 27, 3); 
    if (_tcscmp(In_2, _T("   ")) == 0) WallDB[5] = -1; 
    else WallDB[5] = _ttoi(In_2); 

    _tcsncpy(In_3, TMP->UserWallList + 31, 3); 
    if (_tcscmp(In_3, _T("   ")) == 0) WallDB[4] = -1; 
    else WallDB[4] = _ttoi(In_3); 

    _tcsncpy(OutFin, TMP->UserWallList + 35, 3); 
    if (_tcscmp(OutFin, _T("   ")) == 0 ) WallDB[0] = -1; 
    else WallDB[0] = _ttoi(OutFin); 

    _tcsncpy(InFin, TMP->UserWallList + 39, 3); 
    if (_tcscmp(InFin, _T("   ")) == 0) WallDB[7] = -1; 
    else WallDB[7] = _ttoi(InFin); 

    // Wall Line Draw - Color : 1 (Red)
    if (WallDB[1] != -1)
        VectorImageDraw1(CASE1, WallDB[1], cx1, cy1, cy2, cx3, 2);
    if (WallDB[6] != -1)
        VectorImageDraw1(CASE2, WallDB[6], cx1, cy1, cy2, cx3, 2);

    // Free Wall Draw - Color : 3 (Green)
    if (WallDB[2] != -1)
    {
        FreeWall_Chk++; OUT2_Chk = TRUE;
    }
    if (WallDB[3] != -1)
    {
        FreeWall_Chk++; OUT3_Chk = TRUE;
    }
    if (WallDB[4] != -1)
    {
        FreeWall_Chk++; IN3_Chk = TRUE;
    }
    if (WallDB[5] != -1)
    {
        FreeWall_Chk++; IN2_Chk = TRUE;
    }
    if (FreeWall_Chk == 2)
    {
        switch(UserWallMethod)
        {
            // User Wall Method 1 Process
            case METHOD_1 :
                 switch(WUD_FreeWallType(OUT2_Chk, OUT3_Chk, IN3_Chk, IN2_Chk))
                 {
                     case METHOD_1 :
                          // Outside_2 Process
                          VectorImageDraw1(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3);
                          // Outside_3 Process
                          VectorImageDraw1(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3);
                          break;
                     case METHOD_2 :
                          // Outside_2 Process
                          VectorImageDraw1(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3);
                          // Inside_3 Process
                          VectorImageDraw1(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3);
                          break;
                     case METHOD_3 :
                          // Outside_2 Process
                          VectorImageDraw1(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3);
                          // Inside_2 Process
                          VectorImageDraw1(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3);
                          break;
                     case METHOD_4 :
                          // Outside_3 Process
                          VectorImageDraw1(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3);
                          // Inside_3 Process
                          VectorImageDraw1(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3);
                          break;
                     case METHOD_5 :
                          // Outside_3 Process
                          VectorImageDraw1(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3);
                          // Inside_2 Process
                          VectorImageDraw1(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3);
                          break;
                     case METHOD_6 :
                          // Inside_3 Process
                          VectorImageDraw1(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3);
                          // Inside_2 Process
                          VectorImageDraw1(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3);
                          break;
                 }
                 break;
            // User Wall Method 2, 3, 4 Process
            case METHOD_2 : case METHOD_3 : case METHOD_4 :
                 switch(WUD_FreeWallType(OUT2_Chk, OUT3_Chk, IN3_Chk, IN2_Chk))
                 {
                     case METHOD_1 :
                          if (WallDB[1] >= WallDB[6])
                          {
                              // Outside_2 Process
                              VectorImageDraw2(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_1);
                              // Outside_3 Process
                              VectorImageDraw2(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_2);
                          }
                          else
                          {
                              // Outside_2 Process
                              VectorImageDraw2(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_1);
                              // Outside_3 Process
                              VectorImageDraw2(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_2);
                          }
                          ads_vector_image(WUD_x1, WUD_y1, WUD_x3, WUD_y3, 3);
                          ads_vector_image(WUD_x2, WUD_y2, WUD_x4, WUD_y4, 3);
                          break;
                     case METHOD_2 :
                          if (WallDB[1] >= WallDB[6])
                          {
                              // Outside_2 Process
                              VectorImageDraw2(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_1);
                              // Inside_3 Process
                              VectorImageDraw2(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_2);
                          }
                          else
                          {
                              // Outside_2 Process
                              VectorImageDraw2(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_1);
                              // Inside_3 Process
                              VectorImageDraw2(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_2);
                          }
                          ads_vector_image(WUD_x1, WUD_y1, WUD_x3, WUD_y3, 3);
                          ads_vector_image(WUD_x2, WUD_y2, WUD_x4, WUD_y4, 3);
                          break;
                     case METHOD_3 :
                          if (WallDB[1] >= WallDB[6])
                          {
                              // Outside_2 Process
                              VectorImageDraw2(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_1);
                              // Inside_2 Process
                              VectorImageDraw2(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_2);
                          }
                          else
                          {
                              // Outside_2 Process
                              VectorImageDraw2(CASE1, WallDB[2], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_1);
                              // Inside_2 Process
                              VectorImageDraw2(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_2);
                          }
                          ads_vector_image(WUD_x1, WUD_y1, WUD_x3, WUD_y3, 3);
                          ads_vector_image(WUD_x2, WUD_y2, WUD_x4, WUD_y4, 3);
                          break;
                     case METHOD_4 :
                          if (WallDB[1] >= WallDB[6])
                          {
                              // Outside_3 Process
                              VectorImageDraw2(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_1);
                              // Inside_3 Process
                              VectorImageDraw2(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_2);
                          }
                          else
                          {
                              // Outside_3 Process
                              VectorImageDraw2(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_1);
                              // Inside_3 Process
                              VectorImageDraw2(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_2);
                          }
                          ads_vector_image(WUD_x1, WUD_y1, WUD_x3, WUD_y3, 3);
                          ads_vector_image(WUD_x2, WUD_y2, WUD_x4, WUD_y4, 3);
                          break;
                     case METHOD_5 :
                          if (WallDB[1] >= WallDB[6])
                          {
                              // Outside_3 Process
                              VectorImageDraw2(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_1);
                              // Inside_2 Process
                              VectorImageDraw2(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_2);
                          }
                          else
                          {
                              // Outside_3 Process
                              VectorImageDraw2(CASE1, WallDB[3], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_1);
                              // Inside_2 Process
                              VectorImageDraw2(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_2);
                          }
                          ads_vector_image(WUD_x1, WUD_y1, WUD_x3, WUD_y3, 3);
                          ads_vector_image(WUD_x2, WUD_y2, WUD_x4, WUD_y4, 3);
                          break;
                     case METHOD_6 :
                          if (WallDB[1] >= WallDB[6])
                          {
                              // Inside_3 Process
                              VectorImageDraw2(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_1);
                              // Inside_2 Process
                              VectorImageDraw2(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3, WallDB[6], GROUP_2);
                          }
                          else
                          {
                              // Inside_3 Process
                              VectorImageDraw2(CASE2, WallDB[4], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_1);
                              // Inside_2 Process
                              VectorImageDraw2(CASE2, WallDB[5], cx1, cy1, cy2, cx3, 3, WallDB[1], GROUP_2);
                          }
                          ads_vector_image(WUD_x1, WUD_y1, WUD_x3, WUD_y3, 3);
                          ads_vector_image(WUD_x2, WUD_y2, WUD_x4, WUD_y4, 3);
                          break;
                 }
                 break;
        }// switch loop
        switch(UserWallMethod)
        {
            case METHOD_3 :
                 ads_vector_image(WUD_x1, WUD_y1, WUD_x1, WUD_y2, 3);
                 ads_vector_image(WUD_x1, WUD_y2, WUD_x2, WUD_y2, 3);
                 break;
            case METHOD_4 :
                 ads_vector_image(WUD_x3, WUD_y3, WUD_x3, WUD_y4, 3);
                 ads_vector_image(WUD_x3, WUD_y4, WUD_x4, WUD_y4, 3);
                 break;
        }
    }

    // Finish Line Draw - Color : 5 (Blue)
    if (WallDB[0] != -1)
        VectorImageDraw1(CASE1, WallDB[0], cx1, cy1, cy2, cx3, 5);
    if (WallDB[7] != -1)
        VectorImageDraw1(CASE2, WallDB[7], cx1, cy1, cy2, cx3, 5);

    ads_end_image();
}
*/
/*----------------------------------------------------------------------------
void VectorImageDraw1(int TYPE, int Dist, short x1, short y1, short y2, short x3, int Color)
{
    short Wal_X, Wal_Y;

    switch(TYPE)
    {
        case CASE1 :
             Wal_X = (int) (x1 - (34 * Dist / 200));
             Wal_Y = (int) (y1 - (36 * Dist / 200));
             break;
        case CASE2 :
             Wal_X = (int) (x1 + (34 * Dist / 200));
             Wal_Y = (int) (y1 + (36 * Dist / 200));
             break;
    }
    ads_vector_image(Wal_X, y2, Wal_X, Wal_Y, (short)Color);
    ads_vector_image(Wal_X, Wal_Y, x3, Wal_Y, (short)Color);
}

void VectorImageDraw2(int TYPE, int Dist, short x1, short y1, short y2, short x3, int Color, int Wid, int GROUP)
{
    short Wal_X1, Wal_Y1, Wal_X2, Wal_Y2, Wal_Width;

    Wal_X1 = (int) (x1 + (34 * Wid / 200));
    Wal_Width = Wal_X1 - x1;
    switch(TYPE)
    {
        case CASE1 :
             Wal_X1 = (int) (x1 - (34 * Dist / 200));
             Wal_Y1 = y1 + Wal_Width + 15;
             Wal_X2 = x1 + Wal_Width + 15;
             Wal_Y2 = (int) (y1 - (36 * Dist / 200));
             break;
        case CASE2 :
             Wal_X1 = (int) (x1 + (34 * Dist / 200));
             Wal_Y1 = y1 + Wal_Width + 15;
             Wal_X2 = x1 + Wal_Width + 15;
             Wal_Y2 = (int) (y1 + (36 * Dist / 200));
             break;
    }
    switch(GROUP)
    {
        case GROUP_1 :
             WUD_x1 = Wal_X1; WUD_y1 = Wal_Y1;
             WUD_x2 = Wal_X2; WUD_y2 = Wal_Y2;
             break;
        case GROUP_2 :
             WUD_x3 = Wal_X1; WUD_y3 = Wal_Y1;
             WUD_x4 = Wal_X2; WUD_y4 = Wal_Y2;
             break;
		default:	break;
    }
    ads_vector_image(Wal_X1, y2, Wal_X1, Wal_Y1, (short)Color);
    ads_vector_image(Wal_X2, Wal_Y2, x3, Wal_Y2, (short)Color);
}

int WUD_FreeWallType(int OUT2, int OUT3, int IN3, int IN2)
{
    int retType;

    if (OUT2 == TRUE && OUT3 == TRUE) retType = METHOD_1;
    else if (OUT2 == TRUE && IN3 == TRUE) retType = METHOD_2;
    else if (OUT2 == TRUE && IN2 == TRUE) retType = METHOD_3;
    else if (OUT3 == TRUE && IN3 == TRUE) retType = METHOD_4;
    else if (OUT3 == TRUE && IN2 == TRUE) retType = METHOD_5;
    else if (IN3 == TRUE && IN2 == TRUE) retType = METHOD_6;
    return retType;
}

void WUD_ActionTiles(void)
{
    // List Box - WUD_Listox()
    ads_action_tile(WUD_HDLG, _T("w_list") , (CLIENTFUNC)WUD_ListBox); 
    // Wall Name - WUD_WallName()
    ads_action_tile(WUD_HDLG, _T("wn")     , (CLIENTFUNC)WUD_WallName); 
    // Outside Wall Tick 1 - WUD_Outside_1_Tick()
    ads_action_tile(WUD_HDLG, _T("owt1")   , (CLIENTFUNC)WUD_Outside_1_Tick); 
    // Outside Wall Tick 2 - WUD_Outside_2_Tick()
    ads_action_tile(WUD_HDLG, _T("owt2")   , (CLIENTFUNC)WUD_Outside_2_Tick); 
    // Outside Wall Tick 3 - WUD_Outside_3_Tick()
    ads_action_tile(WUD_HDLG, _T("owt3")   , (CLIENTFUNC)WUD_Outside_3_Tick); 
    // Inside Wall Tick 3 - WUD_Inside_3_Tick()
    ads_action_tile(WUD_HDLG, _T("iwt3")   , (CLIENTFUNC)WUD_Inside_3_Tick); 
    // Inside Wall Tick 2 - WUD_Inside_2_Tick()
    ads_action_tile(WUD_HDLG, _T("iwt2")   , (CLIENTFUNC)WUD_Inside_2_Tick); 
    // Inside Wall Tick 1 - WUD_Inside_1_Tick()
    ads_action_tile(WUD_HDLG, _T("iwt1")   , (CLIENTFUNC)WUD_Inside_1_Tick); 
    // Outside Finish Tick - WUD_OutFinish()
    ads_action_tile(WUD_HDLG, _T("oflt")   , (CLIENTFUNC)WUD_OutFinish); 
    // Inside Finish Tick - WUD_InFinish()
    ads_action_tile(WUD_HDLG, _T("iflt")   , (CLIENTFUNC)WUD_InFinish); 
    // Method 1 - WUD_Method_1();
    ads_action_tile(WUD_HDLG, _T("m1")     , (CLIENTFUNC)WUD_Method_1); 
    // Method 2 - WUD_Method_2
    ads_action_tile(WUD_HDLG, _T("m2")     , (CLIENTFUNC)WUD_Method_2); 
    // Method 3 - WUD_Method 3
    ads_action_tile(WUD_HDLG, _T("m3")     , (CLIENTFUNC)WUD_Method_3); 
    // Method 4 - WUD_Method_4
    ads_action_tile(WUD_HDLG, _T("m4")     , (CLIENTFUNC)WUD_Method_4); 
    // Add Data - WUD_Add()
    ads_action_tile(WUD_HDLG, _T("add_dfs"), (CLIENTFUNC)WUD_Add); 
    // Insert Data - WUD_Ins()
    ads_action_tile(WUD_HDLG, _T("ins_dfs"), (CLIENTFUNC)WUD_Ins); 
    // Delete Data - WUD_Del()
    ads_action_tile(WUD_HDLG, _T("rem_dfs"), (CLIENTFUNC)WUD_Del); 
}

void CALLB WUD_ListBox(ads_callback_packet *cpkt)
{
    unsigned short Pos;
    struct WUD_DATA *CURR = NULL;

    WUD_ListPos = Pos = _ttoi(cpkt->value); 
    CURR = WUD_CurrentListBox(WUD_HEAD, Pos);
    WUD_DataDisplay(CURR);
    WUD_DrawImage();
}

struct WUD_DATA *WUD_CurrentListBox(struct WUD_DATA *HEAD, int No)
{
    int i;
    struct WUD_DATA *TMP = NULL;

    if (No == 0)
        return HEAD;
    else
    {
        TMP = HEAD;
        for(i = 0;i < No;i++)
            TMP = TMP->next;
        return TMP;
    } // else loop
}

void WUD_DataDisplay(struct WUD_DATA *TMP)
{
    TCHAR WallName[11] = _T(""); 
    TCHAR Out_1_Pick[4] = _T(""), Out_2_Pick[4] = _T(""), Out_3_Pick[4] = _T(""); 
    TCHAR In_1_Pick[4] = _T(""), In_2_Pick[4] = _T(""), In_3_Pick[4] = _T(""); 
    TCHAR Out_Finish[4] = _T(""), In_Finish[4] = _T(""); 

    // Edit Box Init
    _tcsncpy(WallName, TMP->UserWallList, 10); 
    ads_set_tile(WUD_HDLG, _T("wn"), WallName); 
    _tcscpy(WUD_WallTypeName, WallName); 

    _tcsncpy(Out_1_Pick, TMP->UserWallList + 11, 4); 
    ads_set_tile(WUD_HDLG, _T("owt1"), Out_1_Pick); 
    _tcscpy(WUD_Outside_1, Out_1_Pick); 

    _tcsncpy(Out_2_Pick, TMP->UserWallList + 15, 4); 
    ads_set_tile(WUD_HDLG, _T("owt2"), Out_2_Pick); 
    _tcscpy(WUD_Outside_2, Out_2_Pick); 

    _tcsncpy(Out_3_Pick, TMP->UserWallList + 19, 4); 
    ads_set_tile(WUD_HDLG, _T("owt3"), Out_3_Pick); 
    _tcscpy(WUD_Outside_3, Out_3_Pick); 

    _tcsncpy(In_1_Pick, TMP->UserWallList + 23, 4); 
    ads_set_tile(WUD_HDLG, _T("iwt1"), In_1_Pick); 
    _tcscpy(WUD_Inside_1, In_1_Pick); 

    _tcsncpy(In_2_Pick, TMP->UserWallList + 27, 4); 
    ads_set_tile(WUD_HDLG, _T("iwt2"), In_2_Pick); 
    _tcscpy(WUD_Inside_2, In_2_Pick); 

    _tcsncpy(In_3_Pick, TMP->UserWallList + 31, 4); 
    ads_set_tile(WUD_HDLG, _T("iwt3"), In_3_Pick); 
    _tcscpy(WUD_Inside_3, In_3_Pick); 

    _tcsncpy(Out_Finish, TMP->UserWallList + 35, 4); 
    ads_set_tile(WUD_HDLG, _T("oflt"), Out_Finish); 
    _tcscpy(WUD_OutFin, Out_Finish); 

    _tcsncpy(In_Finish, TMP->UserWallList + 39, 4); 
    ads_set_tile(WUD_HDLG, _T("iflt"), In_Finish); 
    _tcscpy(WUD_InFin, In_Finish); 
}

void CALLB WUD_WallName(ads_callback_packet *cpkt)
{
    TCHAR TMP[11] = _T(""); 

    _tcscpy(TMP, str_trim(cpkt->value)); 
    switch(_tcslen(TMP)) 
    {
        case 0 : _stprintf(WUD_WallTypeName, _T("          ")); break; 
        case 1 : _stprintf(WUD_WallTypeName, _T("%1s         "), TMP); break; 
        case 2 : _stprintf(WUD_WallTypeName, _T("%2s        "), TMP); break; 
        case 3 : _stprintf(WUD_WallTypeName, _T("%3s       "), TMP); break; 
        case 4 : _stprintf(WUD_WallTypeName, _T("%4s      "), TMP); break; 
        case 5 : _stprintf(WUD_WallTypeName, _T("%5s     "), TMP); break; 
        case 6 : _stprintf(WUD_WallTypeName, _T("%6s    "), TMP); break; 
        case 7 : _stprintf(WUD_WallTypeName, _T("%7s   "), TMP); break; 
        case 8 : _stprintf(WUD_WallTypeName, _T("%8s  "), TMP); break; 
        case 9 : _stprintf(WUD_WallTypeName, _T("%9s "), TMP); break; 
    }
    ads_set_tile(cpkt->dialog, _T("wn"), WUD_WallTypeName); 
    WUD_ListValueNew();
    WUD_ListBoxNew();
}

void CALLB WUD_Outside_1_Tick(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T(""); 

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value)); 
        switch(_tcslen(TMP)) 
        {
            case 0 : _stprintf(WUD_Outside_1, _T("   ")); break; 
            case 1 : _stprintf(WUD_Outside_1, _T("  %1s"), TMP); break; 
            case 2 : _stprintf(WUD_Outside_1, _T(" %2s"), TMP); break; 
            case 3 : _stprintf(WUD_Outside_1, _T("%3s"), TMP); break; 
        }
        ads_set_tile(cpkt->dialog, _T("owt1"), WUD_Outside_1); 
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Outside Tick Value.\n\nPlease correct Outside Tick Value.")); 
        ads_set_tile(cpkt->dialog, _T("owt1"), WUD_Outside_1); 
    }
}

void CALLB WUD_Outside_2_Tick(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T(""); 

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value)); 
        switch(_tcslen(TMP))
        {
            case 0 : _stprintf(WUD_Outside_2, _T("   ")); break; 
            case 1 : _stprintf(WUD_Outside_2, _T("  %1s"), TMP); break; 
            case 2 : _stprintf(WUD_Outside_2, _T(" %2s"), TMP); break; 
            case 3 : _stprintf(WUD_Outside_2, _T("%3s"), TMP); break; 
        }
        ads_set_tile(cpkt->dialog, _T("owt2"), WUD_Outside_2); 
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Outside Tick Value.\n\nPlease correct Outside Tick Value.")); 
        ads_set_tile(cpkt->dialog, _T("owt2"), WUD_Outside_2); 
    }
}

void CALLB WUD_Outside_3_Tick(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T(""); 

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value)); 
        switch(_tcslen(TMP)) 
        {
            case 0 : _stprintf(WUD_Outside_3, _T("   ")); break; 
            case 1 : _stprintf(WUD_Outside_3, _T("  %1s"), TMP); break; 
            case 2 : _stprintf(WUD_Outside_3, _T(" %2s"), TMP); break; 
            case 3 : _stprintf(WUD_Outside_3, _T("%3s"), TMP); break; 
        }
        ads_set_tile(cpkt->dialog, _T("owt3"), WUD_Outside_3); 
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Outside Tick Value.\n\nPlease correct Outside Tick Value.")); 
        ads_set_tile(cpkt->dialog, _T("owt3"), WUD_Outside_3); 
    }
}
void CALLB WUD_Inside_3_Tick(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T(""); 

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value)); 
        switch(_tcslen(TMP)) 
        {
            case 0 : _stprintf(WUD_Inside_3, _T("   ")); break; 
            case 1 : _stprintf(WUD_Inside_3, _T("  %1s"), TMP); break; 
            case 2 : _stprintf(WUD_Inside_3, _T(" %2s"), TMP); break; 
            case 3 : _stprintf(WUD_Inside_3, _T("%3s"), TMP); break; 
        }
        ads_set_tile(cpkt->dialog, _T("iwt3"), WUD_Inside_3); 
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Inside Tick Value.\n\nPlease correct Inside Tick Value.")); 
        ads_set_tile(cpkt->dialog, _T("iwt3"), WUD_Inside_3); 
    }
}
void CALLB WUD_Inside_2_Tick(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T(""); 

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value)); 
        switch(_tcslen(TMP)) 
        {
            case 0 : _stprintf(WUD_Inside_2, _T("   ")); break; 
            case 1 : _stprintf(WUD_Inside_2, _T("  %1s"), TMP); break; 
            case 2 : _stprintf(WUD_Inside_2, _T(" %2s"), TMP); break; 
            case 3 : _stprintf(WUD_Inside_2, _T("%3s"), TMP); break; 
        }
        ads_set_tile(cpkt->dialog, _T("iwt2"), WUD_Inside_2); 
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Inside Tick Value.\n\nPlease correct Inside Tick Value.")); 
        ads_set_tile(cpkt->dialog, _T("iwt2"), WUD_Inside_2); 
    }
}

void CALLB WUD_Inside_1_Tick(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T(""); 

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value)); 
        switch(_tcslen(TMP)) 
        {
            case 0 : _stprintf(WUD_Inside_1, _T("   ")); break; 
            case 1 : _stprintf(WUD_Inside_1, _T("  %1s"), TMP); break; 
            case 2 : _stprintf(WUD_Inside_1, _T(" %2s"), TMP); break; 
            case 3 : _stprintf(WUD_Inside_1, _T("%3s"), TMP); break; 
        }
        ads_set_tile(cpkt->dialog, _T("iwt1"), WUD_Inside_1); 
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Inside Tick Value.\n\nPlease correct Inside Tick Value.")); 
        ads_set_tile(cpkt->dialog, _T("iwt1"), WUD_Inside_1); 
    }
}

void CALLB WUD_OutFinish(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T(""); 

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value)); 
        switch(_tcslen(TMP)) 
        {
            case 0 : _stprintf(WUD_OutFin, _T("   ")); break;  
            case 1 : _stprintf(WUD_OutFin, _T("  %1s"), TMP); break;  
            case 2 : _stprintf(WUD_OutFin, _T(" %2s"), TMP); break;  
            case 3 : _stprintf(WUD_OutFin, _T("%3s"), TMP); break;  
        }
        ads_set_tile(cpkt->dialog, _T("oflt"), WUD_OutFin);  
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Outside Finish Tick Value.\n\nPlease correct Outside Finish Tick Value."));  
        ads_set_tile(cpkt->dialog, _T("oflt"), WUD_OutFin);  
    } 
}

void CALLB WUD_InFinish(ads_callback_packet *cpkt)
{
    int result;
    TCHAR TMP[4] = _T("");  

    result = TickValueCheck(cpkt->value);
    if (result == TRUE)
    {
        _tcscpy(TMP, str_trim(cpkt->value));  
        switch(_tcslen(TMP))  
        {
            case 0 : _stprintf(WUD_InFin, _T("   ")); break;  
            case 1 : _stprintf(WUD_InFin, _T("  %1s"), TMP); break;  
            case 2 : _stprintf(WUD_InFin, _T(" %2s"), TMP); break;  
            case 3 : _stprintf(WUD_InFin, _T("%3s"), TMP); break;  
        }
        ads_set_tile(cpkt->dialog, _T("iflt"), WUD_InFin);  
        WUD_ListValueNew();
        WUD_ListBoxNew();
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_alert(_T("Invalid Inside Finish Tick Value.\n\nPlease correct Inside Finish Tick Value."));  
        ads_set_tile(cpkt->dialog, _T("iflt"), WUD_InFin);  
    }
}

void CALLB WUD_Method_1(ads_callback_packet *cpkt)
{
    UserWallReplace();
    UserWallMethod = METHOD_1;
    ads_set_tile(cpkt->dialog, _T("m1"), ButtonON);  
    ads_set_tile(cpkt->dialog, _T("m2"), ButtonOFF);  
    ads_set_tile(cpkt->dialog, _T("m3"), ButtonOFF);  
    ads_set_tile(cpkt->dialog, _T("m4"), ButtonOFF);  
    WUD_DrawImage();
}

void CALLB WUD_Method_2(ads_callback_packet *cpkt)
{
    if (UserWallMethodCheck())
    {
        UserWallMethod = METHOD_2;
        ads_set_tile(cpkt->dialog, _T("m1"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m2"), ButtonON);  
        ads_set_tile(cpkt->dialog, _T("m3"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m4"), ButtonOFF);  
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_set_tile(cpkt->dialog, _T("m1"), ButtonON);  
        ads_set_tile(cpkt->dialog, _T("m2"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m3"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m4"), ButtonOFF);  
    }
}

void CALLB WUD_Method_3(ads_callback_packet *cpkt)
{
    if (UserWallMethodCheck())
    {
        UserWallMethod = METHOD_3;
        ads_set_tile(cpkt->dialog, _T("m1"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m2"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m3"), ButtonON);  
        ads_set_tile(cpkt->dialog, _T("m4"), ButtonOFF);  
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_set_tile(cpkt->dialog, _T("m1"), ButtonON);  
        ads_set_tile(cpkt->dialog, _T("m2"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m3"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m4"), ButtonOFF);  
    }
}

void CALLB WUD_Method_4(ads_callback_packet *cpkt)
{
    if (UserWallMethodCheck())
    {
        UserWallMethod = METHOD_4;
        ads_set_tile(cpkt->dialog, _T("m1"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m2"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m3"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m4"), ButtonON); 
        WUD_DrawImage();
    } // if loop
    else
    {
        ads_set_tile(cpkt->dialog, _T("m1"), ButtonON);  
        ads_set_tile(cpkt->dialog, _T("m2"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m3"), ButtonOFF);  
        ads_set_tile(cpkt->dialog, _T("m4"), ButtonOFF);  
    }
}

void CALLB WUD_Add(ads_callback_packet *cpkt)
{
    int i;
    struct WUD_DATA *TMP = NULL, *ADD = NULL;

    ADD = (struct WUD_DATA *) malloc(sizeof(struct WUD_DATA));
    _tcscpy(ADD->UserWallList, _T("                                            "));  
    for(i = 0;i < 10;i++) *(ADD->UserWallList + i) = *(WUD_WallTypeName + i);
    *(ADD->UserWallList + 10) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 11) = *(WUD_Outside_1 + i);
    *(ADD->UserWallList + 14) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 15) = *(WUD_Outside_2 + i);
    *(ADD->UserWallList + 18) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 19) = *(WUD_Outside_3 + i);
    *(ADD->UserWallList + 22) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 23) = *(WUD_Inside_1 + i);
    *(ADD->UserWallList + 26) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 27) = *(WUD_Inside_2 + i);
    *(ADD->UserWallList + 30) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 31) = *(WUD_Inside_3 + i);
    *(ADD->UserWallList + 34) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 35) = *(WUD_OutFin + i);
    *(ADD->UserWallList + 38) = _T(',');  
    for(i = 0;i < 3;i++) *(ADD->UserWallList + i + 39) = *(WUD_InFin + i);
    *(ADD->UserWallList + 42) = _T(',');  
    ADD->next = NULL;
    WUD_ListPos = 0;
    TMP = WUD_HEAD;
    while (TMP != NULL)
    {
        if (TMP->next == NULL) break;
        else TMP = TMP->next;
        WUD_ListPos++;
    }
    TMP->next = ADD;
    WUD_ListPos++;
    WUD_ListBoxNew();
}

void WUD_ListBoxNew(void)
{
    TCHAR No[4];  
    struct WUD_DATA *TMP = NULL;

    TMP = WUD_HEAD;
    ads_start_list(WUD_HDLG, _T("w_list"), LIST_NEW, 0);  
    while (TMP != NULL)
    {
        ads_add_list(TMP->UserWallList);
        TMP = TMP->next;
    }
    ads_end_list();
    _itot(WUD_ListPos, No, 10);  
    ads_set_tile(WUD_HDLG, _T("w_list"), No);  
}

void CALLB WUD_Ins(ads_callback_packet *cpkt)
{
    int i;
    struct WUD_DATA *INS = NULL, *TMP = NULL, *PREV = NULL, *NEXT = NULL;

    INS = (struct WUD_DATA *) malloc(sizeof(struct WUD_DATA));
    _tcscpy(INS->UserWallList, _T("                                            "));  
    for(i = 0;i < 10;i++) *(INS->UserWallList + i) = *(WUD_WallTypeName + i);
    *(INS->UserWallList + 10) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 11) = *(WUD_Outside_1 + i);
    *(INS->UserWallList + 14) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 15) = *(WUD_Outside_2 + i);
    *(INS->UserWallList + 18) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 19) = *(WUD_Outside_3 + i);
    *(INS->UserWallList + 22) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 23) = *(WUD_Inside_1 + i);
    *(INS->UserWallList + 26) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 27) = *(WUD_Inside_2 + i);
    *(INS->UserWallList + 30) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 31) = *(WUD_Inside_3 + i);
    *(INS->UserWallList + 34) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 35) = *(WUD_OutFin + i);
    *(INS->UserWallList + 38) = _T(',');  
    for(i = 0;i < 3;i++) *(INS->UserWallList + i + 39) = *(WUD_InFin + i);
    *(INS->UserWallList + 42) = _T(',');  
    INS->next = NULL;

    if (WUD_ListPos == 0)
    {
        TMP = WUD_HEAD;
        if (TMP->next == NULL) TMP->next = INS;
        else
        {
            PREV = TMP;
            TMP = TMP->next;
            NEXT = TMP;
            PREV->next = INS;
            INS->next = NEXT;
        } // else loop
    } // if loop
    else
    {
        TMP = WUD_HEAD;
        for(i = 0;i < WUD_ListPos;i++)
        {
            PREV = TMP;
            TMP = TMP->next;
            NEXT = TMP;
        }
        if(TMP->next == NULL) TMP->next = INS;
        else
        {
            PREV->next = INS;
            INS->next = NEXT;
        } // else loop
    } // else loop
    WUD_ListBoxNew();
}

void CALLB WUD_Del(ads_callback_packet *cpkt)
{
    int i;
    struct WUD_DATA *TMP = NULL, *CURR = NULL, *PREV = NULL, *NEXT = NULL;

    if (WUD_ListPos == 0)
    {
        TMP = WUD_HEAD;
        TMP = TMP->next;
        WUD_HEAD = TMP;
    } // if loop
    else
    {
        TMP = WUD_HEAD;
        for(i = 0;i < WUD_ListPos - 1;i++)
        {
            TMP = TMP->next;
            PREV = TMP;
        } // for loop
        CURR = TMP = TMP->next;
        if (CURR->next == NULL)
            PREV->next = NULL;
        else
        {
            NEXT = TMP->next;
            PREV->next = NEXT;
        } // else loop
    } // else loop
    WUD_ListBoxNew();
    WUD_DataDisplay(WUD_HEAD);
}


// WHD
void WHD_r13()
{
	WHD();
}
*/



/*------------------------------------------------------------------------*/
void init_data()
{
    switch(Whd_IN){
       case 0:
       case 2: Whd_TW=250.0;
               Whd_LW=100.0;
               Whd_RW=100.0;
               Whd_D=1;
               Whd_S=0;
               break;

       case 1: Whd_TW=350.0;
               Whd_LW=200.0;
               Whd_RW=100.0;
               Whd_D=1;
               Whd_S=0;
               break;

       case 3: Whd_TW=200.0;
               Whd_D=0;
               Whd_S=1;
               break;

       case 4: Whd_TW=150.0;
               Whd_D=0;
               Whd_S=1;									 
               break;

       case 5: Whd_TW=100.0;
               Whd_D=0;
               Whd_S=1;
               break;
   }
    if(Whd_P1==1) Whd_HA=45.0;
    else          Whd_HA=0.0;

    if(Whd_S==1)
       _stprintf(Whd_LM,_T("%s"),_T("Center"));  

    Whd_HS=cu_ltscl.resval.rreal;
    Whd_HP=cu_ltscl.resval.rreal;
}






int WHD(void)
{
   int dbstatus,i,dclid;
   ads_hdlg hdlg;
   TCHAR temp[15],type[15];  
   struct resbuf *rbp=NULL,*rbp1=NULL;
   TCHAR *key[]={ _T("double"),      _T("single"),      _T("total_width"), _T("left_width"),  
                 _T("right_width"), _T("left_margin"), _T("left_loc"),    _T("center_loc"),  
                 _T("right_loc"),   _T("hat_scale"),   _T("hat_angle"),   _T("hat_space"),  
                 _T("walh_name1"),  _T("walh_simage") };  

   CLIENTFUNC FunType[]={ whd_double,     whd_single,      whd_total_width,
                          whd_left_width, whd_right_width, whd_left_margin,
                          whd_left_loc,   whd_center_loc,  whd_right_loc,
                          whd_hat_scale,  whd_hat_angle,   whd_hat_space,
                          whd_name1,      whd_simage    };

  cpads_init();

  init_data();

  StandardWallType = USER_WallType;
  //[20120718]JGKang_C13(HATCH)레이어가 없을때 다운되는 현상 수정
  //if(_tcscmp(WhdLayer,_T("\0"))==0) // by ryu
  //{
	  TCHAR temp_WhdLayer[20]=_T("");
	  if(!Check_Layer(_T("C13"), temp_WhdLayer))
		 return RTERROR;
	  else
	  {
		  if( !isLayerExist(temp_WhdLayer) )
			  setLayer(temp_WhdLayer);
	  }
	  _tcscpy(WhdLayer, temp_WhdLayer);
	  //TCHAR temp_WhdLayer[20]=_T("");
	  //if(!Check_Layer(_T("C13"), temp_WhdLayer))
	  //{
		 // setlayer(_T("C13"), temp_WhdLayer);
	  //}
	  //
	  //_tcscpy(WhdLayer, temp_WhdLayer);
  //}
  
	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("whd.dcl"), str);
	if (ads_load_dialog(str, &dclid) != RTNORM)	{	// modify by iknow - 2003/01/07
//	if(ads_load_dialog(SearchDCLPath("whd.dcl"),&dclid)!=RTNORM){
//     _MSGTable(922);
//	   ads_printf(MsgBUF, "WHD.DCL");	//"\nCan't find 'WHD.DCL' file\n"
	   ads_printf(_T("\nCan't find 'WHD.DCL' file"));  
       cpads_reco();
       return RTERROR;
   }
   if(ads_new_dialog(_T("wallhat"), dclid,NULLCB,&hdlg) != RTNORM){  
//     _MSGTable(815);
//	   ads_fail(MsgBUF); //"Unable to initialize dialogue box called\n"
	   ads_fail(_T("Unable to initialize dialogue box called\n"));  
       ads_unload_dialog(dclid);
       cpads_reco();
       return RTERROR;
   }

   for(i=0;i<14;i++)
       ads_action_tile(hdlg,key[i],FunType[i]);
   ads_action_tile(hdlg,_T("whd_type"),(CLIENTFUNC)whd_type);  
   ads_action_tile(hdlg,_T("help"),(CLIENTFUNC)whd_help);  

   if(Whd_P1==1){  
      _stprintf(type,_T("CADP4(walh0%d)"),Whd_IN+1);  
      c_sld_image(hdlg,_T("hat_image"),type);  
   }
   if(Whd_P2==1){
      if(Whd_IN<3) _stprintf(type,_T("CADP4(walh0%d)"),Whd_IN+7);  
      else         _stprintf(type,_T("CADP4(walh%d)"),Whd_IN+7);  
      c_sld_image(hdlg,_T("hat_image"),type);  
   }
   if(Whd_ST==1){
      _stprintf(type,_T("CADP4(walh%d)"),Whd_IN+13);  
      c_sld_image(hdlg,_T("hat_image"),type);  
   }
   _itot(Whd_D,temp,10); ads_set_tile(hdlg,_T("double"),temp);  
   _itot(Whd_S,temp,10); ads_set_tile(hdlg,_T("single"),temp);  

   ads_rtos(Whd_TW,2,-1,temp);
   ads_set_tile(hdlg,_T("total_width"),temp);  

   if(Whd_D==1){
      ads_rtos(Whd_LW,2,-1,temp);
      ads_set_tile(hdlg,_T("left_width"),temp);  

      ads_rtos(Whd_RW,2,-1,temp);
      ads_set_tile(hdlg,_T("right_width"),temp);  
   }
   else{
      ads_mode_tile(hdlg,_T("left_width"), MODE_DISABLE);  
      ads_mode_tile(hdlg,_T("right_width"),MODE_DISABLE);  
   }

   if(Whd_D==1){
      Whd_L = 1;  Whd_C = 0;  Whd_R = 0;      ////Hadez
      _itot(Whd_L,temp,10); ads_set_tile(hdlg,_T("left_loc"),  temp);  
      _itot(Whd_C,temp,10); ads_set_tile(hdlg,_T("center_loc"),temp);  
      _itot(Whd_R,temp,10); ads_set_tile(hdlg,_T("right_loc"), temp);  
   }
   else{ 
      ads_mode_tile(hdlg,_T("left_loc"), MODE_DISABLE);  
      ads_mode_tile(hdlg,_T("right_loc"),MODE_DISABLE);  
      ads_set_tile(hdlg,_T("center_loc"),_T("1"));  
   }
   ////Hadez
	if(Whd_IN == 3 || Whd_IN == 4 || Whd_IN == 5)
	   _stprintf(Whd_LM,_T("%s"),_T("Center"));  
	else
		_stprintf(Whd_LM,_T("%s"),_T("Left"));//strcat(Whd_LM, "Left");     
   ads_set_tile(hdlg,_T("left_margin"),Whd_LM);   
   ////....  

   ads_rtos(Whd_HS,2,-1,temp);
   ads_set_tile(hdlg,_T("hat_scale"),temp);  

   ads_rtos(Whd_HA,2,-1,temp);
   ads_set_tile(hdlg,_T("hat_angle"),temp);  

   ads_rtos(Whd_HP,2,-1,temp);
   ads_set_tile(hdlg,_T("hat_space"),temp);  

   ads_set_tile(hdlg,_T("walh_name2"),WhdLayer);  

   pcolor = WhdColor;
   if(WhdColor==256){
      rbp=ads_tblsearch(_T("layer"),WhdLayer,0);  
      rbp1=assoc(rbp,COLORNUM_GC);
      pcolor=rbp1->resval.rint;
   }
   col_settile(hdlg, pcolor,_T("walh_simage"),_T("walh_stext"));
   if(WhdColor == 256)
      ads_set_tile(hdlg, _T("walh_stext"), _T("BYLAYER"));

   ads_start_dialog(hdlg,&dbstatus);
   if(dbstatus == 1)
      wall_hatch();
   else if(dbstatus == 2)
      whd_dcl(dclid);
   ads_unload_dialog(dclid);

   cpads_reco();
   ads_retvoid();
   return RTNORM;
}
/*------------------------------------------------------------------------*/

int whd_dcl(int dclid)
{
   int dbstatus,i;
   ads_hdlg hdlg;
   TCHAR key[5],type[15],temp[5];   


   if(ads_new_dialog(_T("wall_hatch"), dclid,NULLCB,&hdlg) != RTNORM){  
//     _MSGTable(815);
//	   ads_fail(MsgBUF); //"Unable to initialize dialogue box called\n"
	   ads_fail(_T("Unable to initialize dialogue box called\n"));  
       ads_unload_dialog(dclid);
       return RTERROR;
   }

   for(i=0;i<6;i++){
      _stprintf(key,_T("%d"),i);  
      if(Whd_P1==1)
          _stprintf(type,_T("CADP4(walh0%d)"),i+1);  
      if(Whd_P2==1) {
          if(i<3) _stprintf(type,_T("CADP4(walh0%d)"),7+i);  
          else    _stprintf(type,_T("CADP4(walh%d)"),7+i);  
      }
      if(Whd_ST==1)
          _stprintf(type,_T("CADP4(walh%d)"),13+i);  

      ads_action_tile(hdlg,key,whd_ic);
      c_sld_image(hdlg,key,type);
   }
   ads_action_tile(hdlg,_T("whd6"),whd_plan_1);  
   ads_action_tile(hdlg,_T("whd7"),whd_plan_2);  
   ads_action_tile(hdlg,_T("whd8"),whd_sect);  
   ads_mode_tile(hdlg,_T("whd6"),MODE_SETFOCUS);  

   ads_mode_tile(hdlg,_T("whd0"),MODE_SETFOCUS);  

   ////Hadez
   _itot(Whd_P1,temp,10); ads_set_tile(hdlg,_T("whd6"),temp);  
   _itot(Whd_P2,temp,10); ads_set_tile(hdlg,_T("whd7"),temp);  
   _itot(Whd_ST,temp,10); ads_set_tile(hdlg,_T("whd8"),temp);  
   ////....

   ads_start_dialog(hdlg,&dbstatus);
   if(dbstatus) WHD();

   return RTNORM;

}

void CALLB whd_type (ads_callback_packet *cpkt)
{
  ads_done_dialog(cpkt->dialog, 2); /* Hide maindialog */
}

void CALLB whd_help(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    int i;
    TCHAR *whd_sld_name[2]={_T("CADPH(whdh01)"),_T("CADPH(whdh02)")};  
 
    TCHAR *whd_sld_text[2]={_T("   Wall Hatch Draw"),  _T("     Result")};  

    sld_NUM=2;

    for(i=0;i<sld_NUM;i++){
        _stprintf(sld_NAME[i],_T("%s"),whd_sld_name[i]);  
        _stprintf(sld_TEXT[i],_T("%s"),whd_sld_text[i]);  
    }

    cadp_help(_T("WHD"),1);  
}
/*------------------------------------------------------------------------*/
void CALLB whd_ic(ads_callback_packet *cpkt)
{
    TCHAR whd_i[TILE_STR_LIMIT];  
    ads_get_attr_string(cpkt->tile, _T("key"), whd_i, TILE_STR_LIMIT);  
    Whd_IN = (short)_ttoi(whd_i);  

	// Eun code --------------------- 98.2.6
	// single 벽일때 center로 set.
    if(Whd_IN == 3 || Whd_IN == 4 || Whd_IN == 5)
		_stprintf(Whd_LM,_T("%s"),_T("Center"));  

    ads_done_dialog(cpkt->dialog,DLGOK);
}

/*------------------------------------------------------------------------*/
void CALLB whd_plan_1(ads_callback_packet *cpkt)
{
    short i;
    TCHAR key[5],type[15];  

    if(Whd_P1==0){
       for(i=0;i<6;i++){
          _stprintf(key,_T("%d"),i);  
          _stprintf(type,_T("CADP4(walh0%d)"),i+1);  
          c_sld_image(cpkt->dialog,key,_T(" "));  
          c_sld_image(cpkt->dialog,key,type);
       }
    }
    ads_mode_tile(cpkt->dialog,_T("whd0"),MODE_SETFOCUS);  

    Whd_P1=1;
    Whd_P2=0;
    Whd_ST=0;
}

/*------------------------------------------------------------------------*/
void CALLB whd_plan_2(ads_callback_packet *cpkt)
{
    short i;
    TCHAR key[5],type[15];  

    if(Whd_P2==0){
       for(i=0;i<6;i++){
          _stprintf(key,_T("%d"),i);  
          if(i<3) _stprintf(type,_T("CADP4(walh0%d)"),7+i);  
          else    _stprintf(type,_T("CADP4(walh%d)"),7+i);  
          c_sld_image(cpkt->dialog,key,_T(" "));  
          c_sld_image(cpkt->dialog,key,type);
       }
    }
    ads_mode_tile(cpkt->dialog,_T("whd0"),MODE_SETFOCUS);  

    Whd_P1=0;
    Whd_P2=1;
    Whd_ST=0;
}

/*------------------------------------------------------------------------*/
void CALLB whd_sect(ads_callback_packet *cpkt)
{
    short i;
    TCHAR key[5],type[15];  

    if(Whd_ST==0){
       for(i=0;i<6;i++){
          _stprintf(key,_T("%d"),i);  
          _stprintf(type,_T("CADP4(walh%d)"),13+i);  
          c_sld_image(cpkt->dialog,key,_T(" "));  
          c_sld_image(cpkt->dialog,key,type);
       }
    }
    ads_mode_tile(cpkt->dialog,_T("whd0"),MODE_SETFOCUS);  

    Whd_P1=0;
    Whd_P2=0;
    Whd_ST=1;
}

/*------------------------------------------------------------------------*/
void CALLB whd_double(ads_callback_packet *cpkt)
{
    Whd_D=1;
    Whd_S=0;

    ads_mode_tile(cpkt->dialog,_T("left_width"), MODE_ENABLE);  
    ads_mode_tile(cpkt->dialog,_T("right_width"),MODE_ENABLE);  
    ads_mode_tile(cpkt->dialog,_T("left_margin"),MODE_ENABLE);  
    ads_mode_tile(cpkt->dialog,_T("left_loc"),MODE_ENABLE);  
    ads_mode_tile(cpkt->dialog,_T("center_loc"),MODE_ENABLE);  
    ads_mode_tile(cpkt->dialog,_T("right_loc"),MODE_ENABLE);  

}

/*------------------------------------------------------------------------*/
void CALLB whd_single(ads_callback_packet *cpkt)
{
    TCHAR temp[5];  
	Whd_D=0;
    Whd_S=1;
    
    // Eun joung -------- start 97/6/13
	Whd_L=0;    Whd_C=1;    Whd_R=0;
	_stprintf(Whd_LM,_T("%s"),_T("Center"));  
    ads_set_tile(cpkt->dialog,_T("left_margin"),Whd_LM);  
    _itot(Whd_C,temp,10); ads_set_tile(cpkt->dialog,_T("center_loc"),temp);  
    // Eun joung -------- end 97/6/13
	
    ads_mode_tile(cpkt->dialog,_T("left_width"), MODE_DISABLE);  
    ads_mode_tile(cpkt->dialog,_T("right_width"),MODE_DISABLE);  
    ads_mode_tile(cpkt->dialog,_T("left_margin"),MODE_DISABLE);  
    ads_mode_tile(cpkt->dialog,_T("left_loc"),MODE_DISABLE);  
    ads_mode_tile(cpkt->dialog,_T("center_loc"),MODE_DISABLE);  
    ads_mode_tile(cpkt->dialog,_T("right_loc"),MODE_DISABLE);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_total_width(ads_callback_packet *cpkt)
{
    Whd_TW=_tstof(cpkt->value);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_left_width(ads_callback_packet *cpkt)
{
	TCHAR sbuf[100];  
	double value = _tstof(cpkt->value);  

	if (Whd_TW < (value + Whd_RW)) {
		ads_alert(_T("Invalid left width."));  

		_stprintf(sbuf, _T("%.0f"), Whd_LW);  
		ads_set_tile(cpkt->dialog, _T("left_width"), sbuf);  
		ads_mode_tile(cpkt->dialog, _T("left_width"), MODE_SETFOCUS);  
	}
	else {
		Whd_LW = value;

		Whd_TW = Whd_LW + Whd_RW;		
		_stprintf(sbuf, _T("%.0f"), Whd_TW);  
		ads_set_tile(cpkt->dialog, _T("total_width"), sbuf);  
	}
}

/*------------------------------------------------------------------------*/
void CALLB whd_right_width(ads_callback_packet *cpkt)
{
	TCHAR sbuf[100];  
	double value = _tstof(cpkt->value);

	if (Whd_TW < (Whd_LW + value)) {
		ads_alert(_T("Invalid right width."));  

		_stprintf(sbuf, _T("%.0f"), Whd_RW);  
		ads_set_tile(cpkt->dialog, _T("right_width"), sbuf);  
		ads_mode_tile(cpkt->dialog, _T("right_width"), MODE_SETFOCUS);  
	}
	else {
		Whd_RW = value;

		Whd_TW = Whd_LW + Whd_RW;
		_stprintf(sbuf, _T("%.0f"), Whd_TW);  
		ads_set_tile(cpkt->dialog, _T("total_width"), sbuf);  
	}
}

/*------------------------------------------------------------------------*/
void CALLB whd_left_margin(ads_callback_packet *cpkt)
{
    _stprintf(Whd_LM,_T("%s"),cpkt->value);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_left_loc(ads_callback_packet *cpkt)
{
    Whd_L=1;
    Whd_C=0;
    Whd_R=0;

    _stprintf(Whd_LM,_T("%s"),_T("Left"));  
    ads_set_tile(cpkt->dialog,_T("left_margin"),Whd_LM);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_center_loc(ads_callback_packet *cpkt)
{
    Whd_L=0;
    Whd_C=1;
    Whd_R=0;

    _stprintf(Whd_LM,_T("%s"),_T("Center"));  
    ads_set_tile(cpkt->dialog,_T("left_margin"),Whd_LM);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_right_loc(ads_callback_packet *cpkt)
{
    Whd_L=0;
    Whd_C=0;
    Whd_R=1;

    _stprintf(Whd_LM,_T("%s"),_T("Right"));  
    ads_set_tile(cpkt->dialog,_T("left_margin"),Whd_LM);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_hat_scale(ads_callback_packet *cpkt)
{
    Whd_HS=_tstof(cpkt->value);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_hat_angle(ads_callback_packet *cpkt)
{
    Whd_HA=_tstof(cpkt->value);  
}

/*------------------------------------------------------------------------*/
void CALLB whd_hat_space(ads_callback_packet *cpkt)
{
    Whd_HP=_tstof(cpkt->value);  
} 

/*------------------------------------------------------------------------*/
void CALLB whd_name1(ads_callback_packet *cpkt)
{
  get_layer(_T("LAYER"),WhdLayer,_T("S"));  
		if(_tcscmp(mValue, _T("-1")) == 0)	{	_tcscpy(mValue, _T("0"));	return;	}  
  //strcpy(WhdLayer,RET_HEAD->name);
  _tcscpy(WhdLayer, CommonTable[GetLayerPos].List);  
  ads_set_tile(cpkt->dialog,_T("walh_name2"),WhdLayer);  
	WhdColor = 256;
    rbp=ads_tblsearch(_T("layer"),WhdLayer,0);  
    rbp1=assoc(rbp,COLORNUM_GC);
    pcolor=rbp1->resval.rint;
    col_settile(cpkt->dialog, pcolor, _T("walh_simage"), _T("walh_stext"));  
    ads_set_tile(cpkt->dialog, _T("walh_stext"), _T("BYLAYER"));  
}

/*------------------------------------------------------------------------*/
void CALLB whd_simage(ads_callback_packet *cpkt)
{
//-- by iknow... 2007.3.22 --// acolordlg 에러 문제로 대체..
	int nColor = WhdColor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, WhdColor))
	{
		WhdColor = nColor;
		if (WhdColor==256)
		{
			pcolor = getLayerColor(WhdLayer);
			col_settile(cpkt->dialog, pcolor, _T("walh_simage"), _T("walh_stext")); 
			ads_set_tile(cpkt->dialog, _T("walh_stext"), _T("BYLAYER")); 
		}
		else
			col_settile(cpkt->dialog, WhdColor,_T("walh_simage"),_T("walh_stext")); 
	}
    //WhdColor = (short)acolordlg(WhdColor);
    //if(WhdColor == 256)
    //{
    //   rbp=ads_tblsearch(_T("layer"),WhdLayer,0);  
    //   rbp1=assoc(rbp,COLORNUM_GC);
    //   pcolor=rbp1->resval.rint;
    //   col_settile(cpkt->dialog, pcolor, _T("walh_simage"), _T("walh_stext"));  
    //   ads_set_tile(cpkt->dialog, _T("walh_stext"), _T("BYLAYER"));  
    //}
    //else
    //   col_settile(cpkt->dialog, WhdColor, _T("walh_simage"), _T("walh_stext"));  
}
