#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "aced.h"
//#include "adslib.h"
//#include "adsdlg.h"
//#include "common.h"


//#include "82.h"
#include "wmod.h"
#include "WallModifyCFG.h"
#include "WallModifyDlg.h"

//static HWND hWndACAD = NULL; // blocked by lado
CWallModifyCFG* m_pWallModifyCFG = NULL;
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

void
WallModifyProc(void)
{
	if (m_pWallModifyCFG == NULL) {
		if (!InitWallModifyCFG())
			return;
	}

	/////////////////////////////////////////////////////////////////////////
	// Modal dialog
	CAcModuleResourceOverride thisResource;
	CWallModifyDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));	
	if (dlg.DoModal() == IDOK) {
		/////////////////////////////////////////////////////////////////////////
		//

		// Wall modify method
		WM_Type = m_pWallModifyCFG->getMethod();

		// Cap distance
		WM_CapDist = (ads_real)m_pWallModifyCFG->getTrimWidth();

		// Different wall
		WM_diff = (int)m_pWallModifyCFG->getDiffWall();

		// Wall trim type
		wnt_Type = m_pWallModifyCFG->getTrimType();

		switch(m_pWallModifyCFG->getMethod()) {
		case CWallModifyCFG::CrossTrim:
			WallCrossTrimProc();
			break;
		case CWallModifyCFG::TeeTrim:
			WallTeeTrimProc();
			break;
		case CWallModifyCFG::CornerTrim:
			WallCornerTrimProc();
			break;
		case CWallModifyCFG::WallCap:
			WallCapModifyProc();
			break;
		}
	}
}

