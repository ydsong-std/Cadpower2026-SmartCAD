#ifndef __GWD_H__
#define __GWD_H__


#define OFF 0
#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
extern TCHAR MsgBUF[80];	// Message  
extern int WALL_DCLID, WALL_STATUS;
extern ads_hdlg WALL_HDLG;
extern TCHAR FinishLineLayer[20]; 

//extern void LayerOFF(char *LayerName);
//extern void LayerON(char *LayerName);
short ComCheckSide(ads_point,ads_point,ads_point);	// Modified by Merlin
struct SP_EP {
       ads_point SP_PT;
       ads_point EP_PT;
       ads_point PICK;
       struct SP_EP *next;
};
extern struct SP_EP *SP_EP_HEAD ;



// GWD	 --  Glass Wall Draw
int side_chk=0;
ads_real global_ang;



int Len_Num = 0; // length or number
int Justify = 1;	 // left or center or right
int Location = 1;	 // outside or center or inside
int GW_Len = 1500;
int Frame_Hgt = 60;
int Frame_Wid = 90;
ads_real COD_offset = 300;
ads_point Prev_Pt;
int mod_flag = 0;

ads_real Prev_ang = 0.0;
ads_real Clock_ang[4] = {0.0, 270.0, 180.0, 90.0};

void GWD_Modify();

void GWD_Dlg();
void GWD_Draw();
void GWD_INIT_DCL();
void GWD_ACTION_TILE();
void Glass_Draw(ads_point Start_Pt, ads_point Next_Pt, ads_name FIN_SelectGroup, long FIN_Length);
void GWD_Glass_Draw(ads_point Start_Pt, ads_point Next_Pt);
void CALLB GWD_Len_Num(ads_callback_packet *cpkt);
void CALLB GWD_Length(ads_callback_packet *cpkt);
void CALLB GWD_Width(ads_callback_packet *cpkt);
void CALLB GWD_Height(ads_callback_packet *cpkt);
void CALLB GWD_Justify(ads_callback_packet *cpkt);
void CALLB GWD_Location(ads_callback_packet *cpkt);
void CALLB GWD_accept_OK(ads_callback_packet *cpkt);
void CALLB GWD_accept_CANCEL(ads_callback_packet *cpkt);

// by merlin
//
extern struct STYTable {     //----------- R14 BY HAN
    TCHAR StyleName[32]; 
}STYArray[100];

#endif //__GWD_H__