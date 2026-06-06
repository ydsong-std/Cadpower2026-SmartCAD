#include "stdafx.h"
/*----- Header file define -----*/
//#include "header.h"
#include "adslib.h" // added by lado
#include "adsdlg.h" // added by lado

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado
//#include "CpMacro.h"
//#include "common.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "80.h"

#include "upd.h"
#include <math.h>


extern void dimheadset (ads_hdlg HDLG, TCHAR *k_style);  
void sel_ename(ads_name bename);			// added by iknow - 2003/01/07
int dcl_id;
ads_name sename;


/*

// modified by iknow - 2003/01/07
#define DRAG_MOVE     1
#define DRAG_SCALE    2
#define DRAG_ROTATEX  3
#define DRAG_ROTATEY  4
#define DRAG_ROTATEZ  5

ads_point __basept;
ads_point __nextpt;
ads_matrix __matrix;

extern void dimheadset (ads_hdlg HDLG, char *k_style);
void sel_ename(ads_name bename);
int ComUtilDrag(ads_name ssname,int cursor,int mode);
void ident_init(ads_matrix id);			
int drag_move(ads_point pt,ads_matrix mat);
int drag_scale(ads_point pt,ads_matrix mat);
int drag_rotatex(ads_point pt,ads_matrix mat);
int drag_rotatey(ads_point pt,ads_matrix mat);
int drag_rotatez(ads_point pt,ads_matrix mat);

void drag_mat_ident(ads_matrix matrix);
void drag_subvec(ads_point pt1,ads_point pt2,ads_point dp);
ads_real drag_fabsv(ads_point pt);
ads_real drag_dist(ads_point p1, ads_point p2);
void drag_mat_ixlate(ads_point vec, ads_matrix result);
void drag_mat_rot(ads_real angle, int axis, ads_matrix m);
void drag_mat_scale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m);
void drag_mat_x_pt(ads_matrix mat, ads_point pin, ads_point pout);
void drag_mat_x_vec(ads_matrix mat, ads_point pin, ads_point pout);
void drag_mat_x_mat(ads_matrix mata, ads_matrix matb, ads_matrix matout);		



void sel_ename(ads_name bename);			// added by iknow - 2003/01/07
int dcl_id; // added by lado


*/

