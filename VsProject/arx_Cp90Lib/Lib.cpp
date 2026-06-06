#include "stdafx.h"
//#include "rxLib.h" // blocked by lado
//#include "Part 1\WallOpenCFG.h"
//#include "Part 1\WallOpenDlg.h"

/*----- Header file define -----*/
//#include "header.h"
#include "io.h" // added by lado
#include "math.h"
#include "dbmain.h"
#include "adslib.h"
#include "adsdlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpMacro.h"
//#include "common.h"
//#include "extdxfLib.h"
//#include "cvar.h"
//#include "CpVersion.h"
//#include "swlock.h"


//#include "81.h"
#include "lib.h"


ads_point bkin_pt;
ads_real bkin_ang;
int ang_chk;
ads_point lm_base_pt;
int libcolor;
TCHAR OptionMessage[2]=_T("0");  
double  wot_o_wid = 0.0;
int WID_WOT_Flag=0;	// WID : 1, WOT : 0, LM : 2
TCHAR libmsgof[3]=_T("0\0");  

void bkin (TCHAR bdir[20], TCHAR bname[50], int flag, TCHAR lcode[20]);  
void CheckLibFile(TCHAR* pszFile);  
void str_cpy(TCHAR *str,TCHAR data[]);  
extern int WOT();


//--------------------------------------------------------------------------------//

//extern CWallOpenCFG* m_pWallOpenCFG;
//extern BOOL InitWallOpenCFG();
struct ReadTable *Tmalloc(void);
//int m_nDoorWindowWallOpen = 0;

int CallWallOpenDlg(int nWidth, bool bPlan);

void LIB_Main()
{
	LIB(0,0);
}

