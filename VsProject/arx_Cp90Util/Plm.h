/* --------------------------------------------------------------------------*/
/*           PLM Command's Prototype by KIM EUN JOUNG   96. 6. 6.            */
/* --------------------------------------------------------------------------*/
#ifndef _PLM_H
#define _PLM_H

//extern char MsgBUF[80];	// Message

int  plm_Flag 	 = 1;  
int  plm_ok      = 0;   
int  plm_rdo_r   = 0;
int  plm_rdo_d   = 0;
int  plm_listinx = 0;
int  file_cnt    = -1;
TCHAR plm_fs[10]  = _T("1");  
TCHAR plm_xs[10]  = _T("1.0");  
TCHAR plm_ys[10]  = _T("1.0");  
TCHAR plm_ox[10]  = _T("0.0");  
TCHAR plm_oy[10]  = _T("0.0");  
TCHAR file_name[20][50];  
TCHAR plm_def_plot[20][50];	  
TCHAR plm_def_file[20][50];  
TCHAR plm_def_line[50][20];  

int  tot[20]; 	 //'PLOT_LST.TXT' char in line  ..
int  plm_plot = 0; // select plotter
int  plm_def_listinx = 0;
int  plm_def_linecnt = -1;
int  plm_def_filecnt = -1;

ads_hdlg hDlg;

//void plm_start();
void plot_lst_setting(TCHAR*);  
void plot_lst_delete();
void getDCL();	

void plot_lst_reading(int plm_listinx);

static void CALLB PLM_accept_OK(ads_callback_packet *cpkt);
static void CALLB PLM_accept_CANCEL(ads_callback_packet *cpkt);
static void CALLB file_add(ads_callback_packet *cpkt);
static void CALLB file_del(ads_callback_packet *cpkt);
static void CALLB listbox(ads_callback_packet *cpkt);
static void CALLB x_scale(ads_callback_packet *cpkt);
static void CALLB y_scale(ads_callback_packet *cpkt);
static void CALLB x_origin(ads_callback_packet *cpkt);
static void CALLB y_origin(ads_callback_packet *cpkt);

static void CALLB chk_fs(ads_callback_packet *cpkt);
static void CALLB rdo_r0(ads_callback_packet *cpkt);
static void CALLB rdo_r90(ads_callback_packet *cpkt);
static void CALLB rdo_r180(ads_callback_packet *cpkt);
static void CALLB rdo_r270(ads_callback_packet *cpkt);
static void CALLB rdo_dsp(ads_callback_packet *cpkt);
static void CALLB rdo_ext(ads_callback_packet *cpkt);
static void CALLB rdo_lmt(ads_callback_packet *cpkt);

static void CALLB plot_create(ads_callback_packet *cpkt);
static void CALLB plot_modify(ads_callback_packet *cpkt);
static void CALLB plot_delete(ads_callback_packet *cpkt);
static void CALLB plot_sel(ads_callback_packet *cpkt);

static void CALLB def_pfn(ads_callback_packet *cpkt);
static void CALLB def_pd(ads_callback_packet *cpkt);
static void CALLB def_pfn1(ads_callback_packet *cpkt);
static void CALLB def_pd1(ads_callback_packet *cpkt);
static void CALLB def_fn(ads_callback_packet *cpkt);
static void CALLB def_pw(ads_callback_packet *cpkt);
static void CALLB def_or(ads_callback_packet *cpkt);
static void CALLB def_ro(ads_callback_packet *cpkt);
static void CALLB def_ff(ads_callback_packet *cpkt);
static void CALLB def_ins(ads_callback_packet *cpkt);
static void CALLB def_del(ads_callback_packet *cpkt);
static void CALLB def_list(ads_callback_packet *cpkt);
static void CALLB accept(ads_callback_packet *cpkt);  // plot_create
static void CALLB accept1(ads_callback_packet *cpkt); // plot_modify
static void CALLB cancel1(ads_callback_packet *cpkt); // plot_modify

void hp_gl();
void hp_gl2();
void user_def(int);
void read_data(int);

#endif // _PLM_H



