#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h" // blocked by lado
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" //added by lado
//#include "CpMacro.h"
//#include "common.h"
//#include "swlock.h"

#include "ltl.h"


//-- by iknow... 2006.6.16 --// unicode 지원 및 하위 호환을 위해 아스키로 유지..
char list_temp[100]={0};


////////////////////

void LTL_Main()
{
	LTL();
}

int LTL(void)
{


	cpads_init();
    LTL_ACT = 1;
    LTLMain();
    
	cpads_reco();
    ads_retvoid();
    return RTNORM;
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void LTL_save_data()
{
	struct LTLStruct *TMP=NULL;

	FILE *fp = NULL;
    TCHAR tmp[2048]=_T("\0");
    _stprintf(tmp, _T("%s\\LTLIB.DAT"), acpxDataLocation(8));
    if ((fp = _tfopen(tmp, _T("wt"))) == NULL)
	{
        ads_alert(_T("\n'LTLIB.DAT' 파일을 열 수 없습니다."));
    }
    else 
	{
        TMP = LTLLineHead;
        while (TMP != NULL) 
		{
            fprintf(fp, "%s\n", TMP->DATA);		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
            TMP = TMP->next;
        }
        fclose(fp);
    }
}

void LTLMain(void)
{
    int dclid, status, result;

    LTLLineHead = NULL;

	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("LTLIB.DCL"), str);  
	if (ads_load_dialog(str, &dclid) == RTNORM) { 		// modify by iknow - 2003/01/07	
//	if (ads_load_dialog(SearchDCLPath("LTLIB.DCL"), &dclid) == RTNORM) {
        if (ads_new_dialog(_T("ltlib"), dclid, (CLIENTFUNC)0, &hdlg) == RTNORM) {  
            if ((result = LTLMakeList()) == FALSE) 
			{
                ads_unload_dialog(dclid); 
				cpads_reco(); 
				ads_retvoid(); 
				return;
            }
            LTLInitSetting();
            LTLActionTiles();
            ads_start_dialog(hdlg, &status);
            if (status == 1) LTLProcess();
        }
        ads_unload_dialog(dclid);
    }
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
int LTLMakeList(void)
{
    FILE *fp;
    TCHAR OpenFile[2048]=_T("\0");
    struct LTLStruct *P=NULL, *OLD=NULL;

    _stprintf(OpenFile, _T("%s\\LTLIB.dat"), acpxDataLocation(8)); //modified by iknow 
    if ((fp = _tfopen(OpenFile, _T("rt"))) == NULL) { 
		ads_printf(_T("\n<*ERROR*> 'LTLIB.DAT' 파일을 열 수 없습니다.")); 
        return FALSE;
    }	
    LTLLineHead = (struct LTLStruct *) malloc(sizeof(struct LTLStruct));
    if (LTLLineHead == NULL) 
	{
        fclose(fp);
		return FALSE;
    }

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	char BUF[100]={0};
    fgets(BUF, 80, fp);
	if (feof(fp)) 
	{
		LTLLineHead = NULL;
		return TRUE;
	}	
	if (stricmp(BUF, "") != 0) 
	{
		BUF[strlen(BUF) - 1] = '\0';
		sprintf(LTLLineHead->DATA, "%s", BUF);
	}

    OLD = LTLLineHead;	
	int i = 0;
    while (TRUE) 
	{
        fgets(BUF, 80, fp);
        if (feof(fp)) 
		{
			OLD->next = NULL;
			break;
		}
		if (stricmp(BUF, "") == 0) continue;
		BUF[strlen(BUF) - 1] = '\0';

        P = (struct LTLStruct *) malloc(sizeof(struct LTLStruct));
        if (P == NULL) 
		{
            fclose(fp); 
			return FALSE;
        }
        sprintf(P->DATA, "%s", BUF);
        OLD->next = P;
        OLD = P;
		i++;
    }
    if (i>0)
		OLD->next = NULL;
    fclose(fp);
    return TRUE;
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void LTLInitSetting(void)
{
    int ButtonType, i=0;
	char Text[52]={0}, Justify[4]={0}, THeight[4]={0}, TStyle[10]={0};
    struct LTLStruct *TMP=NULL, *CurData;

    // List Box
	if (LTLLineHead == NULL)
		return;
    TMP = LTLLineHead;
    ads_start_list(hdlg, _T("fp_list"), LIST_NEW, 0);  
    while (TMP != NULL) 
	{
		if (stricmp(TMP->DATA, "")==0)
		{  
			TMP = TMP->next;
			continue;
		}
		strncpy(Text, TMP->DATA, 51);  
		strncpy(Justify, TMP->DATA+51, 3);  
		strncpy(THeight, TMP->DATA+54, 3);  
	    strncpy(TStyle, TMP->DATA+57, 9);  
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, THeight, TStyle);
		ads_add_list(CA2T(list_temp));
        TMP = TMP->next; // TMP->next 가 NULL 인곳은?
    }
    ads_end_list();

	TCHAR NO[3]={0};
    _itot(LTLListNo, NO, 10);  
    ads_set_tile(hdlg, _T("fp_list"), NO);  

    // Current Line
    TMP = LTLLineHead;
    while (TMP != NULL) 
	{
        if (i++ == LTLListNo) 
		{
            CurData = TMP;
            break;
        }
        TMP = TMP->next;
    }

    if (CurData != NULL)
	{
		strncpy(Text, CurData->DATA, 51);
		ads_set_tile(hdlg, _T("name_1"), CA2T(Text));
	}
    // Text Justify
    if (CurData != NULL) 
		strncpy(Justify, CurData->DATA+51, 3);  
    if (stricmp(str_trim(Justify), "L") == 0)  
        ButtonType = 1;
    else if (stricmp(str_trim(Justify), "C") == 0)  
        ButtonType = 2;
    else if (stricmp(str_trim(Justify), "M") == 0)  
        ButtonType = 3;
    else if (stricmp(str_trim(Justify), "R") == 0)  
        ButtonType = 4;
    LTLRadioButton(ButtonType);

    // Text Height
    if (CurData != NULL) 
	{
		strncpy(THeight, CurData->DATA+54, 3);
		ads_set_tile(hdlg, _T("t_h"), CA2T(str_trim(THeight)));  
	}

    // Text Style
    if (CurData != NULL) 
		strncpy(TStyle, CurData->DATA+57, 9);  

    LTLTextStyle(CA2T(TStyle));
    _itot(LTLStyleNo, NO, 10);  
    ads_set_tile(hdlg, _T("t_s"), NO);  
}

void LTLRadioButton(int Type)
{
    switch(Type) {
        case 1 :
             ads_set_tile(hdlg, _T("left"), _T("1")); ads_set_tile(hdlg, _T("cen"), _T("0"));  
             ads_set_tile(hdlg, _T("mid"), _T("0")); ads_set_tile(hdlg, _T("right"), _T("0"));  
             break;
        case 2 :
             ads_set_tile(hdlg, _T("left"), _T("0")); ads_set_tile(hdlg, _T("cen"), _T("1"));  
             ads_set_tile(hdlg, _T("mid"), _T("0")); ads_set_tile(hdlg, _T("right"), _T("0"));  
             break;
        case 3 :
             ads_set_tile(hdlg, _T("left"), _T("0")); ads_set_tile(hdlg, _T("cen"), _T("0"));  
             ads_set_tile(hdlg, _T("mid"), _T("1")); ads_set_tile(hdlg, _T("right"), _T("0"));  
             break;
        case 4 :
             ads_set_tile(hdlg, _T("left"), _T("0")); ads_set_tile(hdlg, _T("cen"), _T("0"));  
             ads_set_tile(hdlg, _T("mid"), _T("0")); ads_set_tile(hdlg, _T("right"), _T("1"));  
             break;
    }
}

void LTLActionTiles(void)
{
    ads_action_tile(hdlg, _T("fp_list"), (CLIENTFUNC)LTL_fp_list); 
    ads_action_tile(hdlg, _T("add_data"), (CLIENTFUNC)LTL_add_data); 
    ads_action_tile(hdlg, _T("rem_data"), (CLIENTFUNC)LTL_rem_data); 
    ads_action_tile(hdlg, _T("run_data"), (CLIENTFUNC)LTL_run_data); 
    ads_action_tile(hdlg, _T("ins_data"), (CLIENTFUNC)LTL_ins_data); 
    ads_action_tile(hdlg, _T("name_1"), (CLIENTFUNC)LTL_name_1); 
    ads_action_tile(hdlg, _T("left"), (CLIENTFUNC)LTL_radio_button); 
    ads_action_tile(hdlg, _T("cen"), (CLIENTFUNC)LTL_radio_button); 
    ads_action_tile(hdlg, _T("mid"), (CLIENTFUNC)LTL_radio_button); 
    ads_action_tile(hdlg, _T("right"), (CLIENTFUNC)LTL_radio_button); 
    ads_action_tile(hdlg, _T("t_h"), (CLIENTFUNC)LTL_t_h); 
    ads_action_tile(hdlg, _T("t_s"), (CLIENTFUNC)LTL_t_s); 

	ads_action_tile(hdlg, _T("cancel"), (CLIENTFUNC)LTL_CANCEL); 
}
void CALLB LTL_CANCEL(ads_callback_packet *cpkt)
{
	ads_done_dialog(cpkt->dialog, 0);
}

void LTLTextStyle(TCHAR *Style)
{
    dimheadset(hdlg, _T("t_s"));

	DMA_TableLen = 300;
	TCHAR* ptszStyle = ComStrTrim(Style);

    for (int i=0; i<DMA_TableLen; i++)
	{
		if (_tcsicmp(ComStrTrim(STYArray[i].StyleName), ptszStyle/*ComStrTrim(Style)*/) == 0)
		{
			LTLStyleNo = i;
			break;
		}
	}
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB LTL_fp_list(ads_callback_packet *cpkt)

{
    int i, ListIdx, ButtonType;
	char Text[52]={0}, Justify[4]={0}, THeight[4]={0}, TStyle[10]={0};
    struct LTLStruct *TMP=NULL;

	if(LTL_Flag != 0)
		LTLListNo = LTL_Flag-1;
    else
		LTLListNo = ListIdx = _ttoi(cpkt->value);
	LTL_Flag = 0;

	if (LTLLineHead == NULL) return;
	if (stricmp(LTLLineHead->DATA, "") ==0) return;

	TCHAR NO[3]={0};
    if (ListIdx == 0) 
	{
        // Text
        strncpy(Text, LTLLineHead->DATA, 51);  
        ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(Text));  

        // Text Justify
        strncpy(Justify, LTLLineHead->DATA+51, 3);  
        switch(Justify[0]) {
            case 'L' : ButtonType = 1; break; 
            case 'C' : ButtonType = 2; break; 
            case 'M' : ButtonType = 3; break; 
            case 'R' : ButtonType = 4; break; 
        }
        LTLRadioButton(ButtonType);

        // Text Height
		strncpy(THeight, LTLLineHead->DATA+54, 3);
        ads_set_tile(cpkt->dialog, _T("t_h"),  CA2T(str_trim(THeight))); 

        // Text Style
        strncpy(TStyle, LTLLineHead->DATA+57, 9); 
        LTLTextStyle(CA2T(TStyle));

        _itot(LTLStyleNo, NO, 10); 
        ads_set_tile(cpkt->dialog, _T("t_s"), NO); 
    }
    else 
	{		
		TMP = LTLLineHead;
        for(i = 0;i < LTLListNo;i++) TMP = TMP->next;
        
        if(TMP == NULL)
		{
			ads_set_tile(cpkt->dialog, _T("mid"), _T("1")); 
			ads_set_tile(cpkt->dialog, _T("t_s"), _T("2")); 
		    ads_set_tile(cpkt->dialog, _T("t_h"), _T("3")); 
			return;
		}
		// Text
        strncpy(Text, TMP->DATA, 51); 
        ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(str_trim(Text))); 

        // Text Justify
        strncpy(Justify, TMP->DATA+51, 3); 
        switch(Justify[0]) 
		{
            case 'L' : ButtonType = 1; break; 
            case 'C' : ButtonType = 2; break; 
            case 'M' : ButtonType = 3; break; 
            case 'R' : ButtonType = 4; break; 
        }
        LTLRadioButton(ButtonType);

        // Text Height
		strncpy(THeight, TMP->DATA+54, 3);
        ads_set_tile(cpkt->dialog, _T("t_h"), CA2T(str_trim(THeight))); 

        // Text Style
        strncpy(TStyle, TMP->DATA+57, 9); 
        LTLTextStyle(CA2T(TStyle));
        _itot(LTLStyleNo, NO, 10); 
        ads_set_tile(cpkt->dialog, _T("t_s"), NO); 
    }
}