//***********************    COMMAND C:lib  START ***********************/
int LIB(int list_no, int libmode_no)
{
    ads_printf(_T("\nBlock Library"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return RTERROR;
	}

	wot_o_wid = 0.0;
	WID_WOT_Flag = 2;  // WID_WOT_Flag ==> WID : 1, WOT : 0, LM : 2

	ii_list_no=list_no, ii_libmode_no=libmode_no;	// modify by iknow - 2003/1/28
	mode_no = libmode_no;
    lib_size=(TCHAR *)malloc(2000);
    if(lib_size==NULL){
             _tprintf(_T("Not enough memory!\n"));   
                 return RTERROR;
    }
    memset(lib_size,_T('\0'),1999);   
    Lib_FilNavn=(TCHAR *)malloc(2000);   
        if(Lib_FilNavn==NULL){
            _tprintf(_T("Not enough memory!\n"));   
                return RTERROR;
        }
    memset(Lib_FilNavn,_T('\0'),1999);  
    

	TCHAR str[_MAX_PATH];  
	SearchDCLPath(_T("LIBR.DCL"), str);  
	if (ads_load_dialog(str, &libr_dclid) != RTNORM) {	// modify by iknow - 2003/01/07
//	if (ads_load_dialog(SearchDCLPath("LIBR.DCL"),  &libr_dclid) != RTNORM) {
//	int rc = ads_load_dialog("LIBR.DCL",  &libr_dclid);
//	if (rc != RTNORM) {
       free(lib_size);
       free(Lib_FilNavn);
       return RTERROR;
    }
    
	if (ads_new_dialog(_T("libr"), libr_dclid, (CLIENTFUNC)0, &hdlg) != RTNORM) {  
       free(lib_size);
       free(Lib_FilNavn);
       ads_unload_dialog(libr_dclid);
       return RTERROR;
    }
    switch(list_no)
    {
      case 0 : liblist = form_list;
               _tcscpy(main_ch,_T("FORM"));  
               _tcscpy(ltype,_T("FORM"));  
               _tcscpy(llay,_T("C29"));  
               break;
      case 1 : liblist = door_list;
               _tcscpy(main_ch,_T("DOOR"));  
               _tcscpy(ltype,_T("DOOR"));  
               _tcscpy(llay,_T("C07"));  
               break;
      case 2 : liblist = window_list;
               _tcscpy(main_ch,_T("WIND"));  
               _tcscpy(ltype,_T("WIND"));  
               _tcscpy(llay,_T("C08"));  
               break;
      case 3 : liblist = furn_list;
               _tcscpy(main_ch,_T("FURN"));  
               _tcscpy(ltype,_T("FURN"));  
               _tcscpy(llay,_T("C10"));  
               break;
      case 4 : liblist = kitc_list;
               _tcscpy(main_ch,_T("KITC"));  
               _tcscpy(ltype,_T("KITC"));  
               _tcscpy(llay,_T("C10"));  
               break;
      case 5 : liblist = wash_list;
               _tcscpy(main_ch,_T("TOIL"));  
               _tcscpy(ltype,_T("TOIL"));  
               _tcscpy(llay,_T("C11"));  
               break;
      case 6 : liblist = ele_list;
               _tcscpy(main_ch,_T("CORE"));  
               _tcscpy(ltype,_T("CORE"));  
               _tcscpy(llay,_T("C15"));  
               break;
      case 7 : liblist = sym_list;
               _tcscpy(main_ch,_T("SYMB"));  
               _tcscpy(ltype,_T("SYMB"));  
               _tcscpy(llay,_T("C20"));  
               break;
      case 8 : liblist = car_list;
               _tcscpy(main_ch,_T("CAR"));  
               _tcscpy(ltype,_T("ETC"));  
               _tcscpy(llay,_T("C25"));  
               break;
      case 9 : liblist = tree_list;
               _tcscpy(main_ch,_T("TREE"));  
               _tcscpy(ltype,_T("ETC"));  
               _tcscpy(llay,_T("C25"));  
               break;
      case 10 : liblist = man_list;
                _tcscpy(main_ch,_T("MAN"));  
                _tcscpy(ltype,_T("ETC"));  
                _tcscpy(llay,_T("C25"));  
                break;
      default : free(lib_size);
                free(Lib_FilNavn);
                ads_unload_dialog(libr_dclid);
                return RTNORM;
    }
    blist_dfs();
    ads_unload_dialog(libr_dclid);

    if (libr_simple != NULL) free(libr_simple);
    if (libr_detail != NULL) free(libr_detail);
    if (tree_D != NULL) free(tree_D);
    free(lib_size);
    free(Lib_FilNavn);
    if (libr_insert_key == 4) {
		ads_command(RTSTR,_T("_.undo"), RTSTR, _T("_group"), RTNONE);  
		libr_insert_block(); // 'insert block' main function (calls 'bkin')
		ads_command(RTSTR, _T("_.undo"), RTSTR, _T("_end"), RTNONE);  
	}
    //ads_retvoid();
    return RTNORM;
}

//*********************    BLIST_DFS() : READ DATA  ********************/
int blist_dfs()
{
    LIB_read_data(main_ch,mode_no); // libr.dat에서 data 읽어와서 
    lib_disp();
    if (libr_simple == NULL) {
       dwg_disp(libr_detail); // block 도면 slide 보여주기...
       ads_set_tile(hdlg, _T("libr_tit"), _T("[Detail Size]"));  
       }
    else if (libr_detail == NULL) {
          dwg_disp(libr_simple);
          ads_set_tile(hdlg, _T("libr_tit"), _T("[Simple Size]"));  
          }
    else {
        if (libr_simdet==0){
            ads_getvar(_T("DIMSCALE"),  &cu_dsc);  
	        if (cu_dsc.resval.rreal >= 51) libr_simdet=1;  //-- simple
            else                           libr_simdet=2;  //-- detail
            }
        if (libr_simdet==1){  //--- simple mode 
            dwg_disp(libr_simple);
            ads_set_tile(hdlg, _T("libr_tit"), _T("[Simple Size]"));  
            }
        else if (libr_simdet==2){  //--- detail mode 
            dwg_disp(libr_detail);
            ads_set_tile(hdlg, _T("libr_tit"), _T("[Detail Size]"));  
            }
        }
    ads_start_dialog(hdlg, &librstatus);
    return RTNORM;
}

struct ReadTable *Tmalloc(void)
{
    return((struct ReadTable *)malloc(sizeof(struct ReadTable)));
}

/****************************  READ_DATA ***************************/
void LIB_read_data(TCHAR *mode_ch,int mode_no)  
{
    struct ReadTable *sim_head=NULL, *sim_old=NULL;
    struct ReadTable *det_head=NULL, *det_old=NULL;
    struct ReadTable *treeD_head=NULL, *treeD_old=NULL;
    TCHAR   read_fild[260]=_T("\0"),   main_txt[260]=_T("\0"),  mode_txt[260]=_T("\0"),   libp[_MAX_PATH]; //,*tmp_env    
    int loop_main = 1;
    FILE *fp;

    libr_simple = NULL;
    libr_detail = NULL;
    tree_D = NULL;
    ads_mode_tile(hdlg, _T("simple"), MODE_DISABLE);  
    ads_mode_tile(hdlg, _T("detail"), MODE_DISABLE);  
    ads_mode_tile(hdlg, _T("treeD"), MODE_DISABLE);  
    _stprintf(main_txt, _T("[%s]\0"), mode_ch);  
	_stprintf(mode_txt, _T("{%s}\0"), *(liblist+mode_no));  
    //sprintf(libp, "%s", acpxDataLocation());
    //strcat(libp,"\\Info\\libr.dat");
	// begin-lado
	_stprintf(libp, _T("%s"), acpxLocation(9));  
	_tcscat(libp, _T("\\libr.dat"));  
	// end-lado 
    if ((fp = _tfopen(libp, _T("r"))) == NULL) {  
        return;
    }
    while (loop_main) {
        _fgetts(read_fild, 80, fp);  
		read_fild[_tcslen(read_fild) - 1] = _T('\0');  
		if (_tcsicmp(read_fild, main_txt) == 0) {  
            loop_main = 0;
        }
    }
    loop_main = 1;
    while (loop_main) {
        _fgetts(read_fild, 80, fp);
        read_fild[_tcslen(read_fild) - 1] = _T('\0');  
        if (_tcsicmp(read_fild, mode_txt) == 0) {  
            loop_main = 0; 
        }
    }

//컴컴컴컴컴컴컴컴컴쬡 simple read      컴컴컴컴컴컴컴컴컴컴컴//
    _fgetts(read_fild, 80, fp);  
    _fgetts(read_fild, 80, fp);  
    read_fild[_tcslen(read_fild) - 1] = _T('\0');  
    if (ads_wcmatch(read_fild, _T("<*>")) != RTNORM)  
    {
       if(libr_simple == NULL)
       {
          libr_simple = Tmalloc();
          
		  _tcsncpy(libr_simple->Read_Dist, read_fild, 6);  
		  libr_simple->Read_Dist[6] = _T('\0');  
          _tcsncpy(libr_simple->Read_Size, read_fild+6, 14);  
		  libr_simple->Read_Size[14] = _T('\0');  
          _tcsncpy(libr_simple->Read_Dwg, read_fild+20, 13);  
		  libr_simple->Read_Dwg[13] = _T('\0');  
       }
       sim_old = libr_simple;
       while (1)  {
           _fgetts(read_fild, 80, fp);  
           if(feof(fp)) break;
           read_fild[_tcslen(read_fild) - 1] = _T('\0');  
           if (ads_wcmatch(read_fild, _T("<*>")) == RTNORM) break;  
           sim_head = Tmalloc();
          
		  _tcsncpy(sim_head->Read_Dist, read_fild, 6);          
		  sim_head->Read_Dist[6] = _T('\0');  
		  _tcsncpy(sim_head->Read_Size, read_fild+6, 14);  
		  sim_head->Read_Size[14] = _T('\0');  
		  _tcsncpy(sim_head->Read_Dwg, read_fild+20, 13);  
		  sim_head->Read_Dwg[13] = _T('\0');  
          
		  sim_old->pointer = sim_head;
           sim_old = sim_head;
       }
       sim_old->pointer = NULL;
       ads_mode_tile(hdlg, _T("simple"), MODE_ENABLE);  
    }
//컴컴컴컴컴컴컴컴컴쬡 detail read      컴컴컴컴컴컴컴컴컴컴컴//
    _fgetts(read_fild, 80, fp);
    read_fild[_tcslen(read_fild) - 1] = _T('\0');  
    if (ads_wcmatch(read_fild, _T("<*>")) != RTNORM)  
    {
       if(libr_detail == NULL)
       {
           libr_detail = Tmalloc();

          _tcsncpy(libr_detail->Read_Dist, read_fild, 6);  
		  libr_detail->Read_Dist[6] = _T('\0');  
		  _tcsncpy(libr_detail->Read_Size, read_fild+6, 14);  
		  libr_detail->Read_Size[14] = _T('\0');  
		  _tcsncpy(libr_detail->Read_Dwg, read_fild+20, 13);  
		  libr_detail->Read_Dwg[13] = _T('\0');  
       }
       det_old = libr_detail;
       while (1) {
           _fgetts(read_fild, 80, fp);  
           if(feof(fp)) break;
           read_fild[_tcslen(read_fild) - 1] = _T('\0');  
           if (ads_wcmatch(read_fild, _T("<*>")) == RTNORM) break;  
           det_head = Tmalloc();

          _tcsncpy(det_head->Read_Dist, read_fild, 6); 
		  det_head->Read_Dist[6] = _T('\0');  
		  _tcsncpy(det_head->Read_Size, read_fild+6, 14);  
		  det_head->Read_Size[14] = _T('\0');  
		  _tcsncpy(det_head->Read_Dwg, read_fild+20, 13);  
		  det_head->Read_Dwg[13] = _T('\0');  
          
		  det_old->pointer = det_head;
           det_old = det_head;
       }
       det_old->pointer = NULL;
       ads_mode_tile(hdlg, _T("detail"), MODE_ENABLE);  
    }
//컴컴컴컴컴컴컴컴컴쬡 tree_D read      컴컴컴컴컴컴컴컴컴컴컴//
    _fgetts(read_fild, 80, fp);  
    read_fild[_tcslen(read_fild) - 1] = _T('\0');  
	if ((ads_wcmatch(read_fild, _T("{*}")) != RTNORM) &&  
        (ads_wcmatch(read_fild, _T("*`[*")) != RTNORM))  
    {
      if(tree_D == NULL)
      {
          tree_D = Tmalloc();

          _tcsncpy(tree_D->Read_Dist, read_fild, 6);  
		  tree_D->Read_Dist[6] = _T('\0');  
		  _tcsncpy(tree_D->Read_Size, read_fild+6, 14);  
		  tree_D->Read_Size[14] = _T('\0');  
		  _tcsncpy(tree_D->Read_Dwg, read_fild+20, 13);  
		  tree_D->Read_Dwg[13] = _T('\0');  
      }
      treeD_old = tree_D;
      while (1) {
          _fgetts(read_fild, 80, fp);  
          if(feof(fp)) break;
          read_fild[_tcslen(read_fild) - 1] = _T('\0');  
		  if ((ads_wcmatch(read_fild, _T("{*}")) == RTNORM) ||  
              (ads_wcmatch(read_fild, _T("*`[*")) == RTNORM)) break;    
          treeD_head = Tmalloc();
          
		  _tcsncpy(treeD_head->Read_Dist, read_fild, 6);  
		  treeD_head->Read_Dist[6] = _T('\0');  
		  _tcsncpy(treeD_head->Read_Size, read_fild+6, 14);  
		  treeD_head->Read_Size[14] = _T('\0');  
		  _tcsncpy(treeD_head->Read_Dwg, read_fild+20, 13);  
		  treeD_head->Read_Dwg[13] = _T('\0');  
          
		  treeD_old->pointer = treeD_head;
          treeD_old = treeD_head;
      }
      treeD_old->pointer = NULL;
      ads_mode_tile(hdlg, _T("treeD"), MODE_ENABLE);  
    }
    fclose(fp);
}

//********************    STATIC VOID CALLB ????(CPKT)    ************/
void CALLB mode_sel(ads_callback_packet *cpkt)

{
    mode_no = _ttoi(cpkt->value);  
    LIB_read_data(main_ch,mode_no);
    if (libr_simple == NULL) {
       dwg_disp(libr_detail);
       ads_set_tile(hdlg, _T("libr_tit"), _T("[Detail Size]"));  
       }
    else {
       dwg_disp(libr_simple);
       ads_set_tile(hdlg, _T("libr_tit"), _T("[Simple Size]"));  
       }
}
void CALLB libr_list_files(ads_callback_packet *cpkt)

{
    TCHAR total[260];  
    int tmp_no;
    libr_get_no = _ttoi(cpkt->value);  
    tmp_no = libr_get_no;
    _tsplitpath(&Lib_FilNavn[libr_get_no*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[libr_get_no*15]);  
	wot_o_wid=(double)_ttoi(lcode);  
    if ((libr_globpage+1)*15 < tmp_no)
    {
    libr_globpage = tmp_no/16-1;
    lib_vmnynext_cb(cpkt);
    }
    else if (libr_globpage*16 > tmp_no)
    {
    libr_globpage = tmp_no/16+1;
    lib_vmnyprev_cb(cpkt);
    }
    if(tmp_no < 15)
    {
        tmp_no = tmp_no%16;
    }
    switch(tmp_no%16) {
        case 0 : ads_mode_tile(hdlg, _T("pica"), MODE_SETFOCUS);  
                  break;
        case 1 : ads_mode_tile(hdlg, _T("picb"), MODE_SETFOCUS);  
                  break;
        case 2 : ads_mode_tile(hdlg, _T("picc"), MODE_SETFOCUS);  
                  break;
        case 3 : ads_mode_tile(hdlg, _T("picd"), MODE_SETFOCUS);  
                 break;
        case 4 : ads_mode_tile(hdlg, _T("pice"), MODE_SETFOCUS);  
                  break;
        case 5 : ads_mode_tile(hdlg, _T("picf"), MODE_SETFOCUS);  
                  break;
        case 6 : ads_mode_tile(hdlg, _T("picg"), MODE_SETFOCUS);  
                  break;
        case 7 : ads_mode_tile(hdlg, _T("pich"), MODE_SETFOCUS);  
                  break;
        case 8 : ads_mode_tile(hdlg, _T("pici"), MODE_SETFOCUS);  
                  break;
        case 9 : ads_mode_tile(hdlg, _T("picj"), MODE_SETFOCUS);  
                  break;
        case 10 : ads_mode_tile(hdlg, _T("pick"), MODE_SETFOCUS);  
                  break;
        case 11 : ads_mode_tile(hdlg, _T("picl"), MODE_SETFOCUS);  
                  break;
        case 12 : ads_mode_tile(hdlg, _T("picm"), MODE_SETFOCUS);  
                  break;
        case 13 : ads_mode_tile(hdlg, _T("picn"), MODE_SETFOCUS);  
                  break;
        case 14 : ads_mode_tile(hdlg, _T("pico"), MODE_SETFOCUS);  
                  break;
        case 15 : ads_mode_tile(hdlg, _T("picp"), MODE_SETFOCUS);  
                  break;
    }
//    _MSGTable(550);
	_stprintf(total,_T("Now Reading File: <%s>")/*MsgBUF*/,&Lib_FilNavn[libr_get_no*15]);   
   ads_set_tile(hdlg,_T("dfilnavn"),total);  
    if (cpkt->reason == 4) {
        libr_insert_key = 4;
        ads_done_dialog(hdlg, DLGOK);
    }

}

void CALLB exit_dcl()
{
    libr_insert_key = 0;
}
void CALLB lib_msgonoff(ads_callback_packet *cpkt)
{
    _tcscpy(libmsgof,cpkt->value);  
    ads_set_tile(hdlg, _T("msgonoff"), libmsgof);  
}
void CALLB simple_dis()
{
    libr_simdet = 1;
    ads_set_tile(hdlg, _T("libr_tit"), _T("[Simple Size]"));  
    dwg_disp(libr_simple);
    return;
}
void CALLB detail_dis()
{
    libr_simdet = 2;
    ads_set_tile(hdlg, _T("libr_tit"), _T("[Detail Size]"));  
    dwg_disp(libr_detail);
    return;
}
void CALLB treeD_dis()
{
    ads_set_tile(hdlg, _T("libr_tit"), _T("[3D Size]"));  
    dwg_disp(tree_D);
    return;
}

/**********************  USER FUNCTION      *******************/

/***************************  LIB_DISP  **********************/
void lib_disp()
{
    TCHAR kk[2];  
    int list_key = 0;

        // add sorted files to popup  box 
        ads_start_list(hdlg, _T("mode_sel"), LIST_NEW, 0);  
        while (_tcsicmp(*(liblist+list_key),_T("\0"))){  
         ads_add_list(*(liblist+list_key));
            list_key++;
        }
        ads_end_list();			
	 _itot(mode_no, kk, 10);  
     ads_set_tile(hdlg, _T("mode_sel"), kk);  
     ads_set_tile(hdlg, _T("msgonoff"), libmsgof);  
     ads_action_tile(hdlg, _T("mode_sel"), (CLIENTFUNC)mode_sel);  
     ads_action_tile(hdlg, _T("list_files"), (CLIENTFUNC)libr_list_files);  
     ads_action_tile(hdlg, _T("msgonoff"), (CLIENTFUNC)lib_msgonoff);  
     ads_action_tile(hdlg, _T("simple"), (CLIENTFUNC)simple_dis);  
     ads_action_tile(hdlg, _T("detail"), (CLIENTFUNC)detail_dis);  
     ads_action_tile(hdlg, _T("treeD"), (CLIENTFUNC)treeD_dis);  
     ads_action_tile(hdlg, _T("exit"), (CLIENTFUNC)exit_dcl);  


// activate callbacks for view many dialogue

        ads_action_tile(hdlg, _T("vmnyprev"),   (CLIENTFUNC)lib_vmnyprev_cb);  
        ads_action_tile(hdlg, _T("vmnynext"),   (CLIENTFUNC)lib_vmnynext_cb);  
        ads_action_tile(hdlg, _T("pica"),       (CLIENTFUNC)lib_grknp01_cb);  
        ads_action_tile(hdlg, _T("picb"),       (CLIENTFUNC)lib_grknp02_cb);  
        ads_action_tile(hdlg, _T("picc"),       (CLIENTFUNC)lib_grknp03_cb);  
        ads_action_tile(hdlg, _T("picd"),       (CLIENTFUNC)lib_grknp04_cb);  
        ads_action_tile(hdlg, _T("pice"),       (CLIENTFUNC)lib_grknp05_cb);  
        ads_action_tile(hdlg, _T("picf"),       (CLIENTFUNC)lib_grknp06_cb);  
        ads_action_tile(hdlg, _T("picg"),       (CLIENTFUNC)lib_grknp07_cb);  
        ads_action_tile(hdlg, _T("pich"),       (CLIENTFUNC)lib_grknp08_cb);  
        ads_action_tile(hdlg, _T("pici"),       (CLIENTFUNC)lib_grknp09_cb);  
        ads_action_tile(hdlg, _T("picj"),       (CLIENTFUNC)lib_grknp10_cb);  
        ads_action_tile(hdlg, _T("pick"),       (CLIENTFUNC)lib_grknp11_cb);  
        ads_action_tile(hdlg, _T("picl"),       (CLIENTFUNC)lib_grknp12_cb);  
        ads_action_tile(hdlg, _T("picm"),       (CLIENTFUNC)lib_grknp13_cb);  
        ads_action_tile(hdlg, _T("picn"),       (CLIENTFUNC)lib_grknp14_cb);  
        ads_action_tile(hdlg, _T("pico"),       (CLIENTFUNC)lib_grknp15_cb);  
        ads_action_tile(hdlg, _T("picp"),       (CLIENTFUNC)lib_grknp16_cb);  
        ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_DISABLE);  
        ads_mode_tile(hdlg,_T("vmnynext"),  MODE_DISABLE);  

}

//컴컴컴컴컴컴컴컴컴컴쳇wg display test컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴
void dwg_disp(struct ReadTable *dwg_mode)
{
    int tel,b,fc;
    short aw1,ah1,ret;
    TCHAR dummy[10],total[260], slb_sld[30];   
    struct ReadTable *tmp, *tmp_dwg, *tmp_size;

      // ads_set_tile(hdlg, "list_files", "0");
       // ads_mode_tile(hdlg, "pica", MODE_SETFOCUS);
      tmp = dwg_mode;
      ads_start_list(hdlg, _T("list_files"), LIST_NEW, 0);  
      while(tmp != NULL)
      {
        ads_add_list(tmp->Read_Size);
        tmp = tmp->pointer;
      }
      ads_end_list();
     ads_mode_tile(hdlg,_T("vmnynext"),  MODE_DISABLE);  
    ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_DISABLE);  
    tel=0;
      tmp_size = dwg_mode;
      while(tmp_size != NULL)
      {
        str_cpy(&lib_size[tel*15], tmp_size->Read_Dist); tel++;
        tmp_size = tmp_size->pointer;
      }
          //str_cpy(&lib_size[tel*15], tmp_size->Read_Dist);
     tel=0;
     tmp_dwg = dwg_mode;
        while (tmp_dwg != NULL) {
                    str_cpy(&Lib_FilNavn[tel*15], tmp_dwg->Read_Dwg);
                    tel++;
            tmp_dwg = tmp_dwg->pointer;
        }
      //  str_cpy(&Lib_FilNavn[tel*15], tmp_dwg->Read_Dwg);
     //   tel++;

        libr_fglobtell=tel;
        if(libr_fglobtell==0)return;
    ads_get_tile(hdlg,_T("list_files"),total,30);  
    if(total[0]==_T('0'))libr_cl=0;  
    else
      libr_cl=(short)_ttoi(total);  
     fc=0;
     for(b=0;b<libr_fglobtell-1;b++) {
          if(Lib_FilNavn[(b*15)+13]==1) {
              libr_cl=0;
              if(b>0) {
                 _tcscpy(&Lib_FilNavn[(fc*15)],&Lib_FilNavn[(b*15)]);  
                 _tcscpy(&lib_size[(fc*15)],&lib_size[(b*15)]);  
                  fc++;
              }
              else
                  fc++;
          }
     }
     if(fc>0)
         libr_fglobtell=fc;

        ads_dimensions_tile(hdlg,_T("pica"), &aw1, &ah1);  
        libr_globpage=libr_gimgbut=0;
        _tcscpy(dummy,_T("pica"));  

        for(ret=0;ret<16;ret++) // Disable all Image Buttons
        {
            dummy[3]=(TCHAR)(_T('a')+ret);  
            ads_mode_tile(hdlg,dummy,  MODE_DISABLE);
        }
        cls_image();
//        _MSGTable(581);
		_stprintf(total,_T(" Page: [1] of[%d]")/*MsgBUF*/,    
			(libr_fglobtell-1-libr_cl)%16 ? (libr_fglobtell-1-libr_cl)/16+1 : (libr_fglobtell-1-libr_cl)/16);
        ads_set_tile(hdlg,_T("pagecount"),total);   

        tel=0;
//        for(libr_aglob=libr_cl;libr_aglob<libr_fglobtell-1;libr_aglob++,tel++)
        for(libr_aglob=libr_cl;libr_aglob<libr_fglobtell;libr_aglob++,tel++)
        {

          if(libr_aglob-libr_cl==16)break;
          dummy[3]=(TCHAR)(_T('a')+(libr_aglob-libr_cl));   
//          _MSGTable(550);
		  _stprintf(total,_T("Now  Reading File:<%s>")/*MsgBUF*/,&Lib_FilNavn[libr_aglob*15]);   
          ads_set_tile(hdlg,_T("dfilnavn"),total);  
          ads_mode_tile(hdlg,dummy,  MODE_ENABLE);

             /* SLB TO SLD IMAGE DISPLAY */
        _tsplitpath(&Lib_FilNavn[libr_aglob*15], drive, dir, fname, ext);  

        if((_tcsicmp(main_ch,_T("CAR")) == 0) ||  
           (_tcsicmp(main_ch,_T("TREE")) == 0) ||  
           (_tcsicmp(main_ch,_T("MAN")) == 0))  
           _stprintf(slb_sld, _T("ETC(%s)\0"),fname);  
        else if(_tcsicmp(main_ch,_T("FURN")) == 0)  
        {
           if ((fname[0] == _T('3')) ||  
               (ads_wcmatch(fname,_T("*`O2*")) == RTNORM) ||  
               (ads_wcmatch(fname,_T("*`O3*")) == RTNORM) ||  
               (ads_wcmatch(fname,_T("*`o2*")) == RTNORM) ||  
               (ads_wcmatch(fname,_T("*`o3*")) == RTNORM))  
            _stprintf(slb_sld, _T("FURN2(%s)\0"), fname);  
           else
            _stprintf(slb_sld, _T("FURN1(%s)\0"), fname);  
        }
        else
           _stprintf(slb_sld, _T("%s(%s)\0"), main_ch,fname);  

        ads_start_image(hdlg, dummy);
        ads_fill_image(0,0, aw1, ah1, BLACK);
        if (libr_patvar == 0 || libr_patvar == 2) {
			//ads_slide_image(0,0,aw1,ah1, slb_sld);
			// lado-begin


            CString strSldName = slb_sld;
            int nFind = strSldName.Find(L"(");
            if (nFind > 0)
            {
                int nFend = strSldName.Find(L")");

                CString strTemp = strSldName.Mid(nFind + 1, nFend - (nFind + 1));
                strSldName = strTemp;
            }
            else
                strSldName = slb_sld;

            if (ads_slide_image(0,0,aw1,ah1, strSldName) != RTNORM) {
				TCHAR tempbuf[20];  
				_stprintf(tempbuf, _T("%s.%s"), fname, ext);  
				ads_slide_image(0,0,aw1,ah1, tempbuf);
			}
			// lado-end - modified by lado - 2002/03/09
        }
        ads_end_image();
    if(libr_glbch==8 || libr_glbch==27)break;
    }

    if(libr_glbch==27)
    {
//        _MSGTable(929);
		ads_set_tile(hdlg,_T("dfilnavn"),_T("User Break! Returning to main.")/*MsgBUF*/);   
        libr_gimgbut=0;
        ads_done_dialog(hdlg,DLGCANCEL);
    }
    else if(libr_glbch==8)
    {
        if(libr_aglob+(16-tel)<libr_fglobtell-1)
            libr_aglob+=16-tel;
        else
            libr_aglob=libr_fglobtell-1;
        ads_set_tile(hdlg,_T("dfilnavn"),_T("User Break!"));  
        if(libr_aglob<libr_fglobtell-1)ads_mode_tile(hdlg,_T("vmnynext"),  MODE_ENABLE);  
    }
    else
    {
//        _MSGTable(579); 
		ads_set_tile(hdlg,_T("dfilnavn"),_T("Page Complete!")/*MsgBUF*/);  
        if(libr_aglob<libr_fglobtell)ads_mode_tile(hdlg,_T("vmnynext"),  MODE_ENABLE);//-1      
    }

    if(libr_gimgbut!=0 && libr_glbch!=27)
    {
        TCHAR old[15],old1[15];  
        int k;

        libr_cl=(TCHAR)(libr_cl+(libr_globpage*16)+(libr_gimgbut-1));    // Update Global Filetable  counter    
        libr_vok=1;                           // View Button is Enabled
    // New Code 21-03
        _tcscpy(old,&Lib_FilNavn[libr_cl*15]);  
        _tcscpy(old1,&lib_size[libr_cl*15]);  
        for(k=0;k<libr_fglobtell-1;k++)
            if(_tcsicmp(&Lib_FilNavn[k*15],old)==0)   
                break;
        libr_cl=(short)k;
        
		// End New Code				
		_itot( libr_cl,dummy,10);  
        ads_set_tile(hdlg,_T("list_files"), dummy);   
        libr_gimgbut=0;
    }
    else
    {
        ads_set_tile(hdlg,_T("list_files"),_T(""));   
        libr_gimgbut=0;
    }
}

//컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴컴
void CALLB lib_vmnyprev_cb(ads_callback_packet *cpkt)

{
int a,b=0;
short aw1,ah1;
TCHAR dummy[10],total[260], slb_sld[30];  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)return;
    ads_dimensions_tile(hdlg,_T("pica"), &aw1, &ah1);  
    _tcscpy(dummy,_T("pica"));  

    ads_mode_tile(hdlg,_T("vmnynext"),  MODE_DISABLE);  
    ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_DISABLE);  

    for(a=0;a<16;a++)
    {
      dummy[3]=(TCHAR)(_T('a')+a);  
      ads_mode_tile(hdlg,dummy,  MODE_DISABLE);
      ads_start_image(hdlg,dummy);
      ads_fill_image(0, 0, aw1, ah1, BLACK);
      ads_end_image();
    }

    if(--libr_globpage<0)libr_globpage=0;
//    _MSGTable(580);
	_stprintf(total,_T(" Page: [%d] of[%d]")/*MsgBUF*/,libr_globpage+1,   
		(libr_fglobtell-1-libr_cl)%16 ? (libr_fglobtell-1-libr_cl)/16+1 : (libr_fglobtell-1-libr_cl)/16);
    ads_set_tile(hdlg,_T("pagecount"),total);  
    libr_aglob=libr_cl+(libr_globpage*16);
