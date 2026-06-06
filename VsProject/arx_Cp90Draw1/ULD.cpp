#include "stdafx.h"
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "common.h"
//#include "CpMacro.h"
//#include "cvar.h"
//#include "swlock.h"

#include "uld.h"






//--------------------------------------------------------------------------------//
// 
// 	ULD(Urinal, Cubicle, Washbol Draw)			96. 7. 16
//												Last update By Eun , 96/11/ /
// -------------------------------------------------------------------------------//

void ULD()
{
	ads_printf(_T("\n>> Toilet Draw"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	cpads_init();
 
	VarGetString(_T("CLAYER"), uldtmp);	  		
//	strcpy(uldtmp, Get_Current_LayerName());// save current layer
    //check layer charactor
    if ( _tcsicmp(dt_Layer, _T("\0")) == 0 )  
        //strcpy(dt_Layer,setlayer("C11"));
		setlayer(_T("C11"), dt_Layer); // modified by lado    

    while(1)
    {
        if(!Rx_Uld())
        {
			set_var_char(_T("CLAYER"), uldtmp);  
            cpads_reco();
            ads_retvoid();
            return;
        }
    }
}


int Rx_Uld()
{
    int DBstatus, re;

    //-------------------------------------------------------------------------------------//

    TCHAR path[_MAX_PATH]; // added by lado   
	SearchDCLPath(_T("dtoil.dcl"), path); // added by lado   
    //if (ads_load_dialog ("dtoil.dcl", &Dcl_ID) != RTNORM)
	if (ads_load_dialog (path, &Dcl_ID) != RTNORM) // modified by lado
    {
        ads_fail(_T("\nUnable to load dialog box.")); //_MSGTable(817)    
        return 0;
    }

    if (ads_new_dialog(_T("dtoil"), Dcl_ID, NULLCB, &db_Dtoil) != RTNORM)    
    {
        ads_fail(_T("Unable to initialize dialogue box called \"dtoil\" \n"));   
        return 0; 
    }
    
    ads_action_tile(db_Dtoil, _T("accept"), uld_accept_OK); 
    ads_action_tile(db_Dtoil, _T("cancel"), uld_accept_CANCEL); 
    ads_action_tile(db_Dtoil, _T("washbowl"), (CLIENTFUNC)dtoil_washbowl); 
    ads_action_tile(db_Dtoil, _T("urinal"), (CLIENTFUNC)dtoil_urinal); 
    ads_action_tile(db_Dtoil, _T("cubicle"), (CLIENTFUNC)dtoil_cubicle); 
    ads_action_tile(db_Dtoil, _T("p_thk"), (CLIENTFUNC)p_thk); 
    ads_action_tile(db_Dtoil, _T("one"), (CLIENTFUNC)cub_one); 
    ads_action_tile(db_Dtoil, _T("two"), (CLIENTFUNC)cub_two); 
    ads_action_tile(db_Dtoil, _T("all"), (CLIENTFUNC)cub_all); 
    ads_action_tile(db_Dtoil, _T("non"), (CLIENTFUNC)cub_non); 
    ads_action_tile(db_Dtoil, _T("dtoil_lay"), (CLIENTFUNC)dtoil_layer); 
    ads_action_tile(db_Dtoil, _T("s_style"), (CLIENTFUNC)dtoil_style); 

//  Default setting DCL box
    ads_set_tile(db_Dtoil, _T("dtoil_lay_txt"), dt_Layer); 
    ads_set_tile(db_Dtoil, _T("p_thk"), editThick); 



    if (cubicFlag == 1)
        ads_set_tile(db_Dtoil, _T("non"), _T("1")); 
    else if (cubicFlag == 2)
        ads_set_tile(db_Dtoil, _T("one"), _T("1")); 
    else if (cubicFlag == 3)
        ads_set_tile(db_Dtoil, _T("two"), _T("1")); 
    else if (cubicFlag == 4)
        ads_set_tile(db_Dtoil, _T("all"), _T("1")); 
        
    //sld image setting
    Init_UldSld(db_Dtoil);
    
	if(uld_Flag==10 || uld_Flag==11 || uld_Flag==12)
	{
		ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_ENABLE); 
	}
	else
	{
		ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_DISABLE); 
	}

    ads_start_dialog(db_Dtoil, &DBstatus);
    ads_unload_dialog(Dcl_ID);

    if(DBstatus)        
    {
        re = get_dtoil(uld_Flag);
        if(!re)
           return 0;
    }
    else 
    {
        return 0;
    }
    return 1;
}
        
static void CALLB uld_accept_OK(ads_callback_packet* cpkt)
{
    ads_done_dialog(cpkt->dialog, DLGOK); 
}

static void CALLB uld_accept_CANCEL(ads_callback_packet* cpkt)
{
    ads_done_dialog(cpkt->dialog, DLGCANCEL); 
}


void CALLB dtoil_washbowl(ads_callback_packet* cpkt)
{
    ads_mode_tile(cpkt->dialog, _T("cu_box"), MODE_DISABLE); 
    ads_set_tile(cpkt->dialog, _T("washbowl"), _T("1")); 
    if(uld_Flag_s1==1)
    {
        uld_Flag = 1;
        uld_Flag_s = 1;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s0)"));  
    }
    else if(uld_Flag_s7==7)
    {
        uld_Flag = 7;
        uld_Flag_s = 7;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d0)"));  
    }
    else 
    {
        uld_Flag = 1;
        uld_Flag_s = 1;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s0)"));  
    }
}

