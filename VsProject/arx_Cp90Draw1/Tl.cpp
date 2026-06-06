#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado
#include "dbents.h" // added by lado


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "swlock.h"                             

#include "tl.h"


ads_real _TLANG = 0;
extern void dimheadset(ads_hdlg HDLG,TCHAR *k_style);	// added by iknow.



void TL_Main()
{
	ads_printf(_T("\n>> Text Library Tool")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	TL();
}
/*-----------------------------------------------------------------*/
int TL(void)
{
    int dclid, status, result;
	cpads_init();
   TLLineHead = NULL;

	TCHAR str[_MAX_PATH]; 
	SearchDCLPath(_T("tlib.dcl"), str);  
	if (ads_load_dialog(str, &dclid) == RTNORM) 		// modify by iknow - 2003/01/07	
//	if (ads_load_dialog(SearchDCLPath("tlib.dcl"), &dclid) == RTNORM)
    {
        if (ads_new_dialog(_T("tlib"), dclid, (CLIENTFUNC)0, &hdlg) == RTNORM)   
        {
            if((result = TLMakeList()) == FALSE)
            {
                ads_unload_dialog(dclid); cpads_reco(); ads_retvoid(); return RTERROR;
            }
            TLInitSetting();
            TLActionTiles();
            ads_start_dialog(hdlg, &status);
            if (status == 1) 
				while(TLProcess());
        }
        ads_unload_dialog(dclid);
    }
    cpads_reco();
    ads_retvoid();
    return RTNORM;
}

/*-----------------------------------------------------------------*/


void TL_save_data()
{
    FILE *fp;
    TCHAR tmp[2048] = _T("\0");
    struct TLStruct *TMP = NULL;

    _stprintf(tmp, _T("%s\\TLIB.DAT"), acpxDataLocation(8));
    if ((fp = _tfopen(tmp, _T("wt"))) == NULL) 
	{
        ads_alert(_T("\n TLIB.DAT file save failed. \n\n"));
    }
    else
    {
		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
        TMP = TLLineHead;
        while (TMP != NULL)
        {
            fprintf(fp, "%s\n", TMP->DATA);
            TMP = TMP->next;
        }
        fclose(fp);
    }
}



/*-----------------------------------------------------------------*/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
int TLMakeList(void)
{
    FILE *fp;
	TCHAR OpenFile[2048] = {0};
    struct TLStruct *P = NULL, *OLD = NULL;

    _stprintf(OpenFile, _T("%s\\TLIB.dat"), acpxDataLocation(8));
    if ((fp = _tfopen(OpenFile, _T("rt"))) == NULL) 
    {
		ads_printf(_T("\n<*ERROR*> 'TLIB.DAT' 파일을 열 수 없습니다.")); 
        return FALSE;
    }
    TLLineHead = (struct TLStruct *) malloc(sizeof(struct TLStruct));
    if (TLLineHead == NULL) {
		fclose(fp);
		return FALSE;
	}

	char BUF[100] = {0};	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
    fgets(BUF, 50, fp);  
	if (feof(fp)) 
	{
		TLLineHead = NULL;
		return TRUE;
	}

    BUF[strlen(BUF) - 1] = '\0';  
    sprintf(TLLineHead->DATA, "%s", BUF);
    OLD = TLLineHead;
    while (TRUE)
    {
        fgets(BUF, 50, fp);  
		if (feof(fp)) 
		{
			OLD->next = NULL;
			break;
		}
        BUF[strlen(BUF) - 1] = '\0';  
        if(feof(fp)) break;
        P = (struct TLStruct *) malloc(sizeof(struct TLStruct));
        if (P == NULL) 
		{
			fclose(fp); 
			return FALSE; 
		}
        sprintf(P->DATA, "%s", BUF);  
        OLD->next = P;
        OLD = P;
    }
    OLD->next = NULL;
    fclose(fp);
    return TRUE;
}

/*-----------------------------------------------------------------*/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void TLInitSetting(void)
{
    int ButtonType;
    char Text[32]={0}, Justify[4]={0}, THeight[4]={0}, TStyle[11]={0};
    struct TLStruct *TMP = NULL;

    // List Box
	if (TLLineHead == NULL)	// modified by iknow
		return;
    TMP = TLLineHead;
    ads_start_list(hdlg, _T("fp_list"), LIST_NEW, 0);  

    while (TMP != NULL) 
	{
		if (stricmp(TMP->DATA, "") == 0) break;
		strncpy(Text, TMP->DATA, 31);  
		strncpy(Justify, TMP->DATA+31, 3);  
		strncpy(THeight, TMP->DATA+34, 3);  
	    strncpy(TStyle, TMP->DATA+37, 9);  
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, THeight, TStyle);     
		ads_add_list(CA2T(list_temp));

        //ads_add_list(TMP->DATA);
        TMP = TMP->next;
    }
    ads_end_list();

    TCHAR NO[3]={0};  
    _itot(TLListNo, NO, 10);  
    ads_set_tile(hdlg, _T("fp_list"), NO);  

    // Text
	strncpy(Text, TLLineHead->DATA, 31);
    ads_set_tile(hdlg, _T("name_1"), CA2T(Text));

    // Text Justify
    strncpy(Justify, TLLineHead->DATA+31, 3);  
    if (stricmp(str_trim(Justify), "L") == 0)  
        ButtonType = 1;
    else if (stricmp(str_trim(Justify), "C") == 0)  
        ButtonType = 2;
    else if (stricmp(str_trim(Justify), "M") == 0)  
        ButtonType = 3;
    else if (stricmp(str_trim(Justify), "R") == 0)  
        ButtonType = 4;
    TLRadioButton(ButtonType);

    // Text Height
	strncpy(THeight, TLLineHead->DATA+34, 3);
	str_trim(THeight);
    ads_set_tile(hdlg, _T("t_h"), CA2T(THeight));

    // Text Style 
    strncpy(TStyle, TLLineHead->DATA+37, 9);  
    TLTextStyle(CA2T(TStyle));
    _itot(TLStyleNo, NO, 10);  
    ads_set_tile(hdlg, _T("t_s"), NO);  

    // Text Box Height
    _itot(TLTextBoxHeight, NO, 10); 
    ads_set_tile(hdlg, _T("bt_h"), NO); 

    // Text Box Width
    _itot(TLTextBoxWidth, NO, 10);
    ads_set_tile(hdlg, _T("bt_w"), NO); 

    // Box Draw Check Box
    ads_set_tile(hdlg, _T("btd"), TLBoxDraw); 

    // Fixed Box Size Check Box
    ads_set_tile(hdlg, _T("fixb"), TLFixedBoxSize); 
}

