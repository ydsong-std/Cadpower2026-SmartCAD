#ifndef __HANCONV_H__
#define __HANCONV_H__


#define KSWANSUNG		1		//KS완성형(KS C 5601-1987 완성형 표준코드)
#define SYJOHAB			2		//상용조합형(삼보KSSM,큐닉스,IBM,쌍용,현대)
#define KSJOHAB			3		//KS조합형(KS C 5601-1987 부속서)
#define SSJOHAB			4		//삼성조합형
#define GSJOHAB			5		//금성조합형(KS C 5601-1982 조합형)
#define DKJOHAB			6		//도깨비II조합형
#define JHJOHAB			7		//진한글조합(상용조합형변형)


//HAN CODE FORM
typedef struct {
	unsigned lasc :5;
	unsigned midc :5;
	unsigned firc :5;
	unsigned dummy:1;
} tHCODE;

//HAN BYTE FORM
typedef struct {
	unsigned char schar;
	unsigned char fchar;
} tHCHAR;

void HangulCodeConvStr(const int src, const int dest, TCHAR *str); 

#endif	//__HANCONV_H__


