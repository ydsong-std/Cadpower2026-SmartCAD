#ifndef _COMMON_H_
#define _COMMON_H_

#define PI 3.14159265358979323846
#define CENTER_LAYER _T("C01") 
#define FOOT_LAYER _T("C02") 
#define COLUMN_LAYER _T("C02") 
#define WALL_LAYER _T("C03") 
#define GIRD_LAYER _T("C02") 
#define BEAM_LAYER _T("C02") 
#define MARK_LAYER _T("C27") 
#define DIM_LAYER _T("C21") 
#define TXT_LAYER _T("C17") 
#define STEEL_LAYER _T("C02") 
#define STAIR_LAYER _T("C15") 
#define TXT_STYLE _T("HGTXT") 

void get_clayer(TCHAR *name); 
void set_clayer(TCHAR *name); 
short setintvar(TCHAR *name,short val); 
TCHAR *layer_code_name(TCHAR *code); 
void change_point(ads_point tgt,ads_point src);
void null_strdel(TCHAR *str); 
//void mk_layer(char *name,char *ltype,short col);
//void set_layer(char *);
/*
char CENTER_LAYER[]="C01";
char FOOT_LAYER[]="C02";
char COLUMN_LAYER[]="C02";
char WALL_LAYER[]="C03";
char GIRD_LAYER[]="C02";
char BEAM_LAYER[]="C02";
char MARK_LAYER[]="C27";
char DIM_LAYER[]="C21";
char TXT_LAYER[]="C17";
char STEEL_LAYER[]="C02";
char STAIR_LAYER[]="C15";

char TXT_STYLE[]="HGTXT";
*/
#endif // _COMMON_H_ - by lado