/*-----------------------------------------------------------------*/
void TLRadioButton(int Type)
{
    switch(Type)
    {
        case 1 : ads_set_tile(hdlg, _T("left"), _T("1")); ads_set_tile(hdlg, _T("cen"), _T("0")); 
                 ads_set_tile(hdlg, _T("mid"), _T("0"));  ads_set_tile(hdlg, _T("right"), _T("0")); 
                 break;
        case 2 : ads_set_tile(hdlg, _T("left"), _T("0")); ads_set_tile(hdlg, _T("cen"), _T("1")); 
                 ads_set_tile(hdlg, _T("mid"), _T("0"));  ads_set_tile(hdlg, _T("right"), _T("0")); 
                 break;
        case 3 : ads_set_tile(hdlg, _T("left"), _T("0")); ads_set_tile(hdlg, _T("cen"), _T("0")); 
                 ads_set_tile(hdlg, _T("mid"), _T("1"));  ads_set_tile(hdlg, _T("right"), _T("0")); 
                 break;
        case 4 : ads_set_tile(hdlg, _T("left"), _T("0")); ads_set_tile(hdlg, _T("cen"), _T("0")); 
                 ads_set_tile(hdlg, _T("mid"), _T("0"));  ads_set_tile(hdlg, _T("right"), _T("1")); 
                 break;
    }
}

/*-----------------------------------------------------------------*/
void TLTextStyle(TCHAR *Style)  
{
    // int Idx = 0;
    int  i;
    TCHAR NO[3] = _T("\0");  
    // struct DIM_STYLE *TMP = NULL;

    dimheadset(hdlg, _T("t_s"));  
    for (i=0; i<DMA_TableLen; i++){
        if (_tcsicmp(ComStrTrim(STYArray[i].StyleName), ComStrTrim(Style)) == 0)  
            TLStyleNo = i;
        }

    // TMP = DIM_HEAD;
    // while (TMP != NULL)
    // {
    //     if (strcmpi(str_trim(TMP->_STYLE_LIST), str_trim(Style)) == 0)
    //     {
    //         itoa(Idx, NO, 10);
    //         TLStyleNo = Idx;
    //         break;
    //     }
    //     TMP = TMP->next;
    //     Idx++;
    // }
}

