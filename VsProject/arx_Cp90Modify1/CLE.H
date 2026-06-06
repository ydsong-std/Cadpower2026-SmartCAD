#ifndef	_CLE_H_
#define _CLE_H_						  

#define Boolean int
#define kTrue 1 
#define kFalse 0
#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];


ads_real CLE_EXT = 300.0;

//void CLE_line_process(struct resbuf*, struct resbuf*, int);
//int CLE_line_process(ads_point sp ,ads_point ep, struct resbuf* edges, struct resbuf* extends);
int CLE_line_process(ads_point spoint, struct resbuf* edges, struct resbuf* extends);

//extern int Compare_Point_Empty(ads_point pt); 
int Compare_Point_Empty(ads_point pt);  // extern 이었던것을 내부로...

#endif //_CLE_H_