//    for(a=libr_aglob;a<libr_fglobtell-1;a++,libr_aglob++,b++)

    for(a=libr_aglob;a<libr_fglobtell;a++,libr_aglob++,b++)
    {
      if(b==16)break;
      dummy[3]=(TCHAR)(_T('a')+b);  
//      _MSGTable(550);
	  _stprintf(total,_T("Now Reading File: <%s>")/*MsgBUF*/,&Lib_FilNavn[a*15]);  
      ads_set_tile(hdlg,_T("dfilnavn"),total);  
      ads_mode_tile(hdlg,dummy,  MODE_ENABLE);

             /* SLB TO SLD IMAGE DISPLAY */
        _tsplitpath(&Lib_FilNavn[libr_aglob*15], drive, dir, fname, ext);  
        if((_tcsicmp(main_ch,_T("CAR")) == 0) ||  
           (_tcsicmp(main_ch,_T("TREE")) == 0) ||  
           (_tcsicmp(main_ch,_T("MAN")) == 0))  
           _stprintf(slb_sld, _T("ETC(%s)\0"),fname);  
        else if(_tcsicmp(main_ch,_T("FURN")) == 0)  
        {
           if ((fname[0] == _T('3')) ||  
                  (ads_wcmatch(fname,_T("*`O2*")) == RTNORM) ||  
                  (ads_wcmatch(fname,_T("*`O3*")) == RTNORM) ||  
               (ads_wcmatch(fname,_T("*`o2*")) == RTNORM) ||  
               (ads_wcmatch(fname,_T("*`o3*")) == RTNORM))  
            _stprintf(slb_sld, _T("FURN2(%s)\0"), fname);  
           else
            _stprintf(slb_sld, _T("FURN1(%s)\0"), fname);  
        }
        else
           _stprintf(slb_sld, _T("%s(%s)\0"), main_ch,fname);  
        ads_start_image(hdlg, dummy);
        ads_fill_image(0,0, aw1, ah1, BLACK);
        if (libr_patvar == 0 || libr_patvar == 2) {
            //ads_slide_image(0,0,aw1,ah1, slb_sld);
			// lado-begin
            CString strSldName = slb_sld;
            int nFind = strSldName.Find(L"(");
            if (nFind > 0)
            {
                int nFend = strSldName.Find(L")");

                CString strTemp = strSldName.Mid(nFind + 1, nFend - (nFind + 1));
                strSldName = strTemp;
            }
            else
                strSldName = slb_sld;
            if (ads_slide_image(0,0,aw1,ah1, strSldName) != RTNORM) {
				TCHAR tempbuf[20];  
				_stprintf(tempbuf, _T("%s.%s"), fname, ext);   
				ads_slide_image(0,0,aw1,ah1, tempbuf);
			}
			// lado-end - modified by lado - 2002/03/09
        }
        ads_end_image();


      if(libr_glbch==8 || libr_glbch==27)break;
    }

    if(libr_glbch==27) {
//        _MSGTable(929);
		ads_set_tile(hdlg,_T("dfilnavn"),_T("User Break! Returning to main.")/*MsgBUF*/);   
        ads_done_dialog(hdlg,DLGOK);
    }
    else if(libr_glbch==8) {
        if(libr_aglob+(16-b)<libr_fglobtell-1)libr_aglob+=16-b;
        ads_set_tile(hdlg,_T("dfilnavn"),_T("User Break!"));  
        ads_mode_tile(hdlg,_T("vmnynext"),  MODE_ENABLE);  
        if(libr_globpage!=0)
           ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_ENABLE);  
    }
    else {
//        _MSGTable(579);
		ads_set_tile(hdlg,_T("dfilnavn"),_T("Page Complete!")/*MsgBUF*/);   
        ads_mode_tile(hdlg,_T("vmnynext"),  MODE_ENABLE);  
        if(libr_globpage!=0)
           ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_ENABLE);  
    }
}