/*-----------------------------------------------------------------*/
void TLActionTiles(void)
{
    ads_action_tile(hdlg, _T("fp_list"),  (CLIENTFUNC)TL_fp_list); 
    ads_action_tile(hdlg, _T("name_1"),   (CLIENTFUNC)TL_name_1); 
    ads_action_tile(hdlg, _T("left"),     (CLIENTFUNC)TL_radio_button); 
    ads_action_tile(hdlg, _T("cen"),      (CLIENTFUNC)TL_radio_button); 
    ads_action_tile(hdlg, _T("mid"),      (CLIENTFUNC)TL_radio_button); 
    ads_action_tile(hdlg, _T("right"),    (CLIENTFUNC)TL_radio_button); 
    ads_action_tile(hdlg, _T("t_h"),      (CLIENTFUNC)TL_t_h); 
    ads_action_tile(hdlg, _T("t_s"),      (CLIENTFUNC)TL_t_s); 
    ads_action_tile(hdlg, _T("bt_h"),     (CLIENTFUNC)TL_bt_h); 
    ads_action_tile(hdlg, _T("bt_w"),     (CLIENTFUNC)TL_bt_w); 
    ads_action_tile(hdlg, _T("add_data"), (CLIENTFUNC)TL_add_data); 
    ads_action_tile(hdlg, _T("rem_data"), (CLIENTFUNC)TL_rem_data); 
    ads_action_tile(hdlg, _T("ins_data"), (CLIENTFUNC)TL_ins_data); 
    ads_action_tile(hdlg, _T("run_data"), (CLIENTFUNC)TL_run_data); 
    ads_action_tile(hdlg, _T("btd"),      (CLIENTFUNC)TL_btd); 
    ads_action_tile(hdlg, _T("fixb"),     (CLIENTFUNC)TL_fixb); 
	
	ads_action_tile(hdlg, _T("cancel"),     (CLIENTFUNC)TL_CANCEL); 
}

/*-----------------------------------------------------------------*/
void CALLB TL_CANCEL(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog, 0);
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB TL_fp_list(ads_callback_packet *cpkt)
{
    int i, ListIdx, ButtonType;
    char Text[32]={0}, Justify[4]={0}, THeight[4]={0}, TStyle[10]={0};
    struct TLStruct *TMP = NULL;

	if(TL_Flag != 0)
		TLListNo = TL_Flag-1;
    else
		TLListNo = ListIdx = _ttoi(cpkt->value);
	TL_Flag = 0;
    
	TCHAR NO[3]={0};
    if (ListIdx == 0)
    {
        // Text
        strncpy(Text, TLLineHead->DATA, 31);
        ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(Text));

        // Text Justify
        strncpy(Justify, TLLineHead->DATA+31, 3);
        switch(Justify[0])
        {
            case 'L' : ButtonType = 1; break;
            case 'C' : ButtonType = 2; break;
            case 'M' : ButtonType = 3; break;
            case 'R' : ButtonType = 4; break;
        }
        TLRadioButton(ButtonType);

        // Text Height
		strncpy(THeight, TLLineHead->DATA+34, 3);
        ads_set_tile(hdlg, _T("t_h"), CA2T(str_trim(THeight)));

        // Text Style
        strncpy(TStyle, TLLineHead->DATA+37, 9);
        TLTextStyle(CA2T(TStyle));
        _itot(TLStyleNo, NO, 10);
        ads_set_tile(hdlg, _T("t_s"), NO);

        // Text Box Height
        _itot(TLTextBoxHeight, NO, 10);
        ads_set_tile(hdlg, _T("bt_h"), NO);

        // Text Box Width
        _itot(TLTextBoxWidth, NO, 10);
        ads_set_tile(hdlg, _T("bt_w"), NO);

        // Box Draw Check
        ads_set_tile(hdlg, _T("btd"), TLBoxDraw);

        // Fixed Box Size Check
        ads_set_tile(hdlg, _T("fixb"), TLFixedBoxSize);
    }
    else
    {
		TMP = TLLineHead;
        for(i = 0;i < TLListNo;i++)	TMP = TMP->next;

        if(TMP == NULL)
		{
			ads_set_tile(cpkt->dialog, _T("mid"), _T("1"));
			ads_set_tile(cpkt->dialog, _T("t_s"), _T("2"));
		    ads_set_tile(cpkt->dialog, _T("t_h"), _T("3"));
			return;
		}

        // Text
        strncpy(Text, TMP->DATA, 31);
        ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(Text));

        // Text Justify
        strncpy(Justify, TMP->DATA+31, 3);
        switch(Justify[0])
        {
           case 'L' : ButtonType = 1; break;
           case 'C' : ButtonType = 2; break;
           case 'M' : ButtonType = 3; break;
           case 'R' : ButtonType = 4; break;
        }
        TLRadioButton(ButtonType);

        // Text Height

		strncpy(THeight, TMP->DATA+34, 3);		
        ads_set_tile(cpkt->dialog, _T("t_h"), CA2T(str_trim(THeight)));

        // Text Style
        strncpy(TStyle, TMP->DATA+37, 9);
        TLTextStyle(CA2T(TStyle));
        _itot(TLStyleNo, NO, 10);
        ads_set_tile(cpkt->dialog, _T("t_s"), NO);

        // Text Box Height
        _itot(TLTextBoxHeight, NO, 10);
        ads_set_tile(cpkt->dialog, _T("bt_h"), NO);

        // Text Box Width
        _itot(TLTextBoxWidth, NO, 10);
        ads_set_tile(cpkt->dialog, _T("bt_w"), NO); 
 
        // Box Draw Check
        ads_set_tile(cpkt->dialog, _T("btd"), TLBoxDraw); 

        // Fixed Box Size Check
        ads_set_tile(cpkt->dialog, _T("fixb"), TLFixedBoxSize); 
    }
}