/*********************************************************/
void UPD(void)
{
	ads_printf(_T("\n>> Units Draw"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	int Flag = TRUE;
	TCHAR *UPD_DCL;  

	cpads_init();
	
	F_area = 0;

	if (_tcsicmp(unit_tlay, _T("\0")) == 0)  
		setlayer(_T("C17"), unit_tlay);

	if (_tcsicmp(unit_slay, _T("\0")) == 0)  
		setlayer(_T("C28"), unit_slay);

	TCHAR str[_MAX_PATH]={0};   
	SearchDCLPath(_T("UNIT.DCL"), str);  
	if (ads_load_dialog(str, &dcl_id) != RTNORM) 		// modify by iknow - 2003/01/07	
	{
		ads_retvoid();	 cpads_reco();
		return;
	}

	while(Flag)
	{
		UPD_DCL = DCL;
		if(ads_new_dialog(UPD_DCL,dcl_id,NULLCB,&hdlg) != RTNORM)
		{
			//_MSGTable(815);
			//ads_printf(MsgBUF/*"Unable to initialize dialogue box called \"*/);
			ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다."));   
			ads_unload_dialog(dcl_id);
			ads_retvoid(); cpads_reco();
			return;
		}

		c_sld_image(hdlg, _T("unit_01"),_T("cadp3(unit_01)"));  
		c_sld_image(hdlg, _T("unit_02"),_T("cadp3(unit_02)"));  

		open_unit_tmp_dat();
		init_lst1_box  ();

		open_unit_dat  ();
		init_lst2_box  ();
    
		room_set();
		room_set1();
	
	init_default    ();
    disp_style();

    ads_action_tile(hdlg,_T("k_un_lst1"),k_un_st1);  
    ads_action_tile(hdlg,_T("k_un_lst2"),k_un_st2);  
    ads_action_tile(hdlg,_T("k_un_size"),k_un_size);  
    ads_action_tile(hdlg,_T("k_un_row"),k_un_row);  
    ads_action_tile(hdlg,_T("k_un_col"),k_un_col);  
    ads_action_tile(hdlg,_T("k_un_pre"),k_un_pre);  
//  ads_action_tile(hdlg,"k_un_sum",(CLIENTFUNC)k_un_sum);
    ads_action_tile(hdlg,_T("k_un_del"),(CLIENTFUNC)k_un_del);  
    ads_action_tile(hdlg,_T("k_un_add"),(CLIENTFUNC)k_un_add);  
    ads_action_tile(hdlg,_T("k_un_akey"),k_un_akey);  
    ads_action_tile(hdlg,_T("unit_tlayer"),unit_tlayer);  
    ads_action_tile(hdlg,_T("unit_slayer"),unit_slayer);  
    ads_action_tile(hdlg,_T("u_style"),u_style);  
    ads_action_tile(hdlg,_T("unit_01"),unit_01);  
    ads_action_tile(hdlg,_T("unit_02"),unit_02); 
    
	ads_action_tile(hdlg,_T("k_un_akey1"),(CLIENTFUNC)k_un_akey1);  
	ads_action_tile(hdlg,_T("k_un_akey2"),(CLIENTFUNC)k_un_akey2);  
	ads_action_tile(hdlg,_T("k_un_akey3"),(CLIENTFUNC)k_un_akey3);  
	ads_action_tile(hdlg,_T("k_un_add1"),(CLIENTFUNC)k_un_add1);  
	ads_action_tile(hdlg,_T("k_un_del1"),(CLIENTFUNC)k_un_del1);  
	
	ads_action_tile(hdlg,_T("k_un_up"),(CLIENTFUNC)k_un_up);  
	ads_action_tile(hdlg,_T("k_un_up1"),(CLIENTFUNC)k_un_up1);  
	ads_action_tile(hdlg,_T("k_un_area1"),(CLIENTFUNC)k_un_area1);  

	ads_action_tile(hdlg,_T("accept"),accept_OK2);  
    ads_action_tile(hdlg,_T("cancel"),accept_CANCEL);  

    ads_start_dialog(hdlg,&dbstatus);

    switch(dbstatus)
          {
           case 0  :  Flag = FALSE;
					  break;
           case 1  :  upd_ACCEPT_OK();
                      break;
		   case 2  :  compute_area();
					  break;
          }
     }
    ads_unload_dialog(dcl_id);
    ads_retvoid(); cpads_reco();
}

void  CALLB  k_un_up(ads_callback_packet  *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	struct  ulinelist  *TMP_OLD = NULL;
	int i;
	int tot_cnt=0;
	FILE *fp;

	if(LINE_HEAD2 == NULL)	return;
	TMP_OLD = LINE_HEAD2;

	for(i=0;i<UPD_LIST_NO;i++)
	{
		TMP_OLD = TMP_OLD->next;
	}
	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
    strcpy(TMP_OLD->LINE_DATA, CT2A(k_akey));

	TCHAR szBuf[_MAX_PATH]={0};
	_stprintf(szBuf, _T("%s"), acpxDataLocation(8));
    _tcscat(szBuf, _T("\\unit.dat"));
    if ((fp = _tfopen(szBuf, _T("w"))) == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수  없습니다."));
		return;
    }
	for(i=0;i<UPD_LIST_NO-1;i++)
	{
		TMP_OLD = TMP_OLD->next;
        fprintf(fp, "%s\n", TMP_OLD->LINE_DATA);
	}
    fclose(fp);
    init_lst2_box();

	TCHAR buf[8]={0};
	_itot(UPD_LIST_NO-1, buf, 10);
    ads_set_tile(hdlg, _T("k_un_lst2"), buf);
}

void  CALLB  k_un_up1(ads_callback_packet  *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	// 자질구레한 코드는 다 필요없음..
	// 리스트의 값을 파일로 저장만 하면 됨.. 안그래?
	struct  ulinelist  *TMP_OLD = NULL;
	int i;
	int tot_cnt=0;
	

	if(LINE_HEAD1 == NULL)	return;
	TMP_OLD = LINE_HEAD1;

	for(i=0; i<UPD_LIST_NO1; i++)
	{
		TMP_OLD = TMP_OLD->next;
	}

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	sprintf(TMP_OLD->LINE_DATA, "%s\t%s\t%s\0", Room_name, Area_1, Area_2);

	init_lst1_box();

	TCHAR buf[80]={0};
	_itot(UPD_LIST_NO1-1, buf,10);
    ads_set_tile(hdlg,  _T("k_un_lst1"), buf);
}

void  CALLB  k_un_area1(ads_callback_packet  *cpkt)
{
	F_area = 1;
	ads_done_dialog(cpkt->dialog, 2);
}

void  CALLB  k_un_akey1(ads_callback_packet  *cpkt)
{
	_tcscpy(Room_name, cpkt->value);  
}
void  CALLB  k_un_akey2(ads_callback_packet  *cpkt)
{
	_tcscpy(Area_1, cpkt->value);  
}
void  CALLB  k_un_akey3(ads_callback_packet  *cpkt)
{
	_tcscpy(Area_2, cpkt->value);  
}


void  CALLB  k_un_add1(ads_callback_packet  *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	struct  ulinelist  *TMP_OLD = NULL, *ADD_List = NULL;
	int tot_cnt=0;
	FILE *fp;

	if((_tcsicmp(Room_name, _T("")) == 0))  
	{
		ads_alert(_T("Please input Room name..."));  
		return;
	}

	TMP_OLD = LINE_HEAD1;
	while (TMP_OLD != NULL)
	{
		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
		TCHAR buf[_MAX_PATH]={0};
		_tcscpy(buf, CA2T(TMP_OLD->LINE_DATA));
		if((_tcsicmp(Room_name, _tcstok(buf, _T("\t"))) == 0))
		{
			ads_alert(_T("Already exist Room name..."));
			return;
		}
		TMP_OLD = TMP_OLD->next;
	}

	TMP_OLD = LINE_HEAD1;
	while (TMP_OLD != NULL)
	{
		if (TMP_OLD->next == NULL)  break;
		TMP_OLD = TMP_OLD->next;
	}

	ADD_List = updlineAlloc();
	sprintf(ADD_List->LINE_DATA, "%s\t%s\t%s\0", Room_name, Area_1, Area_2);
	ADD_List->next = NULL;
	if(LINE_HEAD1 == NULL)
	{
		LINE_HEAD1 = ADD_List;
	}
	else
	{
		TMP_OLD->next = ADD_List;
	}

    TMP_OLD = LINE_HEAD1;
    
	// 실제 화일에 쓰는 부분..ADD에서 실제로 파일을 열 필요가 있나?
	// 젠장 쓰게 납두자.. 이거야 원..
	TCHAR szBuf[2048]={0};
	_stprintf(szBuf, _T("%s"), acpxDataLocation(8));
    if (szBuf[0])
    {
        if (szBuf[_tcslen(szBuf) - 1] != _T('\\'))
            _tcscat(szBuf, _T("\\"));
    }
    _tcscat(szBuf, _T("\\unit_tmp.dat"));
    if ((fp = _tfopen(szBuf, _T("w"))) == NULL)
    {
			ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수 없습니다."));
            return;
    }
    while (TMP_OLD != NULL)
    {
		fprintf(fp, "%s\n", TMP_OLD->LINE_DATA);
		TMP_OLD = TMP_OLD->next;
		tot_cnt++;
    }
    fclose(fp);
    
	init_lst1_box();

	TCHAR buf[80]={0};
	_itot(tot_cnt-1, buf,10);
    ads_set_tile(hdlg,  _T("k_un_lst1"), buf);
    
	UPD_LIST_NO1 = (short)(tot_cnt-1);
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  CALLB  k_un_del1(ads_callback_packet  *cpkt)
{
	if (cpkt->value == NULL || cpkt->value[0] == EOS) return;

	delete_unit_tmp_dat();
    init_lst1_box();
	
	if(UPD_LIST_NO1 > 0)	UPD_LIST_NO1--;

	TCHAR buf[10]={0};
	_itot(UPD_LIST_NO1, buf,10);
    ads_set_tile(hdlg,  _T("k_un_lst1"), buf);
	
}
void  CALLB  accept_CANCEL(ads_callback_packet  *cpkt)
{
   ads_done_dialog(cpkt -> dialog,0);
}

/**********************************************************/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  open_unit_tmp_dat(void)
{
	FILE  *fp;
	struct   ulinelist   *TMP_OLD,  *TMP_P;

	TCHAR TMP[2048]={0};
	_stprintf(TMP, _T("%s"), acpxDataLocation(8));
	if (TMP[0])
	{
        if (TMP[_tcslen(TMP) - 1] != _T('\\'))
            _tcscat(TMP, _T("\\"));
	}
	_tcscat(TMP, _T("\\unit_tmp.dat"));
	if ((fp = _tfopen(TMP, _T("r")))  ==  NULL) 
	{
		  ads_printf(_T("\n<*ERROR*> 'UNIT_TMP.DAT' 파일을 열 수 없습니다."));
          return;
	}

	char BUF[80]={0};
	fgets(BUF, 80,  fp);

	if( feof(fp) )
	{ 
		fclose(fp);
		return;
	}

	BUF[strlen(BUF) - 1] = '\0';
	LINE_HEAD1  =  updlineAlloc();
	
	strcpy(LINE_HEAD1->LINE_DATA,  BUF);
	TMP_OLD    =  LINE_HEAD1;
	while (TRUE)
	{
		fgets(BUF, 80, fp);
		if (feof(fp))	break;
		TMP_P  =  updlineAlloc();
		BUF[strlen(BUF) - 1] = '\0';
		strcpy(TMP_P->LINE_DATA, BUF);
		TMP_OLD->next   =   TMP_P;
		TMP_OLD         =   TMP_P;
	}
	TMP_OLD->next  =  NULL;
	fclose(fp);
}

/************************************************************/
//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  init_lst1_box(void)
{
   struct  ulinelist *TMP;
   char    NO[4];  
   char *tok, buf[50]={0}, tmp[50]={0};
	
   if ( LINE_HEAD1 == NULL)
   {
        ads_start_list(hdlg,_T("k_un_lst1"), LIST_NEW,0);  
        ads_end_list();
        return;
   }
   TMP = LINE_HEAD1;
   ads_start_list(hdlg,_T("k_un_lst1"), LIST_NEW,0);  
   while(TMP  !=  NULL)
   {
		strcpy(buf, TMP->LINE_DATA);  
		strcpy(tmp, "\0");  
		tok = strtok(TMP->LINE_DATA, "\t");  
		while(tok != NULL)
		{
			strcat(tmp, tok);  
			strcat(tmp, "		");  
			tok = strtok(NULL, "\t");  
		}
		
		ads_add_list(CA2T(tmp));
		strcpy(TMP->LINE_DATA, buf);  
		TMP  =  TMP->next;		
   }
   ads_end_list ();
   itoa(UPD_LIST_NO1, NO, 10);
   ads_set_tile(hdlg,  _T("k_un_lst1"), CA2T(NO));  
}

/**********************************************************/
//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  open_unit_dat(void)
{
  FILE  *fp;
  TCHAR TMP[2048]={0};
  struct   ulinelist   *TMP2_OLD,  *TMP2_P;

  _stprintf(TMP, acpxDataLocation(8));
  if (TMP[0])
  {
        if (TMP[_tcslen(TMP) - 1] != _T('\\')) 
            _tcscat(TMP, _T("\\"));  
  }
  _tcscat(TMP, _T("\\unit.dat"));
  if ((fp = _tfopen(TMP, _T("r")))  ==  NULL)
   {
	   ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수 없습니다."));
	   return;
   }

  char BUF[80]={0};
  fgets(BUF, 80,  fp);
  if (feof(fp))
   { 
	   fclose(fp);
	   return;
   }
  BUF[strlen(BUF) - 1] = '\0';
  LINE_HEAD2   =  updlineAlloc();
  strcpy(LINE_HEAD2->LINE_DATA,  BUF);
  TMP2_OLD =   LINE_HEAD2;
  while (TRUE)
  {
	  fgets(BUF, 80, fp);
	  if (feof(fp))		break;

	  TMP2_P = updlineAlloc();
	  BUF[strlen(BUF) - 1] = '\0';
	  strcpy(TMP2_P->LINE_DATA, BUF);
	  TMP2_OLD->next = TMP2_P;
	  TMP2_OLD = TMP2_P;
  }

  TMP2_OLD->next = NULL;
  fclose(fp);
}
/************************************************************/
void  init_lst2_box(void)
{
	struct  ulinelist *TMP2;
	TCHAR    NO[4];

	if ( LINE_HEAD2 == NULL)
	{
		ads_start_list(hdlg,_T("k_un_lst2"), LIST_NEW,0);
		ads_end_list ();
		return;
	}
	TMP2 = LINE_HEAD2;
	ads_start_list(hdlg,_T("k_un_lst2"), LIST_NEW,0);
	while  (TMP2  !=  NULL)
	{
		ads_add_list(CA2T(TMP2->LINE_DATA));
		TMP2 =  TMP2->next;
	}

	ads_end_list ();
	_itot(UPD_LIST_NO,NO,10);
	ads_set_tile(hdlg,  _T("k_un_lst2"), NO);
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  room_set()
{
	struct  ulinelist  *TMP_OLD = NULL;
	int i;
	TCHAR tmp[80], *buf;

	if(LINE_HEAD1 == NULL)	return;
	TMP_OLD = LINE_HEAD1;

	for(i=0;i<UPD_LIST_NO1;i++)
	{
		TMP_OLD = TMP_OLD->next;
	}

	_tcscpy(tmp, CA2T(TMP_OLD->LINE_DATA));

	if((buf = _tcstok(tmp, _T("\t"))) != NULL)
	{
		ads_set_tile(hdlg,  _T("k_un_akey1"), buf);
		if((buf = _tcstok(NULL, _T("\t"))) != NULL)
		{
			ads_set_tile(hdlg,  _T("k_un_akey2"), buf);
			if((buf = _tcstok(NULL, _T("\t"))) != NULL)
				ads_set_tile(hdlg,  _T("k_un_akey3"), buf);
			else
				ads_set_tile(hdlg,  _T("k_un_akey3"), _T(""));
		}
		else	
			ads_set_tile(hdlg,  _T("k_un_akey2"), _T(""));
	}
	else
		ads_set_tile(hdlg,  _T("k_un_akey1"), _T(""));
	
}

/***************************************************************/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  room_set1()
{
	struct  ulinelist  *TMP_OLD = NULL;
	int i;
	char tmp[80]={0}, buf[80]={0};

	if(LINE_HEAD2 == NULL)	return;
	TMP_OLD = LINE_HEAD2;

	for(i=0;i<UPD_LIST_NO;i++)
	{
		TMP_OLD = TMP_OLD->next;
	} 
	strcpy(tmp, TMP_OLD->LINE_DATA);

	strncpy(buf, tmp, 14);
	ads_set_tile(hdlg,  _T("k_un_akey"), CA2T(buf));
}

/*****************************************************************/
void   CALLB  k_un_st1 (ads_callback_packet  *cpkt)
{
	UPD_LIST_NO1  =  (short)_ttoi(cpkt->value);  
	room_set();
}

/***************************************************************/
 void   CALLB  k_un_st2 (ads_callback_packet  *cpkt)
{
    UPD_LIST_NO  =       (short)_ttoi(cpkt->value);  
	room_set1();
}
/***************************************************************/
void   init_default(void)
{
        TCHAR  NO [4];  

        if (kk_un_size   < 1)  kk_un_size = 3;
        _itot(kk_un_size,NO,10);   
        ads_set_tile(hdlg, _T("k_un_size"), NO);  


        if (kk_un_row  < 1)  kk_un_row = 8;
        _itot(kk_un_row,NO,10);  
        ads_set_tile(hdlg, _T("k_un_row"), NO);  


        if (kk_un_col  < 1)  kk_un_col = 20;
        _itot(kk_un_col,NO,10);  
        ads_set_tile(hdlg, _T("k_un_col"), NO);  


        if (kk_un_pre  < 1)  kk_un_pre = 2;
        _itot(kk_un_pre,NO,10);  
        ads_set_tile(hdlg, _T("k_un_pre"), NO);  

        if (_tcslen(ks_unit_key)  <        1 )  
           _tcscpy( ks_unit_key, _T("unit_01"));  
        ads_mode_tile(hdlg,  ks_unit_key, 4);


        ads_set_tile(hdlg, _T("unit_tlay_txt"), unit_tlay);  

        ads_set_tile(hdlg, _T("unit_slay_txt"), unit_slay);  


        disp_style();

        unit_sw   =  _T('1');  
        ads_mode_tile(hdlg, ks_unit_key,4);
        _tcscpy (ks_unit_key,  _T("unit_01"));  
        ads_mode_tile(hdlg, ks_unit_key,4);
}
/***********************************************************/
void   CALLB  k_un_row (ads_callback_packet  *cpkt)
{
        TCHAR  NO [4];  
        kk_un_row         =  (short)_ttoi(cpkt->value);  
        if (kk_un_row   < 1)  kk_un_row  = 8;
        _itot(kk_un_row ,NO,10);  
        ads_set_tile(hdlg, _T("k_un_row"), NO);  
}
/***************************************************************/
void   CALLB  k_un_size (ads_callback_packet  *cpkt)
{
        TCHAR  NO [4];  
        kk_un_size              =  (short)_ttoi(cpkt->value);  
        if (kk_un_size    < 1)  kk_un_size  = 3;
        _itot(kk_un_size ,NO,10);  
        ads_set_tile(hdlg, _T("k_un_size"), NO);  
}
/***************************************************************/
 void   CALLB  k_un_col (ads_callback_packet  *cpkt)
  {
        TCHAR  NO [4];  
        kk_un_col          =  (short)_ttoi(cpkt->value);  
        if (kk_un_col    < 1)  kk_un_col  = 20;

        _itot(kk_un_col ,NO,10);  
        ads_set_tile(hdlg, _T("k_un_col"), NO);  
}
/***************************************************************/
 void   CALLB  k_un_pre (ads_callback_packet  *cpkt)
{
        TCHAR  NO [4]; 
        kk_un_pre          =  (short)_ttoi(cpkt->value);  
        if (kk_un_pre    < 1)  kk_un_pre  = 2 ;

        _itot(kk_un_pre ,NO,10);  
        ads_set_tile(hdlg, _T("k_un_pre"), NO);  
}
/***************************************************************/
/*void   CALLB  k_un_sum ()
{
 SUM  =  1;
} */
/*************************************************************/
void   CALLB  k_un_del ()
{
	TCHAR buf[10]=_T("\0");  
	 
	delete_unit_dat();
	init_lst2_box();     
  
	if(UPD_LIST_NO > 0)	UPD_LIST_NO--;
    _itot(UPD_LIST_NO, buf,10);  
    ads_set_tile(hdlg,  _T("k_un_lst2"), buf);  
	/* switch(FT)
        { case  1  :
                                delete_unit_tmp_dat();
                                init_lst1_box();
                                FT      =      0;
                                break;
          case  2  :
                                delete_unit_dat();
                                init_lst2_box();
                                FT      =      0;
                                break;

          default  :
                           _MSGTable(816);
						   ads_alert (MsgBUF);	//"Not Point, Delete Item"
                           return;
        }*/
}
/*********************************************************************/
 void  delete_unit_dat(void)
 {
 int i;
 struct  ulinelist *TMP2,  *PREV_LINE;
 TMP2 = LINE_HEAD2;

 while  (TMP2  !=  NULL)
  {
        if (UPD_LIST_NO  ==  0)
           {
                LINE_HEAD2   =  TMP2-> next ;
                break;
           }
         else
           {
                for  ( i=0; i < UPD_LIST_NO ; i++)
                   {
                         if ( i == (UPD_LIST_NO - 1) )
                           {
                                 PREV_LINE =  TMP2;
                           }
                         TMP2 =       TMP2->next;
                   }
                 PREV_LINE->next  =  TMP2->next;
                 break;
           }
     }

}
/*********************************************************************/

 //-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  delete_unit_tmp_dat(void)
{
	int i;
	struct  ulinelist *TMP2,  *PREV_LINE;
	int tot_cnt=0;
	FILE *fp;

	TMP2 = LINE_HEAD1;
	
	
	while  (TMP2  !=  NULL)
	{
        if (UPD_LIST_NO1  ==  0)
		{             
			LINE_HEAD1  =  TMP2-> next ;
			break;
		}
		else
		{
            for  ( i=0; i < UPD_LIST_NO1 ; i++)
			{
				if ( i == (UPD_LIST_NO1 - 1) )	PREV_LINE =  TMP2;				
				TMP2 = TMP2->next;
			}
			PREV_LINE->next  =  TMP2->next;
			break;
		}
	}

	// 실제 화일에 쓰는 부분..ADD에서 실제로 파일을 열 필요가 있나?
	// 젠장 쓰게 납두자.. 이거야 원..
	TCHAR buf[_MAX_PATH]={0};
	_stprintf(buf, _T("%s"), acpxDataLocation(8));
    if (buf[0])
    {
        if (buf[_tcslen(buf) - 1] != _T('\\'))
            _tcscat(buf, _T("\\"));
    }	
    _tcscat(buf, _T("\\unit_tmp.dat"));
    if ((fp = _tfopen(buf, _T("w"))) == NULL)
    {
		ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수 없습니다."));
		return;
    }

    while (TMP2 != NULL)
    {
		fprintf(fp, "%s\n", TMP2->LINE_DATA);
		TMP2 = TMP2->next;
		tot_cnt++;
    }
    fclose(fp);

}

/*****************************************************************/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
 void  CALLB  k_un_add()
 {
	 FILE   *fp;
	 struct   ulinelist *TMP2,*NEW;
	 TCHAR buf[_MAX_PATH]={0};
	 TCHAR add_sw;
	 int tot_cnt=0;

	 if (_tcslen(k_akey) <  1 )
	 {
		 ads_alert (_T("ADD Item  Empty!!"));
		 return;
	 }

	 NEW = updlineAlloc();
	 strcpy(NEW->LINE_DATA, CT2A(k_akey));
	 NEW->next = NULL;

	 TMP2 = LINE_HEAD2;
	 add_sw  =  _T('0');
	 while (TMP2 != NULL)
	 {
		 if (_tcsicmp(k_akey, CA2T(TMP2->LINE_DATA)) == 0)
		 {
			 ads_alert(_T("ADD Item  already!!"));
			 return;
		 }
		 add_sw  =  '1';
		 if (TMP2->next == NULL)  break;
		 TMP2 = TMP2->next;
	 }
	 if (add_sw == '0')
		 LINE_HEAD2  =  NEW;
	 else
		 TMP2->next  =  NEW;
	 TMP2 = LINE_HEAD2;

	 TCHAR TMP[_MAX_PATH] = {0};
	 _stprintf(TMP, _T("%s"), acpxDataLocation(8));
	 if (TMP[0])
	 {
		 if (TMP[_tcslen(TMP) - 1] != _T('\\'))
			 _tcscat(TMP, _T("\\"));
	 }
	 _tcscat(TMP, _T("\\unit.dat"));
	 if ((fp = _tfopen(TMP, _T("w"))) == NULL)
	 {
		 ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수 없습니다."));
		 return;
	 }

	 while (TMP2 != NULL)
	 {
		 fprintf(fp, "%s\n", TMP2->LINE_DATA);
		 TMP2 = TMP2->next;
		 tot_cnt++;
	 }
	 fclose(fp);
	 init_lst2_box();

	 _itot(tot_cnt-1, buf, 10);
	 ads_set_tile(hdlg, _T("k_un_lst2"), buf);

	 UPD_LIST_NO = (short)(tot_cnt-1);
	 return;
 }
/************************************************************************/
 void   CALLB  k_un_akey (ads_callback_packet  *cpkt)
{
   _tcscpy(k_akey,_T("\0"));  
   _tcscpy(k_akey, cpkt->value);  
   ads_set_tile (cpkt -> dialog, _T("k_un_akey"), k_akey);  
}
/*****************************************************/
 void  CALLB unit_tlayer (ads_callback_packet  *cpkt)
{
   get_layer(_T("LAYER"),unit_tlay,_T("S"));  
   //strcpy(unit_tlay,RET_HEAD->name);
   _tcscpy(unit_tlay, CommonTable[GetLayerPos].List);  
   ads_set_tile(cpkt->dialog, _T("unit_tlay_txt"), unit_tlay);  
}
/***************************************************************************/
 void  CALLB accept_OK2(ads_callback_packet  *cpkt)
{
  if (_tcsicmp(layer_item,_T("tlay")) == 0)  
     _tcscpy(unit_tlay, k_un_blayer);  

  if (_tcsicmp(layer_item,_T("slay")) == 0)  
     _tcscpy(unit_slay,        k_un_blayer);  

  ads_done_dialog(cpkt -> dialog,DLGOK);
}
/***************************************************************************/
 void   CALLB  unit_slayer(ads_callback_packet  *cpkt)
{
   get_layer(_T("LAYER"),unit_slay,_T("S"));  
   //strcpy(unit_slay,RET_HEAD->name);
   _tcscpy(unit_slay, CommonTable[GetLayerPos].List);  
   ads_set_tile(cpkt->dialog, _T("unit_slay_txt"), unit_slay);  
}
 /************************************************************/
 void  CALLB u_style(ads_callback_packet  *cpkt)
  {
    // unsigned short i, NO;
    int NO;
    // struct DIM_STYLE *TMP;

    NO = _ttoi(cpkt->value);  
    _tcscpy(_UPD_TSTYLE, ComStrTrim(STYArray[NO].StyleName));  //-- by iknow... 2006.6.13 --// str_trim -> ComStrTrim

    // if (NO == 0)
    //     strcpy(_UPD_TSTYLE, DIM_HEAD->_STYLE_LIST);
    // else
    // {
    //     TMP = DIM_HEAD;
    //     for(i = 0;i < NO;i++)
    //         TMP = TMP->next;
    //     strcpy(_UPD_TSTYLE, TMP->_STYLE_LIST);
    // }
    _itot(NO,UPD_STNO,10);  
    ads_set_tile(hdlg,_T("u_style"),UPD_STNO);  

  }
/*******************************************************************/
void  disp_style(void)
{
    dimheadset(hdlg,_T("u_style"));  
    ads_set_tile(hdlg, _T("u_style"),UPD_STNO);  
}
/**************************************************************************/
 void   CALLB  unit_01 (ads_callback_packet  *cpkt)
{
      unit_sw   =  _T('1');  
      ads_mode_tile(cpkt->dialog, ks_unit_key,4);
      _tcscpy (ks_unit_key,  _T("unit_01"));  
      ads_mode_tile(cpkt->dialog, ks_unit_key,4);
}
/**************************************************************************/
 void   CALLB  unit_02  (ads_callback_packet  *cpkt)
{
      unit_sw   =  _T('2');  
      ads_mode_tile(cpkt->dialog, ks_unit_key,4);
      _tcscpy (ks_unit_key,  _T("unit_02"));  
      ads_mode_tile(cpkt->dialog, ks_unit_key,4);

 }
/***************************************************************************/

 //-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void  check_isrt_unit_tmp_dat(void)
{
      struct  ulinelist *TMP2;
      int I,  A, i;
	  char AAA[15]={0};
	  char AA[15]={0};

      TMP2    =   LINE_HEAD2;
      A       =   UPD_LIST_NO  +  1;

      for(I=0; I < A ; I++)
         {
           if ( I ==  UPD_LIST_NO)
              {
                _tcscpy(ADD_ITEM,  CA2T(TMP2->LINE_DATA));
                break;
              }
            TMP2   =  TMP2->next;
          }
     UPD_LIST_NO1  =  0;
     TMP2 = LINE_HEAD1;

     while (TMP2 != NULL)
      { 
		 strncpy(AA, TMP2->LINE_DATA, 15);
         i   =  14;
         while (isspace(*(AA + i--)));
         i = i+2;
         strncpy(AAA, " ", 15);
         strncpy(AAA, AA, i);
         strcat(AAA, "\0") ;
         if (stricmp(CT2A(ADD_ITEM), AAA) == 0)
            {
              disp_warning();
              return;
            }
           TMP2 = TMP2->next;
           UPD_LIST_NO1  = (short)(UPD_LIST_NO1  +  1);
      }
      isrt_yes  =  1;
}

/*******************************************************************/
void  disp_warning()
{
 if(ads_new_dialog(_T("unit_yn"),dcl_id,NULLCB,&hdlg1) != RTNORM)   
   //_MSGTable(815);
	//ads_printf(MsgBUF/*"Unable to initialize dialogue box "*/);
	ads_printf(_T("\n<*ERROR*> 대화상자를 초기화 할 수 없습니다."));  
   ads_action_tile(hdlg1,_T("yes"),accept_OK3);  
   ads_action_tile(hdlg1,_T("no"),cancel_NO3);  
   ads_start_dialog(hdlg1,&dbstatus);
   return;
}
/*******************************************************************/
 void  CALLB  accept_OK3(ads_callback_packet  *cpkt)
{
 int i;
 struct  ulinelist *TMP2,  *PREV_LINE;

 isrt_yes  =  1;
 TMP2 = LINE_HEAD1;

  while  (TMP2  !=  NULL)
   {
    if (UPD_LIST_NO1  ==  0)
            {
                 LINE_HEAD1  =  TMP2-> next ;
                 break;
            }
          else
            {
     for  ( i=0; i < UPD_LIST_NO1 ; i++)
                    {
          if ( i == (UPD_LIST_NO1 - 1) )
                            {
                                  PREV_LINE =  TMP2;
                            }
                          TMP2 =       TMP2->next;
                    }
                  PREV_LINE->next  =  TMP2->next;
                  break;
            }
   }
ads_done_dialog(cpkt -> dialog,DLGOK);
}
/****************************************************************************/
 void  CALLB  cancel_NO3(ads_callback_packet  *cpkt)
{
   isrt_yes  =  0;
   ads_done_dialog(cpkt -> dialog,DLGOK);
}
/*****************************************************************************/

 //-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void compute_area(void)
{
      struct  ulinelist *TMP2,*NEW;
      struct  pt_list *TMP,*OLD;
      struct  resbuf   Tarea;
      int result;
      ads_point  pt1,pt2;
      double  REAL_AREA,  REAL_PUNG;
      int rc;

	  struct  ulinelist  *TMP_OLD = NULL;
	  int i;
      TCHAR kw[20];
	  ads_initget(0,_T("Point Boundary"));
	  rc = ads_getkword(_T("\n좌표 입력(P)/<경계선 추출(B)>: "),kw);
	  if(rc == RTNONE)
	  {
		  _tcscpy(kw,_T("Boundary"));
		  rc = RTNORM;
	  }
	  if(rc != RTNORM) return;

	  if(_tcsicmp(kw,_T("Point")) == 0)
	  {     
		  set_var_int(_T("BLIPMODE"), 1);
		  set_var_int(_T("OSMODE"),33);

		  if ((result = GetPoint(NULL,_T("\n시작점: "),pt1)) !=RTNORM)
			  return;

		  PT_HEAD         =  ptAlloc();
		  Cpoint(PT_HEAD->pt,pt1);
		  OLD             =  PT_HEAD;

		  while((result   =   GetPoint(NULL,_T("\n다음점: "),pt2)) ==RTNORM)
		  {
			  TMP         =  ptAlloc();
			  Cpoint(TMP->pt,pt2);
			  OLD->next   =  TMP;
			  OLD         =  TMP;
		  }

		  OLD->next    =   NULL;
		  TMP          =   PT_HEAD;

		  set_var_int(_T("OSMODE"),0);
		  ads_command(RTSTR, _T("area"),RTNONE);
		  while (TMP  !=  NULL)
		  { ads_command (RTPOINT,TMP->pt,RTNONE);
		  TMP  =  TMP-> next;
		  }
		  ads_command(RTSTR, _T(""),RTNONE);
		  free(PT_HEAD);
		  free(TMP);
	  }
	  else if(_tcsicmp(kw,_T("Boundary")) == 0)
	  {
		  if ((result = GetPoint(NULL,_T("\n내부점 입력: "),pt1)) !=RTNORM)
			  return;
		  ads_command(RTSTR,_T("-boundary"),RTPOINT,pt1,RTSTR,_T(""),0);
		  ads_command(RTSTR,_T("area"),RTSTR,_T("o"),RTSTR,_T("l"),0);
		  ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0);
	  }

      ads_getvar(_T("AREA"), &Tarea);
      REAL_AREA   = Tarea.resval.rreal / 1000000.0 ;
      REAL_PUNG   = REAL_AREA / 3.3058;
	  char BUF[80]={0};
	  sprintf(BUF, "%s\t.2f%\t.2%f", ADD_ITEM, REAL_AREA, REAL_PUNG);

	  char add_sw, Tmp[_MAX_PATH]={0}, Tmp1[_MAX_PATH]={0};
	  // Eun Code --------- start
      if(F_area == 1)		// user picked "<< Area"
	  {
		  if(F_area == 1)
		  {
			if(LINE_HEAD1 == NULL)	return;
			TMP_OLD = LINE_HEAD1;

			for(i=0;i<UPD_LIST_NO1;i++)
			{
				TMP_OLD = TMP_OLD->next;
			}

			strcpy(Tmp, TMP_OLD->LINE_DATA);
			strcpy(Tmp1, strtok(Tmp, "\t"));

			sprintf(TMP_OLD->LINE_DATA, "%s\t%.2f\t%.2f\0", Tmp1, REAL_AREA, REAL_PUNG);

			TCHAR szBuf[_MAX_PATH]={0};
			_stprintf(szBuf, _T("%s"), acpxDataLocation(8));
			_tcscat(szBuf, _T("\\unit_tmp.dat"));
			FILE *fp=NULL;
			if ((fp = _tfopen(szBuf, _T("w"))) == NULL)
			{
				ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수 없습니다."));
				return;
			}
  
			TMP_OLD = LINE_HEAD1;
			while (TMP_OLD != NULL)
			{
				fprintf(fp, "%s\n", TMP_OLD->LINE_DATA);
				TMP_OLD = TMP_OLD->next;
			}
			fclose(fp);
			UPD();
		}
	}
	else
	{
		NEW  =  updlineAlloc();
		strcpy(NEW->LINE_DATA, BUF);
		NEW->next    =  NULL;
		TMP2         =  LINE_HEAD1;
		add_sw       =  '0';
		while( TMP2 != NULL)
		{ 
			add_sw = '1';
			if(TMP2->next ==  NULL) 
				break;
			TMP2  =  TMP2->next;
		}
		if (add_sw  ==  '0')
			LINE_HEAD1   =  NEW;
		else                 
			TMP2->next  =  NEW;
	}
	// Eun Code --------- end
	
}

/***********************************************************************/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void   draw_box(void)
{
	struct  ulinelist *TMP;
	int       FFF;    //,i;
	double k_s_row,k_lsc,k_s_col,k_s_size, AREA2,AREA3,AREA22=0.0,AREA33=0.0;
	ads_point k_un_pt,dr_pt1,l_pt2,l_pt3,l_pt4,ins_pnt,
		k_c_pt, k_r_pt,k_m_pt,k_m_pt2,respt, basept;
	ads_name  Ename;
	ads_name upd_ename, ptename;

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지, 유니코드 지원..
	TCHAR BUF1[15]={0}, BUF2[7]={0}, BUF3[9]={0}, BBUF2[7]={0}, BBUF3[9]={0}, AA[50]={0};	     
	TCHAR title0[30]={0}, title1[30]={0}, title2[30]={0}, title3[30]={0};

	{
		TCHAR szBuf[_MAX_PATH]={0};
		FILE *fp=NULL;
		_stprintf(szBuf, _T("%s\\upd.dat"), acpxDataLocation(8));
		if ( (fp = _tfopen(szBuf, _T("rt"))) == NULL )  
		{
			ads_printf(_T("\n<*ERROR*> '%s' 파일을 찾을 수 없습니다."), szBuf);
			return;
		}

		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지, 유니코드 지원..
		char szTitle0[30]={0}, szTitle1[30]={0}, szTitle2[30]={0}, szTitle3[30]={0};
		fgets(szTitle0, 100, fp);
		fgets(szTitle1, 100, fp);  
		fgets(szTitle2, 100, fp);  
		fgets(szTitle3, 100, fp);
		_tcscpy(title0, CA2T(str_trim(szTitle0)));
		_tcscpy(title1, CA2T(str_trim(szTitle1)));
		_tcscpy(title2, CA2T(str_trim(szTitle2)));
		_tcscpy(title3, CA2T(str_trim(szTitle3)));
		fclose(fp);
	}

	Make_Clayer(unit_tlay);

	set_var_int(_T("SNAPMODE"),0);  

	k_lsc     = cu_ltscl.resval.rreal;
	k_s_size  =  kk_un_size     *  k_lsc;
	k_s_row   =  kk_un_row      *  k_lsc;
	k_s_col   =  kk_un_col      *  k_lsc;

	set_var_int(_T("BLIPMODE"), 0);  
	//아무것도 없는 상태에서 다음 코드는 아무런 값도 지닐수가 없다.
	//이후에 만들어진 개체들을 선택할 방법이 없다.
	//해서 가상으로 임의의 점 개체를 만들고 마지막에 이를 삭제한다.
	basept[X] = basept[Y] = basept[Z] = 0.0;
	ads_command(RTSTR, _T("POINT"), RTPOINT, basept, 0);  
	ads_entlast(ptename);
	ads_entlast(upd_ename);

	if(GetPoint(NULL,_T("\n기준점: "),k_un_pt)  != RTNORM) return;  
	ads_point_set(k_un_pt, basept);
	ads_polar   (k_un_pt, DTR(90), (k_lsc  *  1.5),dr_pt1);
	ads_polar   (dr_pt1,  0          , k_s_size,       l_pt2 );
	ads_polar   (l_pt2  , DTR(90), k_s_size,       l_pt3 );
	ads_polar   (l_pt3  , DTR(180),k_s_size,       l_pt4 );
	ads_command(RTSTR,_T("solid"),RTPOINT,dr_pt1,RTPOINT,l_pt2,  
		RTPOINT,l_pt4,RTPOINT,l_pt3,RTSTR,_T(""),RTNONE);  

	ads_polar   (l_pt2  , 0          , k_s_size,    ins_pnt  );

	com_rtstart(0, 0, 0, k_s_size, 0, 0);

	ads_command(RTSTR, _T("text"), RTPOINT, ins_pnt, RTSTR_R, s4,  
		RTSTR, _T("0"), RTSTR, title0,  RTNONE);  
	com_rtsend();

	TMP    =  LINE_HEAD1;
	FFF    =  0;

	while( TMP  != NULL)
	{ 
		FFF     =   FFF  +  1;
		if(TMP->next ==  NULL)	break;
		TMP  =  TMP->next;
	}

	ads_polar   (k_un_pt, 0          ,(k_s_col * 3), k_c_pt);
	ads_polar   (k_un_pt, DTR(270),((FFF+3)* k_s_row),k_r_pt);
	Make_Clayer(unit_slay);
	ads_command(RTSTR,_T("line"), RTPOINT,k_un_pt,RTPOINT,k_c_pt,RTSTR,_T(""),RTNONE);  
	ads_entlast(Ename);

	// Eun code -------------------- 98.2.12
	{
		TCHAR tmp1[20]={0}, tmp2[20]={0}, tmp3[20]={0};
		_stprintf(tmp1, _T("%d"), FFF+4);
		_stprintf(tmp2, _T("%f"), -k_s_row);	//-- by iknow... 2006.6.12 --// gcvt -> _stprintf
		_stprintf(tmp3, _T("%f"), k_s_col);	//-- by iknow... 2006.6.12 --// gcvt -> _stprintf

		ads_command(RTSTR,_T("array"), RTENAME, Ename, RTSTR,_T(""), RTSTR,_T("r"),
			RTSTR, tmp1, RTSTR, _T("1"), RTSTR, tmp2, RTNONE);
		ads_command(RTSTR,_T("line"), RTPOINT, k_un_pt, RTPOINT, k_r_pt, RTSTR,_T(""), RTNONE);
		ads_entlast(Ename);
		ads_command(RTSTR, _T("array"), RTENAME, Ename, RTSTR, _T(""),
			RTSTR, _T("r"), RTSTR,_T("1"), RTSTR,_T("4"), RTSTR, tmp3, RTNONE);
	}

	Make_Clayer(unit_tlay);

	Cpoint(k_m_pt, k_un_pt);
	k_mid(k_m_pt,k_s_col,k_s_row,respt);
	Cpoint(k_m_pt, respt);

	com_rtstart(0, 0, 0, k_s_size, (k_s_size * 0.5), 0);
	ads_command(RTSTR, _T("text"), RTSTR,_T("m"), RTPOINT, k_m_pt, RTSTR_R, s4, 
		RTSTR, _T("0"), RTSTR, title1, RTNONE); 
	ads_polar   (k_m_pt, 0, k_s_col,k_m_pt);
	ads_command(RTSTR,_T("text"), RTSTR,_T("mr"),RTPOINT,k_m_pt,RTSTR_R ,s4, 
		RTSTR,_T("0"),    RTSTR  ,_T("M"),RTNONE); 
	ads_polar   (k_m_pt, 0, (k_s_size * 0.5),k_m_pt);
	ads_command(RTSTR,_T("text"), RTPOINT, k_m_pt, RTSTR_R ,s5, 
		RTSTR,_T(""), RTSTR, _T("2"),RTNONE); 
	ads_polar   (k_m_pt, 0, k_s_col,k_m_pt);
	ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,k_m_pt,RTSTR_R ,s4, 
		RTSTR,_T("0"), RTSTR, title2,RTNONE); 
	com_rtsend();

	ads_polar   (k_un_pt, DTR(270), k_s_row,k_m_pt);
	k_mid(k_m_pt,k_s_col,k_s_row,respt);
	Cpoint(k_m_pt2, respt);

	TMP    =  LINE_HEAD1;

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	while( TMP  != NULL)
	{
		int len=0;
		_tcscpy(AA, CA2T(TMP->LINE_DATA));
		_tcscpy(AA, _tcstok(AA, _T("\t")));

		if(AA == NULL)	
			_tcscpy(BUF1, _T(""));
		else
			_tcscpy(BUF1, AA);

		TCHAR* pTkn = NULL;		//-- by iknow... 2003.06.09 --// 이것두 탭으로 구분... + 예외처리.           
		if ((pTkn=_tcstok(NULL, _T("\t")))!=NULL) { 
			_tcscpy(BUF2, pTkn); 
		}
		if ((pTkn=_tcstok(NULL, _T("\t")))!=NULL) { 
			_tcscpy(BUF3, pTkn); 
		}
		AREA2 = _tstof(BUF2);
		AREA3 = _tstof(BUF3);

		_stprintf(BUF2, _T("%7.2f"), AREA2); 
		_stprintf(BUF3, _T("%9.2f"), AREA3); 
		AREA22     =   AREA22 +  AREA2;
		AREA33     =   AREA33 +  AREA3;

		com_rtstart(0, 0, 0, k_s_size, 0, 0);
		ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,k_m_pt2, RTSTR_R ,s4,  
			RTSTR,_T("0"), RTSTR, BUF1,RTNONE);  
		ads_polar   (k_m_pt2,0, (k_s_col * 1.3),k_m_pt);
		ads_command(RTSTR,_T("text"), RTSTR,_T("mr"),RTPOINT,k_m_pt, RTSTR_R ,s4,  
			RTSTR,_T("0"), RTSTR, BUF2, RTNONE);  
		ads_polar   (k_m_pt,0, k_s_col,k_m_pt);
		ads_command(RTSTR,_T("text"), RTSTR,_T("mr"),RTPOINT,k_m_pt,RTSTR_R ,s4,  
			RTSTR,_T("0"), RTSTR, BUF3, RTNONE);  
		com_rtsend();

		ads_polar   (k_m_pt2, DTR(270), k_s_row, k_m_pt2);

		if(TMP->next ==  NULL) break;
		TMP  =  TMP->next;
	}
	ads_polar(k_m_pt2,DTR(270), k_s_row,k_m_pt2);
	_stprintf(BBUF2, _T("%7.2f"), AREA22);
	_stprintf(BBUF3, _T("%9.2f"), AREA33);

	com_rtstart(0, 0, 0, k_s_size, 0, 0);
	ads_command(RTSTR, _T("text"), RTSTR,_T("m"),RTPOINT,k_m_pt2,RTSTR_R ,s4, 
		RTSTR,_T("0"), RTSTR, title3,RTNONE); 
	ads_polar   (k_m_pt2,0, (k_s_col * 1.3),k_m_pt);
	ads_command(RTSTR, _T("text"), RTSTR,_T("mr"),RTPOINT,k_m_pt,RTSTR_R ,s4, 
		RTSTR,_T("0"), RTSTR, BBUF2,RTNONE); 
	ads_polar   (k_m_pt,0, k_s_col,k_m_pt);
	ads_command(RTSTR, _T("text"), RTSTR,_T("mr"),RTPOINT,k_m_pt,RTSTR_R ,s4, 
		RTSTR,_T("0"), RTSTR, BBUF3,RTNONE); 
	com_rtsend();

	sel_ename(upd_ename);
	set_var_int(_T("orthomode"), 0); 

	//임의로 만든 점 삭제....
	ads_entdel(ptename);
	///////////////////////////
	ads_point_set(basept, __basept);
	ComUtilDrag(sename, 0, 1);	
}


/******************************************************************/

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void   draw_box2(void)
{
      struct  ulinelist *TMP2;
      struct  pt_list *TMP,*OLD;
      struct  resbuf   Tarea;
      int       FFF,i,result;

	  //-- by iknow... 2006.6.19 --// ads_command 에서 CA2T 매크로 사용 문제로..  유니코드 지정..
	  TCHAR lst2_item[15]={0},AREA[7]={0}, PUNG[7]={0};
      double k_s_row, k_lsc, k_s_col,k_s_size,REAL_AREA,  REAL_PUNG;
      ads_point pt1,pt2,pt3,pt4,pt5,pt6,pt7,pt8,k_m_pt,respt;

      TMP2  =       LINE_HEAD2;
      FFF         =   UPD_LIST_NO   +  1;

      for(i=0; i < FFF ; i++)
       {
         if ( i ==  UPD_LIST_NO)
          {
           _tcscpy(lst2_item, CA2T(TMP2->LINE_DATA));
           break;
          }
           TMP2   =  TMP2->next;
         }

	  TCHAR kw[10]={0};
	  ads_initget(0,_T("Point Boundary"));
	  int rc = ads_getkword(_T("\n좌표 입력(P)/<경계선 추출(B)>: "),kw);
	  if(rc == RTNONE){
		  _tcscpy(kw,_T("Boundary"));
		  rc = RTNORM;
	  }
	  if(rc != RTNORM) return;

	  if(_tcsicmp(kw,_T("Point")) == 0)
	  {

		  set_var_int(_T("BLIPMODE"), 1);
		  set_var_int(_T("OSMODE"),33);

		  if ((result = GetPoint(NULL,_T("\n시작점: "),pt1)) !=RTNORM)
			  return;

		  PT_HEAD         =  ptAlloc();
		  Cpoint(PT_HEAD->pt,pt1);
		  OLD             =  PT_HEAD;

		  while((result   =   GetPoint(NULL,_T("\n다음점: "),pt2)) ==RTNORM)
		  {
			  TMP         =  ptAlloc();
			  Cpoint(TMP->pt,pt2);
			  OLD->next   =  TMP;
			  OLD         =  TMP;
		  }

		  OLD->next    =   NULL;
		  TMP          =   PT_HEAD;

		  set_var_int(_T("OSMODE"),0);
		  ads_command(RTSTR, _T("area"),RTNONE);
		  while (TMP  !=  NULL)
		  { ads_command (RTPOINT,TMP->pt,RTNONE);
		  TMP  =  TMP-> next;
		  }
		  ads_command(RTSTR, _T(""),RTNONE);
		  free(PT_HEAD);
		  free(TMP);
	  }
	  else if(_tcsicmp(kw,_T("Boundary")) == 0)
	  {
		  if ((result = GetPoint(NULL,_T("\n내부점 입력: "),pt1)) !=RTNORM) 
			  return;
		  ads_command(RTSTR,_T("-boundary"),RTPOINT,pt1,RTSTR,_T(""),0); 
		  ads_command(RTSTR,_T("area"),RTSTR,_T("o"),RTSTR,_T("l"),0);
		  ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0);
	  }
	  else
		  return;

	  ads_getvar(_T("AREA"), &Tarea);
      REAL_AREA   = Tarea.resval.rreal/ 1000000.0 ;
      REAL_PUNG   = REAL_AREA / 3.3058;

      set_var_int(_T("SNAPMODE"),0);
      k_lsc     = cu_ltscl.resval.rreal;
      k_s_size  =  kk_un_size     *  k_lsc;
      k_s_row   =  kk_un_row      *  k_lsc;
      k_s_col   =  kk_un_col      *  k_lsc;
	  
	  set_var_int(_T("BLIPMODE"), 0);
	  if(GetPoint(NULL,_T("\n기준점: "),pt1)  != RTNORM)	return;

     ads_polar   (pt1, 0,(k_s_col * 2), pt2);
     ads_polar   (pt1, DTR(270),k_s_row,pt3);
     ads_polar   (pt3, 0,(k_s_col * 2), pt4);
     ads_polar   (pt3, DTR(270),k_s_row,pt6);
     ads_polar   (pt6, 0,(k_s_col * 2), pt8);
     ads_polar   (pt3, 0,k_s_col , pt5);
     ads_polar   (pt5, DTR(270),k_s_row,pt7);

     Make_Clayer(unit_slay);

     ads_command(RTSTR,_T("line"), RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),RTNONE);
     ads_command(RTSTR,_T("line"), RTPOINT,pt1,RTPOINT,pt3,RTSTR,_T(""),RTNONE);
     ads_command(RTSTR,_T("line"), RTPOINT,pt3,RTPOINT,pt4,RTSTR,_T(""),RTNONE);
     ads_command(RTSTR,_T("line"), RTPOINT,pt3,RTPOINT,pt6,RTSTR,_T(""),RTNONE);
     ads_command(RTSTR,_T("line"), RTPOINT,pt6,RTPOINT,pt8,RTSTR,_T(""),RTNONE);
     ads_command(RTSTR,_T("line"), RTPOINT,pt5,RTPOINT,pt7,RTSTR,_T(""),RTNONE);
     ads_command(RTSTR,_T("line"), RTPOINT,pt2,RTPOINT,pt8,RTSTR,_T(""),RTNONE);

     Cpoint(k_m_pt, pt1);
     k_mid(k_m_pt,(k_s_col*2), k_s_row,respt);
     Cpoint(k_m_pt, respt);

     Make_Clayer(unit_tlay);
	 
	 com_rtstart(0, 0, 0, k_s_size, 0, 0);
     ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,k_m_pt,RTSTR_R ,s4,
                 RTSTR,_T("0"), RTSTR, lst2_item, RTNONE);
	 com_rtsend();

	 Cpoint(k_m_pt, pt3);
     k_mid(k_m_pt,k_s_col, k_s_row,respt);
     Cpoint(k_m_pt, respt);

     _stprintf(AREA, _T("%7.2f"), REAL_AREA);
     _stprintf(PUNG, _T("%7.2f"), REAL_PUNG);

	 com_rtstart(0, 0, 0, k_s_size, 0, 0);
     ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,k_m_pt,RTSTR_R ,s4,
                 RTSTR,_T("0"), RTSTR, AREA, RTNONE);
     Cpoint(k_m_pt, pt5);
     k_mid(k_m_pt,k_s_col, k_s_row,respt);
     Cpoint(k_m_pt, respt);
 
     ads_command(RTSTR,_T("text"), RTSTR,_T("m"),RTPOINT,k_m_pt,RTSTR_R ,s4,
                RTSTR,_T("0"), RTSTR, PUNG, RTNONE);
     com_rtsend();

}
/****************************************************************/
void k_mid(ads_point pt,double col,double row,ads_point respt)
{                                                                                
                   
    ads_polar(pt,0,(col/2.0),pt);
    ads_polar(pt,DTR(270),(row/2.0),pt);
    Cpoint(respt,pt);
}