void CALLB lib_vmnynext_cb(ads_callback_packet *cpkt)
{
    int a,b=0;
    short aw1,ah1;
    TCHAR dummy[10],total[260], slb_sld[30];  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)return;
    ads_dimensions_tile(hdlg,_T("pica"), &aw1, &ah1);  
    _tcscpy(dummy,_T("pica"));  

    ads_mode_tile(hdlg,_T("vmnynext"),  MODE_DISABLE);  
    ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_DISABLE);  

    for(a=0;a<16;a++)
    {
      dummy[3]=(TCHAR)(_T('a')+a);  
      ads_mode_tile(hdlg,dummy,  MODE_DISABLE);
      ads_start_image(hdlg,dummy);
      ads_fill_image(0, 0, aw1, ah1, BLACK);
      ads_end_image();
    }

    libr_globpage++;
//    _MSGTable(580);
	_stprintf(total,_T(" Page: [%d] of [%d]")/*MsgBUF*/,libr_globpage+1,   
		(libr_fglobtell-1-libr_cl)%16 ? (libr_fglobtell-1-libr_cl)/16+1 : (libr_fglobtell-1-libr_cl)/16);
    ads_set_tile(hdlg,_T("pagecount"),total);  
    libr_aglob=libr_cl+(libr_globpage*16);

//     for(a=libr_aglob;a<libr_fglobtell-1;a++,libr_aglob++,b++)
     for(a=libr_aglob;a<libr_fglobtell;a++,libr_aglob++,b++)
    {

      if(b==16)break;
      dummy[3]=(TCHAR)(_T('a')+b);  
//      _MSGTable(550);
	  _stprintf(total,_T("Now Reading File: <%s>")/*MsgBUF*/,&Lib_FilNavn[a*15]);  
      ads_set_tile(hdlg,_T("dfilnavn"),total);  
      ads_mode_tile(hdlg,dummy,  MODE_ENABLE);

             /* SLB TO SLD IMAGE DISPLAY */
        _tsplitpath(&Lib_FilNavn[libr_aglob*15], drive, dir, fname, ext);  
        if((_tcsicmp(main_ch,_T("CAR")) == 0) ||  
           (_tcsicmp(main_ch,_T("TREE")) == 0) ||  
           (_tcsicmp(main_ch,_T("MAN")) == 0))  
           _stprintf(slb_sld, _T("ETC(%s)\0"),fname);  
        else if(_tcsicmp(main_ch,_T("FURN")) == 0)  
        {
           if ((fname[0] == _T('3')) ||  
                  (ads_wcmatch(fname,_T("*`O2*")) == RTNORM) ||  
                  (ads_wcmatch(fname,_T("*`O3*")) == RTNORM) ||  
               (ads_wcmatch(fname,_T("*`o2*")) == RTNORM) ||  
               (ads_wcmatch(fname,_T("*`o3*")) == RTNORM))  
            _stprintf(slb_sld, _T("FURN2(%s)\0"), fname);  
           else
            _stprintf(slb_sld, _T("FURN1(%s)\0"), fname);  
        }
        else
           _stprintf(slb_sld, _T("%s(%s)\0"), main_ch,fname);  
        ads_start_image(hdlg, dummy);
        ads_fill_image(0,0, aw1, ah1, BLACK);
        if (libr_patvar == 0 || libr_patvar == 2) {
            //ads_slide_image(0,0,aw1,ah1, slb_sld);
			// lado-begin
            CString strSldName = slb_sld;
            int nFind = strSldName.Find(L"(");
            if (nFind > 0)
            {
                int nFend = strSldName.Find(L")");

                CString strTemp = strSldName.Mid(nFind + 1, nFend - (nFind + 1));
                strSldName = strTemp;
            }
            else
                strSldName = slb_sld;
            if (ads_slide_image(0,0,aw1,ah1, strSldName) != RTNORM) {
				TCHAR tempbuf[20];  
				_stprintf(tempbuf, _T("%s.%s"), fname, ext);  
				ads_slide_image(0,0,aw1,ah1, tempbuf);
			}
			// lado-end - modified by lado - 2002/03/09
        }
        ads_end_image();


        if(libr_glbch==8 || libr_glbch==27)break;
    }

    if(libr_glbch==27) {
//        _MSGTable(929);
		ads_set_tile(hdlg,_T("dfilnavn"),_T("User Break! Returning to main.")/*MsgBUF*/);  
        ads_done_dialog(hdlg,DLGOK);
    }
    else if(libr_glbch==8) {
        if(libr_aglob+(16-b)<libr_fglobtell-1)libr_aglob+=16-b;
        else libr_aglob=libr_fglobtell-1;
        ads_set_tile(hdlg,_T("dfilnavn"),_T("User Break!"));  
        ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_ENABLE);  
        if(libr_aglob<libr_fglobtell-1)
           ads_mode_tile(hdlg,_T("vmnynext"),  MODE_ENABLE);  
    }
    else {
//        _MSGTable(579);
		ads_set_tile(hdlg,_T("dfilnavn"),_T("Page Complete!")/*MsgBUF*/);   
       ads_mode_tile(hdlg,_T("vmnyprev"),  MODE_ENABLE);  
        if(libr_aglob<libr_fglobtell)//-1
           ads_mode_tile(hdlg,_T("vmnynext"),  MODE_ENABLE);  
    }
}

// Callback functions for Image Buttons on VMNY Options (total of 16)

void CALLB lib_grknp01_cb(ads_callback_packet *cpkt)

{
	TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return; 
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16))*15]);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16))*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16))*15]);  
	wot_o_wid=(double)_ttoi(lcode);  

    ads_set_tile(hdlg,_T("dfilnavn"),total);  
     _itot((libr_globpage) * 16 + 0, dis, 10);  
     ads_set_tile(hdlg, _T("list_files"), dis);  
    if(cpkt->reason!=4)return;
    libr_gimgbut=1;
     libr_insert_key = 4;
     ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp02_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+1)*15]);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+1)*15], drive, dir, fname, ext);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+1)*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16)+1)*15]);  
	
	wot_o_wid=(double)_ttoi(lcode);  

	_itot((libr_globpage) * 16 + 1, dis, 10);  
     ads_set_tile(hdlg, _T("list_files"), dis);  
    if(cpkt->reason!=4)return;
    libr_gimgbut=2;
     libr_insert_key = 4;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp03_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+2)*15]);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+2)*15], drive, dir, fname, ext);  
    
	_stprintf(lcode, _T("%s"), &lib_size[(libr_cl+(libr_globpage*16+2))*15]);  
	wot_o_wid=(double)_ttoi(lcode);  

	_itot((libr_globpage) * 16 + 2, dis, 10);  
	ads_set_tile(hdlg, _T("list_files"), dis);  
    
	if(cpkt->reason!=4)		return;
	libr_insert_key = 4;
    libr_gimgbut=3;
    
	ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp04_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+3)*15]);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+3)*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+3))*15]);  

		wot_o_wid=(double)_ttoi(lcode);  

     _itot((libr_globpage) * 16 + 3, dis, 10);  
     ads_set_tile(hdlg, _T("list_files"), dis);  
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=4;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp05_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+4)*15]);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+4)*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+4))*15]);  

	wot_o_wid=(double)_ttoi(lcode);  

     _itot((libr_globpage) * 16 + 4, dis, 10);  
     ads_set_tile(hdlg, _T("list_files"), dis);  
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=5;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp06_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+5)*15]);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+5)*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+5))*15]);  

		wot_o_wid=(double)_ttoi(lcode);  

     _itot((libr_globpage) * 16 + 5, dis, 10);  
     ads_set_tile(hdlg, _T("list_files"), dis);  
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=6;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp07_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+6)*15]);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+6)*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+6))*15]);  

		wot_o_wid=(double)_ttoi(lcode);  

     _itot((libr_globpage) * 16 + 6, dis, 10);  
     ads_set_tile(hdlg, _T("list_files"), dis);  
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=7;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp08_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+7)*15]);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+7)*15], drive, dir, fname, ext);  
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+7))*15]);  

		wot_o_wid=(double)_ttoi(lcode);  

     _itot((libr_globpage) * 16 + 7, dis, 10);  
     ads_set_tile(hdlg, _T("list_files"), dis);  
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=8;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp09_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};   

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+8)*15]);  
    ads_set_tile(hdlg,_T("dfilnavn"),total);  
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+8)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+8))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

     _itot((libr_globpage) * 16 + 8, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=9;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp10_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+9)*15]); 
    ads_set_tile(hdlg,_T("dfilnavn"),total); 
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+9)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+9))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

     _itot((libr_globpage) * 16 + 9, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=10;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp11_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};   

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+10)*15]); 
    ads_set_tile(hdlg,_T("dfilnavn"),total); 
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+10)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+10))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

    _itot((libr_globpage) * 16 + 10, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=11;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp12_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};   

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+11)*15]); 
    ads_set_tile(hdlg,_T("dfilnavn"),total); 
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+11)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+11))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

     _itot((libr_globpage) * 16 + 11, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=12;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp13_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+12)*15]); 
    ads_set_tile(hdlg,_T("dfilnavn"),total); 
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+12)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+12))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

     _itot((libr_globpage) * 16 + 12, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=13;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp14_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+13)*15]); 
    ads_set_tile(hdlg,_T("dfilnavn"),total); 
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+13)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+13))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

     _itot((libr_globpage) * 16 + 13, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=14;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp15_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+14)*15]); 
    ads_set_tile(hdlg,_T("dfilnavn"),total); 
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+14)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+14))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

     _itot((libr_globpage) * 16 + 14, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=15;
    ads_done_dialog(hdlg,DLGOK);
}