/*-----------------------------------------------------------------*/
void CALLB TL_name_1(ads_callback_packet *cpkt)
{
    TLListRestruct(cpkt->dialog, cpkt->value, 1);
}

/*-----------------------------------------------------------------*/
void CALLB TL_radio_button(ads_callback_packet *cpkt)
{
    TCHAR newtile[TILE_STR_LIMIT], Justify[2] = _T("\0");  
    int ButtonType;

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT);  
    if (_tcsicmp(newtile, _T("left")) == 0)  
    {
        ButtonType = 1; _tcscpy(Justify, _T("L")); 
    }
    else if (_tcsicmp(newtile, _T("cen")) == 0) 
    {
        ButtonType = 2; _tcscpy(Justify, _T("C")); 
    }
    else if (_tcsicmp(newtile, _T("mid")) == 0) 
    {
        ButtonType = 3; _tcscpy(Justify, _T("M")); 
    }
    else if (_tcsicmp(newtile, _T("right")) == 0) 
    {
        ButtonType = 4; _tcscpy(Justify, _T("R")); 
    }
    TLRadioButton(ButtonType);
    TLListRestruct(cpkt->dialog, Justify, 2);
}

/*-----------------------------------------------------------------*/
void CALLB TL_t_h(ads_callback_packet *cpkt)
{
    TLListRestruct(cpkt->dialog, cpkt->value, 3);
}

/*-----------------------------------------------------------------*/
void CALLB TL_t_s(ads_callback_packet *cpkt)
{
    int No = _ttoi(cpkt->value); 
    TLListRestruct(cpkt->dialog, ComStrTrim(STYArray[No].StyleName), 4);
}

/*-----------------------------------------------------------------*/
void CALLB TL_bt_h(ads_callback_packet *cpkt)
{
    int OldTextBoxHeight;
    TCHAR NO[3] = _T("\0");  

    OldTextBoxHeight = TLTextBoxHeight;
    TLTextBoxHeight = _ttoi(cpkt->value);  
    if (TLTextBoxHeight <= 0)
    {
       TLTextBoxHeight = OldTextBoxHeight;
       _itot(TLTextBoxHeight, NO, 10);  
       ads_set_tile(cpkt->dialog, _T("bt_h"), NO);  
       ads_mode_tile(cpkt->dialog, _T("bt_h"), MODE_SETFOCUS);  
    }
    else
    {
        _itot(TLTextBoxHeight, NO, 10); 
        ads_set_tile(cpkt->dialog, _T("bt_h"), NO); 
    }
}

/*-----------------------------------------------------------------*/
void CALLB TL_bt_w(ads_callback_packet *cpkt)
{
    int OldTextBoxWidth;
    TCHAR NO[3] = _T("\0"); 

    OldTextBoxWidth = TLTextBoxWidth;
    TLTextBoxWidth = _ttoi(cpkt->value);
    if (TLTextBoxWidth <= 0)
    {
       TLTextBoxWidth = OldTextBoxWidth;
       _itot(TLTextBoxWidth, NO, 10); 
       ads_set_tile(cpkt->dialog, _T("bt_w"), NO); 
       ads_mode_tile(cpkt->dialog, _T("bt_w"), MODE_SETFOCUS); 
    }
    else
    {
        _itot(TLTextBoxWidth, NO, 10); 
        ads_set_tile(cpkt->dialog, _T("bt_w"), NO); 
    }
}

