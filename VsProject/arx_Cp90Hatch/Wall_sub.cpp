#include "stdafx.h"
/************************************************************************
*																	  	*
*        				Library Working !!        					  	*
*																		*
*						- WALL Draw Library -			  				*
*														  				*
*														  				*
*				    		By Kim Eun Joung 	96 / 7 / 16	  	  	 	*
*																		*
************************************************************************/
// relation to iod.cpp

#include "header.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"


//#include "CADPAPP.STR"
//#include "CADPAPP.FUN"
//#include "CADPAPP.CAB"
#include "wall_sub.h"
// #include "hcom.h"
 

 
//blocked by iknow
/*
// WRUN

void WALL_InitWallSetting(void)
{
    BlipModeOnOff(OFF);
    PickBoxSet(4);

    if (strcmp(FinishLineLayer, "") == 0)
        strcpy(FinishLineLayer, setlayer("C12"));
    if (strcmp(WallLineLayer, "") == 0)
        strcpy(WallLineLayer, setlayer("C02"));
    if (strcmp(FreeWallLayer, "") == 0)
        strcpy(FreeWallLayer, setlayer("C05"));
}


int STR_CHECK(char *CheckString)
{
   size_t i;

    if (*(CheckString) != ' ')
    {
        for(i = 0;i < strlen(CheckString);i++)
        {
            if (isalpha(*(CheckString + i)))
                return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}
*/

/*----------------------------------------------------------------------------*/
// WSET

//WFD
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

/*
void CALLB WFD_accept_OK(ads_callback_packet *cpkt)
{
	//fclose(Wall_fp);
	ads_done_dialog(cpkt->dialog,DLGOK);

}
void CALLB WFD_accept_CANCEL(ads_callback_packet *cpkt)
{
	//fclose(Wall_fp);
	ads_done_dialog(cpkt->dialog,DLGOK);

}

// WPD

void WALL_IntersClear(void)
{
    ads_point ZeroPoint;

    ZeroPoint[0] = 0.0; ZeroPoint[1] = 0.0; ZeroPoint[2] = 0.0;
    // INT1 Point Clear
    Cpoint(INT1_FINOUT_pt, ZeroPoint);
    Cpoint(INT1_OUTSIDE_1_pt, ZeroPoint);
    Cpoint(INT1_OUTSIDE_2_pt, ZeroPoint);
    Cpoint(INT1_OUTSIDE_3_pt, ZeroPoint);
    Cpoint(INT1_INSIDE_3_pt, ZeroPoint);
    Cpoint(INT1_INSIDE_2_pt, ZeroPoint);
    Cpoint(INT1_INSIDE_1_pt, ZeroPoint);
    Cpoint(INT1_FININ_pt, ZeroPoint);

    // INT2 Point Clear
    Cpoint(INT2_FINOUT_pt, ZeroPoint);
    Cpoint(INT2_OUTSIDE_1_pt, ZeroPoint);
    Cpoint(INT2_OUTSIDE_2_pt, ZeroPoint);
    Cpoint(INT2_OUTSIDE_3_pt, ZeroPoint);
    Cpoint(INT2_INSIDE_3_pt, ZeroPoint);
    Cpoint(INT2_INSIDE_2_pt, ZeroPoint);
    Cpoint(INT2_INSIDE_1_pt, ZeroPoint);
    Cpoint(INT2_FININ_pt, ZeroPoint);

    // INT3 Point Clear
    Cpoint(INT3_FINOUT_pt, ZeroPoint);
    Cpoint(INT3_OUTSIDE_1_pt, ZeroPoint);
    Cpoint(INT3_OUTSIDE_2_pt, ZeroPoint);
    Cpoint(INT3_OUTSIDE_3_pt, ZeroPoint);
    Cpoint(INT3_INSIDE_3_pt, ZeroPoint);
    Cpoint(INT3_INSIDE_2_pt, ZeroPoint);
    Cpoint(INT3_INSIDE_1_pt, ZeroPoint);
    Cpoint(INT3_FININ_pt, ZeroPoint);

    // INT4 Point Clear
    Cpoint(INT4_FINOUT_pt, ZeroPoint);
    Cpoint(INT4_OUTSIDE_1_pt, ZeroPoint);
    Cpoint(INT4_OUTSIDE_2_pt, ZeroPoint);
    Cpoint(INT4_OUTSIDE_3_pt, ZeroPoint);
    Cpoint(INT4_INSIDE_3_pt, ZeroPoint);
    Cpoint(INT4_INSIDE_2_pt, ZeroPoint);
    Cpoint(INT4_INSIDE_1_pt, ZeroPoint);
    Cpoint(INT4_FININ_pt, ZeroPoint);

}



void WallAngleProcess(ads_point FirstPT, ads_point SecondPT)
{
    WallAngle = ads_angle(FirstPT, SecondPT);
}

*/

/*----------------------------------------------------------------------------*/
/*void WallPointProcess(ads_point POINT, int TYPE)
{
    switch(TYPE)
    {
        case INTERS_1 :
             // First Point Process
             if (StandardWallDB[StandardWallType][0] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][0], INT1_FINOUT_pt);
             if (StandardWallDB[StandardWallType][1] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][1], INT1_OUTSIDE_1_pt);
             if (StandardWallDB[StandardWallType][2] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][2], INT1_OUTSIDE_2_pt);
             if (StandardWallDB[StandardWallType][3] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][3], INT1_OUTSIDE_3_pt);
             if (StandardWallDB[StandardWallType][4] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][4], INT1_INSIDE_3_pt);
             if (StandardWallDB[StandardWallType][5] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][5], INT1_INSIDE_2_pt);
             if (StandardWallDB[StandardWallType][6] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][6], INT1_INSIDE_1_pt);
             if (StandardWallDB[StandardWallType][7] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][7], INT1_FININ_pt);
             break;
        case INTERS_2 :
             // Second Point Process
             if (StandardWallDB[StandardWallType][0] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][0], INT2_FINOUT_pt);
             if (StandardWallDB[StandardWallType][1] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][1], INT2_OUTSIDE_1_pt);
             if (StandardWallDB[StandardWallType][2] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][2], INT2_OUTSIDE_2_pt);
             if (StandardWallDB[StandardWallType][3] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][3], INT2_OUTSIDE_3_pt);
             if (StandardWallDB[StandardWallType][4] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][4], INT2_INSIDE_3_pt);
             if (StandardWallDB[StandardWallType][5] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][5], INT2_INSIDE_2_pt);
             if (StandardWallDB[StandardWallType][6] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][6], INT2_INSIDE_1_pt);
             if (StandardWallDB[StandardWallType][7] != -1)
                ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][7], INT2_FININ_pt);
             break;
        case INTERS_3 :
             // Third Point Process
             if (StandardWallDB[StandardWallType][0] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][0], INT3_FINOUT_pt);
             if (StandardWallDB[StandardWallType][1] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][1], INT3_OUTSIDE_1_pt);
             if (StandardWallDB[StandardWallType][2] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][2], INT3_OUTSIDE_2_pt);
             if (StandardWallDB[StandardWallType][3] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][3], INT3_OUTSIDE_3_pt);
             if (StandardWallDB[StandardWallType][4] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][4], INT3_INSIDE_3_pt);
             if (StandardWallDB[StandardWallType][5] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][5], INT3_INSIDE_2_pt);
             if (StandardWallDB[StandardWallType][6] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][6], INT3_INSIDE_1_pt);
             if (StandardWallDB[StandardWallType][7] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][7], INT3_FININ_pt);
             break;
        case INTERS_4 :
             // Fourth Point Process
             if (StandardWallDB[StandardWallType][0] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][0], INT4_FINOUT_pt);
             if (StandardWallDB[StandardWallType][1] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][1], INT4_OUTSIDE_1_pt);
             if (StandardWallDB[StandardWallType][2] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][2], INT4_OUTSIDE_2_pt);
             if (StandardWallDB[StandardWallType][3] != -1)
                 ads_polar(POINT, WallAngle + DTR(90), StandardWallDB[StandardWallType][3], INT4_OUTSIDE_3_pt);
             if (StandardWallDB[StandardWallType][4] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][4], INT4_INSIDE_3_pt);
             if (StandardWallDB[StandardWallType][5] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][5], INT4_INSIDE_2_pt);
             if (StandardWallDB[StandardWallType][6] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][6], INT4_INSIDE_1_pt);
             if (StandardWallDB[StandardWallType][7] != -1)
                 ads_polar(POINT, WallAngle + DTR(270), StandardWallDB[StandardWallType][7], INT4_FININ_pt);
             break;
    }
}

void UndoSelectGroupStore(struct SelectGroup *HEAD)
{
    struct UndoSelectGroup *TMP = NULL, *P = NULL;

    if (UNDO_GRP_HEAD == NULL)
    {
        UNDO_GRP_HEAD = (struct UndoSelectGroup *) malloc(sizeof(struct UndoSelectGroup));
        UNDO_GRP_HEAD->GROUP = HEAD;
        UNDO_GRP_HEAD->next = NULL;
    }
    else
    {
        TMP = UNDO_GRP_HEAD;
        while (TRUE)
        {
            if (TMP->next == NULL) break;
            TMP = TMP->next;
        }
        P = (struct UndoSelectGroup *) malloc(sizeof(struct UndoSelectGroup));
        P->GROUP = HEAD;
        P->next = NULL;
        TMP->next = P;
    }
}


void UndoIntersStore(void)
{
    struct UndoInters *TMP = NULL, *P = NULL;

    if (UNDO_INT_HEAD == NULL)
    {
        UNDO_INT_HEAD = (struct UndoInters *) malloc(sizeof(struct UndoInters));
        // Start Point Store
        Cpoint(UNDO_INT_HEAD->Undo_FINOUT_A, INT1_FINOUT_pt);
        Cpoint(UNDO_INT_HEAD->Undo_OUTSIDE_1_A, INT1_OUTSIDE_1_pt);
        Cpoint(UNDO_INT_HEAD->Undo_OUTSIDE_2_A, INT1_OUTSIDE_2_pt);
        Cpoint(UNDO_INT_HEAD->Undo_OUTSIDE_3_A, INT1_OUTSIDE_3_pt);
        Cpoint(UNDO_INT_HEAD->Undo_INSIDE_3_A, INT1_INSIDE_3_pt);
        Cpoint(UNDO_INT_HEAD->Undo_INSIDE_2_A, INT1_INSIDE_2_pt);
        Cpoint(UNDO_INT_HEAD->Undo_INSIDE_1_A, INT1_INSIDE_1_pt);
        // End Point Store
        Cpoint(UNDO_INT_HEAD->Undo_FININ_A, INT1_FININ_pt);
        Cpoint(UNDO_INT_HEAD->Undo_FINOUT_B, INT2_FINOUT_pt);
        Cpoint(UNDO_INT_HEAD->Undo_OUTSIDE_1_B, INT2_OUTSIDE_1_pt);
        Cpoint(UNDO_INT_HEAD->Undo_OUTSIDE_2_B, INT2_OUTSIDE_2_pt);
        Cpoint(UNDO_INT_HEAD->Undo_OUTSIDE_3_B, INT2_OUTSIDE_3_pt);
        Cpoint(UNDO_INT_HEAD->Undo_INSIDE_3_B, INT2_INSIDE_3_pt);
        Cpoint(UNDO_INT_HEAD->Undo_INSIDE_2_B, INT2_INSIDE_2_pt);
        Cpoint(UNDO_INT_HEAD->Undo_INSIDE_1_B, INT2_INSIDE_1_pt);
        Cpoint(UNDO_INT_HEAD->Undo_FININ_B, INT2_FININ_pt);
        UNDO_INT_HEAD->next = NULL;
    }
    else
    {
        TMP = UNDO_INT_HEAD;
        while (TRUE)
        {
            if (TMP->next == NULL) break;
            TMP = TMP->next;
        }
        P = (struct UndoInters *) malloc(sizeof(struct UndoInters));
        // Start Point Store
        Cpoint(P->Undo_FINOUT_A, INT1_FINOUT_pt);
        Cpoint(P->Undo_OUTSIDE_1_A, INT1_OUTSIDE_1_pt);
        Cpoint(P->Undo_OUTSIDE_2_A, INT1_OUTSIDE_2_pt);
        Cpoint(P->Undo_OUTSIDE_3_A, INT1_OUTSIDE_3_pt);
        Cpoint(P->Undo_INSIDE_3_A, INT1_INSIDE_3_pt);
        Cpoint(P->Undo_INSIDE_2_A, INT1_INSIDE_2_pt);
        Cpoint(P->Undo_INSIDE_1_A, INT1_INSIDE_1_pt);
        // End Point Store
        Cpoint(P->Undo_FININ_A, INT1_FININ_pt);
        Cpoint(P->Undo_FINOUT_B, INT2_FINOUT_pt);
        Cpoint(P->Undo_OUTSIDE_1_B, INT2_OUTSIDE_1_pt);
        Cpoint(P->Undo_OUTSIDE_2_B, INT2_OUTSIDE_2_pt);
        Cpoint(P->Undo_OUTSIDE_3_B, INT2_OUTSIDE_3_pt);
        Cpoint(P->Undo_INSIDE_3_B, INT2_INSIDE_3_pt);
        Cpoint(P->Undo_INSIDE_2_B, INT2_INSIDE_2_pt);
        Cpoint(P->Undo_INSIDE_1_B, INT2_INSIDE_1_pt);
        Cpoint(P->Undo_FININ_B, INT2_FININ_pt);
        P->next = NULL;
        TMP->next = P;
    }
}

*/

//blocked by iknow
/*
void WallLineDrawing(int TYPE)
{
	
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             switch(StandardWallType)
             {
                 case USER_WallType :
                      WUD_WallLineDraw(DRAW_TYPE_1);
                      WUD_FreeWallDraw(DRAW_TYPE_1);
                      WUD_FinishLineDraw(DRAW_TYPE_1);
                      break;
                 case NONE_WallType_350    :
                 case OUTSIDE_WallType_350 :
                 case INSIDE_WallType_350  :
                 case BOTH_WallType_350    :
                      WallLineDraw(DRAW_TYPE_1);
                      FreeWallDraw1(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_350 )
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_250_1    :
                 case OUTSIDE_WallType_250_1 :
                 case INSIDE_WallType_250_1  :
                 case BOTH_WallType_250_1 :
                      WallLineDraw(DRAW_TYPE_1);
                      FreeWallDraw2(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_250_1)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_250_2    :
                 case OUTSIDE_WallType_250_2 :
                 case INSIDE_WallType_250_2  :
                 case BOTH_WallType_250_2    :
                      WallLineDraw(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_250_2)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_200    :
                 case OUTSIDE_WallType_200 :
                 case INSIDE_WallType_200  :
                 case BOTH_WallType_200    :
                      WallLineDraw(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_200)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_180    :
                 case OUTSIDE_WallType_180 :
                 case INSIDE_WallType_180  :
                 case BOTH_WallType_180    :
                      WallLineDraw(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_180)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_150    :
                 case OUTSIDE_WallType_150 :
                 case INSIDE_WallType_150  :
                 case BOTH_WallType_150    :
                      WallLineDraw(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_150)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_120    :
                 case OUTSIDE_WallType_120 :
                 case INSIDE_WallType_120  :
                 case BOTH_WallType_120    :
                      WallLineDraw(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_120)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_100    :
                 case OUTSIDE_WallType_100 :
                 case INSIDE_WallType_100  :
                 case BOTH_WallType_100    :
                      WallLineDraw(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_100)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
                 case NONE_WallType_80    :
                 case OUTSIDE_WallType_80 :
                 case INSIDE_WallType_80  :
                 case BOTH_WallType_80    :
                      WallLineDraw(DRAW_TYPE_1);
                      if (StandardWallType != NONE_WallType_80)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_1);
                      break;
             } // DRAW_TYPE_1 loop
             break;
        case DRAW_TYPE_2 :
             switch(StandardWallType)
             {
                 case USER_WallType :
                      WUD_WallLineDraw(DRAW_TYPE_2);
                      WUD_FreeWallDraw(DRAW_TYPE_2);
                      WUD_FinishLineDraw(DRAW_TYPE_2);
                      break;
                 case NONE_WallType_350    :
                 case OUTSIDE_WallType_350 :
                 case INSIDE_WallType_350  :
                 case BOTH_WallType_350    :
                      WallLineDraw(DRAW_TYPE_2);
                      FreeWallDraw1(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_350)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_250_1    :
                 case OUTSIDE_WallType_250_1 :
                 case INSIDE_WallType_250_1  :
                 case BOTH_WallType_250_1    :
                      WallLineDraw(DRAW_TYPE_2);
                      FreeWallDraw2(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_250_1)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_250_2    :
                 case OUTSIDE_WallType_250_2 :
                 case INSIDE_WallType_250_2  :
                 case BOTH_WallType_250_2    :
                      WallLineDraw(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_250_2)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_200    :
                 case OUTSIDE_WallType_200 :
                 case INSIDE_WallType_200  :
                 case BOTH_WallType_200    :
                      WallLineDraw(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_200)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_180    :
                 case OUTSIDE_WallType_180 :
                 case INSIDE_WallType_180  :
                 case BOTH_WallType_180    :
                      WallLineDraw(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_180)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_150    :
                 case OUTSIDE_WallType_150 :
                 case INSIDE_WallType_150  :
                 case BOTH_WallType_150    :
                      WallLineDraw(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_150)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_120    :
                 case OUTSIDE_WallType_120 :
                 case INSIDE_WallType_120  :
                 case BOTH_WallType_120    :
                      WallLineDraw(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_120)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_100    :
                 case OUTSIDE_WallType_100 :
                 case INSIDE_WallType_100  :
                 case BOTH_WallType_100    :
                      WallLineDraw(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_100)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
                 case NONE_WallType_80    :
                 case OUTSIDE_WallType_80 :
                 case INSIDE_WallType_80  :
                 case BOTH_WallType_80    :
                      WallLineDraw(DRAW_TYPE_2);
                      if (StandardWallType != NONE_WallType_80)
                          FinishLineDraw(StandardWallType, DRAW_TYPE_2);
                      break;
             } // DRAW_TYPE_2 loop
             break;
    } // main switch loop
}
*/


/*
void WallLineDraw(int TYPE)
{
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             // Wall Line Draw
             Make_Clayer(WallLineLayer);
			 //sprintf(WallLineLayer, "%s", setlayer("C02"));
			 if((Compare_Point_Empty(INT1_OUTSIDE_1_pt) == 1) && (Compare_Point_Empty(INT2_OUTSIDE_1_pt) == 1))
			 {
             ads_command(RTSTR, "line",
                         RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT2_OUTSIDE_1_pt,
                         RTSTR, "", RTNONE);
             AddSelectGroup(OUTSIDE_1, DRAW_TYPE_1);
			 }
			 if((Compare_Point_Empty(INT1_INSIDE_1_pt) == 1) && (Compare_Point_Empty(INT2_INSIDE_1_pt) == 1))
			 {
             ads_command(RTSTR, "line",
                         RTPOINT, INT1_INSIDE_1_pt, RTPOINT, INT2_INSIDE_1_pt,
                         RTSTR, "", RTNONE);
             AddSelectGroup(INSIDE_1, DRAW_TYPE_1);
			 }
             break;
        case DRAW_TYPE_2 :
             // Wall Line Draw
             Make_Clayer(WallLineLayer);
			 //sprintf(WallLineLayer, "%s", setlayer("C02"));
			 if((Compare_Point_Empty(INT3_OUTSIDE_1_pt) == 1) && (Compare_Point_Empty(INT4_OUTSIDE_1_pt) == 1))
			 {
             ads_command(RTSTR, "line",
                         RTPOINT, INT3_OUTSIDE_1_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                         RTSTR, "", RTNONE);
             AddSelectGroup(OUTSIDE_1, DRAW_TYPE_2);
			 }
			 if((Compare_Point_Empty(INT3_INSIDE_1_pt) == 1) && (Compare_Point_Empty(INT4_INSIDE_1_pt) == 1))
			 {
             ads_command(RTSTR, "line",
                         RTPOINT, INT3_INSIDE_1_pt, RTPOINT, INT4_INSIDE_1_pt,
                         RTSTR, "", RTNONE);
             AddSelectGroup(INSIDE_1, DRAW_TYPE_2);
			 }
             break;
    }
}


void WUD_WallLineDraw(int TYPE)
{
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             // Wall Line Draw
             Make_Clayer(WallLineLayer);
             //sprintf(WallLineLayer, "%s", setlayer("C02"));
             //if (StandardWallDB[StandardWallType][1] != -1)
			 if((Compare_Point_Empty(INT1_OUTSIDE_1_pt) == 1) && (Compare_Point_Empty(INT2_OUTSIDE_1_pt) == 1))
             {
				 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT2_OUTSIDE_1_pt,
                             RTSTR, _T(""), RTNONE); 
                 AddSelectGroup(OUTSIDE_1, DRAW_TYPE_1);
             }
             //if (StandardWallDB[StandardWallType][6] != -1)
			 if((Compare_Point_Empty(INT1_INSIDE_1_pt) == 1) && (Compare_Point_Empty(INT2_INSIDE_1_pt) == 1))
             {
                ads_command(RTSTR, _T("line"),   
                             RTPOINT, INT1_INSIDE_1_pt, RTPOINT, INT2_INSIDE_1_pt,
                             RTSTR, _T(""), RTNONE);   
                 AddSelectGroup(INSIDE_1, DRAW_TYPE_1);
             }
             break;
        case DRAW_TYPE_2 :
             // Wall Line Draw
             Make_Clayer(WallLineLayer);
             //sprintf(WallLineLayer, "%s", setlayer("C02"));
             //if (StandardWallDB[StandardWallType][1] != -1)
			 if((Compare_Point_Empty(INT3_OUTSIDE_1_pt) == 1) && (Compare_Point_Empty(INT4_OUTSIDE_1_pt) == 1))
             {
                 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT3_OUTSIDE_1_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                             RTSTR, _T(""), RTNONE);  
                 AddSelectGroup(OUTSIDE_1, DRAW_TYPE_2);
             }
             //if (StandardWallDB[StandardWallType][6] != -1)
             if((Compare_Point_Empty(INT3_INSIDE_1_pt) == 1) && (Compare_Point_Empty(INT4_INSIDE_1_pt) == 1))
			 {
                 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT3_INSIDE_1_pt, RTPOINT, INT4_INSIDE_1_pt,
                             RTSTR, _T(""), RTNONE);  
                 AddSelectGroup(INSIDE_1, DRAW_TYPE_2);
             }
             break;
    }
}

void FreeWallDraw1(int TYPE)		// inside
{
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             // Free Wall Draw Type 1
             Make_Clayer(FreeWallLayer);
			 //sprintf(FreeWallLayer, "%s", setlayer("C05"));
			 if((Compare_Point_Empty(INT1_INSIDE_3_pt) == 1) && (Compare_Point_Empty(INT2_INSIDE_3_pt) == 1))
			 {
				 ads_command(RTSTR, _T("line"),  
							 RTPOINT, INT1_INSIDE_3_pt, RTPOINT, INT2_INSIDE_3_pt,
							 RTSTR, _T(""), RTNONE);  
				 AddSelectGroup(INSIDE_3, DRAW_TYPE_1);
			 }
			 if((Compare_Point_Empty(INT1_INSIDE_2_pt) == 1) && (Compare_Point_Empty(INT2_INSIDE_2_pt) == 1))
			 {
				 ads_command(RTSTR, _T("line"),  
							 RTPOINT, INT1_INSIDE_2_pt, RTPOINT, INT2_INSIDE_2_pt,
							 RTSTR, _T(""), RTNONE);  
				 AddSelectGroup(INSIDE_2, DRAW_TYPE_1);
			 }
             break;
        case DRAW_TYPE_2 :
             // Free Wall Draw Type 1
             Make_Clayer(FreeWallLayer);
             //strcpy(FreeWallLayer, setlayer("C05"));
			 if((Compare_Point_Empty(INT3_INSIDE_3_pt) == 1) && (Compare_Point_Empty(INT4_INSIDE_3_pt) == 1))
			 {
				 ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT3_INSIDE_3_pt, RTPOINT, INT4_INSIDE_3_pt,
                         RTSTR, _T(""), RTNONE);  
				 AddSelectGroup(INSIDE_3, DRAW_TYPE_2);
             }
			 if((Compare_Point_Empty(INT3_INSIDE_2_pt) == 1) && (Compare_Point_Empty(INT4_INSIDE_2_pt) == 1))
			 {
				 ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT3_INSIDE_2_pt, RTPOINT, INT4_INSIDE_2_pt,
                         RTSTR, _T(""), RTNONE);  
				 AddSelectGroup(INSIDE_2, DRAW_TYPE_2);
			 }
             break;
    }
}

void FreeWallDraw2(int TYPE)			// outside
{
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             // Free Wall Draw Type 2
             Make_Clayer(FreeWallLayer);
             //strcpy(FreeWallLayer, setlayer("C05"));
             if((Compare_Point_Empty(INT1_OUTSIDE_3_pt) == 1) && (Compare_Point_Empty(INT2_OUTSIDE_3_pt) == 1))
			 { 
			 ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT1_OUTSIDE_3_pt, RTPOINT, INT2_OUTSIDE_3_pt,
                         RTSTR, _T(""), RTNONE);   
             AddSelectGroup(OUTSIDE_3, DRAW_TYPE_1);
			 }
			 if((Compare_Point_Empty(INT1_INSIDE_3_pt) == 1) && (Compare_Point_Empty(INT2_INSIDE_3_pt) == 1))
			 {
			 ads_command(RTSTR, _T("line"),   
                         RTPOINT, INT1_INSIDE_3_pt, RTPOINT, INT2_INSIDE_3_pt,
                         RTSTR, _T(""), RTNONE);  
             AddSelectGroup(INSIDE_3, DRAW_TYPE_1);
			 }
             break;
        case DRAW_TYPE_2 :
             // Free Wall Draw Type 2
             Make_Clayer(FreeWallLayer);
             //strcpy(FreeWallLayer, setlayer("C05"));
             if((Compare_Point_Empty(INT3_OUTSIDE_3_pt) == 1) && (Compare_Point_Empty(INT4_OUTSIDE_3_pt) == 1))
			 {
			 ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT3_OUTSIDE_3_pt, RTPOINT, INT4_OUTSIDE_3_pt,
                         RTSTR, _T(""), RTNONE);  
             AddSelectGroup(OUTSIDE_3, DRAW_TYPE_2);  
			 }
			 if((Compare_Point_Empty(INT3_INSIDE_3_pt) == 1) && (Compare_Point_Empty(INT4_INSIDE_3_pt) == 1))
			 {
			 ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT3_INSIDE_3_pt, RTPOINT, INT4_INSIDE_3_pt,
                         RTSTR, _T(""), RTNONE);  
             AddSelectGroup(INSIDE_3, DRAW_TYPE_2);
			 }
             break;
    }
}
*/

int Compare_Point_Empty(ads_point pt)
{
	if(pt[0] <= 0.0 && pt[1] <= 0.0 && pt[2] <= 0.0 )
	{		return 0;	}
	else	{	return 1;	}
}