static void CALLB dtoil_urinal(ads_callback_packet* cpkt)
{
    
    ads_mode_tile(cpkt->dialog, _T("cu_box"), MODE_DISABLE); 
    ads_set_tile(cpkt->dialog, _T("urinal"), _T("1")); 

    if(uld_Flag_s2==2)
    {
        uld_Flag = 2;
        uld_Flag_s = 2;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s1)"));  
    }
    else if(uld_Flag_s3==3)
    {
        uld_Flag = 3;
        uld_Flag_s = 3;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s2)"));   
    }
    else if(uld_Flag_s8==8)
    {
        uld_Flag = 8;
        uld_Flag_s = 8;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d1)"));   
    }
    else if(uld_Flag_s9==9)
    {
        uld_Flag = 9;
        uld_Flag_s = 9;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d2)"));   
    }
    else
    {
        uld_Flag = 2;
        uld_Flag_s = 2;
        c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s1)"));   
    }
}

void CALLB dtoil_cubicle(ads_callback_packet* cpkt)
{
	ads_mode_tile(cpkt->dialog, _T("cu_box"), MODE_ENABLE);  
    ads_set_tile(cpkt->dialog, _T("cubicle"), _T("1"));  

	switch(cubicle_flag)
	{
	case 4:
        uld_Flag = 4;
        uld_Flag_s = 4;
        switch(cubicFlag)
        {
        case 1 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s30)")); break;  
        case 2 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s31)")); break;  
        case 3 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s32)")); break;  
        default : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s33)")); break;  
		}
		break;
	case 5:
        uld_Flag = 5;
        uld_Flag_s = 5;
        switch(cubicFlag)
        {
        case 1 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s40)")); break;  
        case 2 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s41)")); break;  
        case 3 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s42)")); break;  
        default : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s43)")); break;  
        }
		break;
	case 6:
        uld_Flag = 6;
        uld_Flag_s = 6;
        switch(cubicFlag)
        {
        case 1 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s50)")); break; 
        case 2 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s51)")); break; 
        case 3 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s52)")); break; 
        default : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s53)")); break; 
        }
		break;
	case 10:
        uld_Flag = 10;
        uld_Flag_s = 10;
        switch(cubicFlag)
        {
        case 1 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d30)")); break; 
        case 2 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d31)")); break; 
        case 3 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d32)")); break; 
        default : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d33)")); break; 
        }
		break;
	case 11:
        uld_Flag = 11;
        uld_Flag_s = 11;
        switch(cubicFlag)
        {
        case 1 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d40)")); break; 
        case 2 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d41)")); break; 
        case 3 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d42)")); break; 
        default : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d43)")); break; 
        }
		break;
	case 12:
        uld_Flag = 12;
        uld_Flag_s = 12;
        switch(cubicFlag)
        {
        case 1 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d50)")); break; 
        case 2 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d51)")); break; 
        case 3 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d52)")); break; 
        default : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(d53)")); break; 
        }
		break;
	default:
        uld_Flag = 4;
        uld_Flag_s = 4;
        switch(cubicFlag)
        {
        case 1 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s30)")); break; 
        case 2 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s31)")); break; 
        case 3 : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s32)")); break; 
        default : c_sld_image(cpkt->dialog, _T("toil_img"), _T("CADP4(s33)")); break; 
		}
	}

	if(uld_Flag==10 || uld_Flag==11 || uld_Flag==12)
	{
		ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_ENABLE); 
	}
	else
	{
		ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_DISABLE); 
	}

}

void CALLB dtoil_layer(ads_callback_packet* cpkt)
{
    int re = get_layer_plus(_T("LAYER"), dt_Layer, _T("S")); 
//	if(re == kTrue)
    if(re == TRUE)
        _tcscpy(dt_Layer, CommonTable[GetLayerPos].List); 
    
    ads_set_tile(cpkt -> dialog, _T("dtoil_lay_txt"), dt_Layer); 
}

void CALLB p_thk(ads_callback_packet *cpkt)
{
    ads_get_tile(cpkt->dialog, _T("p_thk"), editThick, 10); 
    ads_set_tile(cpkt->dialog, _T("p_thk"), editThick); 
}

void CALLB cub_non(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    cubicFlag = 1;
    cubic_sld();
}

void CALLB cub_one(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    cubicFlag = 2;
    cubic_sld();
}

void CALLB cub_two(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    cubicFlag = 3;
    cubic_sld();
}

void CALLB cub_all(ads_callback_packet *cpkt)
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    cubicFlag = 4;  
    cubic_sld();
}

void Init_UldSld(ads_hdlg db_Dtoil)
{
    if(uld_Flag == 1)
    {
        ads_set_tile(db_Dtoil, _T("washbowl"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s0)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag == 2)
    {
        ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s1)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag == 3)
    {
        ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s2)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag==4 || uld_Flag==5 || uld_Flag==6)
        cubic_sld();
    else if(uld_Flag==7)
    {
        ads_set_tile(db_Dtoil, _T("washbowl"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d0)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag==8)
    {
        ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d1)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag==9)
    {
        ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d2)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag==10 || uld_Flag==11 || uld_Flag==12)
        cubic_sld();
        
    else if(uld_Flag==13)
    {
        ads_set_tile(db_Dtoil, _T("washbowl"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(e0)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag==14)
    {
        ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(e1)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
    else if(uld_Flag==15)
    {
        ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
        c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(e2)")); 
        ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
    }
}

void cubic_sld()
{
    ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_ENABLE); 
    ads_set_tile(db_Dtoil, _T("cubicle"), _T("1")); 
    if(uld_Flag == 4)
    {
        switch(cubicFlag)
        {
        case 1 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s30)")); break;  
        case 2 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s31)")); break;  
        case 3 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s32)")); break;  
        case 4 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s33)")); break;  
        }
    }
    else if(uld_Flag == 5)
    {
        switch(cubicFlag)
        {
        case 1 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s40)")); break;  
        case 2 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s41)")); break;  
        case 3 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s42)")); break;   
        case 4 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s43)")); break;  
        }
    }
    else if(uld_Flag == 6)
    {
        switch(cubicFlag)
        {
        case 1 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s50)")); break;  
        case 2 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s51)")); break;  
        case 3 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s52)")); break;  
        case 4: c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s53)")); break;  
        }
    }
    else if(uld_Flag == 10)
    {
        switch(cubicFlag)
        {
        case 1 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d30)")); break;  
        case 2 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d31)")); break;  
        case 3 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d32)")); break;  
        case 4 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d33)")); break;  
        }
    }
    else if(uld_Flag == 11)
    {
        switch(cubicFlag)
        {
        case 1 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d40)")); break;  
        case 2 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d41)")); break;  
        case 3 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d42)")); break;  
        case 4 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d43)")); break;  
        }
    }
    else if(uld_Flag == 12)
    {
        switch(cubicFlag)
        {
        case 1 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d50)")); break;  
        case 2 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d51)")); break;  
        case 3 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d52)")); break;  
        case 4 : c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d53)")); break;  
        }
    }

	// Eun code ------------ start 97/7/21
	if(uld_Flag==10 || uld_Flag==11 || uld_Flag==12)
	{
		ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_ENABLE);  
	}
	else
	{
		ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_DISABLE);  
	}
	// Eun code ------------ end 97/7/21

}