BOOL InitWallModifyCFG()
{
	if ((m_pWallModifyCFG = new CWallModifyCFG()) == NULL) {
		AfxMessageBox(_T("메모리가 부족합니다.")); 
		return FALSE;
	}

	/////////////////////////////////////////////////////////////////////////
	// 초기 설정을 한다.
	/////////////////////////////////////////////////////////////////////////		
	CString szTemp;

	// 벽체 수정하기 방법
	m_pWallModifyCFG->setMethod(CWallModifyCFG::CrossTrim);
	
	// 마구리 정리 폭
	m_pWallModifyCFG->setTrimWidth(100);

	// 서로 다른 벽체 지정
	m_pWallModifyCFG->setDiffWall(FALSE);

	// 마구리 정리 유형
	m_pWallModifyCFG->setTrimType(CWallModifyCFG::TrimType1);

	return TRUE;
}
/*
void wmod_clear()
{
  int i;
  for(i = 0;i < 20; i++)
  {
     WM_list[i].DT = 0.0;
     ads_name_clear(WM_list[i].SD);
     WM_list[i].WSP[0] = 0.0;
     WM_list[i].WSP[1] = 0.0;
     WM_list[i].WSP[2] = 0.0;
     WM_list[i].WEP[0] = 0.0;
     WM_list[i].WEP[1] = 0.0;
     WM_list[i].WEP[2] = 0.0;
     WM_list[i].IP[0] = 0.0;
     WM_list[i].IP[1] = 0.0;
     WM_list[i].IP[2] = 0.0;
  }
}*/ // blocked by lado
/*----------------------------------------------------------------------------*/
/*void wmod()
{
  CADP_LOCK();
  cpads_init();

  ads_printf("\n WMOD - Wall Modify...");
  //ads_command(RTSTR,"undo",RTSTR,"end",0);
  ddwmod();
  //ads_command(RTSTR,"undo",RTSTR,"group",0);
  cpads_reco();
  ads_retvoid();
  return;
}
*/ // blocked by lado
/*----------------------------------------------------------------------------*/
/*int ddwmod(void)
{
  int status;
    short n_Height, n_Width;

  if(strcmpi(fin_layer,"\0") == 0)
     strcpy(fin_layer,setlayer("C12"));
  if(strcmpi(wall_layer,"\0") == 0)
     strcpy(wall_layer,setlayer("C02"));
  if(strcmpi(free_layer,"\0") == 0)
     strcpy(free_layer,setlayer("C05"));
  //if (ads_load_dialog("WMOD.DCL", &WM_dclID) == RTNORM)
  if (ads_load_dialog(SearchDCLPath("WMOD.DCL"), &WM_dclID) == RTNORM)
  {
    if (ads_new_dialog("wmod",WM_dclID,(CLIENTFUNC)0, &WM_hdlg) == RTNORM)
    {
      wm_set_cap_distance();
      wm_set_different_wall();

      //ads_set_tile(WM_hdlg,"finish_t",fin_layer);
      //ads_set_tile(WM_hdlg,"wall_t",wall_layer);
      //ads_set_tile(WM_hdlg,"free_t",free_layer);

  	  c_sld_image(WM_hdlg, "cross", "CRO");
  	  c_sld_image(WM_hdlg, "tee", "tee");
  	  c_sld_image(WM_hdlg, "corner", "cor");
  	  c_sld_image(WM_hdlg, "cap", "cap");
  	  c_sld_image(WM_hdlg, "change", "WCM");
	  ads_dimensions_tile(WM_hdlg, "aa", &n_Width, &n_Height);
	  ads_start_image(WM_hdlg, "aa");
	  ads_fill_image(0, 0, n_Width, n_Height, 0);
	  ads_end_image();
      c_sld_image(WM_hdlg, "s1", "CADP0(ctm1)");
      c_sld_image(WM_hdlg, "s2", "CADP0(ctm2)");
      c_sld_image(WM_hdlg, "s3", "CADP0(ctm3)");
      c_sld_image(WM_hdlg, "s4", "CADP0(ctm4)");
      c_sld_image(WM_hdlg, "s5", "CADP0(ctm5)");
      //wm_set_fillet_rad();

      ads_action_tile(WM_hdlg,"cross",(CLIENTFUNC)WM_Pick_CrossTrim);
      ads_action_tile(WM_hdlg,"tee",(CLIENTFUNC)WM_Pick_TeeTrim);
      ads_action_tile(WM_hdlg,"corner",(CLIENTFUNC)WM_Pick_CornerTrim);
      ads_action_tile(WM_hdlg,"cap",(CLIENTFUNC)WM_Pick_WallCap);
      ads_action_tile(WM_hdlg,"cap_d",(CLIENTFUNC)WM_Edit_CapDist);
      ads_action_tile(WM_hdlg,"change",(CLIENTFUNC)WM_Pick_WallChange);
      ads_action_tile(WM_hdlg,"different",(CLIENTFUNC)WM_Pick_Different);
      //ads_action_tile(WM_hdlg,"finish",(CLIENTFUNC)WM_fin_layer);
      ads_action_tile(WM_hdlg,"wall",(CLIENTFUNC)WM_wall_layer);
      ads_action_tile(WM_hdlg,"free",(CLIENTFUNC)WM_free_layer);
      ads_action_tile(WM_hdlg, "help", (CLIENTFUNC)wmod_help);

      ads_action_tile(WM_hdlg,_T("cap_d"),(CLIENTFUNC)WM_Edit_CapDist);   
      ads_action_tile(WM_hdlg,_T("different"),(CLIENTFUNC)WM_Pick_Different);  
      ads_action_tile(WM_hdlg,_T("s1"),(CLIENTFUNC)WM_Pick_Sld1);  
      ads_action_tile(WM_hdlg,_T("s2"),(CLIENTFUNC)WM_Pick_Sld2);  
      ads_action_tile(WM_hdlg,_T("s3"),(CLIENTFUNC)WM_Pick_Sld3);  
      ads_action_tile(WM_hdlg,_T("s4"),(CLIENTFUNC)WM_Pick_Sld4);  
      ads_action_tile(WM_hdlg,_T("s5"),(CLIENTFUNC)WM_Pick_Sld5);  
      ads_action_tile(WM_hdlg,_T("fillet_rad"),(CLIENTFUNC)WM_Edit_FilletRAD);  

      ads_start_dialog(WM_hdlg, &status);
      ads_unload_dialog(WM_dclID);

      switch(status)
      {
        case  0: return RTNORM;
        default: switch(WM_Type)
                 {
                   case 1: wct(); break;
                   case 2: wtt(); break;
                   case 3: wnt(); break;
                   case 4: wcp(); break;
                   case 5: WCM(); break;
                 }
                 return RTNORM;
      }
    }
    else
    {
      ads_unload_dialog(WM_dclID);
      return RTERROR;
    }
  }
  else
  {
    ads_unload_dialog(WM_dclID);
    return RTERROR;
  }
}*/ // blocked by lado
/*
void CALLB WMOD_OK(ads_callback_packet *cpkt)
{
   if(strcmpi(wall_layer, free_layer) == 0)
   {
		ads_alert("WallLineLayer and FreeWallLayer is Equal.");
		return;
   }
    ads_done_dialog(cpkt->dialog, WM_Type);
}*/ // blocked by lado
/*
void CALLB wmod_help()
{
    int i;

    char *wmod_sld_name[10] = {"CADPH(wct1)","CADPH(wct2)",
                              "CADPH(wtt1)","CADPH(wtt2)","CADPH(wtt3)",
                              "CADPH(wnt1)","CADPH(wnt2)","CADPH(wnt3)",
                              "CADPH(wcp)","CADPH(wcm)",
                              };
    char *wmod_sld_text[10] = {"1-1. Wall Cross Trim ",
                               "1-2. Wall Cross Trim ",
                               "2-1. Wall Tee Trim ",
                               "2-2. Wall Tee Trim ",
                               "2-3. Wall Tee Trim ",
                               "3-1. Wall Corner Trim ",
                               "3-2. Wall Corner Trim ",
                               "3-3. Wall Corner Trim ",
                               "4-1. Wall Change ",
                               "5-1. Wall Cap ",
                              };

    sld_NUM=10;

    for(i=0;i<SLD_NUM;i++)
    {
      sprintf(sld_NAME[i],"\0");
      sprintf(sld_TEXT[i],"\0");
    }
    for(i=0;i<sld_NUM;i++){
        sprintf(sld_NAME[i],"%s",wmod_sld_name[i]);
        sprintf(sld_TEXT[i],"%s",wmod_sld_text[i]);
    }

    cadp_help("WMOD",1);
}
void WM_fin_layer()
{
  get_layer("LAYER",fin_layer,"S");
  //strcpy(fin_layer,RET_HEAD->name);
  strcpy(fin_layer, CommonTable[GetLayerPos].List);
  ads_set_tile(WM_hdlg,"finish_t",fin_layer);
}
void WM_wall_layer()
{
  get_layer("LAYER",wall_layer,"S");
  //strcpy(wall_layer,RET_HEAD->name);
  strcpy(wall_layer, CommonTable[GetLayerPos].List);
  ads_set_tile(WM_hdlg,"wall_t",wall_layer);
}
void WM_free_layer()
{
  get_layer(_T("LAYER"),free_layer,_T("S"));  
  //strcpy(free_layer,RET_HEAD->name);
  _tcscpy(free_layer, CommonTable[GetLayerPos].List);  
  ads_set_tile(WM_hdlg,_T("free_t"),free_layer);  
}
void wm_set_cap_distance()
{
  TCHAR tmpStr[10];  

  gcvt(WM_CapDist, 6, tmpStr);
  ads_set_tile(WM_hdlg, _T("cap_d"), tmpStr);  
}
void wm_set_fillet_rad()
{
  TCHAR tmpStr[10];  

  gcvt(WM_rad, 6, tmpStr);
  ads_set_tile(WM_hdlg, _T("fillet_rad"), tmpStr);  
}
void wm_set_different_wall()
{
  TCHAR tmpStr[10];  

  gcvt(WM_diff, 6, tmpStr);
  ads_set_tile(WM_hdlg, _T("different"), tmpStr);  
}
void CALLB WM_Edit_CapDist(ads_callback_packet *cpkt)
{
  WM_CapDist = _tstof(cpkt->value);  
}
void CALLB WM_Edit_FilletRAD(ads_callback_packet *cpkt)
{
  WM_rad = _tstof(cpkt->value);  
}
void CALLB WM_Pick_Different(ads_callback_packet *cpkt)
{
  WM_diff = _ttoi(cpkt->value);  
}
void CALLB WM_Pick_CrossTrim()
{
  ads_done_dialog(WM_hdlg, 2);
  WM_Type = 1;
}
void CALLB WM_Pick_TeeTrim()
{
  WM_Type = 2;
  ads_done_dialog(WM_hdlg, 2);
}
void CALLB WM_Pick_CornerTrim()
{
  WM_Type = 3;
  ads_done_dialog(WM_hdlg, 2);
}
void CALLB WM_Pick_WallCap()
{
  WM_Type = 4;
  ads_done_dialog(WM_hdlg, 2);
}
void CALLB WM_Pick_WallChange()
{
  WM_Type = 5;
  ads_done_dialog(WM_hdlg, 2);
}
*/ // blocked by lado
/*----------------------------------------------------------------------------*/
/*int ddwmset()
{
  int status, dclID;

  if(strcmpi(fin_layer,"\0") == 0)
     strcpy(fin_layer,setlayer("C12"));
  if(strcmpi(wall_layer,"\0") == 0)
     strcpy(wall_layer,setlayer("C02"));
  if(strcmpi(free_layer,"\0") == 0)
     strcpy(free_layer,setlayer("C05"));
  //if (ads_load_dialog("WMSET.DCL", &dclID) == RTNORM)
  if (ads_load_dialog(SearchDCLPath("WMSET.DCL"), &dclID) == RTNORM)
  {
    if (ads_new_dialog("wmset",dclID,(CLIENTFUNC)0, &WM_hdlg) == RTNORM)
    {
      wm_set_cap_distance();
      //wm_set_fillet_rad();
      wm_set_different_wall();

      c_sld_image(WM_hdlg, "s1", "CADP0(ctm1)");
      c_sld_image(WM_hdlg, "s2", "CADP0(ctm2)");
      c_sld_image(WM_hdlg, "s3", "CADP0(ctm3)");
      c_sld_image(WM_hdlg, "s4", "CADP0(ctm4)");
      c_sld_image(WM_hdlg, "s5", "CADP0(ctm5)");

      wmset_curr_on();

      //ads_set_tile(WM_hdlg, "finish_t", fin_layer);
      //ads_set_tile(WM_hdlg, "wall_t", wall_layer);
      //ads_set_tile(WM_hdlg, "free_t", free_layer);

      ads_action_tile(WM_hdlg,"cap_d",(CLIENTFUNC)WM_Edit_CapDist);
      ads_action_tile(WM_hdlg,"different",(CLIENTFUNC)WM_Pick_Different);
      //ads_action_tile(WM_hdlg,"finish",(CLIENTFUNC)WM_fin_layer);
      //ads_action_tile(WM_hdlg,"wall",(CLIENTFUNC)WM_wall_layer);
      //ads_action_tile(WM_hdlg,"free",(CLIENTFUNC)WM_free_layer);
      ads_action_tile(WM_hdlg,"s1",(CLIENTFUNC)WM_Pick_Sld1);
      ads_action_tile(WM_hdlg,"s2",(CLIENTFUNC)WM_Pick_Sld2);
      ads_action_tile(WM_hdlg,"s3",(CLIENTFUNC)WM_Pick_Sld3);
      ads_action_tile(WM_hdlg,"s4",(CLIENTFUNC)WM_Pick_Sld4);
      ads_action_tile(WM_hdlg,"s5",(CLIENTFUNC)WM_Pick_Sld5);
      //ads_action_tile(WM_hdlg,"fillet_rad",(CLIENTFUNC)WM_Edit_FilletRAD);

      ads_start_dialog(WM_hdlg, &status);
      ads_unload_dialog(dclID);

      switch(status)
      {
        case  0: return RTNORM;
        default: return RTNORM;
      }
    }
    else
    {
      ads_unload_dialog(dclID);
      return RTERROR;
    }
  }
  else
  {
    ads_unload_dialog(dclID);
    return RTERROR;
  }
}*/ // blocked by lado
/*
void wmset_curr_on()
{
  switch(wnt_Type)
  {
    case 1: currentImage(WM_hdlg, "s1", 1); break;
    case 2: currentImage(WM_hdlg, "s2", 1); break;
    case 3: currentImage(WM_hdlg, "s3", 1); break;
    case 4: currentImage(WM_hdlg, "s4", 1); break;
    case 5: currentImage(WM_hdlg, "s5", 1); break;
  }
}

void wmset_curr_off()
{
  switch(wnt_Type)
  {
    case 1: currentImage(WM_hdlg, "s1", 8); break;
    case 2: currentImage(WM_hdlg, "s2", 8); break;
    case 3: currentImage(WM_hdlg, "s3", 8); break;
    case 4: currentImage(WM_hdlg, "s4", 8); break;
    case 5: currentImage(WM_hdlg, "s5", 8); break;
  }
}*/ // blocked by lado
/*
void CALLB WM_Pick_Sld1()
{
  wmset_curr_off();
  wnt_Type = 1;
  wmset_curr_on();
}
void CALLB WM_Pick_Sld2()
{
  wmset_curr_off();
  wnt_Type = 2;
  wmset_curr_on();
}
void CALLB WM_Pick_Sld3()
{
  wmset_curr_off();
  wnt_Type = 3;
  wmset_curr_on();
}
void CALLB WM_Pick_Sld4()
{
  wmset_curr_off();
  wnt_Type = 4;
  wmset_curr_on();
}
void CALLB WM_Pick_Sld5()
{
  wmset_curr_off();
  wnt_Type = 5;
  wmset_curr_on();
  WM_diff = 0;
  ads_set_tile(WM_hdlg, "different", "0");
}
*/ // blocked by lado