//blocked by iknow
/*
void WUD_FreeWallDraw(int TYPE)
{
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             // Free Wall Draw Type
             Make_Clayer(FreeWallLayer);
             //strcpy(FreeWallLayer, setlayer("C05"));
             //if (StandardWallDB[StandardWallType][2] != -1)
             if((Compare_Point_Empty(INT1_OUTSIDE_2_pt) == 1) && (Compare_Point_Empty(INT2_OUTSIDE_2_pt) == 1))
			 {
                 ads_command(RTSTR, "line",
                             RTPOINT, INT1_OUTSIDE_2_pt, RTPOINT, INT2_OUTSIDE_2_pt,
                             RTSTR, "", RTNONE);
                 AddSelectGroup(OUTSIDE_2, DRAW_TYPE_1);
             } // if loop
             //if (StandardWallDB[StandardWallType][3] != -1)
			 if((Compare_Point_Empty(INT1_OUTSIDE_3_pt) == 1) && (Compare_Point_Empty(INT2_OUTSIDE_3_pt) == 1))
             {
                 ads_command(RTSTR, "line",
                             RTPOINT, INT1_OUTSIDE_3_pt, RTPOINT, INT2_OUTSIDE_3_pt,
                             RTSTR, "", RTNONE);
                 AddSelectGroup(OUTSIDE_3, DRAW_TYPE_1);
             } // if loop
             //if (StandardWallDB[StandardWallType][4] != -1)
			 if((Compare_Point_Empty(INT1_INSIDE_3_pt) == 1) && (Compare_Point_Empty(INT2_INSIDE_3_pt) == 1))
             {
                 ads_command(RTSTR, "line",
                             RTPOINT, INT1_INSIDE_3_pt, RTPOINT, INT2_INSIDE_3_pt,
                             RTSTR, "", RTNONE);
                 AddSelectGroup(INSIDE_3, DRAW_TYPE_1);
             } // if loop
             //if (StandardWallDB[StandardWallType][5] != -1)
			 if((Compare_Point_Empty(INT1_INSIDE_2_pt) == 1) && (Compare_Point_Empty(INT2_INSIDE_2_pt) == 1))
             {
                 ads_command(RTSTR, "line",
                             RTPOINT, INT1_INSIDE_2_pt, RTPOINT, INT2_INSIDE_2_pt,
                             RTSTR, "", RTNONE);
                 AddSelectGroup(INSIDE_2, DRAW_TYPE_1);
             } // if loop
             break;
        case DRAW_TYPE_2 :
             // Free Wall Draw Type
             Make_Clayer(FreeWallLayer);
             //strcpy(FreeWallLayer, setlayer("C05"));
             //if (StandardWallDB[StandardWallType][2] != -1)
			 if((Compare_Point_Empty(INT3_OUTSIDE_2_pt) == 1) && (Compare_Point_Empty(INT4_OUTSIDE_2_pt) == 1))
             {
                 ads_command(RTSTR, "line",
                             RTPOINT, INT3_OUTSIDE_2_pt, RTPOINT, INT4_OUTSIDE_2_pt,
                             RTSTR, _T(""), RTNONE);  
                 AddSelectGroup(OUTSIDE_2, DRAW_TYPE_2);
             } // if loop
             //if (StandardWallDB[StandardWallType][3] != -1)
			 if((Compare_Point_Empty(INT3_OUTSIDE_3_pt) == 1) && (Compare_Point_Empty(INT4_OUTSIDE_3_pt) == 1))
             {
                 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT3_OUTSIDE_3_pt, RTPOINT, INT4_OUTSIDE_3_pt,
                             RTSTR, _T(""), RTNONE);  
                 AddSelectGroup(OUTSIDE_3, DRAW_TYPE_2);
             } // if loop
             //if (StandardWallDB[StandardWallType][4] != -1)
			 if((Compare_Point_Empty(INT3_INSIDE_3_pt) == 1) && (Compare_Point_Empty(INT4_INSIDE_3_pt) == 1))
             {
                 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT3_INSIDE_3_pt, RTPOINT, INT4_INSIDE_3_pt,
                             RTSTR, _T(""), RTNONE);  
                 AddSelectGroup(INSIDE_3, DRAW_TYPE_2);
             } // if loop
             //if (StandardWallDB[StandardWallType][5] != -1)
             if((Compare_Point_Empty(INT3_INSIDE_2_pt) == 1) && (Compare_Point_Empty(INT4_INSIDE_2_pt) == 1))
			 {
                 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT3_INSIDE_2_pt, RTPOINT, INT4_INSIDE_2_pt,
                             RTSTR, _T(""), RTNONE);  
                 AddSelectGroup(INSIDE_2, DRAW_TYPE_2);
             } // if loop
             break;
    } // switch loop
}

void FinishLineDraw(int DrawType, int TYPE)
{
    Make_Clayer(FinishLineLayer);
    //strcpy(FinishLineLayer, setlayer("C12"));
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             switch(DrawType)
             {
                 case OUTSIDE_WallType_350   :
                 case OUTSIDE_WallType_250_1 :
                 case OUTSIDE_WallType_250_2 :
                 case OUTSIDE_WallType_200   :
                 case OUTSIDE_WallType_180   :
                 case OUTSIDE_WallType_150   :
                 case OUTSIDE_WallType_120   :
                 case OUTSIDE_WallType_100   :
                 case OUTSIDE_WallType_80    :
                      if((Compare_Point_Empty(INT1_FINOUT_pt) == 1) && (Compare_Point_Empty(INT2_FINOUT_pt) == 1))
					  {
						  ads_command(RTSTR, _T("line"),  
                                  RTPOINT, INT1_FINOUT_pt, RTPOINT, INT2_FINOUT_pt,
                                  RTSTR, _T(""), RTNONE);    
						  autoscale_xdata(_T("ASC_FINISH"));  
						  AddSelectGroup(FINOUT, DRAW_TYPE_1);
					  }
                      break;
                 case INSIDE_WallType_350   :
                 case INSIDE_WallType_250_1 :
                 case INSIDE_WallType_250_2 :
                 case INSIDE_WallType_200   :
                 case INSIDE_WallType_180   :
                 case INSIDE_WallType_150   :
                 case INSIDE_WallType_120   :
                 case INSIDE_WallType_100   :
                 case INSIDE_WallType_80    :
                      if((Compare_Point_Empty(INT1_FININ_pt) == 1) && (Compare_Point_Empty(INT2_FININ_pt) == 1))
					  {
						  ads_command(RTSTR, _T("line"),  
                                  RTPOINT, INT1_FININ_pt, RTPOINT, INT2_FININ_pt,
                                  RTSTR, _T(""), RTNONE); 
						  autoscale_xdata(_T("ASC_FINISH")); 
						  AddSelectGroup(FININ, DRAW_TYPE_1);
					  }	  
					  break;
                 case BOTH_WallType_350   :
                 case BOTH_WallType_250_1 :
                 case BOTH_WallType_250_2 :
                 case BOTH_WallType_200   :
                 case BOTH_WallType_180   :
                 case BOTH_WallType_150   :
                 case BOTH_WallType_120   :
                 case BOTH_WallType_100   :
                 case BOTH_WallType_80    :
                      if((Compare_Point_Empty(INT1_FINOUT_pt) == 1) && (Compare_Point_Empty(INT2_FINOUT_pt) == 1))
					  { 
					  ads_command(RTSTR, _T("line"), 
                                  RTPOINT, INT1_FINOUT_pt, RTPOINT, INT2_FINOUT_pt,
                                  RTSTR, _T(""), RTNONE); 
                      autoscale_xdata(_T("ASC_FINISH")); 
                      AddSelectGroup(FINOUT, DRAW_TYPE_1);
					  }
					  if((Compare_Point_Empty(INT1_FININ_pt) == 1) && (Compare_Point_Empty(INT2_FININ_pt) == 1))
					  {
					  ads_command(RTSTR, _T("line"), 
                                  RTPOINT, INT1_FININ_pt, RTPOINT, INT2_FININ_pt,
                                  RTSTR, _T(""), RTNONE); 
                      autoscale_xdata(_T("ASC_FINISH")); 
                      AddSelectGroup(FININ, DRAW_TYPE_1);
					  }
                      break;
             }
             break;
        case DRAW_TYPE_2 :
             switch(DrawType)
             {
                 case OUTSIDE_WallType_350   :
                 case OUTSIDE_WallType_250_1 :
                 case OUTSIDE_WallType_250_2 :
                 case OUTSIDE_WallType_200   :
                 case OUTSIDE_WallType_180   :
                 case OUTSIDE_WallType_150   :
                 case OUTSIDE_WallType_120   :
                 case OUTSIDE_WallType_100   :
                 case OUTSIDE_WallType_80    :
                      if((Compare_Point_Empty(INT3_FINOUT_pt) == 1) && (Compare_Point_Empty(INT4_FINOUT_pt) == 1))
					  { 
					  ads_command(RTSTR, _T("line"),    
                                  RTPOINT, INT3_FINOUT_pt, RTPOINT, INT4_FINOUT_pt,
                                  RTSTR, _T(""), RTNONE);   
                      autoscale_xdata(_T("ASC_FINISH"));    
                      AddSelectGroup(FINOUT, DRAW_TYPE_2);
					  }
                      break;
                 case INSIDE_WallType_350   :
                 case INSIDE_WallType_250_1 :
                 case INSIDE_WallType_250_2 :
                 case INSIDE_WallType_200   :
                 case INSIDE_WallType_180   :
                 case INSIDE_WallType_150   :
                 case INSIDE_WallType_120   :
                 case INSIDE_WallType_100   :
                 case INSIDE_WallType_80    :
                      if((Compare_Point_Empty(INT3_FININ_pt) == 1) && (Compare_Point_Empty(INT4_FININ_pt) == 1))
					  { 
					  ads_command(RTSTR, _T("line"),  
                                  RTPOINT, INT3_FININ_pt, RTPOINT, INT4_FININ_pt,
                                  RTSTR, _T(""), RTNONE);  
                      autoscale_xdata(_T("ASC_FINISH"));  
                      AddSelectGroup(FININ, DRAW_TYPE_2);  
					  }
                      break;
                 case BOTH_WallType_350   :
                 case BOTH_WallType_250_1 :
                 case BOTH_WallType_250_2 :
                 case BOTH_WallType_200   :
                 case BOTH_WallType_180   :
                 case BOTH_WallType_150   :
                 case BOTH_WallType_120   :
                 case BOTH_WallType_100   :
                 case BOTH_WallType_80    :
                      if((Compare_Point_Empty(INT3_FINOUT_pt) == 1) && (Compare_Point_Empty(INT4_FINOUT_pt) == 1))
					  { 
					  ads_command(RTSTR, _T("line"),  
                                  RTPOINT, INT3_FINOUT_pt, RTPOINT, INT4_FINOUT_pt,
                                  RTSTR, _T(""), RTNONE); 
                      autoscale_xdata(_T("ASC_FINISH")); 
                      AddSelectGroup(FINOUT, DRAW_TYPE_2);
					  }
					  if((Compare_Point_Empty(INT3_FININ_pt) == 1) && (Compare_Point_Empty(INT4_FININ_pt) == 1))
					  {
                      ads_command(RTSTR, _T("line"),  
                                  RTPOINT, INT3_FININ_pt, RTPOINT, INT4_FININ_pt,
                                  RTSTR, _T(""), RTNONE);   
                      autoscale_xdata(_T("ASC_FINISH"));   
                      AddSelectGroup(FININ, DRAW_TYPE_2);
                      }
					  break;
             }
             break;
    } // switch loop
}


void WUD_FinishLineDraw(int TYPE)
{
    Make_Clayer(FinishLineLayer);
    //strcpy(FinishLineLayer, setlayer("C12"));
    switch(TYPE)
    {
        case DRAW_TYPE_1 :
             // FINOUT && FININ Process
             //if (StandardWallDB[StandardWallType][0] != -1)
			 if((Compare_Point_Empty(INT1_FINOUT_pt) == 1) && (Compare_Point_Empty(INT2_FINOUT_pt) == 1))
             {
                 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT1_FINOUT_pt, RTPOINT, INT2_FINOUT_pt,
                             RTSTR, _T(""), RTNONE);  
                 autoscale_xdata(_T("ASC_FINISH"));  
                 AddSelectGroup(FINOUT, DRAW_TYPE_1);
             } // if loop
             //if (StandardWallDB[StandardWallType][7] != -1)
			 if((Compare_Point_Empty(INT1_FININ_pt) == 1) && (Compare_Point_Empty(INT2_FININ_pt) == 1))
             {
                 ads_command(RTSTR, _T("line"),  
                             RTPOINT, INT1_FININ_pt, RTPOINT, INT2_FININ_pt,
                             RTSTR, _T(""), RTNONE);  
                 autoscale_xdata(_T("ASC_FINISH"));  
                 AddSelectGroup(FININ, DRAW_TYPE_1);
             } // if loop
             break;
        case DRAW_TYPE_2 :
             //if (StandardWallDB[StandardWallType][0] != -1)
			 if((Compare_Point_Empty(INT3_FINOUT_pt) == 1) && (Compare_Point_Empty(INT4_FINOUT_pt) == 1))
             {
                 ads_command(RTSTR, _T("line"), 
                             RTPOINT, INT3_FINOUT_pt, RTPOINT, INT4_FINOUT_pt,
                             RTSTR, _T(""), RTNONE); 
                 autoscale_xdata(_T("ASC_FINISH")); 
                 AddSelectGroup(FINOUT, DRAW_TYPE_2);
             } // if loop
             //if (StandardWallDB[StandardWallType][7] != -1)
			 if((Compare_Point_Empty(INT3_FININ_pt) == 1) && (Compare_Point_Empty(INT4_FININ_pt) == 1))
             {
                 ads_command(RTSTR, _T("line"), 
                             RTPOINT, INT3_FININ_pt, RTPOINT, INT4_FININ_pt,
                             RTSTR, _T(""), RTNONE); 
                 autoscale_xdata(_T("ASC_FINISH")); 
                 AddSelectGroup(FININ, DRAW_TYPE_2);
             } // if loop
             break;
    } // switch loop
}



void AddSelectGroup(int TYPE, int DRAW_TYPE)
{
    ads_name GRP, NAME;
    struct SelectGroup *TMP = NULL, *P = NULL;
	long len =0;

    ads_ssget(_T("L"), NULL, NULL, NULL, GRP); 
    ads_name_clear(NAME);
    ads_ssname(GRP, 0L, NAME);

    if (_tcscmp(HatchDrawOX, _T("1")) == 0) 
	{
		ads_sslength(h_name[TYPE-1], &len);
		if(len == 0)	{	ads_ssadd(NULL, NULL, h_name[TYPE-1]);	}
		ads_ssadd(NAME, h_name[TYPE-1], h_name[TYPE-1]);
	}

    switch(DRAW_TYPE)
    {
        case DRAW_TYPE_1 :
             if (GRP_HEAD == NULL)
             {
                 GRP_HEAD = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
                 GRP_HEAD->Entity = ads_entget(NAME);
                 Cname(GRP_HEAD->EntName, NAME);
                 GRP_HEAD->WallType = TYPE;
                 GRP_HEAD->next = NULL;			  
             }
             else
             {
                 TMP = LastSelectGroup(GRP_HEAD);
                 P = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
                 P->Entity = ads_entget(NAME);
                 Cname(P->EntName, NAME);
                 P->WallType = TYPE;
                 P->next = NULL;
                 TMP->next = P;
             }
             break;
        case DRAW_TYPE_2 :
             if (GRP_2 == NULL)
             {
                 GRP_2 = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
                 GRP_2->Entity = ads_entget(NAME);
                 Cname(GRP_2->EntName, NAME);
                 GRP_2->WallType = TYPE;
                 GRP_2->next = NULL;
             }
             else
             {
                 TMP = LastSelectGroup(GRP_2);
                 P = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
                 P->Entity = ads_entget(NAME);
                 Cname(P->EntName, NAME);
                 P->WallType = TYPE;
                 P->next = NULL;
                 TMP->next = P;
             }
             break;
    }
    ads_ssfree(GRP);
}



//blocked by iknow
/*
void WallIntersProcess(void)
{
	ads_point ZeroPoint;
	int ret = 0;

    ZeroPoint[0] = 0.0; ZeroPoint[1] = 0.0; ZeroPoint[2] = 0.0;

	// Inters Point Clear
    Cpoint(INT_FINOUT_pt, ZeroPoint);
    Cpoint(INT_OUTSIDE_1_pt, ZeroPoint);
    Cpoint(INT_OUTSIDE_2_pt, ZeroPoint);
    Cpoint(INT_OUTSIDE_3_pt, ZeroPoint);
    Cpoint(INT_INSIDE_3_pt, ZeroPoint);
    Cpoint(INT_INSIDE_2_pt, ZeroPoint);
    Cpoint(INT_INSIDE_1_pt, ZeroPoint);
    Cpoint(INT_FININ_pt, ZeroPoint);

    OsModeSet(0);
	PickBoxSet(0);

    
// HHHHHH
	// ret = ads_inters(INT1_FINOUT_pt, INT2_FINOUT_pt,
	ret = IntersPoint(INT1_FINOUT_pt, INT2_FINOUT_pt,
               INT4_FINOUT_pt, INT3_FINOUT_pt, 0, INT_FINOUT_pt);
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0)
	{
		;//ads_printf("\n INT_FINOUT_pt is zero");			
	}
	// jl_flash(INT_FINOUT_pt);

    // ret = ads_inters(INT1_OUTSIDE_1_pt, INT2_OUTSIDE_1_pt,
    ret = IntersPoint(INT1_OUTSIDE_1_pt, INT2_OUTSIDE_1_pt,
               INT4_OUTSIDE_1_pt, INT3_OUTSIDE_1_pt, 0, INT_OUTSIDE_1_pt);
	if(Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0)
	{
		;//ads_printf("\n INT_OUTSIDE_1_pt is zero");
	}
	// jl_flash(INT_OUTSIDE_1_pt);
	
	// ret = ads_inters(INT1_OUTSIDE_2_pt, INT2_OUTSIDE_2_pt,
	ret = IntersPoint(INT1_OUTSIDE_2_pt, INT2_OUTSIDE_2_pt,
               INT4_OUTSIDE_2_pt, INT3_OUTSIDE_2_pt, 0, INT_OUTSIDE_2_pt);
	if(Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0)
	{
		;//ads_printf("\n INT_OUTSIDE_2_pt is zero");	
	}
	// jl_flash(INT_OUTSIDE_2_pt);
	
	
	// ret = ads_inters(INT1_OUTSIDE_3_pt, INT2_OUTSIDE_3_pt,
	ret = IntersPoint(INT1_OUTSIDE_3_pt, INT2_OUTSIDE_3_pt,
               INT4_OUTSIDE_3_pt, INT3_OUTSIDE_3_pt, 0, INT_OUTSIDE_3_pt);
	if(Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0)
	{
		;//ads_printf("\n INT_OUTSIDE_3_pt is zero");
	}
	// jl_flash(INT_OUTSIDE_3_pt);
	

	// ret = ads_inters(INT1_INSIDE_3_pt, INT2_INSIDE_3_pt,
	ret = IntersPoint(INT1_INSIDE_3_pt, INT2_INSIDE_3_pt,
               INT4_INSIDE_3_pt, INT3_INSIDE_3_pt, 0, INT_INSIDE_3_pt);
	if(Compare_Point_Empty(INT_INSIDE_3_pt) == 0)
	{
		;//ads_printf("\n INT_INSIDE_3_pt is zero");  
	}
	
	// ret = ads_inters(INT1_INSIDE_2_pt, INT2_INSIDE_2_pt,
	ret = IntersPoint(INT1_INSIDE_2_pt, INT2_INSIDE_2_pt,
               INT4_INSIDE_2_pt, INT3_INSIDE_2_pt, 0, INT_INSIDE_2_pt);
	if(Compare_Point_Empty(INT_INSIDE_2_pt) == 0)
	{
		;//ads_printf("\n INT_INSIDE_2_pt is zero");	
	}
	 
	// ret = ads_inters(INT1_INSIDE_1_pt, INT2_INSIDE_1_pt,
	ret = IntersPoint(INT1_INSIDE_1_pt, INT2_INSIDE_1_pt,
               INT4_INSIDE_1_pt, INT3_INSIDE_1_pt, 0, INT_INSIDE_1_pt);
	if(Compare_Point_Empty(INT_INSIDE_1_pt) == 0)
	{
		;//ads_printf("\n INT_INSIDE_1_pt is zero");
	}
	
	// ret = ads_inters(INT1_FININ_pt, INT2_FININ_pt,
	ret = IntersPoint(INT1_FININ_pt, INT2_FININ_pt,
               INT4_FININ_pt, INT3_FININ_pt, 0, INT_FININ_pt);
	if(Compare_Point_Empty(INT_FININ_pt) == 0)
	{
		;//ads_printf("\n INT_FININ_pt is zero");
	}
	PickBoxSet(4);
}
*/

////////////////////////////////////////////
// kim test
////////////////////////////////////////

//blocked by iknow
/*
void WallEntityModify(struct SelectGroup *MOD_HEAD, int TYPE)
{
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL;
	int re=0;

    TMP = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
	TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10); break;
            case EP : RB = assoc(TMP->Entity, 11); break;
            case CASE1 : RB = assoc(TMP->Entity, 11); break;
            case CASE2 : RB = assoc(TMP->Entity, 10); break;
        }
        switch(TMP->WallType)	   //if (StandardWallDB[StandardWallType][2] != -1)
        {
            case FINOUT    : 
				if (StandardWallDB[StandardWallType][0] == -1)	break;//if(INT_FINOUT_pt[0] <= 0)
				Cpoint(RB->resval.rpoint, INT_FINOUT_pt);
				break;
            case OUTSIDE_1 :
				if (StandardWallDB[StandardWallType][1] == -1)	break;//if(INT_OUTSIDE_1_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt);
                break;
            case OUTSIDE_2 : 
				if (StandardWallDB[StandardWallType][2] == -1)	break;//if(INT_OUTSIDE_2_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
				break;
            case OUTSIDE_3 : 
				if (StandardWallDB[StandardWallType][3] == -1)	break;//if(INT_OUTSIDE_3_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                break;
            case INSIDE_3  : 
				if (StandardWallDB[StandardWallType][4] == -1)	break;//if(INT_INSIDE_3_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                break;
            case INSIDE_2  : 
				if (StandardWallDB[StandardWallType][5] == -1)	break;//if(INT_INSIDE_2_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                break;
            case INSIDE_1  : 
				if (StandardWallDB[StandardWallType][6] == -1)	break;//if(INT_INSIDE_1_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt);
                break;
            case FININ     : 
				if (StandardWallDB[StandardWallType][7] == -1)	break;//if(INT_FININ_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_FININ_pt);
                break;
        }
        re = ads_entmod(TMP->Entity);
		if(re == RTREJ || re == RTERROR)
		{
			ads_printf(_T("\n ACAD can't update database.")); 
		}
        TMP = TMP->next;
    }
}
*/

/*
void WUD_WallEntityModify1(struct SelectGroup *MOD_HEAD, int TYPE)
{
    int i;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL, *Ent = NULL, *RSP = NULL, *REP = NULL;
    ads_point MOD_1, MOD_2;
    ads_real Dist1, Dist2;
        //----- Entity Modify -----
    TMP = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
	TMP = MOD_HEAD;
    while (TMP != NULL)
    {														
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10);
                      break;
            case EP : RB = assoc(TMP->Entity, 11);
                      break;
        } // switch loop
        switch(TMP->WallType)
        {
            case FINOUT	  : 
							if (StandardWallDB[StandardWallType][0] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_FINOUT_pt);
                            break;
            case OUTSIDE_1: 
							if (StandardWallDB[StandardWallType][1] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt);
							break;					  
            case INSIDE_1 :
							if (StandardWallDB[StandardWallType][6] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt);
							break;
            case FININ    :
							if (StandardWallDB[StandardWallType][7] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_FININ_pt);
							break;
        } // switch loop
        ads_entmod(TMP->Entity);
        TMP = TMP->next;
    } // while loop
    //----- Distance process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TMP->WallType)
        {
            case OUTSIDE_1 : 
							if (StandardWallDB[StandardWallType][1] == -1)	break;
							RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                            Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
							break;
            case INSIDE_1  :
							if (StandardWallDB[StandardWallType][6] == -1)	break;
							RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                            Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
							break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
    //----- Data Present Check -----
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
        } // switch loop
    } // for loop
    if (StandardWallType != USER_WallType)
    {
        TMP = MOD_HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            switch(TYPE)
            {
                case SP :
                     RB = assoc(TMP->Entity, 10);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                     }
                     break;
                case EP :
                     RB = assoc(TMP->Entity, 11);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                     }
                     break;
            }
            TMP = TMP->next;
        }
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, MOD_1, 11, MOD_2, RTNONE);
        ads_entmake(Ent);
        ads_relrb(Ent);
        return;
    } // if loop

    //----- Method 2 Process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TYPE)
        {
            case SP :
                 RB = assoc(TMP->Entity, 10);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 } // if loop
                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
							  else
                              {
								  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
                              {
								  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 break;
            case EP :
                 RB = assoc(TMP->Entity, 11);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 } // if loop
                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 } // else loop
                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2  :
                              if (Dist1 > Dist2)
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
    Ent = ads_buildlist(RTDXF0, _T("line"),
                        8, FreeWallLayer, 10, MOD_1, 11, MOD_2, RTNONE);
    ads_entmake(Ent);
    ads_relrb(Ent);
}
*/

/*
void WUD_WallEntityModify2(struct SelectGroup *MOD_HEAD, int TYPE)
{
    int i;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL, *RSP = NULL, *REP = NULL, *Ent = NULL;
    ads_point ModPT, PerPT, IntPT;
    ads_real Dist, Dist1, Dist2;

    //----- Entity Modify -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10); break;
            case EP : RB = assoc(TMP->Entity, 11); break;
        } // switch loop
        switch(TMP->WallType)
        {
            case FINOUT    : Cpoint(RB->resval.rpoint, INT_FINOUT_pt); break;
            case OUTSIDE_1 : Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt); break;
            case INSIDE_1  : Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt); break;
            case FININ     : Cpoint(RB->resval.rpoint, INT_FININ_pt); break;
        } // switch loop
        ads_entmod(TMP->Entity);
        TMP = TMP->next;
    } // while loop
	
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
		} // switch loop
	} // for loop


	if (StandardWallType != USER_WallType)
    {
		TMP = MOD_HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
           switch(TYPE)
            {
                case SP :
                     RB = assoc(TMP->Entity, 10);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_2 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
                case EP :
                     RB = assoc(TMP->Entity, 11);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
            }
            TMP = TMP->next;
        }
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
        ads_entmake(Ent); ads_relrb(Ent);
        return;
    }

    //----- Method 3 Process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
		switch(TYPE)
        {
            case SP :
                 RB = assoc(TMP->Entity, 10);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
							  {
                                  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 1 Process

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
							  {
                                  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 2 Process

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
							  {
                                  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 3 Process

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
					 switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_3_pt,	 // <-----------------	INT_OUTSIDE_1_pt
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_3_pt, PerPT, 0, IntPT);	  //INT_OUTSIDE_1_pt
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), _ttoi(CapDistance), ModPT); 
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), _ttoi(CapDistance), ModPT); 
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 4 Process

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 5 Process

                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 }
                 break;
            case EP :
                 RB = assoc(TMP->Entity, 11);
                 // Case 1 Process


                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 1 Process

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 2 Process

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 3 Process

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), _ttoi(CapDistance), ModPT);  
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), _ttoi(CapDistance), ModPT);  
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 4 Process

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 5 Process

                 // Case 6 process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90), 
 										StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 6 Process
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
}


void WUD_WallEntityModify3(struct SelectGroup *MOD_HEAD, int TYPE)
{
    int i;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL, *RSP = NULL, *REP = NULL, *Ent = NULL;
    ads_point ModPT, PerPT, IntPT;
    ads_real Dist, Dist1, Dist2;

    //----- Entity Modify -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10); break;
            case EP : RB = assoc(TMP->Entity, 11); break;
        } // switch loop
        switch(TMP->WallType)
        {
            case FINOUT    : Cpoint(RB->resval.rpoint, INT_FINOUT_pt); break;
            case OUTSIDE_1 : Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt); break;
            case INSIDE_1  : Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt); break;
            case FININ     : Cpoint(RB->resval.rpoint, INT_FININ_pt); break;
        } // switch loop
        ads_entmod(TMP->Entity);
        TMP = TMP->next;
    } // while loop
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
        } // switch loop
    } // for loop

    if (StandardWallType != USER_WallType)
    {
        TMP = MOD_HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            switch(TYPE)
            {
                case SP :
                     RB = assoc(TMP->Entity, 10);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
                case EP :
                     RB = assoc(TMP->Entity, 11);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
            }
            TMP = TMP->next;
        }
        Ent = ads_buildlist(RTDXF0, _T("line"),  
                            8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
        ads_entmake(Ent); ads_relrb(Ent);
        return;
    }

    //----- Method 4 Process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TYPE)
        {
            case SP :
                 RB = assoc(TMP->Entity, 10);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3];
//							  }	
                              
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 1 Process End

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4];
//							  }	

                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 2 Process End

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 3 Process End

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), _ttoi(CapDistance), ModPT);  
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), _ttoi(CapDistance), ModPT);  
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 4 Process End

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 5 Process End

                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
							  }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 6 Process End
                 break;
            case EP :
                 RB = assoc(TMP->Entity, 11);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 1 Process End

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              
							  }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 2 Process End

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 3 Process End

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), _ttoi(CapDistance), ModPT);  
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_3_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_3_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), _ttoi(CapDistance), ModPT);  
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 4 Process End

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 5 Process End

                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
//							  if(WALL == 1)
//							  {
//								  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
//							  }
//							  else
//							  {
//								  distance = StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4];
//							  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),  
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 6 Process End
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
}
*/


//blocked by iknow
/*
void WALL_CloseProcess(void)
{
    struct SelectGroup *TMP_SP = NULL, *TMP_EP = NULL;
    struct resbuf *RB_SP = NULL, *RB_EP = NULL;
	int loop_chk=1;

    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_1, WALL_CloseEnd_2);
    WallPointProcess(WALL_CloseEnd_1, INTERS_1);
    WallPointProcess(WALL_CloseEnd_2, INTERS_2);
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_3);
    WallPointProcess(WALL_StartPoint, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		WallEntityModify(GRP_2, EP);
	}

    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_1);
    WallPointProcess(WALL_StartPoint, INTERS_2);
    WallAngleProcess(WALL_StartPoint, WALL_ClosePoint);
    WallPointProcess(WALL_StartPoint, INTERS_3);
    WallPointProcess(WALL_ClosePoint, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		WallEntityModify(GRP_HEAD, SP);
	}

    TMP_SP = GRP_HEAD;
    TMP_EP = GRP_2;
    while (loop_chk)
    {
// if(TMP_SP->WallType == NULL)	return;
	
        switch(TMP_SP->WallType)
        {
            case FINOUT :
            case FININ  :
                 //strcpy(FinishLineLayer, setlayer("C12"));
                 Make_Clayer(FinishLineLayer);
                 break;
            case OUTSIDE_1 :
            case INSIDE_1  :
                 //strcpy(WallLineLayer, setlayer("C02"));
                 Make_Clayer(WallLineLayer);
                 break;
            case OUTSIDE_2 :
            case INSIDE_2  :
            case OUTSIDE_3 :
            case INSIDE_3  :
                 //strcpy(FreeWallLayer, setlayer("C05"));
                 Make_Clayer(FreeWallLayer);
                 break;
        }
        RB_SP = assoc(TMP_SP->Entity, 10);
        RB_EP = assoc(TMP_EP->Entity, 11);
//set_color(4);
        ads_command(RTSTR, _T("line"),  
                    RTPOINT, RB_SP->resval.rpoint,
                    RTPOINT, RB_EP->resval.rpoint,
                    RTSTR, _T(""), RTNONE);  
//set_color(256);
		AddSelectGroup(TMP_SP->WallType, DRAW_TYPE_2);

        if (TMP_SP->WallType == FINOUT || TMP_SP->WallType == FININ)
            autoscale_xdata(_T("ASC_FINISH"));  
        TMP_SP = TMP_SP->next; TMP_EP = TMP_EP->next;
		//if (TMP_SP == NULL && TMP_EP == NULL) break;
		if (TMP_SP == NULL || TMP_EP == NULL) loop_chk = 2;
		if(loop_chk == 2) break;
    }
}
*/