void CALLB lib_grknp16_cb(ads_callback_packet *cpkt)

{
    TCHAR total[_MAX_FNAME]={0}, dis[5]={0};  

    if (cpkt->value == NULL || cpkt->value[0] == EOS)
        return;
	_stprintf(total,_T("File: <%s>"),&Lib_FilNavn[(libr_cl+(libr_globpage*16)+15)*15]); 
    ads_set_tile(hdlg,_T("dfilnavn"),total); 
    _tsplitpath(&Lib_FilNavn[(libr_cl+(libr_globpage*16)+15)*15], drive, dir, fname, ext); 
    _stprintf(lcode,_T("%s"),&lib_size[(libr_cl+(libr_globpage*16+15))*15]); 

		wot_o_wid=(double)_ttoi(lcode); 

     _itot((libr_globpage) * 16 + 15, dis, 10); 
     ads_set_tile(hdlg, _T("list_files"), dis); 
    if(cpkt->reason!=4)return;
     libr_insert_key = 4;
    libr_gimgbut=16;
    ads_done_dialog(hdlg,DLGOK);
}


/*****************************   INSERT_BLOCK   ******************************/
/*int libr_insert_block(void)
{
    int tmp;

    tmp=atoi(lcode);
    strcat(fname,".dwg");
	
    if((strcmpi(ltype,"DOOR") == 0) || (strcmpi(ltype,"WIND") == 0))
	{
		
		if (m_pWallOpenCFG == NULL) {
			if (!InitWallOpenCFG()) {
				return 0;
			}		
		}
		

		wot_o_wid = tmp;

		//m_pWallOpenCFG->setWidth((int)wot_o_wid);
		//m_pWallOpenCFG->setMethod(CWallOpenCFG::AutoPick);
		//m_pWallOpenCFG->setDist(500);
		//m_pWallOpenCFG->setSill(FALSE);
		//m_pWallOpenCFG->setTrimType(CWallOpenCFG::TrimType1);

		m_pWallOpenCFG->setWidth(tmp);

		/////////////////////////////////////////////////////////////////////////
		// Modal dialog
		int ret;

		ret = ads_wcmatch(fname, "2e-*");

		if (ret == RTERROR) {
			m_nDoorWindowWallOpen = 1;

			CTemporaryResourceOverride thisResource;
			CWallOpenDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));			
			dlg.DoModal();
		}
	}

    bkin(ltype, fname, tmp, llay);
	
    return RTNORM;
}
*/
int libr_insert_block(void)
{
	int result = 1;
	int tmp=_ttoi(lcode); 
	_tcscat(fname,_T(".dwg")); 

	if (ads_wcmatch(fname, _T("2e-*"))==RTNORM) { //-- by iknow... 2003.06.04 --// 2D입면 경우추가.   
		;
	}
	else if((_tcsicmp(ltype,_T("DOOR")) == 0) || (_tcsicmp(ltype,_T("WIND")) == 0)) {  
	//	wot_o_wid = tmp;

		bool bPlan = false;
		int ret = ads_wcmatch(fname, _T("2e-*"));  
		if (ret == RTERROR) bPlan = true;

		result = CallWallOpenDlg(tmp, bPlan); // -1 : error, 1 : dialog-OK, 0 : the others..
	}

	if (result == 0) return RTCAN;
    if (result == -1) {
		ads_alert(_T("필요한 module이 올려지지 않았습니다."));  
		return RTERROR;
	}

	bkin(ltype, fname, tmp, llay);

    return RTNORM;
} // modified by lado

//*************************** CLEAR IMAGE **********************//
void cls_image(void)
{
    int a;
    short aw1, ah1;
    TCHAR dummy[10]; 

    _tcscpy(dummy, _T("pica")); 
    ads_dimensions_tile(hdlg, _T("pica"), &aw1, &ah1); 
    for (a=0;a<16;a++) {
        dummy[3] = (TCHAR)(_T('a') + a); 
        ads_start_image(hdlg, dummy);
        ads_fill_image(0,0,aw1,ah1,BLACK);
        ads_end_image();
    }
}

//-- by iknow... 2006.6.12 --// commonarx 로 통합..
//TCHAR *StrTrim(TCHAR *s)  
//{
//  return StrRtrim(StrLtrim(s));
//}
//
//TCHAR *StrLtrim(TCHAR *s) 
//{
//   while(_istspace(*s++)); 
//   return --s;
//}
//TCHAR *StrRtrim(TCHAR *s) 
//{
//    int i;
//
//    i=_tcslen(s)-1; 
//
//    while(_istspace(*(s+i)))  i--; 
//    *(s+i+1)=_T('\0'); 
//
//    return s;
//}


void str_cpy(TCHAR *str,TCHAR data[]) 
{
   size_t  i;
   
   for(i=0;i<14;i++) *(str+i)=data[i];
   *(str+i)=_T('\0');  
}