void CALLB LTL_name_1(ads_callback_packet *cpkt)

{
    LTLListRestruct(cpkt->dialog, cpkt->value, 1);
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void LTLListRestruct(ads_hdlg dlg, TCHAR *Contents, int Index)
{
	LTL_save_data();  // modified by iknow ...  Data Syncronize

    int i;
    char Line[70]={0}, NewLine[70]={0};
    char Text[52]={0}, Justify[4]={0}, Height[4]={0}, Style[10]={0};
    struct LTLStruct *TMP=NULL;

    TMP = LTLLineHead;
	if (TMP->DATA == NULL)	return;

    if (LTLListNo == 0)
	{
        sprintf(Line, "%s\0", TMP->DATA);
    }
    else 
	{
        for(i = 0;i < LTLListNo;i++) 
			TMP = TMP->next;
        sprintf(Line, "%s\0", TMP->DATA);
    }
    strncpy(Text, Line, 51);
	strncpy(Justify, Line+51, 3);
    strncpy(Height, Line+54, 3);
	strncpy(Style, Line+57, 9);

//-- by iknow... 2006.6.19 --// unicode 지원 수정..
	char szContents[_MAX_PATH]={0};	
	strcpy(szContents, CT2A(Contents));

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
    switch(Index) 
	{
        case 1 :
//	위험 부분.
             sprintf(NewLine, "%s\t%s\t%s\t%s\0", szContents, Justify, Height, Style); 
             sprintf(TMP->DATA, "%-51s%-3s%-3s%-10s\0", szContents, Justify, Height, Style); 
             ads_start_list(dlg, _T("fp_list"), LIST_CHANGE, (short)LTLListNo); 
             ads_add_list(CA2T(NewLine));
             ads_end_list();
             break;
        case 2 :
             sprintf(NewLine, "%s\t%s\t%s\t%s\0", Text, szContents, Height, Style); 
             sprintf(TMP->DATA, "%-51s%-3s%-3s%-10s\0", Text, szContents, Height, Style); 
             ads_start_list(dlg, _T("fp_list"), LIST_CHANGE, (short)LTLListNo); 
             ads_add_list(CA2T(NewLine));
             ads_end_list();
             break;
        case 3 :
             sprintf(NewLine, "%s\t%s\t%s\t%s\0", Text, Justify, szContents, Style); 
             sprintf(TMP->DATA, "%-51s%-3s%-3s%-10s\0", Text, Justify, szContents, Style); 
             ads_start_list(dlg, _T("fp_list"), LIST_CHANGE, (short)LTLListNo); 
             ads_add_list(CA2T(NewLine));
             ads_end_list();
             break;
        case 4 :
             sprintf(NewLine, "%s\t%s\t%s\t%s\0", Text, Justify, Height, szContents); 
             sprintf(TMP->DATA, "%-51s%-3s%-3s%-10s\0", Text, Justify, Height, szContents); 
             ads_start_list(dlg, _T("fp_list"), LIST_CHANGE, (short)LTLListNo); 
             ads_add_list(CA2T(NewLine));
             ads_end_list();
             break;
    }
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB LTL_add_data(ads_callback_packet *cpkt)
{
	char Text[52]={0}, Justify[4]="L\0", Height[4]="3\0", Style[20]="HGTXT    \0";
    struct LTLStruct *TMP=NULL;

    
    LTLListNo = 0;
	if(LTLLineHead == NULL) 
	{
	    LTLLineHead = (struct LTLStruct *) malloc(sizeof(struct LTLStruct));
		LTLLineHead->next = NULL;
		LTLListNo--;
	}
	TMP = LTLLineHead;
    while (TMP != NULL) {
        if (TMP->next == NULL) break;
        else {
            TMP = TMP->next;
            LTLListNo++;
        }
    }
	
    LTLAdd = (struct LTLStruct *) malloc(sizeof(struct LTLStruct));
	if(LTLListNo == -1) 
	{
		LTLLineHead = TMP = LTLAdd;
	}
	else
	{
		TMP->next = LTLAdd;
	}

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
    sprintf(LTLAdd->DATA, "%-51s%-3s%-3s%-10s\0", Text, Justify, Height, Style);
    LTLAdd->next = NULL;
	LTLListNo++;

    ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(Text)); 
    ads_set_tile(cpkt->dialog, _T("t_h"), CA2T(Height)); 
    TMP = LTLLineHead;
    ads_start_list(cpkt->dialog, _T("fp_list"), LIST_NEW, 0); 
    while (TMP != NULL)
	{
		strncpy(Text, TMP->DATA, 51); 
		strncpy(Justify, TMP->DATA+51, 3); 
		strncpy(Height, TMP->DATA+54, 3); 
	    strncpy(Style, TMP->DATA+57, 9); 
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, Height, Style);
		ads_add_list(CA2T(list_temp));
        TMP = TMP->next;
    }
    ads_end_list();

    TCHAR NO[4]={0}, SNO[3]=_T("1\0"); 
    _itot(LTLListNo, NO, 10);  
    ads_set_tile(cpkt->dialog, _T("fp_list"), NO);  
    ads_set_tile(cpkt->dialog, _T("left"), _T("0"));  
    ads_set_tile(cpkt->dialog, _T("cen"), _T("0"));  
    ads_set_tile(cpkt->dialog, _T("mid"), _T("1"));  
    ads_set_tile(cpkt->dialog, _T("right"), _T("0"));  
    ads_set_tile(cpkt->dialog, _T("t_s"), SNO);  
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB LTL_rem_data(ads_callback_packet *cpkt)
{
    int i;
    char Text[52]={0}, Justify[4]={0}, Height[4]={0}, Style[10]={0};  
    struct LTLStruct *TMP=NULL, *Prev=NULL;

    TCHAR CurrPos[3]={0};  
    _itot(LTLListNo, CurrPos, 10);
    TMP = LTLLineHead;
    while (TMP != NULL) 
	{
        if (LTLListNo == 0) 
		{
			LTLLineHead = TMP->next;
            break;
        }
        else 
		{
            for(i = 0;i < LTLListNo;i++) 
			{
                if (i == (LTLListNo-1))
					Prev = TMP;
                TMP = TMP->next;
            }
            Prev->next = TMP->next;
            break;
        }
    }
    TMP = LTLLineHead;
    ads_start_list(cpkt->dialog, _T("fp_list"), LIST_NEW, 0);  
    while (TMP != NULL) 
	{
		if (stricmp(TMP->DATA, "") ==0)
		{  
			TMP = TMP->next;
			continue;
		}
		strncpy(Text, TMP->DATA, 51);  
		strncpy(Justify, TMP->DATA+51, 3);  
		strncpy(Height, TMP->DATA+54, 3);  
	    strncpy(Style, TMP->DATA+57, 9);  
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, Height, Style);
		ads_add_list(CA2T(list_temp));		

        TMP = TMP->next;
    }
    ads_end_list();
    
    if(LTLListNo != 0)
	{
		LTLListNo--;
	    _itot(LTLListNo, CurrPos, 10);
	}
		 
    ads_set_tile(cpkt->dialog, _T("fp_list"), CurrPos);  

	// data setting
	LTL_Flag = LTLListNo+1;
	if(LTL_Flag >= 0)
		LTL_fp_list(cpkt);
}