//blocked by iknow
/*
void WUD_CloseProcess(void)
{
    struct SelectGroup *TMP = NULL;

    TMP = GRP_2;
    GRP_2 = NULL;

   // GRP_1 = GRP_2;
   // GRP_2 = NULL;

    OsModeSet(0);
    WALL_IntersClear();

//	WallAngleProcess(WALL_CloseEnd_1, WALL_CloseEnd_2);
//  WallPointProcess(WALL_CloseEnd_1, INTERS_2);
//  WallPointProcess(WALL_CloseEnd_2, INTERS_1);

//  WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
//  WallPointProcess(WALL_CloseEnd_2, INTERS_3);
//  WallPointProcess(WALL_StartPoint, INTERS_4);

    
	WallAngleProcess(WALL_CloseEnd_1, WALL_CloseEnd_2);
    WallPointProcess(WALL_CloseEnd_1, INTERS_1);
    WallPointProcess(WALL_CloseEnd_2, INTERS_2);

    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_3);
    WallPointProcess(WALL_StartPoint, INTERS_4);
	WallLineDrawing(DRAW_TYPE_2);
*/
/*
	set_color(4);
	ads_command(RTSTR, "line", RTPOINT, WALL_CloseEnd_1, RTPOINT, WALL_CloseEnd_2, RTSTR, "", 0);
	set_color(6);
	ads_command(RTSTR, "line", RTPOINT, WALL_CloseEnd_2, RTPOINT, WALL_StartPoint, RTSTR, "", 0);
	//set_color(1);
	//ads_command(RTSTR, "line", RTPOINT, WALL_CloseEnd_2, RTPOINT, WALL_StartPoint, RTSTR, "", 0);
	set_color(256);
  */
//    WallIntersProcess();	// <--- check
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
*/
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
			case 1 : WallEntityModify(TMP, CASE1);
					 WallEntityModify(GRP_2, CASE2);
					 break;
			case 2 : WUD_WallEntityModify1(TMP, EP);
					 WUD_WallEntityModify1(GRP_2, SP);
					 break;
			case 3 : WUD_WallEntityModify2(TMP, EP);
					 WUD_WallEntityModify2(GRP_2, SP);
					 break;
			case 4 : WUD_WallEntityModify3(TMP, EP);
					 WUD_WallEntityModify3(GRP_2, SP);
					 break;
		} // switch loop
	}


    OsModeSet(0);
    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_1);
    WallPointProcess(WALL_StartPoint, INTERS_2);

    WallAngleProcess(WALL_StartPoint, WALL_ClosePoint);
    WallPointProcess(WALL_StartPoint, INTERS_3);
    WallPointProcess(WALL_ClosePoint, INTERS_4);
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
			case 1 : WallEntityModify(GRP_2, CASE1);
					 WallEntityModify(GRP_HEAD, CASE2);
					 break;
			case 2 : WUD_WallEntityModify1(GRP_2, EP);
					 WUD_WallEntityModify1(GRP_HEAD, SP);
					 break;
			case 3 : WUD_WallEntityModify2(GRP_2, EP);
					 WUD_WallEntityModify2(GRP_HEAD, SP);
					 break;
			case 4 : WUD_WallEntityModify3(GRP_2, EP);
					 WUD_WallEntityModify3(GRP_HEAD, SP);
					 break;
		} // switch loop
	}
}
*/

/*----------------------------------------------------------------------------
void WallEntityModify(struct SelectGroup *MOD_HEAD, int TYPE)
{
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL;
	int re=0;

    TMP = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
	TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10); break;
            case EP : RB = assoc(TMP->Entity, 11); break;
            case CASE1 : RB = assoc(TMP->Entity, 11); break;
            case CASE2 : RB = assoc(TMP->Entity, 10); break;
        }
        switch(TMP->WallType)	   //if (StandardWallDB[StandardWallType][2] != -1)
        {
            case FINOUT    : 
				if (StandardWallDB[StandardWallType][0] == -1)	break;//if(INT_FINOUT_pt[0] <= 0)	
				Cpoint(RB->resval.rpoint, INT_FINOUT_pt);
				break;
            case OUTSIDE_1 :
				if (StandardWallDB[StandardWallType][1] == -1)	break;//if(INT_OUTSIDE_1_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt);
                break;
            case OUTSIDE_2 : 
				if (StandardWallDB[StandardWallType][2] == -1)	break;//if(INT_OUTSIDE_2_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
				break;
            case OUTSIDE_3 : 
				if (StandardWallDB[StandardWallType][3] == -1)	break;//if(INT_OUTSIDE_3_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                break;
            case INSIDE_3  : 
				if (StandardWallDB[StandardWallType][4] == -1)	break;//if(INT_INSIDE_3_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                break;
            case INSIDE_2  : 
				if (StandardWallDB[StandardWallType][5] == -1)	break;//if(INT_INSIDE_2_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                break;
            case INSIDE_1  : 
				if (StandardWallDB[StandardWallType][6] == -1)	break;//if(INT_INSIDE_1_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt);
                break;
            case FININ     : 
				if (StandardWallDB[StandardWallType][7] == -1)	break;//if(INT_FININ_pt[0] <= 0)	break;
				Cpoint(RB->resval.rpoint, INT_FININ_pt);
                break;
        }
        re = ads_entmod(TMP->Entity);
		if(re == RTREJ || re == RTERROR)
		{
			ads_printf(_T("\n ACAD can't update database."));  
		}
        TMP = TMP->next;
    }
}

/*----------------------------------------------------------------------------
void WUD_WallEntityModify1(struct SelectGroup *MOD_HEAD, int TYPE)
{
    int i;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL, *Ent = NULL, *RSP = NULL, *REP = NULL;
    ads_point MOD_1, MOD_2;
    ads_real Dist1, Dist2;
       //----- Entity Modify -----
    TMP = (struct SelectGroup *) malloc(sizeof(struct SelectGroup));
	TMP = MOD_HEAD;
    while (TMP != NULL)
    {														
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10);
                      break;
            case EP : RB = assoc(TMP->Entity, 11);
                      break;
        } // switch loop
        switch(TMP->WallType)
        {
            case FINOUT	  : 
							if (StandardWallDB[StandardWallType][0] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_FINOUT_pt);
                            break;
            case OUTSIDE_1: 
							if (StandardWallDB[StandardWallType][1] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt);
							break;					  
            case INSIDE_1 :
							if (StandardWallDB[StandardWallType][6] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt);
							break;
            case FININ    :
							if (StandardWallDB[StandardWallType][7] == -1)	break;
							Cpoint(RB->resval.rpoint, INT_FININ_pt);
							break;
        } // switch loop
        ads_entmod(TMP->Entity);
        TMP = TMP->next;
    } // while loop
    //----- Distance process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TMP->WallType)
        {
            case OUTSIDE_1 : 
							if (StandardWallDB[StandardWallType][1] == -1)	break;
							RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                            Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
							break;
            case INSIDE_1  :
							if (StandardWallDB[StandardWallType][6] == -1)	break;
							RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                            Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
							break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
    //----- Data Present Check -----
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
        } // switch loop
    } // for loop
    if (StandardWallType != USER_WallType)
    {
        TMP = MOD_HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            switch(TYPE)
            {
                case SP :
                     RB = assoc(TMP->Entity, 10);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                     }
                     break;
                case EP :
                     RB = assoc(TMP->Entity, 11);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_1);
                                       Cpoint(RB->resval.rpoint, MOD_1);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 MOD_2);
                                       Cpoint(RB->resval.rpoint, MOD_2);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                     }
                     break;
            }
            TMP = TMP->next;
        }
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, MOD_1, 11, MOD_2, RTNONE);
        ads_entmake(Ent);
        ads_relrb(Ent);
        return;
    } // if loop

    //----- Method 2 Process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TYPE)
        {
            case SP :
                 RB = assoc(TMP->Entity, 10);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 } // if loop
                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
							  else
                              {
								  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
                              {
								  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(RSP->resval.rpoint,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 break;
            case EP :
                 RB = assoc(TMP->Entity, 11);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 } // if loop
                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 } // else loop
                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              if (Dist1 > Dist2)
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2  :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              if (Dist1 > Dist2)
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][6], MOD_1);
							  }
                              else
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_1);
                                            StandardWallDB[StandardWallType][1], MOD_1);
							  }
                              Cpoint(RB->resval.rpoint, MOD_1);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2  :
                              if (Dist1 > Dist2)
                              {
								  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][6] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][6], MOD_2);
							  }
                              else
							  {
                                  ads_polar(REP->resval.rpoint,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                            //StandardWallDB[StandardWallType][1] + atoi(CapDistance), MOD_2);
                                            StandardWallDB[StandardWallType][1], MOD_2);
							  }
                              Cpoint(RB->resval.rpoint, MOD_2);
                              ads_entmod(TMP->Entity);
                              break;
                     } // switch loop
                 }
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
    Ent = ads_buildlist(RTDXF0, _T("line"), 
                        8, FreeWallLayer, 10, MOD_1, 11, MOD_2, RTNONE);
    ads_entmake(Ent);
    ads_relrb(Ent);
}

/*----------------------------------------------------------------------------
void WUD_WallEntityModify2(struct SelectGroup *MOD_HEAD, int TYPE)
{
    int i;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL, *RSP = NULL, *REP = NULL, *Ent = NULL;
    ads_point ModPT, PerPT, IntPT;
    ads_real Dist, Dist1, Dist2;

    //----- Entity Modify -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10); break;
            case EP : RB = assoc(TMP->Entity, 11); break;
        } // switch loop
        switch(TMP->WallType)
        {
            case FINOUT    : Cpoint(RB->resval.rpoint, INT_FINOUT_pt); break;
            case OUTSIDE_1 : Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt); break;
            case INSIDE_1  : Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt); break;
            case FININ     : Cpoint(RB->resval.rpoint, INT_FININ_pt); break;
        } // switch loop
        ads_entmod(TMP->Entity);
        TMP = TMP->next;
    } // while loop
	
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
		} // switch loop
	} // for loop

    if (StandardWallType != USER_WallType)
    {
        TMP = MOD_HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            switch(TYPE)
            {
                case SP :
                     RB = assoc(TMP->Entity, 10);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_2 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
                case EP :
                     RB = assoc(TMP->Entity, 11);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
            }
            TMP = TMP->next;
        }
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
        ads_entmake(Ent); ads_relrb(Ent);
        return;
    }

    //----- Method 3 Process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TYPE)
        {
            case SP :
                 RB = assoc(TMP->Entity, 10);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
							  {
                                  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 1 Process

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
							  {
                                  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 2 Process

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
							  {
                                  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 3 Process

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 4 Process

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 5 Process

                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 }
                 break;
            case EP :
                 RB = assoc(TMP->Entity, 11);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 1 Process

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 2 Process

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 3 Process

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 4 Process

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90),
                                        StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5],
                                        PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 5 Process

                 // Case 6 process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
							  //if(WALL == 1)
							  //{
							//	  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
							  //}
							  //else
							  //{
						//		  distance = StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4];
						//	  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(90), 
 										StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 6 Process
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
}



//----------------------------------------------------------------------------
void WUD_WallEntityModify3(struct SelectGroup *MOD_HEAD, int TYPE)
{
    int i;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL, *RSP = NULL, *REP = NULL, *Ent = NULL;
    ads_point ModPT, PerPT, IntPT;
    ads_real Dist, Dist1, Dist2;

    //----- Entity Modify -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10); break;
            case EP : RB = assoc(TMP->Entity, 11); break;
        } // switch loop
        switch(TMP->WallType)
        {
            case FINOUT    : Cpoint(RB->resval.rpoint, INT_FINOUT_pt); break;
            case OUTSIDE_1 : Cpoint(RB->resval.rpoint, INT_OUTSIDE_1_pt); break;
            case INSIDE_1  : Cpoint(RB->resval.rpoint, INT_INSIDE_1_pt); break;
            case FININ     : Cpoint(RB->resval.rpoint, INT_FININ_pt); break;
        } // switch loop
        ads_entmod(TMP->Entity);
        TMP = TMP->next;
    } // while loop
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
        } // switch loop
    } // for loop

    if (StandardWallType != USER_WallType)
    {
        TMP = MOD_HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            switch(TYPE)
            {
                case SP :
                     RB = assoc(TMP->Entity, 10);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 :
                                       ads_polar(RSP->resval.rpoint,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
                case EP :
                     RB = assoc(TMP->Entity, 11);
                     switch(StandardWallType)
                     {
                         case NONE_WallType_350 : case OUTSIDE_WallType_350 :
                         case INSIDE_WallType_350 : case BOTH_WallType_350 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_2 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][5] -
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                         case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
                         case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 :
                                       Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 //StandardWallDB[StandardWallType][6] + atoi(CapDistance),
                                                 StandardWallDB[StandardWallType][6],
                                                 ModPT);
                                       Cpoint(RB->resval.rpoint, ModPT);
                                       ads_entmod(TMP->Entity);
                                       ads_polar(ModPT,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint) - DTR(90),
                                                 StandardWallDB[StandardWallType][3] +
                                                 StandardWallDB[StandardWallType][4], PerPT);
                                       break;
                              }
                              break;
                     }
                     break;
            }
            TMP = TMP->next;
        }
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
        ads_entmake(Ent); ads_relrb(Ent);
        return;
    }

    //----- Method 4 Process -----
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TYPE)
        {
            case SP :
                 RB = assoc(TMP->Entity, 10);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
							  ///*if(WALL == 1)
							  //{
							//	  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
							 // }
							 // else
							 // {
						//		  distance = StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3];
						//	  }	
                              
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 1 Process End

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
						//	  /*if(WALL == 1)
						//	  {
						//		  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
						//	  }
						//	  else
						//	  {
						//		  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4];
						//	  }	

                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 2 Process End

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 3 Process End

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 4 Process End

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
				//			  /*if(WALL == 1)
				///			  {
				//				  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
				//			  }
				//			  else
				//			  {
				//				  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5];
				//			  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 5 Process End

                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
							  }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     }
                 } // Case 6 Process End
                 break;
            case EP :
                 RB = assoc(TMP->Entity, 11);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case OUTSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) - atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] - StandardWallDB[StandardWallType][3], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 1 Process End

                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              
							  }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 2 Process End

                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_2 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][2] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 3 Process End

                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_3 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 4 Process End

                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case OUTSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_OUTSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
					//		  /*if(WALL == 1)
					//		  {
					//			  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
					//		  }
					//		  else
					//		  {
					//			  distance = StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5];
					//		  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][3] + StandardWallDB[StandardWallType][5], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"), 
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 5 Process End

                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(TMP->WallType)
                     {
                         case INSIDE_2 :
                              Cpoint(RB->resval.rpoint, INT_INSIDE_2_pt);
                              ads_entmod(TMP->Entity);
                              break;
                         case INSIDE_3 :
                              Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              Cpoint(RB->resval.rpoint, INT_INSIDE_3_pt);
                              ads_entmod(TMP->Entity);
                              Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                              if (StandardWallDB[StandardWallType][1] > StandardWallDB[StandardWallType][6])
                              {
								  Dist = StandardWallDB[StandardWallType][1] * 2.0;
							  }
                              else
							  {
                                  Dist = StandardWallDB[StandardWallType][6] * 2.0;
							  }
                              if (Dist1 < Dist2)
                              {
                                  ads_polar(INT_OUTSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(270),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_OUTSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
                              else
                              {
                                  ads_polar(INT_INSIDE_1_pt,
                                            ads_angle(RSP->resval.rpoint, REP->resval.rpoint) + DTR(90),
                                            Dist, PerPT);
                                  ads_inters(RSP->resval.rpoint, REP->resval.rpoint,
                                             INT_INSIDE_1_pt, PerPT, 0, IntPT);
                                  //ads_polar(IntPT,
                                  //          ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                  //          atoi(CapDistance), ModPT);
                                  ads_polar(IntPT,
                                            ads_angle(REP->resval.rpoint, RSP->resval.rpoint), 0.0, ModPT);
                                  Cpoint(RB->resval.rpoint, ModPT);
                                  ads_entmod(TMP->Entity);
                              }
						//	  /*if(WALL == 1)
						//	  {
						//		  distance = atoi(vector_thick[cap_wall[1]]+1) + atoi(vector_thick[cap_wall[0]]+1);
						//	  }
						//	  else
						//	  {
						//		  distance = StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4];
						//	  }	
                              ads_polar(ModPT,
                                        ads_angle(RSP->resval.rpoint, REP->resval.rpoint) - DTR(270), 
										StandardWallDB[StandardWallType][5] - StandardWallDB[StandardWallType][4], PerPT);
                              Ent = ads_buildlist(RTDXF0, _T("line"),
                                                  8, FreeWallLayer, 10, ModPT, 11, PerPT, RTNONE);
                              ads_entmake(Ent); ads_relrb(Ent);
                              break;
                     } // switch loop
                 } // Case 6 Process End
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
}

*/

/*----------------------------------------------------------------------------
void WALL_CloseProcess(void)
{
    struct SelectGroup *TMP_SP = NULL, *TMP_EP = NULL;
    struct resbuf *RB_SP = NULL, *RB_EP = NULL;

    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_1, WALL_CloseEnd_2);
    WallPointProcess(WALL_CloseEnd_1, INTERS_1);
    WallPointProcess(WALL_CloseEnd_2, INTERS_2);
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_3);
    WallPointProcess(WALL_StartPoint, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		WallEntityModify(GRP_2, EP);
	}

    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_1);
    WallPointProcess(WALL_StartPoint, INTERS_2);
    WallAngleProcess(WALL_StartPoint, WALL_ClosePoint);
    WallPointProcess(WALL_StartPoint, INTERS_3);
    WallPointProcess(WALL_ClosePoint, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		WallEntityModify(GRP_HEAD, SP);
	}

    TMP_SP = GRP_HEAD;
    TMP_EP = GRP_2;
    while (TRUE)
    {
        switch(TMP_SP->WallType)
        {
            case FINOUT :
            case FININ  :
                 // SetLayer("C12");
                 _tcscpy(FinishLineLayer, setlayer(_T("C12")));  
                 //Make_Clayer(FinishLineLayer);
                 break;
            case OUTSIDE_1 :
            case INSIDE_1  :
                 // SetLayer("C003");
                 _tcscpy(WallLineLayer, setlayer(_T("C02")));  
                 //Make_Clayer(WallLineLayer);
                 break;
            case OUTSIDE_2 :
            case INSIDE_2  :
            case OUTSIDE_3 :
            case INSIDE_3  :
                 // SetLayer("C05");
                 _tcscpy(FreeWallLayer, setlayer(_T("C05")));  
                 //Make_Clayer(FreeWallLayer);
                 break;
        }
        RB_SP = assoc(TMP_SP->Entity, 10);
        RB_EP = assoc(TMP_EP->Entity, 11);
        ads_command(RTSTR, _T("line"),  
                    RTPOINT, RB_SP->resval.rpoint,
                    RTPOINT, RB_EP->resval.rpoint,
                    RTSTR, _T(""), RTNONE);  
        if (TMP_SP->WallType == FINOUT || TMP_SP->WallType == FININ)
            autoscale_xdata(_T("ASC_FINISH"));  
        TMP_SP = TMP_SP->next; TMP_EP = TMP_EP->next;
        if (TMP_SP == NULL && TMP_EP == NULL) break;
    }
}

void WALL_CapProcess(int TYPE)
{
    WALL_IntersClear();
    WallAngleProcess(WALL_StartPoint, WALL_CapPoint);
    WallPointProcess(WALL_StartPoint, INTERS_1);
    WallPointProcess(WALL_CapPoint, INTERS_2);
    WallAngleProcess(WALL_CapEnd_1, WALL_CapEnd_2);
    WallPointProcess(WALL_CapEnd_1, INTERS_3);
    WallPointProcess(WALL_CapEnd_2, INTERS_4);
    Cpoint(SP_OUTSIDE_1_pt, INT1_OUTSIDE_1_pt); Cpoint(SP_INSIDE_1_pt, INT1_INSIDE_1_pt);
    Cpoint(EP_OUTSIDE_1_pt, INT4_OUTSIDE_1_pt); Cpoint(EP_INSIDE_1_pt, INT4_INSIDE_1_pt);
    WallCapLineDraw(TYPE);
    WallCapLineDraw1(TYPE);
}
*/


//blocked by iknow
/*
void WallCapLineDraw(int TYPE)
{
    //----- Wall Line Drawing -----
    // Setlayer("C03");
    //Make_Clayer(WallLineLayer);
    strcpy(WallLineLayer, setlayer("C03"));
	switch(TYPE)
    {
        case WALL_ONE  :
             ads_command(RTSTR, "line",
                         RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt,
                         RTSTR, "", RTNONE);
             ads_command(RTSTR, "line",
                         RTPOINT, INT4_OUTSIDE_1_pt, RTPOINT, INT4_INSIDE_1_pt,
                         RTSTR, "", RTNONE);
             break;
        case WALL_MORE :
             ads_command(RTSTR, "line",
                         RTPOINT, SP_OUTSIDE_1_pt, RTPOINT, SP_INSIDE_1_pt,
                         RTSTR, "", RTNONE);
             ads_command(RTSTR, "line",
                         RTPOINT, EP_OUTSIDE_1_pt, RTPOINT, EP_INSIDE_1_pt,
                         RTSTR, "", RTNONE);
             break;
    } // switch loop
    switch(StandardWallType)
    {
        case OUTSIDE_WallType_350   :
        case OUTSIDE_WallType_250_1 :
        case OUTSIDE_WallType_250_2 :
        case OUTSIDE_WallType_200   :
        case OUTSIDE_WallType_180   :
        case OUTSIDE_WallType_150   :
        case OUTSIDE_WallType_120   :
        case OUTSIDE_WallType_100   :
        case OUTSIDE_WallType_80    :
             Make_Clayer(FinishLineLayer);
             //strcpy(FinishLineLayer, setlayer("C12"));
             ads_command(RTSTR, "line",
                         RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_OUTSIDE_1_pt,
                         RTSTR, "", RTNONE);
             ads_command(RTSTR, "line",
                         RTPOINT, INT4_FINOUT_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                         RTSTR, "", RTNONE);
             FIN_WAL_CapProcess(GRP_HEAD, SP, FALSE);
             switch(TYPE)
             {
                 case WALL_ONE  :
                      FIN_WAL_CapProcess(GRP_HEAD, EP, FALSE);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess(GRP_2, EP, FALSE);
                      break;
             }
             break;
        case INSIDE_WallType_350   :
        case INSIDE_WallType_250_1 :
        case INSIDE_WallType_250_2 :
        case INSIDE_WallType_200   :
        case INSIDE_WallType_180   :
        case INSIDE_WallType_150   :
        case INSIDE_WallType_120   :
        case INSIDE_WallType_100   :
        case INSIDE_WallType_80    :
             Make_Clayer(FinishLineLayer);
             //strcpy(FinishLineLayer, setlayer("C12"));
             ads_command(RTSTR, _T("line"),    
                         RTPOINT, INT1_FININ_pt, RTPOINT, INT1_INSIDE_1_pt,
                         RTSTR, _T(""), RTNONE);     
             ads_command(RTSTR, _T("line"),       
                         RTPOINT, INT4_FININ_pt, RTPOINT, INT4_INSIDE_1_pt,
                         RTSTR, _T(""), RTNONE);    
             FIN_WAL_CapProcess(GRP_HEAD, SP, FALSE);
             switch(TYPE)
             {
                 case WALL_ONE  :
                      FIN_WAL_CapProcess(GRP_HEAD, EP, FALSE);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess(GRP_2, EP, FALSE);
                      break;
             }
             break;
        case BOTH_WallType_350   :
        case BOTH_WallType_250_1 :
        case BOTH_WallType_250_2 :
        case BOTH_WallType_200   :
        case BOTH_WallType_180   :
        case BOTH_WallType_150   :
        case BOTH_WallType_120   :
        case BOTH_WallType_100   :
        case BOTH_WallType_80    :
             FIN_WAL_CapProcess(GRP_HEAD, SP, TRUE);
             switch(TYPE)
             {
                 case WALL_ONE  :
                      FIN_WAL_CapProcess(GRP_HEAD, EP, TRUE);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess(GRP_2, EP, TRUE);
                      break;
             }
             break;
        default : FIN_WAL_CapProcess(GRP_HEAD, SP, TRUE);
                  switch(TYPE)
                  {
                      case WALL_ONE  :
                           FIN_WAL_CapProcess(GRP_HEAD, EP, TRUE);
                           break;
                      case WALL_MORE :
                           FIN_WAL_CapProcess(GRP_2, EP, TRUE);
                           break;
                  }
                  break;
    } // switch loop
}


void FIN_WAL_CapProcess(struct SelectGroup *MOD_HEAD, int TYPE, int Doing)
{
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB_SP = NULL, *RB_EP = NULL;

    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RB_SP = assoc(TMP->Entity, 10);
        RB_EP = assoc(TMP->Entity, 11);

		switch(StandardWallType)
        {
            // INSIDE_2 & INSIDE_3 Process
            case NONE_WallType_350 :
                 if (TMP->WallType == INSIDE_2 || TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            // FINOUT & INSIDE_2 & INSIDE_3 Process
            case OUTSIDE_WallType_350 :
                 if (TMP->WallType == FINOUT || TMP->WallType == INSIDE_2 ||
                     TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            // FININ & INSIDE_2 & INSIDE_3 Process
            case INSIDE_WallType_350 :
                 if (TMP->WallType == FININ || TMP->WallType == INSIDE_2 ||
                     TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            // FINOUT & FININ & INSIDE_2 & INSIDE_3 Process
            case BOTH_WallType_350 :
                 if (TMP->WallType == FINOUT || TMP->WallType == FININ ||
                     TMP->WallType == INSIDE_2 || TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            // OUTSIDE_3 & INSIDE_3 Process
            case NONE_WallType_250_1 :
                 if (TMP->WallType == OUTSIDE_3 || TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            // FINOUT & OUTSIDE_3 & INSIDE_3 Process
            case OUTSIDE_WallType_250_1 :
                 if (TMP->WallType == FINOUT || TMP->WallType == OUTSIDE_3 ||
                     TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            // FININ & OUTSIDE_3 & INSIDE_3 Process
            case INSIDE_WallType_250_1 :
                 if (TMP->WallType == FININ || TMP->WallType == OUTSIDE_3 ||
                     TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            // FINOUT & FININ & OUTSIDE_3 & INSIDE_3 Process
            case BOTH_WallType_250_1 :
                 if (TMP->WallType == FINOUT || TMP->WallType == FININ ||
                     TMP->WallType == OUTSIDE_3 || TMP->WallType == INSIDE_3)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200 :
            case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150 :
            case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100 :
            case OUTSIDE_WallType_80    :
                 if (TMP->WallType == FINOUT)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            case INSIDE_WallType_250_2 : case INSIDE_WallType_200 :
            case INSIDE_WallType_180   : case INSIDE_WallType_150 :
            case INSIDE_WallType_120   : case INSIDE_WallType_100 :
            case INSIDE_WallType_80    :
                 if (TMP->WallType == FININ)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
            case BOTH_WallType_250_2 : case BOTH_WallType_200 :
            case BOTH_WallType_180   : case BOTH_WallType_150 :
            case BOTH_WallType_120   : case BOTH_WallType_100 :
            case BOTH_WallType_80    :
                 if (TMP->WallType == FINOUT || TMP->WallType == FININ)
                     CapSubProcess(TMP->Entity, TYPE, TMP->WallType, Doing,
                                   RB_SP->resval.rpoint, RB_EP->resval.rpoint);
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
}

*/

//blocked by iknow
/*
void CapSubProcess(struct resbuf *CAP_HEAD, int CAP_TYPE, int CAP_WallType, int CAP_Doing, ads_point CAP_SP, ads_point CAP_EP)
{
    int TYPE, TmpDist;
    ads_real TmpAngle;
    ads_point TmpPoint;

    TmpAngle = ads_angle(CAP_SP, CAP_EP);
    TmpDist = atoi(CapDistance);
    if (CAP_SP[0] < CAP_EP[0])			{	TYPE = 1;	}
    else if (CAP_SP[0] == CAP_EP[0])
    {
        if (CAP_SP[1] > CAP_EP[1])		{	TYPE = 3;	}
        else if (CAP_SP[1] < CAP_EP[1])	{	TYPE = 4;	}
    }
    else if (CAP_SP[0] > CAP_EP[0])		{	TYPE = 2;	}
    switch(CAP_TYPE)
    {
        case SP :
             switch(TYPE)
             {
                case 1 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_SP, TmpAngle, -25, TmpPoint);
                                 Cpoint(CAP_SP, TmpPoint);
                             }
                         }
                         else
                         {
                             ads_polar(CAP_SP, TmpAngle, TmpDist, TmpPoint);
                             Cpoint(CAP_SP, TmpPoint);
                         }
                         break;
                case 2 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_SP, TmpAngle, -25, TmpPoint);
                                 Cpoint(CAP_SP, TmpPoint);
                             }
                         }
                         else
                         {
                             ads_polar(CAP_SP, TmpAngle, TmpDist, TmpPoint);
                             Cpoint(CAP_SP, TmpPoint);
                         }
                         break;
                case 3 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_SP, TmpAngle, -25, TmpPoint);
                                 CAP_SP[1] = TmpPoint[1];
                             }
                         }
                         else
                         {
                             ads_polar(CAP_SP, TmpAngle, TmpDist, TmpPoint);
                             CAP_SP[1] = TmpPoint[1];
                         }
                         break;
                case 4 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_SP, TmpAngle, -25, TmpPoint);
                                 CAP_SP[1] = TmpPoint[1];
                             }
                         }
                         else
                         {
                             ads_polar(CAP_SP, TmpAngle, TmpDist, TmpPoint);
                             CAP_SP[1] = TmpPoint[1];
                         }
                         break;
             } // switch loop
             break;
        case EP :
             switch(TYPE)
             {
                case 1 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_EP, TmpAngle, 25, TmpPoint);
                                 Cpoint(CAP_EP, TmpPoint);
                             }
                         }
                         else
                         {
                             ads_polar(CAP_EP, TmpAngle, -TmpDist, TmpPoint);
                             Cpoint(CAP_EP, TmpPoint);
                         }
                         break;
                case 2 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_EP, TmpAngle, 25, TmpPoint);
                                 Cpoint(CAP_EP, TmpPoint);
                             }
                         }
                         else
                         {
                             ads_polar(CAP_EP, TmpAngle, -TmpDist, TmpPoint);
                             Cpoint(CAP_EP, TmpPoint);
                         }
                         break;
                case 3 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_EP, TmpAngle, 25, TmpPoint);
                                 Cpoint(CAP_EP, TmpPoint);
                             }
                         }
                         else
                         {
                             ads_polar(CAP_EP, TmpAngle, -TmpDist, TmpPoint);
                             Cpoint(CAP_EP, TmpPoint);
                         }
                         break;
                case 4 : if (CAP_WallType == FINOUT || CAP_WallType == FININ)
                         {
                             if (CAP_Doing)
                             {
                                 ads_polar(CAP_EP, TmpAngle, 25, TmpPoint);
                                 Cpoint(CAP_EP, TmpPoint);
                             }
                         }
                         else
                         {
                             ads_polar(CAP_EP, TmpAngle, -TmpDist, TmpPoint);
                             Cpoint(CAP_EP, TmpPoint);
                         }
                         break;
             } // switch loop
             break;
    } // switch loop
    ads_entmod(CAP_HEAD);
}
*/