// Sub dialog control -----------------------------------------------//
void CALLB dtoil_style(ads_callback_packet* cpkt) 
{
	if(cpkt->value==NULL || cpkt->value[0]==EOS) return;

    int status;
    ads_hdlg db_Dtoil_sub;

    if (ads_new_dialog(_T("s_style"), Dcl_ID, NULLCB, &db_Dtoil_sub) != RTNORM)  
    {
        ads_fail(_T("Unalbe to intialize dialobue box called \"dtoil\" \n"));  
    }

    c_sld_image(db_Dtoil_sub, _T("s0"), _T("CADP4(s0)")); 
    c_sld_image(db_Dtoil_sub, _T("s1"), _T("CADP4(s1)")); 
    c_sld_image(db_Dtoil_sub, _T("s2"), _T("CADP4(s2)")); 
    c_sld_image(db_Dtoil_sub, _T("s3"), _T("CADP4(s3)")); 
    c_sld_image(db_Dtoil_sub, _T("s4"), _T("CADP4(s4)")); 
    c_sld_image(db_Dtoil_sub, _T("s5"), _T("CADP4(s5)")); 
    c_sld_image(db_Dtoil_sub, _T("d0"), _T("CADP4(d0)")); 
    c_sld_image(db_Dtoil_sub, _T("d1"), _T("CADP4(d1)")); 
    c_sld_image(db_Dtoil_sub, _T("d2"), _T("CADP4(d2)")); 
    c_sld_image(db_Dtoil_sub, _T("d3"), _T("CADP4(d3)")); 
    c_sld_image(db_Dtoil_sub, _T("d4"), _T("CADP4(d4)"));        
    c_sld_image(db_Dtoil_sub, _T("d5"), _T("CADP4(d5)")); 
    c_sld_image(db_Dtoil_sub, _T("e0"), _T("CADP4(e0)")); 
    c_sld_image(db_Dtoil_sub, _T("e1"), _T("CADP4(e1)")); 
    c_sld_image(db_Dtoil_sub, _T("e2"), _T("CADP4(e2)")); 
    
    ads_mode_tile(db_Dtoil_sub, bl_list[uld_Flag], MODE_FLIP);

    ads_action_tile(db_Dtoil_sub, _T("accept"), Sub_accept_OK); 
    ads_action_tile(db_Dtoil_sub, _T("cancel"), Sub_accept_Cancel); 
    ads_action_tile(db_Dtoil_sub, _T("s0"), (CLIENTFUNC)dtoil_select_sld_s0); 
    ads_action_tile(db_Dtoil_sub, _T("s1"), (CLIENTFUNC)dtoil_select_sld_s1); 
    ads_action_tile(db_Dtoil_sub, _T("s2"), (CLIENTFUNC)dtoil_select_sld_s2); 
    ads_action_tile(db_Dtoil_sub, _T("s3"), (CLIENTFUNC)dtoil_select_sld_s3); 
    ads_action_tile(db_Dtoil_sub, _T("s4"), (CLIENTFUNC)dtoil_select_sld_s4); 
    ads_action_tile(db_Dtoil_sub, _T("s5"), (CLIENTFUNC)dtoil_select_sld_s5); 
    ads_action_tile(db_Dtoil_sub, _T("d0"), (CLIENTFUNC)dtoil_select_sld_d0); 
    ads_action_tile(db_Dtoil_sub, _T("d1"), (CLIENTFUNC)dtoil_select_sld_d1); 
    ads_action_tile(db_Dtoil_sub, _T("d2"), (CLIENTFUNC)dtoil_select_sld_d2); 
    ads_action_tile(db_Dtoil_sub, _T("d3"), (CLIENTFUNC)dtoil_select_sld_d3); 
    ads_action_tile(db_Dtoil_sub, _T("d4"), (CLIENTFUNC)dtoil_select_sld_d4); 
    ads_action_tile(db_Dtoil_sub, _T("d5"), (CLIENTFUNC)dtoil_select_sld_d5); 
    ads_action_tile(db_Dtoil_sub, _T("e0"), (CLIENTFUNC)dtoil_select_sld_e0); 
    ads_action_tile(db_Dtoil_sub, _T("e1"), (CLIENTFUNC)dtoil_select_sld_e1); 
    ads_action_tile(db_Dtoil_sub, _T("e2"), (CLIENTFUNC)dtoil_select_sld_e2);  
    
    
    ads_start_dialog(db_Dtoil_sub, &status);    

//    if(cpkt->reason == CBR_DOUBLE_CLICK)
//        ads_done_dialog(db_Dtoil_sub, DLGOK);

    if(status)
    {
        uld_Flag = uld_Flag_s;

        if(uld_Flag == 1)
        {
            ads_set_tile(db_Dtoil, _T("washbowl"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s0)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag == 2)
        {
            ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s1)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag == 3)
        {
            ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(s2)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag==7)
        {
            ads_set_tile(db_Dtoil, _T("washbowl"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d0)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag==8)
        {
            ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d1)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag==9)
        {
            ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(d2)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag==13)
        {
            ads_set_tile(db_Dtoil, _T("washbowl"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(e0)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag==14)
        {
            ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(e1)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag==15)
        {
            ads_set_tile(db_Dtoil, _T("urinal"), _T("1")); 
            c_sld_image(db_Dtoil, _T("toil_img"), _T("CADP4(e2)")); 
            ads_mode_tile(db_Dtoil, _T("cu_box"), MODE_DISABLE); 
        }
        else if(uld_Flag==4 || uld_Flag==5 || uld_Flag==6 || uld_Flag==10 || uld_Flag==11 || uld_Flag==12)  
            cubic_sld();

		if(uld_Flag==10 || uld_Flag==11 || uld_Flag==12)
		{
			ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_ENABLE); 
		}
		else
		{
			ads_mode_tile(db_Dtoil, _T("p_thk"), MODE_DISABLE); 
		}

    }
}

static void CALLB Sub_accept_OK(ads_callback_packet* cpkt)
{
    ads_done_dialog(cpkt->dialog, DLGOK); 
}

static void CALLB Sub_accept_Cancel(ads_callback_packet* cpkt)
{
    ads_done_dialog(cpkt->dialog, DLGCANCEL); 
}


void CALLB dtoil_select_sld_s0(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 1) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 1;	
    uld_Flag_s1 = 1;
    ads_mode_tile(cpkt->dialog, _T("s0"), MODE_FLIP); 
    
}