/**********************************************************************/
void upd_ACCEPT_OK()
{
	FILE   *fp;
	struct   ulinelist *TMP2;

	set_var_char(_T("textstyle"),_UPD_TSTYLE);
	if ((unit_sw == _T('1')))
	{
		draw_box();
		Flag  =  FALSE;
	}

	if ((unit_sw == _T('2')))
	{
		FT       =  0;
		unit_sw  =  _T('1');
		draw_box2();
		Flag  =  FALSE;
	}

	if (FT  == 2)
	{  FT  = 0 ;
	check_isrt_unit_tmp_dat();
	if (isrt_yes       == 1)
	{ isrt_yes      =  0;
	compute_area();
	}
	}

	TCHAR TMP[_MAX_PATH]={0};
	_stprintf(TMP, _T("%s"), acpxDataLocation(8));
	if (TMP[0])
	{
		if (TMP[_tcslen(TMP) - 1] != _T('\\'))
			_tcscat(TMP, _T("\\"));
	}
	_tcscat(TMP, _T("\\unit_tmp.dat"));
	if ((fp = _tfopen(TMP, _T("w"))) == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 'UNIT_TMP.DAT' 파일을 열 수 없습니다.")); 
		return;
	}

	TMP2 = LINE_HEAD1;

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	while (TMP2 != NULL)
	{
		fprintf(fp, "%s\n", TMP2->LINE_DATA);
		TMP2 = TMP2->next;
	}
	fclose(fp);


	TCHAR TMP1[_MAX_PATH]={0};
	_stprintf(TMP1, _T("%s"), acpxDataLocation(8));
	if (TMP1[0])
	{
		if (TMP1[_tcslen(TMP1) - 1] != _T('\\'))
			_tcscat(TMP1, _T("\\"));
	}
	_tcscat(TMP1, _T("\\unit.dat"));
	if ((fp = _tfopen(TMP1, _T("w"))) == NULL)
	{
		ads_printf(_T("\n<*ERROR*> 'UNIT.DAT' 파일을 열 수 없습니다."));  
		fclose(fp);
		return;
	}
	TMP2 = LINE_HEAD2;

	//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	while (TMP2 != NULL)
	{
		fprintf(fp, "%s\n", TMP2->LINE_DATA);
		TMP2 = TMP2->next;
	}
	fclose(fp);
}

/*****************************************************************/


void sel_ename(ads_name bename)			// added by iknow - 2003/01/07
{
  ads_ssadd(NULL,NULL,sename);
  while (ads_entnext(bename,bename) == RTNORM)
     ads_ssadd(bename,sename,sename);
}

struct  pt_list  *ptAlloc(void)
{
  return (( struct  pt_list *) malloc(sizeof(struct pt_list)));
}