/*-----------------------------------------------------------------*/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB TL_add_data(ads_callback_packet *cpkt)
{
	char Text[32] = {0}, Justify[4] = "M\0", Height[4] = "4\0", Style[10] = "HGTXT\0";  
    struct TLStruct *TMP = NULL;

    TLListNo = 0;
	if(TLLineHead == NULL) 
	{
	    TLLineHead = (struct TLStruct *) malloc(sizeof(struct TLStruct));
		TLLineHead->next = NULL;
		TLListNo--;
	}

    TMP = TLLineHead;
    while (TMP != NULL)
    {
        if (TMP->next == NULL) break;
        else
        {
            TMP = TMP->next; TLListNo++;
        }
    }
    TLAdd = (struct TLStruct *) malloc(sizeof(struct TLStruct));
	if(TLListNo == -1) 
	{
		TLLineHead = TMP = TLAdd;
	}
	else
	{
		TMP->next = TLAdd;
	}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
    TMP->next = TLAdd;
    sprintf(TLAdd->DATA, "%-31s%-3s%-3s%-9s\0", Text, Justify, Height, Style); 
    TLAdd->next = NULL;
    TLListNo++;

    ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(Text)); 
    ads_set_tile(cpkt->dialog, _T("t_h"), CA2T(Height)); 
    TMP = TLLineHead;
    ads_start_list(cpkt->dialog, _T("fp_list"), LIST_NEW, 0); 
    while (TMP != NULL)
    {
   		strncpy(Text, TMP->DATA, 31); 
		strncpy(Justify, TMP->DATA+31, 3); 
		strncpy(Height, TMP->DATA+34, 3); 
	    strncpy(Style, TMP->DATA+37, 9); 
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, Height, Style);    
		ads_add_list(CA2T(list_temp));

        TMP = TMP->next;
    }
    ads_end_list();

	TCHAR NO[4] = {0}, SNO[3] = _T("1\0"); 
    _itot(TLListNo, NO, 10);

    ads_set_tile(cpkt->dialog, _T("fp_list"), NO); 
    ads_set_tile(cpkt->dialog, _T("left"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("cen"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("mid"), _T("1")); 
    ads_set_tile(cpkt->dialog, _T("right"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("t_s"), SNO); 
}

/*-----------------------------------------------------------------*/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB TL_rem_data(ads_callback_packet *cpkt)
{
    int i;
    char Text[32]={0}, Justify[4]={0}, THeight[4]={0}, TStyle[10]={0}; 
    struct TLStruct *TMP = NULL, *Prev = NULL;

    TCHAR CurrPos[3]={0};
    _itot(TLListNo, CurrPos, 10); 
    TMP = TLLineHead;
    while (TMP != NULL)
    {
        if (TLListNo == 0)
        {
            TLLineHead = TMP->next;
            break;
        }
        else
        {
            for(i = 0;i < TLListNo;i++)
            {
                if (i == (TLListNo - 1)) Prev = TMP;
                TMP = TMP->next;
            }
            Prev->next = TMP->next;
            break;
        }
    }

    TMP = TLLineHead;
    ads_start_list(cpkt->dialog, _T("fp_list"), LIST_NEW, 0); 
    while (TMP != NULL)
    {
   		strncpy(Text, TMP->DATA, 31); 
		strncpy(Justify, TMP->DATA+31, 3); 
		strncpy(THeight, TMP->DATA+34, 3); 
	    strncpy(TStyle, TMP->DATA+37, 9); 
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, THeight, TStyle);    
		ads_add_list(CA2T(list_temp));

        TMP = TMP->next;
    }
    ads_end_list();

     if (TLListNo != 0) {
        TLListNo--;
        _itot(TLListNo, CurrPos, 10); 
    }

   ads_set_tile(cpkt->dialog, _T("fp_list"), CurrPos); 

	// data setting
	TL_Flag = TLListNo+1;
	if(TL_Flag >= 0)
		TL_fp_list(cpkt);
}

/*-----------------------------------------------------------------*/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB TL_ins_data(ads_callback_packet *cpkt)
{
    int i = 0;
	char Text[32] = {0}, Justify[4] = "M\0", Height[4] = "4\0", Style[20] = "HGTXT    \0";
    struct TLStruct *TMP = NULL, *TLIns = NULL;


	TCHAR OldPos[4] = {0}, SNO[3] = _T("1\0");  
    _itot(TLListNo+1, OldPos, 10);  

    TLIns = (struct TLStruct *) malloc(sizeof(struct TLStruct));
    sprintf(TLIns->DATA, "%-31s%-3s%-3s%-9s\0", Text, Justify, Height, Style);  
    TMP = TLLineHead;


    while (TMP != NULL)
    {
        if (i++ == TLListNo)
        {
            TLIns->next = TMP->next;
            TMP->next = TLIns;
        }
        TMP = TMP->next;
    }

    ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(Text)); 
    ads_set_tile(cpkt->dialog, _T("t_h"), CA2T(Height)); 

    TMP = TLLineHead;
    ads_start_list(cpkt->dialog, _T("fp_list"), LIST_NEW, 0); 
    while (TMP != NULL)
    {
   		strncpy(Text, TMP->DATA, 31); 
		strncpy(Justify, TMP->DATA+31, 3); 
		strncpy(Height, TMP->DATA+34, 3); 
	    strncpy(Style, TMP->DATA+37, 9); 
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, Height, Style);    
		ads_add_list(CA2T(list_temp));

        TMP = TMP->next;
    }
    ads_end_list();

    TLListNo++;
    ads_set_tile(cpkt->dialog, _T("fp_list"), OldPos); 
    ads_set_tile(cpkt->dialog, _T("left"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("cen"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("mid"), _T("1")); 
    ads_set_tile(cpkt->dialog, _T("right"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("t_s"), SNO); 
}

/*-----------------------------------------------------------------*/
void CALLB TL_run_data(ads_callback_packet *cpkt)
{
    FILE *fp;
	TCHAR tmp[2048] = {0};
    struct TLStruct *TMP = NULL;

    _stprintf(tmp, _T("%s\\TLIB.DAT"), acpxDataLocation(8));
    if ((fp = _tfopen(tmp, _T("wt"))) == NULL) 
	{
        ads_alert(_T("\n TLIB.DAT file save failed. \n\n"));
    }
    else
    {
		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
        TMP = TLLineHead;
        while (TMP != NULL)
        {
            fprintf(fp, "%s\n", TMP->DATA);
            TMP = TMP->next;
        }
        fclose(fp);
        ads_done_dialog(cpkt->dialog, 1);
    }
}

/*-----------------------------------------------------------------*/
void CALLB TL_btd(ads_callback_packet *cpkt)
{
    _stprintf(TLBoxDraw, _T("%s"), cpkt->value);  
    ads_set_tile(cpkt->dialog, _T("btd"), TLBoxDraw);  
}

/*-----------------------------------------------------------------*/
void CALLB TL_fixb(ads_callback_packet *cpkt)
{
    _stprintf(TLFixedBoxSize, _T("%s"), cpkt->value);  
    ads_set_tile(cpkt->dialog, _T("fixb"), TLFixedBoxSize);  
}

/*-----------------------------------------------------------------*/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void TLListRestruct(ads_hdlg dlg, TCHAR *Contents, int Index)
{
	TL_save_data();

    int i;
    char Line[50]={0}, NewLine[50]={0};  
    char Text[32]={0}, Justify[4]={0}, Height[4]={0}, Style[10]={0};  
    struct TLStruct *TMP = NULL;

    TMP = TLLineHead;

	if (TMP->DATA == NULL)		return;

    if (TLListNo == 0)
    {
        sprintf(Line, "%s", TMP->DATA);  
    }
    else
    {
        for(i = 0;i < TLListNo;i++) TMP = TMP->next;
        sprintf(Line, "%s", TMP->DATA);  
    }
    strncpy(Text, Line, 31);    
	strncpy(Justify, Line+31, 3);  
    strncpy(Height, Line+34, 3);
	strncpy(Style, Line+37, 9);  
	strcpy(TMP->DATA, "");

	//-- by iknow... 2006.6.19 --// unicode 지원 수정..
	char szContents[_MAX_PATH]={0};	
	strcpy(szContents, CT2A(Contents));

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
    switch(Index)
    {
        // Text Modify
        case 1 : sprintf(NewLine, "%s\t%s\t%s\t%s", szContents, Justify, Height, Style);  
                 sprintf(TMP->DATA, "%-31s%-3s%-3s%-9s",  szContents, Justify, Height, Style);  
                 ads_start_list(dlg, _T("fp_list"), LIST_CHANGE, (short)TLListNo);  
                 ads_add_list(CA2T(NewLine));
                 ads_end_list();
                 break;
        case 2 : sprintf(NewLine, "%s\t%s\t%s\t%s", Text, szContents, Height, Style); 
                 sprintf(TMP->DATA, "%-31s%-3s%-3s%-9s", Text, Contents, Height, Style); 
				 ads_start_list(dlg, _T("fp_list"), LIST_CHANGE,(short) TLListNo); 
                 ads_add_list(CA2T(NewLine));
                 ads_end_list();
                 break;
        case 3 : sprintf(NewLine, "%s\t%s\t%s\t%s", Text, Justify, szContents, Style); 
                 sprintf(TMP->DATA, "%-31s%-3s%-3s%-9s", Text, Justify, szContents, Style); 
                 ads_start_list(dlg, _T("fp_list"), LIST_CHANGE,(short)TLListNo); 
                 ads_add_list(CA2T(NewLine));
                 ads_end_list();
                 break;
        case 4 : sprintf(NewLine, "%s\t%s\t%s\t%s", Text, Justify, Height, szContents); 
                 sprintf(TMP->DATA, "%-31s%-3s%-3s%-9s", Text, Justify, Height, szContents);
                 ads_start_list(dlg, _T("fp_list"), LIST_CHANGE, (short)TLListNo); 
                 ads_add_list(CA2T(NewLine));
                 ads_end_list();
                 break;
    }
}

/*-----------------------------------------------------------------*/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
int TLProcess(void)
{
    int i;
    char Text[32]={0}, Justify[4]={0}, Height[4]={0}, Style[10]={0}; 

    struct TLStruct *TMP = NULL;
	ads_real f_rst;
	int status;

    if (TLListNo == 0)
    {
        if(TLLineHead == NULL)
			return 0;
        
        strncpy(Text, TLLineHead->DATA, 31);     
		strncpy(Justify, TLLineHead->DATA+31, 3); 
        strncpy(Height, TLLineHead->DATA+34, 3); 
		strncpy(Style, TLLineHead->DATA+37, 10); 

		if(stricmp(Text, "") == 0)		return 0;
    }
    else
    {
        TMP = TLLineHead;
        for(i = 0;i < TLListNo;i++) TMP = TMP->next;
        strncpy(Text, TMP->DATA, 31);     
		strncpy(Justify, TMP->DATA+31, 3);  
        strncpy(Height, TMP->DATA+34, 3); 
		strncpy(Style, TMP->DATA+37, 9);  
    }
    for(i = 0;(size_t)i < strlen(Style);i++)  
        if (isspace(Style[i])) Style[i] = '\0';  
	
    {
        ads_point pinp;
		ads_real tang;
		if (GetPoint(NULL,_T("\n기준점: "),pinp)!=RTNORM)  
           return 0;
		ads_printf(_T("\n각도<%.2lf>: "), RTD(_TLANG));  
		if ((status = GetAngle(pinp, NULL, &tang))==RTCAN)
			return 0;
		if (status == RTNORM)
			_TLANG = tang;
		else
			tang = _TLANG;

		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
		TCHAR str_rst[30]={0};
		f_rst = atof(Height) * cu_ltscl.resval.rreal;
		_stprintf(str_rst, _T("%f"), f_rst);		//-- by iknow... 2006.6.12 --// gcvt -> _stprintf

		//-- by iknow... 2006.6.19 --// CA2T 매크로에서 문제, 한단계 더 거침.
		TCHAR szStyle[_MAX_PATH]={0}, szJustify[_MAX_PATH]={0}, szText[_MAX_PATH]={0};
		_tcscpy(szStyle, CA2T(Style));
		_tcscpy(szJustify, CA2T(Justify));
		ComStrTrim(szJustify);
		_tcscpy(szText, CA2T(Text));
		ComStrTrim(szText);

		if (stricmp(str_trim(Justify), "L") == 0) 
		{  
			if(ads_command(RTSTR, _T("text"), RTSTR, _T("s"), RTSTR, szStyle,  
				        RTPOINT, pinp, RTSTR, str_rst,
					    RTREAL, RTD(tang), RTSTR, szText, RTNONE) != RTNORM)
			return 0;
		}
		   else 
		{
		    if(ads_command(RTSTR, _T("text"), RTSTR, _T("s"), RTSTR, szStyle,  
			            RTSTR, szJustify, RTPOINT, pinp,
				        RTSTR, str_rst, RTREAL, RTD(tang),
					    RTSTR, szText, RTNONE) != RTNORM)
			return 0;
		}
    }
	
	ads_name last_txt;
	if (_tcsicmp(TLBoxDraw, _T("1")) == 0) 
	{  
		ads_entlast(last_txt);
		_TlTextBoxDraw(last_txt);
	}
	return 1;
}

/*-----------------------------------------------------------------*/
/*void TLTextBoxDraw(float TmpHeight)
{
    ads_real point_dist, btw1, bth1, bthd, btwd, tmp_hight, tmp_dist;
    ads_real btw, bth;
    ads_name last_sel;
    char rtos_btw1[100], rtos_bth1[100];
    char tmp_0[30]="\0", tmp_90[30]="\0", tmp_180[30]="\0";
    struct resbuf  *get_entget=NULL, *tmp_entget=NULL, *TMP=NULL,
                   *start_point=NULL, *end_point=NULL, *txt_ang=NULL;
    ads_point pt1, pt2;

    ads_entlast(last_sel);
    get_entget = ads_entget(last_sel);
    tmp_entget = ads_entget(last_sel);
    TMP = assoc(get_entget, 72);
    TMP->resval.rint = 2;
    ads_entmod(get_entget);
    get_entget = ads_entget(last_sel);

    start_point = assoc(get_entget, 10);
    end_point   = assoc(get_entget, 11);
    Cpoint(pt1, start_point->resval.rpoint);
    Cpoint(pt2, end_point->resval.rpoint);

    point_dist = ads_distance(pt1, pt2);
    ads_entmod(tmp_entget);

    start_point = assoc(tmp_entget, 10);
    Cpoint(pt1, start_point->resval.rpoint);
    txt_ang = assoc(tmp_entget, 50);
    ads_polar(pt1, (txt_ang->resval.rreal + PI), 1.0, pt1);
    ads_polar(pt1, (txt_ang->resval.rreal + (PI / 2)) + PI, 1.0, pt1);
    ads_polar(pt1, txt_ang->resval.rreal, point_dist+ (2 * 1.0), pt2);
    //btw = atof(txt_box_wid);
    //bth = atof(txt_box_hight);
    //tmp_hight = atof(txt_hight);
    btw = (float) TLTextBoxWidth;
    bth = (float) TLTextBoxHeight;
    tmp_hight = TmpHeight;
    tmp_dist = ads_distance(pt1, pt2);

    if (strcmpi(TLFixedBoxSize, "1") == 0)
        btw1 = cu_ltscl.resval.rreal * btw;
    else
        btw1 = cu_ltscl.resval.rreal * 2 + tmp_dist;
    bth1 = cu_ltscl.resval.rreal * bth;
    bthd = (bth1 - (cu_ltscl.resval.rreal * tmp_hight)) / 2;
    btwd = (btw1 - tmp_dist) / 2;
    pt1[X] = pt1[X] - btwd;
    pt1[Y] = pt2[Y] - bthd;

    ads_rtos(btw1, 2, 0, rtos_btw1);
    ads_rtos(bth1, 2, 0, rtos_bth1);
    _stprintf(tmp_0, _T("@%s<0"), rtos_btw1);  
    _stprintf(tmp_90, _T("@%s<90"), rtos_bth1);  
    _stprintf(tmp_180, _T("@%s<180"), rtos_btw1);  
    ads_command(RTSTR, _T("pline"), RTPOINT, pt1 , RTSTR, tmp_0,  
                RTSTR, tmp_90, RTSTR, tmp_180, RTSTR, _T("c"), RTNONE);  

    ads_relrb(get_entget); ads_relrb(tmp_entget);
}*/

void _TlTextBoxDraw(ads_name& ename)
{
	AcDbText *pText=NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;

	set_var_int(_T("PLINEWID"), 0); 
	if (acdbGetObjectId(objId, ename) != Acad::eOk) {
		ads_printf(_T("\n<*ERROR*> : ObjectID를 획득하지 못했습니다.")); 
		return;
	}
	if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
		ads_printf(_T("\n<*ERROR*> : Entity를 획득하지 못했습니다.")); 
		return;
	}
	if (!pEnt->isKindOf(AcDbText::desc())) return;

	pText = (AcDbText *)AcDbEntity::cast(pEnt);
	if (pText == NULL) {
		pEnt->close();
		ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
		return;
	}
	pEnt->close();

	//Box Draw
	struct resbuf *rb, *ls;
	ads_point p, pt1, pt2, pt3, pt4;
	rb = ads_entget(ename);
	
	ads_textbox(rb, pt1, pt2);
	double height, width, ang1, ang2, ang3, ang4;
	height = pt2[Y];
	width = pt2[X];
	ls = assoc(rb, 10);
	ads_point_set(ls->resval.rpoint, p);
	ls = assoc(rb, 50);
	ang1 = ls->resval.rreal;
	ang2 = ang1 + PI / 2;
	ang3 = ang1 - PI / 2;
	ang4 = ang1 + PI;
	ads_relrb(rb);

	ads_real btw, bth, bthd, btwd;
	btw = (float) TLTextBoxWidth;
    bth = (float) TLTextBoxHeight;
    
    if (_tcsicmp(TLFixedBoxSize, _T("1")) == 0) 
        btw = cu_ltscl.resval.rreal * btw;
    else
        btw = cu_ltscl.resval.rreal * 2 + width;
    bth = cu_ltscl.resval.rreal * bth;
    bthd = (bth - height) / 2;
	if (bthd < 0) bthd = -bthd;
    btwd = (btw - width) / 2;
	if (btwd < 0) btwd = -btwd;

	ads_polar(p, ang3, bthd, pt2);
	ads_polar(pt2, ang4, btwd, pt1);
	width = width + btwd * 2;
	height = height + bthd * 2;
	ads_polar(pt1, ang1, width, pt2);
	ads_polar(pt1, ang2, height, pt4);
	ads_polar(pt2, ang2, height, pt3);
	ads_command(RTSTR, _T("pline"), RTPOINT, pt1, RTPOINT, pt2,  
		RTPOINT, pt3, RTPOINT, pt4, RTSTR, _T("c"), 0); 
}