void CALLB dtoil_select_sld_s1(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 2) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    
    uld_Flag_s = 2;	
    uld_Flag_s2 = 2;
    ads_mode_tile(cpkt->dialog, _T("s1"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_s2(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 3) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    
    uld_Flag_s = 3;	
    uld_Flag_s3 = 3;
    ads_mode_tile(cpkt->dialog, _T("s2"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_s3(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 4) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 4;	cubicle_flag = 4;
    uld_Flag_s4 = 4;
    ads_mode_tile(cpkt->dialog, _T("s3"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_s4(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 5) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 5;	cubicle_flag = 5;
    uld_Flag_s5 = 5;
    ads_mode_tile(cpkt->dialog, _T("s4"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_s5(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 6) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 6;	cubicle_flag = 6;
    uld_Flag_s6 = 6;
    ads_mode_tile(cpkt->dialog, _T("s5"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_d0(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 7) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 7;	
    uld_Flag_s7 = 7;
    ads_mode_tile(cpkt->dialog, _T("d0"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_d1(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 8) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    
    uld_Flag_s = 8;	
    uld_Flag_s8 = 8;
    ads_mode_tile(cpkt->dialog, _T("d1"), MODE_FLIP); 
    
}

void CALLB dtoil_select_sld_d2(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 9) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    
    uld_Flag_s = 9;	
    uld_Flag_s9 = 9;
    ads_mode_tile(cpkt->dialog, _T("d2"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_d3(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 10) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 10;  cubicle_flag = 10;
    uld_Flag_s10 = 10;
    ads_mode_tile(cpkt->dialog, _T("d3"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_d4(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 11) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 11;  cubicle_flag = 11;
    uld_Flag_s11 = 11;
    ads_mode_tile(cpkt->dialog, _T("d4"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_d5(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 12) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 12;	cubicle_flag = 12;
    uld_Flag_s12 = 12;
    ads_mode_tile(cpkt->dialog, _T("d5"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_e0(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 13) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 13; 
    uld_Flag_s13 = 13;
    ads_mode_tile(cpkt->dialog, _T("e0"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_e1(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 14) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 14;  
    uld_Flag_s14 = 14;
    ads_mode_tile(cpkt->dialog, _T("e1"), MODE_FLIP); 
}

void CALLB dtoil_select_sld_e2(ads_callback_packet* cpkt)
{
    if (uld_Flag_s != 15) ads_mode_tile(cpkt->dialog, bl_list[uld_Flag_s], MODE_FLIP);
    uld_Flag_s = 15;  
    uld_Flag_s15 = 15;
    ads_mode_tile(cpkt->dialog, _T("e2"), MODE_FLIP); 
}


// Draw Main Function ----------------------------------------------------------------//
int get_dtoil(int uld_Flag)
{
    int stat, stat2;
    ads_point pt1, pt2;
    struct resbuf osm;
    TCHAR File[2048], tmp;  

    ads_getvar(_T("osmode"), &osm); 
    set_var_int(_T("orthomode"), 1); 
    
    stat = RTNORM;
    while (stat)
    {
        set_var_int(_T("osmode"), 32); 
        //_MSGTable(431);
		//stat = ads_getpoint(NULL, MsgBUF, pt1); //Enter first point [1.P] <*INT*> : 
		stat = GetPoint(NULL, _T("\n시작점: "), pt1); 
        if(stat == RTNONE)		{	return 1;	}
		else if(stat != RTNORM)	{	return 0;	}
        else if(stat==RTNORM)
        {
            //_MSGTable(679);
			//if((stat2 = ads_getpoint(pt1, MsgBUF, pt2)) != RTNORM) //Enter second point [2.P] <*INT*>
			if((stat2 = GetPoint(pt1, _T("\n다음점: "), pt2)) != RTNORM) 
            {
                return 0;
            }
        
            set_var_int(_T("osmode"), 0); 
            set_var_int(_T("blipmode"), 0); 

            switch(uld_Flag)
            {
                case 1  : _tcscpy(bname, _T("1p-t117.dwg"));     break; 
                case 2  : _tcscpy(bname, _T("1p-t206.dwg"));     break; 
                case 3  : _tcscpy(bname, _T("1p-t205.dwg"));     break; 
                case 4  : _tcscpy(bname, _T("1p-t214.dwg"));     break; 
                case 5  : _tcscpy(bname, _T("1p-t211.dwg"));     break; 
                case 6  : _tcscpy(bname, _T("1p-t204.dwg"));     break; 
                case 7  : _tcscpy(bname, _T("2p-t117.dwg"));     break; 
                case 8  : _tcscpy(bname, _T("2p-t206.dwg"));     break; 
                case 9  : _tcscpy(bname, _T("2p-t205.dwg"));     break; 
                case 10 : _tcscpy(bname, _T("2p-t214.dwg"));     break; 
                case 11 : _tcscpy(bname, _T("2p-t211.dwg"));     break; 
                case 12 : _tcscpy(bname, _T("2p-t204.dwg"));     break; 
                case 13 : _tcscpy(bname, _T("2e-t111.dwg"));     break; 
                case 14 : _tcscpy(bname, _T("2e-t201.dwg"));     break; 
                default : _tcscpy(bname, _T("2e-t203.dwg"));     break; 
            }

        
            // alternative source file     
            
            //sprintf(File, "%s\\libr\\toil\\", acpxLocation());
			_stprintf(File, _T("%s\\toil\\"), acpxLocation(9)); 
            _tcscat(File, bname); 

            tmp = dtoil_key[1];
            if(uld_Flag==4 || uld_Flag==5 || uld_Flag==6 || uld_Flag==10 || uld_Flag==11 || uld_Flag==12)
                cubicle(File, pt1, pt2);
            else    
                toilet(File, pt1, pt2);
            set_var_int(_T("blipmode"), 1); 
        }// else if end
    } //while loop end
    set_var_int(_T("osmode"), osm.resval.rint); 
    
    //return user layer

    return 1;
}

// Washbowl and Urinal draw -----------------------------------------//
void toilet(TCHAR *File, ads_point pt1, ads_point pt2)   //if dtoil_key is 0, 1, 2    
{
    TCHAR intv[10];  
    ads_point pt3, pti;
    ads_real ang, ang1, ang2, angi, ds, dist;
    ads_real nf_R;
    int i, ag, nf, ret, aline_flag = 0;  
    TCHAR string[20], pmt[100];  
    TCHAR str = dtoil_key[1];  

    //change target layer
    set_var_char(_T("CLAYER"), dt_Layer);


    ang = ads_angle(pt1, pt2);
    dist = ads_distance(pt1, pt2);
    
	if(uld_Flag==1 || uld_Flag==7)   
    {
        //ads_getpoint(pt1, "\n>> Direction point [3.P] : ", pt3); //_MSGTable(312)
		GetPoint(pt1, _T("\n방향: "), pt3);  
        ang1 = ads_angle(pt1, pt3);
    }
    else if(uld_Flag==4 || uld_Flag==5 || uld_Flag==6 || uld_Flag==10 || uld_Flag==11 || uld_Flag==12) 
    {
        //ads_getpoint(pt1, "\n>> Direction point [3.P] : ", pt3);//_MSGTable(312)
		GetPoint(pt1, _T("\n방향: "), pt3);  
        ang1 = ads_angle(pt1, pt3);
    }
    
	//
	if(uld_Flag==1 || uld_Flag==7 || uld_Flag==13)   
        _tcscpy(string, _T("Washbowl"));  
    else if(uld_Flag==2 || uld_Flag==3 || uld_Flag==8 || uld_Flag==9 || uld_Flag==14 || uld_Flag==15)
        _tcscpy(string, _T("Urinals"));  
	//sprintf(pmt, "\n>> If you press Enter or space bar, Aline between %s/ Width <700 ~ 900> : ", string);
	_stprintf(pmt, _T("\n%s 사이의 폭 <700~900>: "), string);  
    if ((ret = ads_getreal(pmt, &ds)) != RTNORM)
	{
        if (ret == RTNONE)	{	aline_flag = 0;	}
        else									
        {
            //ads_printf("\n>> Error input width between %s", string);
            return;
        }
	}
	else	{	aline_flag = 1;	}
    if(aline_flag == 1)
	{
		if (700 < ds || 900 < ds)
		{
			//ads_printf("\n>> limits of Width between %s is 700 ~ 900mm.", string);
			ads_printf(_T("\n<*ERROR*> %s 사이의 폭은 700~900mm이어야 합니다."), string);   
			if(700 > ds)	{	ds = 700;	}
			if(ds > 900)	{	ds = 900;	}
		}
	}
    
	//
    if(uld_Flag==1 || uld_Flag==7)
    {
        ang2 = pwash(pt1, pt2, ang, ang1);
    }
    else if(uld_Flag==13)
    {
        ewash(pt1, pt2, ang1);
    }
	else if(uld_Flag==2)	//-- by iknow... 2003.09.17 --//
	{
		ang2 = ang;
		ang1 = ang + DTR(90);
	}
    if(aline_flag == 1)
		{	nf_R = (1 +((dist - 900)/ds));	}
	else
		{	nf_R = (1 +((dist - 900)/700));	}
    nf = (int)nf_R;
    
	if (nf <= 1)
    {
        ads_polar(pt1, ang, (dist/2), pti);
		ads_polar(pti, ang1, 540/2, pti);
        ds = 0;
    }   
    else
    {   
        if(aline_flag == 0)	{	ds = ((dist-900) / (nf-1));	}
        ads_polar(pt1, ang, 450, pti);
		ads_polar(pti, ang1, 540/2, pti);
    }
    if (ds > (900.0))
    {
        //ads_printf("\n>> Width between Washbowls be over limits 900mm.");
		ads_printf(_T("\n<*ERROR*> Washbowls 사이의 폭은 900mm 이상이어야 합니다.."));  
        ds = (900.0);
        ads_polar(pt1, ang, ((dist-(900*(nf-1)))/2), pti);
    }
    if (ang2)
    {
        angi = ang2;
    }
    else
    {
        angi = ang;
    }
     
	if(uld_Flag==13)	
	{
		ads_polar(pt1, ang+DTR(90), 330, pti);
		ads_polar(pti, ang1, ds/2, pti);
	}

	for (i = 0; i < nf; i++)
    {
        ag = (int)RTD(angi);
		com_rtstart(ag, 0, 0, 0, 0, 0);
        ads_command(RTSTR, _T("insert"), RTSTR, File, RTPOINT, pti, RTSTR, _T(""), RTSTR, _T(""),  
                    RTSTR_S, s1, RTNONE); 
		com_rtsend();
        ads_polar(pti, ang, ds, pti);
    }
    ads_rtos(ds, 2, -1, intv);
}


// Washbowl plan type  draw ----------------------------------------//
ads_real pwash(ads_point pt1, ads_point pt2, ads_real ang, ads_real ang1)
{
    ads_point pt3, pt4, pt5, pt6;
    ads_real png2;
    TCHAR tmp;  

    if ((ang1 > ang) && (ang1 < (ang + DTR(180))))
        png2 = ang + DTR(90);
    else
    {
//-- by iknow... 2003.09.17 --//	270 에서 위치가 틀력지는 버그 수정.
		if (ang == DTR(270) && ang1 == DTR(180))
			png2 = ang - DTR(90);
		else if (ang >= DTR(270))	png2 = ang + DTR(90);
//		if (ang >= DTR(270))        png2 = ang + DTR(90);
        else                        png2 = ang - DTR(90);
    }

    ads_polar(pt2, png2, 540, pt3);
    ads_polar(pt1, png2, 540, pt4);
    ads_polar(pt1, png2, 15, pt5);
    ads_polar(pt2, png2, 15, pt6);

    ads_command(RTSTR, _T("pline"), RTPOINT, pt1, RTPOINT, pt2, RTPOINT, pt3,  
                RTPOINT, pt4, RTSTR, _T("c"), RTNONE);  
    
    tmp = dtoil_key[0];
    if (tmp == _T('d'))  
        ads_command(RTSTR, _T("line"), RTPOINT, pt5, RTPOINT, pt6, RTSTR, _T(""), RTNONE);  
    return png2;
}

// Washbowl elevation type  draw ----------------------------------------//
void ewash(ads_point pt1, ads_point pt2, ads_real ang1)
{
    ads_point pt3, pt4, pt5, pt6, pt7, pt8;
    
    ads_polar(pt1, (ang1 + DTR(90)), 610, pt3);
    ads_polar(pt2, (ang1 + DTR(90)), 610, pt4);
    ads_polar(pt4, (ang1 + DTR(90)), 170, pt5);
    ads_polar(pt3, (ang1 + DTR(90)), 170, pt6);
    ads_polar(pt3, (ang1 + DTR(90)), 120, pt7);
    ads_polar(pt4, (ang1 + DTR(90)), 120, pt8);

    ads_command(RTSTR, _T("pline"), RTPOINT, pt3, RTPOINT, pt4, RTPOINT, pt5,  
                RTPOINT, pt6, RTSTR, _T("C"), RTNONE);  
    ads_command(RTSTR, _T("line"), RTPOINT, pt7, RTPOINT, pt8, RTSTR, _T(""), RTNONE);  
}


// Toilet cubicle units draw -----------------------------------//
void cubicle(TCHAR *File, ads_point pt1, ads_point pt2)  
{
    TCHAR dsv[10];  
    TCHAR dis2v[10], pmt[100];  
    int stat3, nf, aline_flag = 0;
    ads_point pt3;
    ads_real ang, ang1, ang2, ang3, ang4, ang5, ang6, ds, dis1, dis2, angle;

    //change target layer
    set_var_char(_T("CLAYER"), dt_Layer);  
   
	//sprintf(pmt, "\n>> Direction point[3.P] <1200> : "); //_MSGTable(431)
	_stprintf(pmt, _T("\n방향 <1200>: "));  
    if ((stat3 = GetPoint(pt1,pmt, pt3)) != RTNORM)
    {
        if (stat3 == RTNONE)
        {
            angle = ads_angle(pt1, pt2);
            ads_polar(pt1, angle + DTR(90), 1200, pt3);
        }
        else
        {
            //ads_printf("\n>> Direction point failed get point , %d", stat3);
            return;
        }
    }
	//sprintf(pmt, "\n>> If you press Enter or space bar, Aline between cubicles/ Width <600 ~ 1050> : ");
	_stprintf(pmt, _T("\nCubicle 사이의 폭 <600~1050>: "));  
    if ((stat3 = ads_getreal(pmt, &ds)) != RTNORM)
	{
        if (stat3 == RTNONE)	{	aline_flag = 0;	}
        else									
        {
            //ads_printf("\n>> Error input width between cubicles");
            return;
        }
	}
	else	{	aline_flag = 1;	}
	dis1 = ads_distance(pt1, pt2);


	if(aline_flag == 1)	{	nf = (int)(dis1 / ds);	}
	else 				{	nf = (int)(dis1 / 850);	ds = (dis1 / nf);	}
    
    if ((nf >1 ) && (ds < 600 || ds > 1050))
    {
        //ads_printf("\n>> limits of Width between cubicles is 600 ~ 1050mm.");
		ads_printf(_T("\n<*ERROR*> Cubicles 사이의 limits of Width between cubicles is 600 ~ 1050mm."));  
        if(ds < 600)	{	ds = 600;	}
        if(ds > 1050)	{	ds = 1050;	}
    }
	
    ang = ads_angle(pt1, pt2);
    ang1 = ads_angle(pt1, pt3);
    ang2 = ads_angle(pt2, pt1);
    ang3 = ads_angle(pt3, pt1);
    dis2 = ads_distance(pt1, pt3);
	
	if(ds <= 0 || nf <= 0 || dis2> dis1)	
	{
		//ads_printf("\n Width between cubicles is very large. \n");
		ads_printf(_T("\n<*ERROR*> Cubicles 사이의 폭이 너무 큽니다."));  
		return;
	}
 
	ads_rtos(ds, 2, -1, dsv);
    ads_rtos(dis2, 2, -1, dis2v);
    //ads_printf("\n>> Cubicle unit size is %s X %s :", dsv, dis2v);
	ads_printf(_T("\nCubicle 크기 %s X %s: "), dsv, dis2v);  

	//
    if (dis1<850 || dis2 < 1050)
    {
        //_MSGTable(293);
		//ads_printf(MsgBUF);// Cubicle unit size must larger than 850 x 1050mm.
		ads_printf(_T("\n<*ERROR*> Cubicle 크기는 850mm X 1050mm보다 커야 합니다."));  
        return;
    }
    if (dis2 >= 1200)
    {
        if (((RTD(ang3)-RTD(ang2)) == -90.0) || ((RTD(ang3)-RTD(ang2)) == 270.0))
        {
            ang4 = (ang2 - DTR(30));
            ang5 = (ang2 - DTR(15));
            ang6 = (ang4 + DTR(90));
        }
        else
        {
            ang4 = ang2 + DTR(30);
            ang5 = ang2 + DTR(15);
            ang6 = ang4 - DTR(90);
        }

    }

    //tmp = dtoil_key[0];
    if (uld_Flag==4 || uld_Flag==5 || uld_Flag==6)
        cubic_simple(File, pt1, pt2, pt3, nf, ds, ang, ang1, ang4, ang5, dis2);
    else 
        cubic_detail(File, pt1, pt3, nf, ds, ang, ang1, ang2, ang3, ang4, ang5, dis2, pt2, ang6);
}

// Toilet cubicle style - simple draw ------------------------------//
void cubic_simple(TCHAR *File, ads_point pt1, ads_point pt2, ads_point pt3, int nf,    
             ads_real ds, ads_real ang, ads_real ang1, ads_real ang4, 
             ads_real ang5, ads_real dis2)
{
    ads_point ptf, ptt, pti, pt4, pt5, pt6, pt7, pt8, pt9, ptksr;
    int i, k, ag;
    ads_real dd;


	//ptf[0] = pt1[0];    ptf[1] = pt1[1];
    //ptt[0] = pt3[0];    ptt[1] = pt3[1];
    Cpoint(ptf, pt1);
    Cpoint(ptt, pt3);

	if(cubicFlag==2 || cubicFlag==4)
        ads_command(RTSTR, _T("line"), RTPOINT, ptf, RTPOINT, ptt, RTSTR, _T(""), RTNONE);  
    
	//----------------------
	for ( i = 0; i < (nf-1) ; i++)  
    {
		ads_polar(ptf, ang, ds, pt4);
		ads_polar(pt4, ang1, dis2, pt5);
        ads_command(RTSTR, _T("line"), RTPOINT, pt4, RTPOINT, pt5, RTSTR, _T(""), RTNONE);  
		ads_polar(ptf, ang, ds, ptf);
    } 
	if(nf == 1)
	{
		ads_polar(ptf, ang, ds, pt4);
		ads_polar(pt4, ang1, dis2, pt5);
        //ads_command(RTSTR, "line", RTPOINT, pt4, RTPOINT, pt5, RTSTR, "", RTNONE);
		ads_polar(ptf, ang, ds, ptf);
	}
    //-----------------------
    
	ads_polar(ptt, ang, (ds-650), pt6);
    ads_polar(pt6, ang, 550, pt7);
    ads_polar(pt7, ang4, 550, pt8);
    ads_polar(pt7, ang5, 550, pt9);

    k = 0;
    
    for (i=0; i < nf; i++)
    {
        k += 1;
        ads_command(RTSTR, _T("line"), RTPOINT, ptt, RTPOINT, pt6, RTSTR, _T(""), RTNONE); 
        ads_command(RTSTR, _T("line"), RTPOINT, pt7, RTPOINT, pt8, RTSTR, _T(""), RTNONE); 
        ads_command(RTSTR, _T("arc"), RTPOINT, pt8, RTPOINT, pt9, RTPOINT, pt6, RTNONE); 
        
        if (k == 1) dd = ds - 100;
        else dd = ds;

        ads_polar(ptt, ang, dd, ptt);
        ads_polar(pt6, ang, ds, pt6);
        ads_polar(pt7, ang, ds, pt7);
        ads_polar(pt8, ang, ds, pt8);
        ads_polar(pt9, ang, ds, pt9);
    } 

	/////////////////////////////////////////////////
	if(nf == 1)
	{
		int t;
		t = (int)(ds / dis2);
		t = (int)(dis2 * t);
		t = (int)(ds - t);

		ads_polar(ptt, ang, t, ptksr);
	}
	else
		ads_polar(pt5, ang, ds, ptksr); //ads_polar(pt2, ang1, dis2, ptksr);
	/////////////////////////////////////////////////
    
	ads_command(RTSTR, _T("line"), RTPOINT, ptt, RTPOINT, ptksr, RTSTR, _T(""), RTNONE); 
	
    if(cubicFlag==3 || cubicFlag==4)
        ads_command(RTSTR, _T("line"), RTPOINT, pt2, RTPOINT, ptksr, RTSTR, _T(""), RTNONE); 
	
    for (i=0; i < nf; i++)
    {
        ads_polar(pt1, ang, (ds/2), pti);
        ag = (int)RTD(ang1) + 90;

		com_rtstart(ag, 0, 0, 0, 0, 0);
       ads_command(RTSTR, _T("insert"), RTSTR, File, RTPOINT, pti, RTSTR, _T("") ,RTSTR, _T(""), 
                    RTSTR_S, s1, RTNONE);
		com_rtsend();
        ads_polar(pt1, ang, ds, pt1);
    }
}

//Toilet cubicle style - detail draw -------------------------------//
void cubic_detail(TCHAR *File, ads_point pt1, ads_point pt3, int nf, ads_real ds, 
             ads_real ang, ads_real ang1, ads_real ang2, ads_real ang3,
             ads_real ang4, ads_real ang5, ads_real dis2, ads_point pt2,
             ads_real ang6)
{
    ads_point ptf, ptt, pt4, pt41, pt42, pt43, pt44, pt6, pt7, ptc, pt8, pt9,
              p31, p61, pc1, p81, p82, p, pk1, pk2, pti, st;
    ads_real dd, ag, thk;
    ads_name copyss;
    int i, k;
/**/
    //ptf[0] = pt1[0];    ptf[1] = pt1[1];
    //ptt[0] = pt3[0];    ptt[1] = pt3[1];
    Cpoint(ptf, pt1);
    Cpoint(ptt, pt3);

    thk = _tstof(editThick);
    //-----------------------
    for ( i=0; i < (nf-1); i++)
    {
        ads_polar(ptf, ang, ds, pt4);
        ads_polar(pt4, ang2, (thk/2.0), pt41);
        ads_polar(pt41, ang1, (dis2-thk), pt42);
        ads_polar(pt42, ang, thk, pt43);
        ads_polar(pt43, ang3, (dis2-thk), pt44);

        ads_command(RTSTR, _T("pline"), RTPOINT, pt41, RTPOINT, pt42, RTPOINT, pt43, 
                    RTPOINT, pt44, RTSTR, _T("C"), RTNONE); 
        ads_entlast(copyss);
        ads_polar(ptf, ang, ds, ptf);
    }
	if(nf == 1)
	{
        ads_polar(ptf, ang, ds, pt4);
        ads_polar(pt4, ang2, (thk/2.0), pt41);
        ads_polar(pt41, ang1, (dis2-thk), pt42);
        ads_polar(pt42, ang, thk, pt43);
        ads_polar(pt43, ang3, (dis2-thk), pt44);

        //ads_command(RTSTR, "pline", RTPOINT, pt41, RTPOINT, pt42, RTPOINT, pt43,
        //            RTPOINT, pt44, RTSTR, "C", RTNONE);
        //ads_entlast(copyss);
        ads_polar(ptf, ang, ds, ptf);
	}
    //-----------------------
    if(cubicFlag==0 || cubicFlag==4)
        ads_command(RTSTR, _T("copy"), RTENAME, copyss, RTSTR, _T(""), RTPOINT, pt41, RTPOINT, pt1, RTNONE); 
    if(cubicFlag==3 || cubicFlag==4)
        ads_command(RTSTR, _T("copy"), RTENAME, copyss, RTSTR, _T(""), RTPOINT, pt44, RTPOINT, pt2, RTNONE); 

    ads_polar(ptt, ang, ds-650, pt6);
    ads_polar(pt6, ang, 550, pt7);
    if (dis2 >= 1200) ads_polar(pt7, ang3, thk, ptc);
    else
    {
        //ptc[0] = pt7[0];        ptc[1] = pt7[1];
	    Cpoint(ptc, pt7);
    }
    ads_polar(ptc, ang4, 550, pt8);
    ads_polar(ptc, ang5, 550, pt9);

    k = 0;
    for(i=0; i < nf; i++)
    {
        k += 1;
        ads_polar(ptt, ang3, thk, p31);
        ads_polar(pt6, ang3, thk, p61);
        if (dis2 >= 1200)
        {
            //pc1[0] = p61[0];    pc1[1] = p61[1];
		    Cpoint(pc1, p61);
        }
        else
        {
            //pc1[0] = pt6[0];    pc1[1] = pt6[1];
		    Cpoint(pc1, pt6);
        }
        ads_polar(pt8, ang6, thk, p81);
        ads_polar(ptc, ang6, thk, p82);
        
        ads_command(RTSTR, _T("pline"), RTPOINT, ptt, RTPOINT, pt6, RTPOINT, p61, 
                    RTPOINT, p31, RTSTR, _T("C"), RTNONE); 
        ads_command(RTSTR, _T("pline"), RTPOINT, ptc, RTPOINT, pt8, RTPOINT, p81, RTPOINT, p82, RTSTR, _T("C"), RTNONE); 
        ads_command(RTSTR, _T("arc"), RTPOINT, p81, RTPOINT, pt9, RTPOINT, pc1, RTNONE); 

        if (k==1)       dd = ds - 100;
        else            dd = ds;
        
        Cpoint(st, ptc);
		ads_polar(ptt, ang, dd, ptt);
        ads_polar(pt6, ang, ds, pt6);
        ads_polar(ptc, ang, ds, ptc);
        ads_polar(pt8, ang, ds, pt8);
        ads_polar(pt9, ang, ds, pt9);
    }


//		    set_color(4);
//	ads_command(RTSTR, "line", RTPOINT, ptc, RTPOINT, pt8, RTSTR, "", RTNONE);

		/////////////////////////////////////////////////
	if(nf == 1)
	{
		int t;
		t = (int)(ds / dis2);
		t = (int)(dis2 * t);
		t = (int)(ds - t);
		ads_polar(st, ang, t, p);	//ptt
    set_color(6);
	ads_command(RTSTR, _T("line"), RTPOINT, st, RTPOINT, p, RTSTR, _T(""), RTNONE); 
    set_color(256);
	}
	else
		ads_polar(pt42, ang, ds, p);//ads_polar(pt2, ang1, dis2, p);
	/////////////////////////////////////////////////


    ads_polar(p, ang3, -thk, pk1);
    ads_polar(ptt, ang3, thk, pk2);


    ads_command(RTSTR, _T("pline"), RTPOINT, ptt, RTPOINT, pk1, RTPOINT, p, RTPOINT,  
                pk2, RTSTR, _T("C"), RTNONE); 
    
    for(i=0; i < nf; i++)
    {
        ads_polar(pt1, ang, (ds/2), pti);
        ag = RTD(ang1) + 90;
        
		com_rtstart(0, 0, 0, ag, 0, 0);
       ads_command(RTSTR, _T("insert"), RTSTR, File, RTPOINT, pti, RTSTR, _T(""), RTSTR, _T(""), 
                    RTSTR_R,s4, RTNONE); 
		com_rtsend();

        ads_polar(pt1, ang, ds, pt1);
    }
}