void bkin (TCHAR bdir[20], TCHAR bname[50], int flag, TCHAR lcode[20]) 
{
    TCHAR nbname[_MAX_PATH]=_T("\0"),bdir1[_MAX_PATH] =_T("\0"), 
		boname[_MAX_PATH]=_T("\0"), get_key[_MAX_PATH]=_T("\0"); 
    TCHAR tmp_name[_MAX_PATH]=_T("\0"), pathLIB[_MAX_PATH]=_T("\0"),   
		i_lin[_MAX_PATH]=_T("\0"), i_lay[_MAX_PATH]=_T("\0"), actgo[_MAX_PATH]=_T("\0"); 
    int ins_type ,loop, loop1 = 1, r_pt2 =0, Ret; 
    int sc_int, retcode, type_case = 0, pnt = 0;
    ads_real sc_fac, ro_ang, InScale;
    ads_name ss;
    ads_point ins_pt,cmd, pt2;
    ads_name last_sel;
    struct resbuf *rblist_list, *Spoint;
    int rc;
    struct resbuf *argList, *rslt = NULL;
	struct resbuf *pCmdList=NULL;

    cpads_init();

    //sprintf(pathLIB, "%s", acpxLocation());
	_stprintf(pathLIB, _T("%s"), acpxLocation(9)); // modified by lado        
    _tcscpy(bdir1, bdir); 
    _tcscpy(boname, bname); 
    _tcscpy(tmp_name, bname); 
    //sprintf(nbname,"%s\\libr\\%s\\%s\0",pathLIB, bdir1, tmp_name);
	_stprintf(nbname,_T("%s\\%s\\%s\0"),pathLIB, bdir1, tmp_name); // modified by lado       
	if (ads_wcmatch(bname, _T("*-e*")) == RTNORM   
		&& ads_wcmatch(bname, _T("*-e.*")) != RTNORM) //form의 a1-1-e.dwg 때문..        
		//sprintf(nbname, "%s\\libr\\etc\\%s\0",pathLIB,tmp_name);
		_stprintf(nbname, _T("%s\\etc\\%s\0"),pathLIB,tmp_name); // modified by lado       

	CheckLibFile(nbname); // added by lado

    //strcpy(i_lay,setlayer(lcode));
	setlayer(lcode, i_lay); // modified by lado

    sc_fac = cu_ltscl.resval.rreal;

	//if (nbname != "\0") {
	if (_tcscmp(nbname, _T("")) != 0) {      
        if (((_tcsicmp(bdir1, _T("DOOR"))) == 0) || ((_tcsicmp(bdir1, _T("WIND"))) == 0)) {        
            if (_totupper(tmp_name[1]) == _T('P'))      
                ins_type = 2;
            else
                ins_type = 1;
        }
        else
            ins_type = 1;
    }
    else
       ins_type = 0;
    
	// door나 window일 경우..
	if (ins_type == 2) {
		if (WOT()==0) {
           //_MSGTable(607);
			//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick insert point <*END*> : "*/, ins_pt) != RTNORM) {
			if (GetPoint(NULL,_T("\n삽입점: "), ins_pt) != RTNORM) {	 			
               cpads_reco();
               return;
            }

            sc_fac = 1.0;
            ro_ang = 0.0;

			//strcpy(i_lay,setlayer(lcode));
			setlayer(lcode, i_lay); // modified by lado

			pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
									 RTREAL, sc_fac,			// X scale
									 RTSTR, _T(""),					// Y scale     
									 RTREAL, RTD(ro_ang),		// rotation angle
									 RTNONE);
			ads_cmd(pCmdList);
			ads_relrb(pCmdList);

            cpads_reco();
            return;
        }

		//strcpy(i_lay,setlayer(lcode));
		setlayer(lcode, i_lay); // modified by lado

		if (bkin_pt) {
			/* 회전문 일때 insert point값을 조절한다.*/
			if (_tcsstr(_tcsupr(nbname), _T("2P-D305.DWG")) != NULL) { 
				ads_real tmp_ang;
				tmp_ang = (int)RTD(bkin_ang) % 360;
				ads_polar(bkin_pt, DTR(tmp_ang), wot_o_wid/2, bkin_pt);//open_ang
			}
			/* wall의 double문 일때 insert point값을 조절한다.*/
			if (_tcsstr(_tcsupr(nbname), _T("WIND")) != NULL) { 
				if(_tcsstr(_tcsupr(nbname), _T("2P-W3")) != NULL) { 
					Cpoint(bkin_pt, lm_base_pt);
				}
			}
			
			if ((_tcsstr(_tcsupr(nbname), _T("DOOR")) != NULL && _tcsstr(_tcsupr(nbname), _T("2P-D305.DWG")) == NULL) 
				|| (_tcsstr(_tcsupr(nbname), _T("WIND")) != NULL && _tcsstr(_tcsupr(nbname), _T("2P-W3")) != NULL)) { 
				if (ang_chk == 0) {
					// 1999.03.09 수정
					//ads_polar(bkin_pt, bkin_ang, wot_o_wid, bkin_pt);
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, bkin_pt, 
											RTSTR, _T(""), RTSTR, _T(""), RTREAL, RTD(bkin_ang), RTNONE); 
				}
				else {
					// 1999.03.09 수정
					ads_polar(bkin_pt, bkin_ang, wot_o_wid, bkin_pt);
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, bkin_pt, 
						RTSTR, _T(""), RTSTR, _T(""), RTREAL, RTD(bkin_ang)-180, RTNONE); 
				}

			}
			else {
				pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, bkin_pt, 
											RTSTR, _T(""), RTSTR, _T(""), RTREAL, RTD(bkin_ang), RTNONE); 
			}

			//CString debug;
			//debug.Format("%s, %lf, %lf", b);

			ads_cmd(pCmdList);
			ads_relrb(pCmdList);

			/*if(strstr(strupr(nbname), "WIND") != NULL && strstr(strupr(nbname), "2P-W3") != NULL) {
				ads_point tmp_pt;
				ads_polar(bkin_pt, bkin_ang, 100, tmp_pt);
			    set_var_int("osmode",0);
				ads_command(RTSTR, "mirror", RTSTR, "l", RTSTR, "", RTPOINT, bkin_pt,RTPOINT, tmp_pt, RTSTR, "y", RTNONE);		
			}*/
        } // end statement if (bkin_pt)
        else {
          ins_type = 1;
          flag = 2;
        }
    } // ins_type == 2  Door & Window 인 경우
    
	if (ins_type == 1) {     
		set_var_int(_T("osmode"), 33); 

		if (flag == 10) {
			if (_tcsicmp(OptionMessage, _T("0")) == 0)  
				loop = 0;
			else if (_tcsicmp(OptionMessage, _T("1")) == 0)  
				loop = 1;
			
			if (loop == 0) {
				//_MSGTable(607);
				//if (ads_getpoint(NULL, MsgBUF, ins_pt) != RTNORM) {
				if (GetPoint(NULL, _T("\n삽입점: "), ins_pt) != RTNORM) { 
					cpads_reco(); 
					return;
				}

				TCHAR szBuf[260];
				_stprintf(szBuf, _T("\n축척 <%.0f>: "), sc_fac); 
				//Ret = ads_getreal("\n>> Scale Factor <1.0> : ", &InScale);				
				Ret = ads_getreal(szBuf, &InScale);				
				switch(Ret) {
				case RTERROR : 
				case RTCAN :  
                    cpads_reco(); 
					return;   
				case RTNONE :
                    InScale = 1.0;
                    //ads_printf("\n>> Rotation Angle <0.00> : ");
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTREAL, InScale,			// X scale
											 RTSTR, _T(""),					// Y scale      
											 RTSTR, PAUSE,
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
                    break;
				case RTNORM  :
                    //ads_printf("\n>> Rotation Angle <0.00> : ");
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTREAL, InScale,			// X scale
											 RTSTR, _T(""),					// Y scale     
											 RTSTR, PAUSE,
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
                    break;
				}
			}
		} // end statement if (flag == 10)
		else {
			if (_tcsicmp(libmsgof,_T("0\0")) == 0) {  
				loop = 0;
				//_MSGTable(607);
				//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick insert point <*END*> : "*/, ins_pt) != RTNORM) {
				if (GetPoint(NULL,_T("\n삽입점: "), ins_pt) != RTNORM) {  
					cpads_reco();
					return;
				}
				
				switch(flag) {
				case 1 : 
					sc_fac = 1.0;
					ro_ang = 0.0;
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,  
											 RTREAL, sc_fac,			// X scale
											 RTSTR, _T(""),					// Y scale   
											 RTREAL, RTD(ro_ang),		// rotation angle					
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 2 : 
					sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTREAL, sc_fac,			// X scale
											 RTREAL, sc_fac,			// Y scale
											 RTSTR, PAUSE,				// rotation angle					
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 3 : 
					ro_ang = 0.0;
					//_MSGTable(665);
					//ads_printf(MsgBUF/*"\n>> Scale factor <1> : "*/);
					ads_printf(_T("\n축척 <1>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTSTR, PAUSE,				// X scale
											 RTSTR, _T(""),					// Y scale           
											 RTREAL, RTD(ro_ang),		// rotation angle					
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 4 : 
					if (_tcsicmp(boname,_T("2p-s120.dwg")) == 0)  
						sc_fac = 1.0;
					else {
						if (cu_ltscl.resval.rreal == 1.0) {
							//_MSGTable(665);
							//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
							sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac); 
						}
						else
							sc_fac = cu_ltscl.resval.rreal;
					}
					
					if ((_tcsicmp(boname,_T("2p-s105.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s106.dwg")) == 0) || 
						(_tcsicmp(boname,_T("2p-s114.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s115.dwg")) == 0)) { 
						_tcscpy(actgo, i_lay); 
					}
					else {
						//_MSGTable(659);
						//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
						ads_printf(_T("\n회전 각도 <0.00>: ")); 
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale      
												 RTSTR, PAUSE,					// rotation angle					
												 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
					}
					break;
				case 5 : 
					//_MSGTable(665);
					//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
					sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac);  
					if (!sc_fac)
						sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,      
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale       
												 RTSTR, PAUSE,					// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				default : 
					break;
				} // end switch
			} // if
			else 
				loop = 1;
		}

		while (loop) {
			//_MSGTable(912);
			//ads_printf(MsgBUF/*"\n>> This block insert to %s layer."*/, i_lay);
			ads_initget(8,_T("Layer Color LType Quit"));  
			//if ((retcode = ads_getpoint(NULL,"\n>> Layer/Color/LType/Quit/<Insert point> : ", cmd)) < 0) {
			if ((retcode = GetPoint(NULL,_T("\n레이어(L)/색상(C)/선유형(LT)/종료(Q)/<삽입점>: "), cmd)) < 0) {    
				if (retcode == RTKWORD && ads_getinput(get_key) == RTNORM) {
					if (!_tcsicmp(get_key, _T("Layer")))  
						type_case = 1;
					if (!_tcsicmp(get_key, _T("Color")))  
						type_case = 2;
					if (!_tcsicmp(get_key, _T("LType")))  
						type_case = 3;
					if (!_tcsicmp(get_key, _T("Quit")))   
						type_case = 4;
				}
			}
			else
				type_case = 0;
			
			switch(type_case) {
			case 0 : 
				Cpoint(ins_pt,cmd);
				switch(flag) {
				case 1 : 
					sc_fac = 1.0;
					ro_ang = 0.0;
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,     
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale    
												 RTREAL, RTD(ro_ang),			// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 2 : 
					sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,   
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale      
												 RTSTR, PAUSE,			// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 3 : 
					ro_ang = 0.0;
					//_MSGTable(665);
					//ads_printf(MsgBUF/*"\n>> Scale factor <1> : "*/);
					ads_printf(_T("\n축척 <1>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,  
												 RTSTR, PAUSE,				// X scale
												 RTSTR, _T(""),						// Y scale 
												 RTREAL, RTD(ro_ang),			// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 4 : 
					if (_tcsicmp(boname,_T("2p-s120.dwg")) == 0)        
						sc_fac = 1.0;
					else {
						if (cu_ltscl.resval.rreal == 1.0) {
							//_MSGTable(665);
							//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
							sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac);
						}
						else
							sc_fac = cu_ltscl.resval.rreal;
					}
					if ((_tcsicmp(boname,_T("2p-s105.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s106.dwg")) == 0) || 
						(_tcsicmp(boname,_T("2p-s114.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s115.dwg")) == 0)) { 
						_tcscpy(actgo, i_lay); 
					}
					else {
						//_MSGTable(659);
						//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
						ads_printf(_T("\n회전 각도 <0.00>: ")); 
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
														 RTREAL, sc_fac,				// X scale
														 RTSTR, _T(""),						// Y scale   
														 RTSTR, PAUSE,			// rotation angle					
														 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
					}
					break;
				case 5 : 
					//_MSGTable(665);
					//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
					sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac); 
					if (!sc_fac)
						sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,
														 RTREAL, sc_fac,				// X scale
														 RTSTR, _T(""),						// Y scale  
														 RTSTR, PAUSE,			// rotation angle					
														 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 10 : 
					//Ret = ads_getreal("\n>> Scale Factor <1.0> : ", &InScale);
					Ret = ads_getreal(_T("\n축척 <1>: "), &InScale);  
					switch(Ret) {
					case RTERROR : 
					case RTCAN : 
						cpads_reco(); 
						return; 
					case RTNONE :
						InScale = 1.0;
						//ads_printf("\n>> Rotation Angle <0.00> : ");  
						ads_printf(_T("\n회전 각도 <0.00>: "));
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,  
														 RTREAL, InScale,				// X scale
                                                         // Unicode: Leaving as char type
														 RTSTR, _T(""),						// Y scale  
														 RTSTR, PAUSE,			// rotation angle					
														 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
						break;                                                  
					case RTNORM  :
						//ads_printf("\n>> Rotation Angle <0.00> : ");
						ads_printf(_T("\n회전 각도 <0.00>: "));  
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,  
														 RTREAL, InScale,				// X scale
														 RTSTR, _T(""),						// Y scale   
														 RTSTR, PAUSE,			// rotation angle					
														 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
						break;
					}
					break;
					default : 
						break;
                 }
				 loop = 0;
				 break;
          case 1 : 
			  get_layer(_T("LAYER"),i_lay,_T("S")); 
			  _tcscpy(i_lay, CommonTable[GetLayerPos].List); 
			  ads_command(RTSTR, _T("-layer"),RTSTR,_T("s"),RTSTR,i_lay,RTSTR,_T(""),0); 
			  break;
          case 2 : 
			  argList = ads_buildlist(RTSTR,_T("acad_colordlg"), RTSHORT,libcolor, 0); 
			  rc = ads_invoke(argList, &rslt);
			  if ((rc != RTNORM) || (rslt == NULL))
				  ads_alert(_T("\nACAD_COLORDLG Function call failed.")); 
			  else if ( rslt->resval.rint >= 0 && rslt->resval.rint <= 256)
				  libcolor = rslt->resval.rint;
			  ads_relrb(argList);
			  //ads_relrb(rslt);
			  set_color((short)libcolor);
			  break;
          case 3 : 
			  get_layer(_T("LTYPE"),_T("CONTINUOUS"),_T("S")); 
			  _tcscpy(i_lin, CommonTable[GetLayerPos].List); 
			  ads_command(RTSTR,_T("-linetype"),RTSTR,_T("s"),RTSTR,i_lin,RTSTR,_T(""),0); 
			  break;
          case 4 : 
			  loop = 0; 
			  break;
          default : 
			  break;
        }
      } // while end

      if (_tcsicmp(libmsgof,_T("0\0")) == 0)  
		  loop1 = 0;
      if (_tcsicmp(actgo,_T("\0")) != 0)  
		  loop1 = 0;
      if (_tcsicmp(OptionMessage, _T("1")) == 0)  
		  loop1 = 1;
      while (loop1) {
		  ads_initget(RSG_OTHER,_T("Copy mIrror Move Rotate Scale Undo Quit")); 
		  //if ((retcode=ads_getkword("\n>> Copy/mIrror/Move/Rotate/Scale/Undo/<Quit> : ", get_key)) == RTNORM) {
		  if ((retcode=ads_getkword(_T("\n복사(C)/반사(I)/이동(M)/회전(R)/축척(S)/취소(U)/종료(Q): "), get_key)) == RTNORM) { 
			  if (!_tcsicmp(get_key, _T("Copy")))    
				  type_case = 1;
			  if (!_tcsicmp(get_key, _T("mIrror")))  
				  type_case = 2;
			  if (!_tcsicmp(get_key, _T("Move")))    
				  type_case = 3;
			  if (!_tcsicmp(get_key, _T("Rotate")))  
				  type_case = 4;
			  if (!_tcsicmp(get_key, _T("Scale")))   
				  type_case = 5; 
			  if (!_tcsicmp(get_key, _T("Undo")))    
				  type_case = 6;
			  if (!_tcsicmp(get_key, _T("Quit")))    
				  type_case = 7;
			  
			  ads_entlast(last_sel);
			  rblist_list = ads_entget(last_sel);
			  Spoint = assoc(rblist_list, 10);
			  ins_pt[0] = Spoint->resval.rpoint[0];
			  ins_pt[1] = Spoint->resval.rpoint[1];
			  ins_pt[2] = Spoint->resval.rpoint[2];

			  switch(type_case) {
			  case 1: 
				  pnt = 1;
				  if (ads_entlast(ss) != RTNORM) {
					  //_MSGTable(381);
					  //ads_printf(MsgBUF/*"entity not found"*/);
					  ads_printf(_T("<*ERROR*> 엔티티를 찾을 수 없습니다.")); 
				  }
				  while (pnt) {
					  //_MSGTable(383);
					  //if ((r_pt2 = ads_getpoint(ins_pt,MsgBUF/*"\n>> Second point of displacement [2.P] : "*/,pt2)) != RTNORM) {
					  if ((r_pt2 = GetPoint(ins_pt,_T("\n변위점: "),pt2)) != RTNORM) {   
						  cpads_reco();
						  ads_relrb(rblist_list);
						  return;
					  }
					  if (r_pt2 != 0) {
						  //_MSGTable(383);
						  //ads_getpoint(ins_pt,MsgBUF/*"\n>> Second point of displacement [2.P] : "*/, pt2);
						  GetPoint(ins_pt,_T("\n변위점: "), pt2); 
						  cpads_reco();
						  ads_relrb(rblist_list);
						  return;
					  }
					  ads_command(RTSTR, _T("copy"), RTENAME, ss, RTSTR, _T(""), RTPOINT, ins_pt, RTPOINT, pt2, RTNONE);  
				  }
				  break;
			  case 2: 
				  //_MSGTable(913);
				  //ads_printf(MsgBUF/*"\n>> First point of mirror line [1.P] : "*/);
				  ads_printf(_T("\nMirror선의 첫번째 점: ")); 
				  ads_command(RTSTR, _T("mirror"), RTSTR, _T("l"), RTSTR, _T(""),RTSTR, PAUSE,RTSTR, PAUSE,RTSTR, _T("y"),RTNONE); 
				  break;
			  case 3: 
				  //_MSGTable(383);
				  //ads_printf(MsgBUF/*"\n>> Second point of displacemenr [2.P] : "*/);
				  ads_printf(_T("\nMirror선의 두번째 점: ")); 
				  ads_command(RTSTR, _T("move"), RTSTR, _T("l"), RTSTR, _T(""), RTPOINT, ins_pt, RTSTR, PAUSE,RTNONE); 
				  break;
			  case 4: 
				  //_MSGTable(659);
				  //ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
				  ads_printf(_T("\n회전 각도 <0.00>: ")); 
				  ads_command(RTSTR, _T("rotate"), RTSTR, _T("l"), RTSTR, _T(""), RTPOINT, ins_pt, RTSTR, PAUSE,RTNONE); 
				  break;
			  case 5: 
				  //_MSGTable(665);
				  //ads_printf(MsgBUF/*"\n>> Scale factor <1.0> : "*/);
				  ads_printf(_T("\n축척 <1>: ")); 
				  ads_command(RTSTR, _T("scale"), RTSTR, _T("l"), RTSTR, _T(""), RTPOINT, ins_pt, RTSTR, PAUSE, RTNONE); 
				  break;
			  case 6: 
				  ads_command(RTSTR, _T("u"), RTNONE); 
				  ads_redraw(NULL, 0);
				  break;
			  case 7: 
				  type_case = 0;
				  break;
			  default : 
				  break;
			  }
			  ads_relrb(rblist_list);
			  //ads_relrb(Spoint);
		  }
		  
		  loop1 = 0;
		  sc_fac = 1.0;
      }
    }
    
	if (_tcsicmp(actgo,_T("\0")) != 0) { 
		set_var_int(_T("ATTDIA"),1); 
		ads_command(RTSTR, _T("-layer"),RTSTR,_T("s"),RTSTR,actgo,RTSTR,_T(""),0); 
		//_MSGTable(659);
		//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
		ads_printf(_T("\n회전 각도 <0.00>: ")); 
		pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
								 RTREAL, sc_fac,				// X scale
								 RTSTR, _T(""),						// Y scale   
								 RTSTR, PAUSE,					// rotation angle					
								 RTNONE);
		ads_cmd(pCmdList);
		ads_relrb(pCmdList);
    }

    cpads_reco();  
}

