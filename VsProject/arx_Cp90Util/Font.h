#ifndef	_FONT_H_
#define _FONT_H_						  

//extern char MsgBUF[80];	// Message

//struct resbuf cu_ltscl;  // Current LTSCALE

TCHAR Font_Name[20][50], Font_File[20][50]; 
TCHAR Cur_Font_Name[50], Cur_Font_File[50]; 
int font_cnt, font_index;
TCHAR Font_type[500][100], type_Dir[2048]; 
// Modified by Merlin
//char font_key[11][6] = {"font1", "font2", "font3", "font4", "font5", "font6", "font7", "font8", "font9", "font10"};
TCHAR font_key[11][11] = {_T("font1"), _T("font2"), _T("font3"), _T("font4"), _T("font5"), _T("font6"), _T("font7"), _T("font8"), _T("font9"), _T("font10")}; 
int type_idx[50], type_cnt=0;
int font_flag = 0;
//void FontUtility(void);
void FONT_Dcl();
void CALLB FONT_Execution(ads_callback_packet *cpkt);
void CALLB FONT_Listbox(ads_callback_packet *cpkt);
void CALLB FONT_accept(ads_callback_packet *cpkt);
void CALLB FONT_cancel(ads_callback_packet *cpkt);
void CALLB FONT_acad(ads_callback_packet *cpkt);
void CALLB FONT_cadp(ads_callback_packet *cpkt);
void Font_type_Dcl();

// by merlin
/*
extern struct STYTable {     //----------- R14 BY HAN
    char StyleName[32];
}STYArray[100];

extern struct pde_list{
        ads_point pde_new_pt;
        ads_real  pde_dist;
} po[100], ldt[100], wddt[100];

extern char *TMP;
extern struct resbuf *resbufList;   //--- use by Polylist
extern int DMA_TableLen;             
*/
#endif //_FONT_H_