#ifndef _CP_MACRO_H_
#define _CP_MACRO_H_

#define PI  3.14159265358979323846
#define RTD(x) ((x * 180.0) / 3.14159265358979323846)
#define DTR(x) (3.14159265358979323846 * (x / 180.0))
#define Cpoint(d,s) d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
#define POINT_INIT(pt) (pt[X]=pt[Y]=pt[Z]=0.0)

#define SLD_NUM  50
#define ENTTYPE_GC    0
#define LAYERNAME_GC  8
#define STARTPTS_GC  10
#define OTHERPTS_GC  11
#define COLORNUM_GC  62
#define FiniteLine 1
#define MAXKEY 38
#define LTNAME_GC     6
#define FPTVALUE_GC  40

#define   RTSTR_S  5005   //  = RTSTR(SHORT)
#define   RTSTR_R  5005   //  = RTSTR(REAL)


//-- by iknow... 2006.6.12 --// unicode Àû¿ë...
#define   com_STRtmp()    TCHAR s1[20]={0}, s2[20]={0}, s3[30]={0}, s4[30]={0}, s5[30]={0}, s6[30]={0}
#define   com_strcvt(iv1, iv2, iv3, fv1, fv2, fv3)  _itot((int)iv1, s1, 10), \
													_itot((int)iv2, s2, 10), \
													_itot((int)iv3, s3, 10), \
													_stprintf(s4, _T("%f"), (float)fv1), \
													_stprintf(s5, _T("%f"), (float)fv2), \
													_stprintf(s6, _T("%f"), (float)fv3)
#define   com_rtstart(iv1, iv2, iv3, fv1, fv2, fv3) {	com_STRtmp();\
														com_strcvt(iv1, iv2, iv3, fv1, fv2, fv3)
#define   com_rtsend()   }
#define   com_STRend()   }

//#define   com_STRtmp()    char s1[20]="\0",s2[20]="\0",s3[30]="\0",s4[30]="\0", s5[30]="\0", s6[30]="\0"
//#define   com_strcvt(iv1,iv2,iv3,fv1,fv2,fv3)  itoa((int)iv1,s1,10), \
//											   itoa((int)iv2,s2,10), \
//											   itoa((int)iv3,s3,10), \
//											   gcvt((float)fv1,25,s4), \
//											   gcvt((float)fv2,25,s5), \
//										       gcvt((float)fv3,25,s6)
//#define   com_rtstart(iv1,iv2,iv3,fv1,fv2,fv3) { com_STRtmp();\
//                                                 com_strcvt(iv1,iv2,iv3,fv1,fv2,fv3)
//#define   com_rtsend()   }
//#define   com_STRend()   }

#endif // _CP_MACRO_H_