//blocked by iknow
/*

void WallCapLineDraw1(int TYPE)
{
	FIN_WAL_CapProcess1(GRP_HEAD, SP);
    switch(TYPE)
    {
        case WALL_ONE  :
             FIN_WAL_CapProcess1(GRP_HEAD, EP);
             break;
        case WALL_MORE :
             FIN_WAL_CapProcess1(GRP_2, EP);
             break;
    } // switch loop
}


void FIN_WAL_CapProcess1(struct SelectGroup *MOD_HEAD, int TYPE)
{
    struct SelectGroup *TMP = NULL;
    struct resbuf *RB = NULL;
    ads_point A1, A2, A3, A4, B1, B2, B3, B4;

    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        switch(TYPE)
        {
            case SP : RB = assoc(TMP->Entity, 10); break;
            case EP : RB = assoc(TMP->Entity, 11); break;
        }
        switch(TMP->WallType)
        {
            case FINOUT    : Cpoint(A1, RB->resval.rpoint);
                             break;
            case OUTSIDE_1 : Cpoint(A2, RB->resval.rpoint);
                             break;
            case OUTSIDE_2 : Cpoint(A3, RB->resval.rpoint);
                             break;
            case OUTSIDE_3 : Cpoint(A4, RB->resval.rpoint);
                             break;
            case INSIDE_3  : Cpoint(B4, RB->resval.rpoint);
                             break;
            case INSIDE_2  : Cpoint(B3, RB->resval.rpoint);
                             break;
            case INSIDE_1  : Cpoint(B2, RB->resval.rpoint);
                             break;
            case FININ     : Cpoint(B1, RB->resval.rpoint);
                             break;
        }
        TMP = TMP->next;
    }
    switch(StandardWallType)
    {
        case NONE_WallType_350 :
        case OUTSIDE_WallType_350 :
        case INSIDE_WallType_350 :
             CAP_FreeWallDraw1(B3, B4);
             break;
        case NONE_WallType_250_1 :
        case OUTSIDE_WallType_250_1 :
        case INSIDE_WallType_250_1 :
             CAP_FreeWallDraw2(A4, B4);
             break;
        case BOTH_WallType_350 :
             CAP_FreeWallDraw1(B3, B4);
             CAP_FinishWallDraw(A1, B1);
             break;
        case BOTH_WallType_250_1 :
             CAP_FreeWallDraw2(A4, B4);
             CAP_FinishWallDraw(A1, B1);
             break;
        case BOTH_WallType_250_2 : case BOTH_WallType_200 :
        case BOTH_WallType_180   : case BOTH_WallType_150 :
        case BOTH_WallType_120   : case BOTH_WallType_100 :
        case BOTH_WallType_80 :
             CAP_FinishWallDraw(A1, B1);
             break;
    }
}


void CAP_FreeWallDraw1(ads_point PT1, ads_point PT2)
{
    // SetLayer("C05");
    Make_Clayer(FreeWallLayer);
    //strcpy(FreeWallLayer, setlayer("C05"));
    ads_command(RTSTR, _T("line"), RTPOINT, PT1, RTPOINT, PT2, RTSTR, _T(""), RTNONE); 
}


void CAP_FreeWallDraw2(ads_point PT1, ads_point PT2)
{
    // SetLayer("C05");
    Make_Clayer(FreeWallLayer);
    //strcpy(FreeWallLayer, setlayer("C05"));
    ads_command(RTSTR, _T("line"), RTPOINT, PT1, RTPOINT, PT2, RTSTR, _T(""), RTNONE); 
}


void CAP_FinishWallDraw(ads_point PT1, ads_point PT2)
{
    Make_Clayer(FinishLineLayer);
    //strcpy(FinishLineLayer, setlayer("C12"));
    ads_command(RTSTR, _T("line"), RTPOINT, PT1, RTPOINT, PT2, RTSTR, _T(""), RTNONE); 
    autoscale_xdata(_T("ASC_FINISH")); 
}
*/



//----------------------------------------------------------------------------
// WCL
//----------------------------------------------------------------------------

//blocked by iknow
/*

void CenterIntersStore(ads_point PT)
{
    struct WALL_INT *TMP = NULL, *P = NULL;

    if (WALL_INT_HEAD == NULL)
    {
        WALL_INT_HEAD = (struct WALL_INT *) malloc(sizeof(struct WALL_INT));
        Cpoint(WALL_INT_HEAD->POINT, PT);
        WALL_INT_HEAD->next = NULL;
    }
    else
    {
        TMP = WALL_INT_HEAD;
        while (TRUE)
        {
            if (TMP->next == NULL) break;
            TMP = TMP->next;
        }
        P = (struct WALL_INT *) malloc(sizeof(struct WALL_INT));
        Cpoint(P->POINT, PT);
        P->next = NULL;
        TMP->next = P;
    }
}


void StartEndPtStore(ads_point SP1, ads_point EP1, ads_point PICK1)
{
    struct SP_EP *TMP = NULL, *P = NULL;

    if (SP_EP_HEAD == NULL)
    {
        SP_EP_HEAD = (struct SP_EP *) malloc(sizeof(struct SP_EP));
        Cpoint(SP_EP_HEAD->SP_PT, SP1);
        Cpoint(SP_EP_HEAD->EP_PT, EP1);
        Cpoint(SP_EP_HEAD->PICK, PICK1);
        SP_EP_HEAD->next = NULL;
    }
    else
    {
        TMP = SP_EP_HEAD;
        while (TRUE)
        {
            if (TMP->next == NULL) break;
            TMP = TMP->next;
        }
        P = (struct SP_EP *) malloc(sizeof(struct SP_EP));
        Cpoint(P->SP_PT, SP1);
        Cpoint(P->EP_PT, EP1);
        Cpoint(P->PICK, PICK1);
        P->next = NULL;
        TMP->next = P;
    }
}


void WCL_PointDraw(void)
{
    int result;
    unsigned short PointNum = 0;
    TCHAR YesNo[2] = _T("N"); 
    struct WALL_INT *TMP = NULL;

    TMP = WALL_INT_HEAD;
    while (TRUE)
    {
        if (TMP->next == NULL) break;
        TMP = TMP->next;
        PointNum++;
    }
    switch(PointNum)
    {
        case 0 : OsModeSet(0);
                 WALL_IntersClear();
                 WallAngleProcess(SP_EP_HEAD->SP_PT, SP_EP_HEAD->EP_PT);
                 WallPointProcess(SP_EP_HEAD->SP_PT, INTERS_1);
                 WallPointProcess(SP_EP_HEAD->EP_PT, INTERS_2);
                 WallLineDrawing(DRAW_TYPE_1);

                 result = ads_getstring(0, _T("\n>> Cap <No> ? [Y]es/[N]o : "), YesNo); 
                 if (result == RTCAN)
				 {
					if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	} 
					return;
				 }
				 else if(result != RTNORM)	{	return;	}
                 if (_tcscmp(_tcsupr(YesNo), _T("Y")) == 0) 
                 {
                     OsModeSet(0);
                     WALL_IntersClear();
                     WallAngleProcess(SP_EP_HEAD->SP_PT, SP_EP_HEAD->EP_PT);
                     WallPointProcess(SP_EP_HEAD->SP_PT, INTERS_1);
                     WallAngleProcess(SP_EP_HEAD->SP_PT, SP_EP_HEAD->EP_PT);
                     WallPointProcess(SP_EP_HEAD->EP_PT, INTERS_4);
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
                 }
                 else if (_tcscmp(_tcsupr(YesNo), _T("N")) == 0)  
                 {
					if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	} 
				 }
                 break;
        case 1 : WCL_Modify(WCL_MOD1);
                 break;
        default : WCL_Modify(WCL_MOD2);
                  break;
    }
}
*/

//blocked by iknow
/*
void WallCapLineDraw2(int TYPE)
{
    int i,col=0,ncol=0;
	int FINOUT_Chk = FALSE, FININ_Chk = FALSE;

    if (StandardWallDB[StandardWallType][0] != -1) FINOUT_Chk = TRUE;
    if (StandardWallDB[StandardWallType][7] != -1) FININ_Chk = TRUE;

	//Eun code ------------- 98.1.15
	//'COL' layer만 있을경우 검사
	for(i=0;i<8;i++)
	{
		if (StandardWallDB[StandardWallType][i] != -1)		col++;	
		else		ncol++;
	}

    // SetLayer("C03");
    //Make_Clayer(WallLineLayer);
    strcpy(WallLineLayer, setlayer("C03"));
    ads_command(RTSTR, "line",
                RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt,
                RTSTR, "", RTNONE);
    ads_command(RTSTR, "line",
                RTPOINT, INT4_OUTSIDE_1_pt, RTPOINT, INT4_INSIDE_1_pt,
                RTSTR, "", RTNONE);
	
	//Eun code ------------- 98.1.15
	//'COL' layer만 있을경우엔 이후 실행을 안한다.
	if(ncol == 0)	return;

	if (FINOUT_Chk == FALSE && FININ_Chk == FALSE)
    {

      if (FINOUT_Chk == FALSE && FININ_Chk == FALSE)
        WUD_CapModify(GRP_HEAD, SP, NONE);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, NONE); break;
            case WALL_MORE : WUD_CapModify(GRP_2, EP, NONE); break;
        }
    }
    else if (FINOUT_Chk == TRUE && FININ_Chk == FALSE)
    {
        WUD_CapModify(GRP_HEAD, SP, OUTSIDE);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, OUTSIDE); break;
            case WALL_MORE : WUD_CapModify(GRP_2, EP, OUTSIDE); break;
        }
        Make_Clayer(FinishLineLayer);
        //strcpy(FinishLineLayer, setlayer("C12"));
        ads_command(RTSTR, _T("line"), 
                    RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_OUTSIDE_1_pt,
                    RTSTR, _T(""), RTNONE); 
        ads_command(RTSTR, _T("line"), 
                    RTPOINT, INT4_FINOUT_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                    RTSTR, _T(""), RTNONE); 
    }
    else if (FINOUT_Chk == FALSE && FININ_Chk == TRUE)
    {
        WUD_CapModify(GRP_HEAD, SP, NONE);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, INSIDE); break;
            case WALL_MORE : WUD_CapModify(GRP_2, EP, INSIDE); break;
        }
        Make_Clayer(FinishLineLayer);
        //strcpy(FinishLineLayer, setlayer("C12"));
        ads_command(RTSTR, _T("line"), 
                    RTPOINT, INT1_FININ_pt, RTPOINT, INT1_INSIDE_1_pt,
                    RTSTR, _T(""), RTNONE); 
        ads_command(RTSTR, _T("line"), 
                    RTPOINT, INT4_FININ_pt, RTPOINT, INT4_INSIDE_1_pt,
                    RTSTR, _T(""), RTNONE); 
    }
    else if (FINOUT_Chk == TRUE && FININ_Chk == TRUE)
    {
        WUD_CapModify(GRP_HEAD, SP, BOTH);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, BOTH); break;
            case WALL_MORE : WUD_CapModify(GRP_2, EP, BOTH); break;
        }
    }
}
*/


//blocked by iknow
/*
void WCL_Modify(int TYPE)
{
    int Ang1, Ang2, Ang3, flag = TRUE, retCode;
    char Choice[3]="";
    ads_point FOUT, OUT1, OUT2, OUT3, IN3, IN2, IN1, FIN;
    ads_point Cap1, Cap2, Int;
    struct WALL_INT *TMP = NULL, *TMP_NEXT = NULL;
    struct SP_EP *TMP1 = NULL;
    struct resbuf *HSP = NULL, *HEP = NULL, *LSP = NULL, *LEP = NULL;
    struct SelectGroup *HeadGRP = NULL, *LastGRP = NULL;
    struct resbuf *RHSP = NULL, *RHEP = NULL, *RLSP = NULL, *RLEP = NULL;

    WALL_IntersClear();
    TMP = WALL_INT_HEAD;
    TMP_NEXT = WALL_INT_HEAD;
    TMP1 = SP_EP_HEAD;
    Ang1 = (int) ads_angle(TMP1->PICK, TMP->POINT);
    Ang2 = (int) ads_angle(TMP1->PICK, TMP1->SP_PT);
    Ang3 = (int) ads_angle(TMP1->PICK, TMP1->EP_PT);
    if (Ang1 == Ang3)
    {
        OsModeSet(0);
        WallAngleProcess(TMP1->SP_PT, TMP1->EP_PT);
        WallPointProcess(TMP1->SP_PT, INTERS_1);

       	if(Compare_Point_Empty(TMP->POINT) == 0)
		{
			WallPointProcess(TMP1->EP_PT, INTERS_2);
		}
		else
		{
			WallPointProcess(TMP->POINT, INTERS_2);
		}
        Cpoint(FOUT, INT1_FINOUT_pt); Cpoint(OUT1, INT1_OUTSIDE_1_pt);
        Cpoint(OUT2, INT1_OUTSIDE_2_pt); Cpoint(OUT3, INT1_OUTSIDE_3_pt);
        Cpoint(IN3, INT1_INSIDE_3_pt); Cpoint(IN2, INT1_INSIDE_2_pt);
        Cpoint(IN1, INT1_INSIDE_1_pt); Cpoint(FIN, INT1_FININ_pt);
        Cpoint(WALL_StartPoint, TMP1->SP_PT); Cpoint(WALL_ClosePoint, TMP1->EP_PT);
        Cpoint(WALL_CapEnd_1, TMP1->SP_PT); Cpoint(WALL_CapEnd_2, TMP->POINT);
        Cpoint(Cap1, WALL_CapEnd_1); Cpoint(Cap2, WALL_CapEnd_2);
    }
    else
    {
        OsModeSet(0);
        WallAngleProcess(TMP1->EP_PT, TMP1->SP_PT);
        WallPointProcess(TMP1->EP_PT, INTERS_1);
       	if(Compare_Point_Empty(TMP->POINT) == 0)
		{
			WallPointProcess(TMP1->SP_PT, INTERS_2);
		}
		else
		{
			WallPointProcess(TMP->POINT, INTERS_2);
		}
        Cpoint(FOUT, INT1_FINOUT_pt); Cpoint(OUT1, INT1_OUTSIDE_1_pt);
        Cpoint(OUT2, INT1_OUTSIDE_2_pt); Cpoint(OUT3, INT1_OUTSIDE_3_pt);
        Cpoint(IN3, INT1_INSIDE_3_pt); Cpoint(IN2, INT1_INSIDE_2_pt);
        Cpoint(IN1, INT1_INSIDE_1_pt); Cpoint(FIN, INT1_FININ_pt);
        Cpoint(WALL_StartPoint, TMP1->EP_PT); Cpoint(WALL_ClosePoint, TMP1->SP_PT);
        Cpoint(WALL_CapEnd_1, TMP1->EP_PT); Cpoint(WALL_CapEnd_2, TMP->POINT);
        Cpoint(Cap1, WALL_CapEnd_1); Cpoint(Cap2, WALL_CapEnd_2);
    }
    Cpoint(SP_FINOUT_pt, INT1_FINOUT_pt); Cpoint(SP_FININ_pt, INT1_FININ_pt);
    Cpoint(SP_OUTSIDE_1_pt, INT1_OUTSIDE_1_pt); Cpoint(SP_INSIDE_1_pt, INT1_INSIDE_1_pt);
    WallLineDrawing(DRAW_TYPE_1); // first

    GRP_1 = GRP_HEAD;
    TMP1 = TMP1->next;
    Ang1 = (int) ads_angle(TMP1->PICK, TMP->POINT);
    Ang2 = (int) ads_angle(TMP1->PICK, TMP1->SP_PT);
    Ang3 = (int) ads_angle(TMP1->PICK, TMP1->EP_PT);
    if (Ang1 == Ang2)
    {
        OsModeSet(0);
        WallAngleProcess(TMP1->SP_PT, TMP1->EP_PT);
        if(Compare_Point_Empty(TMP->POINT) == 0)
		{
			WallPointProcess(TMP1->SP_PT, INTERS_3);
			Cpoint(WALL_CapEnd_3, TMP1->SP_PT);
		}
		else
		{
			WallPointProcess(TMP->POINT, INTERS_3);
			Cpoint(WALL_CapEnd_3, TMP->POINT);
		}
        
        if (TYPE == WCL_MOD1)
        {
            WallPointProcess(TMP1->EP_PT, INTERS_4);
            Cpoint(WALL_CapEnd_4, TMP1->EP_PT);
        }
        else if (TYPE == WCL_MOD2)
        {
            TMP_NEXT = TMP_NEXT->next;
            if(Compare_Point_Empty(TMP_NEXT->POINT) == 0)
			{
				WallPointProcess(TMP1->EP_PT, INTERS_4);
				Cpoint(WALL_CapEnd_4, TMP1->EP_PT);
			}
			else
			{
				WallPointProcess(TMP_NEXT->POINT, INTERS_4);  
				Cpoint(WALL_CapEnd_4, TMP_NEXT->POINT);
			}
            
        }
    }
    else
    {
        OsModeSet(0);
        WallAngleProcess(TMP1->EP_PT, TMP1->SP_PT);
        if(Compare_Point_Empty(TMP->POINT) == 0)
		{
			WallPointProcess(TMP1->EP_PT, INTERS_3);
			Cpoint(WALL_CapEnd_3, TMP1->EP_PT);
		}
		else
		{
			WallPointProcess(TMP->POINT, INTERS_3);	 
			Cpoint(WALL_CapEnd_3, TMP->POINT);
		}
        
        if (TYPE == WCL_MOD1)
        {
            WallPointProcess(TMP1->SP_PT, INTERS_4);
            Cpoint(WALL_CapEnd_4, TMP1->SP_PT);
        }
        else if (TYPE == WCL_MOD2)
        {
            
            if(Compare_Point_Empty(TMP_NEXT->POINT) == 0)
			{
				WallPointProcess(TMP1->SP_PT, INTERS_4);
				Cpoint(WALL_CapEnd_4, TMP1->SP_PT);
			}
			else
			{
				TMP_NEXT = TMP_NEXT->next;
				WallPointProcess(TMP_NEXT->POINT, INTERS_4);
				Cpoint(WALL_CapEnd_4, TMP_NEXT->POINT);
			}
            
        }
    }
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
			case 1 : WallEntityModify(GRP_1, CASE1);
					 WallEntityModify(GRP_2, CASE2);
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
    while (flag)
    {
         if (TYPE == WCL_MOD1) break;
         TMP = TMP->next;
         if (TMP->next == NULL)
         {
             HSP = assoc(WCL_EntHead, 10); HEP = assoc(WCL_EntHead, 11);
             LSP = assoc(WCL_EntLast, 10); LEP = assoc(WCL_EntLast, 11);
             if (ads_inters(HSP->resval.rpoint, HEP->resval.rpoint,
                            LSP->resval.rpoint, LEP->resval.rpoint, 0, Int) == RTNORM)
             {
                 HeadGRP = GRP_HEAD;
                 while (HeadGRP != NULL)
                 {
                     RHSP = assoc(HeadGRP->Entity, 10);
                     RHEP = assoc(HeadGRP->Entity, 11);
                     LastGRP = GRP_2;
                     while (LastGRP != NULL)
                     {
                         if (HeadGRP->WallType == LastGRP->WallType)
                         {
                             RLSP = assoc(LastGRP->Entity, 10);
                             RLEP = assoc(LastGRP->Entity, 11);
                             ads_inters(RHSP->resval.rpoint, RHEP->resval.rpoint,
                                        RLSP->resval.rpoint, RLEP->resval.rpoint, 0, Int);
                             switch(HeadGRP->WallType)
                             {
                                 case FINOUT :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                                 case OUTSIDE_1 :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                                 case OUTSIDE_2 :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                                 case OUTSIDE_3 :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                                 case INSIDE_3 :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                                 case INSIDE_2 :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                                 case INSIDE_1 :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                                 case FININ :
                                      Cpoint(RHSP->resval.rpoint, Int);
                                      ads_entmod(HeadGRP->Entity);
                                      break;
                             }

                             switch(LastGRP->WallType)
                             {
                                 case FINOUT :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                                 case OUTSIDE_1 :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                                 case OUTSIDE_2 :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                                 case OUTSIDE_3 :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                                 case INSIDE_3 :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                                 case INSIDE_2 :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                                 case INSIDE_1 :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                                 case FININ :
                                      Cpoint(RLEP->resval.rpoint, Int);
                                      ads_entmod(LastGRP->Entity);
                                      break;
                             }
                         }
                         LastGRP = LastGRP->next;
                     }
                     HeadGRP = HeadGRP->next;
                 }
				 
                 if (StandardWallType != USER_WallType)
                 {		WCL_CornerProcess1(GRP_HEAD, GRP_2);	}
                 else
				 {		WCL_CornerProcess2(GRP_HEAD, GRP_2);	}
				 
             }
             break;
         }
         WALL_IntersClear();
         Ang1 = (int) ads_angle(TMP1->PICK, TMP->POINT);
         Ang2 = (int) ads_angle(TMP1->PICK, TMP1->SP_PT);
         Ang3 = (int) ads_angle(TMP1->PICK, TMP1->EP_PT);
         if (Ang1 == Ang3)
         {
            OsModeSet(0);
            WallAngleProcess(TMP1->SP_PT, TMP1->EP_PT);
            WallPointProcess(TMP1->SP_PT, INTERS_1);
            Cpoint(WALL_CapEnd_1, TMP1->SP_PT);
            if(Compare_Point_Empty(TMP->POINT) == 0)
			{
				WallPointProcess(TMP1->EP_PT, INTERS_2);
				Cpoint(WALL_CapEnd_2, TMP1->EP_PT);
			}
			else
			{
				WallPointProcess(TMP->POINT, INTERS_2);	
				Cpoint(WALL_CapEnd_2, TMP->POINT);
			}
            
         } // if loop
         else
         {
             OsModeSet(0);
             WallAngleProcess(TMP1->EP_PT, TMP1->SP_PT);
             WallPointProcess(TMP1->EP_PT, INTERS_1);
             Cpoint(WALL_CapEnd_1, TMP1->EP_PT);
			 if(Compare_Point_Empty(TMP->POINT) == 0)
			{
				WallPointProcess(TMP1->SP_PT, INTERS_2);
				Cpoint(WALL_CapEnd_2, TMP1->SP_PT);
			}
			else
			{
				WallPointProcess(TMP->POINT, INTERS_2);	
				Cpoint(WALL_CapEnd_2, TMP->POINT);
			}
             //WallPointProcess(TMP->POINT, INTERS_2);
             
         } // else loop
         GRP_1 = GRP_2;
         GRP_2 = NULL;
         TMP1 = TMP1->next;
         Ang1 = (int) ads_angle(TMP1->PICK, TMP->POINT);
         Ang2 = (int) ads_angle(TMP1->PICK, TMP1->SP_PT);
         Ang3 = (int) ads_angle(TMP1->PICK, TMP1->EP_PT);
         if (Ang1 == Ang2)
         {
             OsModeSet(0);
             WallAngleProcess(TMP1->SP_PT, TMP1->EP_PT); //TMP->POINT
             if(Compare_Point_Empty(TMP->POINT) == 0)
			{
				WallPointProcess(TMP1->SP_PT, INTERS_3);
				Cpoint(WALL_CapEnd_3, TMP1->SP_PT);
			}
			else
			{
				WallPointProcess(TMP->POINT, INTERS_3);	  
				Cpoint(WALL_CapEnd_3, TMP->POINT);
			}
             
             if (TMP1->next == NULL)
             {
                 WallPointProcess(TMP1->EP_PT, INTERS_4);
                 Cpoint(WALL_CapEnd_4, TMP1->EP_PT);
             }
             else
             {
                 if(Compare_Point_Empty(TMP_NEXT->POINT) == 0)
				{
					WallPointProcess(TMP1->SP_PT, INTERS_4);
					Cpoint(WALL_CapEnd_4, TMP1->SP_PT);
				}
				else
				{
					TMP_NEXT = TMP_NEXT->next;
					WallPointProcess(TMP_NEXT->POINT, INTERS_4);
					Cpoint(WALL_CapEnd_4, TMP_NEXT->POINT);
				}
             }
             Cpoint(WALL_CloseEnd_1, TMP1->SP_PT); Cpoint(WALL_CloseEnd_2, TMP1->EP_PT);
         } // if loop
         else
         {
             OsModeSet(0);
             WallAngleProcess(TMP1->EP_PT, TMP1->SP_PT);
             if(Compare_Point_Empty(TMP->POINT) == 0)
			{
				WallPointProcess(TMP1->EP_PT, INTERS_3);
				Cpoint(WALL_CapEnd_3, TMP1->EP_PT);
			}
			else
			{
				WallPointProcess(TMP->POINT, INTERS_3);	  
				Cpoint(WALL_CapEnd_3, TMP->POINT);
			}
             
             if (TMP1->next == NULL)
             {
                 WallPointProcess(TMP1->SP_PT, INTERS_4);
                 Cpoint(WALL_CapEnd_4, TMP1->SP_PT);
             }
             else
             {
                if(Compare_Point_Empty(TMP_NEXT->POINT) == 0)
				{
					WallPointProcess(TMP1->SP_PT, INTERS_4);
					Cpoint(WALL_CapEnd_4, TMP1->SP_PT);
				}
				else
				{
					TMP_NEXT = TMP_NEXT->next;
					WallPointProcess(TMP_NEXT->POINT, INTERS_4);
					Cpoint(WALL_CapEnd_4, TMP_NEXT->POINT);
				}
             }
             Cpoint(WALL_CloseEnd_1, TMP1->EP_PT); Cpoint(WALL_CloseEnd_2, TMP1->SP_PT);
         } // else loop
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
				 case 1 : WallEntityModify(GRP_1, CASE1);
						  WallEntityModify(GRP_2, CASE2);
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

    } // while loop
    Cpoint(EP_FINOUT_pt, INT4_FINOUT_pt); Cpoint(EP_FININ_pt, INT4_FININ_pt);
    Cpoint(EP_OUTSIDE_1_pt, INT4_OUTSIDE_1_pt); Cpoint(EP_INSIDE_1_pt, INT4_INSIDE_1_pt);
    switch(TYPE)
    {
        case WCL_MOD1 : // One Entity Process
             while (flag)
             {
                 retCode = ads_getstring(0, _T("\n> [CA]p/[CL]ose : "), Choice); 
                 if (retCode == RTCAN)
                 {
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	} 
					 flag = FALSE;
                 }
                 else if (_tcscmp(_tcsupr(Choice), _T("CA")) == 0) 
                 {
                     if (StandardWallType != USER_WallType)
                     {
                         WallCapLineDraw(WALL_MORE);
                         WallCapLineDraw1(WALL_MORE);
                         WCL_LastFinish(WCL_MOD1);
                         WCL_CapProc(WALL_ONE);
                     }
                     else
                     {
                         Cpoint(INT1_FINOUT_pt, FOUT); Cpoint(INT1_OUTSIDE_1_pt, OUT1);
                         Cpoint(INT1_OUTSIDE_2_pt, OUT2); Cpoint(INT1_OUTSIDE_3_pt, OUT3);
                         Cpoint(INT1_INSIDE_3_pt, IN3); Cpoint(INT1_INSIDE_2_pt, IN2);
                         Cpoint(INT1_INSIDE_1_pt, IN1); Cpoint(INT1_FININ_pt, FIN);
                         WallCapLineDraw2(WALL_MORE);
                     }

                     // Hatch Draw Process
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(2);	}  
                     ads_redraw(NULL, 1);
                     flag = FALSE;
                 }
                 else if (_tcscmp(_tcsupr(Choice), _T("CL")) == 0)  
                 {
                     CloseProcess1();
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(1);	}  
					 flag = FALSE;
                 }
             }
             break;
        case WCL_MOD2 : // More Entity Process
             HSP = assoc(WCL_EntHead, 10); HEP = assoc(WCL_EntHead, 11);
             LSP = assoc(WCL_EntLast, 10); LEP = assoc(WCL_EntLast, 11);
             if (ads_inters(HSP->resval.rpoint, HEP->resval.rpoint,
                            LSP->resval.rpoint, LEP->resval.rpoint, 0, Int) == RTNORM)
                 break;
             while (flag)
             {
                 retCode = ads_getstring(0, _T("\n>> [CA]p/[CL]ose : "), Choice); 
                 if (retCode == RTCAN)
                 {
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	} 
					 flag = FALSE; break;
                 }
                 if (_tcscmp(_tcsupr(Choice), _T("CA")) == 0) 
                 {
                     if (StandardWallType != USER_WallType)
                     {
                         WallCapLineDraw(WALL_MORE);
                         WallCapLineDraw1(WALL_MORE);
                         WCL_LastFinish(WCL_MOD2);
                         WCL_CapProc(WALL_MORE);
                         flag = FALSE;
                     }
                     else
                     {
                         Cpoint(INT1_FINOUT_pt, FOUT); Cpoint(INT1_OUTSIDE_1_pt, OUT1);
                         Cpoint(INT1_OUTSIDE_2_pt, OUT2); Cpoint(INT1_OUTSIDE_3_pt, OUT3);
                         Cpoint(INT1_INSIDE_3_pt, IN3); Cpoint(INT1_INSIDE_2_pt, IN2);
                         Cpoint(INT1_INSIDE_1_pt, IN1); Cpoint(INT1_FININ_pt, FIN);
                         WallCapLineDraw2(WALL_MORE);
                         flag = FALSE;
                     }

                     // Hatch Draw Process
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(2);	}  
                     ads_redraw(NULL, 1);
                 }
                 else if (_tcscmp(_tcsupr(Choice), _T("CL")) == 0)  
                 {
                     //if (StandardWallType != USER_WallType)
                     //{
                     //    WCL_CloseProc(); flag = FALSE;
                     //}
                     //else
                     //{
                     //    Cpoint(WALL_CapEnd_1, Cap1);
                     //    Cpoint(WALL_CapEnd_2, Cap2);
                     //    CloseProcess1(); flag = FALSE;
                     //}
                     Cpoint(WALL_CapEnd_1, Cap1);
                     Cpoint(WALL_CapEnd_2, Cap2);
                     CloseProcess1(); flag = FALSE;

                     // Hatch Draw Process
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(1);	}  
                     ads_redraw(NULL, 1);
                 }
             } // while loop
             break;
    } // switch loop
}


void WCL_CornerProcess1(struct SelectGroup *HEAD, struct SelectGroup *LAST)
{
    int MakeChk1 = FALSE, MakeChk2 = FALSE;
    ads_real Dist1, Dist2;
    ads_point PerPt1, PerPt2, Int, MakePt1, MakePt2;
    struct resbuf *RSP = NULL, *REP = NULL, *Ent = NULL;
    struct SelectGroup *TMP = NULL;

    // Head Process
    TMP = HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TMP->WallType)
        {
            case OUTSIDE_1 :
                 Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
            case INSIDE_1  :
                 Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
        }
        TMP = TMP->next;
    }

    if (Dist1 > Dist2)
    {
        TMP = LAST;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == INSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }
    else if (Dist1 < Dist2)
    {
        TMP = LAST;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == OUTSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }

    TMP = HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(StandardWallType)
        {
            case NONE_WallType_350 :
            case OUTSIDE_WallType_350 :
            case INSIDE_WallType_350 :
            case BOTH_WallType_350 :
                 switch(TMP->WallType)
                 {
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case NONE_WallType_250_1 :
            case OUTSIDE_WallType_250_1 :
            case INSIDE_WallType_250_1 :
            case BOTH_WallType_250_1 :
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
        }
        TMP = TMP->next;
    }
    if (MakeChk1 == TRUE && MakeChk2 == TRUE)
    {
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
        ads_entmake(Ent);
        ads_relrb(Ent);
    }
    // Method 4 Process
    else if (MakeChk1 == TRUE && MakeChk2 == FALSE)
    {
        switch(StandardWallType)
        {
            case NONE_WallType_350 : case OUTSIDE_WallType_350 :
            case INSIDE_WallType_350 : case BOTH_WallType_350 :
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
            case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"),   
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }
    // Method 3 Process
    else if (MakeChk1 == FALSE && MakeChk2 == TRUE)
    {
        switch(StandardWallType)
        {
            case NONE_WallType_350 :   case OUTSIDE_WallType_350 :
            case INSIDE_WallType_350 : case BOTH_WallType_350 :
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"),   
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case NONE_WallType_250_1 :   case OUTSIDE_WallType_250_1 :
            case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"),   
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }

    // Last Process
    TMP = LAST;
    MakeChk1 = MakeChk2 = FALSE;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP =assoc(TMP->Entity, 11);
        switch(TMP->WallType)
        {
            case OUTSIDE_1 :
                 Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
            case INSIDE_1 :
                 Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
        }
        TMP = TMP->next;
    }

    if (Dist1 > Dist2)
    {
        TMP = HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == INSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }
    else if (Dist1 < Dist2)
    {
        TMP = HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == OUTSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }
    TMP = LAST;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(StandardWallType)
        {
            case NONE_WallType_350 : case OUTSIDE_WallType_350 :
            case INSIDE_WallType_350 : case BOTH_WallType_350 :
                 switch(TMP->WallType)
                 {
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
            case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint ,REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint ,REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
        }
        TMP = TMP->next;
    }
    if (MakeChk1 == TRUE && MakeChk2 == TRUE)
    {
        Ent = ads_buildlist(RTDXF0, _T("line"),   
                            8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
        ads_entmake(Ent);
        ads_relrb(Ent);
    }
    // Method 4 Process
    else if (MakeChk1 == TRUE && MakeChk2 == FALSE)
    {
        switch(StandardWallType)
        {
            case NONE_WallType_350 : case OUTSIDE_WallType_350 :
            case INSIDE_WallType_350 : case BOTH_WallType_350 :
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"),
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
            case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }
    // Method 3 Process
    else if (MakeChk1 == FALSE && MakeChk2 == TRUE)
    {
        switch(StandardWallType)
        {
            case NONE_WallType_350 : case OUTSIDE_WallType_350 :
            case INSIDE_WallType_350 : case BOTH_WallType_350 :
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"),
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case NONE_WallType_250_1 : case OUTSIDE_WallType_250_1 :
            case INSIDE_WallType_250_1 : case BOTH_WallType_250_1 :
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }
}

void WCL_CornerProcess2(struct SelectGroup *HEAD, struct SelectGroup *LAST)
{
    int i, Method;
    int MakeChk1 = FALSE, MakeChk2 = FALSE;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    ads_real Dist1, Dist2;
    ads_point PerPt1, PerPt2, Int, MakePt1, MakePt2;
    struct resbuf *RSP = NULL, *REP = NULL, *Ent = NULL;
    struct SelectGroup *TMP = NULL;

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
        } // switch loop
    } // for loop
    if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)		{	Method = METHOD_1;	}
    else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE) {	Method = METHOD_2;	}
    else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)	{	Method = METHOD_3;	}
    else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE) {	Method = METHOD_4;	}
    else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE) {	Method = METHOD_5;	}
    else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)	{	Method = METHOD_6;	}

    // Head Process
    TMP = HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TMP->WallType)
        {
            case OUTSIDE_1 :
                 Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
            case INSIDE_1 :
                 Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
        }
        TMP = TMP->next;
    }

    if (Dist1 > Dist2)
    {
        TMP = LAST;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == INSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }
    else if (Dist1 < Dist2)
    {
        TMP = LAST;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == OUTSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }

    TMP = HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(Method)
        {
            case METHOD_1 : // OUT_2_Chk , OUT_3_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_2 : // OUT_2_Chk, IN_3_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_3 : // OUT_2_Chk, IN_2_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_4 : // OUT_3_Chk, IN_3_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_5 : // OUT_3_Chk, IN_2_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_6 : // IN_3_Chk, IN_2_cHK
                 switch(TMP->WallType)
                 {
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(RSP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
        }
        TMP = TMP->next;
    }
    if (MakeChk1 == TRUE && MakeChk2 == TRUE)
    {
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
        ads_entmake(Ent);
        ads_relrb(Ent);
    }
    // Method 4 Process
    else if (MakeChk1 == TRUE && MakeChk2 == FALSE)
    {
        switch(Method)
        {
            case METHOD_1 : // OUT_2_Chk, OUT_3_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_2 : // OUT_2_Chk, IN_3_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_3 : // OUT_2_Chk, IN_2_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_4 : // OUT_3_Chk, IN_3_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_5 : // OUT_3_Chk, IN_2_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_6 : // IN_3_Chk, IN_2_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }
    // Method 3 Process
    else if (MakeChk1 == FALSE && MakeChk2 == TRUE)
    {
        switch(Method)
        {
            case METHOD_1 : // OUT_2_Chk, OUT_3_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"),
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_2 : // OUT_2_Chk, IN_3_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_3 : // OUT_2_Chk, IN_2_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_4 : // OUT_3_Chk, IN_3_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_5 : // OUT_3_Chk, IN_2_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_6 : // IN_3_Chk, IN_2_Chk
                 TMP = HEAD;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }

    // Last Process
    TMP = LAST;
    MakeChk1 = MakeChk2 = FALSE;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TMP->WallType)
        {
            case OUTSIDE_1 :
                 Dist1 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
            case INSIDE_1 :
                 Dist2 = ads_distance(RSP->resval.rpoint, REP->resval.rpoint);
                 break;
        }
        TMP = TMP->next;
    }

    if (Dist1 > Dist2)
    {
        TMP = HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == INSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }
    else if (Dist1 < Dist2)
    {
        TMP = HEAD;
        while (TMP != NULL)
        {
            RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
            if (TMP->WallType == OUTSIDE_1)
            {
                Cpoint(PerPt1, RSP->resval.rpoint);
                Cpoint(PerPt2, REP->resval.rpoint);
            }
            TMP = TMP->next;
        }
    }
    TMP = LAST;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(Method)
        {
            case METHOD_1 : // OUT_2_Chk, OUT_3_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_2 : // OUT_2_Chk, IN_3_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_3 : // OUT_2_Chk, IN_2_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_4 : // OUT_3_Chk, IN_3_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_5 : // OUT_3_Chk, IN_2_Chk
                 switch(TMP->WallType)
                 {
                     case OUTSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
            case METHOD_6 : // IN_3_Chk, IN_2_Chk
                 switch(TMP->WallType)
                 {
                     case INSIDE_3 :
                          if (UserWallMethod == 2 || UserWallMethod == 4)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt1, Int);
                              MakeChk1 = TRUE;
                          }
                          break;
                     case INSIDE_2 :
                          if (UserWallMethod == 2 || UserWallMethod == 3)
                          {
                              ads_inters(PerPt1, PerPt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Int);
                              Cpoint(REP->resval.rpoint, Int);
                              ads_entmod(TMP->Entity);
                              Cpoint(MakePt2, Int);
                              MakeChk2 = TRUE;
                          }
                          break;
                 }
                 break;
        }
        TMP = TMP->next;
    }
    if (MakeChk1 == TRUE && MakeChk2 == TRUE)
    {
        Ent = ads_buildlist(RTDXF0, _T("line"), 
                            8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
        ads_entmake(Ent);
        ads_relrb(Ent);
    }
    // Method 4 Process
    else if (MakeChk1 == TRUE && MakeChk2 == FALSE)
    {
        switch(Method)
        {
            case METHOD_1 : // OUT_2_Chk, OUT_3_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_2 : // OUT_2_Chk, IN_3_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_3 : // OUT_2_Chk, IN_2_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_4 : // OUT_3_Chk, IN_3_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_5 : // OUT_3_Chk, IN_2_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_6 : // IN_3_Chk, IN_2_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt2);
                         Ent = ads_buildlist(RTDXF0, _T("line"),
                                             8, FreeWallLayer, 10, MakePt1, 11, MakePt2, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }
    // Method 3 Process
    else if (MakeChk1 == FALSE && MakeChk2 == TRUE)
    {
        switch(Method)
        {
            case METHOD_1 : // OUT_2_Chk, OUT_3_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"),
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_2 : // OUT_2_Chk, IN_3_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"),
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_3 : // OUT_2_Chk, IN_2_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_2)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_4 : // OUT_3_Chk, IN_3_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_5 : // OUT_3_Chk, IN_2_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == OUTSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
            case METHOD_6 : // IN_3_Chk, IN_2_Chk
                 TMP = LAST;
                 while (TMP != NULL)
                 {
                     if (TMP->WallType == INSIDE_3)
                     {
                         RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
                         ads_inters(PerPt1, PerPt2,
                                    RSP->resval.rpoint, REP->resval.rpoint, 0, MakePt1);
                         Ent = ads_buildlist(RTDXF0, _T("line"), 
                                             8, FreeWallLayer, 10, MakePt2, 11, MakePt1, RTNONE);
                         ads_entmake(Ent);
                         ads_relrb(Ent);
                     }
                     TMP = TMP->next;
                 }
                 break;
        }
    }
}
*/