// 해당 파일이 존재하지 않을 경우, 그 파일이 새로 추가된 폴더에 있는지 찾아본다.
void CheckLibFile(TCHAR* pszFile) 
{
	if (_taccess(pszFile, 0) != -1) return; 

	TCHAR szFile[_MAX_PATH];   
	_tcscpy(szFile, pszFile); 
	int i=0, nCount = 3;
	TCHAR folder[3][8] = { 
						_T("INTE"), _T("LAND"), _T("OPER") 
						};

	while (i < nCount) {
		TCHAR Drive[_MAX_DRIVE]; 
		TCHAR Path[_MAX_PATH]; 
		TCHAR Filename[_MAX_FNAME]; 
		TCHAR Ext[_MAX_EXT]; 
		_tsplitpath(szFile, Drive, Path, Filename, Ext);

		Path[_tcslen(Path)-1] = _T('\0'); 
		TCHAR* pos = _tcsrchr(Path, _T('\\')); 
		*(pos+1) = _T('\0'); 
		_tcscat(Path, folder[i]); 
		_tmakepath(szFile, Drive, Path, Filename, Ext); 

		if (_taccess(szFile, 0) != -1) break; 
		i++;
	}

	if (i < nCount) _tcscpy(pszFile, szFile); 
} // added by lado