void CALLB LTL_run_data(ads_callback_packet *cpkt)

{
    FILE *fp;
    TCHAR tmp[2048]=_T("\0");
    struct LTLStruct *TMP=NULL;

    _stprintf(tmp, _T("%s\\LTLIB.DAT"), acpxDataLocation(8));
    if ((fp = _tfopen(tmp, _T("wt"))) == NULL) 
	{  
        ads_alert(_T("\n'LTLIB.DAT' 파일을 열 수 없습니다."));  
    }
    else 
	{
        TMP = LTLLineHead;
        while (TMP != NULL) 
		{
            fprintf(fp, "%s\n", TMP->DATA);  
            TMP = TMP->next;
        }
        fclose(fp);
        ads_done_dialog(cpkt->dialog, 1);
    }
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CALLB LTL_ins_data(ads_callback_packet *cpkt)
{
    int i=0;
    char Text[52]={0}, Justify[4]="L\0", Height[4]="3\0", Style[10]="HGTXT\0";
    struct LTLStruct *TMP=NULL, *LTLIns=NULL;

    TCHAR OldPos[4]={0}, SNO[3]=_T("1\0");  
    _itot(LTLListNo+1, OldPos, 10);

    LTLIns = (struct LTLStruct *) malloc(sizeof(struct LTLStruct));
    sprintf(LTLIns->DATA, "%-51s%-3s%-3s%-10s\0", Text, Justify, Height, Style);  
    TMP = LTLLineHead;
    while (TMP != NULL) 
	{
        if (i++ == LTLListNo) 
		{
            LTLIns->next = TMP->next;
            TMP->next = LTLIns;
        }
        TMP = TMP->next;
    }
    ads_set_tile(cpkt->dialog, _T("name_1"), CA2T(Text));  
    ads_set_tile(cpkt->dialog, _T("t_h"), CA2T(Height));  
    TMP = LTLLineHead;
    ads_start_list(cpkt->dialog, _T("fp_list"), LIST_NEW, 0);  

    while (TMP != NULL) 
	{
		strncpy(Text, TMP->DATA, 51);  
		strncpy(Justify, TMP->DATA+51, 3);  
		strncpy(Height, TMP->DATA+54, 3);  
	    strncpy(Style, TMP->DATA+57, 9);  
		sprintf(list_temp, "%s\t%s\t%s\t%s", Text, Justify, Height, Style);  
        ads_add_list(CA2T(list_temp));

        TMP = TMP->next;
    }
    ads_end_list();
    LTLListNo++;

    ads_set_tile(cpkt->dialog, _T("fp_list"), OldPos); 
    ads_set_tile(cpkt->dialog, _T("left"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("cen"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("mid"), _T("1")); 
    ads_set_tile(cpkt->dialog, _T("right"), _T("0")); 
    ads_set_tile(cpkt->dialog, _T("t_s"), SNO); 
}

void CALLB LTL_radio_button(ads_callback_packet *cpkt)

{
    TCHAR newtile[TILE_STR_LIMIT], Justify[2]=_T("\0"); 
    int ButtonType;

    ads_get_attr_string(cpkt->tile, _T("key"), newtile, TILE_STR_LIMIT); 
    if (_tcsicmp(newtile, _T("left")) == 0) { 
        ButtonType = 1; _tcscpy(Justify, _T("L")); 
    }
    else if (_tcsicmp(newtile, _T("cen")) == 0) { 
        ButtonType = 2; _tcscpy(Justify, _T("C")); 
    }
    else if(_tcsicmp(newtile, _T("mid")) == 0) { 
        ButtonType = 3; _tcscpy(Justify, _T("M")); 
    }
    else if (_tcsicmp(newtile, _T("right")) == 0) { 
        ButtonType = 4; _tcscpy(Justify, _T("R")); 
    }
    LTLRadioButton(ButtonType);
    LTLListRestruct(cpkt->dialog, Justify, 2);
}

void CALLB LTL_t_h(ads_callback_packet *cpkt)

{
    LTLListRestruct(cpkt->dialog, cpkt->value, 3);
}

void CALLB LTL_t_s(ads_callback_packet *cpkt)
{
    int No = _ttoi(cpkt->value);
    LTLListRestruct(cpkt->dialog, ComStrTrim(STYArray[No].StyleName), 4);
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void LTLProcess(void)
{
    int i;
    char Text[52]={0}, Justify[4]={0}, Height[4]={0}, Style[10]={0};

	ads_real real_rst;
    struct LTLStruct *TMP = NULL;

    if (LTLListNo == 0) 
	{
        if(LTLLineHead == NULL)		return;
        strncpy(Text, LTLLineHead->DATA,  51); 
		strncpy(Justify, LTLLineHead->DATA+51, 3); 
        strncpy(Height, LTLLineHead->DATA+54, 3); 
		strncpy(Style, LTLLineHead->DATA+57, 9); 
        _stprintf(ltl_tmp_get_name, CA2T(Text)); 

		if(_tcsicmp(ltl_tmp_get_name, _T("")) == 0)		return;
	}
    else 
	{
        TMP = LTLLineHead;
        for(i = 0;i < LTLListNo;i++) TMP = TMP->next;
        strncpy(Text, TMP->DATA, 51);   
		strncpy(Justify, TMP->DATA+51, 3); 
        strncpy(Height, TMP->DATA+54, 3);
		strncpy(Style, TMP->DATA+57, 9); 
        _stprintf(ltl_tmp_get_name, CA2T(Text)); 
	}

    for(i = 0;(size_t)i < strlen(Style);i++) 
	{
        if (isspace(Style[i])) 
			Style[i] = '\0'; 
	}

	int status;
	ads_real tang;
    if (LTL_ACT == 1) 
	{
	    while(!ads_usrbrk()) 
		{
            ads_point pinp;
			if (GetPoint(NULL,_T("\n기준점: "),pinp)!=RTNORM)
               return;

			ads_printf(_T("\n각도<%.2lf>: "), RTD(_TLANG));
			if ((status = GetAngle(pinp, NULL, &tang))==RTCAN)
				return;
			if (status == RTNORM)
				_TLANG = tang;
			else 
				tang = _TLANG;

			//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
			TCHAR str_rst[30]={0};
			real_rst = atof(Height) * cu_ltscl.resval.rreal;
			_stprintf(str_rst, _T("%f"), real_rst);		//-- by iknow... 2006.6.12 --// gcvt -> _stprintf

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
				               RTREAL, RTD(_TLANG), RTSTR, szText, RTNONE) != RTNORM)
				return;
			}
	        else 
			{
		        if(ads_command(RTSTR, _T("text"), RTSTR, _T("s"), RTSTR, szStyle,
			                   RTSTR, szJustify, RTPOINT, pinp,
				               RTSTR, str_rst, RTSTR, _T(""),
					           RTSTR, szText, RTNONE) != RTNORM) 
				return;
			}
		}
	}
}  //----------------------------------------------------------------------------