//blocked by iknow
/*

void WCL_CapProc(int TYPE)
{
    int Ang1, Ang2, Ang3;
    struct SelectGroup *TMP = NULL;

    TMP = GRP_HEAD;
    while (TMP != NULL)
    {
        WALL_IntersClear();
        Ang1 = (int) ads_angle(SP_EP_HEAD->PICK, WALL_INT_HEAD->POINT);
        Ang2 = (int) ads_angle(SP_EP_HEAD->PICK, SP_EP_HEAD->SP_PT);
        Ang3 = (int) ads_angle(SP_EP_HEAD->PICK, SP_EP_HEAD->EP_PT);
        if (Ang1 == Ang3)
        {
            WallAngleProcess(SP_EP_HEAD->SP_PT, SP_EP_HEAD->EP_PT);
            WallPointProcess(SP_EP_HEAD->SP_PT, INTERS_1);
        } // if loop
        else
        {
            WallAngleProcess(SP_EP_HEAD->EP_PT, SP_EP_HEAD->SP_PT);
            WallPointProcess(SP_EP_HEAD->EP_PT, INTERS_1);
        } // else loop
        // Setlayer("C03");
        //Make_Clayer(WallLineLayer);
		strcpy(WallLineLayer, setlayer("C03")); 
        switch(TYPE)
        {
            case WALL_ONE  :
                 ads_command(RTSTR, "line",
                             RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt,
                             RTSTR, "", RTNONE);
                 break;
            case WALL_MORE :
                 ads_command(RTSTR, "line",
                             RTPOINT, SP_OUTSIDE_1_pt, RTPOINT, SP_INSIDE_1_pt,
                             RTSTR, "", RTNONE);
                 break;
        } // switch loop
        switch(StandardWallType)
        {
            case OUTSIDE_WallType_350   : case OUTSIDE_WallType_250_1 :
            case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200   :
            case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150   :
            case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100   :
            case OUTSIDE_WallType_80    :
                 Make_Clayer(FinishLineLayer);	
				 //strcpy(FinishLineLayer, setlayer("C12"));
                 ads_command(RTSTR, "line",
                             RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_OUTSIDE_1_pt,
                             RTSTR, _T(""), RTNONE); 
                 autoscale_xdata(_T("ASC_FINISH")); 
                 break;
            case INSIDE_WallType_350   : case INSIDE_WallType_250_1 :
            case INSIDE_WallType_250_2 : case INSIDE_WallType_200   :
            case INSIDE_WallType_180   : case INSIDE_WallType_150   :
            case INSIDE_WallType_120   : case INSIDE_WallType_100   :
            case INSIDE_WallType_80    :
                 Make_Clayer(FinishLineLayer);
				 //strcpy(FinishLineLayer, setlayer("C12"));
                 ads_command(RTSTR, _T("line"), 
                             RTPOINT, INT1_FININ_pt, RTPOINT, INT1_INSIDE_1_pt,
                             RTSTR, _T(""), RTNONE); 
                 autoscale_xdata(_T("ASC_FINISH")); 
                 break;
        } // switch loop
        switch(TYPE)
        {
            case WALL_ONE  : return;
            case WALL_MORE : TMP = TMP->next; break;
        }
    } // while loop
}


void WCL_CloseProc(void)
{
    ads_point A_FINOUT_pt, A_OUTSIDE_1_pt, A_OUTSIDE_2_pt, A_OUTSIDE_3_pt,
              A_FININ_pt, A_INSIDE_1_pt, A_INSIDE_2_pt, A_INSIDE_3_pt;
    ads_point B_FINOUT_pt, B_OUTSIDE_1_pt, B_OUTSIDE_2_pt, B_OUTSIDE_3_pt,
              B_FININ_pt, B_INSIDE_1_pt, B_INSIDE_2_pt, B_INSIDE_3_pt;

    struct SelectGroup *TMP_SP = NULL, *TMP_EP = NULL;

    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_1, WALL_CloseEnd_2);
    WallPointProcess(WALL_CloseEnd_1, INTERS_1);
    WallPointProcess(WALL_CloseEnd_2, INTERS_2);
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_3);
    WallPointProcess(WALL_StartPoint, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		Cpoint(A_FINOUT_pt, INT_FINOUT_pt);       Cpoint(A_OUTSIDE_1_pt, INT_OUTSIDE_1_pt);
		Cpoint(A_OUTSIDE_2_pt, INT_OUTSIDE_1_pt); Cpoint(A_OUTSIDE_3_pt, INT_OUTSIDE_1_pt);
		Cpoint(A_INSIDE_3_pt, INT_INSIDE_3_pt);   Cpoint(A_INSIDE_2_pt, INT_INSIDE_2_pt);
		Cpoint(A_INSIDE_1_pt, INT_INSIDE_1_pt);   Cpoint(A_FININ_pt, INT_FININ_pt);
	    WallEntityModify(GRP_2, CASE1);
	}

    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_1);
    WallPointProcess(WALL_StartPoint, INTERS_2);
    WallAngleProcess(WALL_StartPoint, WALL_ClosePoint);
    WallPointProcess(WALL_StartPoint, INTERS_3);
    WallPointProcess(WALL_ClosePoint, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		Cpoint(B_FINOUT_pt, INT_FINOUT_pt);       Cpoint(B_OUTSIDE_1_pt, INT_OUTSIDE_1_pt);
		Cpoint(B_OUTSIDE_2_pt, INT_OUTSIDE_1_pt); Cpoint(B_OUTSIDE_3_pt, INT_OUTSIDE_1_pt);
		Cpoint(B_INSIDE_3_pt, INT_INSIDE_3_pt);   Cpoint(B_INSIDE_2_pt, INT_INSIDE_2_pt);
		Cpoint(B_INSIDE_1_pt, INT_INSIDE_1_pt);   Cpoint(B_FININ_pt, INT_FININ_pt);
		WallEntityModify(GRP_HEAD, CASE2);
	}

    TMP_SP = GRP_HEAD;
    TMP_EP = GRP_2;
    while (TRUE)
    {
        switch(TMP_SP->WallType)
        {
            case FINOUT : case FININ :
                 Make_Clayer(FinishLineLayer);
				 //strcpy(FinishLineLayer, setlayer("C12"));
                 switch(TMP_SP->WallType)
                 {
                     case FINOUT :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_FINOUT_pt, RTPOINT, B_FINOUT_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                     case FININ :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_FININ_pt, RTPOINT, B_FININ_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                 } // switch loop
                 autoscale_xdata(_T("ASC_FINISH")); 
                 break;
            case OUTSIDE_1 : case INSIDE_1 :
                 Make_Clayer(WallLineLayer);
				 //strcpy(WallLineLayer, setlayer("C03"));
                 switch(TMP_SP->WallType)
                 {
                     case OUTSIDE_1 :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_OUTSIDE_1_pt, RTPOINT, B_OUTSIDE_1_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                     case INSIDE_1 :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_INSIDE_1_pt, RTPOINT, B_INSIDE_1_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                 } // switch loop
                 break;
            case OUTSIDE_2 : case INSIDE_2 : case OUTSIDE_3 : case INSIDE_3 :
                 Make_Clayer(FreeWallLayer);
				 //strcpy(FreeWallLayer, setlayer("C05"));

                 switch(TMP_SP->WallType)
                 {
                     case OUTSIDE_2 :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_OUTSIDE_2_pt, RTPOINT, B_OUTSIDE_2_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                     case INSIDE_2 :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_INSIDE_2_pt, RTPOINT, B_INSIDE_2_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                     case OUTSIDE_3 :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_OUTSIDE_3_pt, RTPOINT, B_OUTSIDE_3_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                     case INSIDE_3 :
                          ads_command(RTSTR, _T("line"), 
                                      RTPOINT, A_INSIDE_3_pt, RTPOINT, B_INSIDE_3_pt,
                                      RTSTR, _T(""), RTNONE); 
                          break;
                 } // switch loop
                 break;
        } // switch loop
        TMP_SP = TMP_SP->next; TMP_EP = TMP_EP->next;
        if (TMP_SP == NULL && TMP_EP == NULL) break;
    } // while loop
}


void WCL_LastFinish(int TYPE)
{
    Make_Clayer(FinishLineLayer);
	//strcpy(FinishLineLayer, setlayer("C12"));
    switch(TYPE)
    {
        case WCL_MOD1 :
             switch(StandardWallType)
             {
                 case OUTSIDE_WallType_350   : case OUTSIDE_WallType_250_1 :
                 case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200   :
                 case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150   :
                 case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100   :
                 case OUTSIDE_WallType_80    :
                      ads_command(RTSTR, _T("line"), 
                                  RTPOINT, INT4_FINOUT_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE); 
                      autoscale_xdata(_T("ASC_FINISH")); 
                      break;
                 case INSIDE_WallType_350   : case INSIDE_WallType_250_1 :
                 case INSIDE_WallType_250_2 : case INSIDE_WallType_200   :
                 case INSIDE_WallType_180   : case INSIDE_WallType_150   :
                 case INSIDE_WallType_120   : case INSIDE_WallType_100   :
                 case INSIDE_WallType_80    :
                      ads_command(RTSTR, _T("line"), 
                                  RTPOINT, INT4_FININ_pt, RTPOINT, INT4_INSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE); 
                      autoscale_xdata(_T("ASC_FINISH")); 
                      break;
             } // switch loop
             break;
        case WCL_MOD2 :
             switch(StandardWallType)
             {
                 case OUTSIDE_WallType_350   : case OUTSIDE_WallType_250_1 :
                 case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200   :
                 case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150   :
                 case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100   :
                 case OUTSIDE_WallType_80    :
                      ads_command(RTSTR, _T("line"), 
                                  RTPOINT, EP_FINOUT_pt, RTPOINT, EP_OUTSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE); 
                      autoscale_xdata(_T("ASC_FINISH")); 
                      break;
                 case INSIDE_WallType_350   : case INSIDE_WallType_250_1 :
                 case INSIDE_WallType_250_2 : case INSIDE_WallType_200   :
                 case INSIDE_WallType_180   : case INSIDE_WallType_150   :
                 case INSIDE_WallType_120   : case INSIDE_WallType_100   :
                 case INSIDE_WallType_80    :
                      ads_command(RTSTR, _T("line"), 
                                  RTPOINT, EP_FININ_pt, RTPOINT, EP_INSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE); 
                      autoscale_xdata(_T("ASC_FINISH")); 
                      break;
             } // switch loop
             break;
    } // switch loop
}


// WPL
void WPL_OpenProcess(ads_name NAME)
{
    ads_name Result;
    ads_point Start, Next, Next1, Next2;
    struct resbuf *OpenGroup = NULL, *OpenPT = NULL,*tres=NULL;

    WALL_IntersClear();
    // Start Point
    ads_entnext(NAME, Result);
    OpenGroup = ads_entget(Result);
    OpenPT = assoc(OpenGroup, 10);
    Cpoint(Start, OpenPT->resval.rpoint);
    Cpoint(WALL_CapEnd_1, Start);

    // Next Point
    ads_entnext(Result, Result);
    OpenGroup = ads_entget(Result);
    OpenPT = assoc(OpenGroup, 10);
    Cpoint(Next, OpenPT->resval.rpoint);
    Cpoint(WALL_CapEnd_2, Next);
    WallAngleProcess(Start, Next);
    WallPointProcess(Start, INTERS_1);
    WallPointProcess(Next, INTERS_2);
    WallLineDrawing(DRAW_TYPE_1);
	
    GRP_1 = GRP_HEAD;
    Cpoint(Next1, Next);
    Cpoint(WALL_CapEnd_3, Next1);

    // Next2 Point
    ads_entnext(Result, Result);
    OpenGroup = ads_entget(Result);
    tres=assoc(OpenGroup,0);
    if(_tcscmp(tres->resval.rstring,_T("SEQEND")))  
        OpenPT = assoc(OpenGroup, 10);
    if(!_tcscmp(tres->resval.rstring,_T("SEQEND")))  
  //  if ((int) OpenPT->resval.rpoint[X] < 0 || (int) OpenPT->resval.rpoint[Y] < 0)
    {
        PlineCapProcess(WALL_ONE);
        ads_relrb(OpenGroup);
        
		return;
    }
    Cpoint(Next2, OpenPT->resval.rpoint);
    Cpoint(WALL_CapEnd_4, Next2);
    WallAngleProcess(Next1, Next2);
    WallPointProcess(Next1, INTERS_3);
    WallPointProcess(Next2, INTERS_4);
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
			case 1 : WallEntityModify(GRP_1, EP);//GRP_1 = WallEntityModify(GRP_1, EP);
					 WallEntityModify(GRP_2, EP);//GRP_2 = WallEntityModify(GRP_2, SP);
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

	
    while (TRUE)
    {
        WALL_IntersClear();
        WallAngleProcess(Next1, Next2);
        WallPointProcess(Next1, INTERS_1);
        WallPointProcess(Next2, INTERS_2);
        Cpoint(WALL_CapEnd_3, Next1);
        Cpoint(Next1, Next2);
        ads_entnext(Result, Result);
        OpenGroup = ads_entget(Result);
        tres=assoc(OpenGroup,0);
        if(_tcscmp(tres->resval.rstring,_T("SEQEND")))  
              OpenPT = assoc(OpenGroup, 10);
        if(!_tcscmp(tres->resval.rstring,_T("SEQEND"))) 
        //if ((int) OpenPT->resval.rpoint[X] < 0 || (int) OpenPT->resval.rpoint[Y] < 0)
        {
            PlineCapProcess(WALL_MORE);
            ads_relrb(OpenGroup);
			return;
        }
        Cpoint(Next2, OpenPT->resval.rpoint);
        Cpoint(WALL_CapEnd_3, Next1);
        Cpoint(WALL_CapEnd_4, Next2);
        GRP_1 = GRP_2;
        GRP_2 = NULL;
        WallAngleProcess(Next1, Next2);
        WallPointProcess(Next1, INTERS_3);
        WallPointProcess(Next2, INTERS_4);
        WallLineDrawing(DRAW_TYPE_2);  //WallLineDrawing(DRAW_TYPE_2);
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
				case 1 : WallEntityModify(GRP_1, EP);//GRP_1 = WallEntityModify(GRP_1, EP);
						 WallEntityModify(GRP_2, EP);//GRP_2 = WallEntityModify(GRP_2, SP);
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
    }
}

void WPL_CloseProcess(ads_name NAME)
{
    ads_name Result;
    ads_point Start, Next, Next1, Next2;
    struct resbuf *OpenGroup = NULL, *OpenPT = NULL,*tres=NULL;

    ads_entnext(NAME, Result);
    OpenGroup = ads_entget(Result);
    OpenPT = assoc(OpenGroup, 10);
    Cpoint(Start, OpenPT->resval.rpoint);
    Cpoint(WALL_CapEnd_1, Start);

    ads_entnext(Result, Result);
    OpenGroup = ads_entget(Result);
    OpenPT = assoc(OpenGroup, 10);
    Cpoint(Next, OpenPT->resval.rpoint);
    Cpoint(WALL_CapEnd_2, Next);
    WallAngleProcess(Start, Next);
    WallPointProcess(Start, INTERS_1);
    WallPointProcess(Next, INTERS_2);
    WallLineDrawing(DRAW_TYPE_1);

    GRP_1 = GRP_HEAD;
    Cpoint(Next1, Next);
    Cpoint(WALL_CapEnd_3, Next);

    ads_entnext(Result, Result);
    OpenGroup = ads_entget(Result);
    OpenPT = assoc(OpenGroup, 10);
    Cpoint(Next2, OpenPT->resval.rpoint);
    Cpoint(WALL_CapEnd_4, Next2);
    WallAngleProcess(Next1, Next2);
    WallPointProcess(Next1, INTERS_3);
    WallPointProcess(Next2, INTERS_4);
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

    while (TRUE)
    {

        WALL_IntersClear();
        WallAngleProcess(Next1, Next2);
        WallPointProcess(Next1, INTERS_1);
        WallPointProcess(Next2, INTERS_2);
        Cpoint(WALL_CapEnd_3, Next1);
        Cpoint(Next1, Next2);
        ads_entnext(Result,Result);
        OpenGroup = ads_entget(Result);
        tres=assoc(OpenGroup,0);        
         if(_tcscmp(tres->resval.rstring,_T("SEQEND")))     
              OpenPT = assoc(OpenGroup, 10);
       if(!_tcscmp(tres->resval.rstring,_T("SEQEND")))   
        {
            if (StandardWallType != USER_WallType)
            {
                CloseProcess1();
				if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}   
				ads_redraw(NULL, 1);
                return;
            }
            else
            {
                CloseProcess1();
                // Hatch Draw Process
                if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(1);	}   
				ads_redraw(NULL, 1);
                return;
            }
        }
        Cpoint(Next2, OpenPT->resval.rpoint);
        Cpoint(WALL_CapEnd_3, Next1);
        Cpoint(WALL_CapEnd_4, Next2);
        GRP_1 = GRP_2;
        GRP_2 = NULL;
        WallAngleProcess(Next1, Next2);
        WallPointProcess(Next1, INTERS_3);
        WallPointProcess(Next2, INTERS_4);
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
			}
		}

    } // while loop
}



void PlineCapProcess(int TYPE)
{
    TCHAR YesNo[2] = _T(""), CapClose[3] = _T(""); 
	int re=0;

    switch(TYPE)
    {
        case WALL_ONE :
             re = ads_getstring(0, _T("\n>> Cap <No> ? [Y]es/[N]o : "), YesNo); 
             if(re == RTCAN)
			 {
				 if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	} 
			 }
			 else if(re != RTNORM)	{	return;	}
			 if (_tcscmp(_tcsupr(YesNo), _T("Y")) == 0) 
             {
                 if (StandardWallType != USER_WallType)	{	CapProcess(WALL_ONE);	}
                 else	{	CapProcess1(WALL_ONE);	}

                 // Hatch draw
				 if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(2);	} 
                 ads_redraw(NULL, 1); 
             }
             else if (_tcscmp(_tcsupr(YesNo), _T("Y")) == 0) 
             {
				if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	} 
			 }
             break;
        case WALL_MORE :
             ads_initget(RSG_OTHER, _T("CA CL")); 
             while (TRUE)
             {
                 re = ads_getstring(0, _T("\n>> Cap/Close ? [CA]p/[CL]ose : "), CapClose); 
				 if(re == RTCAN)
				 {
					 if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	} 
				 }
				 else if(re != RTNORM)	{	return;	}
                 if (_tcscmp(_tcsupr(CapClose), _T("CA")) == 0) 
                 {
                     if (StandardWallType != USER_WallType)
                     {		CapProcess(WALL_MORE);	}
                     else
					 {		CapProcess1(WALL_MORE);	}

                     // Hatch Draw Process
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(2);	} 
                     ads_redraw(NULL, 1);
                     break;
                 }
                 else if (_tcscmp(_tcsupr(CapClose), _T("CL")) == 0)  
                 {
                     CloseProcess1();

                     // Hatch Draw Process
                     if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(1);	} 
                     ads_redraw(NULL, 1);
                     break;
                 }
                 else if (_tcscmp(CapClose, _T("")) == 0) 
				 {
					 if (_tcscmp(HatchDrawOX, _T("1")) == 0)	{	Hatch_Process(0);	}  
					 break;
				 }
             }
             ads_initget(RSG_NONULL, NULL);
             break;
    } // switch loop
}


void CapProcess(int TYPE)
{
    WallAngleProcess(WALL_CapEnd_1, WALL_CapEnd_2);
    WallPointProcess(WALL_CapEnd_1, INTERS_1);
    WallPointProcess(WALL_CapEnd_2, INTERS_2);
    WallAngleProcess(WALL_CapEnd_3, WALL_CapEnd_4);
    WallPointProcess(WALL_CapEnd_3, INTERS_3);
    WallPointProcess(WALL_CapEnd_4, INTERS_4);
    // SetLayer("C03");
    setlayer(_T("C03")); 
	//Make_Clayer(WallLineLayer);
    //strcpy(WallLineLayer, setlayer("C03"));
    ads_command(RTSTR, _T("line"), 
                RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt,
                RTSTR, _T(""), RTNONE);  
    switch(TYPE)
    {
        case WALL_ONE :
             ads_command(RTSTR, _T("line"), 
                         RTPOINT, INT2_OUTSIDE_1_pt, RTPOINT, INT2_INSIDE_1_pt,
                         RTSTR, _T(""), RTNONE); 
             break;
        case WALL_MORE :
             ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT4_OUTSIDE_1_pt, RTPOINT, INT4_INSIDE_1_pt,
                         RTSTR, _T(""), RTNONE);  
             break;
    } // switch loop

    switch(StandardWallType)
    {
        case USER_WallType :
             break;
        case OUTSIDE_WallType_350   : case OUTSIDE_WallType_250_1 :
        case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200   :
        case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150   :
        case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100   :
        case OUTSIDE_WallType_80    :
			 Make_Clayer(FinishLineLayer);
             //strcpy(FinishLineLayer, setlayer("C12"));
             ads_command(RTSTR, _T("line"),   
                         RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_OUTSIDE_1_pt,
                         RTSTR, _T(""), RTNONE);  
             autoscale_xdata(_T("ASC_FINISH"));   
             switch(TYPE)
             {
                 case WALL_ONE :
                      ads_command(RTSTR, _T("line"),  
                                  RTPOINT, INT2_FINOUT_pt, RTPOINT, INT2_OUTSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE);  
                      break;
                 case WALL_MORE :
                      ads_command(RTSTR, _T("line"),  
                                  RTPOINT, INT4_FINOUT_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE);  
                      break;
             } // switch loop
             autoscale_xdata(_T("ASC_FINISH"));  
             FIN_WAL_CapProcess(GRP_HEAD, SP, FALSE);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess(GRP_HEAD, EP, FALSE);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess(GRP_2, EP, FALSE);
                      break;
             } // switch loop
             FIN_WAL_CapProcess1(GRP_HEAD, SP);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess1(GRP_HEAD, EP);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess1(GRP_2, EP);
                      break;
             } // switch loop
             break;
        case INSIDE_WallType_350   : case INSIDE_WallType_250_1 :
        case INSIDE_WallType_250_2 : case INSIDE_WallType_200   :
        case INSIDE_WallType_180   : case INSIDE_WallType_150   :
        case INSIDE_WallType_120   : case INSIDE_WallType_100   :
        case INSIDE_WallType_80    :
			 Make_Clayer(FinishLineLayer);
             //strcpy(FinishLineLayer, setlayer("C12"));
             ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT1_FININ_pt, RTPOINT, INT1_INSIDE_1_pt,
                         RTSTR, _T(""), RTNONE);  
             autoscale_xdata(_T("ASC_FINISH"));  
             switch(TYPE)
             {
                 case WALL_ONE :
                      ads_command(RTSTR, _T("line"), 
                                  RTPOINT, INT2_FININ_pt, RTPOINT, INT2_INSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE); 
                      break;
                 case WALL_MORE :
                      ads_command(RTSTR, _T("line"), 
                                  RTPOINT, INT4_FININ_pt, RTPOINT, INT4_INSIDE_1_pt,
                                  RTSTR, _T(""), RTNONE); 
                      break;
             } // switch loop
             autoscale_xdata(_T("ASC_FINISH")); 
             FIN_WAL_CapProcess(GRP_HEAD, SP, FALSE);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess(GRP_HEAD, EP, FALSE);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess(GRP_2, EP, FALSE);
                      break;
             } // switch loop
             FIN_WAL_CapProcess1(GRP_HEAD, SP);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess1(GRP_HEAD, EP);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess1(GRP_2, EP);
                      break;
             } // switch loop
             break;
        case BOTH_WallType_350   : case BOTH_WallType_250_1 :
        case BOTH_WallType_250_2 : case BOTH_WallType_200   :
        case BOTH_WallType_180   : case BOTH_WallType_150   :
        case BOTH_WallType_120   : case BOTH_WallType_100   :
        case BOTH_WallType_80    :
             FIN_WAL_CapProcess(GRP_HEAD, SP, TRUE);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess(GRP_HEAD, EP, TRUE);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess(GRP_2, EP, TRUE);
                      break;
             } // switch loop
             FIN_WAL_CapProcess1(GRP_HEAD, SP);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess1(GRP_HEAD, EP);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess1(GRP_2, EP);
                      break;
             } // switch loop
             break;
        default :
             FIN_WAL_CapProcess(GRP_HEAD, SP, TRUE);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess(GRP_HEAD, EP, TRUE);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess(GRP_2, EP, TRUE);
                      break;
             } // switch loop
             FIN_WAL_CapProcess1(GRP_HEAD, SP);
             switch(TYPE)
             {
                 case WALL_ONE :
                      FIN_WAL_CapProcess1(GRP_HEAD, EP);
                      break;
                 case WALL_MORE :
                      FIN_WAL_CapProcess1(GRP_2, EP);
                      break;
             } // switch loop
             break;
    } // switch loop
}

void CapProcess1(int TYPE)
{
    int FINOUT_Chk = FALSE, FININ_Chk = FALSE;

    WALL_IntersClear();
    WallAngleProcess(WALL_CapEnd_1, WALL_CapEnd_2);
    WallPointProcess(WALL_CapEnd_1, INTERS_1);
    WallPointProcess(WALL_CapEnd_2, INTERS_2);
    WallAngleProcess(WALL_CapEnd_3, WALL_CapEnd_4);
    WallPointProcess(WALL_CapEnd_3, INTERS_3);
    WallPointProcess(WALL_CapEnd_4, INTERS_4);

    if (StandardWallDB[StandardWallType][0] != -1) FINOUT_Chk = TRUE;
    if (StandardWallDB[StandardWallType][7] != -1) FININ_Chk = TRUE;

    // SetLayer("C03")
    setlayer(_T("C03")); 
	//Make_Clayer(WallLineLayer);
    //strcpy(WallLineLayer, setlayer("C03"));
    ads_command(RTSTR, _T("line"), 
                RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt,
                RTSTR, _T(""), RTNONE); 
    switch(TYPE)
    {
        case WALL_ONE :
             ads_command(RTSTR, _T("line"), 
                         RTPOINT, INT2_OUTSIDE_1_pt, RTPOINT, INT2_INSIDE_1_pt,
                         RTSTR, _T(""), RTNONE); 
             break;
        case WALL_MORE :
             ads_command(RTSTR, _T("line"),  
                         RTPOINT, INT4_OUTSIDE_1_pt, RTPOINT, INT4_INSIDE_1_pt,
                         RTSTR, _T(""), RTNONE);  
             break;
    }
    if (FINOUT_Chk == FALSE && FININ_Chk == FALSE)
    {
        WUD_CapModify(GRP_HEAD, SP, NONE);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, NONE); break;
            case NONE : WUD_CapModify(GRP_2, EP, NONE); break;
        }
    }
    else if (FINOUT_Chk == TRUE && FININ_Chk == FALSE)
    {
        WUD_CapModify(GRP_HEAD, SP, OUTSIDE);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, OUTSIDE); break;
            case WALL_MORE : WUD_CapModify(GRP_2, EP, OUTSIDE); break;
        }
		Make_Clayer(FinishLineLayer);
        //strcpy(FinishLineLayer, setlayer("C12"));
        ads_command(RTSTR, _T("line"),  
                    RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_OUTSIDE_1_pt,
                    RTSTR, _T(""), RTNONE);  
        switch(TYPE)
        {
            case WALL_ONE :
                 ads_command(RTSTR, _T("line"), 
                             RTPOINT, INT2_FINOUT_pt, RTPOINT, INT2_OUTSIDE_1_pt,
                             RTSTR, _T(""), RTNONE); 
                 break;
            case WALL_MORE :
                 ads_command(RTSTR, _T("line"), 
                             RTPOINT, INT4_FINOUT_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                             RTSTR, _T(""), RTNONE); 
                 break;
        }
    }
    else if (FINOUT_Chk == FALSE && FININ_Chk == TRUE)
    {
        WUD_CapModify(GRP_HEAD, SP, INSIDE);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, INSIDE); break;
            case WALL_MORE : WUD_CapModify(GRP_2, EP, INSIDE); break;
        }
		Make_Clayer(FinishLineLayer);
        //strcpy(FinishLineLayer, setlayer("C12"));
        ads_command(RTSTR, _T("line"), 
                    RTPOINT, INT1_FININ_pt, RTPOINT, INT1_INSIDE_1_pt,
                    RTSTR, _T(""), RTNONE); 
        switch(TYPE)
        {
            case WALL_ONE :
                 ads_command(RTSTR, _T("line"), 
                             RTPOINT, INT2_FININ_pt, RTPOINT, INT2_INSIDE_1_pt,
                             RTSTR, _T(""), RTNONE); 
                 break;
            case WALL_MORE :
                 ads_command(RTSTR, _T("line"), 
                             RTPOINT, INT4_FININ_pt, RTPOINT, INT4_INSIDE_1_pt,
                             RTSTR, _T(""), RTNONE); 
                 break;
        }
    }
    else if (FINOUT_Chk == TRUE && FININ_Chk == TRUE)
    {
        WUD_CapModify(GRP_HEAD, SP, BOTH);
        switch(TYPE)
        {
            case WALL_ONE : WUD_CapModify(GRP_HEAD, EP, BOTH); break;
            case WALL_MORE : WUD_CapModify(GRP_2, EP, BOTH); break;
        }
    }
}



void CloseProcess(void)
{
    struct SelectGroup *TMP_SP = NULL, *TMP_EP = NULL;
    struct resbuf *RB_SP = NULL, *RB_EP = NULL;

    WALL_IntersClear();
    WallAngleProcess(WALL_CapEnd_3, WALL_CapEnd_4);
    WallPointProcess(WALL_CapEnd_3, INTERS_1);
    WallPointProcess(WALL_CapEnd_4, INTERS_2);
    WallAngleProcess(WALL_CapEnd_4, WALL_CapEnd_1);
    WallPointProcess(WALL_CapEnd_4, INTERS_3);
    WallPointProcess(WALL_CapEnd_1, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		WallEntityModify(GRP_2, EP);
	}

    WALL_IntersClear();
    WallAngleProcess(WALL_CapEnd_4, WALL_CapEnd_1);
    WallPointProcess(WALL_CapEnd_4, INTERS_1);
    WallPointProcess(WALL_CapEnd_1, INTERS_2);
    WallAngleProcess(WALL_CapEnd_1, WALL_CapEnd_2);
    WallPointProcess(WALL_CapEnd_1, INTERS_3);
    WallPointProcess(WALL_CapEnd_2, INTERS_4);
    WallIntersProcess();
	if(Compare_Point_Empty(INT_FINOUT_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_1_pt) == 0 &&
	   Compare_Point_Empty(INT_OUTSIDE_2_pt) == 0 && Compare_Point_Empty(INT_OUTSIDE_3_pt) == 0 &&
	   Compare_Point_Empty(INT_INSIDE_3_pt) == 0 && Compare_Point_Empty(INT_INSIDE_2_pt) == 0  &&
	   Compare_Point_Empty(INT_INSIDE_1_pt) == 0 && Compare_Point_Empty(INT_FININ_pt) == 0 )
	{	;	}
	else
	{
		WallEntityModify(GRP_HEAD, SP);
	}

    TMP_SP = GRP_HEAD;
    TMP_EP = GRP_2;
    while (TRUE)
    {
        switch(TMP_SP->WallType)
        {
            case FINOUT : case FININ :
				 Make_Clayer(FinishLineLayer);
                 //strcpy(FinishLineLayer, setlayer("C12"));
                 break;
            case OUTSIDE_1 : case INSIDE_1 :
				 Make_Clayer(WallLineLayer);
                 //strcpy(WallLineLayer, setlayer("C03"));
                 break;
            case OUTSIDE_2 : case INSIDE_2 :
            case OUTSIDE_3 : case INSIDE_3 :
				 Make_Clayer(FreeWallLayer);
                 //strcpy(FreeWallLayer, setlayer("C05"));
                 break;
        } // switch loop
        RB_SP = assoc(TMP_SP->Entity, 10);
        RB_EP = assoc(TMP_EP->Entity, 11);
        ads_command(RTSTR, _T("line"),  
                    RTPOINT, RB_SP->resval.rpoint, RTPOINT, RB_EP->resval.rpoint,
                    RTSTR, _T(""), RTNONE);  
        if (TMP_SP->WallType == FINOUT || TMP_SP->WallType == FININ)
            autoscale_xdata(_T("ASC_FINISH"));  
        TMP_SP = TMP_SP->next; TMP_EP = TMP_EP->next;
        if (TMP_SP == NULL && TMP_EP == NULL) break;
    } // while loop
}

void CloseProcess1(void)
{
    struct SelectGroup *TMP = NULL;

    TMP = GRP_2;
    GRP_2 = NULL;
    OsModeSet(0);
    WALL_IntersClear();
    WallAngleProcess(WALL_CapEnd_3, WALL_CapEnd_4);
    WallPointProcess(WALL_CapEnd_3, INTERS_1);
    WallPointProcess(WALL_CapEnd_4, INTERS_2);
    WallAngleProcess(WALL_CapEnd_4, WALL_CapEnd_1);
    WallPointProcess(WALL_CapEnd_4, INTERS_3);
    WallPointProcess(WALL_CapEnd_1, INTERS_4);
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
			case 1 : WallEntityModify(TMP, EP);
					 WallEntityModify(GRP_2, SP);
					 break;
			case 2 : WUD_WallEntityModify1(TMP, EP);
					 WUD_WallEntityModify1(GRP_2, SP);
					 break;
			case 3 : WUD_WallEntityModify2(TMP, EP);
					 WUD_WallEntityModify2(GRP_2, SP);
					 break;
			case 4 : WUD_WallEntityModify3(TMP, EP);
					 WUD_WallEntityModify3(GRP_2, SP);
					 break;
		}
	}

    WALL_IntersClear();
    WallAngleProcess(WALL_CapEnd_4, WALL_CapEnd_1);
    WallPointProcess(WALL_CapEnd_4, INTERS_1);
    WallPointProcess(WALL_CapEnd_1, INTERS_2);
    WallAngleProcess(WALL_CapEnd_1, WALL_CapEnd_2);
    WallPointProcess(WALL_CapEnd_1, INTERS_3);
    WallPointProcess(WALL_CapEnd_2, INTERS_4);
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
			case 1 : WallEntityModify(GRP_2, EP);
					 WallEntityModify(GRP_HEAD, SP);
					 break;
			case 2 : WUD_WallEntityModify1(GRP_2, EP);
					 WUD_WallEntityModify1(GRP_HEAD, SP);
					 break;
			case 3 : WUD_WallEntityModify2(GRP_2, EP);
					 WUD_WallEntityModify2(GRP_HEAD, SP);
					 break;
			case 4 : WUD_WallEntityModify3(GRP_2, EP);
					 WUD_WallEntityModify3(GRP_HEAD, SP);
					 break;
		}
	}
}
*/


/*----------------------------------------------------------------------------*/
// WBD



/*----------------------------------------------------------------------------*/
// WLD


/*----------------------------------------------------------------------------*/
// WOD


/*----------------------------------------------------------------------------*/
// WCD

//blocked by iknow
/*
void WCD_CircleStore1(ads_name Grp, long Length, ads_point Pt)
{
    long i=0;
    ads_name NAME;
    struct resbuf *ENT = NULL, *CEN = NULL;

    for(i = 0L;i < Length;i++)
    {
        ads_name_clear(NAME);
        ads_ssname(Grp, i, NAME);
        ENT = ads_entget(NAME);
        CEN = assoc(ENT, 10);
        Cname(WCD_INT_Array1[i].sName, NAME);
        Cpoint(WCD_INT_Array1[i].INT, CEN->resval.rpoint);
        WCD_INT_Array1[i].DIST = ads_distance(Pt, CEN->resval.rpoint);
        ads_relrb(ENT);
    }
}

void WCD_CircleStore2(ads_name Grp, long Length, ads_point Pt)
{
    long i=0;
    ads_name NAME;
    struct resbuf *ENT = NULL, *CEN = NULL;

    for(i = 0L;i < Length;i++)
    {
        ads_name_clear(NAME);
        ads_ssname(Grp, i, NAME);
        ENT = ads_entget(NAME);
        CEN = assoc(ENT, 10);
        Cname(WCD_INT_Array2[i].sName, NAME);
        Cpoint(WCD_INT_Array2[i].INT, CEN->resval.rpoint);
        WCD_INT_Array2[i].DIST = ads_distance(Pt, CEN->resval.rpoint);
        ads_relrb(ENT);
    }
}

void WCD_CircleSort1(long Length)
{
    int i, j;
    ads_point TmpPt;
    ads_real TmpDist;
    ads_name TmpName;

    for(i = 1;i < Length;i++)
    {
        for(j = i - 1;j >= 0;j--)
        {
            if (WCD_INT_Array1[j].DIST > WCD_INT_Array1[j+1].DIST)
            {
                Cname(TmpName, WCD_INT_Array1[j].sName);
                Cpoint(TmpPt, WCD_INT_Array1[j].INT);
                TmpDist = WCD_INT_Array1[j].DIST;

                Cname(WCD_INT_Array1[j].sName, WCD_INT_Array1[j+1].sName);
                Cpoint(WCD_INT_Array1[j].INT, WCD_INT_Array1[j+1].INT);
                WCD_INT_Array1[j].DIST = WCD_INT_Array1[j+1].DIST;

                Cname(WCD_INT_Array1[j+1].sName, TmpName);
                Cpoint(WCD_INT_Array1[j+1].INT, TmpPt);
                WCD_INT_Array1[j+1].DIST = TmpDist;
            } // if loop
            else
                break;
        } // for loop
    } // for loop
}

void WCD_CircleSort2(long Length)
{
    int i, j;
    ads_point TmpPt;
    ads_real TmpDist;
    ads_name TmpName;

    for(i = 1;i < Length;i++)
    {
        for(j = i - 1;j >= 0;j--)
        {
            if (WCD_INT_Array2[j].DIST > WCD_INT_Array2[j+1].DIST)
            {
                Cname(TmpName, WCD_INT_Array2[j].sName);
                Cpoint(TmpPt, WCD_INT_Array2[j].INT);
                TmpDist = WCD_INT_Array2[j].DIST;

                Cname(WCD_INT_Array2[j].sName, WCD_INT_Array2[j+1].sName);
                Cpoint(WCD_INT_Array2[j].INT, WCD_INT_Array2[j+1].INT);
                WCD_INT_Array2[j].DIST = WCD_INT_Array2[j+1].DIST;

                Cname(WCD_INT_Array2[j+1].sName, TmpName);
                Cpoint(WCD_INT_Array2[j+1].INT, TmpPt);
                WCD_INT_Array2[j+1].DIST = TmpDist;
            } // if loop
            else
                break;
        } // for loop
    } // for loop
}

void WCD_IntStore1(ads_point Pt1, ads_point Pt2, ads_name Grp, long Length)
{
    long i=0;
    ads_name NAME;
    ads_point Inters;
    struct resbuf *ENT = NULL, *RSP = NULL, *REP = NULL;
	int ret=0;
	ads_point ZeroPoint;

	ZeroPoint[0] = 0.0; ZeroPoint[1] = 0.0; ZeroPoint[2] = 0.0;

    for(i = 0;i < Length;i++)
    {
        ads_name_clear(NAME);
        ads_ssname(Grp, i, NAME);
        ENT = ads_entget(NAME);
        RSP = assoc(ENT, 10);
        REP = assoc(ENT, 11);
       ads_inters(Pt1, Pt2, RSP->resval.rpoint, REP->resval.rpoint, 1, Inters);
        Cname(WCD_INT_Array1[i].sName, NAME);
        Cpoint(WCD_INT_Array1[i].INT, Inters);
        WCD_INT_Array1[i].DIST = ads_distance(Pt1, Inters);
        ads_relrb(ENT);
    } // for loop
}

void WCD_IntSort1(long Length)
{
    int i, j;
    ads_point TmpPt;
    ads_real TmpDist;
    ads_name TmpName;

    for(i = 1;i < Length;i++)
    {
        for(j = i - 1;j >= 0;j--)
        {
            if (WCD_INT_Array1[j].DIST > WCD_INT_Array1[j+1].DIST)
            {
                Cname(TmpName, WCD_INT_Array1[j].sName);
                Cpoint(TmpPt, WCD_INT_Array1[j].INT);
                TmpDist = WCD_INT_Array1[j].DIST;

                Cname(WCD_INT_Array1[j].sName, WCD_INT_Array1[j+1].sName);
                Cpoint(WCD_INT_Array1[j].INT, WCD_INT_Array1[j+1].INT);
                WCD_INT_Array1[j].DIST = WCD_INT_Array1[j+1].DIST;

                Cname(WCD_INT_Array1[j+1].sName, TmpName);
                Cpoint(WCD_INT_Array1[j+1].INT, TmpPt);
                WCD_INT_Array1[j+1].DIST = TmpDist;
            } // if loop
            else
                break;
        } // for loop
    } // for loop
}

void WCD_IntStore2(ads_point Pt1, ads_point Pt2, ads_name Grp, long Length)
{
    long i=0;
    ads_name NAME;
    ads_point Inters;
    struct resbuf *ENT = NULL, *RSP = NULL, *REP = NULL;
	int ret=0;
	ads_point ZeroPoint;

	ZeroPoint[0] = 0.0; ZeroPoint[1] = 0.0; ZeroPoint[2] = 0.0;

    for(i = 0;i < Length;i++)
    {
        ads_name_clear(NAME);
        ads_ssname(Grp, i, NAME);
        ENT = ads_entget(NAME);
        RSP = assoc(ENT, 10);
        REP = assoc(ENT, 11);
        ret = ads_inters(Pt1, Pt2, RSP->resval.rpoint, REP->resval.rpoint, 0, Inters);
        Cname(WCD_INT_Array2[i].sName, NAME);
        Cpoint(WCD_INT_Array2[i].INT, Inters);
        WCD_INT_Array2[i].DIST = ads_distance(Pt1, Inters);
        ads_relrb(ENT);
    } // for loop
}

void WCD_IntSort2(long Length)
{
    int i, j;
    ads_point TmpPt;
    ads_real TmpDist;
    ads_name TmpName;

    for(i = 1;i < Length;i++)
    {
        for(j = i - 1;j >= 0;j--)
        {
            if (WCD_INT_Array2[j].DIST > WCD_INT_Array2[j+1].DIST)
            {
                Cname(TmpName, WCD_INT_Array2[j].sName);
                Cpoint(TmpPt, WCD_INT_Array2[j].INT);
                TmpDist = WCD_INT_Array2[j].DIST;

                Cname(WCD_INT_Array2[j].sName, WCD_INT_Array2[j+1].sName);
                Cpoint(WCD_INT_Array2[j].INT, WCD_INT_Array2[j+1].INT);
                WCD_INT_Array2[j].DIST = WCD_INT_Array2[j+1].DIST;

                Cname(WCD_INT_Array2[j+1].sName, TmpName);
                Cpoint(WCD_INT_Array2[j+1].INT, TmpPt);
                WCD_INT_Array2[j+1].DIST = TmpDist;
            } // if loop
            else
                break;
        } // for loop
    } // for loop
}

void WCD_Draw1(long Length)
{
    int FINOUT_Chk = FALSE, FININ_Chk = FALSE;
    long i = 0;

    while(i < Length)
    {
        WALL_IntersClear();
        WallAngleProcess(WCD_INT_Array1[i].INT, WCD_INT_Array1[i+1].INT);
        WallPointProcess(WCD_INT_Array1[i].INT, INTERS_1);
        WallPointProcess(WCD_INT_Array1[i+1].INT, INTERS_2);

		if (StandardWallDB[StandardWallType][0] != -1) FINOUT_Chk = TRUE;
		if (StandardWallDB[StandardWallType][7] != -1) FININ_Chk = TRUE;
       
		switch(StandardWallType)
        {
            case USER_WallType :
                 if (FINOUT_Chk == TRUE && FININ_Chk == FALSE)
                 {	
					 FIN_IntProcess(OUTSIDE, i);	
				 }
                 else if (FININ_Chk == TRUE && FINOUT_Chk == FALSE)
                 {
					 FIN_IntProcess(INSIDE, i);
				 }
                 else if (FINOUT_Chk == TRUE && FININ_Chk == TRUE)
                 {
					 FIN_IntProcess(BOTH, i);
				 }
                 break;
            case OUTSIDE_WallType_350   : case OUTSIDE_WallType_250_1 :
            case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200   :
            case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150   :
            case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100   :
            case OUTSIDE_WallType_80    :
                 FIN_IntProcess(OUTSIDE, i);
                 break;
            case INSIDE_WallType_350   : case INSIDE_WallType_250_1 :
            case INSIDE_WallType_250_2 : case INSIDE_WallType_200   :
            case INSIDE_WallType_180   : case INSIDE_WallType_150   :
            case INSIDE_WallType_120   : case INSIDE_WallType_100   :
            case INSIDE_WallType_80    :
                 FIN_IntProcess(INSIDE, i);
                 break;
            case BOTH_WallType_350   : case BOTH_WallType_250_1 :
            case BOTH_WallType_250_2 : case BOTH_WallType_200   :
            case BOTH_WallType_180   : case BOTH_WallType_150   :
            case BOTH_WallType_120   : case BOTH_WallType_100   :
            case BOTH_WallType_80    :
                 FIN_IntProcess(BOTH, i);
                 break;
        }
        WallLineDrawing(DRAW_TYPE_1);
        i = i + 2;
    } // while loop
}

void WCD_Draw2(long Length, TCHAR *Option)  
{
    long i = 0L;

    while (i < Length)
    {
        WALL_IntersClear();
        WallAngleProcess(WCD_INT_Array1[i].INT, WCD_INT_Array1[i+1].INT);
        WallPointProcess(WCD_INT_Array1[i].INT, INTERS_1);
        WallPointProcess(WCD_INT_Array1[i+1].INT, INTERS_2);
        WallLineDrawing(DRAW_TYPE_1);
        WCD_CircleTrim(i, Option);
        if (++i == Length - 1) break;
    }
}

void WCD_CircleTrim(int Index, TCHAR *Opt)  
{
    ads_point FinPt1, FinPt2, FinPt3, FinPt4;
    ads_point OutPt1, OutPt2, OutPt3, OutPt4, OutPt5, OutPt6;
    ads_point InPt1, InPt2, InPt3, InPt4, InPt5, InPt6;
    struct resbuf *RSP = NULL, *REP = NULL;
    struct SelectGroup *TMP = NULL;

    switch(StandardWallType)
    {
        case USER_WallType :
             break;
        default :
             TMP = GRP_HEAD;
             while (TMP != NULL)
             {
                 RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity ,11);
                 switch(TMP->WallType)
                 {
                     case FINOUT    : Cpoint(FinPt1, RSP->resval.rpoint);
                                      Cpoint(FinPt2, REP->resval.rpoint);
                                      break;
                     case OUTSIDE_1 : Cpoint(OutPt1, RSP->resval.rpoint);
                                      Cpoint(OutPt2, REP->resval.rpoint);
                                      break;
                     case OUTSIDE_2 : Cpoint(OutPt3, RSP->resval.rpoint);
                                      Cpoint(OutPt4, REP->resval.rpoint);
                                      break;
                     case OUTSIDE_3 : Cpoint(OutPt5, RSP->resval.rpoint);
                                      Cpoint(OutPt6, REP->resval.rpoint);
                                      break;
                     case INSIDE_3  : Cpoint(InPt1, RSP->resval.rpoint);
                                      Cpoint(InPt2, REP->resval.rpoint);
                                      break;
                     case INSIDE_2  : Cpoint(InPt3, RSP->resval.rpoint);
                                      Cpoint(InPt4, REP->resval.rpoint);
                                      break;
                     case INSIDE_1  : Cpoint(InPt5, RSP->resval.rpoint);
                                      Cpoint(InPt6, REP->resval.rpoint);
                                      break;
                     case FININ     : Cpoint(FinPt3, RSP->resval.rpoint);
                                      Cpoint(FinPt4, REP->resval.rpoint);
                                      break;
                 }
                 TMP = TMP->next;
             } // while loop
             break;
    }
    switch(StandardWallType)
    {
        case NONE_WallType_350 :
             ads_command(RTSTR,_T("trim"), 
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""), 
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt1, RTPOINT, InPt2,
                         RTPOINT, InPt3, RTPOINT, InPt4, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE); 
             WCD_SubCircleTrim(OutPt1, OutPt2, InPt5, InPt6, Index);
             break;
        case OUTSIDE_WallType_350 :
             ads_command(RTSTR, _T("trim"), 
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt1, RTPOINT, FinPt2, RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR,_T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt1, RTPOINT, InPt2,
                         RTPOINT, InPt3, RTPOINT, InPt4, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(FinPt1, FinPt2, InPt5, InPt6, Index);
             break;
        case INSIDE_WallType_350 :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt3, RTPOINT, FinPt4, RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR,_T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt1, RTPOINT, InPt2,
                         RTPOINT, InPt3, RTPOINT, InPt4, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(OutPt1, OutPt2, FinPt3, FinPt4, Index);
             break;
        case BOTH_WallType_350 :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt1, RTPOINT, FinPt2, RTPOINT, FinPt3, RTPOINT, FinPt4,
                         RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR,_T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt1, RTPOINT, InPt2,
                         RTPOINT, InPt3, RTPOINT, InPt4, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(FinPt1, FinPt2, FinPt3, FinPt4, Index);
             break;
        case NONE_WallType_250_1 :
             ads_command(RTSTR, _T("trim"), 
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""), 
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, OutPt5, RTPOINT, OutPt6,
                         RTPOINT, InPt1, RTPOINT, InPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(OutPt1, OutPt2, InPt5, InPt6, Index);
             break;
        case OUTSIDE_WallType_250_1 :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt1, RTPOINT, FinPt2, RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, OutPt5, RTPOINT, OutPt6,
                         RTPOINT, InPt1, RTPOINT, InPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(FinPt1, FinPt2, InPt5, InPt6, Index);
             break;
        case INSIDE_WallType_250_1 :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt3, RTPOINT, FinPt4, RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, OutPt5, RTPOINT, OutPt6,
                         RTPOINT, InPt1, RTPOINT, InPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(OutPt1, OutPt2, FinPt3, FinPt4, Index);
             break;
        case BOTH_WallType_250_1 :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt1, RTPOINT, FinPt2, RTPOINT, FinPt3, RTPOINT, FinPt4,
                         RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, OutPt5, RTPOINT, OutPt6,
                         RTPOINT, InPt1, RTPOINT, InPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(FinPt1, FinPt2, FinPt3, FinPt4, Index);
             break;
        case NONE_WallType_250_2 : case NONE_WallType_200 :
        case NONE_WallType_180   : case NONE_WallType_150 :
        case NONE_WallType_120   : case NONE_WallType_100 :
        case NONE_WallType_80    :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(OutPt1, OutPt2, InPt5, InPt6, Index);
             WCD_SubCircleTrim1(Opt, OutPt1, OutPt2, InPt5, InPt6, Index);
             break;
        case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200 :
        case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150 :
        case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100 :
        case OUTSIDE_WallType_80    :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt1, RTPOINT, FinPt2, RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(FinPt1, FinPt2, InPt5, InPt6, Index);
             WCD_SubCircleTrim1(Opt, OutPt1, OutPt2, InPt5, InPt6, Index);
             break;
        case INSIDE_WallType_250_2 : case INSIDE_WallType_200 :
        case INSIDE_WallType_180   : case INSIDE_WallType_150 :
        case INSIDE_WallType_120   : case INSIDE_WallType_100 :
        case INSIDE_WallType_80    :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt3, RTPOINT, FinPt4, RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(OutPt1, OutPt2, FinPt3, FinPt4, Index);
             WCD_SubCircleTrim1(Opt, OutPt1, OutPt2, InPt5, InPt6, Index);
             break;
        case BOTH_WallType_250_2 : case BOTH_WallType_200 :
        case BOTH_WallType_180   : case BOTH_WallType_150 :
        case BOTH_WallType_120   : case BOTH_WallType_100 :
        case BOTH_WallType_80    :
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array2[Index].sName,
                         RTENAME, WCD_INT_Array2[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, FinPt1, RTPOINT, FinPt2, RTPOINT, FinPt3, RTPOINT, FinPt4,
                         RTSTR, _T(""), RTNONE);  
             ads_command(RTSTR, _T("trim"),  
                         RTENAME, WCD_INT_Array1[Index].sName,
                         RTENAME, WCD_INT_Array1[Index+1].sName, RTSTR, _T(""),  
                         RTPOINT, OutPt1, RTPOINT, OutPt2, RTPOINT, InPt5, RTPOINT, InPt6,
                         RTSTR, _T(""), RTNONE);  
             WCD_SubCircleTrim(FinPt1, FinPt2, FinPt3, FinPt4, Index);
             WCD_SubCircleTrim1(Opt, OutPt1, OutPt2, InPt5, InPt6, Index);
             break;
    }
}

void WCD_SubCircleTrim(ads_point OUT1, ads_point OUT2, ads_point IN1, ads_point IN2,int Index)
{
    ads_real Dist, PerDist;
    ads_point PerPt1, PerPt2;
    struct resbuf *ENT = NULL, *RAD = NULL, *CEN = NULL;

    ENT = ads_entget(WCD_INT_Array2[Index].sName);
    CEN = assoc(ENT, 10); RAD = assoc(ENT, 40);
    ads_relrb(ENT);
    Dist = ads_distance(CEN->resval.rpoint, OUT1);
    PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
    ads_polar(OUT1, ads_angle(OUT1, OUT2), PerDist, PerPt1);
    Dist = ads_distance(CEN->resval.rpoint, IN1);
    PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
    ads_polar(IN1, ads_angle(IN1, IN2), PerDist, PerPt2);
    ads_command(RTSTR, _T("break"), RTENAME, WCD_INT_Array2[Index].sName,  
                RTPOINT, PerPt2, RTPOINT, PerPt1, RTNONE);

    ENT = ads_entget(WCD_INT_Array2[Index+1].sName);
    CEN = assoc(ENT, 10); RAD = assoc(ENT, 40);
    ads_relrb(ENT);
    Dist = ads_distance(CEN->resval.rpoint, OUT2);
    PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
    ads_polar(OUT2, ads_angle(OUT2, OUT1), PerDist, PerPt1);
    Dist = ads_distance(CEN->resval.rpoint, IN2);
    PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
    ads_polar(IN2, ads_angle(IN2, IN1), PerDist, PerPt2);
    ads_command(RTSTR, _T("break"), RTENAME, WCD_INT_Array2[Index+1].sName,  
                RTPOINT, PerPt1, RTPOINT, PerPt2, RTNONE);
}

void WCD_SubCircleTrim1(TCHAR *Opt, ads_point OUT1, ads_point OUT2, ads_point IN1, ads_point IN2, int Index)  
{
    ads_real Dist, PerDist;
    ads_point PerPt1, PerPt2;
    struct resbuf *ENT = NULL, *RAD = NULL, *CEN = NULL;

    if (_tcscmp(Opt, _T("Y")) == 0)  
    {
        ENT = ads_entget(WCD_INT_Array1[Index].sName);
        CEN = assoc(ENT, 10); RAD = assoc(ENT, 40);
        ads_relrb(ENT);
        Dist = ads_distance(CEN->resval.rpoint, OUT1);
        PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
        ads_polar(OUT1, ads_angle(OUT1, OUT2), PerDist, PerPt1);
        Dist = ads_distance(CEN->resval.rpoint, IN1);
        PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
        ads_polar(IN1, ads_angle(IN1, IN2), PerDist, PerPt2);
        ads_command(RTSTR,_T("break"), RTENAME, WCD_INT_Array1[Index].sName,  
                    RTPOINT, PerPt2, RTPOINT, PerPt1, RTNONE);
    }

    if (_tcscmp(Opt, _T("Y")) == 0)  
    {
        ENT = ads_entget(WCD_INT_Array1[Index+1].sName);
        CEN = assoc(ENT, 10); RAD = assoc(ENT, 40);
        ads_relrb(ENT);
        Dist = ads_distance(CEN->resval.rpoint, OUT2);
        PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
        ads_polar(OUT2, ads_angle(OUT2, OUT1), PerDist, PerPt1);
        Dist = ads_distance(CEN->resval.rpoint, IN2);
        PerDist = sqrt(RAD->resval.rreal * RAD->resval.rreal - Dist * Dist);
        ads_polar(IN2, ads_angle(IN2, IN1), PerDist, PerPt2);
        ads_command(RTSTR, _T("break"), RTENAME, WCD_INT_Array1[Index+1].sName,  
                    RTPOINT, PerPt1, RTPOINT, PerPt2, RTNONE);
    }
}


void FIN_IntProcess(int TYPE, int Index)
{
    switch(TYPE)
    {
        case OUTSIDE :
             WallAngleProcess(WCD_INT_Array2[Index].INT, WCD_INT_Array2[Index + 1].INT);
             ads_polar(WCD_INT_Array2[Index].INT, WallAngle + DTR(90),
                       StandardWallDB[StandardWallType][0], INT1_FINOUT_pt);
             WallAngleProcess(WCD_INT_Array2[Index + 1].INT, WCD_INT_Array2[Index].INT);
             ads_polar(WCD_INT_Array2[Index + 1].INT, WallAngle + DTR(270),
                       StandardWallDB[StandardWallType][0], INT2_FINOUT_pt);
             break;
        case INSIDE :
             WallAngleProcess(WCD_INT_Array2[Index].INT, WCD_INT_Array2[Index + 1].INT);
             ads_polar(WCD_INT_Array2[Index].INT, WallAngle + DTR(270),
                       StandardWallDB[StandardWallType][7], INT1_FININ_pt);
             WallAngleProcess(WCD_INT_Array2[Index + 1].INT, WCD_INT_Array2[Index].INT);
             ads_polar(WCD_INT_Array2[Index + 1].INT, WallAngle + DTR(90),
                       StandardWallDB[StandardWallType][7], INT2_FININ_pt);
             break;
        case BOTH :
             // OUTSIDE Process
             WallAngleProcess(WCD_INT_Array2[Index].INT, WCD_INT_Array2[Index + 1].INT);
             ads_polar(WCD_INT_Array2[Index].INT, WallAngle + DTR(90),
                       StandardWallDB[StandardWallType][0], INT1_FINOUT_pt);
             WallAngleProcess(WCD_INT_Array2[Index + 1].INT, WCD_INT_Array2[Index].INT);
             ads_polar(WCD_INT_Array2[Index + 1].INT, WallAngle + DTR(270),
                       StandardWallDB[StandardWallType][0], INT2_FINOUT_pt);
             // INSIDE Process
             WallAngleProcess(WCD_INT_Array2[Index].INT, WCD_INT_Array2[Index + 1].INT);
             ads_polar(WCD_INT_Array2[Index].INT, WallAngle + DTR(270),
                       StandardWallDB[StandardWallType][7], INT1_FININ_pt);
             WallAngleProcess(WCD_INT_Array2[Index + 1].INT, WCD_INT_Array2[Index].INT);
             ads_polar(WCD_INT_Array2[Index + 1].INT, WallAngle + DTR(90),
                       StandardWallDB[StandardWallType][7], INT2_FININ_pt);
             break;
    } // switch loop
}

void WCD_FINBreak(long Length, int TYPE)
{
    int FINOUT_Chk = FALSE, FININ_Chk = FALSE;
    long i = 0;

    if (StandardWallDB[StandardWallType][0] != -1) FINOUT_Chk = TRUE;
    if (StandardWallDB[StandardWallType][7] != -1) FININ_Chk = TRUE;
    while (i < Length)
    {
        WALL_IntersClear();
        WallAngleProcess(WCD_INT_Array2[i].INT, WCD_INT_Array2[i + 1].INT);
        WallPointProcess(WCD_INT_Array2[i].INT, INTERS_1);
        WallPointProcess(WCD_INT_Array2[i + 1].INT, INTERS_2);
        switch(StandardWallType)
        {
            case USER_WallType :
                 if (FINOUT_Chk == FALSE && FININ_Chk == FALSE)
                 {
                     switch(TYPE)
                     {
                         case CASE1 :
                              ads_command(RTSTR, _T("break"),   
                                          RTENAME, WCD_INT_Array2[i].sName,
                                          RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt, RTNONE);
                              ads_command(RTSTR, _T("break"),   
                                          RTENAME, WCD_INT_Array2[i+1].sName,
                                          RTPOINT, INT2_OUTSIDE_1_pt, RTPOINT, INT2_INSIDE_1_pt, RTNONE);
                              break;
                         case CASE2 :
                              break;
                     }
                 }
                 else if (FINOUT_Chk == TRUE && FININ_Chk == FALSE)
                 {
                     switch(TYPE)
                     {
                         case CASE1 :
                              ads_command(RTSTR, _T("break"),  
                                          RTENAME, WCD_INT_Array2[i].sName,
                                          RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_INSIDE_1_pt, RTNONE);
                              ads_command(RTSTR, _T("break"),   
                                          RTENAME, WCD_INT_Array2[i+1].sName,
                                          RTPOINT, INT2_FINOUT_pt, RTPOINT, INT2_INSIDE_1_pt, RTNONE);
                              break;
                         case CASE2 :
                              break;
                     }
                 }
                 else if (FININ_Chk == TRUE && FINOUT_Chk == FALSE)
                 {
                     switch(TYPE)
                     {
                         case CASE1 :
                              ads_command(RTSTR, _T("break"),  
                                          RTENAME, WCD_INT_Array2[i].sName,
                                          RTPOINT, INT1_FININ_pt, RTPOINT, INT1_OUTSIDE_1_pt, RTNONE);
                              ads_command(RTSTR, _T("break"),  
                                          RTENAME, WCD_INT_Array2[i+1].sName,
                                          RTPOINT, INT2_FININ_pt, RTPOINT, INT2_OUTSIDE_1_pt, RTNONE);
                              break;
                         case CASE2 :
                              break;
                     }
                 }
                 else if (FINOUT_Chk == TRUE && FININ_Chk == TRUE)
                 {
                     switch(TYPE)
                     {
                         case CASE1 :
                              ads_command(RTSTR, _T("break"),  
                                          RTENAME, WCD_INT_Array2[i].sName,
                                          RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_FININ_pt, RTNONE);
                              ads_command(RTSTR, _T("break"),  
                                          RTENAME, WCD_INT_Array2[i+1].sName,
                                          RTPOINT, INT2_FINOUT_pt, RTPOINT, INT2_FININ_pt, RTNONE);
                              break;
                         case CASE2 :
                              break;
                     }
                 }
                 break;
            case NONE_WallType_350   : case NONE_WallType_250_1 :
            case NONE_WallType_250_2 : case NONE_WallType_200   :
            case NONE_WallType_180   : case NONE_WallType_150   :
            case NONE_WallType_120   : case NONE_WallType_100   :
            case NONE_WallType_80    :
                 switch(TYPE)
                 {
                     case CASE1 :
                          ads_command(RTSTR, _T("break"),  
                                      RTENAME, WCD_INT_Array2[i].sName,
                                      RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt, RTNONE);
                          ads_command(RTSTR, _T("break"),  
                                      RTENAME, WCD_INT_Array2[i+1].sName,
                                      RTPOINT, INT2_OUTSIDE_1_pt, RTPOINT, INT2_INSIDE_1_pt, RTNONE);
                          break;
                     case CASE2 :
                          break;
                 }
                 break;
            case OUTSIDE_WallType_350   : case OUTSIDE_WallType_250_1 :
            case OUTSIDE_WallType_250_2 : case OUTSIDE_WallType_200   :
            case OUTSIDE_WallType_180   : case OUTSIDE_WallType_150   :
            case OUTSIDE_WallType_120   : case OUTSIDE_WallType_100   :
            case OUTSIDE_WallType_80    :
                 switch(TYPE)
                 {
                     case CASE1 :
                          ads_command(RTSTR, _T("break"), 
                                      RTENAME, WCD_INT_Array2[i].sName,
                                      RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_INSIDE_1_pt, RTNONE);
                          ads_command(RTSTR, _T("break"), 
                                      RTENAME, WCD_INT_Array2[i+1].sName,
                                      RTPOINT, INT2_FINOUT_pt, RTPOINT, INT2_INSIDE_1_pt, RTNONE);
                     case CASE2 :
                          break;
                 }
                 break;
            case INSIDE_WallType_350   : case INSIDE_WallType_250_1 :
            case INSIDE_WallType_250_2 : case INSIDE_WallType_200   :
            case INSIDE_WallType_180   : case INSIDE_WallType_150   :
            case INSIDE_WallType_120   : case INSIDE_WallType_100   :
            case INSIDE_WallType_80    :
                 switch(TYPE)
                 {
                     case CASE1 :
                          ads_command(RTSTR, _T("break"), 
                                      RTENAME, WCD_INT_Array2[i].sName,
                                      RTPOINT, INT1_FININ_pt, RTPOINT, INT1_OUTSIDE_1_pt, RTNONE);
                          ads_command(RTSTR, _T("break"), 
                                      RTENAME, WCD_INT_Array2[i+1].sName,
                                      RTPOINT, INT2_FININ_pt, RTPOINT, INT2_OUTSIDE_1_pt, RTNONE);
                     case CASE2 :
                          break;
                 }
                 break;
            case BOTH_WallType_350   : case BOTH_WallType_250_1 :
            case BOTH_WallType_250_2 : case BOTH_WallType_200   :
            case BOTH_WallType_180   : case BOTH_WallType_150   :
            case BOTH_WallType_120   : case BOTH_WallType_100   :
            case BOTH_WallType_80    :
                 switch(TYPE)
                 {
                     case CASE1 :
                          ads_command(RTSTR, _T("break"), 
                                      RTENAME, WCD_INT_Array2[i].sName,
                                      RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_FININ_pt, RTNONE);
                          ads_command(RTSTR, _T("break"), 
                                      RTENAME, WCD_INT_Array2[i+1].sName,
                                      RTPOINT, INT2_FINOUT_pt, RTPOINT, INT2_FININ_pt, RTNONE);
                     case CASE2 :
                          break;
                 }
                 break;
        } // switch loop
        i = i + 2;
    } // while loop
}

void WCD_COLBreak(long Length)
{
    long i = 0;

    while (i < Length)
    {
        WALL_IntersClear();
        WallAngleProcess(WCD_INT_Array1[i].INT, WCD_INT_Array1[i+1].INT);
        WallPointProcess(WCD_INT_Array1[i].INT, INTERS_1);
        WallPointProcess(WCD_INT_Array1[i+1].INT, INTERS_2);
        ads_command(RTSTR, _T("break"), 
                    RTENAME, WCD_INT_Array1[i].sName,
                    RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt, RTNONE);
        ads_command(RTSTR, _T("break"), 
                    RTENAME, WCD_INT_Array1[i+1].sName,
                    RTPOINT, INT2_OUTSIDE_1_pt, RTPOINT, INT2_INSIDE_1_pt, RTNONE);
        i = i + 2;
    } // while loop
}

// WUD
void UserWallClear(void)
{
    StandardWallDB[StandardWallType][0] = -1;
    StandardWallDB[StandardWallType][1] = -1;
    StandardWallDB[StandardWallType][2] = -1;
    StandardWallDB[StandardWallType][3] = -1;
    StandardWallDB[StandardWallType][4] = -1;
    StandardWallDB[StandardWallType][5] = -1;
    StandardWallDB[StandardWallType][6] = -1;
    StandardWallDB[StandardWallType][7] = -1;
}

void UserWallReplace(void)
{
    int i;
    TCHAR Out_1[4] = _T(""), Out_2[4] = _T(""), Out_3[4] = _T(""); 
    TCHAR In_1[4] = _T(""), In_2[4] = _T(""), In_3[4] = _T(""); 
    TCHAR OutFin[4] = _T(""), InFin[4] = _T(""); 
    struct WUD_DATA *TMP = NULL;

    if (WUD_ListPos == 0)
    {	TMP = WUD_HEAD;		}
    else
    {
        TMP = WUD_HEAD;
        for(i = 0;i < WUD_ListPos;i++)
            TMP = TMP->next;
    }
    _tcsncpy(Out_1, TMP->UserWallList + 11, 3); 
    if (_tcscmp(Out_1, _T("   ")) == 0)	{	StandardWallDB[36][1] = -1;	} 
    else							{	StandardWallDB[36][1] = _ttoi(Out_1);	} 

    _tcsncpy(Out_2, TMP->UserWallList + 15, 3); 
    if (_tcscmp(Out_2, _T("   ")) == 0)	{	StandardWallDB[36][2] = -1;	} 
    else							{	StandardWallDB[36][2] = _ttoi(Out_2);	} 

    _tcsncpy(Out_3, TMP->UserWallList + 19, 3); 
    if (_tcscmp(Out_3, _T("   ")) == 0)	{	StandardWallDB[36][3] = -1;	} 
    else							{	StandardWallDB[36][3] = _ttoi(Out_3);	} 

    _tcsncpy(In_1, TMP->UserWallList + 23, 3); 
    if (_tcscmp(In_1, _T("   ")) == 0)	{	StandardWallDB[36][6] = -1;	} 
    else							{	StandardWallDB[36][6] = _ttoi(In_1);		} 

    _tcsncpy(In_2, TMP->UserWallList + 27, 3); 
    if (_tcscmp(In_2, _T("   ")) == 0)	{	StandardWallDB[36][5] = -1;	} 
    else							{	StandardWallDB[36][5] = _ttoi(In_2);		} 

    _tcsncpy(In_3, TMP->UserWallList + 31, 3); 
    if (_tcscmp(In_3, _T("   ")) == 0)	{	StandardWallDB[36][4] = -1;	} 
    else							{	StandardWallDB[36][4] = _ttoi(In_3);		} 

    _tcsncpy(OutFin, TMP->UserWallList + 35, 3); 
    if (_tcscmp(OutFin, _T("   ")) == 0 ){	StandardWallDB[36][0] = -1;	} 
    else							{	StandardWallDB[36][0] = _ttoi(OutFin);	} 

    _tcsncpy(InFin, TMP->UserWallList + 39, 3); 
    if (_tcscmp(InFin, _T("   ")) == 0)	{	StandardWallDB[36][7] = -1;	} 
    else							{	StandardWallDB[36][7] = _ttoi(InFin);	} 
}

int WUD_FileOpen(void)
{
    FILE *fp;
    TCHAR DFS[_MAX_PATH]; 

    _stprintf(DFS, _T("%s"), acpxDataLocation());  
    if (DFS[0])
    {
        if (DFS[_tcslen(DFS) - 1] != _T('\\')) 
        {	_tcscat(DFS, _T("\\WALL.DFS"));	} 
        else
        {	_tcscat(DFS, _T("WALL.DFS"));	}  
    }
    if ((fp = _tfopen(DFS, _T("r"))) == NULL)  
    {
        ads_printf(_T("\nWALL.DFS File Open Failed."));  
        //fclose(fp);
        return FALSE;
    } // if loop
    WUD_MakeLinkedList(fp);
    fclose(fp);
    return TRUE;
}

void WUD_MakeLinkedList(FILE *tmp)
{
    TCHAR BUF[80];  
    struct WUD_DATA *P = NULL, *OLD = NULL;

    if (WUD_HEAD == NULL)
    {
        WUD_HEAD = (struct WUD_DATA *) malloc(sizeof(struct WUD_DATA));
        _fgetts(BUF, 80, tmp);  
        BUF[_tcslen(BUF) - 1] = _T('\0');  
        _tcscpy(WUD_HEAD->UserWallList, BUF);  
    } // if loop 
    OLD = WUD_HEAD;
    while (TRUE)
    {
        _fgetts(BUF, 80, tmp);  
        BUF[_tcslen(BUF) - 1] = _T('\0');  
        if (feof(tmp)) break;
        P = (struct WUD_DATA *) malloc(sizeof(struct WUD_DATA));
        _tcscpy(P->UserWallList, BUF);  
        OLD->next = P;
        OLD = P;
    } // while loop
    OLD->next = NULL;
}


int UserWallMethodCheck(void)
{
    int i, Count = 0;

    UserWallReplace();
    for(i = 2; i < 6;i++)
        if (StandardWallDB[StandardWallType][i] != -1) Count++;
    if (Count == 2) {	return TRUE;	}
    else			{	return FALSE;	}
}

int TickValueCheck(TCHAR *String)  
{
   size_t i;

    for(i = 0;i < _tcslen(String);i++)  
        if (_istalpha(*(String + i))) return FALSE;  
    return TRUE;
}

void WallDFSWrite(void)
{
    FILE *fp;
    TCHAR DFS[_MAX_PATH];  
    struct WUD_DATA *TMP = NULL;

    _stprintf(DFS, _T("%s"), acpxDataLocation());  
    if (DFS[0])
    {
        if (DFS[_tcslen(DFS) - 1] != _T('\\'))  
        {	_tcscat(DFS, _T("\\WALL.DFS"));	}  
        else
        {	_tcscat(DFS, _T("WALL.DFS"));	}  
    }
    if ((fp = _tfopen(DFS, _T("w"))) == NULL)  
    {
        ads_printf(_T("\nWALL.DFS File Save Failed."));  
        //fclose(fp);
        return;
    } // if loop
    TMP = WUD_HEAD;
    while (TMP != NULL)
    {
        _ftprintf(fp, _T("%s\n"), TMP->UserWallList);  
        TMP = TMP->next;
    }
    fclose(fp);
}


void WUD_ListValueNew(void)
{
    int i;
    TCHAR NullString[45] = _T("");  
    struct WUD_DATA *TMP = NULL;

    _tcscpy(NullString, _T("                                            "));  
    for(i = 0;i < 10;i++) *(NullString + i) = *(WUD_WallTypeName + i);
    *(NullString+ 10) = _T(','); 
    for(i = 0;i < 3;i++) *(NullString+ i + 11) = *(WUD_Outside_1 + i);
    *(NullString + 14) = _T(','); 
    for(i = 0;i < 3;i++) *(NullStri ng+ i + 15) = *(WUD_Outside_2 + i);
    *(NullString + 18) = _T(',');
    for(i = 0;i < 3;i++) *(NullString + i + 19) = *(WUD_Outside_3 + i);
    *(NullString + 22) = _T(','); 
    for(i = 0;i < 3;i++) *(NullString + i + 23) = *(WUD_Inside_1 + i);
    *(NullString + 26) = _T(','); 
    for(i = 0;i < 3;i++) *(NullString + i + 27) = *(WUD_Inside_2 + i);
    *(NullString + 30) = _T(','); 
    for(i = 0;i < 3;i++) *(NullString + i + 31) = *(WUD_Inside_3 + i);
    *(NullString + 34) = _T(','); 
    for(i = 0;i < 3;i++) *(NullString + i + 35) = *(WUD_OutFin + i);
    *(NullString + 38) = _T(','); 
    for(i = 0;i < 3;i++) *(NullString + i + 39) = *(WUD_InFin + i);
    *(NullString + 42) = _T(','); 

    TMP = WUD_HEAD;
    if (WUD_ListPos != 0)
    {
        for(i = 0;i < WUD_ListPos;i++)
            TMP = TMP->next;
    }
    _tcscpy(TMP->UserWallList, NullString);  
}
*/

/*----------------------------------------------------------------------------
void WUD_CloseProcess(void)
{
    struct SelectGroup *TMP = NULL;

    TMP = GRP_2;
    GRP_2 = NULL;
    OsModeSet(0);
    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_1, WALL_CloseEnd_2);
    WallPointProcess(WALL_CloseEnd_1, INTERS_1);
    WallPointProcess(WALL_CloseEnd_2, INTERS_2);
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_3);
    WallPointProcess(WALL_StartPoint, INTERS_4);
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
			case 2 : WUD_WallEntityModify1(TMP, EP);
					 WUD_WallEntityModify1(GRP_2, SP);
					 break;
			case 3 : WUD_WallEntityModify2(TMP, EP);
					 WUD_WallEntityModify2(GRP_2, SP);
					 break;
			case 4 : WUD_WallEntityModify3(TMP, EP);
					 WUD_WallEntityModify3(GRP_2, SP);
					 break;
		} // switch loop
	}

    WALL_IntersClear();
    WallAngleProcess(WALL_CloseEnd_2, WALL_StartPoint);
    WallPointProcess(WALL_CloseEnd_2, INTERS_1);
    WallPointProcess(WALL_StartPoint, INTERS_2);
    WallAngleProcess(WALL_StartPoint, WALL_ClosePoint);
    WallPointProcess(WALL_StartPoint, INTERS_3);
    WallPointProcess(WALL_ClosePoint, INTERS_4);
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
			case 2 : WUD_WallEntityModify1(GRP_2, EP);
					 WUD_WallEntityModify1(GRP_HEAD, SP);
					 break;
			case 3 : WUD_WallEntityModify2(GRP_2, EP);
					 WUD_WallEntityModify2(GRP_HEAD, SP);
					 break;
			case 4 : WUD_WallEntityModify3(GRP_2, EP);
					 WUD_WallEntityModify3(GRP_HEAD, SP);
					 break;
		} // switch loop
	}
}
*/


//blocked by iknow
/*
void WUD_CapProcess(void)
{
    int i;
    int FINOUT_Chk = FALSE, FININ_Chk = FALSE;

    WALL_IntersClear();
    WallAngleProcess(WALL_StartPoint, WALL_CapPoint);
    WallPointProcess(WALL_StartPoint, INTERS_1);
    WallPointProcess(WALL_CapPoint, INTERS_2);
    WallAngleProcess(WALL_CapEnd_1, WALL_CapEnd_2);
    WallPointProcess(WALL_CapEnd_1, INTERS_3);
    WallPointProcess(WALL_CapEnd_2, INTERS_4);

    if (StandardWallType != USER_WallType)
    {
        WALL_CapProcess(WALL_MORE);
        return;
    }

    //----- Data Present Check -----
    for(i = 0;i < 8;i++)
    {
        switch(i)
        {
            case 0 : if (StandardWallDB[StandardWallType][0] != -1) FINOUT_Chk = TRUE;
                     break;
            case 7 : if (StandardWallDB[StandardWallType][7] != -1) FININ_Chk = TRUE;
                     break;
        } // switch loop
    } // for loop

    // SetLayer("C03");
    //setlayer("C03");
	strcpy(WallLineLayer, setlayer("C03"));
	//Make_Clayer(WallLineLayer);
    ads_command(RTSTR, "line",
                RTPOINT, INT1_OUTSIDE_1_pt, RTPOINT, INT1_INSIDE_1_pt,
                RTSTR, "", RTNONE);
    ads_command(RTSTR, "line",
                RTPOINT, INT4_OUTSIDE_1_pt, RTPOINT, INT4_INSIDE_1_pt,
                RTSTR, "", RTNONE);

	//strcpy(FinishLineLayer, setlayer("C12"));
	Make_Clayer(FinishLineLayer);
    if (FINOUT_Chk == FALSE && FININ_Chk == FALSE)
    {
        WUD_CapModify(GRP_HEAD, SP, NONE);
        WUD_CapModify(GRP_2, EP, NONE);
    }
    if (FINOUT_Chk == TRUE && FININ_Chk == FALSE)
    {
        WUD_CapModify(GRP_HEAD, SP, OUTSIDE);
        WUD_CapModify(GRP_2, EP, OUTSIDE);
        //strcpy(FinishLineLayer, setlayer("C12"));
		Make_Clayer(FinishLineLayer);
        ads_command(RTSTR, _T("line"), 
                    RTPOINT, INT1_FINOUT_pt, RTPOINT, INT1_OUTSIDE_1_pt,
                    RTSTR, _T(""), RTNONE);  
        ads_command(RTSTR, _T("line"),  
                    RTPOINT, INT4_FINOUT_pt, RTPOINT, INT4_OUTSIDE_1_pt,
                    RTSTR, _T(""), RTNONE);  
    }
    else if (FININ_Chk == TRUE && FINOUT_Chk == FALSE)
    {
        WUD_CapModify(GRP_HEAD, SP, INSIDE);
        WUD_CapModify(GRP_2, EP, INSIDE);
        //strcpy(FinishLineLayer, setlayer("C12"));
		Make_Clayer(FinishLineLayer);
        ads_command(RTSTR, _T("line"),  
                    RTPOINT, INT1_FININ_pt, RTPOINT, INT1_INSIDE_1_pt,
                    RTSTR, _T(""), RTNONE);  
        ads_command(RTSTR, _T("line"),  
                    RTPOINT, INT4_FININ_pt, RTPOINT, INT4_INSIDE_1_pt,
                    RTSTR, _T(""), RTNONE);  
    }
    else if (FINOUT_Chk == TRUE && FININ_Chk == TRUE)
    {
        WUD_CapModify(GRP_HEAD, SP, BOTH);
        WUD_CapModify(GRP_2, EP, BOTH);
    }
}




void WUD_CapModify(struct SelectGroup *MOD_HEAD, int TYPE, int SW)
{
    int i;
    int OUT_2_Chk = FALSE, OUT_3_Chk = FALSE, IN_3_Chk = FALSE, IN_2_Chk = FALSE;
    struct SelectGroup *TMP = NULL;
    struct resbuf *RSP = NULL, *REP = NULL, *RB = NULL;
    ads_point MOD, MOD_1, MOD_2, MOD_3, MOD_4;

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
    TMP = MOD_HEAD;
    while (TMP != NULL)
    {
        RSP = assoc(TMP->Entity, 10); REP = assoc(TMP->Entity, 11);
        switch(TYPE)
        {
            case SP :
                 RB = assoc(TMP->Entity, 10);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                 case OUTSIDE_2 : case OUTSIDE_3 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case OUTSIDE_3 : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(RSP->resval.rpoint, ads_angle(RSP->resval.rpoint, REP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_2 : case OUTSIDE_3 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case OUTSIDE_3 : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                 case OUTSIDE_2 : case INSIDE_3 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(RSP->resval.rpoint, ads_angle(RSP->resval.rpoint, REP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_2 : case INSIDE_3 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                 case OUTSIDE_2 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(RSP->resval.rpoint, ads_angle(RSP->resval.rpoint, REP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_2 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                 case OUTSIDE_3 : case INSIDE_3 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(RSP->resval.rpoint, ads_angle(RSP->resval.rpoint, REP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 : case INSIDE_3 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                 case OUTSIDE_3 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(RSP->resval.rpoint, ads_angle(RSP->resval.rpoint, REP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                 case INSIDE_3 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(RSP->resval.rpoint, ads_angle(RSP->resval.rpoint, REP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
				 // Eun code -------------------------------------- 98.2.6
				 // fin과 col layer만 있을 경우 cap 씌우는 routine.
				 // 특히 col이 IN_1과 OUT_1에만 있을 경우....
				 else if(IN_3_Chk == FALSE && IN_2_Chk == FALSE && OUT_3_Chk == FALSE && OUT_2_Chk == FALSE)
				 {
					 switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                 case INSIDE_3 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(RSP->resval.rpoint, ads_angle(RSP->resval.rpoint, REP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 : case INSIDE_2 :
                                      ads_polar(RSP->resval.rpoint,
                                                ads_angle(RSP->resval.rpoint, REP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
							  break;
					 }
				 }
				 // -------------------------------------------------------
                 break;
            case EP :
                 RB = assoc(TMP->Entity, 11);
                 // Case 1 Process
                 if (OUT_2_Chk == TRUE && OUT_3_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_2 : case OUTSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 _ttoi(CapDistance), MOD);  
                                       switch(TMP->WallType)
                                       {
                                           case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                           case OUTSIDE_3 : Cpoint(MOD_2, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(REP->resval.rpoint, ads_angle(REP->resval.rpoint, RSP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_2 : case OUTSIDE_3 :
                                      ads_polar(REP->resval.rpoint,
                                                ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case OUTSIDE_3 : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 2 Process
                 else if (OUT_2_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_2 : case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 _ttoi(CapDistance), MOD);  
                                       switch(TMP->WallType)
                                       {
                                           case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                           case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(REP->resval.rpoint, ads_angle(REP->resval.rpoint, RSP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_2 : case INSIDE_3 :
                                      ads_polar(REP->resval.rpoint,
                                                ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 3 Process
                 else if (OUT_2_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_2 : case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 _ttoi(CapDistance), MOD);  
                                       switch(TMP->WallType)
                                       {
                                           case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                           case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(REP->resval.rpoint, ads_angle(REP->resval.rpoint, RSP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_2 : case INSIDE_2 :
                                      ads_polar(REP->resval.rpoint,
                                                ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_2 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 4 Process
                 else if (OUT_3_Chk == TRUE && IN_3_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 : case INSIDE_3 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 _ttoi(CapDistance), MOD);  
                                       switch(TMP->WallType)
                                       {
                                           case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                           case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(REP->resval.rpoint, ads_angle(REP->resval.rpoint, RSP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 : case INSIDE_3 :
                                      ads_polar(REP->resval.rpoint,
                                                ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_3  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 5 Process
                 else if (OUT_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                  case OUTSIDE_3 : case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 _ttoi(CapDistance), MOD);  
                                       switch(TMP->WallType)
                                       {
                                           case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                           case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(REP->resval.rpoint, ads_angle(REP->resval.rpoint, RSP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case OUTSIDE_3 : case INSIDE_2 :
                                      ads_polar(REP->resval.rpoint,
                                                ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case OUTSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2  : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
                 // Case 6 Process
                 else if (IN_3_Chk == TRUE && IN_2_Chk == TRUE)
                 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 : case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 _ttoi(CapDistance), MOD);  
                                       switch(TMP->WallType)
                                       {
                                           case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                           case INSIDE_2 : Cpoint(MOD_2, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(REP->resval.rpoint, ads_angle(REP->resval.rpoint, RSP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 : case INSIDE_2 :
                                      ads_polar(REP->resval.rpoint,
                                                ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2 : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
                     }
                 }
				 // Eun code -------------------------------------- 98.2.6
				 // fin과 col layer만 있을 경우 cap 씌우는 routine.
				 // 특히 col이 IN_1과 OUT_1에만 있을 경우....
				 else if(IN_3_Chk == FALSE && IN_2_Chk == FALSE && OUT_3_Chk == FALSE && OUT_2_Chk == FALSE)
				 {
                     switch(SW)
                     {
                         case NONE : case OUTSIDE : case INSIDE :
                              switch(TMP->WallType)
                              {
                                  case INSIDE_3 : case INSIDE_2 :
                                       ads_polar(REP->resval.rpoint,
                                                 ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                 _ttoi(CapDistance), MOD);  
                                       switch(TMP->WallType)
                                       {
                                           case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                           case INSIDE_2 : Cpoint(MOD_2, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                              }
                              break;
                         case BOTH :
                              switch(TMP->WallType)
                              {
                                  case FINOUT : case FININ :
                                       ads_polar(REP->resval.rpoint, ads_angle(REP->resval.rpoint, RSP->resval.rpoint), -25, MOD);
                                       switch(TMP->WallType)
                                       {
                                           case FINOUT : Cpoint(MOD_3, MOD); break;
                                           case FININ  : Cpoint(MOD_4, MOD); break;
                                       }
                                       Cpoint(RB->resval.rpoint, MOD);
                                       ads_entmod(TMP->Entity);
                                       break;
                                  case INSIDE_3 : case INSIDE_2 :
                                      ads_polar(REP->resval.rpoint,
                                                ads_angle(REP->resval.rpoint, RSP->resval.rpoint),
                                                _ttoi(CapDistance), MOD);  
                                      switch(TMP->WallType)
                                      {
                                          case INSIDE_3 : Cpoint(MOD_1, MOD); break;
                                          case INSIDE_2 : Cpoint(MOD_2, MOD); break;
                                      }
                                      Cpoint(RB->resval.rpoint, MOD);
                                      ads_entmod(TMP->Entity);
                                      break;
                              }
                              break;
					 }
				 }
				 // -------------------------------------------------------
                 break;
        }
        TMP = TMP->next;
    }
	Make_Clayer(FreeWallLayer);
    ads_command(RTSTR, _T("line"), RTPOINT, MOD_1, RTPOINT, MOD_2, RTSTR, _T(""), RTNONE);  
	Make_Clayer(FinishLineLayer);
    ads_command(RTSTR, _T("line"), RTPOINT, MOD_3, RTPOINT, MOD_4, RTSTR, _T(""), RTNONE);  
}

*/

//blocked by iknow
/*
void LayerSetting(struct SelectGroup *HEAD)
{
    struct SelectGroup *TMP = NULL;

    TMP = HEAD;
    while (TMP != NULL)
    {
        switch(TMP->WallType)
        {
            case FINOUT : case FININ :
				 Make_Clayer(FinishLineLayer);
                 break;
            case OUTSIDE_1 : case INSIDE_1 :
				 Make_Clayer(WallLineLayer);
                 break;
            case OUTSIDE_2 : case OUTSIDE_3 :
            case INSIDE_3  : case INSIDE_2 :
				 Make_Clayer(FreeWallLayer);
                 break;
        } // switch loop
        TMP = TMP->next;
    } // while loop
}


ads_real Check_Angle(ads_real angle)
{
	while(angle < 0)
	{
		angle = angle + 360;
	}
	while(angle >= 360)
	{
		angle = angle - 360;
	}
	return angle;
}


void UndoPointStore(ads_point POINT)
{
    struct UndoPoint *TMP = NULL, *P = NULL;

    if (UNDO_HEAD == NULL)
    {
        UNDO_HEAD = (struct UndoPoint *) malloc(sizeof(struct UndoPoint));
        Cpoint(UNDO_HEAD->UndoPt, POINT);
        UNDO_HEAD->next = NULL;
    }
    else
    {
        TMP = UNDO_HEAD;
        while (TRUE)
        {
            if (TMP->next == NULL) break;
            TMP = TMP->next;
        }
        P = (struct UndoPoint *) malloc(sizeof(struct UndoPoint));
        Cpoint(P->UndoPt, POINT);
        P->next = NULL;
        TMP->next = P;
    }
}


void LayerOFF(TCHAR *LayerName)  
{
    struct resbuf *TBL = NULL;  
	int nVer =0;
//	struct resbuf CurVer;


    if ((TBL = ads_tblsearch(_T("LAYER"), LayerName, 0)) != NULL) 
    {
		ads_command(RTSTR, _T("-layer"), RTSTR, _T("off"), RTSTR, LayerName, RTSTR, _T(""), RTNONE);  
        ads_relrb(TBL);
    } // if loop
}


void LayerON(TCHAR *LayerName)  
{
    struct resbuf *TBL = NULL;
	int nVer = 0;	
//	struct resbuf CurVer;

    if ((TBL = ads_tblsearch(_T("LAYER"), LayerName, 0)) != NULL)  
    {
		ads_command(RTSTR, _T("-layer"), RTSTR, _T("on"), RTSTR, LayerName, RTSTR, _T(""), RTNONE);  
        ads_relrb(TBL);
    } // if loop
}
*/


// WHD

int wall_hatch()
{
    int retcode;
    double lmarg,rmarg,lmain,rmain,val;
    ads_name tent,dellist;
    TCHAR temp[15];  
    ads_real ang,len,ang1,totalen;
    ads_point pt1,pt2,pt,pt1l,pt1r,pt1li,pt1ri,pt2l,pt2r,
              pt2li,pt2ri,nptl,nptr,nptli,nptri,pt3l,pt3r,
              pt3li,pt3ri,pt4l,pt4r,pt4li,pt4ri;


   if(Whd_D){
       if(!_tcscmp(Whd_LM,_T("Center"))){  
          lmarg=Whd_TW/2;
          rmarg=Whd_TW-lmarg;
          lmain=lmarg-Whd_LW;
          rmain=rmarg-Whd_RW;
       }
       else if(!_tcscmp(Whd_LM,_T("Left"))){ 
          lmarg=Whd_LW/2;
          rmarg=Whd_TW-lmarg;
          lmain=0-lmarg;
          rmain=rmarg-Whd_RW;
       }
       else if(!_tcscmp(Whd_LM,_T("Right"))){ 
          rmarg=Whd_RW/2;
          lmarg=Whd_TW-rmarg;
          lmain=lmarg-Whd_LW;
          rmain=0-rmarg;
       }
       else{
          val=_tstof(Whd_LM); 
          if(val){
             lmarg=val;
             rmarg=Whd_TW-val;
             lmain=lmarg-Whd_LW;
             rmain=rmarg-Whd_RW;
          }
          else {
//           _MSGTable(394);
//			 ads_printf(MsgBUF);//"\nError: Invalid value in margin!!!"
			  ads_printf(_T("\nError: Invalid value in margin!"));  
             return RTERROR;
          }
       }
    }
    else{
       if(!_tcscmp(Whd_LM,_T("Center"))){ 
          lmarg=Whd_TW/2;
          rmarg=lmarg;
          lmain=lmarg;
          rmain=lmarg;
       }
       else{
          val=_tstof(Whd_LM); 
          if(val){
             lmarg=val;
             rmarg=Whd_TW-val;
             lmain= lmarg;
             rmain=rmarg;
          }
          else {
//           _MSGTable(394);
//			 ads_printf(MsgBUF); //"\nError: Invalid value in margin!!!"
			  ads_printf(_T("\nError: Invalid value in margin!")); 
             return RTERROR;
          }
       }
    }
    Make_Clayer(WhdLayer);
    set_color(WhdColor);

    set_var_int(_T("OSMODE"),33); 

    //_MSGTable(780);
	if((retcode=GetPoint(NULL, _T("\n시작점: "),pt1))<0){ //"\n>> Start point [1.P] : "  
       if(retcode==RTCAN) return retcode;
       return retcode;
    }
    if(retcode==RTNONE)  return retcode;

    //_MSGTable(529);
	if((retcode=GetPoint(pt1, _T("\n다음점: "),pt2))<0){	//"\n>> Next point [2.P] : "  
       if(retcode==RTCAN) return retcode;
       return retcode;
    }
    if(retcode==RTNONE)  return retcode;

    set_var_int(_T("OSMODE"),0); 

    ang=ads_angle(pt1,pt2);
    len=ads_distance(pt1,pt2);

    ads_polar(pt1,ang+PI/2,lmarg,pt1l);
    ads_polar(pt1,ang-PI/2,rmarg,pt1r);
    ads_polar(pt2,ang+PI/2,lmarg,pt2l);
    ads_polar(pt2,ang-PI/2,rmarg,pt2r);
    ads_polar(pt1,ang+PI/2,lmain,pt1li);
    ads_polar(pt1,ang-PI/2,rmain,pt1ri);
    ads_polar(pt2,ang+PI/2,lmain,pt2li);
    ads_polar(pt2,ang-PI/2,rmain,pt2ri);


    if(Whd_D){
       set_var_int(_T("OSMODE"),0); 

       ads_command(RTSTR,_T("pline"),RTPOINT,pt1l,RTPOINT,pt2l, 
                   RTPOINT,pt2li,RTPOINT,pt1li,RTSTR,_T("c"),RTNONE); 
       ads_entlast(dellist);
       hat_draw(dellist,pt1l,pt2l);
       ads_entdel(dellist);

       ads_command(RTSTR,_T("pline"),RTPOINT,pt2r,RTPOINT,pt1r, 
                   RTPOINT,pt1ri,RTPOINT,pt2ri,RTSTR,_T("c"),RTNONE); 
       ads_entlast(dellist);
       hat_draw(dellist,pt1l,pt2l);
       ads_entdel(dellist);
    }
    else{
       set_var_int(_T("OSMODE"),0); 

       ads_command(RTSTR,_T("pline"),RTPOINT,pt1l,RTPOINT,pt2l, 
                   RTPOINT,pt2r,RTPOINT,pt1r,RTSTR,_T("c"),RTNONE); 
       ads_entlast(dellist);
       hat_draw(dellist,pt1l,pt2l);
       ads_entdel(dellist);
    }

    ads_rtos(len,2,-1,temp);
    //_MSGTable(923);
	ads_printf(_T("\n벽체 길이 = %s"),temp);	//"\n>> Wall length= %s mm"   
    totalen=len;

    set_var_int(_T("OSMODE"),33); 
    //_MSGTable(532);
	if((retcode=GetPoint(pt2, _T("\n다음점: "),pt))<0){ //"\n>> Next point [N.P] : "   
       if(retcode==RTCAN) return retcode;
       return retcode;
    }
    if(retcode==RTNONE)  return retcode;

    set_var_int(_T("OSMODE"),0); 

    ang1=ads_angle(pt2,pt);
    if(ang1==ang)
       return RTERROR;

    while(1)
	{
       Cpoint(pt1,pt2);
       Cpoint(pt2,pt);

       ang=ads_angle(pt1,pt2);
       len=ads_distance(pt1,pt2);

       ads_polar(pt1,ang+PI/2,lmarg,pt3l);
       ads_polar(pt1,ang-PI/2,rmarg,pt3r);
       ads_polar(pt2,ang+PI/2,lmarg,pt4l);
       ads_polar(pt2,ang-PI/2,rmarg,pt4r);
       ads_polar(pt1,ang+PI/2,lmain,pt3li);
       ads_polar(pt1,ang-PI/2,rmain,pt3ri);
       ads_polar(pt2,ang+PI/2,lmain,pt4li);
       ads_polar(pt2,ang-PI/2,rmain,pt4ri);

	   nptl[0] = 0;		nptl[1] = 0;	nptl[2] = 0;
	   nptr[0] = 0;		nptr[1] = 0;	nptr[2] = 0;
	   nptli[0] = 0;	nptli[1] = 0;	nptli[2] = 0;
	   nptri[0] = 0;	nptri[1] = 0;	nptri[2] = 0;

	   {
		ads_point tmp1,tmp2,tmp3,tmp4,tmp5,tmp6,tmp7,tmp8;
		IntersPoint(pt1l,pt2l,pt3l,pt4l,0,nptl);
		IntersPoint(pt1r,pt2r,pt3r,pt4r,0,nptr);
		IntersPoint(pt1li,pt2li,pt3li,pt4li,0,nptli);
		IntersPoint(pt1ri,pt2ri,pt3ri,pt4ri,0,nptri);
		if(Whd_D)  // double
		{
			if(Compare_Point_Empty(nptr) == 0 || Compare_Point_Empty(nptli) == 0 || Compare_Point_Empty(nptri) == 0)
			{	 
			ads_polar(pt2l,ang+PI/2,lmarg,tmp1);
			ads_polar(pt2r,ang-PI/2,rmarg,tmp2);
			ads_polar(pt2li,ang+PI/2,lmain,tmp3);
			ads_polar(pt2ri,ang-PI/2,rmain,tmp4);
		    ads_polar(pt3l,ang-PI,lmarg,tmp5);
		    ads_polar(pt3r,ang+PI,rmarg,tmp6);
		    ads_polar(pt3li,ang,lmain,tmp7);		//-PI
		    ads_polar(pt3ri,ang+PI,rmain,tmp8);
			}
			else  // clock wise
			{
			ads_polar(pt2l,ang+PI/2,lmarg,tmp1);
			ads_polar(pt2r,ang+PI/2,rmarg,tmp2);
			ads_polar(pt2li,ang+PI/2,lmain,tmp3);
			ads_polar(pt2ri,ang+PI/2,rmain,tmp4);
		    ads_polar(pt3l,ang+PI,lmarg,tmp5);
		    ads_polar(pt3r,ang+PI,rmarg,tmp6);
		    ads_polar(pt3li,ang+PI,lmain,tmp7);
		    ads_polar(pt3ri,ang+PI,rmain,tmp8);
			}
			IntersPoint(pt1l,tmp1,tmp5,pt4l,0,nptl);
			IntersPoint(pt1r,tmp2,tmp6,pt4r,0,nptr);
			IntersPoint(pt1li,tmp3,tmp7,pt4li,0,nptli);
			IntersPoint(pt1ri,tmp4,tmp8,pt4ri,0,nptri);
		}
		else //single
		{
			if(Compare_Point_Empty(nptr) == 1 ||Compare_Point_Empty(nptri) == 1)   // clock wise
			{
				ads_point tmp1,tmp2,tmp3,tmp4;
				ads_polar(pt2l,ang+PI/2,lmarg,tmp1);
				ads_polar(pt2li,ang+PI/2,lmain,tmp2);
				ads_polar(pt3l,ang-PI,lmarg,tmp3);
				ads_polar(pt3li,ang-PI,lmain,tmp4);

				IntersPoint(pt1l,tmp1,tmp3,pt4l,0,nptl);
				IntersPoint(pt1r,pt2r,pt3r,pt4r,0,nptr);
				IntersPoint(pt1li,tmp2,tmp4,pt4li,0,nptli);
				IntersPoint(pt1ri,pt2ri,pt3ri,pt4ri,0,nptri);
			}
			else if(Compare_Point_Empty(nptl) == 1 || Compare_Point_Empty(nptli) == 1) 
			{
				ads_point tmp1,tmp2,tmp3,tmp4;
				ads_polar(pt2r,ang-PI/2,lmarg,tmp1);
				ads_polar(pt2ri,ang-PI/2,lmain,tmp2);
				ads_polar(pt3r,ang-PI,lmarg,tmp3);
				ads_polar(pt3ri,ang-PI,lmain,tmp4);

				IntersPoint(pt1l,pt2l,pt3l,pt4l,0,nptl);
				IntersPoint(pt1r,tmp1,tmp3,pt4r,0,nptr);
				IntersPoint(pt1li,pt2li,pt3li,pt4li,0,nptli);
				IntersPoint(pt1ri,tmp2,tmp4,pt4ri,0,nptri);
			}
		}
	   }
	   
	     
	   if(Whd_D){
          set_var_int(_T("OSMODE"),0); 

          ads_entlast(tent);
          ads_entdel(tent);
          ads_entlast(tent);
          ads_entdel(tent);

          ads_command(RTSTR,_T("pline"),RTPOINT,pt1l,RTPOINT,nptl, 
                      RTPOINT,nptli,RTPOINT,pt1li,RTSTR,_T("c"),RTNONE); 
          ads_entlast(dellist);
          hat_draw(dellist,pt1l,nptl);
          ads_entdel(dellist);

          ads_command(RTSTR,_T("pline"),RTPOINT,pt1r,RTPOINT,nptr, 
                      RTPOINT,nptri,RTPOINT,pt1ri,RTSTR,_T("c"),RTNONE); 
          ads_entlast(dellist);
          hat_draw(dellist,pt1r,nptr);
          ads_entdel(dellist);

          ads_command(RTSTR,_T("pline"),RTPOINT,nptri,RTPOINT,pt4ri, 
                      RTPOINT,pt4r,RTPOINT,nptr,RTSTR,_T("c"),RTNONE); 
          ads_entlast(dellist);
          hat_draw(dellist,nptri,pt4ri);
          ads_entdel(dellist);

          ads_command(RTSTR,_T("pline"),RTPOINT,nptl,RTPOINT,pt4l, 
                      RTPOINT,pt4li,RTPOINT,nptli,RTSTR,_T("c"),RTNONE); 
          ads_entlast(dellist);
          hat_draw(dellist,nptl,pt4l);
          ads_entdel(dellist);
       }
       else{	 // single
          set_var_int(_T("OSMODE"),0); 

          ads_entlast(tent);							 
          ads_entdel(tent);

          ads_command(RTSTR,_T("pline"),RTPOINT,pt1l,RTPOINT,nptl, 
                      RTPOINT,nptr,RTPOINT,pt1r,RTSTR,_T("c"),RTNONE); 
          ads_entlast(dellist);
          hat_draw(dellist,pt1l,nptl);
          ads_entdel(dellist);

          ads_command(RTSTR,_T("pline"),RTPOINT,pt4r,RTPOINT,nptr, 
                      RTPOINT,nptl,RTPOINT,pt4l,RTSTR,_T("c"),RTNONE); 
          ads_entlast(dellist);
          hat_draw(dellist,pt4r,nptr);
          ads_entdel(dellist);
       }
	   
       totalen+=len;
       ads_rtos(len,2,-1,temp);
       //_MSGTable(923);
	   ads_printf(_T("\n벽체 길이 = %s"),temp); //"\n>> Wall length= %s mm"   
       ads_rtos(totalen,2,-1,temp);
       //_MSGTable(924);
	   ads_printf(_T("\n총 벽체 길이 = %s"), temp); //"\n>> Total wall length= %s mm"   

       Cpoint(pt1l, nptl);  Cpoint(pt1r, nptr);
       Cpoint(pt2l, pt4l);  Cpoint(pt2r, pt4r);
       Cpoint(pt1li,nptli); Cpoint(pt1ri,nptri);
       Cpoint(pt2li,pt4li); Cpoint(pt2ri,pt4ri);

       set_var_int(_T("OSMODE"),33);  
       //_MSGTable(532);
	   if((retcode=GetPoint(pt2, _T("다음점: "),pt))<0){  //"\n>> Next point [N.P] : "   
          if(retcode==RTCAN) break;
          return retcode;					    
       }
       if(retcode==RTNONE)  break;

       set_var_int(_T("OSMODE"),0); 

       ang1=ads_angle(pt2,pt);
       if(ang==ang1)
          return RTERROR;
	  
}
    return RTNORM;
}

/*------------------------------------------------------------------------*/
void hat_draw(ads_name ent,ads_point pt1,ads_point pt2)
{
   ads_real ang;

   if(Whd_HA==0){
      ang=ads_angle(pt1,pt2);
      ads_command(RTSTR,_T("HATCH"),RTSTR,_T("U"),RTREAL,RTD(ang)-90, 
                  RTREAL,Whd_HP,RTSTR,_T(""),RTENAME,ent,RTSTR,_T(""),RTNONE); 
   }
   else{
      ads_command(RTSTR,_T("HATCH"),RTSTR,_T("U"),RTREAL,Whd_HA,RTREAL,Whd_HP, 
                  RTSTR,_T(""),RTENAME,ent,RTSTR,_T(""),RTNONE); 
   }
   if(Whd_ST==1){
      ads_command(RTSTR,_T("HATCH"),RTSTR,_T("U"),RTREAL,45.0,RTREAL,Whd_HP, 
                  RTSTR,_T(""),RTENAME,ent,RTSTR,_T(""),RTNONE); 
   }
}

